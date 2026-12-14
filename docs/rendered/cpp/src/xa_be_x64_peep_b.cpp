// [Alien pure view (cpp) | 177 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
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

[[nodiscard]] AlVal xa_be_x64_blk_has_fp_get_p(auto insts, auto i, auto n);
[[nodiscard]] AlVal xa_be_x64_ext_match_csum_fold(auto ins, auto r1, auto lrc);
[[nodiscard]] AlVal xa_be_x64_ext_scan_zext32_second(auto m, auto xs, auto lt_m, int64_t fuel, auto acc);
[[nodiscard]] AlVal xa_be_x64_sp_mentions_reg_p(auto ins, auto r);
[[nodiscard]] AlVal xa_be_x64_sp_add_cs_bits(auto dm, auto m, auto rs);
[[nodiscard]] AlVal xa_be_x64_sp_set_cs_idx(auto dm, auto i, auto m, auto rs);
[[nodiscard]] AlVal xa_be_x64_sp_vec_tail(auto v, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_be_x64_sp_scan_slot_uses(auto v, auto i, auto n, auto lt_m, auto off, auto sidx, auto scnt, auto base_r, auto lcnt);
[[nodiscard]] AlVal xa_be_x64_sp_min_off(auto saves, auto cur);
[[nodiscard]] AlVal xa_be_x64_sp_merge_keys(auto ks, auto m);
[[nodiscard]] AlVal xa_be_x64_sp_trap_lbl_p(auto lbl, auto lt_m);
[[nodiscard]] AlVal xa_be_x64_sp_drop_src_map(auto ks, auto dm, auto m);
[[nodiscard]] AlVal xa_be_x64_sp_try_add_lea_fold(auto v, auto i, auto n, auto lt_m);
[[nodiscard]] AlVal xa_be_x64_sp_scan_add_lea(auto v, auto j, auto n, auto r, auto imm1, auto lt_m, int64_t fuel, auto acc);
[[nodiscard]] AlVal xa_be_x64_avx_aff_comb(auto a, auto b, int64_t sign);
[[nodiscard]] AlVal xa_be_x64_avx_bin_ch_loop(auto ts, auto comm_p, auto op_a0, auto op_b0, auto nodes, auto as, auto bs);
[[nodiscard]] AlVal xa_be_x64_avx_nth_child(auto ts, auto idx, auto nodes, auto acc);
[[nodiscard]] AlVal xa_be_x64_avx_iv_in_vecs_p(auto r, auto iv_vecs);
[[nodiscard]] AlVal xa_be_x64_avx_imm4(auto ins);

/// `(11 d k)` / `(12 d k)` add-ri/sub-ri arm.
[[nodiscard]] AlVal xa_be_x64_peep_arm_11_12(auto ins, auto op, auto r1, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto const_m, auto last_flags, auto back_m, auto edge_cm, auto acc) {
  const auto d = al_head(al_tail(ins));
  const auto d_root = al_if((al_is_null(copy_m) || (d == int64_t{4}) || (d == int64_t{5})), [&]() { return d; }, [&]() { return xa_be_x64_peep_copy_root(d, copy_m, int64_t{4}); });
  const auto disp0 = al_if((op == int64_t{11}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ins)); });
  if ((!(d == int64_t{4})) &&
    (!(d == int64_t{5})) &&
    al_is_pair(r1) &&
    ((al_head(al_head(r1)) == int64_t{11}) || (al_head(al_head(r1)) == int64_t{12})) &&
    (al_nth(int64_t{1}, al_head(r1)) == d) &&
    al_truthy([&]() -> AlVal {
      const auto op1 = al_head(al_head(r1));
      const auto d2 = al_if((op1 == int64_t{11}), [&]() { return al_nth(int64_t{2}, al_head(r1)); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, al_head(r1))); });
      const auto delta = al_fx_add(disp0, d2);
      return al_and(
        (delta >= int64_t{-2147483647}),
        [&]() -> AlVal {
          return al_and(
            (delta <= int64_t{2147483647}),
            [&]() -> AlVal {
              return xa_be_x64_peep_flags_dead_next_p(al_tail(r1), al_tail(ref_m), int64_t{8});
            }
          );
        }
      );
    }())) {
    const auto op1 = al_head(al_head(r1));
    const auto d2 = al_if((op1 == int64_t{11}), [&]() { return al_nth(int64_t{2}, al_head(r1)); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, al_head(r1))); });
    const auto delta = al_fx_add(disp0, d2);
    if (delta == int64_t{0}) {
      return xa_be_x64_peep_run_ex(
        al_tail(r1),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        nullptr,
        back_m,
        edge_cm,
        acc
      );
    } else {
      const auto folded = al_if((delta > int64_t{0}), [&]() { return al_list(int64_t{11}, d, delta); }, [&]() { return al_list(int64_t{12}, d, al_fx_sub(int64_t{0}, delta)); });
      return xa_be_x64_peep_run_ex(
        al_cons(folded, al_tail(r1)),
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        const_m,
        nullptr,
        back_m,
        edge_cm,
        acc
      );
    }
  } else if ((!(d_root == d)) &&
    (!(d_root == int64_t{4})) &&
    (!(d_root == int64_t{5})) &&
    (!(disp0 == int64_t{0})) &&
    al_truthy(xa_be_x64_i32_fits(disp0)) &&
    al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, al_tail(ref_m), int64_t{8}))) {
    const auto cm_post = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    return xa_be_x64_peep_run_ex(
      al_cons(al_list(int64_t{14}, d, d_root, disp0), r1),
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm_post,
      and_m,
      slot_m,
      const_m,
      last_flags,
      back_m,
      edge_cm,
      acc
    );
  } else {
    const auto cm1 = al_if(al_is_null(copy_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_copy(d, copy_m, nullptr); });
    const auto am1 = al_if(al_is_null(and_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_and(d, and_m, nullptr); });
    const auto sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m);
    const auto km1 = al_if(al_is_null(const_m), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_al_del_const(d, const_m, nullptr); });
    return xa_be_x64_peep_run_ex(
      r1,
      ref_m,
      safe_slot_min,
      has_jtbl_p,
      cm1,
      am1,
      sm1,
      km1,
      nullptr,
      back_m,
      edge_cm,
      al_cons(ins, acc)
    );
  }
}

/// Backwards-compatible 9-argument entry point for direct selftests and callers without an initial `const-m`.
[[nodiscard]] AlVal xa_be_x64_peep_run(auto xs, auto ref_m, auto safe_slot_min, auto has_jtbl_p, auto copy_m, auto and_m, auto slot_m, auto last_flags, auto acc) {
  return xa_be_x64_peep_run_ex(
    xs,
    ref_m,
    safe_slot_min,
    has_jtbl_p,
    copy_m,
    and_m,
    slot_m,
    nullptr,
    last_flags,
    nullptr,
    nullptr,
    acc
  );
}

/// Scan all blocks of an AIR function and return `(has-switch-p . has-fp-get-p)` for peephole safety bounds.
[[nodiscard]] AlVal xa_be_x64_fn_has_jtbl_or_fp_p(auto blks, auto i, auto n, auto has_sw, auto has_fp) {
  if (i >= n) {
    return al_cons(has_sw, has_fp);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto tm = xa_air_blk_term(blk);
    const auto sw1 = al_or(
      has_sw,
      [&]() -> AlVal {
        return ((!al_is_null(tm)) && al_equal(al_str(xa_air_term_op(tm)), "switch"));
      }
    );
    const auto fp1 = al_or(
      has_fp,
      [&]() -> AlVal {
        return xa_be_x64_blk_has_fp_get_p(
          xa_air_blk_insts(blk),
          int64_t{0},
          xa_air_v_ninsts(xa_air_blk_insts(blk))
        );
      }
    );
    return xa_be_x64_fn_has_jtbl_or_fp_p(blks, al_fx_add(i, int64_t{1}), n, sw1, fp1);
  }
}

/// Return true if any instruction in a block is `l.fp.get`, which may alias stack slots via raw frame pointers.
[[nodiscard]] AlVal xa_be_x64_blk_has_fp_get_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = xa_air_inst_op(xa_air_v_inst_at(insts, i));
    return (al_eq(op, al_sym("l.fp.get")) || al_equal(op, "l.fp.get"));
  }())) {
    return true;
  } else {
    return xa_be_x64_blk_has_fp_get_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Collect `(47 lbl)` data-table relocation labels appended between `d-old` and `d-new` into `ref-m`.
[[nodiscard]] AlVal xa_be_x64_peep_collect_data_lbls(auto d_new, auto d_old, auto ref_m) {
  if (al_is_null(d_new) || al_eq(d_new, d_old)) {
    return ref_m;
  } else {
    const auto it = al_head(d_new);
    if (al_is_pair(it) && (al_head(it) == int64_t{47})) {
      const auto l = al_nth(int64_t{1}, it);
      return xa_be_x64_peep_collect_data_lbls(
        al_tail(d_new),
        d_old,
        al_if(al_has(ref_m, l), [&]() { return ref_m; }, [&]() { return al_put(ref_m, l, true); })
      );
    } else {
      return xa_be_x64_peep_collect_data_lbls(al_tail(d_new), d_old, ref_m);
    }
  }
}

/// Scan a block's instructions for direct user calls and record `flbl -> declared-arity` (0..5) in `m`.
[[nodiscard]] AlVal xa_be_x64_collect_blk_arities(auto insts, auto i, auto n, auto fn_lbl_map, auto m) {
  if (i >= n) {
    return m;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op0 = xa_air_inst_op(ins);
    const auto op = [&]() -> AlVal {
      if (al_is_str(op0)) {
        return op0;
      } else if (al_is_sym(op0)) {
        return al_str(op0);
      } else {
        return al_str(op0);
      }
    }();
    if ((al_len(op) > int64_t{0}) &&
      (al_at_c<0>(op) == int64_t{99}) &&
      (al_equal(op, "call") || al_equal(op, "call.u"))) {
      const auto cname = xa_air_v_callee_name(xa_air_inst_args(ins));
      const auto h = al_if((al_is_null(cname) || al_is_null(fn_lbl_map)), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, cname); });
      if ((!al_is_null(h)) &&
        al_is_int(al_nth(int64_t{2}, h)) &&
        (al_nth(int64_t{2}, h) >= int64_t{0}) &&
        (al_nth(int64_t{2}, h) <= int64_t{5})) {
        return xa_be_x64_collect_blk_arities(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          fn_lbl_map,
          al_put(m, al_nth(int64_t{0}, h), al_nth(int64_t{2}, h))
        );
      } else {
        return xa_be_x64_collect_blk_arities(insts, al_fx_add(i, int64_t{1}), n, fn_lbl_map, m);
      }
    } else {
      return xa_be_x64_collect_blk_arities(insts, al_fx_add(i, int64_t{1}), n, fn_lbl_map, m);
    }
  }
}

/// Collect declared fixed arities (0..5) of direct user callees/tailcallees referenced by one function.
[[nodiscard]] AlVal xa_be_x64_collect_fn_arities(auto blks, auto i, auto n, auto fn_lbl_map, auto m) {
  if ((i >= n) || al_is_null(fn_lbl_map)) {
    return m;
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto m1 = xa_be_x64_collect_blk_arities(insts, int64_t{0}, xa_air_v_ninsts(insts), fn_lbl_map, m);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_be_x64_collect_fn_arities(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, m1);
    } else {
      const auto top0 = xa_air_term_op(tm);
      const auto top = [&]() -> AlVal {
        if (al_is_str(top0)) {
          return top0;
        } else if (al_is_sym(top0)) {
          return al_str(top0);
        } else {
          return al_str(top0);
        }
      }();
      if ((al_len(top) > int64_t{0}) &&
        (al_at_c<0>(top) == int64_t{116}) &&
        (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))) {
        const auto cname = xa_air_v_callee_name(xa_air_term_args(tm));
        const auto h = al_if(al_is_null(cname), [&]() { return nullptr; }, [&]() { return al_get(fn_lbl_map, cname); });
        if ((!al_is_null(h)) &&
          al_is_int(al_nth(int64_t{2}, h)) &&
          (al_nth(int64_t{2}, h) >= int64_t{0}) &&
          (al_nth(int64_t{2}, h) <= int64_t{5})) {
          return xa_be_x64_collect_fn_arities(
            blks,
            al_fx_add(i, int64_t{1}),
            n,
            fn_lbl_map,
            al_put(m1, al_nth(int64_t{0}, h), al_nth(int64_t{2}, h))
          );
        } else {
          return xa_be_x64_collect_fn_arities(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, m1);
        }
      } else {
        return xa_be_x64_collect_fn_arities(blks, al_fx_add(i, int64_t{1}), n, fn_lbl_map, m1);
      }
    }
  }
}

/// Frame facts `fr` for xa-air-ra-resolve-parcopy-fp: nil when the function has SIMD values (their 16-byte XMM moves
/// go through the frame scratch), else `(list "xmm15")` when the RA target reserves the free FP scratch `xmm15` (SysV
/// and Android x86-64), or `(list nil)` (Win64, where `xmm15` is callee-saved and only `r11` may break FP cycles).
[[nodiscard]] AlVal xa_be_x64_parcopy_fpo(auto fr) {
  if (al_truthy(xa_be_x64_fr_has_simd(fr))) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_xmm_free_p(fr, int64_t{15}))) {
    return al_list("xmm15");
  } else {
    return al_list(nullptr);
  }
}

/// Resolve x86-64 parallel-copy `pairs` using `fr`'s register scratch facts so cycles avoid frame scratch slots.
[[nodiscard]] AlVal xa_be_x64_resolve_parcopy_fr(auto pairs, auto fr) {
  return xa_air_ra_resolve_parcopy_fp(pairs, "r11", xa_be_x64_parcopy_fpo(fr));
}

/// Count all references (branches, jumps, calls, RIP-relative loads/stores, jump-table `.quad`) to each label.
// local
[[nodiscard]] AlVal xa_be_x64_ext_lbl_refs(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{15}) ||
      (op == int64_t{16}) ||
      (op == int64_t{180})) {
      const auto l = al_nth(int64_t{2}, ins);
      return xa_be_x64_ext_lbl_refs(
        al_tail(xs),
        al_put(m, l, al_fx_add(al_if(al_has(m, l), [&]() { return al_get(m, l); }, [&]() { return int64_t{0}; }), int64_t{1}))
      );
    } else if ((op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{17}) ||
      (op == int64_t{47})) {
      const auto l = al_nth(int64_t{1}, ins);
      return xa_be_x64_ext_lbl_refs(
        al_tail(xs),
        al_put(m, l, al_fx_add(al_if(al_has(m, l), [&]() { return al_get(m, l); }, [&]() { return int64_t{0}; }), int64_t{1}))
      );
    } else {
      return xa_be_x64_ext_lbl_refs(al_tail(xs), m);
    }
  }
}

/// True when `xs` contains an indirect register jump (`op 60` `jmp-r`), so CFG/label passes fail closed.
// local
[[nodiscard]] AlVal xa_be_x64_ext_has_indirect_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(al_head(xs)) == int64_t{60}) {
    return true;
  } else {
    return xa_be_x64_ext_has_indirect_p(al_tail(xs));
  }
}

/// Convert unsigned 16-bit constant `k` (`0..65535`) to its sign-extended 64-bit value.
// local
[[nodiscard]] AlVal xa_be_x64_ext_sext16(auto k) {
  if (k >= int64_t{32768}) {
    return (k - int64_t{65536});
  } else {
    return k;
  }
}

/// True when `ins` is a straight-line op that neither reads nor writes GPR `r` (safe inside a u16-skip prefix).
// local
[[nodiscard]] AlVal xa_be_x64_ext_indep_ins_p(auto ins, auto r) {
  const auto op = al_head(ins);
  if ((op == int64_t{51}) || (op == int64_t{191})) {
    return true;
  } else if ((op == int64_t{1}) ||
    (op == int64_t{2}) ||
    (op == int64_t{14}) ||
    (op == int64_t{22}) ||
    (op == int64_t{26}) ||
    (op == int64_t{28}) ||
    (op == int64_t{38}) ||
    (op == int64_t{135}) ||
    (op == int64_t{143}) ||
    (op == int64_t{245}) ||
    (op == int64_t{261}) ||
    (op == int64_t{263})) {
    return ((!(al_head(al_tail(ins)) == r)) && (!(al_nth(int64_t{2}, ins) == r)));
  } else if ((op == int64_t{4}) || (op == int64_t{10}) || (op == int64_t{31}) || (op == int64_t{141})) {
    return (!(al_head(al_tail(ins)) == r));
  } else if (op == int64_t{140}) {
    return (!(al_nth(int64_t{2}, ins) == r));
  } else {
    return nullptr;
  }
}

/// Skip an `r`-independent prefix before `(10 r K)` allowing forward join labels `(0 L)` whose every reference in
/// `lrc-m` originates inside the skipped prefix (zero external predecessors). Returns `(cons rev-prefix tail)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_ext_skip_u16(auto r, auto xs, auto lt_m, auto lrc_m, auto in_m, auto pend_m, int64_t fuel, auto acc) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{10}) && (al_head(al_tail(ins)) == r)) {
      if (al_len(pend_m) == int64_t{0}) {
        return al_cons(acc, xs);
      } else {
        return nullptr;
      }
    } else if (op == int64_t{0}) {
      const auto l = al_nth(int64_t{1}, ins);
      if (al_has(in_m, l) &&
        (al_get(in_m, l) == al_if(al_has(lrc_m, l), [&]() { return al_get(lrc_m, l); }, [&]() { return int64_t{0}; }))) {
        return xa_be_x64_ext_skip_u16(
          r,
          al_tail(xs),
          lt_m,
          lrc_m,
          in_m,
          al_if(al_has(pend_m, l), [&]() { return al_del(pend_m, l); }, [&]() { return pend_m; }),
          al_fx_sub(fuel, int64_t{1}),
          al_cons(ins, acc)
        );
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto l = al_nth(int64_t{2}, ins);
      const auto in1 = al_put(in_m, l, al_fx_add(al_if(al_has(in_m, l), [&]() { return al_get(in_m, l); }, [&]() { return int64_t{0}; }), int64_t{1}));
      const auto dead_p = xa_be_x64_pp_dead_at_tgt_p(r, l, lt_m, true);
      const auto p1 = al_if(al_truthy(dead_p), [&]() { return pend_m; }, [&]() { return al_put(pend_m, l, true); });
      return xa_be_x64_ext_skip_u16(
        r,
        al_tail(xs),
        lt_m,
        lrc_m,
        in1,
        p1,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else if (al_truthy(xa_be_x64_ext_indep_ins_p(ins, r))) {
      return xa_be_x64_ext_skip_u16(
        r,
        al_tail(xs),
        lt_m,
        lrc_m,
        in_m,
        pend_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Fold `(143 r b d) (31 r 65535)` across an internal-only join prefix into signed 16-bit equality `cmp`s.
// local
[[nodiscard]] AlVal xa_be_x64_ext_try_u16_join(auto ins, auto r1, auto lt_m, auto lrc_m) {
  const auto r = al_head(al_tail(ins));
  if ((r == int64_t{4}) ||
    (r == int64_t{5}) ||
    al_is_null(r1) ||
    (!(al_head(al_head(r1)) == int64_t{31})) ||
    (!(al_head(al_tail(al_head(r1))) == r)) ||
    (!(al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{65535}))) ||
    al_is_null(al_tail(r1)) ||
    (!(al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r1), int64_t{16}))))) {
    return nullptr;
  } else {
    const auto sk = xa_be_x64_ext_skip_u16(
      r,
      al_tail(r1),
      lt_m,
      lrc_m,
      AlMap{},
      AlMap{},
      int64_t{28},
      nullptr
    );
    if (al_is_null(sk)) {
      return nullptr;
    } else {
      const auto pre_rev = al_head(sk);
      const auto c2 = al_tail(sk);
      const auto ci = al_head(c2);
      if (!((al_head(ci) == int64_t{10}) &&
        (al_head(al_tail(ci)) == r) &&
        al_is_int(al_nth(int64_t{2}, ci)) &&
        (al_nth(int64_t{2}, ci) >= int64_t{0}) &&
        (al_nth(int64_t{2}, ci) <= int64_t{65535}) &&
        al_is_pair(al_tail(c2)) &&
        ((al_head(al_head(al_tail(c2))) == int64_t{5}) ||
          (al_head(al_head(al_tail(c2))) == int64_t{6})) &&
        (al_equal(al_head(al_tail(al_head(al_tail(c2)))), "e") ||
          al_equal(al_head(al_tail(al_head(al_tail(c2)))), "ne")) &&
        al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, al_nth(int64_t{2}, al_head(al_tail(c2))), lt_m, true)) &&
        al_truthy(xa_be_x64_pp_flags_dead_p(
          al_get(lt_m, al_nth(int64_t{2}, al_head(al_tail(c2)))),
          int64_t{16}
        )))) {
        return nullptr;
      } else {
        const auto sk1 = xa_be_x64_ext_sext16(al_nth(int64_t{2}, ci));
        const auto j1 = al_head(al_tail(c2));
        const auto r3 = al_tail(al_tail(c2));
        const auto mid = xa_append_fast(pre_rev, al_list(ins));
        if (al_truthy(xa_be_x64_pp_overwrites_soon_p(r, r3, lt_m, int64_t{12})) &&
          al_truthy(xa_be_x64_pp_flags_dead_p(r3, int64_t{16}))) {
          return al_cons(al_cons(j1, al_cons(al_list(int64_t{10}, r, sk1), mid)), r3);
        } else if (al_is_pair(r3) &&
          (al_head(al_head(r3)) == int64_t{10}) &&
          (al_head(al_tail(al_head(r3))) == r) &&
          al_is_int(al_nth(int64_t{2}, al_head(r3))) &&
          (al_nth(int64_t{2}, al_head(r3)) >= int64_t{0}) &&
          (al_nth(int64_t{2}, al_head(r3)) <= int64_t{65535}) &&
          al_is_pair(al_tail(r3)) &&
          ((al_head(al_head(al_tail(r3))) == int64_t{5}) ||
            (al_head(al_head(al_tail(r3))) == int64_t{6})) &&
          (al_equal(al_head(al_tail(al_head(al_tail(r3)))), "e") ||
            al_equal(al_head(al_tail(al_head(al_tail(r3)))), "ne")) &&
          al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, al_nth(int64_t{2}, al_head(al_tail(r3))), lt_m, true)) &&
          al_truthy(xa_be_x64_pp_flags_dead_p(
            al_get(lt_m, al_nth(int64_t{2}, al_head(al_tail(r3)))),
            int64_t{16}
          )) &&
          al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(al_tail(r3)), int64_t{16})) &&
          al_truthy(xa_be_x64_pp_overwrites_soon_p(r, al_tail(al_tail(r3)), lt_m, int64_t{16}))) {
          return al_cons(al_cons(al_head(al_tail(r3)), al_cons(al_list(int64_t{10}, r, xa_be_x64_ext_sext16(al_nth(int64_t{2}, al_head(r3)))), al_cons(j1, al_cons(al_list(int64_t{10}, r, sk1), mid)))), al_tail(al_tail(r3)));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Scan from `(143 r1 b1 d1) (31 r1 65535)` to a matching `(143 r2 b2 d2) (31 r2 65535) (22 r1/r2) (jcc e/ne)`
/// rewriting any intermediate `(10 r1 K) (140 e/ne t)` to signed `sext16(K)` and dropping both `and 0xffff` masks.
// local
[[nodiscard]] AlVal xa_be_x64_ext_scan_u16_pair(auto r1, auto xs, auto lt_m, int64_t fuel, auto acc) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    if ((op == int64_t{143}) &&
      (!(al_head(al_tail(ins)) == r1)) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      (!(al_nth(int64_t{2}, ins) == r1)) &&
      al_is_pair(rest) &&
      (al_head(al_head(rest)) == int64_t{31}) &&
      (al_head(al_tail(al_head(rest))) == al_head(al_tail(ins))) &&
      al_equal(al_nth(int64_t{2}, al_head(rest)), int64_t{65535}) &&
      al_is_pair(al_tail(rest)) &&
      (al_head(al_head(al_tail(rest))) == int64_t{22}) &&
      al_is_pair(al_tail(al_tail(rest))) &&
      ((al_head(al_head(al_tail(al_tail(rest)))) == int64_t{5}) ||
        (al_head(al_head(al_tail(al_tail(rest)))) == int64_t{6})) &&
      (al_equal(al_head(al_tail(al_head(al_tail(al_tail(rest))))), "e") ||
        al_equal(al_head(al_tail(al_head(al_tail(al_tail(rest))))), "ne"))) {
      const auto r2 = al_head(al_tail(ins));
      const auto cmpi = al_head(al_tail(rest));
      const auto jcc = al_head(al_tail(al_tail(rest)));
      const auto tail = al_tail(al_tail(al_tail(rest)));
      const auto ca = al_head(al_tail(cmpi));
      const auto cb = al_nth(int64_t{2}, cmpi);
      if ((((ca == r1) && (cb == r2)) || ((ca == r2) && (cb == r1))) &&
        al_truthy(xa_be_x64_pp_flags_dead_p(tail, int64_t{16})) &&
        al_truthy(xa_be_x64_pp_flags_dead_p(al_get(lt_m, al_nth(int64_t{2}, jcc)), int64_t{16})) &&
        al_truthy(xa_be_x64_pp_dead_at_tgt_p(r1, al_nth(int64_t{2}, jcc), lt_m, true)) &&
        al_truthy(xa_be_x64_pp_dead_at_tgt_p(r2, al_nth(int64_t{2}, jcc), lt_m, true)) &&
        al_truthy(xa_be_x64_pp_overwrites_soon_p(r1, tail, lt_m, int64_t{16})) &&
        al_truthy(xa_be_x64_pp_overwrites_soon_p(r2, tail, lt_m, int64_t{16}))) {
        return al_cons(al_cons(jcc, al_cons(cmpi, al_cons(ins, acc))), tail);
      } else {
        return nullptr;
      }
    } else if ((op == int64_t{10}) &&
      (al_head(al_tail(ins)) == r1) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{65535}) &&
      al_is_pair(rest) &&
      (al_head(al_head(rest)) == int64_t{140}) &&
      (al_equal(al_head(al_tail(al_head(rest))), "e") ||
        al_equal(al_head(al_tail(al_head(rest))), "ne")) &&
      (!(al_nth(int64_t{2}, al_head(rest)) == r1)) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(rest), int64_t{16}))) {
      return xa_be_x64_ext_scan_u16_pair(
        r1,
        al_tail(rest),
        lt_m,
        al_fx_sub(fuel, int64_t{2}),
        al_cons(al_head(rest), al_cons(al_list(int64_t{10}, r1, xa_be_x64_ext_sext16(al_nth(int64_t{2}, ins))), acc))
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_truthy(xa_be_x64_pp_dead_at_tgt_p(r1, al_nth(int64_t{2}, ins), lt_m, true))) {
      return xa_be_x64_ext_scan_u16_pair(
        r1,
        rest,
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else if (al_truthy(xa_be_x64_ext_indep_ins_p(ins, r1))) {
      return xa_be_x64_ext_scan_u16_pair(
        r1,
        rest,
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Try folding paired `movswq + and 65535` equality comparisons (`r1 == r2`) without either 65535 mask.
// local
[[nodiscard]] AlVal xa_be_x64_ext_try_u16_pair(auto ins, auto r1, auto lt_m) {
  const auto r = al_head(al_tail(ins));
  if ((r == int64_t{4}) ||
    (r == int64_t{5}) ||
    al_is_null(r1) ||
    (!(al_head(al_head(r1)) == int64_t{31})) ||
    (!(al_head(al_tail(al_head(r1))) == r)) ||
    (!(al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{65535}))) ||
    al_is_null(al_tail(r1)) ||
    (!(al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r1), int64_t{16}))))) {
    return nullptr;
  } else {
    return xa_be_x64_ext_scan_u16_pair(r, al_tail(r1), lt_m, int64_t{24}, al_list(ins));
  }
}

/// Fold `(148 tmp b i 0 d0)` (`lea [b+i+d0]`) into indexed 64-bit/8-bit load/store `(187/188/40/41)` when `tmp` dies.
// local
[[nodiscard]] AlVal xa_be_x64_ext_try_lea_mem(auto ins, auto r1, auto lt_m) {
  if (al_is_null(r1) || (!(al_nth(int64_t{4}, ins) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto tmp = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto ix = al_nth(int64_t{3}, ins);
    const auto d0 = al_nth(int64_t{5}, ins);
    const auto i1 = al_head(r1);
    const auto op1 = al_head(i1);
    const auto r2 = al_tail(r1);
    if ((tmp == int64_t{4}) || (tmp == int64_t{5}) || (ix == int64_t{4})) {
      return nullptr;
    } else if ((op1 == int64_t{38}) &&
      (al_nth(int64_t{2}, i1) == tmp) &&
      (!(tmp == b)) &&
      (!(tmp == ix)) &&
      (!(al_head(al_tail(i1)) == tmp)) &&
      (!(al_head(al_tail(i1)) == b)) &&
      (!(al_head(al_tail(i1)) == ix)) &&
      al_is_pair(r2) &&
      (al_head(al_head(r2)) == int64_t{34}) &&
      (al_head(al_tail(al_head(r2))) == al_head(al_tail(i1))) &&
      al_is_pair(al_tail(r2)) &&
      (al_head(al_head(al_tail(r2))) == int64_t{38}) &&
      (al_head(al_tail(al_head(al_tail(r2)))) == tmp) &&
      (al_nth(int64_t{2}, al_head(al_tail(r2))) == tmp) &&
      al_truthy(xa_be_x64_i32_fits((d0 + al_nth(int64_t{3}, i1)))) &&
      al_truthy(xa_be_x64_i32_fits((d0 + al_nth(int64_t{3}, al_head(al_tail(r2)))))) &&
      (!((b == int64_t{5}) &&
        (((d0 + al_nth(int64_t{3}, i1)) < int64_t{0}) ||
          ((d0 + al_nth(int64_t{3}, al_head(al_tail(r2)))) < int64_t{0}))))) {
      return al_cons(al_list(
        al_list(int64_t{40}, tmp, b, ix, (d0 + al_nth(int64_t{3}, al_head(al_tail(r2))))),
        al_head(r2),
        al_list(int64_t{40}, al_head(al_tail(i1)), b, ix, (d0 + al_nth(int64_t{3}, i1)))
      ), al_tail(al_tail(r2)));
    } else if (((op1 == int64_t{2}) || (op1 == int64_t{38})) &&
      (al_nth(int64_t{2}, i1) == tmp) &&
      al_truthy(xa_be_x64_i32_fits((d0 + al_nth(int64_t{3}, i1)))) &&
      (!((b == int64_t{5}) && ((d0 + al_nth(int64_t{3}, i1)) < int64_t{0}))) &&
      ((al_head(al_tail(i1)) == tmp) ||
        al_truthy(xa_be_x64_pp_overwrites_soon_p(tmp, r2, lt_m, int64_t{12})))) {
      return al_cons(al_list(
        al_list(
          ((op1 == int64_t{2}) ? int64_t{187} : int64_t{40}),
          al_head(al_tail(i1)),
          b,
          ix,
          (d0 + al_nth(int64_t{3}, i1))
        )
      ), r2);
    } else if (((op1 == int64_t{3}) || (op1 == int64_t{39})) &&
      (al_nth(int64_t{1}, i1) == tmp) &&
      (!(al_nth(int64_t{3}, i1) == tmp)) &&
      al_truthy(xa_be_x64_i32_fits((d0 + al_nth(int64_t{2}, i1)))) &&
      (!((b == int64_t{5}) && ((d0 + al_nth(int64_t{2}, i1)) < int64_t{0}))) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_p(tmp, r2, lt_m, int64_t{12}))) {
      return al_cons(al_list(
        al_list(
          ((op1 == int64_t{3}) ? int64_t{188} : int64_t{41}),
          b,
          ix,
          al_nth(int64_t{3}, i1),
          (d0 + al_nth(int64_t{2}, i1))
        )
      ), r2);
    } else {
      return nullptr;
    }
  }
}

/// Linear pass for extended u16-mask elision and `lea` + indexed load/store folding.
// local
[[nodiscard]] AlVal xa_be_x64_ext_u16_lea_loop(auto xs, auto lt_m, auto lrc_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{143}) && (!(al_is_null(xa_be_x64_ext_try_u16_join(ins, r1, lt_m, lrc_m))))) {
      const auto m = xa_be_x64_ext_try_u16_join(ins, r1, lt_m, lrc_m);
      return xa_be_x64_ext_u16_lea_loop(al_tail(m), lt_m, lrc_m, al_append(al_head(m), acc));
    } else if ((op == int64_t{148}) && (!(al_is_null(xa_be_x64_ext_try_lea_mem(ins, r1, lt_m))))) {
      const auto m = xa_be_x64_ext_try_lea_mem(ins, r1, lt_m);
      return xa_be_x64_ext_u16_lea_loop(al_tail(m), lt_m, lrc_m, al_append(al_head(m), acc));
    } else {
      return xa_be_x64_ext_u16_lea_loop(r1, lt_m, lrc_m, al_cons(ins, acc));
    }
  }
}

/// Second linear pass for paired `movswq + and 65535` equality comparisons (after internal-join u16 folding).
// local
[[nodiscard]] AlVal xa_be_x64_ext_u16_pair_loop(auto xs, auto lt_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{143}) && (!(al_is_null(xa_be_x64_ext_try_u16_pair(ins, r1, lt_m))))) {
      const auto m = xa_be_x64_ext_try_u16_pair(ins, r1, lt_m);
      return xa_be_x64_ext_u16_pair_loop(al_tail(m), lt_m, al_append(al_head(m), acc));
    } else {
      return xa_be_x64_ext_u16_pair_loop(r1, lt_m, al_cons(ins, acc));
    }
  }
}

/// Bitmask of GPRs overwritten by `ins` (65535 for calls/unknown ops so range facts stay conservative).
// local
[[nodiscard]] AlVal xa_be_x64_ext_def_mask(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      case int64_t{3}:
      case int64_t{5}:
      case int64_t{6}:
      case int64_t{7}:
      case int64_t{8}:
      case int64_t{10}:
      case int64_t{13}:
      case int64_t{18}:
      case int64_t{20}:
      case int64_t{21}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      case int64_t{39}:
      case int64_t{41}:
      case int64_t{43}:
      case int64_t{45}:
      case int64_t{50}:
      case int64_t{51}:
      case int64_t{71}:
      case int64_t{75}:
      case int64_t{136}:
      case int64_t{142}:
      case int64_t{144}:
      case int64_t{186}:
      case int64_t{188}:
      case int64_t{190}:
      case int64_t{191}:
      case int64_t{210}:
      case int64_t{211}:
      case int64_t{248}:
      {
        return int64_t{0};
      }
      case int64_t{17}:
      {
        return int64_t{2048};
      }
      case int64_t{1}:
      case int64_t{2}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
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
      case int64_t{80}:
      case int64_t{84}:
      case int64_t{93}:
      case int64_t{120}:
      case int64_t{132}:
      case int64_t{135}:
      case int64_t{137}:
      case int64_t{138}:
      case int64_t{207}:
      case int64_t{139}:
      case int64_t{141}:
      case int64_t{143}:
      case int64_t{148}:
      case int64_t{163}:
      case int64_t{183}:
      case int64_t{187}:
      case int64_t{189}:
      case int64_t{245}:
      case int64_t{246}:
      case int64_t{247}:
      case int64_t{261}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{76}:
      case int64_t{140}:
      case int64_t{145}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      case int64_t{52}:
      {
        return int64_t{4};
      }
      case int64_t{63}:
      case int64_t{64}:
      case int64_t{65}:
      case int64_t{66}:
      case int64_t{238}:
      {
        return int64_t{5};
      }
      default: break;
    }
  }
  return int64_t{65535};
}

/// Clear bit `r` from a 16-bit GPR mask.
// local
[[nodiscard]] AlVal xa_be_x64_ext_clr(auto m, auto r) {
  return (m & (int64_t{65535} ^ al_shl(int64_t{1}, r)));
}

/// Update straight-line `(u8 . (u16 . lo))` value-range bitmasks across `ins` (reset at labels/calls).
// local
[[nodiscard]] AlVal xa_be_x64_ext_step_u16m(auto ins, auto u8, auto u16, auto lo) {
  const auto op = al_head(ins);
  if ((op == int64_t{0}) || (op == int64_t{9}) || (op == int64_t{59}) || (op == int64_t{60})) {
    return al_list(int64_t{0}, int64_t{0}, int64_t{0});
  } else if ((op == int64_t{38}) || (op == int64_t{40})) {
    const auto b = al_shl(int64_t{1}, al_head(al_tail(ins)));
    return al_list((u8 | b), (u16 | b), (lo | b));
  } else if ((op == int64_t{31}) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
    (al_nth(int64_t{2}, ins) <= int64_t{65535})) {
    const auto d = al_head(al_tail(ins));
    const auto b = al_shl(int64_t{1}, d);
    const auto k = al_nth(int64_t{2}, ins);
    return al_list(
      al_if((k <= int64_t{255}), [&]() { return (u8 | b); }, [&]() { return xa_be_x64_ext_clr(u8, d); }),
      (u16 | b),
      al_if((k <= int64_t{60000}), [&]() { return (lo | b); }, [&]() { return xa_be_x64_ext_clr(lo, d); })
    );
  } else if ((op == int64_t{34}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{8}) &&
    (!((u8 & al_shl(int64_t{1}, al_head(al_tail(ins)))) == int64_t{0}))) {
    const auto d = al_head(al_tail(ins));
    const auto b = al_shl(int64_t{1}, d);
    return al_list(xa_be_x64_ext_clr(u8, d), (u16 | b), xa_be_x64_ext_clr(lo, d));
  } else if ((op == int64_t{25}) &&
    (!((u16 & al_shl(int64_t{1}, al_head(al_tail(ins)))) == int64_t{0})) &&
    (!((u16 & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0}))) {
    const auto d = al_head(al_tail(ins));
    return al_list(
      xa_be_x64_ext_clr(u8, d),
      (u16 | al_shl(int64_t{1}, d)),
      xa_be_x64_ext_clr(lo, d)
    );
  } else if ((op == int64_t{33}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{65535}) &&
    (!((u16 & al_shl(int64_t{1}, al_head(al_tail(ins)))) == int64_t{0}))) {
    const auto d = al_head(al_tail(ins));
    return al_list(
      xa_be_x64_ext_clr(u8, d),
      (u16 | al_shl(int64_t{1}, d)),
      xa_be_x64_ext_clr(lo, d)
    );
  } else if ((op == int64_t{32}) &&
    al_is_int(al_nth(int64_t{2}, ins)) &&
    (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
    (al_nth(int64_t{2}, ins) <= int64_t{65535}) &&
    (!((u16 & al_shl(int64_t{1}, al_head(al_tail(ins)))) == int64_t{0}))) {
    const auto d = al_head(al_tail(ins));
    return al_list(
      xa_be_x64_ext_clr(u8, d),
      (u16 | al_shl(int64_t{1}, d)),
      xa_be_x64_ext_clr(lo, d)
    );
  } else if (op == int64_t{1}) {
    const auto d = al_head(al_tail(ins));
    const auto s = al_nth(int64_t{2}, ins);
    const auto bd = al_shl(int64_t{1}, d);
    const auto bs = al_shl(int64_t{1}, s);
    return al_list(
      al_if(((u8 & bs) == int64_t{0}), [&]() { return xa_be_x64_ext_clr(u8, d); }, [&]() { return (u8 | bd); }),
      al_if(((u16 & bs) == int64_t{0}), [&]() { return xa_be_x64_ext_clr(u16, d); }, [&]() { return (u16 | bd); }),
      al_if(((lo & bs) == int64_t{0}), [&]() { return xa_be_x64_ext_clr(lo, d); }, [&]() { return (lo | bd); })
    );
  } else if ((op == int64_t{14}) &&
    al_is_int(al_nth(int64_t{3}, ins)) &&
    (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
    (al_nth(int64_t{3}, ins) <= int64_t{4096}) &&
    (!((lo & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0}))) {
    const auto d = al_head(al_tail(ins));
    const auto b = al_shl(int64_t{1}, d);
    return al_list(xa_be_x64_ext_clr(u8, d), (u16 | b), xa_be_x64_ext_clr(lo, d));
  } else {
    const auto km = (int64_t{65535} ^ xa_be_x64_ext_def_mask(ins));
    return al_list((u8 & km), (u16 & km), (lo & km));
  }
}

/// Fold 16-bit byte-swap `(shr v 8) | ((shl v 8) & 0xff00)` into `(1 a v) (138 a) (35 a 16)` when `v` is proven u16.
// local
[[nodiscard]] AlVal xa_be_x64_ext_bs16_loop(auto xs, auto lt_m, auto lrc, auto u8, auto u16, auto lo, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{28}) &&
      (al_head(al_tail(ins)) == al_nth(int64_t{2}, ins)) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{5}) || (al_head(al_head(r1)) == int64_t{6})) &&
      al_equal(al_head(al_tail(al_head(r1))), "s") &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{10}) &&
      (al_head(al_tail(al_head(al_tail(r1)))) == al_head(al_tail(ins))) &&
      al_is_int(al_nth(int64_t{2}, al_head(al_tail(r1)))) &&
      (al_nth(int64_t{2}, al_head(al_tail(r1))) >= int64_t{0}) &&
      (al_nth(int64_t{2}, al_head(al_tail(r1))) <= int64_t{60000}) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      ((al_head(al_head(al_tail(al_tail(r1)))) == int64_t{5}) ||
        (al_head(al_head(al_tail(al_tail(r1)))) == int64_t{6})) &&
      al_equal(al_head(al_tail(al_head(al_tail(al_tail(r1))))), "g")) {
      const auto b = al_shl(int64_t{1}, al_head(al_tail(ins)));
      return xa_be_x64_ext_bs16_loop(
        al_tail(al_tail(al_tail(r1))),
        lt_m,
        lrc,
        u8,
        (u16 | b),
        (lo | b),
        al_cons(al_head(al_tail(al_tail(r1))), al_cons(al_head(al_tail(r1)), al_cons(al_head(r1), al_cons(ins, acc))))
      );
    } else if ((op == int64_t{10}) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (al_nth(int64_t{2}, ins) >= int64_t{65535}) &&
      (!((u16 & al_shl(int64_t{1}, al_head(al_tail(ins)))) == int64_t{0})) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{5}) || (al_head(al_head(r1)) == int64_t{6})) &&
      al_equal(al_head(al_tail(al_head(r1))), "a") &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r1), int64_t{16}))) {
      return xa_be_x64_ext_bs16_loop(al_tail(r1), lt_m, lrc, u8, u16, lo, acc);
    } else if ((op == int64_t{56}) &&
      (!(al_head(al_tail(ins)) == al_nth(int64_t{2}, ins))) &&
      (!(al_is_null(xa_be_x64_ext_match_csum_fold(ins, r1, lrc))))) {
      const auto mf = xa_be_x64_ext_match_csum_fold(ins, r1, lrc);
      const auto res = al_nth(int64_t{0}, mf);
      const auto oth = al_nth(int64_t{1}, mf);
      const auto has_cl = al_nth(int64_t{4}, mf);
      return xa_be_x64_ext_bs16_loop(
        al_nth(int64_t{2}, mf),
        lt_m,
        lrc,
        al_if(al_truthy(has_cl), [&]() { return int64_t{0}; }, [&]() { return xa_be_x64_ext_clr(xa_be_x64_ext_clr(u8, res), oth); }),
        al_if(al_truthy(has_cl), [&]() { return al_shl(int64_t{1}, res); }, [&]() { return (xa_be_x64_ext_clr(u16, oth) | al_shl(int64_t{1}, res)); }),
        al_if(al_truthy(has_cl), [&]() { return int64_t{0}; }, [&]() { return xa_be_x64_ext_clr(xa_be_x64_ext_clr(lo, res), oth); }),
        al_append(al_nth(int64_t{3}, mf), acc)
      );
    } else if ((op == int64_t{1}) &&
      (!(al_head(al_tail(ins)) == al_nth(int64_t{2}, ins))) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      (!((u16 & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), al_list(int64_t{35}, al_head(al_tail(ins)), int64_t{8})) &&
      al_is_pair(al_tail(r1)) &&
      al_equal(al_head(al_tail(r1)), al_list(int64_t{34}, al_nth(int64_t{2}, ins), int64_t{8})) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      al_equal(al_head(al_tail(al_tail(r1))), al_list(int64_t{31}, al_nth(int64_t{2}, ins), int64_t{65280})) &&
      al_is_pair(al_tail(al_tail(al_tail(r1)))) &&
      al_equal(al_head(al_tail(al_tail(al_tail(r1)))), al_list(int64_t{25}, al_head(al_tail(ins)), al_nth(int64_t{2}, ins))) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_p(
        al_nth(int64_t{2}, ins),
        al_tail(al_tail(al_tail(al_tail(r1)))),
        lt_m,
        int64_t{20}
      )) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(al_tail(al_tail(al_tail(r1)))), int64_t{16}))) {
      const auto a = al_head(al_tail(ins));
      const auto v = al_nth(int64_t{2}, ins);
      return xa_be_x64_ext_bs16_loop(
        al_tail(al_tail(al_tail(al_tail(r1)))),
        lt_m,
        lrc,
        xa_be_x64_ext_clr(u8, a),
        (u16 | al_shl(int64_t{1}, a)),
        xa_be_x64_ext_clr(lo, a),
        al_cons(al_list(int64_t{35}, a, int64_t{16}), al_cons(al_list(int64_t{138}, a), al_cons(al_list(int64_t{1}, a, v), acc)))
      );
    } else if ((op == int64_t{1}) &&
      (!(al_head(al_tail(ins)) == al_nth(int64_t{2}, ins))) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      (!((u16 & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), al_list(int64_t{35}, al_head(al_tail(ins)), int64_t{8})) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{1}) &&
      (al_nth(int64_t{2}, al_head(al_tail(r1))) == al_nth(int64_t{2}, ins)) &&
      al_truthy([&]() -> AlVal {
        const auto a = al_head(al_tail(ins));
        const auto v = al_nth(int64_t{2}, ins);
        const auto b = al_head(al_tail(al_head(al_tail(r1))));
        const auto r3 = al_tail(al_tail(r1));
        return al_and(
          (!(b == a)),
          [&]() -> AlVal {
            return al_and(
              (!(b == v)),
              [&]() -> AlVal {
                return al_and(
                  (!(b == int64_t{4})),
                  [&]() -> AlVal {
                    return al_and(
                      (!(b == int64_t{5})),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(r3),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_head(r3), al_list(int64_t{34}, b, int64_t{8})),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_pair(al_tail(r3)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      al_equal(al_head(al_tail(r3)), al_list(int64_t{31}, b, int64_t{65280})),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_pair(al_tail(al_tail(r3))),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_equal(al_head(al_tail(al_tail(r3))), al_list(int64_t{25}, a, b)),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xa_be_x64_pp_overwrites_soon_p(b, al_tail(al_tail(al_tail(r3))), lt_m, int64_t{20}),
                                                  [&]() -> AlVal {
                                                    return xa_be_x64_pp_flags_dead_p(al_tail(al_tail(al_tail(r3))), int64_t{16});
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
      const auto a = al_head(al_tail(ins));
      const auto v = al_nth(int64_t{2}, ins);
      const auto tail = al_tail(al_tail(al_tail(al_tail(al_tail(r1)))));
      return xa_be_x64_ext_bs16_loop(
        tail,
        lt_m,
        lrc,
        xa_be_x64_ext_clr(u8, a),
        (u16 | al_shl(int64_t{1}, a)),
        xa_be_x64_ext_clr(lo, a),
        al_cons(al_list(int64_t{35}, a, int64_t{16}), al_cons(al_list(int64_t{138}, a), al_cons(al_list(int64_t{1}, a, v), acc)))
      );
    } else {
      const auto st = xa_be_x64_ext_step_u16m(ins, u8, u16, lo);
      return xa_be_x64_ext_bs16_loop(
        r1,
        lt_m,
        lrc,
        al_nth(int64_t{0}, st),
        al_nth(int64_t{1}, st),
        al_nth(int64_t{2}, st),
        al_cons(ins, acc)
      );
    }
  }
}

/// Match 4-instruction 16-bit fold step `(1 dst src) (31 dst 65535) (35 src 16) (23 dst src)`; returns `(rev-4 . tail)`.
// local
[[nodiscard]] AlVal xa_be_x64_ext_match_f16(auto xs, auto dst, auto src) {
  if (al_is_pair(xs) &&
    al_equal(al_head(xs), al_list(int64_t{1}, dst, src)) &&
    al_is_pair(al_tail(xs)) &&
    al_equal(al_head(al_tail(xs)), al_list(int64_t{31}, dst, int64_t{65535})) &&
    al_is_pair(al_tail(al_tail(xs))) &&
    al_equal(al_head(al_tail(al_tail(xs))), al_list(int64_t{35}, src, int64_t{16})) &&
    al_is_pair(al_tail(al_tail(al_tail(xs)))) &&
    al_equal(al_head(al_tail(al_tail(al_tail(xs)))), al_list(int64_t{23}, dst, src))) {
    return al_cons(al_list(
      al_head(al_tail(al_tail(al_tail(xs)))),
      al_head(al_tail(al_tail(xs))),
      al_head(al_tail(xs)),
      al_head(xs)
    ), al_tail(al_tail(al_tail(al_tail(xs)))));
  } else {
    return nullptr;
  }
}

/// Match full 64->16-bit 1's-complement fold `(56 d s) (35 s 32) (23 d s)` + 3x `f16` steps (+ optional `xor 0xffff`
/// and single-reference `jne L; mov s, 65535; (0 L)` clamp). Returns `(list res other tail rev has-cl)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_ext_match_csum_fold(auto ins, auto r1, auto lrc) {
  const auto d = al_head(al_tail(ins));
  const auto s = al_nth(int64_t{2}, ins);
  if (!(al_is_pair(r1) &&
    al_equal(al_head(r1), al_list(int64_t{35}, s, int64_t{32})) &&
    al_is_pair(al_tail(r1)) &&
    al_equal(al_head(al_tail(r1)), al_list(int64_t{23}, d, s)))) {
    return nullptr;
  } else {
    const auto p0 = al_list(al_head(al_tail(r1)), al_head(r1), ins);
    const auto m1 = xa_be_x64_ext_match_f16(al_tail(al_tail(r1)), s, d);
    if (al_is_null(m1)) {
      return nullptr;
    } else {
      const auto m2 = xa_be_x64_ext_match_f16(al_tail(m1), d, s);
      if (al_is_null(m2)) {
        return nullptr;
      } else {
        const auto m3 = xa_be_x64_ext_match_f16(al_tail(m2), s, d);
        if (al_is_null(m3)) {
          return nullptr;
        } else {
          const auto acc0 = al_append(al_head(m3), al_append(al_head(m2), al_append(al_head(m1), p0)));
          const auto t0 = al_tail(m3);
          const auto has_x = (al_is_pair(t0) && al_equal(al_head(t0), al_list(int64_t{33}, s, int64_t{65535})));
          const auto acc1 = al_if(al_truthy(has_x), [&]() { return al_cons(al_head(t0), acc0); }, [&]() { return acc0; });
          const auto t1 = al_if(al_truthy(has_x), [&]() { return al_tail(t0); }, [&]() { return t0; });
          const auto has_cl = al_and(
            has_x,
            [&]() -> AlVal {
              return (al_is_pair(t1) &&
                ((al_head(al_head(t1)) == int64_t{5}) || (al_head(al_head(t1)) == int64_t{6})) &&
                al_equal(al_head(al_tail(al_head(t1))), "ne") &&
                al_is_pair(al_tail(t1)) &&
                al_equal(al_head(al_tail(t1)), al_list(int64_t{4}, s, int64_t{65535})) &&
                al_is_pair(al_tail(al_tail(t1))) &&
                al_equal(al_head(al_tail(al_tail(t1))), al_list(int64_t{0}, al_nth(int64_t{2}, al_head(t1)))) &&
                (al_if(al_has(lrc, al_nth(int64_t{2}, al_head(t1))), [&]() { return al_get(lrc, al_nth(int64_t{2}, al_head(t1))); }, [&]() { return int64_t{0}; }) == int64_t{1}));
            }
          );
          if (al_truthy(has_cl)) {
            return al_list(
              s,
              d,
              al_tail(al_tail(al_tail(t1))),
              al_cons(al_head(al_tail(al_tail(t1))), al_cons(al_head(al_tail(t1)), al_cons(al_head(t1), acc1))),
              true
            );
          } else {
            return al_list(s, d, t1, acc1, nullptr);
          }
        }
      }
    }
  }
}

/// Fold `(4 m 4294967295)` (`0xffffffff`) followed by 1..2 32-bit zero-extension masks (`(1 d s) (26 d m)` and/or
/// `(26 m s2)`) into zero-extending 32-bit `mov r32, r32` (`56`), dropping `(4 m 0xffffffff)` when `m` dies.
// local
[[nodiscard]] AlVal xa_be_x64_ext_try_zext32(auto ins, auto r1, auto lt_m) {
  const auto m = al_head(al_tail(ins));
  if ((m == int64_t{4}) ||
    (m == int64_t{5}) ||
    (!(al_equal(al_nth(int64_t{2}, ins), int64_t{4294967295LL}))) ||
    al_is_null(r1)) {
    return nullptr;
  } else {
    const auto i1 = al_head(r1);
    const auto r2 = al_tail(r1);
    if ((al_head(i1) == int64_t{1}) &&
      (!(al_head(al_tail(i1)) == m)) &&
      (!(al_nth(int64_t{2}, i1) == m)) &&
      (!(al_head(al_tail(i1)) == int64_t{4})) &&
      (!(al_head(al_tail(i1)) == int64_t{5})) &&
      al_is_pair(r2) &&
      (al_head(al_head(r2)) == int64_t{26}) &&
      (al_head(al_tail(al_head(r2))) == al_head(al_tail(i1))) &&
      (al_nth(int64_t{2}, al_head(r2)) == m) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r2), int64_t{16}))) {
      const auto d = al_head(al_tail(i1));
      const auto s = al_nth(int64_t{2}, i1);
      const auto tail = al_tail(r2);
      const auto p2 = xa_be_x64_ext_scan_zext32_second(m, tail, lt_m, int64_t{4}, nullptr);
      if (!al_is_null(p2)) {
        return al_cons(xa_append_fast(al_head(p2), al_list(al_list(int64_t{56}, d, s))), al_tail(p2));
      } else if (al_truthy(xa_be_x64_pp_overwrites_soon_p(m, tail, lt_m, int64_t{12}))) {
        return al_cons(al_list(al_list(int64_t{56}, d, s)), tail);
      } else {
        return nullptr;
      }
    } else if ((al_head(i1) == int64_t{26}) &&
      (al_head(al_tail(i1)) == m) &&
      (!(al_nth(int64_t{2}, i1) == m)) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(r2, int64_t{16}))) {
      return al_cons(al_list(al_list(int64_t{56}, m, al_nth(int64_t{2}, i1))), r2);
    } else {
      return nullptr;
    }
  }
}

/// Scan up to `fuel` `m`-free instructions for `(26 m s2)` (flags dead afterward) to replace with `(56 m s2)`.
// local
[[nodiscard]] AlVal xa_be_x64_ext_scan_zext32_second(auto m, auto xs, auto lt_m, int64_t fuel, auto acc) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto rest = al_tail(xs);
    if ((op == int64_t{26}) &&
      (al_head(al_tail(ins)) == m) &&
      (!(al_nth(int64_t{2}, ins) == m)) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(rest, int64_t{16}))) {
      return al_cons(al_cons(al_list(int64_t{56}, m, al_nth(int64_t{2}, ins)), acc), rest);
    } else if (((op == int64_t{35}) ||
        (op == int64_t{34}) ||
        (op == int64_t{36}) ||
        (op == int64_t{11}) ||
        (op == int64_t{12})) &&
      (!(al_head(al_tail(ins)) == m))) {
      return xa_be_x64_ext_scan_zext32_second(
        m,
        rest,
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{23}) ||
        (op == int64_t{24}) ||
        (op == int64_t{25}) ||
        (op == int64_t{27}) ||
        (op == int64_t{1})) &&
      (!(al_head(al_tail(ins)) == m)) &&
      (!(al_nth(int64_t{2}, ins) == m))) {
      return xa_be_x64_ext_scan_zext32_second(
        m,
        rest,
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Fold `(4 m 0xffffffff)` + `and` into `(56 d s)` and drop local duplicate `(22 a b) (5/6 cc trap)` bounds checks.
// local
[[nodiscard]] AlVal xa_be_x64_ext_zext_dup_loop(auto xs, auto lt_m, auto p_a, auto p_b, auto p_cc, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{4}) && (!(al_is_null(xa_be_x64_ext_try_zext32(ins, r1, lt_m))))) {
      const auto m = xa_be_x64_ext_try_zext32(ins, r1, lt_m);
      return xa_be_x64_ext_zext_dup_loop(
        al_tail(m),
        lt_m,
        int64_t{-1},
        int64_t{-1},
        "",
        al_append(al_head(m), acc)
      );
    } else if ((op == int64_t{22}) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{5}) || (al_head(al_head(r1)) == int64_t{6})) &&
      al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(int64_t{2}, al_head(r1)), lt_m))) {
      const auto a = al_head(al_tail(ins));
      const auto b = al_nth(int64_t{2}, ins);
      const auto cc = al_head(al_tail(al_head(r1)));
      if ((a == p_a) &&
        (b == p_b) &&
        al_equal(cc, p_cc) &&
        al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r1), int64_t{16}))) {
        return xa_be_x64_ext_zext_dup_loop(al_tail(r1), lt_m, p_a, p_b, p_cc, acc);
      } else {
        return xa_be_x64_ext_zext_dup_loop(
          al_tail(r1),
          lt_m,
          a,
          b,
          cc,
          al_cons(al_head(r1), al_cons(ins, acc))
        );
      }
    } else if ((op == int64_t{0}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return xa_be_x64_ext_zext_dup_loop(r1, lt_m, int64_t{-1}, int64_t{-1}, "", al_cons(ins, acc));
    } else {
      const auto dm = xa_be_x64_ext_def_mask(ins);
      const auto keep = ((p_a >= int64_t{0}) &&
        ((dm & al_shl(int64_t{1}, p_a)) == int64_t{0}) &&
        ((dm & al_shl(int64_t{1}, p_b)) == int64_t{0}));
      return xa_be_x64_ext_zext_dup_loop(
        r1,
        lt_m,
        al_if(al_truthy(keep), [&]() { return p_a; }, [&]() { return int64_t{-1}; }),
        al_if(al_truthy(keep), [&]() { return p_b; }, [&]() { return int64_t{-1}; }),
        al_if(al_truthy(keep), [&]() { return p_cc; }, [&]() { return ""; }),
        al_cons(ins, acc)
      );
    }
  }
}

/// Extended post-liveness micro-peepholes for `single-ret-p` functions (u16-join/pair, lea+mem, bs16, zext32, dup-cmp).
/// Fails closed if the function contains any indirect register jump (`op 60`).
[[nodiscard]] AlVal xa_be_x64_pp_ext_pass(auto ir) {
  if (al_is_null(ir) || al_truthy(xa_be_x64_ext_has_indirect_p(ir))) {
    return ir;
  } else {
    const auto lt1 = xa_be_x64_pp_lbl_tails(ir, AlMap{});
    const auto lrc1 = xa_be_x64_ext_lbl_refs(ir, AlMap{});
    const auto ir1 = xa_be_x64_ext_u16_lea_loop(ir, lt1, lrc1, nullptr);
    const auto lt2 = xa_be_x64_pp_lbl_tails(ir1, AlMap{});
    const auto ir2 = xa_be_x64_ext_u16_pair_loop(ir1, lt2, nullptr);
    const auto lt3 = xa_be_x64_pp_lbl_tails(ir2, AlMap{});
    const auto lrc3 = xa_be_x64_ext_lbl_refs(ir2, AlMap{});
    const auto ir3 = xa_be_x64_ext_bs16_loop(ir2, lt3, lrc3, int64_t{0}, int64_t{0}, int64_t{0}, nullptr);
    const auto lt4 = xa_be_x64_pp_lbl_tails(ir3, AlMap{});
    return xa_be_x64_ext_zext_dup_loop(ir3, lt4, int64_t{-1}, int64_t{-1}, "", nullptr);
  }
}

/// Mark every `[rbp+off]` slot touched by non-64-bit, address-taking, or overlapping accesses as ineligible.
/// Fails closed (`nil`) if any body op writes `rbp`/`rsp` or reads/escapes `rbp` (5) or `rsp` (4) outside epilogue.
// local
[[nodiscard]] AlVal xa_be_x64_sp_scan_rbp(auto xs, auto bad_m, auto offs_m) {
  if (al_is_null(xs)) {
    return al_cons(bad_m, offs_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{2}) && (al_nth(int64_t{2}, ins) == int64_t{5})) {
      if ((al_head(al_tail(ins)) == int64_t{5}) || (al_head(al_tail(ins)) == int64_t{4})) {
        return nullptr;
      } else {
        const auto off = al_nth(int64_t{3}, ins);
        return xa_be_x64_sp_scan_rbp(
          al_tail(xs),
          al_if(((off >= int64_t{-8}) || (!((off & int64_t{7}) == int64_t{0}))), [&]() { return al_put(bad_m, off, true); }, [&]() { return bad_m; }),
          al_put(offs_m, off, al_fx_add(al_if(al_has(offs_m, off), [&]() { return al_get(offs_m, off); }, [&]() { return int64_t{0}; }), int64_t{1}))
        );
      }
    } else if (((op == int64_t{3}) || (op == int64_t{142})) && (al_nth(int64_t{1}, ins) == int64_t{5})) {
      if ((op == int64_t{3}) &&
        ((al_nth(int64_t{3}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{4}))) {
        return nullptr;
      } else {
        const auto off = al_nth(int64_t{2}, ins);
        return xa_be_x64_sp_scan_rbp(
          al_tail(xs),
          al_if(((off >= int64_t{-8}) || (!((off & int64_t{7}) == int64_t{0}))), [&]() { return al_put(bad_m, off, true); }, [&]() { return bad_m; }),
          al_put(offs_m, off, al_fx_add(al_if(al_has(offs_m, off), [&]() { return al_get(offs_m, off); }, [&]() { return int64_t{0}; }), int64_t{1}))
        );
      }
    } else if (al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5}))) {
      return xa_be_x64_sp_scan_rbp(al_tail(xs), bad_m, offs_m);
    } else if (al_truthy(xa_be_x64_sp_mentions_reg_p(ins, int64_t{5})) ||
      al_truthy(xa_be_x64_sp_mentions_reg_p(ins, int64_t{4}))) {
      return nullptr;
    } else {
      return xa_be_x64_sp_scan_rbp(al_tail(xs), bad_m, offs_m);
    }
  }
}

/// True when `ins` uses GPR `r` in any explicit operand position (conservative `t` on unknown ops).
// local
[[nodiscard]] AlVal xa_be_x64_sp_mentions_reg_p(auto ins, auto r) {
  const auto op = al_head(ins);
  if ((op == int64_t{0}) ||
    (op == int64_t{5}) ||
    (op == int64_t{6}) ||
    (op == int64_t{7}) ||
    (op == int64_t{8}) ||
    (op == int64_t{9}) ||
    (op == int64_t{20}) ||
    (op == int64_t{21}) ||
    (op == int64_t{50}) ||
    (op == int64_t{51}) ||
    (op == int64_t{52}) ||
    (op == int64_t{75}) ||
    (op == int64_t{186}) ||
    (op == int64_t{191})) {
    return nullptr;
  } else if ((op == int64_t{1}) ||
    (op == int64_t{2}) ||
    (op == int64_t{14}) ||
    (op == int64_t{22}) ||
    (op == int64_t{23}) ||
    (op == int64_t{24}) ||
    (op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{28}) ||
    (op == int64_t{29}) ||
    (op == int64_t{30}) ||
    (op == int64_t{37}) ||
    (op == int64_t{38}) ||
    (op == int64_t{56}) ||
    (op == int64_t{69}) ||
    (op == int64_t{77}) ||
    (op == int64_t{78}) ||
    (op == int64_t{135}) ||
    (op == int64_t{139}) ||
    (op == int64_t{143}) ||
    (op == int64_t{245}) ||
    (op == int64_t{261}) ||
    (op == int64_t{163}) ||
    (op == int64_t{189})) {
    return ((al_nth(int64_t{1}, ins) == r) || (al_nth(int64_t{2}, ins) == r));
  } else if ((op == int64_t{3}) ||
    (op == int64_t{39}) ||
    (op == int64_t{72}) ||
    (op == int64_t{73}) ||
    (op == int64_t{74}) ||
    (op == int64_t{136}) ||
    (op == int64_t{144})) {
    return ((al_nth(int64_t{1}, ins) == r) || (al_nth(int64_t{3}, ins) == r));
  } else if ((op == int64_t{4}) ||
    (op == int64_t{10}) ||
    (op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{13}) ||
    (op == int64_t{15}) ||
    (op == int64_t{16}) ||
    (op == int64_t{18}) ||
    (op == int64_t{19}) ||
    (op == int64_t{31}) ||
    (op == int64_t{32}) ||
    (op == int64_t{33}) ||
    (op == int64_t{34}) ||
    (op == int64_t{35}) ||
    (op == int64_t{36}) ||
    (op == int64_t{57}) ||
    (op == int64_t{58}) ||
    (op == int64_t{61}) ||
    (op == int64_t{62}) ||
    (op == int64_t{63}) ||
    (op == int64_t{64}) ||
    (op == int64_t{65}) ||
    (op == int64_t{66}) ||
    (op == int64_t{238}) ||
    (op == int64_t{67}) ||
    (op == int64_t{70}) ||
    (op == int64_t{137}) ||
    (op == int64_t{138}) ||
    (op == int64_t{207}) ||
    (op == int64_t{141}) ||
    (op == int64_t{142}) ||
    (op == int64_t{183})) {
    return (al_nth(int64_t{1}, ins) == r);
  } else if ((op == int64_t{40}) ||
    (op == int64_t{41}) ||
    (op == int64_t{42}) ||
    (op == int64_t{43}) ||
    (op == int64_t{44}) ||
    (op == int64_t{45}) ||
    (op == int64_t{120}) ||
    (op == int64_t{148}) ||
    (op == int64_t{187}) ||
    (op == int64_t{188}) ||
    (op == int64_t{190}) ||
    (op == int64_t{246}) ||
    (op == int64_t{247}) ||
    (op == int64_t{248})) {
    return ((al_nth(int64_t{1}, ins) == r) ||
      (al_nth(int64_t{2}, ins) == r) ||
      (al_nth(int64_t{3}, ins) == r));
  } else if ((op == int64_t{76}) || (op == int64_t{145})) {
    return ((al_nth(int64_t{2}, ins) == r) || (al_nth(int64_t{3}, ins) == r));
  } else if ((op == int64_t{17}) || (op == int64_t{140})) {
    return (al_nth(int64_t{2}, ins) == r);
  } else {
    return true;
  }
}

/// Index instructions into a vector and map each local label `(0 L)` to its vector index.
// local
[[nodiscard]] AlVal xa_be_x64_sp_index_ir(auto xs, auto idx, auto lbl_m, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_vec_from_list(al_reverse(acc)), lbl_m);
  } else {
    const auto ins = al_head(xs);
    const auto lm1 = al_if((al_head(ins) == int64_t{0}), [&]() { return al_put(lbl_m, al_nth(int64_t{1}, ins), idx); }, [&]() { return lbl_m; });
    return xa_be_x64_sp_index_ir(al_tail(xs), al_fx_add(idx, int64_t{1}), lm1, al_cons(ins, acc));
  }
}

/// Count definitions of each callee-saved GPR (`3, 12, 13, 14, 15`) across `v` (outside prologue/epilogue saves and direct calls).
// local
[[nodiscard]] AlVal xa_be_x64_sp_cs_defs(auto v, auto i, auto n, auto save_off_m, auto cnt_m, auto idx_m) {
  if (i >= n) {
    return al_cons(cnt_m, idx_m);
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if ((op == int64_t{9}) ||
      ((op == int64_t{2}) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        al_has(save_off_m, al_nth(int64_t{3}, ins)))) {
      return xa_be_x64_sp_cs_defs(v, al_fx_add(i, int64_t{1}), n, save_off_m, cnt_m, idx_m);
    } else {
      const auto dm = (xa_be_x64_ext_def_mask(ins) & int64_t{61448});
      if (dm == int64_t{0}) {
        return xa_be_x64_sp_cs_defs(v, al_fx_add(i, int64_t{1}), n, save_off_m, cnt_m, idx_m);
      } else {
        const auto c1 = xa_be_x64_sp_add_cs_bits(
          dm,
          cnt_m,
          sexp(int64_t{3}, int64_t{12}, int64_t{13}, int64_t{14}, int64_t{15})
        );
        const auto ix1 = xa_be_x64_sp_set_cs_idx(
          dm,
          i,
          idx_m,
          sexp(int64_t{3}, int64_t{12}, int64_t{13}, int64_t{14}, int64_t{15})
        );
        return xa_be_x64_sp_cs_defs(v, al_fx_add(i, int64_t{1}), n, save_off_m, c1, ix1);
      }
    }
  }
}

/// Increment def counts for callee-saved regs set in bitmask `dm`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_add_cs_bits(auto dm, auto m, auto rs) {
  if (al_is_null(rs)) {
    return m;
  } else {
    const auto r = al_head(rs);
    return xa_be_x64_sp_add_cs_bits(
      dm,
      al_if(((dm & al_shl(int64_t{1}, r)) == int64_t{0}), [&]() { return m; }, [&]() { return al_put(m, r, al_fx_add(al_if(al_has(m, r), [&]() { return al_get(m, r); }, [&]() { return int64_t{0}; }), int64_t{1})); }),
      al_tail(rs)
    );
  }
}

/// Record instruction index `i` for callee-saved regs set in bitmask `dm`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_set_cs_idx(auto dm, auto i, auto m, auto rs) {
  if (al_is_null(rs)) {
    return m;
  } else {
    const auto r = al_head(rs);
    return xa_be_x64_sp_set_cs_idx(
      dm,
      i,
      al_if(((dm & al_shl(int64_t{1}, r)) == int64_t{0}), [&]() { return m; }, [&]() { return al_put(m, r, i); }),
      al_tail(rs)
    );
  }
}

/// Exact 2-state `(idx . dirty)` BFS from `store-idx + 1` proving zero writes to callee-saved reg `xreg` occur on
/// any CFG path from `store-idx` to any load `(2 _ 5 off)` (stopping at re-definition `store-idx`, `ret`, or traps).
// local
[[nodiscard]] AlVal xa_be_x64_sp_x_clean_p(auto v, auto n, auto lbl_m, auto store_idx, auto off, auto xreg, auto work, auto vis) {
  if (al_is_null(work)) {
    return true;
  } else {
    const auto st = al_head(work);
    const auto i = al_head(st);
    const auto dirty = al_tail(st);
    const auto key = (al_shl(i, int64_t{1}) | dirty);
    const auto rest = al_tail(work);
    if ((i < int64_t{0}) || (i >= n) || (i == store_idx) || al_has(vis, key)) {
      return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis);
    } else {
      const auto vis1 = al_put(vis, key, true);
      const auto ins = al_vec_ref(v, i);
      const auto op = al_head(ins);
      if ((dirty == int64_t{1}) &&
        (op == int64_t{2}) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        (al_nth(int64_t{3}, ins) == off)) {
        return nullptr;
      } else if ((op == int64_t{60}) ||
        (op == int64_t{59}) ||
        (op == int64_t{46}) ||
        (op == int64_t{47}) ||
        (op == int64_t{48}) ||
        (op == int64_t{49})) {
        return nullptr;
      } else if (op == int64_t{21}) {
        return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1);
      } else if (((op == int64_t{7}) || (op == int64_t{8})) &&
        al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
        return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1);
      } else if ((op == int64_t{9}) && al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
        return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1);
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        const auto tgt = al_if(al_has(lbl_m, al_nth(int64_t{1}, ins)), [&]() { return al_get(lbl_m, al_nth(int64_t{1}, ins)); }, [&]() { return int64_t{-1}; });
        if (tgt < int64_t{0}) {
          return nullptr;
        } else {
          return xa_be_x64_sp_x_clean_p(
            v,
            n,
            lbl_m,
            store_idx,
            off,
            xreg,
            al_cons(al_cons(tgt, dirty), rest),
            vis1
          );
        }
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto tgt = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
          return xa_be_x64_sp_x_clean_p(
            v,
            n,
            lbl_m,
            store_idx,
            off,
            xreg,
            al_cons(al_cons(al_fx_add(i, int64_t{1}), dirty), rest),
            vis1
          );
        } else if (al_has(lbl_m, tgt)) {
          return xa_be_x64_sp_x_clean_p(
            v,
            n,
            lbl_m,
            store_idx,
            off,
            xreg,
            al_cons(al_cons(al_get(lbl_m, tgt), dirty), al_cons(al_cons(al_fx_add(i, int64_t{1}), dirty), rest)),
            vis1
          );
        } else {
          return nullptr;
        }
      } else {
        const auto writes_x = ((!(op == int64_t{9})) &&
          (!((xa_be_x64_ext_def_mask(ins) & al_shl(int64_t{1}, xreg)) == int64_t{0})));
        const auto d1 = al_if(al_truthy(writes_x), [&]() { return int64_t{1}; }, [&]() { return dirty; });
        return xa_be_x64_sp_x_clean_p(
          v,
          n,
          lbl_m,
          store_idx,
          off,
          xreg,
          al_cons(al_cons(al_fx_add(i, int64_t{1}), d1), rest),
          vis1
        );
      }
    }
  }
}

/// Inspect spill slot `off` in body vector `v`: returns `(list kind store-idx base-r x-r disp)` where `kind` is
/// `'remat` (delete store, emit `lea disp(base-r, x-r, 1)`) or `'fold` (fold `base-r` into store), or nil.
// local
[[nodiscard]] AlVal xa_be_x64_sp_check_add_slot(auto v, auto n, auto lbl_m, auto lt_m, auto off, auto cs_cnt, auto cs_idx) {
  const auto st = xa_be_x64_sp_scan_slot_uses(
    v,
    int64_t{0},
    n,
    lt_m,
    off,
    int64_t{-1},
    int64_t{0},
    int64_t{-1},
    int64_t{0}
  );
  if (al_is_null(st) ||
    (!(al_nth(int64_t{1}, st) == int64_t{1})) ||
    (al_nth(int64_t{3}, st) <= int64_t{0}) ||
    (al_nth(int64_t{2}, st) < int64_t{0})) {
    return nullptr;
  } else {
    const auto sidx = al_nth(int64_t{0}, st);
    const auto base_r = al_nth(int64_t{2}, st);
    if ((sidx <= int64_t{0}) ||
      (!(al_if(al_has(cs_cnt, base_r), [&]() { return al_get(cs_cnt, base_r); }, [&]() { return int64_t{0}; }) == int64_t{1})) ||
      (al_get(cs_idx, base_r) >= sidx)) {
      return nullptr;
    } else {
      const auto sins = al_vec_ref(v, sidx);
      const auto pins = al_vec_ref(v, al_fx_sub(sidx, int64_t{1}));
      if (!((al_head(sins) == int64_t{3}) &&
        (al_nth(int64_t{1}, sins) == int64_t{5}) &&
        (al_nth(int64_t{2}, sins) == off) &&
        (al_head(pins) == int64_t{14}) &&
        (al_head(al_tail(pins)) == al_nth(int64_t{3}, sins)) &&
        (!(al_nth(int64_t{2}, pins) == int64_t{4})) &&
        (!(al_nth(int64_t{2}, pins) == int64_t{5})) &&
        (!(al_nth(int64_t{2}, pins) == base_r)) &&
        (!(al_head(al_tail(pins)) == int64_t{4})) &&
        (!(al_head(al_tail(pins)) == int64_t{5})) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{3}, pins))) &&
        al_truthy(xa_be_x64_pp_overwrites_soon_p(
          al_nth(int64_t{3}, sins),
          xa_be_x64_sp_vec_tail(v, al_fx_add(sidx, int64_t{1}), n, nullptr),
          lt_m,
          int64_t{32}
        )))) {
        return nullptr;
      } else {
        const auto xr = al_nth(int64_t{2}, pins);
        const auto disp = al_nth(int64_t{3}, pins);
        if (((xr == int64_t{3}) ||
            (xr == int64_t{12}) ||
            (xr == int64_t{13}) ||
            (xr == int64_t{14}) ||
            (xr == int64_t{15})) &&
          al_truthy(xa_be_x64_sp_x_clean_p(
            v,
            n,
            lbl_m,
            sidx,
            off,
            xr,
            al_list(al_cons(al_fx_add(sidx, int64_t{1}), int64_t{0})),
            AlMap{}
          ))) {
          return al_list(al_sym("remat"), sidx, base_r, xr, disp);
        } else if ((al_nth(int64_t{3}, st) >= int64_t{2}) &&
          al_truthy(xa_be_x64_sp_x_clean_p(
            v,
            n,
            lbl_m,
            sidx,
            off,
            base_r,
            al_list(al_cons(al_fx_add(sidx, int64_t{1}), int64_t{0})),
            AlMap{}
          ))) {
          return al_list(al_sym("fold"), sidx, base_r, xr, disp);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Build a short tail list of up to 40 instructions from `v` starting at `i` for dead-register/flag checks.
// local
[[nodiscard]] AlVal xa_be_x64_sp_vec_tail(auto v, auto i, auto n, auto acc) {
  if ((i >= n) || (xa_list_len(acc) >= int64_t{40})) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_sp_vec_tail(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), acc));
  }
}

/// Scan all stores and loads of `[rbp+off]` in `v`, verifying every load is `(2 d 5 off) (23 d B)` with same `B`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_scan_slot_uses(auto v, auto i, auto n, auto lt_m, auto off, auto sidx, auto scnt, auto base_r, auto lcnt) {
  if (i >= n) {
    return al_list(sidx, scnt, base_r, lcnt);
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == off)) {
      return xa_be_x64_sp_scan_slot_uses(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        lt_m,
        off,
        i,
        al_fx_add(scnt, int64_t{1}),
        base_r,
        lcnt
      );
    } else if ((op == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == off)) {
      return nullptr;
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) == off)) {
      if (al_fx_add(i, int64_t{1}) >= n) {
        return nullptr;
      } else {
        const auto nxt = al_vec_ref(v, al_fx_add(i, int64_t{1}));
        const auto d = al_head(al_tail(ins));
        const auto b = al_nth(int64_t{2}, nxt);
        if ((al_head(nxt) == int64_t{23}) &&
          (al_head(al_tail(nxt)) == d) &&
          (!(b == d)) &&
          ((b == int64_t{3}) ||
            (b == int64_t{12}) ||
            (b == int64_t{13}) ||
            (b == int64_t{14}) ||
            (b == int64_t{15})) &&
          ((base_r < int64_t{0}) || (base_r == b)) &&
          al_truthy(xa_be_x64_pp_flags_dead_p(
            xa_be_x64_sp_vec_tail(v, al_fx_add(i, int64_t{2}), n, nullptr),
            int64_t{40}
          ))) {
          return xa_be_x64_sp_scan_slot_uses(
            v,
            al_fx_add(i, int64_t{2}),
            n,
            lt_m,
            off,
            sidx,
            scnt,
            b,
            al_fx_add(lcnt, int64_t{1})
          );
        } else {
          return nullptr;
        }
      }
    } else {
      return xa_be_x64_sp_scan_slot_uses(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        lt_m,
        off,
        sidx,
        scnt,
        base_r,
        lcnt
      );
    }
  }
}

/// Collect eligible `'remat` / `'fold` plans across candidate spill offsets `ks` (`off -> plan`).
// local
[[nodiscard]] AlVal xa_be_x64_sp_collect_add_plans(auto ks, auto bad_m, auto cs_floor, auto v, auto n, auto lbl_m, auto lt_m, auto cs_cnt, auto cs_idx, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto off = al_head(ks);
    if ((off >= cs_floor) || al_has(bad_m, off)) {
      return xa_be_x64_sp_collect_add_plans(
        al_tail(ks),
        bad_m,
        cs_floor,
        v,
        n,
        lbl_m,
        lt_m,
        cs_cnt,
        cs_idx,
        acc
      );
    } else {
      const auto pl = xa_be_x64_sp_check_add_slot(v, n, lbl_m, lt_m, off, cs_cnt, cs_idx);
      return xa_be_x64_sp_collect_add_plans(
        al_tail(ks),
        bad_m,
        cs_floor,
        v,
        n,
        lbl_m,
        lt_m,
        cs_cnt,
        cs_idx,
        al_if(al_is_null(pl), [&]() { return acc; }, [&]() { return al_put(acc, off, pl); })
      );
    }
  }
}

/// Apply `'remat` and `'fold` plans (`off -> (list kind sidx base-r xr disp)`) to `v`, returning rewritten IR list.
// local
[[nodiscard]] AlVal xa_be_x64_sp_apply_add_plans(auto v, auto i, auto n, auto plans, auto sidx_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if (al_has(sidx_m, al_fx_add(i, int64_t{1}))) {
      const auto pl = al_get(sidx_m, al_fx_add(i, int64_t{1}));
      const auto kind = al_nth(int64_t{0}, pl);
      const auto sins = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      if (al_eq(kind, al_sym("remat"))) {
        return xa_be_x64_sp_apply_add_plans(v, al_fx_add(i, int64_t{2}), n, plans, sidx_m, acc);
      } else {
        return xa_be_x64_sp_apply_add_plans(
          v,
          al_fx_add(i, int64_t{2}),
          n,
          plans,
          sidx_m,
          al_cons(sins, al_cons(al_list(
            int64_t{148},
            al_head(al_tail(ins)),
            al_nth(int64_t{2}, pl),
            al_nth(int64_t{3}, pl),
            int64_t{0},
            al_nth(int64_t{4}, pl)
          ), acc))
        );
      }
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      al_has(plans, al_nth(int64_t{3}, ins))) {
      const auto pl = al_get(plans, al_nth(int64_t{3}, ins));
      const auto kind = al_nth(int64_t{0}, pl);
      const auto d = al_head(al_tail(ins));
      if (al_eq(kind, al_sym("remat"))) {
        return xa_be_x64_sp_apply_add_plans(
          v,
          al_fx_add(i, int64_t{2}),
          n,
          plans,
          sidx_m,
          al_cons(al_list(
            int64_t{148},
            d,
            al_nth(int64_t{2}, pl),
            al_nth(int64_t{3}, pl),
            int64_t{0},
            al_nth(int64_t{4}, pl)
          ), acc)
        );
      } else {
        return xa_be_x64_sp_apply_add_plans(
          v,
          al_fx_add(i, int64_t{2}),
          n,
          plans,
          sidx_m,
          al_cons(ins, acc)
        );
      }
    } else {
      return xa_be_x64_sp_apply_add_plans(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        plans,
        sidx_m,
        al_cons(ins, acc)
      );
    }
  }
}

/// Index `plans` by `sidx -> plan` for O(1) lookup at `(sidx - 1)`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_plans_by_sidx(auto ks, auto plans, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto pl = al_get(plans, al_head(ks));
    return xa_be_x64_sp_plans_by_sidx(al_tail(ks), plans, al_put(acc, al_nth(int64_t{1}, pl), pl));
  }
}

/// Rematerialize or base-fold single-def `[rbp+off]` spills whose every load immediately adds an entry-constant GPR.
// local
[[nodiscard]] AlVal xa_be_x64_remat_add_spills(auto ir) {
  const auto sp = xa_be_x64_fcs_split_pro(ir, nullptr);
  if (al_is_null(sp)) {
    return ir;
  } else {
    const auto saves = al_nth(int64_t{1}, sp);
    const auto sm = xa_be_x64_fcs_save_maps(saves, AlMap{}, AlMap{});
    const auto cs_floor = xa_be_x64_sp_min_off(saves, int64_t{-8});
    const auto scan = xa_be_x64_sp_scan_rbp(al_nth(int64_t{2}, sp), AlMap{}, AlMap{});
    if (al_is_null(scan)) {
      return ir;
    } else {
      const auto ix = xa_be_x64_sp_index_ir(al_nth(int64_t{2}, sp), int64_t{0}, AlMap{}, nullptr);
      const auto v = al_head(ix);
      const auto lbl_m = al_tail(ix);
      const auto n = al_len(v);
      const auto lt_m = xa_be_x64_pp_lbl_tails(al_nth(int64_t{2}, sp), AlMap{});
      const auto cd = xa_be_x64_sp_cs_defs(v, int64_t{0}, n, al_tail(sm), AlMap{}, AlMap{});
      const auto plans = xa_be_x64_sp_collect_add_plans(
        al_map_keys(al_tail(scan)),
        al_head(scan),
        cs_floor,
        v,
        n,
        lbl_m,
        lt_m,
        al_head(cd),
        al_tail(cd),
        AlMap{}
      );
      if (al_len(plans) == int64_t{0}) {
        return ir;
      } else {
        const auto sidx_m = xa_be_x64_sp_plans_by_sidx(al_map_keys(plans), plans, AlMap{});
        const auto nb = xa_be_x64_sp_apply_add_plans(v, int64_t{0}, n, plans, sidx_m, nullptr);
        return xa_rev_prepend(al_nth(int64_t{0}, sp), nb);
      }
    }
  }
}

/// Minimum negative rbp offset among prologue `saves`, or `cur` when empty.
// local
[[nodiscard]] AlVal xa_be_x64_sp_min_off(auto saves, auto cur) {
  if (al_is_null(saves)) {
    return cur;
  } else {
    const auto o = al_head(al_head(saves));
    return xa_be_x64_sp_min_off(
      al_tail(saves),
      al_if((o < cur), [&]() { return o; }, [&]() { return cur; })
    );
  }
}

/// Extract `(hdr . sub-k)` from reversed prologue prefix `pro-rev`, or nil when not an NHR `sub rsp, K` prologue.
// local
[[nodiscard]] AlVal xa_be_x64_sp_pro_nhr_info(auto pro_rev, auto hdr, auto sub_k) {
  if (al_is_null(pro_rev)) {
    if (al_is_int(hdr) &&
      ((hdr & int64_t{-256}) == int64_t{1515870720}) &&
      al_is_int(sub_k) &&
      (sub_k >= int64_t{48})) {
      return al_cons(hdr, sub_k);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(pro_rev);
    const auto op = al_head(ins);
    if (op == int64_t{20}) {
      return xa_be_x64_sp_pro_nhr_info(al_tail(pro_rev), al_nth(int64_t{1}, ins), sub_k);
    } else if ((op == int64_t{12}) &&
      (al_nth(int64_t{1}, ins) == int64_t{4}) &&
      al_is_int(al_nth(int64_t{2}, ins))) {
      return xa_be_x64_sp_pro_nhr_info(al_tail(pro_rev), hdr, al_nth(int64_t{2}, ins));
    } else {
      return xa_be_x64_sp_pro_nhr_info(al_tail(pro_rev), hdr, sub_k);
    }
  }
}

/// Verify every `(21)` (`ret`) in framed body `xs` is directly preceded by `(1 4 5) (19 5)`, with zero indirect jumps
/// (`op 60`) and zero external non-noreturn `op 7`/`8` tail-jumps.
// local
[[nodiscard]] AlVal xa_be_x64_sp_all_framed_rets_p(auto xs, auto lbl_m, auto prev2, auto prev1) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{60}) {
      return nullptr;
    } else if (((op == int64_t{7}) || (op == int64_t{8})) &&
      (!(al_has(lbl_m, al_nth(int64_t{1}, ins)))) &&
      (!(al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))))) {
      return nullptr;
    } else if ((op == int64_t{21}) &&
      (!(al_equal(prev2, sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
        al_equal(prev1, sexp(int64_t{19}, int64_t{5}))))) {
      return nullptr;
    } else {
      return xa_be_x64_sp_all_framed_rets_p(al_tail(xs), lbl_m, prev1, ins);
    }
  }
}

/// BFS from index 0 proving zero load `(2 _ 5 off)` is reachable before a store `(3/142 5 off _)`.
/// Fails closed on indirect control flow (`op 59`/`60`) or inline data (`46..49`).
// local
[[nodiscard]] AlVal xa_be_x64_sp_def_before_use_p(auto v, auto n, auto lbl_m, auto off, auto work, auto vis) {
  if (al_is_null(work)) {
    return true;
  } else {
    const auto i = al_head(work);
    const auto rest = al_tail(work);
    if ((i < int64_t{0}) || (i >= n) || al_has(vis, i)) {
      return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis);
    } else {
      const auto vis1 = al_put(vis, i, true);
      const auto ins = al_vec_ref(v, i);
      const auto op = al_head(ins);
      if ((op == int64_t{2}) &&
        (al_nth(int64_t{2}, ins) == int64_t{5}) &&
        (al_nth(int64_t{3}, ins) == off)) {
        return nullptr;
      } else if ((op == int64_t{60}) ||
        (op == int64_t{59}) ||
        (op == int64_t{46}) ||
        (op == int64_t{47}) ||
        (op == int64_t{48}) ||
        (op == int64_t{49})) {
        return nullptr;
      } else if (((op == int64_t{3}) || (op == int64_t{142})) &&
        (al_nth(int64_t{1}, ins) == int64_t{5}) &&
        (al_nth(int64_t{2}, ins) == off)) {
        return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1);
      } else if (op == int64_t{21}) {
        return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1);
      } else if (((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) &&
        al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
        return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1);
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        const auto tgt = al_if(al_has(lbl_m, al_nth(int64_t{1}, ins)), [&]() { return al_get(lbl_m, al_nth(int64_t{1}, ins)); }, [&]() { return int64_t{-1}; });
        if (tgt < int64_t{0}) {
          return nullptr;
        } else {
          return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, al_cons(tgt, rest), vis1);
        }
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto tgt = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
          return xa_be_x64_sp_def_before_use_p(
            v,
            n,
            lbl_m,
            off,
            al_cons(al_fx_add(i, int64_t{1}), rest),
            vis1
          );
        } else if (al_has(lbl_m, tgt)) {
          return xa_be_x64_sp_def_before_use_p(
            v,
            n,
            lbl_m,
            off,
            al_cons(al_get(lbl_m, tgt), al_cons(al_fx_add(i, int64_t{1}), rest)),
            vis1
          );
        } else {
          return nullptr;
        }
      } else {
        return xa_be_x64_sp_def_before_use_p(
          v,
          n,
          lbl_m,
          off,
          al_cons(al_fx_add(i, int64_t{1}), rest),
          vis1
        );
      }
    }
  }
}

/// First unused 8-byte save slot in `(-16 -24 -32 -40 -48)` absent from `used-offs` and within `sub-k`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_free_save_slot(auto cands, auto used_offs, auto min_off) {
  if (al_is_null(cands)) {
    return nullptr;
  } else if ((al_head(cands) >= min_off) && (!(al_has(used_offs, al_head(cands))))) {
    return al_head(cands);
  } else {
    return xa_be_x64_sp_free_save_slot(al_tail(cands), used_offs, min_off);
  }
}

/// Pick the highest-access clean spill slot `off < -48` with `>= 4` accesses and def-before-use proven.
// local
[[nodiscard]] AlVal xa_be_x64_sp_pick_hot_slot(auto ks, auto bad_m, auto offs_m, auto v, auto n, auto lbl_m, auto best_off, auto best_cnt) {
  if (al_is_null(ks)) {
    return best_off;
  } else {
    const auto off = al_head(ks);
    const auto cnt = al_get(offs_m, off);
    if ((off < int64_t{-48}) &&
      (!(al_has(bad_m, off))) &&
      (cnt >= int64_t{4}) &&
      (cnt > best_cnt) &&
      al_truthy(xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, sexp(int64_t{0}), AlMap{}))) {
      return xa_be_x64_sp_pick_hot_slot(al_tail(ks), bad_m, offs_m, v, n, lbl_m, off, cnt);
    } else {
      return xa_be_x64_sp_pick_hot_slot(al_tail(ks), bad_m, offs_m, v, n, lbl_m, best_off, best_cnt);
    }
  }
}

/// Rewrite body replacing `[rbp+off]` accesses with free callee-saved GPR `reg` and inserting `(2 reg 5 save-off)`
/// before every `(1 4 5) (19 5) (21)` epilogue.
// local
[[nodiscard]] AlVal xa_be_x64_sp_rewrite_body(auto xs, auto off, auto reg, auto save_off, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_head(al_tail(xs)), sexp(int64_t{19}, int64_t{5})) &&
      al_is_pair(al_tail(al_tail(xs))) &&
      al_equal(al_head(al_tail(al_tail(xs))), sexp(int64_t{21}))) {
      return xa_be_x64_sp_rewrite_body(
        al_tail(al_tail(al_tail(xs))),
        off,
        reg,
        save_off,
        al_cons(sexp(int64_t{21}), al_cons(sexp(int64_t{19}, int64_t{5}), al_cons(sexp(int64_t{1}, int64_t{4}, int64_t{5}), al_cons(al_list(int64_t{2}, reg, int64_t{5}, save_off), acc))))
      );
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_nth(int64_t{3}, ins) == off)) {
      const auto d = al_head(al_tail(ins));
      return xa_be_x64_sp_rewrite_body(
        al_tail(xs),
        off,
        reg,
        save_off,
        al_if((d == reg), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{1}, d, reg), acc); })
      );
    } else if ((op == int64_t{3}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == off)) {
      const auto s = al_nth(int64_t{3}, ins);
      return xa_be_x64_sp_rewrite_body(
        al_tail(xs),
        off,
        reg,
        save_off,
        al_if((s == reg), [&]() { return acc; }, [&]() { return al_cons(al_list(int64_t{1}, reg, s), acc); })
      );
    } else if ((op == int64_t{142}) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == off)) {
      const auto k = al_nth(int64_t{3}, ins);
      return xa_be_x64_sp_rewrite_body(
        al_tail(xs),
        off,
        reg,
        save_off,
        al_cons(al_if((al_equal(k, int64_t{0}) && al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(xs), int64_t{16}))), [&]() { return al_list(int64_t{163}, reg, reg); }, [&]() { return al_list(int64_t{4}, reg, k); }), acc)
      );
    } else {
      return xa_be_x64_sp_rewrite_body(al_tail(xs), off, reg, save_off, al_cons(ins, acc));
    }
  }
}

/// Patch reversed prologue prefix updating `(20 hdr)` to `new-hdr` and appending `(3 5 save-off reg)`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_patch_pro(auto pro_rev, auto new_hdr, auto save_off, auto reg, auto acc) {
  if (al_is_null(pro_rev)) {
    return al_cons(al_list(int64_t{3}, int64_t{5}, save_off, reg), al_reverse(acc));
  } else {
    const auto ins = al_head(pro_rev);
    return xa_be_x64_sp_patch_pro(
      al_tail(pro_rev),
      new_hdr,
      save_off,
      reg,
      al_cons(al_if((al_head(ins) == int64_t{20}), [&]() { return al_list(int64_t{20}, new_hdr); }, [&]() { return ins; }), acc)
    );
  }
}

/// Map GPR id in `{3, 12, 13, 14, 15}` to its NHR name string.
// local
[[nodiscard]] AlVal xa_be_x64_sp_cs_name(auto r) {
  if (r == int64_t{3}) {
    return "rbx";
  } else if (r == int64_t{12}) {
    return "r12";
  } else if (r == int64_t{13}) {
    return "r13";
  } else if (r == int64_t{14}) {
    return "r14";
  } else if (r == int64_t{15}) {
    return "r15";
  } else {
    return nullptr;
  }
}

/// Convert prologue `(off . r)` saves plus `(save-off . reg)` to `(reg-name . off)` pairs for `xa-be-x64-nhr-hdr-tag`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_saves_to_named(auto saves, auto acc) {
  if (al_is_null(saves)) {
    return acc;
  } else {
    const auto sv = al_head(saves);
    return xa_be_x64_sp_saves_to_named(
      al_tail(saves),
      al_cons(al_cons(xa_be_x64_sp_cs_name(al_tail(sv)), al_head(sv)), acc)
    );
  }
}

/// Cleanup immediate register copies introduced by spill promotion into `reg` (e.g. `mov reg, r11; mov [b+d], r11`).
// local
[[nodiscard]] AlVal xa_be_x64_sp_cleanup_reg(auto xs, auto reg, auto lt_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{2}) &&
      (!(al_head(al_tail(ins)) == reg)) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      al_is_pair(r1) &&
      al_equal(al_head(r1), al_list(int64_t{1}, reg, al_head(al_tail(ins)))) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_p(al_head(al_tail(ins)), al_tail(r1), lt_m, int64_t{12}))) {
      return xa_be_x64_sp_cleanup_reg(
        al_tail(r1),
        reg,
        lt_m,
        al_cons(al_list(int64_t{2}, reg, al_nth(int64_t{2}, ins), al_nth(int64_t{3}, ins)), acc)
      );
    } else if (al_equal(ins, al_list(int64_t{1}, int64_t{11}, reg)) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{3}) &&
      (al_nth(int64_t{3}, al_head(r1)) == int64_t{11}) &&
      (!(al_nth(int64_t{1}, al_head(r1)) == int64_t{11})) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_p(int64_t{11}, al_tail(r1), lt_m, int64_t{12}))) {
      return xa_be_x64_sp_cleanup_reg(
        al_tail(r1),
        reg,
        lt_m,
        al_cons(al_list(
          int64_t{3},
          al_nth(int64_t{1}, al_head(r1)),
          al_nth(int64_t{2}, al_head(r1)),
          reg
        ), acc)
      );
    } else if ((op == int64_t{1}) &&
      (al_nth(int64_t{2}, ins) == reg) &&
      (!(al_head(al_tail(ins)) == reg)) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{23}) || (al_head(al_head(r1)) == int64_t{11})) &&
      (al_head(al_tail(al_head(r1))) == al_head(al_tail(ins))) &&
      ((al_head(al_head(r1)) == int64_t{11}) ||
        (!(al_nth(int64_t{2}, al_head(r1)) == al_head(al_tail(ins))))) &&
      al_is_pair(al_tail(r1)) &&
      al_equal(al_head(al_tail(r1)), al_list(int64_t{1}, reg, al_head(al_tail(ins)))) &&
      al_truthy(xa_be_x64_pp_overwrites_soon_p(
        al_head(al_tail(ins)),
        al_tail(al_tail(r1)),
        lt_m,
        int64_t{12}
      ))) {
      return xa_be_x64_sp_cleanup_reg(
        al_tail(al_tail(r1)),
        reg,
        lt_m,
        al_cons(al_list(al_head(al_head(r1)), reg, al_nth(int64_t{2}, al_head(r1))), acc)
      );
    } else {
      return xa_be_x64_sp_cleanup_reg(r1, reg, lt_m, al_cons(ins, acc));
    }
  }
}

/// Find the first completely unused callee-saved GPR in `cands` absent from `used-mask`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_find_free_cs(auto cands, auto used_mask) {
  if (al_is_null(cands)) {
    return nullptr;
  } else if ((used_mask & al_shl(int64_t{1}, al_head(cands))) == int64_t{0}) {
    return al_head(cands);
  } else {
    return xa_be_x64_sp_find_free_cs(al_tail(cands), used_mask);
  }
}

/// Collect bitmask of callee-saved GPRs referenced in framed body `xs` (ignoring frame-pointer push/pop/mov).
// local
[[nodiscard]] AlVal xa_be_x64_sp_used_cs_mask(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    if (al_equal(ins, sexp(int64_t{18}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{19}, int64_t{5})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) ||
      al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) ||
      (al_head(ins) == int64_t{20})) {
      return xa_be_x64_sp_used_cs_mask(al_tail(xs), acc);
    } else {
      return xa_be_x64_sp_used_cs_mask(al_tail(xs), (acc | xa_be_x64_crf_ins_cs_mask(ins)));
    }
  }
}

/// Collect bitmask of callee-saved GPRs already saved in prologue `saves` (`(off . reg)` pairs).
// local
[[nodiscard]] AlVal xa_be_x64_sp_saves_mask(auto saves, auto acc) {
  if (al_is_null(saves)) {
    return acc;
  } else {
    return xa_be_x64_sp_saves_mask(
      al_tail(saves),
      (acc | al_shl(int64_t{1}, al_tail(al_head(saves))))
    );
  }
}

/// Promote the hottest clean def-before-use `[rbp+off]` spill slot into a completely unused NHR callee-saved GPR.
// local
[[nodiscard]] AlVal xa_be_x64_promote_one_spill(auto ir) {
  const auto sp = xa_be_x64_fcs_split_pro(ir, nullptr);
  if (al_is_null(sp)) {
    return ir;
  } else {
    const auto pro_rev = al_nth(int64_t{0}, sp);
    const auto saves = al_nth(int64_t{1}, sp);
    const auto body = al_nth(int64_t{2}, sp);
    const auto nhr_info = xa_be_x64_sp_pro_nhr_info(pro_rev, nullptr, nullptr);
    const auto ix = xa_be_x64_sp_index_ir(body, int64_t{0}, AlMap{}, nullptr);
    if (al_is_null(nhr_info) ||
      (!(al_truthy(xa_be_x64_sp_all_framed_rets_p(body, al_tail(ix), nullptr, nullptr))))) {
      return ir;
    } else {
      const auto used_cs = xa_be_x64_sp_used_cs_mask(body, xa_be_x64_sp_saves_mask(saves, int64_t{0}));
      const auto free_r = xa_be_x64_sp_find_free_cs(
        sexp(int64_t{13}, int64_t{12}, int64_t{3}, int64_t{14}, int64_t{15}),
        used_cs
      );
      if (al_is_null(free_r)) {
        return ir;
      } else {
        const auto scan = xa_be_x64_sp_scan_rbp(body, AlMap{}, AlMap{});
        if (al_is_null(scan)) {
          return ir;
        } else {
          const auto sm = xa_be_x64_fcs_save_maps(saves, AlMap{}, AlMap{});
          const auto used_offs = xa_be_x64_sp_merge_keys(al_map_keys(al_tail(scan)), al_tail(sm));
          const auto save_off = xa_be_x64_sp_free_save_slot(
            sexp(int64_t{-16}, int64_t{-24}, int64_t{-32}, int64_t{-40}, int64_t{-48}),
            used_offs,
            al_fx_sub(int64_t{-8}, al_tail(nhr_info))
          );
          if (al_is_null(save_off)) {
            return ir;
          } else {
            const auto hot_off = xa_be_x64_sp_pick_hot_slot(
              al_map_keys(al_tail(scan)),
              al_head(scan),
              al_tail(scan),
              al_head(ix),
              al_len(al_head(ix)),
              al_tail(ix),
              nullptr,
              int64_t{0}
            );
            if (al_is_null(hot_off)) {
              return ir;
            } else {
              const auto nsaves = al_cons(al_cons(save_off, free_r), saves);
              const auto new_hdr = xa_be_x64_nhr_hdr_tag(xa_be_x64_sp_saves_to_named(nsaves, nullptr));
              const auto npro_rev = xa_be_x64_sp_patch_pro(pro_rev, new_hdr, save_off, free_r, nullptr);
              const auto nb0 = xa_be_x64_sp_rewrite_body(body, hot_off, free_r, save_off, nullptr);
              const auto nb1 = xa_be_x64_sp_cleanup_reg(nb0, free_r, xa_be_x64_pp_lbl_tails(nb0, AlMap{}), nullptr);
              return xa_rev_prepend(npro_rev, nb1);
            }
          }
        }
      }
    }
  }
}

/// Insert every key of list `ks` into map `m` with value `t`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_merge_keys(auto ks, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_be_x64_sp_merge_keys(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Maximum numeric local label in `xs` (used to mint guaranteed-fresh local labels without `cmod`).
// local
[[nodiscard]] AlVal xa_be_x64_sp_max_lbl(auto xs, auto cur) {
  if (al_is_null(xs)) {
    return cur;
  } else {
    const auto ins = al_head(xs);
    return xa_be_x64_sp_max_lbl(
      al_tail(xs),
      [&]() -> AlVal {
        if ((al_head(ins) == int64_t{0}) &&
          al_is_int(al_nth(int64_t{1}, ins)) &&
          (al_nth(int64_t{1}, ins) > cur)) {
          return al_nth(int64_t{1}, ins);
        } else {
          return cur;
        }
      }()
    );
  }
}

/// True when `xs` starts with a straight-line noreturn trap jump/call `(5/6 "ne" L_trap)` where `L_trap` jumps
/// directly to a noreturn runtime trap (`rt_prim_oob`, etc.).
// local
[[nodiscard]] AlVal xa_be_x64_sp_trap_lbl_p(auto lbl, auto lt_m) {
  if (al_truthy(xa_be_x64_noreturn_rt_p(lbl))) {
    return true;
  } else if (!(al_has(lt_m, lbl))) {
    return nullptr;
  } else {
    const auto tail = al_get(lt_m, lbl);
    return al_and(
      al_is_pair(tail),
      [&]() -> AlVal {
        return al_and(
          ((al_head(al_head(tail)) == int64_t{7}) || (al_head(al_head(tail)) == int64_t{9})),
          [&]() -> AlVal {
            return xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, al_head(tail)));
          }
        );
      }
    );
  }
}

/// Bitmask of callee-saved GPRs in `rs` whose total non-epilogue def count in `cs-cnt` is exactly 1.
// local
[[nodiscard]] AlVal xa_be_x64_sp_single_cs_mask(auto cs_cnt, auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    const auto r = al_head(rs);
    return xa_be_x64_sp_single_cs_mask(
      cs_cnt,
      al_tail(rs),
      al_if((al_has(cs_cnt, r) && (al_get(cs_cnt, r) == int64_t{1})), [&]() { return (acc | al_shl(int64_t{1}, r)); }, [&]() { return acc; })
    );
  }
}

/// Collect `(cs . mask)` alignment checks `(13 r K) (5/6 "ne" L_trap)` proven in the straight-line entry block
/// ONLY after `cs`'s unique def (`single-m`) has already executed (`seen-def`), or via an unmodified `src -> cs` copy.
// local
[[nodiscard]] AlVal xa_be_x64_sp_entry_tests(auto xs, auto lt_m, auto single_m, auto seen_def, auto src_of_cs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{0}) {
      return acc;
    } else if ((op == int64_t{1}) &&
      (!(al_head(al_tail(ins)) == al_nth(int64_t{2}, ins))) &&
      (!((single_m & al_shl(int64_t{1}, al_head(al_tail(ins)))) == int64_t{0}))) {
      const auto cs = al_head(al_tail(ins));
      const auto src = al_nth(int64_t{2}, ins);
      const auto cb = al_shl(int64_t{1}, cs);
      const auto sm1 = al_put(xa_be_x64_sp_drop_src_map(al_map_keys(src_of_cs), cb, src_of_cs), src, cs);
      return xa_be_x64_sp_entry_tests(r1, lt_m, single_m, (seen_def | cb), sm1, acc);
    } else if ((op == int64_t{13}) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{5}) || (al_head(al_head(r1)) == int64_t{6})) &&
      al_equal(al_head(al_tail(al_head(r1))), "ne") &&
      al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(int64_t{2}, al_head(r1)), lt_m))) {
      const auto r = al_head(al_tail(ins));
      const auto k = al_nth(int64_t{2}, ins);
      const auto cs = [&]() -> AlVal {
        if (!((seen_def & al_shl(int64_t{1}, r)) == int64_t{0})) {
          return r;
        } else if (al_has(src_of_cs, r)) {
          return al_get(src_of_cs, r);
        } else {
          return int64_t{-1};
        }
      }();
      return xa_be_x64_sp_entry_tests(
        al_tail(r1),
        lt_m,
        single_m,
        seen_def,
        src_of_cs,
        al_if((cs >= int64_t{0}), [&]() { return al_put(acc, cs, (al_if(al_has(acc, cs), [&]() { return al_get(acc, cs); }, [&]() { return int64_t{0}; }) | k)); }, [&]() { return acc; })
      );
    } else if ((op == int64_t{7}) ||
      (op == int64_t{8}) ||
      (op == int64_t{9}) ||
      (op == int64_t{21}) ||
      (op == int64_t{59}) ||
      (op == int64_t{60})) {
      return acc;
    } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
      (!(al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(int64_t{2}, ins), lt_m))))) {
      return acc;
    } else {
      const auto dm = xa_be_x64_ext_def_mask(ins);
      return xa_be_x64_sp_entry_tests(
        r1,
        lt_m,
        single_m,
        (seen_def | (dm & single_m)),
        xa_be_x64_sp_drop_src_map(al_map_keys(src_of_cs), dm, src_of_cs),
        acc
      );
    }
  }
}

/// Drop any `src -> cs` entry in `m` whose `src` register is overwritten by `dm`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_drop_src_map(auto ks, auto dm, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    const auto k = al_head(ks);
    return xa_be_x64_sp_drop_src_map(
      al_tail(ks),
      dm,
      al_if(((dm & al_shl(int64_t{1}, k)) == int64_t{0}), [&]() { return m; }, [&]() { return al_del(m, k); })
    );
  }
}

/// Drop dominated redundant `(13 cs K) (5/6 "ne" L_trap)` alignment checks after entry when `(proven & K) == K`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_drop_dom_tests(auto xs, auto lt_m, auto proven, auto seen_lbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{0}) {
      return xa_be_x64_sp_drop_dom_tests(r1, lt_m, proven, true, al_cons(ins, acc));
    } else if (al_truthy(seen_lbl) &&
      (op == int64_t{13}) &&
      al_has(proven, al_head(al_tail(ins))) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      ((al_get(proven, al_head(al_tail(ins))) & al_nth(int64_t{2}, ins)) == al_nth(int64_t{2}, ins)) &&
      al_is_pair(r1) &&
      ((al_head(al_head(r1)) == int64_t{5}) || (al_head(al_head(r1)) == int64_t{6})) &&
      al_equal(al_head(al_tail(al_head(r1))), "ne") &&
      al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(int64_t{2}, al_head(r1)), lt_m)) &&
      al_truthy(xa_be_x64_pp_flags_dead_p(al_tail(r1), int64_t{16}))) {
      return xa_be_x64_sp_drop_dom_tests(al_tail(r1), lt_m, proven, seen_lbl, acc);
    } else {
      return xa_be_x64_sp_drop_dom_tests(r1, lt_m, proven, seen_lbl, al_cons(ins, acc));
    }
  }
}

/// Eliminate redundant post-entry `(test cs, K; jne trap)` checks already proved in the straight-line entry block.
// local
[[nodiscard]] AlVal xa_be_x64_drop_entry_dom_tests(auto ir) {
  const auto sp = xa_be_x64_fcs_split_pro(ir, nullptr);
  if (al_is_null(sp)) {
    return ir;
  } else {
    const auto body = al_nth(int64_t{2}, sp);
    const auto sm = xa_be_x64_fcs_save_maps(al_nth(int64_t{1}, sp), AlMap{}, AlMap{});
    const auto ix = xa_be_x64_sp_index_ir(body, int64_t{0}, AlMap{}, nullptr);
    const auto cd = xa_be_x64_sp_cs_defs(
      al_head(ix),
      int64_t{0},
      al_len(al_head(ix)),
      al_tail(sm),
      AlMap{},
      AlMap{}
    );
    const auto single_m = xa_be_x64_sp_single_cs_mask(
      al_head(cd),
      sexp(int64_t{3}, int64_t{12}, int64_t{13}, int64_t{14}, int64_t{15}),
      int64_t{0}
    );
    const auto lt_m = xa_be_x64_pp_lbl_tails(body, AlMap{});
    const auto proven = xa_be_x64_sp_entry_tests(body, lt_m, single_m, int64_t{0}, AlMap{}, AlMap{});
    if (al_len(proven) == int64_t{0}) {
      return ir;
    } else {
      return xa_rev_prepend(
        al_nth(int64_t{0}, sp),
        xa_be_x64_sp_drop_dom_tests(body, lt_m, proven, nullptr, nullptr)
      );
    }
  }
}

/// True when `(0 lbl)` appears somewhere ahead in `xs` (ensures forward-only diamond threading).
// local
[[nodiscard]] AlVal xa_be_x64_sp_lbl_ahead_p(auto lbl, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if ((al_head(al_head(xs)) == int64_t{0}) && al_equal(al_nth(int64_t{1}, al_head(xs)), lbl)) {
    return true;
  } else {
    return xa_be_x64_sp_lbl_ahead_p(lbl, al_tail(xs));
  }
}

/// Thread a fast-path diamond branch past `L_join`'s identical re-test to a fresh label when `d2`, `tmp`, and flags die.
// local
[[nodiscard]] AlVal xa_be_x64_sp_thread_diamond(auto xs, auto lt_m, auto next_lbl, auto ins_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{0}) && al_has(ins_m, al_nth(int64_t{1}, ins))) {
      const auto nlbl = al_get(ins_m, al_nth(int64_t{1}, ins));
      const auto i1 = al_head(r1);
      const auto i2 = al_head(al_tail(r1));
      const auto i3 = al_head(al_tail(al_tail(r1)));
      const auto i4 = al_head(al_tail(al_tail(al_tail(r1))));
      const auto i5 = al_head(al_tail(al_tail(al_tail(al_tail(r1)))));
      const auto i6 = al_head(al_tail(al_tail(al_tail(al_tail(al_tail(r1))))));
      const auto tail = al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(r1))))));
      return xa_be_x64_sp_thread_diamond(
        tail,
        lt_m,
        next_lbl,
        al_del(ins_m, al_nth(int64_t{1}, ins)),
        al_cons(al_list(int64_t{0}, nlbl), al_cons(i6, al_cons(i5, al_cons(i4, al_cons(i3, al_cons(i2, al_cons(i1, al_cons(ins, acc))))))))
      );
    } else if ((op == int64_t{1}) &&
      al_is_pair(r1) &&
      (al_head(al_head(r1)) == int64_t{24}) &&
      (al_head(al_tail(al_head(r1))) == al_head(al_tail(ins))) &&
      al_is_pair(al_tail(r1)) &&
      (al_head(al_head(al_tail(r1))) == int64_t{31}) &&
      (al_head(al_tail(al_head(al_tail(r1)))) == al_head(al_tail(ins))) &&
      al_is_pair(al_tail(al_tail(r1))) &&
      (al_head(al_head(al_tail(al_tail(r1)))) == int64_t{3}) &&
      (al_nth(int64_t{1}, al_head(al_tail(al_tail(r1)))) == int64_t{5}) &&
      (al_nth(int64_t{3}, al_head(al_tail(al_tail(r1)))) == al_nth(int64_t{2}, al_head(r1))) &&
      al_is_pair(al_tail(al_tail(al_tail(r1)))) &&
      (al_head(al_head(al_tail(al_tail(al_tail(r1))))) == int64_t{10}) &&
      (al_head(al_tail(al_head(al_tail(al_tail(al_tail(r1)))))) == al_head(al_tail(ins))) &&
      al_is_pair(al_tail(al_tail(al_tail(al_tail(r1))))) &&
      ((al_head(al_head(al_tail(al_tail(al_tail(al_tail(r1)))))) == int64_t{5}) ||
        (al_head(al_head(al_tail(al_tail(al_tail(al_tail(r1)))))) == int64_t{6})) &&
      al_equal(al_head(al_tail(al_head(al_tail(al_tail(al_tail(al_tail(r1))))))), "l")) {
      const auto a = al_nth(int64_t{2}, ins);
      const auto b = al_nth(int64_t{2}, al_head(r1));
      const auto m = al_nth(int64_t{2}, al_head(al_tail(r1)));
      const auto off = al_nth(int64_t{2}, al_head(al_tail(al_tail(r1))));
      const auto k = al_nth(int64_t{2}, al_head(al_tail(al_tail(al_tail(r1)))));
      const auto jcc = al_head(al_tail(al_tail(al_tail(al_tail(r1)))));
      const auto ljoin = al_nth(int64_t{2}, jcc);
      const auto jt = [&]() -> AlVal {
        if ((!(a == b)) &&
          (!(a == al_head(al_tail(ins)))) &&
          (!(b == al_head(al_tail(ins)))) &&
          (!(a == int64_t{5})) &&
          (!(b == int64_t{5})) &&
          (!(al_has(ins_m, ljoin))) &&
          al_has(lt_m, ljoin) &&
          al_truthy(xa_be_x64_sp_lbl_ahead_p(ljoin, al_tail(al_tail(al_tail(al_tail(al_tail(r1)))))))) {
          return al_get(lt_m, ljoin);
        } else {
          return nullptr;
        }
      }();
      if (al_is_pair(jt) &&
        al_is_pair(al_tail(jt)) &&
        al_is_pair(al_tail(al_tail(jt))) &&
        al_is_pair(al_tail(al_tail(al_tail(jt)))) &&
        al_is_pair(al_tail(al_tail(al_tail(al_tail(jt))))) &&
        al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(jt)))))) &&
        al_truthy([&]() -> AlVal {
          const auto t1 = al_head(jt);
          const auto t2 = al_head(al_tail(jt));
          const auto t3 = al_head(al_tail(al_tail(jt)));
          const auto t4 = al_head(al_tail(al_tail(al_tail(jt))));
          const auto t5 = al_head(al_tail(al_tail(al_tail(al_tail(jt)))));
          const auto t6 = al_head(al_tail(al_tail(al_tail(al_tail(al_tail(jt))))));
          const auto after = al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(jt))))));
          return al_and(
            (al_head(t1) == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                (al_nth(int64_t{2}, t1) == a),
                [&]() -> AlVal {
                  return al_and(
                    (al_head(t2) == int64_t{2}),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{2}, t2) == int64_t{5}),
                        [&]() -> AlVal {
                          return al_and(
                            (al_nth(int64_t{3}, t2) == off),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_head(al_tail(t2)) == al_head(al_tail(t1)))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (al_head(t3) == int64_t{24}),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_head(al_tail(t3)) == al_head(al_tail(t1))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (al_nth(int64_t{2}, t3) == al_head(al_tail(t2))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (al_head(t4) == int64_t{31}),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (al_head(al_tail(t4)) == al_head(al_tail(t1))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_equal(al_nth(int64_t{2}, t4), m),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (al_head(t5) == int64_t{10}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (al_head(al_tail(t5)) == al_head(al_tail(t1))),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_equal(al_nth(int64_t{2}, t5), k),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        ((al_head(t6) == int64_t{5}) || (al_head(t6) == int64_t{6})),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            al_equal(al_head(al_tail(t6)), "ge"),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xa_be_x64_pp_overwrites_soon_p(al_head(al_tail(t1)), after, lt_m, int64_t{16}),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xa_be_x64_pp_overwrites_soon_p(al_head(al_tail(t2)), after, lt_m, int64_t{16}),
                                                                                    [&]() -> AlVal {
                                                                                      return xa_be_x64_pp_flags_dead_p(after, int64_t{16});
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
        }())) {
        const auto nlbl = next_lbl;
        return xa_be_x64_sp_thread_diamond(
          al_tail(al_tail(al_tail(al_tail(al_tail(r1))))),
          lt_m,
          al_fx_add(next_lbl, int64_t{1}),
          al_put(ins_m, ljoin, nlbl),
          al_cons(al_list(int64_t{5}, "l", nlbl), al_cons(al_head(al_tail(al_tail(al_tail(r1)))), al_cons(al_head(al_tail(al_tail(r1))), al_cons(al_head(al_tail(r1)), al_cons(al_head(r1), al_cons(ins, acc))))))
        );
      } else {
        return xa_be_x64_sp_thread_diamond(r1, lt_m, next_lbl, ins_m, al_cons(ins, acc));
      }
    } else {
      return xa_be_x64_sp_thread_diamond(r1, lt_m, next_lbl, ins_m, al_cons(ins, acc));
    }
  }
}

/// Exact CFG BFS proving GPR `r` is never read before being overwritten or returned from index `start` in `v`.
/// Fails closed on indirect control flow (`op 59`/`60`), inline data (`46..49`), and non-scratch regs at `ret`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_reg_dead_bfs(auto v, auto n, auto lbl_m, auto r, auto save_off_m, auto work, auto vis) {
  if (al_is_null(work)) {
    return true;
  } else {
    const auto i = al_head(work);
    const auto rest = al_tail(work);
    if ((i < int64_t{0}) || (i >= n) || al_has(vis, i)) {
      return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis);
    } else {
      const auto vis1 = al_put(vis, i, true);
      const auto ins = al_vec_ref(v, i);
      const auto op = al_head(ins);
      if ((op == int64_t{60}) ||
        (op == int64_t{59}) ||
        (op == int64_t{46}) ||
        (op == int64_t{47}) ||
        (op == int64_t{48}) ||
        (op == int64_t{49})) {
        return nullptr;
      } else if (op == int64_t{21}) {
        if ((r == int64_t{10}) || (r == int64_t{11})) {
          return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1);
        } else {
          return nullptr;
        }
      } else if (((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9})) &&
        al_truthy(xa_be_x64_noreturn_rt_p(al_nth(int64_t{1}, ins)))) {
        return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1);
      } else if ((op == int64_t{7}) || (op == int64_t{8})) {
        const auto tgt = al_if(al_has(lbl_m, al_nth(int64_t{1}, ins)), [&]() { return al_get(lbl_m, al_nth(int64_t{1}, ins)); }, [&]() { return int64_t{-1}; });
        if (tgt < int64_t{0}) {
          return nullptr;
        } else {
          return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, al_cons(tgt, rest), vis1);
        }
      } else if ((op == int64_t{5}) || (op == int64_t{6})) {
        const auto tgt = al_nth(int64_t{2}, ins);
        if (al_truthy(xa_be_x64_noreturn_rt_p(tgt))) {
          return xa_be_x64_sp_reg_dead_bfs(
            v,
            n,
            lbl_m,
            r,
            save_off_m,
            al_cons(al_fx_add(i, int64_t{1}), rest),
            vis1
          );
        } else if (al_has(lbl_m, tgt)) {
          return xa_be_x64_sp_reg_dead_bfs(
            v,
            n,
            lbl_m,
            r,
            save_off_m,
            al_cons(al_get(lbl_m, tgt), al_cons(al_fx_add(i, int64_t{1}), rest)),
            vis1
          );
        } else {
          return nullptr;
        }
      } else if (op == int64_t{9}) {
        if ((r == int64_t{3}) ||
          (r == int64_t{12}) ||
          (r == int64_t{13}) ||
          (r == int64_t{14}) ||
          (r == int64_t{15})) {
          return xa_be_x64_sp_reg_dead_bfs(
            v,
            n,
            lbl_m,
            r,
            save_off_m,
            al_cons(al_fx_add(i, int64_t{1}), rest),
            vis1
          );
        } else {
          return nullptr;
        }
      } else if (((op == int64_t{1}) ||
          (op == int64_t{2}) ||
          (op == int64_t{14}) ||
          (op == int64_t{38}) ||
          (op == int64_t{135}) ||
          (op == int64_t{143}) ||
          (op == int64_t{245}) ||
          (op == int64_t{261})) &&
        (al_head(al_tail(ins)) == r) &&
        (!(al_nth(int64_t{2}, ins) == r))) {
        return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1);
      } else if (((op == int64_t{40}) ||
          (op == int64_t{42}) ||
          (op == int64_t{44}) ||
          (op == int64_t{120}) ||
          (op == int64_t{148}) ||
          (op == int64_t{187}) ||
          (op == int64_t{246}) ||
          (op == int64_t{247})) &&
        (al_head(al_tail(ins)) == r) &&
        (!(al_nth(int64_t{2}, ins) == r)) &&
        (!(al_nth(int64_t{3}, ins) == r))) {
        return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1);
      } else if ((op == int64_t{4}) && (al_head(al_tail(ins)) == r)) {
        return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1);
      } else if (((op == int64_t{27}) || (op == int64_t{163})) &&
        (al_head(al_tail(ins)) == r) &&
        (al_nth(int64_t{2}, ins) == r)) {
        return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1);
      } else if (al_equal(ins, sexp(int64_t{1}, int64_t{4}, int64_t{5})) ||
        al_equal(ins, sexp(int64_t{19}, int64_t{5}))) {
        return xa_be_x64_sp_reg_dead_bfs(
          v,
          n,
          lbl_m,
          r,
          save_off_m,
          al_cons(al_fx_add(i, int64_t{1}), rest),
          vis1
        );
      } else if (!((xa_be_x64_crf_ins_cs_mask(ins) & al_shl(int64_t{1}, r)) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_x64_sp_reg_dead_bfs(
          v,
          n,
          lbl_m,
          r,
          save_off_m,
          al_cons(al_fx_add(i, int64_t{1}), rest),
          vis1
        );
      }
    }
  }
}

/// Fold dead-`X` LEA+store+add+LEA+store chains into `(136 r (D2-D1) c)`, plus local duplicate `[rbp+off]` reload and `add+lea` folding.
/// Clause (b) requires non-nil `bad-m` (proving zero `rbp`/`rsp` escapes) and `off` absent from `bad-m`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_post_polish(auto v, auto i, auto n, auto lbl_m, auto lt_m, auto bad_m, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = al_vec_ref(v, i);
    const auto op = al_head(ins);
    if ((op == int64_t{148}) &&
      (al_nth(int64_t{4}, ins) == int64_t{0}) &&
      (al_fx_add(i, int64_t{5}) < n) &&
      al_truthy([&]() -> AlVal {
        const auto r = al_head(al_tail(ins));
        const auto b = al_nth(int64_t{2}, ins);
        const auto x = al_nth(int64_t{3}, ins);
        const auto d1 = al_nth(int64_t{5}, ins);
        const auto st1 = al_vec_ref(v, al_fx_add(i, int64_t{1}));
        const auto addi = al_vec_ref(v, al_fx_add(i, int64_t{2}));
        const auto zro = al_vec_ref(v, al_fx_add(i, int64_t{3}));
        const auto lea2 = al_vec_ref(v, al_fx_add(i, int64_t{4}));
        const auto st2 = al_vec_ref(v, al_fx_add(i, int64_t{5}));
        return al_and(
          (al_head(st1) == int64_t{142}),
          [&]() -> AlVal {
            return al_and(
              (al_nth(int64_t{1}, st1) == r),
              [&]() -> AlVal {
                return al_and(
                  al_equal(al_nth(int64_t{2}, st1), int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      (al_head(addi) == int64_t{11}),
                      [&]() -> AlVal {
                        return al_and(
                          (al_head(al_tail(addi)) == x),
                          [&]() -> AlVal {
                            return al_and(
                              (al_head(zro) == int64_t{163}),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_head(al_tail(zro)) == al_nth(int64_t{2}, zro)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(al_head(al_tail(zro)) == r)),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (al_head(lea2) == int64_t{148}),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (al_head(al_tail(lea2)) == r),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  (al_nth(int64_t{4}, lea2) == int64_t{0}),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_equal(al_nth(int64_t{5}, lea2), int64_t{0}),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          (((al_nth(int64_t{2}, lea2) == x) && (al_nth(int64_t{3}, lea2) == b)) ||
                                                            ((al_nth(int64_t{2}, lea2) == b) && (al_nth(int64_t{3}, lea2) == x))),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              (al_head(st2) == int64_t{136}),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  (al_nth(int64_t{1}, st2) == r),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      al_equal(al_nth(int64_t{2}, st2), int64_t{0}),
                                                                      [&]() -> AlVal {
                                                                        return al_and(
                                                                          (al_nth(int64_t{3}, st2) == al_head(al_tail(zro))),
                                                                          [&]() -> AlVal {
                                                                            return al_and(
                                                                              (!(r == b)),
                                                                              [&]() -> AlVal {
                                                                                return al_and(
                                                                                  (!(r == x)),
                                                                                  [&]() -> AlVal {
                                                                                    return al_and(
                                                                                      ((x == int64_t{3}) ||
                                                                                        (x == int64_t{12}) ||
                                                                                        (x == int64_t{13}) ||
                                                                                        (x == int64_t{14}) ||
                                                                                        (x == int64_t{15})),
                                                                                      [&]() -> AlVal {
                                                                                        return al_and(
                                                                                          xa_be_x64_i32_fits((al_nth(int64_t{2}, addi) - d1)),
                                                                                          [&]() -> AlVal {
                                                                                            return al_and(
                                                                                              xa_be_x64_sp_reg_dead_bfs(
                                                                                                v,
                                                                                                n,
                                                                                                lbl_m,
                                                                                                x,
                                                                                                nullptr,
                                                                                                al_list(al_fx_add(i, int64_t{6})),
                                                                                                AlMap{}
                                                                                              ),
                                                                                              [&]() -> AlVal {
                                                                                                return [&]() -> AlVal {
                                                                                                  const auto tl = xa_be_x64_sp_vec_tail(v, al_fx_add(i, int64_t{6}), n, nullptr);
                                                                                                  return al_and(
                                                                                                    al_or(
                                                                                                      al_equal(al_nth(int64_t{2}, addi), d1),
                                                                                                      [&]() -> AlVal {
                                                                                                        return xa_be_x64_pp_overwrites_soon_p(r, tl, lt_m, int64_t{32});
                                                                                                      }
                                                                                                    ),
                                                                                                    [&]() -> AlVal {
                                                                                                      return xa_be_x64_pp_flags_dead_p(tl, int64_t{16});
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
      const auto r = al_head(al_tail(ins));
      const auto d1 = al_nth(int64_t{5}, ins);
      const auto st1 = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      const auto d2 = al_nth(int64_t{2}, al_vec_ref(v, al_fx_add(i, int64_t{2})));
      const auto zro = al_vec_ref(v, al_fx_add(i, int64_t{3}));
      return xa_be_x64_sp_post_polish(
        v,
        al_fx_add(i, int64_t{6}),
        n,
        lbl_m,
        lt_m,
        bad_m,
        al_cons(al_list(int64_t{136}, r, (d2 - d1), al_head(al_tail(zro))), al_cons(zro, al_cons(st1, al_cons(ins, acc))))
      );
    } else if ((!al_is_null(bad_m)) &&
      (op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      (al_fx_add(i, int64_t{5}) < n) &&
      al_truthy([&]() -> AlVal {
        const auto d = al_head(al_tail(ins));
        const auto off = al_nth(int64_t{3}, ins);
        const auto i1 = al_vec_ref(v, al_fx_add(i, int64_t{1}));
        const auto i2 = al_vec_ref(v, al_fx_add(i, int64_t{2}));
        const auto i3 = al_vec_ref(v, al_fx_add(i, int64_t{3}));
        const auto i4 = al_vec_ref(v, al_fx_add(i, int64_t{4}));
        const auto i5 = al_vec_ref(v, al_fx_add(i, int64_t{5}));
        return al_and(
          (!(al_has(bad_m, off))),
          [&]() -> AlVal {
            return al_and(
              (!(d == int64_t{11})),
              [&]() -> AlVal {
                return al_and(
                  (!(d == int64_t{4})),
                  [&]() -> AlVal {
                    return al_and(
                      (!(d == int64_t{5})),
                      [&]() -> AlVal {
                        return al_and(
                          (al_head(i1) == int64_t{31}),
                          [&]() -> AlVal {
                            return al_and(
                              (al_head(al_tail(i1)) == d),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_head(i2) == int64_t{2}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (al_nth(int64_t{2}, i2) == int64_t{5}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (!(al_head(al_tail(i2)) == d)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              (!(al_head(al_tail(i2)) == int64_t{11})),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  (al_head(i3) == int64_t{148}),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      (al_head(al_tail(i3)) == int64_t{11}),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          (al_nth(int64_t{3}, i3) == d),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              (!(al_nth(int64_t{2}, i3) == d)),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  (!(al_nth(int64_t{2}, i3) == int64_t{4})),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      (!(al_nth(int64_t{2}, i3) == int64_t{5})),
                                                                      [&]() -> AlVal {
                                                                        return al_and(
                                                                          (!(al_nth(int64_t{2}, i3) == int64_t{11})),
                                                                          [&]() -> AlVal {
                                                                            return al_and(
                                                                              (al_head(i4) == int64_t{144}),
                                                                              [&]() -> AlVal {
                                                                                return al_and(
                                                                                  (al_nth(int64_t{1}, i4) == int64_t{11}),
                                                                                  [&]() -> AlVal {
                                                                                    return al_and(
                                                                                      (al_nth(int64_t{3}, i4) == al_head(al_tail(i2))),
                                                                                      [&]() -> AlVal {
                                                                                        return al_and(
                                                                                          al_equal(i5, ins),
                                                                                          [&]() -> AlVal {
                                                                                            return xa_be_x64_pp_flags_dead_p(
                                                                                              xa_be_x64_sp_vec_tail(v, al_fx_add(i, int64_t{6}), n, nullptr),
                                                                                              int64_t{16}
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
      }())) {
      const auto d = al_head(al_tail(ins));
      const auto i1 = al_vec_ref(v, al_fx_add(i, int64_t{1}));
      const auto i2 = al_vec_ref(v, al_fx_add(i, int64_t{2}));
      const auto i3 = al_vec_ref(v, al_fx_add(i, int64_t{3}));
      const auto i4 = al_vec_ref(v, al_fx_add(i, int64_t{4}));
      return xa_be_x64_sp_post_polish(
        v,
        al_fx_add(i, int64_t{6}),
        n,
        lbl_m,
        lt_m,
        bad_m,
        al_cons(i4, al_cons(al_list(
          int64_t{148},
          int64_t{11},
          al_nth(int64_t{2}, i3),
          int64_t{11},
          al_nth(int64_t{4}, i3),
          al_nth(int64_t{5}, i3)
        ), al_cons(i2, al_cons(al_list(int64_t{31}, int64_t{11}, al_nth(int64_t{2}, i1)), al_cons(al_list(int64_t{1}, int64_t{11}, d), al_cons(ins, acc))))))
      );
    } else if ((op == int64_t{11}) &&
      (!(al_head(al_tail(ins)) == int64_t{4})) &&
      (!(al_head(al_tail(ins)) == int64_t{5})) &&
      (!(al_is_null(xa_be_x64_sp_try_add_lea_fold(v, i, n, lt_m))))) {
      const auto m = xa_be_x64_sp_try_add_lea_fold(v, i, n, lt_m);
      return xa_be_x64_sp_post_polish(
        v,
        al_tail(m),
        n,
        lbl_m,
        lt_m,
        bad_m,
        al_append(al_head(m), acc)
      );
    } else {
      return xa_be_x64_sp_post_polish(
        v,
        al_fx_add(i, int64_t{1}),
        n,
        lbl_m,
        lt_m,
        bad_m,
        al_cons(ins, acc)
      );
    }
  }
}

/// Scan up to 5 `r`-free ops after `(11 r imm1)` for `(148 r b r 0 imm2)` (folding `imm1` into the `lea` disp).
// local
[[nodiscard]] AlVal xa_be_x64_sp_try_add_lea_fold(auto v, auto i, auto n, auto lt_m) {
  const auto ins = al_vec_ref(v, i);
  const auto r = al_head(al_tail(ins));
  const auto imm1 = al_nth(int64_t{2}, ins);
  if (!(al_truthy(xa_be_x64_pp_flags_dead_p(
    xa_be_x64_sp_vec_tail(v, al_fx_add(i, int64_t{1}), n, nullptr),
    int64_t{16}
  )))) {
    return nullptr;
  } else {
    return xa_be_x64_sp_scan_add_lea(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      r,
      imm1,
      lt_m,
      int64_t{5},
      nullptr
    );
  }
}

/// Helper walk for `xa-be-x64-sp-try-add-lea-fold`.
// local
[[nodiscard]] AlVal xa_be_x64_sp_scan_add_lea(auto v, auto j, auto n, auto r, auto imm1, auto lt_m, int64_t fuel, auto acc) {
  if ((j >= n) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(v, j);
    const auto op = al_head(ins);
    if ((op == int64_t{148}) &&
      (al_head(al_tail(ins)) == r) &&
      (al_nth(int64_t{4}, ins) == int64_t{0}) &&
      (((al_nth(int64_t{3}, ins) == r) && (!(al_nth(int64_t{2}, ins) == r))) ||
        ((al_nth(int64_t{2}, ins) == r) && (!(al_nth(int64_t{3}, ins) == r)))) &&
      al_truthy([&]() -> AlVal {
        const auto b = al_if((al_nth(int64_t{3}, ins) == r), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); });
        const auto d2 = (imm1 + al_nth(int64_t{5}, ins));
        return al_and(
          xa_be_x64_i32_fits(d2),
          [&]() -> AlVal {
            return (!((b == int64_t{5}) && (d2 < int64_t{0})));
          }
        );
      }())) {
      const auto b = al_if((al_nth(int64_t{3}, ins) == r), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return al_nth(int64_t{3}, ins); });
      return al_cons(al_cons(al_list(int64_t{148}, r, b, r, int64_t{0}, (imm1 + al_nth(int64_t{5}, ins))), acc), al_fx_add(j, int64_t{1}));
    } else if (((op == int64_t{4}) || (op == int64_t{10}) || (op == int64_t{11}) || (op == int64_t{12})) &&
      (!(al_head(al_tail(ins)) == r))) {
      return xa_be_x64_sp_scan_add_lea(
        v,
        al_fx_add(j, int64_t{1}),
        n,
        r,
        imm1,
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else if ((op == int64_t{22}) &&
      (!(al_head(al_tail(ins)) == r)) &&
      (!(al_nth(int64_t{2}, ins) == r))) {
      return xa_be_x64_sp_scan_add_lea(
        v,
        al_fx_add(j, int64_t{1}),
        n,
        r,
        imm1,
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(int64_t{2}, ins), lt_m))) {
      return xa_be_x64_sp_scan_add_lea(
        v,
        al_fx_add(j, int64_t{1}),
        n,
        r,
        imm1,
        lt_m,
        al_fx_sub(fuel, int64_t{1}),
        al_cons(ins, acc)
      );
    } else {
      return nullptr;
    }
  }
}

/// Framed `no-tc`+`noguard` spill optimization: base-add remat/fold, free NHR cs promotion, redundant diamond threading,
/// entry-dominated alignment-check elision, and post-polish (dead-cs lea-delta, dup-reload, add+lea).
/// Fails closed if `ir` contains any indirect register jump (`op 60`).
[[nodiscard]] AlVal xa_be_x64_framed_raw_opt(auto ir, auto allow_p) {
  if (al_is_null(ir) || (!al_truthy(allow_p)) || al_truthy(xa_be_x64_ext_has_indirect_p(ir))) {
    return ir;
  } else {
    const auto ir1 = xa_be_x64_remat_add_spills(ir);
    const auto ir2 = xa_be_x64_promote_one_spill(ir1);
    const auto ir3 = xa_be_x64_drop_entry_dom_tests(ir2);
    const auto lt = xa_be_x64_pp_lbl_tails(ir3, AlMap{});
    const auto mx = al_fx_add(xa_be_x64_sp_max_lbl(ir3, int64_t{100000}), int64_t{1});
    const auto ir4 = xa_be_x64_sp_thread_diamond(ir3, lt, mx, AlMap{}, nullptr);
    const auto sp4 = xa_be_x64_fcs_split_pro(ir4, nullptr);
    const auto sc4 = al_if(al_is_null(sp4), [&]() { return nullptr; }, [&]() { return xa_be_x64_sp_scan_rbp(al_nth(int64_t{2}, sp4), AlMap{}, AlMap{}); });
    const auto bad4 = al_if(al_is_null(sc4), [&]() { return nullptr; }, [&]() { return al_head(sc4); });
    const auto ix = xa_be_x64_sp_index_ir(ir4, int64_t{0}, AlMap{}, nullptr);
    const auto lt4 = xa_be_x64_pp_lbl_tails(ir4, AlMap{});
    return xa_be_x64_sp_post_polish(
      al_head(ix),
      int64_t{0},
      al_len(al_head(ix)),
      al_tail(ix),
      lt4,
      bad4,
      nullptr
    );
  }
}

/// Fold `(23 d s)` (`add d, s`) into a directly following `[d+disp]` load or store as a scale-1 SIB op when `d` and flags die.
[[nodiscard]] AlVal xa_be_x64_lv_fold_add_sib(auto d, auto s, auto o0, auto l0) {
  if ((d == int64_t{4}) ||
    (d == int64_t{5}) ||
    (s == int64_t{4}) ||
    (s == int64_t{5}) ||
    (!((l0 & int64_t{65536}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto op0 = al_head(o0);
    const auto d_dead = ((l0 & al_shl(int64_t{1}, d)) == int64_t{0});
    if (((op0 == int64_t{11}) || (op0 == int64_t{12})) &&
      (al_nth(int64_t{1}, o0) == d) &&
      al_truthy([&]() -> AlVal {
        const auto dp = al_if((op0 == int64_t{11}), [&]() { return al_nth(int64_t{2}, o0); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, o0)); });
        return xa_be_x64_i32_fits(dp);
      }())) {
      return al_list(
        int64_t{148},
        d,
        d,
        s,
        int64_t{0},
        al_if((op0 == int64_t{11}), [&]() { return al_nth(int64_t{2}, o0); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, o0)); })
      );
    } else if ((op0 == int64_t{14}) &&
      (al_nth(int64_t{2}, o0) == d) &&
      ((al_nth(int64_t{1}, o0) == d) || al_truthy(d_dead)) &&
      (!(al_nth(int64_t{1}, o0) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, o0) == int64_t{5})) &&
      al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{3}, o0)))) {
      return al_list(int64_t{148}, al_nth(int64_t{1}, o0), d, s, int64_t{0}, al_nth(int64_t{3}, o0));
    } else if (((op0 == int64_t{2}) || (op0 == int64_t{38})) &&
      (al_nth(int64_t{2}, o0) == d) &&
      ((al_nth(int64_t{1}, o0) == d) || al_truthy(d_dead)) &&
      al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{3}, o0)))) {
      const auto nop = ((op0 == int64_t{2}) ? int64_t{187} : int64_t{40});
      const auto dp = al_nth(int64_t{3}, o0);
      if (dp == int64_t{0}) {
        return al_list(nop, al_nth(int64_t{1}, o0), d, s);
      } else {
        return al_list(nop, al_nth(int64_t{1}, o0), d, s, dp);
      }
    } else if (((op0 == int64_t{3}) || (op0 == int64_t{39})) &&
      (al_nth(int64_t{1}, o0) == d) &&
      al_truthy(d_dead) &&
      (!(al_nth(int64_t{3}, o0) == d)) &&
      al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, o0)))) {
      const auto nop = ((op0 == int64_t{3}) ? int64_t{188} : int64_t{41});
      const auto dp = al_nth(int64_t{2}, o0);
      if (dp == int64_t{0}) {
        return al_list(nop, d, s, al_nth(int64_t{3}, o0));
      } else {
        return al_list(nop, d, s, al_nth(int64_t{3}, o0), dp);
      }
    } else {
      return nullptr;
    }
  }
}

/// Fold `(34 a k)` (k in 1..3) into following `(23 d b)`, `(148 d b i 0 disp)`, or (k=3) `(187/188)` scaled SIB op.
[[nodiscard]] AlVal xa_be_x64_lv_fold_shl_add(auto a, auto k, auto o0, auto l0) {
  if ((!al_is_int(k)) ||
    (k < int64_t{1}) ||
    (k > int64_t{3}) ||
    (a == int64_t{4}) ||
    (a == int64_t{5}) ||
    (!((l0 & int64_t{65536}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto op0 = al_head(o0);
    const auto ad = ((l0 & al_shl(int64_t{1}, a)) == int64_t{0});
    if (op0 == int64_t{23}) {
      const auto d = al_nth(int64_t{1}, o0);
      const auto b = al_nth(int64_t{2}, o0);
      if ((d == int64_t{4}) ||
        (d == int64_t{5}) ||
        (b == int64_t{4}) ||
        (b == int64_t{5}) ||
        (d == b)) {
        return nullptr;
      } else if (d == a) {
        return al_list(int64_t{148}, a, b, a, k, int64_t{0});
      } else if ((b == a) && al_truthy(ad)) {
        return al_list(int64_t{148}, d, d, a, k, int64_t{0});
      } else {
        return nullptr;
      }
    } else if ((op0 == int64_t{148}) &&
      (al_nth(int64_t{4}, o0) == int64_t{0}) &&
      ((al_nth(int64_t{1}, o0) == a) || al_truthy(ad))) {
      const auto b = al_nth(int64_t{2}, o0);
      const auto ix = al_nth(int64_t{3}, o0);
      const auto other = [&]() -> AlVal {
        if ((ix == a) && (!(b == a))) {
          return b;
        } else if ((b == a) && (!(ix == a))) {
          return ix;
        } else {
          return int64_t{-1};
        }
      }();
      if ((other < int64_t{0}) || (other == int64_t{5})) {
        return nullptr;
      } else {
        return al_list(int64_t{148}, al_nth(int64_t{1}, o0), other, a, k, al_nth(int64_t{5}, o0));
      }
    } else if ((k == int64_t{3}) &&
      (op0 == int64_t{187}) &&
      ((al_nth(int64_t{1}, o0) == a) || al_truthy(ad))) {
      const auto b = al_nth(int64_t{2}, o0);
      const auto ix = al_nth(int64_t{3}, o0);
      const auto dp = xa_idx_disp(o0);
      const auto other = [&]() -> AlVal {
        if ((ix == a) && (!(b == a))) {
          return b;
        } else if ((b == a) && (!(ix == a))) {
          return ix;
        } else {
          return int64_t{-1};
        }
      }();
      if ((other < int64_t{0}) || (other == int64_t{5})) {
        return nullptr;
      } else if (dp == int64_t{0}) {
        return al_list(int64_t{44}, al_nth(int64_t{1}, o0), other, a);
      } else {
        return al_list(int64_t{44}, al_nth(int64_t{1}, o0), other, a, dp);
      }
    } else if ((k == int64_t{3}) &&
      (op0 == int64_t{188}) &&
      al_truthy(ad) &&
      (!(al_nth(int64_t{3}, o0) == a))) {
      const auto b = al_nth(int64_t{1}, o0);
      const auto ix = al_nth(int64_t{2}, o0);
      const auto dp = xa_idx_disp(o0);
      const auto other = [&]() -> AlVal {
        if ((ix == a) && (!(b == a))) {
          return b;
        } else if ((b == a) && (!(ix == a))) {
          return ix;
        } else {
          return int64_t{-1};
        }
      }();
      if ((other < int64_t{0}) || (other == int64_t{5})) {
        return nullptr;
      } else if (dp == int64_t{0}) {
        return al_list(int64_t{45}, other, a, al_nth(int64_t{3}, o0));
      } else {
        return al_list(int64_t{45}, other, a, al_nth(int64_t{3}, o0), dp);
      }
    } else {
      return nullptr;
    }
  }
}

/// Fold `(148 d b idx sc disp1)` into a directly following displacement add/lea or matching-scale SIB load/store.
[[nodiscard]] AlVal xa_be_x64_lv_fold_leasib(auto ins, auto o0, auto l0) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto b = al_nth(int64_t{2}, ins);
  const auto ix = al_nth(int64_t{3}, ins);
  const auto sc = al_nth(int64_t{4}, ins);
  const auto dp1 = al_nth(int64_t{5}, ins);
  const auto op0 = al_head(o0);
  const auto d_dead = ((l0 & al_shl(int64_t{1}, d)) == int64_t{0});
  if ((b == int64_t{5}) || (ix == int64_t{4}) || (ix == int64_t{5})) {
    return nullptr;
  } else if (((op0 == int64_t{11}) || (op0 == int64_t{12})) &&
    (al_nth(int64_t{1}, o0) == d) &&
    ((l0 & int64_t{65536}) == int64_t{0})) {
    const auto sum = (dp1 + al_if((op0 == int64_t{11}), [&]() { return al_nth(int64_t{2}, o0); }, [&]() { return al_fx_sub(int64_t{0}, al_nth(int64_t{2}, o0)); }));
    if (al_truthy(xa_be_x64_i32_fits(sum))) {
      return al_list(int64_t{148}, d, b, ix, sc, sum);
    } else {
      return nullptr;
    }
  } else if ((op0 == int64_t{14}) &&
    (al_nth(int64_t{2}, o0) == d) &&
    ((al_nth(int64_t{1}, o0) == d) || al_truthy(d_dead)) &&
    (!(al_nth(int64_t{1}, o0) == int64_t{4})) &&
    (!(al_nth(int64_t{1}, o0) == int64_t{5})) &&
    al_truthy(xa_be_x64_i32_fits((dp1 + al_nth(int64_t{3}, o0))))) {
    return al_list(int64_t{148}, al_nth(int64_t{1}, o0), b, ix, sc, (dp1 + al_nth(int64_t{3}, o0)));
  } else if (((op0 == int64_t{2}) ||
      (op0 == int64_t{38}) ||
      (op0 == int64_t{135}) ||
      (op0 == int64_t{245}) ||
      (op0 == int64_t{261})) &&
    (al_nth(int64_t{2}, o0) == d) &&
    ((al_nth(int64_t{1}, o0) == d) || al_truthy(d_dead)) &&
    al_truthy(xa_be_x64_i32_fits((dp1 + al_nth(int64_t{3}, o0))))) {
    const auto sum = (dp1 + al_nth(int64_t{3}, o0));
    const auto nop = [&]() -> AlVal {
      if ((op0 == int64_t{2}) && (sc == int64_t{3})) {
        return int64_t{44};
      } else if ((op0 == int64_t{2}) && (sc == int64_t{0})) {
        return int64_t{187};
      } else if ((op0 == int64_t{38}) && (sc == int64_t{0})) {
        return int64_t{40};
      } else if ((op0 == int64_t{245}) && (sc == int64_t{0})) {
        return int64_t{246};
      } else if ((op0 == int64_t{135}) && (sc == int64_t{2})) {
        return int64_t{42};
      } else if ((op0 == int64_t{135}) && (sc == int64_t{0})) {
        return int64_t{247};
      } else if ((op0 == int64_t{261}) && (sc == int64_t{2})) {
        return int64_t{120};
      } else {
        return int64_t{0};
      }
    }();
    if (nop == int64_t{0}) {
      return nullptr;
    } else if (sum == int64_t{0}) {
      return al_list(nop, al_nth(int64_t{1}, o0), b, ix);
    } else {
      return al_list(nop, al_nth(int64_t{1}, o0), b, ix, sum);
    }
  } else if (((op0 == int64_t{3}) || (op0 == int64_t{39}) || (op0 == int64_t{136})) &&
    (al_nth(int64_t{1}, o0) == d) &&
    al_truthy(d_dead) &&
    (!(al_nth(int64_t{3}, o0) == d)) &&
    al_truthy(xa_be_x64_i32_fits((dp1 + al_nth(int64_t{2}, o0))))) {
    const auto sum = (dp1 + al_nth(int64_t{2}, o0));
    const auto nop = [&]() -> AlVal {
      if ((op0 == int64_t{3}) && (sc == int64_t{3})) {
        return int64_t{45};
      } else if ((op0 == int64_t{3}) && (sc == int64_t{0})) {
        return int64_t{188};
      } else if ((op0 == int64_t{39}) && (sc == int64_t{0})) {
        return int64_t{41};
      } else if ((op0 == int64_t{136}) && (sc == int64_t{2})) {
        return int64_t{43};
      } else if ((op0 == int64_t{136}) && (sc == int64_t{0})) {
        return int64_t{248};
      } else {
        return int64_t{0};
      }
    }();
    if (nop == int64_t{0}) {
      return nullptr;
    } else if (sum == int64_t{0}) {
      return al_list(nop, b, ix, al_nth(int64_t{3}, o0));
    } else {
      return al_list(nop, b, ix, al_nth(int64_t{3}, o0), sum);
    }
  } else {
    return nullptr;
  }
}

/// Match 1..2 consecutive integer `jcc` ops whose targets keep `r` dead for `shl`+`cmp` chain elision.
// local
[[nodiscard]] AlVal xa_be_x64_lv_shl_cmp_jccs(auto r, auto xs, auto ls, auto lbl_to_bid, auto live_in_m, auto jn, auto acc) {
  if ((jn > int64_t{0}) &&
    al_is_pair(xs) &&
    al_truthy([&]() -> AlVal {
      const auto x = al_head(xs);
      return al_and(
        ((al_head(x) == int64_t{5}) || (al_head(x) == int64_t{6})),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, x)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto tin = xa_be_x64_lv_tgt_in(al_nth(int64_t{2}, x), lbl_to_bid, live_in_m);
                return ((tin >= int64_t{0}) && ((tin & al_shl(int64_t{1}, r)) == int64_t{0}));
              }();
            }
          );
        }
      );
    }())) {
    return xa_be_x64_lv_shl_cmp_jccs(
      r,
      al_tail(xs),
      al_tail(ls),
      lbl_to_bid,
      live_in_m,
      al_fx_sub(jn, int64_t{1}),
      al_cons(al_head(xs), acc)
    );
  } else {
    return al_list(acc, xs, ls);
  }
}

/// Match 1..8 `(10 r K_i)` + `jcc` comparisons right after zero-extended load + `shl r, k` (k in 1..3) with `r` dead at
/// every exit, returning `(list rev-rewritten live-after tail-out tail-lives)` or nil.
[[nodiscard]] AlVal xa_be_x64_lv_shl_cmp_chain(auto r, auto k, auto mask, auto xs, auto ls, auto lbl_to_bid, auto live_in_m, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    const auto lx = al_head(ls);
    if ((al_head(x) == int64_t{10}) &&
      (al_nth(int64_t{1}, x) == r) &&
      al_truthy([&]() -> AlVal {
        const auto imm = al_nth(int64_t{2}, x);
        return (al_is_int(imm) && (imm >= int64_t{0}) && ((imm & mask) == int64_t{0}));
      }())) {
      const auto ncmp = al_list(int64_t{10}, r, al_shr(al_nth(int64_t{2}, x), k));
      if ((lx & al_shl(int64_t{1}, r)) == int64_t{0}) {
        if (al_is_null(al_tail(xs)) ||
          (!((al_head(al_head(al_tail(xs))) == int64_t{5}) ||
            (al_head(al_head(al_tail(xs))) == int64_t{6}))) ||
          al_truthy(xa_be_x64_invertible_cc_p(al_nth(int64_t{1}, al_head(al_tail(xs)))))) {
          return al_list(al_cons(ncmp, acc), lx, al_tail(xs), al_tail(ls));
        } else {
          return nullptr;
        }
      } else {
        const auto jr = xa_be_x64_lv_shl_cmp_jccs(
          r,
          al_tail(xs),
          al_tail(ls),
          lbl_to_bid,
          live_in_m,
          int64_t{2},
          al_cons(ncmp, acc)
        );
        if (al_eq(al_nth(int64_t{1}, jr), al_tail(xs))) {
          return nullptr;
        } else {
          return xa_be_x64_lv_shl_cmp_chain(
            r,
            k,
            mask,
            al_nth(int64_t{1}, jr),
            al_nth(int64_t{2}, jr),
            lbl_to_bid,
            live_in_m,
            al_fx_sub(n, int64_t{1}),
            al_nth(int64_t{0}, jr)
          );
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Return written-GPR bitmask for pure store-free/call-free GPR op inside a cold negative-index stub, or -1 if disallowed.
// local
[[nodiscard]] AlVal xa_be_x64_cc_stub_w(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{10}:
      case int64_t{22}:
      case int64_t{28}:
      case int64_t{263}:
      {
        return int64_t{0};
      }
      case int64_t{1}:
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{14}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{36}:
      case int64_t{141}:
      case int64_t{148}:
      case int64_t{163}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, ins));
      }
      case int64_t{140}:
      {
        return al_shl(int64_t{1}, al_nth(int64_t{2}, ins));
      }
      default: break;
    }
  }
  return int64_t{-1};
}

/// Walk at most `lim` pure ops after `(5/6 cc L_cold)` to find an immediate local label `(0 L_ret)` and return `(L_ret . wmask)`.
// local
[[nodiscard]] AlVal xa_be_x64_cc_bridge(auto xs, auto lim, auto wmask) {
  if (al_is_null(xs) || (lim < int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (op == int64_t{0}) {
      if (al_truthy(xa_be_x64_peep_local_lbl_p(al_head(al_tail(ins))))) {
        return al_cons(al_head(al_tail(ins)), wmask);
      } else {
        return nullptr;
      }
    } else if (lim == int64_t{0}) {
      return nullptr;
    } else {
      const auto w = xa_be_x64_cc_stub_w(ins);
      if (w < int64_t{0}) {
        return nullptr;
      } else {
        return xa_be_x64_cc_bridge(al_tail(xs), al_fx_sub(lim, int64_t{1}), (wmask | w));
      }
    }
  }
}

/// Walk at most `lim` pure store-free/call-free ops from `(0 L_cold)` to its return jump `(5/6/7 ... L_ret)`.
// local
[[nodiscard]] AlVal xa_be_x64_cc_stub_end(auto xs, auto lim, auto wmask) {
  if (al_is_null(xs) || (lim <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
      return al_cons(al_nth(int64_t{2}, ins), wmask);
    } else if ((op == int64_t{7}) && al_truthy(xa_be_x64_peep_local_lbl_p(al_head(al_tail(ins))))) {
      return al_cons(al_head(al_tail(ins)), wmask);
    } else {
      const auto w = xa_be_x64_cc_stub_w(ins);
      if (w < int64_t{0}) {
        return nullptr;
      } else {
        return xa_be_x64_cc_stub_end(al_tail(xs), al_fx_sub(lim, int64_t{1}), (wmask | w));
      }
    }
  }
}

/// Single linear scan collecting label positions, no-fallthrough flags, jump counts, bridges, and pure cold stubs.
// local
[[nodiscard]] AlVal xa_be_x64_cc_scan(auto xs, auto idx, auto prev_nf, auto pos_m, auto nf_m, auto jcnt_m, auto bad_m, auto br_m, auto st_m) {
  if (al_is_null(xs)) {
    return std::vector<AlVal>{pos_m, nf_m, jcnt_m, bad_m, br_m, st_m};
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if ((op == int64_t{60}) || (op == int64_t{46})) {
      return nullptr;
    } else if (op == int64_t{0}) {
      const auto lbl = al_head(al_tail(ins));
      const auto pm1 = al_put(pos_m, lbl, idx);
      const auto nf1 = al_if(al_truthy(prev_nf), [&]() { return al_put(nf_m, lbl, true); }, [&]() { return nf_m; });
      const auto st1 = [&]() -> AlVal {
        if (al_truthy(prev_nf) && al_truthy(xa_be_x64_peep_local_lbl_p(lbl))) {
          const auto se = xa_be_x64_cc_stub_end(r1, int64_t{8}, int64_t{0});
          if (al_is_null(se)) {
            return st_m;
          } else {
            return al_put(st_m, lbl, se);
          }
        } else {
          return st_m;
        }
      }();
      return xa_be_x64_cc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        nullptr,
        pm1,
        nf1,
        jcnt_m,
        bad_m,
        br_m,
        st1
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      const auto jc1 = al_put(jcnt_m, tgt, al_fx_add(al_if(al_has(jcnt_m, tgt), [&]() { return al_get(jcnt_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1}));
      const auto br1 = [&]() -> AlVal {
        if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) && (!(al_has(br_m, tgt)))) {
          const auto b = xa_be_x64_cc_bridge(r1, int64_t{4}, int64_t{0});
          if (al_is_null(b)) {
            return br_m;
          } else {
            return al_put(br_m, tgt, b);
          }
        } else {
          return br_m;
        }
      }();
      return xa_be_x64_cc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        nullptr,
        pos_m,
        nf_m,
        jc1,
        bad_m,
        br1,
        st_m
      );
    } else if (op == int64_t{7}) {
      const auto tgt = al_head(al_tail(ins));
      return xa_be_x64_cc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        true,
        pos_m,
        nf_m,
        al_put(jcnt_m, tgt, al_fx_add(al_if(al_has(jcnt_m, tgt), [&]() { return al_get(jcnt_m, tgt); }, [&]() { return int64_t{0}; }), int64_t{1})),
        bad_m,
        br_m,
        st_m
      );
    } else if ((op == int64_t{8}) || (op == int64_t{9}) || (op == int64_t{17}) || (op == int64_t{47})) {
      return xa_be_x64_cc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        (op == int64_t{8}),
        pos_m,
        nf_m,
        jcnt_m,
        al_put(bad_m, al_head(al_tail(ins)), true),
        br_m,
        st_m
      );
    } else if ((op == int64_t{15}) || (op == int64_t{16})) {
      return xa_be_x64_cc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        nullptr,
        pos_m,
        nf_m,
        jcnt_m,
        al_put(bad_m, al_nth(int64_t{2}, ins), true),
        br_m,
        st_m
      );
    } else {
      return xa_be_x64_cc_scan(
        r1,
        al_fx_add(idx, int64_t{1}),
        (op == int64_t{21}),
        pos_m,
        nf_m,
        jcnt_m,
        bad_m,
        br_m,
        st_m
      );
    }
  }
}

/// Populate `pred-m` with `('cold-clob . mask)` for every cold-return diamond label `L_ret` proved store-free.
// local
[[nodiscard]] AlVal xa_be_x64_cc_fill(auto ks, auto pos_m, auto nf_m, auto jcnt_m, auto bad_m, auto br_m, auto st_m, auto ref0, auto pred_m) {
  if (al_is_null(ks)) {
    return pred_m;
  } else {
    const auto lc = al_head(ks);
    const auto se = al_get(st_m, lc);
    const auto lr = al_head(se);
    const auto br = al_get(br_m, lc);
    if (al_has(nf_m, lc) &&
      al_equal(al_get(jcnt_m, lc), int64_t{1}) &&
      (!(al_has(bad_m, lc))) &&
      (!(al_has(ref0, lc))) &&
      (!al_is_null(br)) &&
      al_equal(al_head(br), lr) &&
      al_equal(al_get(jcnt_m, lr), int64_t{1}) &&
      (!(al_has(bad_m, lr))) &&
      (!(al_has(ref0, lr))) &&
      al_has(pos_m, lr) &&
      al_has(pos_m, lc) &&
      (al_get(pos_m, lr) < al_get(pos_m, lc))) {
      return xa_be_x64_cc_fill(
        al_tail(ks),
        pos_m,
        nf_m,
        jcnt_m,
        bad_m,
        br_m,
        st_m,
        ref0,
        al_put(pred_m, lr, al_cons(al_sym("cold-clob"), (al_tail(se) | al_tail(br))))
      );
    } else {
      return xa_be_x64_cc_fill(al_tail(ks), pos_m, nf_m, jcnt_m, bad_m, br_m, st_m, ref0, pred_m);
    }
  }
}

/// Record `('cold-clob . gpr-mask)` in `pred-m` for every bounds-check cold-return diamond so peep preserves
/// `slot-m` and `copy-m` across unmodified registers.
[[nodiscard]] AlVal xa_be_x64_peep_cold_clobs(auto xs, auto ref0, auto pred_m) {
  const auto r0 = al_if(al_is_null(ref0), [&]() { return AlMap{}; }, [&]() { return ref0; });
  const auto pm = al_if(al_is_null(pred_m), [&]() { return AlMap{}; }, [&]() { return pred_m; });
  const auto sc = xa_be_x64_cc_scan(
    xs,
    int64_t{0},
    nullptr,
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{},
    AlMap{}
  );
  if (al_is_null(sc) || (al_len(al_at_c<5>(sc)) == int64_t{0})) {
    return pm;
  } else {
    return xa_be_x64_cc_fill(
      al_map_keys(al_at_c<5>(sc)),
      al_at_c<0>(sc),
      al_at_c<1>(sc),
      al_at_c<2>(sc),
      al_at_c<3>(sc),
      al_at_c<4>(sc),
      al_at_c<5>(sc),
      r0,
      pm
    );
  }
}

/// Filter `copy-m` dropping any entry touching a GPR in `mask` (without relinking).
// local
[[nodiscard]] AlVal xa_be_x64_peep_cm_mask(auto mask, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    return xa_be_x64_peep_cm_mask(
      mask,
      al_tail(al),
      [&]() -> AlVal {
        if (((mask & al_shl(int64_t{1}, al_head(p))) == int64_t{0}) &&
          ((mask & al_shl(int64_t{1}, al_tail(p))) == int64_t{0})) {
          return al_cons(p, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Filter `slot-m` dropping any entry cached in a GPR in `mask`.
// local
[[nodiscard]] AlVal xa_be_x64_peep_sm_mask(auto mask, auto al, auto acc) {
  if (al_is_null(al)) {
    return acc;
  } else {
    const auto p = al_head(al);
    return xa_be_x64_peep_sm_mask(
      mask,
      al_tail(al),
      al_if(((mask & al_shl(int64_t{1}, al_tail(p))) == int64_t{0}), [&]() { return al_cons(p, acc); }, [&]() { return acc; })
    );
  }
}

/// Drop every `copy-m` and `slot-m` entry mentioning any GPR bit set in `mask`, returning `(cm . sm)`.
[[nodiscard]] AlVal xa_be_x64_peep_kill_mask(auto mask, auto cm, auto sm) {
  if (mask == int64_t{0}) {
    return al_cons(cm, sm);
  } else {
    return al_cons(al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_cm_mask(mask, cm, nullptr); }), al_if(al_is_null(sm), [&]() { return nullptr; }, [&]() { return xa_be_x64_peep_sm_mask(mask, sm, nullptr); }));
  }
}

/// True when `xs` has zero direct `jcc`/`jmp` edges targeting `"rt_prim_oob"` and every `(9 "rt_prim_oob")` call is
/// immediately followed by `(75)` (`pause` unreachable trap tail).
[[nodiscard]] AlVal xa_be_x64_trap_call_only_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_equal(al_nth(int64_t{2}, ins), "rt_prim_oob")) {
      return nullptr;
    } else if (((op == int64_t{7}) || (op == int64_t{8})) &&
      al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob")) {
      return nullptr;
    } else if ((op == int64_t{9}) && al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob")) {
      if (al_is_pair(r1) && al_equal(al_head(r1), sexp(int64_t{75}))) {
        return xa_be_x64_trap_call_only_p(al_tail(r1));
      } else {
        return nullptr;
      }
    } else {
      return xa_be_x64_trap_call_only_p(r1);
    }
  }
}

/// Find maximum numeric local label in `xs` and detect whether `xs` establishes an `rbp` frame (`(18 5) (1 5 4)`).
// local
[[nodiscard]] AlVal xa_be_x64_trap_scan(auto xs, auto mx, auto framed, auto prev) {
  if (al_is_null(xs)) {
    return al_cons(mx, framed);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto mx1 = al_if(((op == int64_t{0}) && al_is_int(al_nth(int64_t{1}, ins)) && (al_nth(int64_t{1}, ins) > mx)), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return mx; });
    const auto fr1 = al_or(
      framed,
      [&]() -> AlVal {
        return (al_equal(ins, sexp(int64_t{1}, int64_t{5}, int64_t{4})) &&
          al_equal(prev, sexp(int64_t{18}, int64_t{5})));
      }
    );
    return xa_be_x64_trap_scan(al_tail(xs), mx1, fr1, ins);
  }
}

/// Rewrite any collapsed `jcc`/`jmp "rt_prim_oob"` to target local stub label `stub-lbl`, tracking whether any matched.
// local
[[nodiscard]] AlVal xa_be_x64_trap_redir(auto xs, auto stub_lbl, auto hit, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), hit);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (((op == int64_t{5}) || (op == int64_t{6})) &&
      al_equal(al_nth(int64_t{2}, ins), "rt_prim_oob")) {
      return xa_be_x64_trap_redir(
        al_tail(xs),
        stub_lbl,
        true,
        al_cons(al_list(op, al_nth(int64_t{1}, ins), stub_lbl), acc)
      );
    } else if (((op == int64_t{7}) || (op == int64_t{8})) &&
      al_equal(al_nth(int64_t{1}, ins), "rt_prim_oob")) {
      return xa_be_x64_trap_redir(al_tail(xs), stub_lbl, true, al_cons(al_list(op, stub_lbl), acc));
    } else {
      return xa_be_x64_trap_redir(al_tail(xs), stub_lbl, hit, al_cons(ins, acc));
    }
  }
}

/// Opt-in freestanding trap-call preservation (`keep-call-trap-p`, default `nil`): no-op on hosted builds so preassembled
/// templates stay byte-identical; when true, redirects any collapsed `jcc`/`jmp "rt_prim_oob"` through a local call stub.
[[nodiscard]] AlVal xa_be_x64_peep_keep_call_trap(auto ir, auto keep_call_trap_p) {
  if (al_is_null(keep_call_trap_p) || al_truthy(xa_be_x64_trap_call_only_p(ir))) {
    return ir;
  } else {
    const auto sc = xa_be_x64_trap_scan(ir, int64_t{10000}, nullptr, nullptr);
    const auto stub_lbl = al_fx_add(al_head(sc), int64_t{1});
    const auto framed = al_tail(sc);
    const auto rd = xa_be_x64_trap_redir(ir, stub_lbl, nullptr, nullptr);
    const auto stub = [&]() -> AlVal {
      if (al_truthy(framed)) {
        return al_list(
          al_list(int64_t{0}, stub_lbl),
          sexp(int64_t{9}, "rt_prim_oob"),
          sexp(int64_t{75})
        );
      } else {
        return al_list(
          al_list(int64_t{0}, stub_lbl),
          sexp(int64_t{18}, int64_t{5}),
          sexp(int64_t{1}, int64_t{5}, int64_t{4}),
          sexp(int64_t{9}, "rt_prim_oob"),
          sexp(int64_t{75})
        );
      }
    }();
    const auto out = al_if(al_truthy(al_tail(rd)), [&]() { return xa_append_fast(al_head(rd), stub); }, [&]() { return al_head(rd); });
    if (al_truthy(xa_be_x64_trap_call_only_p(out))) {
      return out;
    } else {
      throw std::runtime_error(al_str("xa-be-x64-peep-keep-call-trap: call rt_prim_oob missing trailing (75) trap tail"));
    }
  }
}

/// Emit a first-class 256-bit AVX2 packed 64-bit integer binop (`xor`/`add`/`sub`/`or`/`and`) on `(d, s1, s2)`.
[[nodiscard]] AlVal xa_be_x64_avx_v256_bin(auto op, auto d, auto s1, auto s2) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("xor"))) {
    return al_list(int64_t{113}, d, s1, s2);
  } else if (al_equal(xar_case_k, al_sym("add"))) {
    return al_list(int64_t{172}, d, s1, s2);
  } else if (al_equal(xar_case_k, al_sym("sub"))) {
    return al_list(int64_t{249}, d, s1, s2);
  } else if (al_equal(xar_case_k, al_sym("or"))) {
    return al_list(int64_t{174}, d, s1, s2);
  } else {
    return al_list(int64_t{250}, d, s1, s2);
  }
}

/// Emit a first-class 64-bit scalar GPR binop (`xor`/`add`/`sub`/`or`/`and`/`mul`) on `(d, s)`.
[[nodiscard]] AlVal xa_be_x64_avx_sc_bin(auto op, auto d, auto s) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("xor"))) {
    return al_list(int64_t{27}, d, s);
  } else if (al_equal(xar_case_k, al_sym("add"))) {
    return al_list(int64_t{23}, d, s);
  } else if (al_equal(xar_case_k, al_sym("sub"))) {
    return al_list(int64_t{24}, d, s);
  } else if (al_equal(xar_case_k, al_sym("or"))) {
    return al_list(int64_t{25}, d, s);
  } else if (al_equal(xar_case_k, al_sym("and"))) {
    return al_list(int64_t{26}, d, s);
  } else {
    return al_list(int64_t{37}, d, s);
  }
}

/// Broadcast 64-bit GPR `r` into all four 64-bit lanes of `ymm_y` (`vmovq xmm_y, r; vpbroadcastq ymm_y, xmm_y`).
[[nodiscard]] AlVal xa_be_x64_avx_v256_bcast(auto y, auto r, auto acc) {
  return al_cons(al_list(int64_t{256}, y, y), al_cons(al_list(int64_t{259}, y, r), acc));
}

/// Broadcast 64-bit immediate `k` into all four 64-bit lanes of `ymm_y` via scratch GPR `tmp`.
[[nodiscard]] AlVal xa_be_x64_avx_v256_bcast_imm(auto y, auto k, auto tmp, auto acc) {
  return xa_be_x64_avx_v256_bcast(y, tmp, al_cons(al_list(int64_t{4}, tmp, k), acc));
}

/// Insert integer `x` into ascending list `xs` (length <= 12).
// local
[[nodiscard]] AlVal xa_be_x64_avx_ins_int(int64_t x, auto xs, auto rev_pfx) {
  if (al_is_null(xs) || (x <= al_head(xs))) {
    return xa_rev_prepend(rev_pfx, al_cons(x, xs));
  } else {
    return xa_be_x64_avx_ins_int(x, al_tail(xs), al_cons(al_head(xs), rev_pfx));
  }
}

/// Sort a short integer list `xs` into ascending order.
// local
[[nodiscard]] AlVal xa_be_x64_avx_sort_ints(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_be_x64_avx_sort_ints(al_tail(xs), xa_be_x64_avx_ins_int(al_head(xs), acc, nullptr));
  }
}

/// True when two affine tuples `a` and `b` represent the same multiset sum `(base, pos, neg, imm)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_aff_eq_p(auto a, auto b) {
  return (al_equal(al_nth(int64_t{0}, a), al_nth(int64_t{0}, b)) &&
    al_equal(al_nth(int64_t{3}, a), al_nth(int64_t{3}, b)) &&
    al_equal(xa_be_x64_avx_sort_ints(al_nth(int64_t{1}, a), nullptr), xa_be_x64_avx_sort_ints(al_nth(int64_t{1}, b), nullptr)) &&
    al_equal(xa_be_x64_avx_sort_ints(al_nth(int64_t{2}, a), nullptr), xa_be_x64_avx_sort_ints(al_nth(int64_t{2}, b), nullptr)));
}

/// Halve a sorted register multiset `rs` when every element occurs in adjacent pairs, else `(cons nil nil)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_half_rs(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_null(al_tail(rs)) || (!(al_head(rs) == al_head(al_tail(rs))))) {
    return al_cons(nullptr, nullptr);
  } else {
    return xa_be_x64_avx_half_rs(al_tail(al_tail(rs)), al_cons(al_head(rs), acc));
  }
}

/// Compute `D / 2` for an invariant affine tuple `d = (nil pos neg imm)`, or nil if not structurally even.
[[nodiscard]] AlVal xa_be_x64_avx_aff_half(auto d) {
  if (al_is_null(d) ||
    (!(al_is_null(al_nth(int64_t{0}, d)))) ||
    (!((al_nth(int64_t{3}, d) & int64_t{1}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto hp = xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(al_nth(int64_t{1}, d), nullptr), nullptr);
    const auto hn = al_if(al_truthy(al_head(hp)), [&]() { return xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(al_nth(int64_t{2}, d), nullptr), nullptr); }, [&]() { return al_cons(nullptr, nullptr); });
    if (al_truthy(al_head(hn))) {
      const auto im = al_nth(int64_t{3}, d);
      const auto him = al_if((im < int64_t{0}), [&]() { return al_fx_sub(int64_t{0}, al_shr(al_fx_sub(int64_t{0}, im), int64_t{1})); }, [&]() { return al_shr(im, int64_t{1}); });
      return al_list(nullptr, al_tail(hp), al_tail(hn), him);
    } else {
      return nullptr;
    }
  }
}

/// Return `step2 = D / 2` when `(o0, o1, o2, o3, D)` satisfies `o2 = o0+step2`, `o3 = o1+step2`, `D = 2*step2`, else nil.
[[nodiscard]] AlVal xa_be_x64_avx_step2(auto o0, auto o1, auto o2, auto o3, auto d) {
  const auto h = xa_be_x64_avx_aff_half(d);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    const auto c2 = xa_be_x64_avx_aff_comb(o0, h, int64_t{1});
    const auto c3 = xa_be_x64_avx_aff_comb(o1, h, int64_t{1});
    if ((!al_is_null(c2)) &&
      (!al_is_null(c3)) &&
      al_truthy(xa_be_x64_avx_aff_eq_p(c2, o2)) &&
      al_truthy(xa_be_x64_avx_aff_eq_p(c3, o3))) {
      return h;
    } else {
      return nullptr;
    }
  }
}

/// Scale 4-lane `ymm_y` (`y >= 2`) by small positive factor `k` (`1`, `2`, `3`, or `4`) using `vpaddq` and scratch `ymm0`.
[[nodiscard]] AlVal xa_be_x64_avx_scale_y(auto y, int64_t k, auto acc) {
  const auto xar_case_k = k;
  switch (al_int(xar_case_k)) {
    case int64_t{2}:
    {
      return al_cons(al_list(int64_t{172}, y, y, y), acc);
    }
    case int64_t{3}:
    {
      return al_cons(al_list(int64_t{172}, y, y, int64_t{0}), al_cons(al_list(int64_t{172}, int64_t{0}, y, y), acc));
    }
    case int64_t{4}:
    {
      return al_cons(al_list(int64_t{172}, y, y, y), al_cons(al_list(int64_t{172}, y, y, y), acc));
    }
    default: {
      return acc;
    }
  }
}

/// Prescan `xs`: fail closed on any XMM/YMM op, indirect jump (60), or data label (47); require a backward local jcc.
// local
[[nodiscard]] AlVal xa_be_x64_avx_fn_prescan(auto xs, auto seen, auto has_back) {
  if (al_is_null(xs)) {
    return has_back;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{60}) || (op == int64_t{47})) {
      return nullptr;
    } else if (op == int64_t{0}) {
      const auto l = al_nth(int64_t{1}, ins);
      return xa_be_x64_avx_fn_prescan(
        al_tail(xs),
        al_if(al_truthy(xa_be_x64_peep_local_lbl_p(l)), [&]() { return al_put(seen, l, true); }, [&]() { return seen; }),
        has_back
      );
    } else if ((op == int64_t{5}) || (op == int64_t{6})) {
      const auto tgt = al_nth(int64_t{2}, ins);
      return xa_be_x64_avx_fn_prescan(
        al_tail(xs),
        seen,
        al_or(
          has_back,
          [&]() -> AlVal {
            return al_and(xa_be_x64_peep_local_lbl_p(tgt), [&]() -> AlVal { return al_has(seen, tgt); });
          }
        )
      );
    } else if ((!(op == int64_t{7})) &&
      (!(op == int64_t{8})) &&
      (!(op == int64_t{9})) &&
      (!(op == int64_t{21})) &&
      (!(xa_be_x64_xs_class(op) == int64_t{0}))) {
      return nullptr;
    } else {
      return xa_be_x64_avx_fn_prescan(al_tail(xs), seen, has_back);
    }
  }
}

/// True when normalized rep string `rep` lives in an XMM/YMM register (`'fp` or `'simd`).
// local
[[nodiscard]] AlVal xa_be_x64_avx_xmm_rep_p(auto rep) {
  if (al_is_null(rep)) {
    return nullptr;
  } else {
    const auto rk = xa_air_ra_rep_kind(rep);
    return (al_eq(rk, al_sym("fp")) || al_eq(rk, al_sym("simd")));
  }
}

/// True when any entry in rep vector `v[i..n)` lives in an XMM/YMM register.
// local
[[nodiscard]] AlVal xa_be_x64_avx_vrep_vec_xmm_p(auto v, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_avx_xmm_rep_p(al_vec_ref(v, i)))) {
    return true;
  } else {
    return xa_be_x64_avx_vrep_vec_xmm_p(v, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when any key in `ks` maps to an XMM/YMM rep in `m`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_vrep_map_xmm_p(auto m, auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_avx_xmm_rep_p(al_get(m, al_head(ks))))) {
    return true;
  } else {
    return xa_be_x64_avx_vrep_map_xmm_p(m, al_tail(ks));
  }
}

/// True when any return type in `rets` lives in an XMM/YMM register.
// local
[[nodiscard]] AlVal xa_be_x64_avx_rets_xmm_p(auto rets) {
  if (al_is_null(rets)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_avx_xmm_rep_p(xa_air_ra_norm_rep(al_head(rets))))) {
    return true;
  } else {
    return xa_be_x64_avx_rets_xmm_p(al_tail(rets));
  }
}

/// True when `air-fn` or `fr` carries any FP/SIMD parameter, return, or vreg that could stay live in XMM with zero XMM ops.
// local
[[nodiscard]] AlVal xa_be_x64_avx_fn_has_xmm_p(auto air_fn, auto fr) {
  const auto vm = al_if(al_is_null(fr), [&]() { return nullptr; }, [&]() { return xa_be_x64_fr_vrep_m(fr); });
  return al_or(
    (al_tail(xa_be_x64_count_params_kinds(xa_air_fn_params(air_fn), int64_t{0}, int64_t{0})) > int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        xa_be_x64_avx_rets_xmm_p(xa_air_fn_rets(air_fn)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_is_null(vm)) {
              return nullptr;
            } else if (al_is_vec(vm)) {
              return xa_be_x64_avx_vrep_vec_xmm_p(vm, int64_t{0}, al_len(vm));
            } else {
              return xa_be_x64_avx_vrep_map_xmm_p(vm, al_map_keys(vm));
            }
          }();
        }
      );
    }
  );
}

/// True when `ir` is an eligible SysV non-runtime user function safe for Hybrid Scalar + SSE2/SSSE3 loop vectorization.
[[nodiscard]] AlVal xa_be_x64_avx_fn_ok_p(auto ir, auto air_fn, auto fr, auto cmod) {
  if (al_is_null(ir) ||
    al_is_null(air_fn) ||
    al_is_null(cmod) ||
    al_truthy(xa_cmod_sandbox_p(cmod)) ||
    al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))) ||
    al_truthy(xa_be_x64_fr_has_simd(fr)) ||
    al_truthy(xa_be_x64_avx_fn_has_xmm_p(air_fn, fr)) ||
    al_truthy(xa_dws_ir_marked_p(ir))) {
    return nullptr;
  } else {
    const auto fname = xa_air_fn_name(air_fn);
    const auto attrs = xa_air_fn_attrs(air_fn);
    if ((al_is_str(fname) &&
        (al_len(fname) >= int64_t{3}) &&
        al_string_eq_at(fname, int64_t{0}, "rt_")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "isr")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "opt-size")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "no-loop-vec"))) {
      return nullptr;
    } else {
      return xa_be_x64_avx_fn_prescan(ir, AlMap{}, nullptr);
    }
  }
}

/// True when `ins` mentions GPR `r` (only pure ALU ops appear in candidate loop bodies).
// local
[[nodiscard]] AlVal xa_be_x64_avx_body_uses_r_p(auto ins, auto r) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      case int64_t{23}:
      case int64_t{24}:
      case int64_t{25}:
      case int64_t{26}:
      case int64_t{27}:
      case int64_t{37}:
      case int64_t{163}:
      {
        return ((al_nth(int64_t{1}, ins) == r) || (al_nth(int64_t{2}, ins) == r));
      }
      case int64_t{4}:
      case int64_t{11}:
      case int64_t{12}:
      case int64_t{31}:
      case int64_t{32}:
      case int64_t{33}:
      case int64_t{34}:
      case int64_t{35}:
      case int64_t{61}:
      case int64_t{62}:
      case int64_t{183}:
      {
        return (al_nth(int64_t{1}, ins) == r);
      }
      case int64_t{14}:
      case int64_t{77}:
      {
        return ((al_nth(int64_t{1}, ins) == r) || (al_nth(int64_t{2}, ins) == r));
      }
      case int64_t{148}:
      {
        return ((al_nth(int64_t{1}, ins) == r) ||
          (al_nth(int64_t{2}, ins) == r) ||
          (al_nth(int64_t{3}, ins) == r));
      }
      default: break;
    }
  }
  return true;
}

/// True when any instruction in list `xs` mentions GPR `r` (conservative on unknown ops).
// local
[[nodiscard]] AlVal xa_be_x64_avx_list_uses_r_p(auto xs, auto r) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_avx_body_uses_r_p(al_head(xs), r))) {
    return true;
  } else {
    return xa_be_x64_avx_list_uses_r_p(al_tail(xs), r);
  }
}

/// Find a single `(11/14 cnt step)` (when `inc-p`) or `(12 cnt step)` (when not `inc-p`) within `fuel` ops of latch,
/// optionally allowing one trailing exit copy `(1 copy-r cnt)` after the increment.
/// Returns `(list step cleaned-rev-body copy-r)` or nil (`copy-r` is `-1` when absent).
// local
[[nodiscard]] AlVal xa_be_x64_avx_find_cnt_step(auto rev, auto cnt, auto inc_p, int64_t fuel, auto copy_r, auto skipped) {
  if (al_is_null(rev) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(rev);
    const auto op = al_head(ins);
    if (al_truthy(inc_p) &&
      (op == int64_t{11}) &&
      (al_nth(int64_t{1}, ins) == cnt) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (al_nth(int64_t{2}, ins) > int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{131072})) {
      return al_list(al_nth(int64_t{2}, ins), xa_rev_prepend(skipped, al_tail(rev)), copy_r);
    } else if (al_truthy(inc_p) &&
      (op == int64_t{14}) &&
      (al_nth(int64_t{1}, ins) == cnt) &&
      (al_nth(int64_t{2}, ins) == cnt) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) > int64_t{0}) &&
      (al_nth(int64_t{3}, ins) <= int64_t{131072})) {
      return al_list(al_nth(int64_t{3}, ins), xa_rev_prepend(skipped, al_tail(rev)), copy_r);
    } else if ((!al_truthy(inc_p)) &&
      (op == int64_t{12}) &&
      (al_nth(int64_t{1}, ins) == cnt) &&
      al_is_int(al_nth(int64_t{2}, ins)) &&
      (al_nth(int64_t{2}, ins) > int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{131072})) {
      return al_list(al_nth(int64_t{2}, ins), xa_rev_prepend(skipped, al_tail(rev)), copy_r);
    } else if ((!al_truthy(inc_p)) &&
      (op == int64_t{14}) &&
      (al_nth(int64_t{1}, ins) == cnt) &&
      (al_nth(int64_t{2}, ins) == cnt) &&
      al_is_int(al_nth(int64_t{3}, ins)) &&
      (al_nth(int64_t{3}, ins) < int64_t{0}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{-131072})) {
      return al_list(
        al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins)),
        xa_rev_prepend(skipped, al_tail(rev)),
        copy_r
      );
    } else if ((copy_r < int64_t{0}) &&
      (op == int64_t{1}) &&
      (al_nth(int64_t{2}, ins) == cnt) &&
      (!(al_nth(int64_t{1}, ins) == cnt)) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
      (!(al_truthy(xa_be_x64_avx_list_uses_r_p(skipped, al_nth(int64_t{1}, ins)))))) {
      return xa_be_x64_avx_find_cnt_step(
        al_tail(rev),
        cnt,
        inc_p,
        al_fx_sub(fuel, int64_t{1}),
        al_nth(int64_t{1}, ins),
        skipped
      );
    } else if (al_truthy(xa_be_x64_avx_body_uses_r_p(ins, cnt))) {
      return nullptr;
    } else {
      return xa_be_x64_avx_find_cnt_step(
        al_tail(rev),
        cnt,
        inc_p,
        al_fx_sub(fuel, int64_t{1}),
        copy_r,
        al_cons(ins, skipped)
      );
    }
  }
}

/// Match a counted-loop latch ending in `jcc = (5/6 cc lbl)` on reversed loop instructions `rev-before-jcc`.
/// Returns `(list kind cnt step lim body-fwd copy-r)` where `kind` is `'js`, `'jl-r`, `'jl-m`, `'jl-i`, `'jg`, or `'jne1`,
/// and `copy-r` is `-1` or a GPR assigned `cnt` right after the counter step for the exit edge; else nil.
[[nodiscard]] AlVal xa_be_x64_avx_match_latch(auto rev_before_jcc, auto jcc) {
  if (al_is_null(rev_before_jcc)) {
    return nullptr;
  } else {
    const auto cc = al_nth(int64_t{1}, jcc);
    const auto i0 = al_head(rev_before_jcc);
    const auto op0 = al_head(i0);
    const auto r0 = al_tail(rev_before_jcc);
    if (al_equal(cc, "s")) {
      if ((op0 == int64_t{11}) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{5})) &&
        al_is_int(al_nth(int64_t{2}, i0)) &&
        (al_nth(int64_t{2}, i0) > int64_t{0}) &&
        (al_nth(int64_t{2}, i0) <= int64_t{131072})) {
        return al_list(
          al_sym("js"),
          al_nth(int64_t{1}, i0),
          al_nth(int64_t{2}, i0),
          nullptr,
          al_reverse(r0),
          int64_t{-1}
        );
      } else if ((op0 == int64_t{28}) &&
        (al_nth(int64_t{1}, i0) == al_nth(int64_t{2}, i0)) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{5}))) {
        const auto f = xa_be_x64_avx_find_cnt_step(
          r0,
          al_nth(int64_t{1}, i0),
          true,
          int64_t{5},
          int64_t{-1},
          nullptr
        );
        if (al_is_null(f)) {
          return nullptr;
        } else {
          return al_list(
            al_sym("js"),
            al_nth(int64_t{1}, i0),
            al_nth(int64_t{0}, f),
            nullptr,
            al_reverse(al_nth(int64_t{1}, f)),
            al_nth(int64_t{2}, f)
          );
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(cc, "l")) {
      if ((op0 == int64_t{22}) &&
        (!(al_nth(int64_t{1}, i0) == al_nth(int64_t{2}, i0))) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{5})) &&
        (!(al_nth(int64_t{2}, i0) == int64_t{4})) &&
        (!(al_nth(int64_t{2}, i0) == int64_t{5}))) {
        const auto cnt = al_nth(int64_t{1}, i0);
        const auto lr = al_nth(int64_t{2}, i0);
        const auto sp_ld = (al_is_pair(r0) &&
          (al_head(al_head(r0)) == int64_t{2}) &&
          (al_nth(int64_t{1}, al_head(r0)) == lr) &&
          (al_nth(int64_t{2}, al_head(r0)) == int64_t{5}) &&
          al_is_int(al_nth(int64_t{3}, al_head(r0))) &&
          (al_nth(int64_t{3}, al_head(r0)) < int64_t{0}));
        if (al_truthy(sp_ld)) {
          const auto f = xa_be_x64_avx_find_cnt_step(al_tail(r0), cnt, true, int64_t{5}, int64_t{-1}, nullptr);
          if (al_is_null(f) || (al_nth(int64_t{2}, f) == lr)) {
            return nullptr;
          } else {
            return al_list(
              al_sym("jl-m"),
              cnt,
              al_nth(int64_t{0}, f),
              al_cons(al_nth(int64_t{3}, al_head(r0)), lr),
              al_reverse(al_nth(int64_t{1}, f)),
              al_nth(int64_t{2}, f)
            );
          }
        } else {
          const auto f = xa_be_x64_avx_find_cnt_step(r0, cnt, true, int64_t{5}, int64_t{-1}, nullptr);
          if (al_is_null(f) || (al_nth(int64_t{2}, f) == lr)) {
            return nullptr;
          } else {
            return al_list(
              al_sym("jl-r"),
              cnt,
              al_nth(int64_t{0}, f),
              lr,
              al_reverse(al_nth(int64_t{1}, f)),
              al_nth(int64_t{2}, f)
            );
          }
        }
      } else if ((op0 == int64_t{10}) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, i0) == int64_t{5})) &&
        al_is_int(al_nth(int64_t{2}, i0)) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, i0)))) {
        const auto f = xa_be_x64_avx_find_cnt_step(
          r0,
          al_nth(int64_t{1}, i0),
          true,
          int64_t{5},
          int64_t{-1},
          nullptr
        );
        if (al_is_null(f)) {
          return nullptr;
        } else {
          return al_list(
            al_sym("jl-i"),
            al_nth(int64_t{1}, i0),
            al_nth(int64_t{0}, f),
            al_nth(int64_t{2}, i0),
            al_reverse(al_nth(int64_t{1}, f)),
            al_nth(int64_t{2}, f)
          );
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(cc, "g") &&
      (op0 == int64_t{12}) &&
      (!(al_nth(int64_t{1}, i0) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, i0) == int64_t{5})) &&
      al_is_int(al_nth(int64_t{2}, i0)) &&
      (al_nth(int64_t{2}, i0) > int64_t{0}) &&
      (al_nth(int64_t{2}, i0) <= int64_t{131072})) {
      return al_list(
        al_sym("jg"),
        al_nth(int64_t{1}, i0),
        al_nth(int64_t{2}, i0),
        nullptr,
        al_reverse(r0),
        int64_t{-1}
      );
    } else if (al_equal(cc, "ne") &&
      (op0 == int64_t{12}) &&
      (!(al_nth(int64_t{1}, i0) == int64_t{4})) &&
      (!(al_nth(int64_t{1}, i0) == int64_t{5})) &&
      al_equal(al_nth(int64_t{2}, i0), int64_t{1})) {
      return al_list(
        al_sym("jne1"),
        al_nth(int64_t{1}, i0),
        int64_t{1},
        nullptr,
        al_reverse(r0),
        int64_t{-1}
      );
    } else {
      return nullptr;
    }
  }
}

/// Hash-cons a symbolic DAG node `spec` into `(nodes-rev . (next-id . node-m))`, returning `(id . new-st)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_intern(auto spec, auto st) {
  const auto nodes = al_head(st);
  const auto nid = al_head(al_tail(st));
  const auto nm = al_tail(al_tail(st));
  const auto hit = al_get(nm, spec);
  if (!al_is_null(hit)) {
    return al_cons(hit, st);
  } else {
    return al_cons(nid, al_cons(al_cons(spec, nodes), al_cons(al_fx_add(nid, int64_t{1}), al_put(nm, spec, nid))));
  }
}

/// Initialize symbolic environment for GPRs `0..15` with nodes `(init 0)..(init 15)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_init_sym(auto r, auto env, auto nodes, auto nm) {
  if (r >= int64_t{16}) {
    return al_list(xa_air_list_to_vec(al_reverse(env)), al_cons(nodes, al_cons(int64_t{16}, nm)));
  } else {
    const auto sp = al_list(al_sym("init"), r);
    return xa_be_x64_avx_init_sym(
      al_fx_add(r, int64_t{1}),
      al_cons(r, env),
      al_cons(sp, nodes),
      al_put(nm, sp, r)
    );
  }
}

/// Record upward-exposed read of GPR `r` (only if not yet in `def-m`).
// local
[[nodiscard]] AlVal xa_be_x64_avx_read_bit(auto r, auto def_m, auto use_m) {
  const auto b = al_shl(int64_t{1}, r);
  if ((def_m & b) == int64_t{0}) {
    return (use_m | b);
  } else {
    return use_m;
  }
}

/// Symbolically execute one pure 64-bit integer instruction, returning `(list env st def-m use-m)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_sym_step(auto ins, auto env, auto st, auto def_m, auto use_m, auto cnt, auto lim_r) {
  const auto op = al_head(ins);
  if ((op == int64_t{51}) || (op == int64_t{191})) {
    return al_list(env, st, def_m, use_m);
  } else {
    const auto d = al_nth(int64_t{1}, ins);
    const auto bad_d = ((!al_is_int(d)) ||
      (d < int64_t{0}) ||
      (d >= int64_t{16}) ||
      (d == int64_t{4}) ||
      (d == int64_t{5}) ||
      (d == cnt) ||
      (al_is_int(lim_r) && (d == lim_r)));
    if (al_truthy(bad_d)) {
      return nullptr;
    } else {
      const auto xar_case_k = op;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{1}:
          {
            const auto s = al_nth(int64_t{2}, ins);
            if ((s == int64_t{4}) || (s == int64_t{5}) || (s == cnt)) {
              return nullptr;
            } else {
              const auto u1 = xa_be_x64_avx_read_bit(s, def_m, use_m);
              return al_list(al_vec_set(env, d, al_vec_ref(env, s)), st, (def_m | al_shl(int64_t{1}, d)), u1);
            }
          }
          case int64_t{4}:
          {
            const auto k = al_nth(int64_t{2}, ins);
            if ((!al_is_int(k)) || al_is_f64(k)) {
              return nullptr;
            } else {
              const auto n = xa_be_x64_avx_intern(al_list(al_sym("const"), k), st);
              return al_list(
                al_vec_set(env, d, al_head(n)),
                al_tail(n),
                (def_m | al_shl(int64_t{1}, d)),
                use_m
              );
            }
          }
          case int64_t{163}:
          {
            if (!(d == al_nth(int64_t{2}, ins))) {
              return nullptr;
            } else {
              const auto n = xa_be_x64_avx_intern(sexp(al_sym("const"), int64_t{0}), st);
              return al_list(
                al_vec_set(env, d, al_head(n)),
                al_tail(n),
                (def_m | al_shl(int64_t{1}, d)),
                use_m
              );
            }
          }
          case int64_t{11}:
          case int64_t{12}:
          case int64_t{31}:
          case int64_t{32}:
          case int64_t{33}:
          {
            const auto k = al_nth(int64_t{2}, ins);
            if ((!al_is_int(k)) || al_is_f64(k)) {
              return nullptr;
            } else {
              const auto u1 = xa_be_x64_avx_read_bit(d, def_m, use_m);
              const auto ck = xa_be_x64_avx_intern(al_list(al_sym("const"), k), st);
              const auto kop = [&]() -> AlVal {
                const auto xar_case_k_2 = op;
                if (al_is_int(xar_case_k_2)) {
                  switch (al_int(xar_case_k_2)) {
                    case int64_t{11}:
                    {
                      return al_sym("add");
                    }
                    case int64_t{12}:
                    {
                      return al_sym("sub");
                    }
                    case int64_t{31}:
                    {
                      return al_sym("and");
                    }
                    case int64_t{32}:
                    {
                      return al_sym("or");
                    }
                    default: break;
                  }
                }
                return al_sym("xor");
              }();
              const auto n = xa_be_x64_avx_intern(al_list(kop, al_vec_ref(env, d), al_head(ck)), al_tail(ck));
              return al_list(al_vec_set(env, d, al_head(n)), al_tail(n), (def_m | al_shl(int64_t{1}, d)), u1);
            }
          }
          case int64_t{34}:
          case int64_t{35}:
          case int64_t{183}:
          {
            const auto k = al_nth(int64_t{2}, ins);
            if ((!al_is_int(k)) || (k < int64_t{0}) || (k > int64_t{63})) {
              return nullptr;
            } else {
              const auto u1 = xa_be_x64_avx_read_bit(d, def_m, use_m);
              const auto sop = [&]() -> AlVal {
                const auto xar_case_k_2 = op;
                if (al_is_int(xar_case_k_2)) {
                  switch (al_int(xar_case_k_2)) {
                    case int64_t{34}:
                    {
                      return al_sym("shl");
                    }
                    case int64_t{35}:
                    {
                      return al_sym("shr");
                    }
                    default: break;
                  }
                }
                return al_sym("ror");
              }();
              if (k == int64_t{0}) {
                return al_list(env, st, (def_m | al_shl(int64_t{1}, d)), u1);
              } else {
                const auto n = xa_be_x64_avx_intern(al_list(sop, al_vec_ref(env, d), k), st);
                return al_list(al_vec_set(env, d, al_head(n)), al_tail(n), (def_m | al_shl(int64_t{1}, d)), u1);
              }
            }
          }
          case int64_t{61}:
          case int64_t{62}:
          {
            const auto u1 = xa_be_x64_avx_read_bit(d, def_m, use_m);
            const auto n = xa_be_x64_avx_intern(
              al_list(((op == int64_t{61}) ? al_sym("neg") : al_sym("not")), al_vec_ref(env, d)),
              st
            );
            return al_list(al_vec_set(env, d, al_head(n)), al_tail(n), (def_m | al_shl(int64_t{1}, d)), u1);
          }
          case int64_t{23}:
          case int64_t{24}:
          case int64_t{25}:
          case int64_t{26}:
          case int64_t{27}:
          case int64_t{37}:
          {
            const auto s = al_nth(int64_t{2}, ins);
            if ((s == int64_t{4}) || (s == int64_t{5}) || (s == cnt)) {
              return nullptr;
            } else if ((op == int64_t{27}) && (d == s)) {
              const auto n = xa_be_x64_avx_intern(sexp(al_sym("const"), int64_t{0}), st);
              return al_list(
                al_vec_set(env, d, al_head(n)),
                al_tail(n),
                (def_m | al_shl(int64_t{1}, d)),
                use_m
              );
            } else {
              const auto u1 = xa_be_x64_avx_read_bit(s, def_m, xa_be_x64_avx_read_bit(d, def_m, use_m));
              const auto bop = [&]() -> AlVal {
                const auto xar_case_k_2 = op;
                if (al_is_int(xar_case_k_2)) {
                  switch (al_int(xar_case_k_2)) {
                    case int64_t{23}:
                    {
                      return al_sym("add");
                    }
                    case int64_t{24}:
                    {
                      return al_sym("sub");
                    }
                    case int64_t{25}:
                    {
                      return al_sym("or");
                    }
                    case int64_t{26}:
                    {
                      return al_sym("and");
                    }
                    case int64_t{27}:
                    {
                      return al_sym("xor");
                    }
                    default: break;
                  }
                }
                return al_sym("mul");
              }();
              const auto n = xa_be_x64_avx_intern(al_list(bop, al_vec_ref(env, d), al_vec_ref(env, s)), st);
              return al_list(al_vec_set(env, d, al_head(n)), al_tail(n), (def_m | al_shl(int64_t{1}, d)), u1);
            }
          }
          case int64_t{14}:
          {
            const auto b = al_nth(int64_t{2}, ins);
            const auto dp = al_nth(int64_t{3}, ins);
            if ((b == int64_t{4}) || (b == int64_t{5}) || (b == cnt) || (!al_is_int(dp)) || al_is_f64(dp)) {
              return nullptr;
            } else {
              const auto u1 = xa_be_x64_avx_read_bit(b, def_m, use_m);
              if (dp == int64_t{0}) {
                return al_list(al_vec_set(env, d, al_vec_ref(env, b)), st, (def_m | al_shl(int64_t{1}, d)), u1);
              } else {
                const auto ck = xa_be_x64_avx_intern(al_list(al_sym("const"), dp), st);
                const auto n = xa_be_x64_avx_intern(
                  al_list(al_sym("add"), al_vec_ref(env, b), al_head(ck)),
                  al_tail(ck)
                );
                return al_list(al_vec_set(env, d, al_head(n)), al_tail(n), (def_m | al_shl(int64_t{1}, d)), u1);
              }
            }
          }
          case int64_t{77}:
          {
            const auto s = al_nth(int64_t{2}, ins);
            const auto k = al_nth(int64_t{3}, ins);
            if ((s == int64_t{4}) || (s == int64_t{5}) || (s == cnt) || (!al_is_int(k)) || al_is_f64(k)) {
              return nullptr;
            } else {
              const auto u1 = xa_be_x64_avx_read_bit(s, def_m, use_m);
              const auto ck = xa_be_x64_avx_intern(al_list(al_sym("const"), k), st);
              const auto n = xa_be_x64_avx_intern(
                al_list(al_sym("mul"), al_vec_ref(env, s), al_head(ck)),
                al_tail(ck)
              );
              return al_list(al_vec_set(env, d, al_head(n)), al_tail(n), (def_m | al_shl(int64_t{1}, d)), u1);
            }
          }
          case int64_t{148}:
          {
            const auto b = al_nth(int64_t{2}, ins);
            const auto ix = al_nth(int64_t{3}, ins);
            const auto sc = al_nth(int64_t{4}, ins);
            const auto dp = al_nth(int64_t{5}, ins);
            if ((b == int64_t{4}) ||
              (b == int64_t{5}) ||
              (b == cnt) ||
              (ix == int64_t{4}) ||
              (ix == int64_t{5}) ||
              (ix == cnt) ||
              (!al_is_int(sc)) ||
              (sc < int64_t{0}) ||
              (sc > int64_t{3}) ||
              (!al_is_int(dp)) ||
              al_is_f64(dp)) {
              return nullptr;
            } else {
              const auto u1 = xa_be_x64_avx_read_bit(ix, def_m, xa_be_x64_avx_read_bit(b, def_m, use_m));
              const auto i1 = al_if((sc == int64_t{0}), [&]() { return al_cons(al_vec_ref(env, ix), st); }, [&]() { return xa_be_x64_avx_intern(al_list(al_sym("shl"), al_vec_ref(env, ix), sc), st); });
              const auto s1 = xa_be_x64_avx_intern(
                al_list(al_sym("add"), al_vec_ref(env, b), al_head(i1)),
                al_tail(i1)
              );
              const auto s2 = [&]() -> AlVal {
                if (dp == int64_t{0}) {
                  return s1;
                } else {
                  const auto ck = xa_be_x64_avx_intern(al_list(al_sym("const"), dp), al_tail(s1));
                  return xa_be_x64_avx_intern(al_list(al_sym("add"), al_head(s1), al_head(ck)), al_tail(ck));
                }
              }();
              return al_list(
                al_vec_set(env, d, al_head(s2)),
                al_tail(s2),
                (def_m | al_shl(int64_t{1}, d)),
                u1
              );
            }
          }
          default: break;
        }
      }
      return nullptr;
    }
  }
}

/// Execute all body instructions symbolically; cap node count at 240; return `(list env nodes-vec def-m use-m)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_sym_loop(auto xs, auto env, auto st, auto def_m, auto use_m, auto cnt, auto lim_r) {
  if (al_is_null(xs)) {
    return al_list(env, xa_air_list_to_vec(al_reverse(al_head(st))), def_m, use_m);
  } else if (al_head(al_tail(st)) > int64_t{240}) {
    return nullptr;
  } else {
    const auto r = xa_be_x64_avx_sym_step(al_head(xs), env, st, def_m, use_m, cnt, lim_r);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_be_x64_avx_sym_loop(
        al_tail(xs),
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        cnt,
        lim_r
      );
    }
  }
}

/// Compute 16-bit initial-register dependency bitmask bottom-up for every DAG node `0..n-1`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_reg_masks(auto nodes, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto sp = al_vec_ref(nodes, i);
    const auto op = al_head(sp);
    const auto m = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("init"))) {
        return al_shl(int64_t{1}, al_nth(int64_t{1}, sp));
      } else if (al_equal(xar_case_k, al_sym("const"))) {
        return int64_t{0};
      } else if (al_equal(xar_case_k, al_sym("neg")) || al_equal(xar_case_k, al_sym("not")) || al_equal(xar_case_k, al_sym("shl")) || al_equal(xar_case_k, al_sym("shr")) || al_equal(xar_case_k, al_sym("ror"))) {
        return al_nth(al_fx_sub(al_fx_sub(i, int64_t{1}), al_nth(int64_t{1}, sp)), acc);
      } else {
        return (al_nth(al_fx_sub(al_fx_sub(i, int64_t{1}), al_nth(int64_t{1}, sp)), acc) | al_nth(al_fx_sub(al_fx_sub(i, int64_t{1}), al_nth(int64_t{2}, sp)), acc));
      }
    }();
    return xa_be_x64_avx_reg_masks(nodes, al_fx_add(i, int64_t{1}), n, al_cons(m, acc));
  }
}

/// Combine two affine expressions `a` and `b` (`sign = 1` for add, `-1` for sub) if i32-safe and <= 12 terms.
[[nodiscard]] AlVal xa_be_x64_avx_aff_comb(auto a, auto b, int64_t sign) {
  if (al_is_null(a) || al_is_null(b)) {
    return nullptr;
  } else {
    const auto ba = al_nth(int64_t{0}, a);
    const auto bb = al_nth(int64_t{0}, b);
    if (((sign < int64_t{0}) && (!al_is_null(bb))) || ((!al_is_null(ba)) && (!al_is_null(bb)))) {
      return nullptr;
    } else {
      const auto pa = al_nth(int64_t{1}, a);
      const auto na = al_nth(int64_t{2}, a);
      const auto ia = al_nth(int64_t{3}, a);
      const auto pb = al_if((sign > int64_t{0}), [&]() { return al_nth(int64_t{1}, b); }, [&]() { return al_nth(int64_t{2}, b); });
      const auto nb = al_if((sign > int64_t{0}), [&]() { return al_nth(int64_t{2}, b); }, [&]() { return al_nth(int64_t{1}, b); });
      const auto ib = al_if((sign > int64_t{0}), [&]() { return al_nth(int64_t{3}, b); }, [&]() { return (int64_t{0} - al_nth(int64_t{3}, b)); });
      const auto isum = (ia + ib);
      const auto p = xa_append_fast(pa, pb);
      const auto ng = xa_append_fast(na, nb);
      if (al_truthy(xa_be_x64_i32_fits(isum)) &&
        (al_fx_add(xa_list_len(p), xa_list_len(ng)) <= int64_t{12})) {
        return al_list(al_if(al_is_null(ba), [&]() { return bb; }, [&]() { return ba; }), p, ng, isum);
      } else {
        return nullptr;
      }
    }
  }
}

/// Compute bottom-up affine expression table `(list base pos neg imm)` (or nil) for every DAG node `0..n-1`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_aff_tbl(auto nodes, auto i, auto n, auto inv_m, auto tbl) {
  if (i >= n) {
    return tbl;
  } else {
    const auto sp = al_vec_ref(nodes, i);
    const auto op = al_head(sp);
    const auto v = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("init"))) {
        const auto r = al_nth(int64_t{1}, sp);
        if (!((inv_m & al_shl(int64_t{1}, r)) == int64_t{0})) {
          return al_list(nullptr, al_list(r), nullptr, int64_t{0});
        } else {
          return al_list(r, nullptr, nullptr, int64_t{0});
        }
      } else if (al_equal(xar_case_k, al_sym("const"))) {
        if (al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{1}, sp)))) {
          return al_list(nullptr, nullptr, nullptr, al_nth(int64_t{1}, sp));
        } else {
          return nullptr;
        }
      } else if (al_equal(xar_case_k, al_sym("add"))) {
        return xa_be_x64_avx_aff_comb(
          al_vec_ref(tbl, al_nth(int64_t{1}, sp)),
          al_vec_ref(tbl, al_nth(int64_t{2}, sp)),
          int64_t{1}
        );
      } else if (al_equal(xar_case_k, al_sym("sub"))) {
        return xa_be_x64_avx_aff_comb(
          al_vec_ref(tbl, al_nth(int64_t{1}, sp)),
          al_vec_ref(tbl, al_nth(int64_t{2}, sp)),
          int64_t{-1}
        );
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_avx_aff_tbl(nodes, al_fx_add(i, int64_t{1}), n, inv_m, al_vec_set(tbl, i, v));
  }
}

/// Peel an associative-commutative reduction spine of `rop` rooted at `nid` down to `(init r)`; returns terms or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_peel_red(auto nid, auto r, auto rop, auto nodes, auto rmasks, auto terms) {
  const auto sp = al_vec_ref(nodes, nid);
  const auto rbit = al_shl(int64_t{1}, r);
  if (al_eq(al_head(sp), al_sym("init")) && (al_nth(int64_t{1}, sp) == r)) {
    return terms;
  } else if (!(al_eq(al_head(sp), rop))) {
    return nullptr;
  } else {
    const auto a = al_nth(int64_t{1}, sp);
    const auto b = al_nth(int64_t{2}, sp);
    const auto ha = (!((al_vec_ref(rmasks, a) & rbit) == int64_t{0}));
    const auto hb = (!((al_vec_ref(rmasks, b) & rbit) == int64_t{0}));
    if (al_truthy(ha) && (!al_truthy(hb))) {
      return xa_be_x64_avx_peel_red(a, r, rop, nodes, rmasks, al_cons(b, terms));
    } else if (al_truthy(hb) && (!al_truthy(ha))) {
      return xa_be_x64_avx_peel_red(b, r, rop, nodes, rmasks, al_cons(a, terms));
    } else {
      return nullptr;
    }
  }
}

/// Verify no bit in `bad-m` appears in any DAG node id of `nids`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_no_bits_p(auto nids, auto rmasks, auto bad_m) {
  if (al_is_null(nids)) {
    return true;
  } else if (!((al_vec_ref(rmasks, al_head(nids)) & bad_m) == int64_t{0})) {
    return nullptr;
  } else {
    return xa_be_x64_avx_no_bits_p(al_tail(nids), rmasks, bad_m);
  }
}

/// Partition `state-m` into affine IVs `((r . delta-aff) ...)` and associative reductions `((r rop terms) ...)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_classify_loop(auto r, auto state_m, auto env, auto nodes, auto rmasks, auto affs, auto ivs, auto accs, auto acc_m, auto u_want) {
  if (r >= int64_t{16}) {
    if (al_is_null(ivs) || al_is_null(accs) || (u_want < int64_t{1})) {
      return nullptr;
    } else {
      return al_list(al_reverse(ivs), al_reverse(accs), acc_m, u_want);
    }
  } else if ((state_m & al_shl(int64_t{1}, r)) == int64_t{0}) {
    return xa_be_x64_avx_classify_loop(
      al_fx_add(r, int64_t{1}),
      state_m,
      env,
      nodes,
      rmasks,
      affs,
      ivs,
      accs,
      acc_m,
      u_want
    );
  } else {
    const auto nid = al_vec_ref(env, r);
    const auto af = al_vec_ref(affs, nid);
    if ((!al_is_null(af)) &&
      al_equal(al_nth(int64_t{0}, af), r) &&
      (al_is_pair(al_nth(int64_t{1}, af)) ||
        al_is_pair(al_nth(int64_t{2}, af)) ||
        (!(al_nth(int64_t{3}, af) == int64_t{0})))) {
      return xa_be_x64_avx_classify_loop(
        al_fx_add(r, int64_t{1}),
        state_m,
        env,
        nodes,
        rmasks,
        affs,
        al_cons(al_cons(r, al_list(nullptr, al_nth(int64_t{1}, af), al_nth(int64_t{2}, af), al_nth(int64_t{3}, af))), ivs),
        accs,
        acc_m,
        u_want
      );
    } else {
      const auto rop = al_head(al_vec_ref(nodes, nid));
      if (!(al_eq(rop, al_sym("xor")) ||
        al_eq(rop, al_sym("add")) ||
        al_eq(rop, al_sym("or")) ||
        al_eq(rop, al_sym("and")))) {
        return nullptr;
      } else {
        const auto ts = xa_be_x64_avx_peel_red(nid, r, rop, nodes, rmasks, nullptr);
        const auto nt = al_if(al_is_null(ts), [&]() { return int64_t{0}; }, [&]() { return xa_list_len(ts); });
        if ((!((nt == int64_t{1}) || (nt == int64_t{2}) || (nt == int64_t{4}))) ||
          ((u_want > int64_t{0}) && (!(nt == u_want)))) {
          return nullptr;
        } else {
          return xa_be_x64_avx_classify_loop(
            al_fx_add(r, int64_t{1}),
            state_m,
            env,
            nodes,
            rmasks,
            affs,
            ivs,
            al_cons(al_list(r, rop, ts), accs),
            (acc_m | al_shl(int64_t{1}, r)),
            nt
          );
        }
      }
    }
  }
}

/// Verify no reduction register in `acc-m` appears inside any reduction term across `accs`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_accs_clean_p(auto accs, auto rmasks, auto acc_m) {
  if (al_is_null(accs)) {
    return true;
  } else if (!(al_truthy(xa_be_x64_avx_no_bits_p(al_nth(int64_t{2}, al_head(accs)), rmasks, acc_m)))) {
    return nullptr;
  } else {
    return xa_be_x64_avx_accs_clean_p(al_tail(accs), rmasks, acc_m);
  }
}

/// Look up affine delta of IV register `r` in alist `ivs`, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_iv_delta(auto r, auto ivs) {
  if (al_is_null(ivs)) {
    return nullptr;
  } else if (al_head(al_head(ivs)) == r) {
    return al_tail(al_head(ivs));
  } else {
    return xa_be_x64_avx_iv_delta(r, al_tail(ivs));
  }
}

/// Build a 4-lane `(iv-vec r o0 o1 o2 o3)` tuple from `u` (`1`, `2`, or `4`) affine nodes of IV `r`, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_avx_make_iv_key(auto ts, auto u, auto affs, auto ivs) {
  const auto a0 = al_vec_ref(affs, al_nth(int64_t{0}, ts));
  const auto r = al_if(al_is_null(a0), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, a0); });
  const auto d = al_if(al_is_null(r), [&]() { return nullptr; }, [&]() { return xa_be_x64_avx_iv_delta(r, ivs); });
  if (al_is_null(d)) {
    return nullptr;
  } else {
    const auto o0 = al_list(nullptr, al_nth(int64_t{1}, a0), al_nth(int64_t{2}, a0), al_nth(int64_t{3}, a0));
    if (u == int64_t{1}) {
      const auto o1 = xa_be_x64_avx_aff_comb(o0, d, int64_t{1});
      const auto o2 = xa_be_x64_avx_aff_comb(o1, d, int64_t{1});
      const auto o3 = xa_be_x64_avx_aff_comb(o2, d, int64_t{1});
      if (al_is_null(o1) || al_is_null(o2) || al_is_null(o3)) {
        return nullptr;
      } else {
        return al_list(r, o0, o1, o2, o3);
      }
    } else if (u == int64_t{2}) {
      const auto a1 = al_vec_ref(affs, al_nth(int64_t{1}, ts));
      if (al_is_null(a1) || (!(al_equal(al_nth(int64_t{0}, a1), r)))) {
        return nullptr;
      } else {
        const auto o1 = al_list(nullptr, al_nth(int64_t{1}, a1), al_nth(int64_t{2}, a1), al_nth(int64_t{3}, a1));
        const auto o2 = xa_be_x64_avx_aff_comb(o0, d, int64_t{1});
        const auto o3 = xa_be_x64_avx_aff_comb(o1, d, int64_t{1});
        if (al_is_null(o2) || al_is_null(o3)) {
          return nullptr;
        } else {
          return al_list(r, o0, o1, o2, o3);
        }
      }
    } else {
      const auto a1 = al_vec_ref(affs, al_nth(int64_t{1}, ts));
      const auto a2 = al_vec_ref(affs, al_nth(int64_t{2}, ts));
      const auto a3 = al_vec_ref(affs, al_nth(int64_t{3}, ts));
      if (al_is_null(a1) ||
        al_is_null(a2) ||
        al_is_null(a3) ||
        (!(al_equal(al_nth(int64_t{0}, a1), r))) ||
        (!(al_equal(al_nth(int64_t{0}, a2), r))) ||
        (!(al_equal(al_nth(int64_t{0}, a3), r)))) {
        return nullptr;
      } else {
        return al_list(
          r,
          o0,
          al_list(nullptr, al_nth(int64_t{1}, a1), al_nth(int64_t{2}, a1), al_nth(int64_t{3}, a1)),
          al_list(nullptr, al_nth(int64_t{1}, a2), al_nth(int64_t{2}, a2), al_nth(int64_t{3}, a2)),
          al_list(nullptr, al_nth(int64_t{1}, a3), al_nth(int64_t{2}, a3), al_nth(int64_t{3}, a3))
        );
      }
    }
  }
}

/// True when all `u` nodes in `ts` share the same DAG op (and same shift/rot immediate for shifts).
// local
[[nodiscard]] AlVal xa_be_x64_avx_same_op_p(auto ts, auto op, auto imm, auto nodes) {
  if (al_is_null(ts)) {
    return true;
  } else {
    const auto sp = al_vec_ref(nodes, al_head(ts));
    if (al_eq(al_head(sp), op) && (al_is_null(imm) || al_equal(al_nth(int64_t{2}, sp), imm))) {
      return xa_be_x64_avx_same_op_p(al_tail(ts), op, imm, nodes);
    } else {
      return nullptr;
    }
  }
}

/// Extract aligned `(lhs-tuple . rhs-tuple)` child operand tuples from binary nodes `ts`, swapping commutative pairs
/// to match lane 0's operand op tags.
// local
[[nodiscard]] AlVal xa_be_x64_avx_bin_children(auto ts, auto comm_p, auto nodes) {
  const auto sp0 = al_vec_ref(nodes, al_head(ts));
  const auto a0 = al_nth(int64_t{1}, sp0);
  const auto b0 = al_nth(int64_t{2}, sp0);
  const auto op_a0 = al_head(al_vec_ref(nodes, a0));
  const auto op_b0 = al_head(al_vec_ref(nodes, b0));
  return xa_be_x64_avx_bin_ch_loop(
    al_tail(ts),
    comm_p,
    op_a0,
    op_b0,
    nodes,
    al_list(a0),
    al_list(b0)
  );
}

/// Align child operands across `ts`, swapping commutative pairs whose operand op tags match `(op-b0, op-a0)`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_bin_ch_loop(auto ts, auto comm_p, auto op_a0, auto op_b0, auto nodes, auto as, auto bs) {
  if (al_is_null(ts)) {
    return al_cons(al_reverse(as), al_reverse(bs));
  } else {
    const auto sp = al_vec_ref(nodes, al_head(ts));
    const auto a = al_nth(int64_t{1}, sp);
    const auto b = al_nth(int64_t{2}, sp);
    const auto swap = al_and(
      comm_p,
      [&]() -> AlVal {
        return ((!(al_eq(al_head(al_vec_ref(nodes, a)), op_a0))) &&
          al_eq(al_head(al_vec_ref(nodes, b)), op_a0) &&
          al_eq(al_head(al_vec_ref(nodes, a)), op_b0));
      }
    );
    return xa_be_x64_avx_bin_ch_loop(
      al_tail(ts),
      comm_p,
      op_a0,
      op_b0,
      nodes,
      al_cons(al_if(al_truthy(swap), [&]() { return b; }, [&]() { return a; }), as),
      al_cons(al_if(al_truthy(swap), [&]() { return a; }, [&]() { return b; }), bs)
    );
  }
}

/// True when every node id in `ts` equals `id0`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_all_eq_p(auto ts, auto id0) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_head(ts) == id0) {
    return xa_be_x64_avx_all_eq_p(al_tail(ts), id0);
  } else {
    return nullptr;
  }
}

/// Deduplicate `key` in `key-m` / `items-rev`: returns `(idx . (new-m . new-rev))`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_dedup_item(auto key, auto key_m, auto items_rev) {
  const auto hit = al_get(key_m, key);
  if (!al_is_null(hit)) {
    return al_cons(hit, al_cons(key_m, items_rev));
  } else {
    const auto idx = al_len(key_m);
    return al_cons(idx, al_cons(al_put(key_m, key, idx), al_cons(key, items_rev)));
  }
}

/// Iterative tail-recursive worklist unifier turning `u`-lane tuples into a shared 4-lane template DAG.
/// Stack items are either `(cons 'visit ts)` or `(cons 'build (list ts kind op imm c1 c2))`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_unify_wl(auto stk, auto memo, auto tdag_rev, auto iv_m, auto iv_rev, auto ic_m, auto ic_rev, auto u, auto nodes, auto rmasks, auto affs, auto ivs, auto state_m) {
  if (xa_list_len(tdag_rev) > int64_t{96}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return al_list(
      xa_air_list_to_vec(al_reverse(tdag_rev)),
      al_reverse(iv_rev),
      al_reverse(ic_rev),
      memo
    );
  } else {
    const auto top = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_eq(al_head(top), al_sym("build"))) {
      const auto b = al_tail(top);
      const auto ts = al_nth(int64_t{0}, b);
      const auto kind = al_nth(int64_t{1}, b);
      const auto op = al_nth(int64_t{2}, b);
      const auto imm = al_nth(int64_t{3}, b);
      const auto tid = xa_list_len(tdag_rev);
      const auto tnode = [&]() -> AlVal {
        if (al_eq(kind, al_sym("un"))) {
          return al_list(al_sym("un"), op, al_get(memo, al_nth(int64_t{4}, b)));
        } else if (al_eq(kind, al_sym("sh"))) {
          return al_list(al_sym("sh"), op, al_get(memo, al_nth(int64_t{4}, b)), imm);
        } else {
          const auto la = al_get(memo, al_nth(int64_t{4}, b));
          const auto lb = al_get(memo, al_nth(int64_t{5}, b));
          return al_list(al_sym("bin"), op, la, lb);
        }
      }();
      if (al_has(memo, ts)) {
        return xa_be_x64_avx_unify_wl(
          rest,
          memo,
          tdag_rev,
          iv_m,
          iv_rev,
          ic_m,
          ic_rev,
          u,
          nodes,
          rmasks,
          affs,
          ivs,
          state_m
        );
      } else {
        return xa_be_x64_avx_unify_wl(
          rest,
          al_put(memo, ts, tid),
          al_cons(tnode, tdag_rev),
          iv_m,
          iv_rev,
          ic_m,
          ic_rev,
          u,
          nodes,
          rmasks,
          affs,
          ivs,
          state_m
        );
      }
    } else {
      const auto ts = al_tail(top);
      if (al_has(memo, ts)) {
        return xa_be_x64_avx_unify_wl(
          rest,
          memo,
          tdag_rev,
          iv_m,
          iv_rev,
          ic_m,
          ic_rev,
          u,
          nodes,
          rmasks,
          affs,
          ivs,
          state_m
        );
      } else {
        const auto id0 = al_head(ts);
        const auto sp0 = al_vec_ref(nodes, id0);
        const auto op0 = al_head(sp0);
        const auto tid = xa_list_len(tdag_rev);
        const auto inv_leaf = al_and(
          xa_be_x64_avx_all_eq_p(al_tail(ts), id0),
          [&]() -> AlVal {
            return (((al_vec_ref(rmasks, id0) & state_m) == int64_t{0}) &&
              (al_eq(op0, al_sym("init")) || al_eq(op0, al_sym("const"))));
          }
        );
        const auto ik = al_if(al_truthy(inv_leaf), [&]() { return nullptr; }, [&]() { return xa_be_x64_avx_make_iv_key(ts, u, affs, ivs); });
        if (al_truthy(inv_leaf)) {
          const auto ckey = al_if(al_eq(op0, al_sym("init")), [&]() { return al_cons(al_sym("reg"), al_nth(int64_t{1}, sp0)); }, [&]() { return al_cons(al_sym("imm"), al_nth(int64_t{1}, sp0)); });
          const auto dd = xa_be_x64_avx_dedup_item(ckey, ic_m, ic_rev);
          const auto tnode = al_list(al_sym("inv"), al_head(dd));
          return xa_be_x64_avx_unify_wl(
            rest,
            al_put(memo, ts, tid),
            al_cons(tnode, tdag_rev),
            iv_m,
            iv_rev,
            al_head(al_tail(dd)),
            al_tail(al_tail(dd)),
            u,
            nodes,
            rmasks,
            affs,
            ivs,
            state_m
          );
        } else if (!al_is_null(ik)) {
          const auto dd = xa_be_x64_avx_dedup_item(ik, iv_m, iv_rev);
          const auto tnode = al_list(al_sym("iv"), al_head(dd));
          return xa_be_x64_avx_unify_wl(
            rest,
            al_put(memo, ts, tid),
            al_cons(tnode, tdag_rev),
            al_head(al_tail(dd)),
            al_tail(al_tail(dd)),
            ic_m,
            ic_rev,
            u,
            nodes,
            rmasks,
            affs,
            ivs,
            state_m
          );
        } else if ((al_eq(op0, al_sym("neg")) || al_eq(op0, al_sym("not"))) &&
          al_truthy(xa_be_x64_avx_same_op_p(al_tail(ts), op0, nullptr, nodes))) {
          const auto c1 = xa_be_x64_avx_nth_child(ts, int64_t{1}, nodes, nullptr);
          return xa_be_x64_avx_unify_wl(
            al_cons(al_cons(al_sym("visit"), c1), al_cons(al_cons(al_sym("build"), al_list(ts, al_sym("un"), op0, nullptr, c1, nullptr)), rest)),
            memo,
            tdag_rev,
            iv_m,
            iv_rev,
            ic_m,
            ic_rev,
            u,
            nodes,
            rmasks,
            affs,
            ivs,
            state_m
          );
        } else if ((al_eq(op0, al_sym("shl")) || al_eq(op0, al_sym("shr")) || al_eq(op0, al_sym("ror"))) &&
          al_truthy(xa_be_x64_avx_same_op_p(al_tail(ts), op0, al_nth(int64_t{2}, sp0), nodes))) {
          const auto c1 = xa_be_x64_avx_nth_child(ts, int64_t{1}, nodes, nullptr);
          return xa_be_x64_avx_unify_wl(
            al_cons(al_cons(al_sym("visit"), c1), al_cons(al_cons(al_sym("build"), al_list(ts, al_sym("sh"), op0, al_nth(int64_t{2}, sp0), c1, nullptr)), rest)),
            memo,
            tdag_rev,
            iv_m,
            iv_rev,
            ic_m,
            ic_rev,
            u,
            nodes,
            rmasks,
            affs,
            ivs,
            state_m
          );
        } else if ((al_eq(op0, al_sym("add")) ||
            al_eq(op0, al_sym("sub")) ||
            al_eq(op0, al_sym("xor")) ||
            al_eq(op0, al_sym("or")) ||
            al_eq(op0, al_sym("and")) ||
            al_eq(op0, al_sym("mul"))) &&
          al_truthy(xa_be_x64_avx_same_op_p(al_tail(ts), op0, nullptr, nodes))) {
          const auto comm = (!(al_eq(op0, al_sym("sub"))));
          const auto ch = xa_be_x64_avx_bin_children(ts, comm, nodes);
          return xa_be_x64_avx_unify_wl(
            al_cons(al_cons(al_sym("visit"), al_head(ch)), al_cons(al_cons(al_sym("visit"), al_tail(ch)), al_cons(al_cons(al_sym("build"), al_list(ts, al_sym("bin"), op0, nullptr, al_head(ch), al_tail(ch))), rest))),
            memo,
            tdag_rev,
            iv_m,
            iv_rev,
            ic_m,
            ic_rev,
            u,
            nodes,
            rmasks,
            affs,
            ivs,
            state_m
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Extract operand `idx` from every DAG node in `ts`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_nth_child(auto ts, auto idx, auto nodes, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_avx_nth_child(
      al_tail(ts),
      idx,
      nodes,
      al_cons(al_nth(idx, al_vec_ref(nodes, al_head(ts))), acc)
    );
  }
}

/// True when every IV register in `ivs` appears as the base of at least one `iv-vec` in `iv-vecs`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_all_ivs_used_p(auto ivs, auto iv_vecs) {
  if (al_is_null(ivs)) {
    return true;
  } else if (al_truthy(xa_be_x64_avx_iv_in_vecs_p(al_head(al_head(ivs)), iv_vecs))) {
    return xa_be_x64_avx_all_ivs_used_p(al_tail(ivs), iv_vecs);
  } else {
    return nullptr;
  }
}

/// True when GPR `r` appears as the base of any entry in `iv-vecs`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_iv_in_vecs_p(auto r, auto iv_vecs) {
  if (al_is_null(iv_vecs)) {
    return nullptr;
  } else if (al_nth(int64_t{0}, al_head(iv_vecs)) == r) {
    return true;
  } else {
    return xa_be_x64_avx_iv_in_vecs_p(r, al_tail(iv_vecs));
  }
}

/// Collect initial worklist `(visit ts)` for all reduction accumulators.
// local
[[nodiscard]] AlVal xa_be_x64_avx_init_wl(auto accs, auto acc) {
  if (al_is_null(accs)) {
    return al_reverse(acc);
  } else {
    return xa_be_x64_avx_init_wl(
      al_tail(accs),
      al_cons(al_cons(al_sym("visit"), al_nth(int64_t{2}, al_head(accs))), acc)
    );
  }
}

/// Map each accumulator `(r rop ts)` to `(list r rop (get memo ts))`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_acc_roots(auto accs, auto memo, auto acc) {
  if (al_is_null(accs)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(accs);
    return xa_be_x64_avx_acc_roots(
      al_tail(accs),
      memo,
      al_cons(al_list(
        al_nth(int64_t{0}, a),
        al_nth(int64_t{1}, a),
        al_get(memo, al_nth(int64_t{2}, a))
      ), acc)
    );
  }
}

/// Allocate a `vec` of length `n` filled with `v` (Stage-0 safe).
// local
[[nodiscard]] AlVal xa_be_x64_avx_mkvec(int64_t n, auto v, auto acc) {
  if (n <= int64_t{0}) {
    return xa_air_list_to_vec(acc);
  } else {
    return xa_be_x64_avx_mkvec(al_fx_sub(n, int64_t{1}), v, al_cons(v, acc));
  }
}

/// Analyze candidate counted loop `(latch, exit-live)` into a SIMD vectorization plan, or nil if ineligible.
/// Returns `(list tdag iv-vecs inv-consts acc-roots ivs u def-m use-m)`.
[[nodiscard]] AlVal xa_be_x64_avx_analyze(auto latch, auto exit_live) {
  const auto kind = al_nth(int64_t{0}, latch);
  const auto cnt = al_nth(int64_t{1}, latch);
  const auto lim_r = al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_nth(int64_t{3}, latch); }, [&]() { return nullptr; });
  const auto copy_r = al_nth(int64_t{5}, latch);
  const auto body = al_nth(int64_t{4}, latch);
  const auto init = xa_be_x64_avx_init_sym(int64_t{0}, nullptr, nullptr, AlMap{});
  const auto sym = xa_be_x64_avx_sym_loop(
    body,
    al_nth(int64_t{0}, init),
    al_nth(int64_t{1}, init),
    int64_t{0},
    int64_t{0},
    cnt,
    lim_r
  );
  if (al_is_null(sym)) {
    return nullptr;
  } else {
    const auto env = al_nth(int64_t{0}, sym);
    const auto nodes = al_nth(int64_t{1}, sym);
    const auto def_m = al_nth(int64_t{2}, sym);
    const auto use_m = al_nth(int64_t{3}, sym);
    const auto c_bit = al_if((copy_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, copy_r); }, [&]() { return int64_t{0}; });
    const auto c_bad = ((copy_r >= int64_t{0}) && (!((use_m & c_bit) == int64_t{0})));
    const auto lm_r = al_if(al_eq(kind, al_sym("jl-m")), [&]() { return al_tail(al_nth(int64_t{3}, latch)); }, [&]() { return int64_t{-1}; });
    const auto lm_bad = ((lm_r >= int64_t{0}) &&
      (!((((def_m | use_m) | (exit_live & int64_t{65535})) & al_shl(int64_t{1}, lm_r)) == int64_t{0})));
    const auto eff_exit = ((exit_live & int64_t{65535}) & (int64_t{65535} ^ c_bit));
    const auto state_m = (def_m & (use_m | eff_exit));
    const auto inv_m = (use_m & (int64_t{65535} ^ def_m));
    const auto nn = al_len(nodes);
    if (al_truthy(c_bad) || al_truthy(lm_bad) || (state_m == int64_t{0}) || (nn < int64_t{17})) {
      return nullptr;
    } else {
      const auto rmasks = xa_be_x64_avx_reg_masks(nodes, int64_t{0}, nn, nullptr);
      const auto affs = xa_be_x64_avx_aff_tbl(
        nodes,
        int64_t{0},
        nn,
        inv_m,
        xa_be_x64_avx_mkvec(nn, nullptr, nullptr)
      );
      const auto cls = xa_be_x64_avx_classify_loop(
        int64_t{0},
        state_m,
        env,
        nodes,
        rmasks,
        affs,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0}
      );
      if (al_is_null(cls) ||
        (!(al_truthy(xa_be_x64_avx_accs_clean_p(al_nth(int64_t{1}, cls), rmasks, al_nth(int64_t{2}, cls)))))) {
        return nullptr;
      } else {
        const auto ivs = al_nth(int64_t{0}, cls);
        const auto accs = al_nth(int64_t{1}, cls);
        const auto u = al_nth(int64_t{3}, cls);
        const auto uni = xa_be_x64_avx_unify_wl(
          xa_be_x64_avx_init_wl(accs, nullptr),
          AlMap{},
          nullptr,
          AlMap{},
          nullptr,
          AlMap{},
          nullptr,
          u,
          nodes,
          rmasks,
          affs,
          ivs,
          state_m
        );
        if (al_is_null(uni) ||
          (!(al_truthy(xa_be_x64_avx_all_ivs_used_p(ivs, al_nth(int64_t{1}, uni)))))) {
          return nullptr;
        } else {
          const auto tdag = al_nth(int64_t{0}, uni);
          const auto iv_vecs = al_nth(int64_t{1}, uni);
          const auto inv_consts = al_nth(int64_t{2}, uni);
          const auto acc_roots = xa_be_x64_avx_acc_roots(accs, al_nth(int64_t{3}, uni), nullptr);
          if (al_len(tdag) < int64_t{2}) {
            return nullptr;
          } else {
            return al_list(tdag, iv_vecs, inv_consts, acc_roots, ivs, u, def_m, use_m);
          }
        }
      }
    }
  }
}

/// Count how many branches or label references (`5/6/7/8/9/15/16/47`) in `ir` target label `lh`.
[[nodiscard]] int64_t xa_be_x64_lf_count_refs(auto ir, auto lh, int64_t n) {
  if (al_is_null(ir)) {
    return n;
  } else {
    const auto ins = al_head(ir);
    const auto op = al_head(ins);
    const auto hit = [&]() -> AlVal {
      if ((op == int64_t{5}) || (op == int64_t{6}) || (op == int64_t{15}) || (op == int64_t{16})) {
        return al_equal(al_nth(int64_t{2}, ins), lh);
      } else if ((op == int64_t{7}) || (op == int64_t{8}) || (op == int64_t{9}) || (op == int64_t{47})) {
        return al_equal(al_nth(int64_t{1}, ins), lh);
      } else {
        return nullptr;
      }
    }();
    return xa_be_x64_lf_count_refs(
      al_tail(ir),
      lh,
      al_if(al_truthy(hit), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// True when reversed prefix `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` via `(1 idx-r cnt) (36 idx-r 3)`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_pre_idx_ok_p(auto acc, auto cnt, auto idx_r) {
  if (al_is_null(acc)) {
    return nullptr;
  } else {
    const auto ins = al_head(acc);
    const auto op = al_head(ins);
    if ((op == int64_t{51}) ||
      (op == int64_t{191}) ||
      (op == int64_t{5}) ||
      (op == int64_t{6}) ||
      (op == int64_t{10}) ||
      (op == int64_t{22}) ||
      (op == int64_t{28}) ||
      (op == int64_t{263}) ||
      (((op == int64_t{1}) || (op == int64_t{4})) &&
        (!(al_nth(int64_t{1}, ins) == idx_r)) &&
        (!(al_nth(int64_t{1}, ins) == cnt)))) {
      return xa_be_x64_lf_pre_idx_ok_p(al_tail(acc), cnt, idx_r);
    } else if ((op == int64_t{36}) &&
      (al_nth(int64_t{1}, ins) == idx_r) &&
      (al_nth(int64_t{2}, ins) == int64_t{3}) &&
      al_is_pair(al_tail(acc))) {
      const auto p = al_head(al_tail(acc));
      return ((al_head(p) == int64_t{1}) &&
        (al_nth(int64_t{1}, p) == idx_r) &&
        (al_nth(int64_t{2}, p) == cnt));
    } else {
      return nullptr;
    }
  }
}

/// Return `(cons read-mask write-mask)` for pure 64-bit register ALU instructions (forbidding rsp/rbp writes), else nil.
// local
[[nodiscard]] AlVal xa_be_x64_lf_alu_rw(auto ins) {
  const auto op = al_head(ins);
  if (op == int64_t{1}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    if ((d == int64_t{4}) || (d == int64_t{5}) || (s == int64_t{4}) || (s == int64_t{5})) {
      return nullptr;
    } else {
      return al_cons(al_shl(int64_t{1}, s), al_shl(int64_t{1}, d));
    }
  } else if (op == int64_t{4}) {
    const auto d = al_nth(int64_t{1}, ins);
    if ((d == int64_t{4}) || (d == int64_t{5})) {
      return nullptr;
    } else {
      return al_cons(int64_t{0}, al_shl(int64_t{1}, d));
    }
  } else if ((op == int64_t{11}) ||
    (op == int64_t{12}) ||
    (op == int64_t{34}) ||
    (op == int64_t{35}) ||
    (op == int64_t{36}) ||
    (op == int64_t{183})) {
    const auto d = al_nth(int64_t{1}, ins);
    if ((d == int64_t{4}) || (d == int64_t{5})) {
      return nullptr;
    } else {
      return al_cons(al_shl(int64_t{1}, d), al_shl(int64_t{1}, d));
    }
  } else if (op == int64_t{14}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    if ((d == int64_t{4}) || (d == int64_t{5}) || (s == int64_t{4}) || (s == int64_t{5})) {
      return nullptr;
    } else {
      return al_cons(al_shl(int64_t{1}, s), al_shl(int64_t{1}, d));
    }
  } else if ((op == int64_t{23}) ||
    (op == int64_t{24}) ||
    (op == int64_t{25}) ||
    (op == int64_t{26}) ||
    (op == int64_t{27}) ||
    (op == int64_t{37})) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    if ((d == int64_t{4}) || (d == int64_t{5}) || (s == int64_t{4}) || (s == int64_t{5})) {
      return nullptr;
    } else {
      return al_cons((al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s)), al_shl(int64_t{1}, d));
    }
  } else if (op == int64_t{148}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto x = al_nth(int64_t{3}, ins);
    if ((d == int64_t{4}) ||
      (d == int64_t{5}) ||
      (b == int64_t{4}) ||
      (b == int64_t{5}) ||
      (x == int64_t{4}) ||
      (x == int64_t{5})) {
      return nullptr;
    } else {
      return al_cons((al_shl(int64_t{1}, b) | al_shl(int64_t{1}, x)), al_shl(int64_t{1}, d));
    }
  } else if (op == int64_t{163}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto s = al_nth(int64_t{2}, ins);
    if ((d == int64_t{4}) || (d == int64_t{5}) || (s == int64_t{4}) || (s == int64_t{5})) {
      return nullptr;
    } else {
      return al_cons(al_if((d == s), [&]() { return int64_t{0}; }, [&]() { return (al_shl(int64_t{1}, d) | al_shl(int64_t{1}, s)); }), al_shl(int64_t{1}, d));
    }
  } else {
    return nullptr;
  }
}

/// Compute `(list live-in-mask read-mask write-mask)` for a pure-ALU sequence `xs`, or nil if any op is non-ALU.
// local
[[nodiscard]] AlVal xa_be_x64_lf_seq_rw(auto xs, auto lin, auto rm, auto wm) {
  if (al_is_null(xs)) {
    return al_list(lin, rm, wm);
  } else {
    const auto rw = xa_be_x64_lf_alu_rw(al_head(xs));
    if (al_is_null(rw)) {
      return nullptr;
    } else {
      const auto r = al_head(rw);
      const auto w = al_tail(rw);
      return xa_be_x64_lf_seq_rw(al_tail(xs), (lin | (r & (wm ^ int64_t{-1}))), (rm | r), (wm | w));
    }
  }
}

/// Sink flag-free `lea d, [cnt + k]` past non-`lea` pure-ALU ops that neither read/write `d` nor write `cnt`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_sink1(auto ins, auto xs, auto cnt, auto moved, auto acc) {
  const auto d = al_nth(int64_t{1}, ins);
  const auto dm = al_shl(int64_t{1}, d);
  const auto dwm = (dm | al_shl(int64_t{1}, cnt));
  if (al_is_null(xs)) {
    return al_cons(moved, al_reverse(al_cons(ins, acc)));
  } else {
    const auto nxt = al_head(xs);
    const auto rw = al_if((al_head(nxt) == int64_t{14}), [&]() { return nullptr; }, [&]() { return xa_be_x64_lf_alu_rw(nxt); });
    if ((!al_is_null(rw)) &&
      ((al_head(rw) & dm) == int64_t{0}) &&
      ((al_tail(rw) & dwm) == int64_t{0})) {
      return xa_be_x64_lf_sink1(ins, al_tail(xs), cnt, true, al_cons(nxt, acc));
    } else {
      return al_cons(moved, xa_rev_prepend(al_cons(ins, acc), xs));
    }
  }
}

/// Re-pair scheduler-hoisted `lea d, [cnt + 64/128/192/256]` or `add cnt, 32/256` with adjacent `sar`/`187`/latch ops.
// local
[[nodiscard]] AlVal xa_be_x64_lf_norm_leas(auto xs, auto cnt, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    const auto hoist_p = al_or(
      al_and(
        (op == int64_t{14}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{2}, ins) == cnt),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto d = al_nth(int64_t{1}, ins);
                const auto k = al_nth(int64_t{3}, ins);
                return (((d == cnt) && ((k == int64_t{256}) || (k == int64_t{32}))) ||
                  ((!(d == cnt)) && ((k == int64_t{64}) || (k == int64_t{128}) || (k == int64_t{192}))));
              }();
            }
          );
        }
      ),
      [&]() -> AlVal {
        return ((op == int64_t{11}) &&
          (al_nth(int64_t{1}, ins) == cnt) &&
          al_is_int(al_nth(int64_t{2}, ins)) &&
          ((al_nth(int64_t{2}, ins) == int64_t{256}) || (al_nth(int64_t{2}, ins) == int64_t{32})));
      }
    );
    if (al_truthy(hoist_p)) {
      const auto sr = xa_be_x64_lf_sink1(ins, r1, cnt, nullptr, nullptr);
      if (al_truthy(al_head(sr))) {
        return xa_be_x64_lf_norm_leas(al_tail(sr), cnt, acc);
      } else {
        return xa_be_x64_lf_norm_leas(r1, cnt, al_cons(ins, acc));
      }
    } else {
      return xa_be_x64_lf_norm_leas(r1, cnt, al_cons(ins, acc));
    }
  }
}

/// Match a 4-lane load-fold latch at the tail of `orig-rev`: `(step) [untag] (cmp cnt lim) (5/6 "l" lh)`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_match_latch(auto orig_rev, auto acc) {
  const auto jcc = al_head(orig_rev);
  const auto r0 = al_tail(orig_rev);
  if (al_is_null(r0) ||
    (!(((al_head(jcc) == int64_t{5}) || (al_head(jcc) == int64_t{6})) &&
      al_equal(al_nth(int64_t{1}, jcc), "l")))) {
    return nullptr;
  } else {
    const auto cmp = al_head(r0);
    const auto cop = al_head(cmp);
    const auto r1_raw = al_tail(r0);
    const auto cm = [&]() -> AlVal {
      if ((cop == int64_t{22}) &&
        (!(al_nth(int64_t{1}, cmp) == al_nth(int64_t{2}, cmp))) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{5})) &&
        (!(al_nth(int64_t{2}, cmp) == int64_t{4})) &&
        (!(al_nth(int64_t{2}, cmp) == int64_t{5}))) {
        return al_list(al_sym("jl-r"), al_nth(int64_t{1}, cmp), al_nth(int64_t{2}, cmp));
      } else if ((cop == int64_t{10}) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{5}))) {
        return al_list(al_sym("jl-i"), al_nth(int64_t{1}, cmp), al_nth(int64_t{2}, cmp));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(cm) || al_is_null(r1_raw)) {
      return nullptr;
    } else {
      const auto kind = al_nth(int64_t{0}, cm);
      const auto cnt = al_nth(int64_t{1}, cm);
      const auto lim = al_nth(int64_t{2}, cm);
      const auto r1 = al_reverse(xa_be_x64_lf_norm_leas(al_reverse(r1_raw), cnt, nullptr));
      const auto i0 = al_head(r1);
      const auto has_u = al_and(
        (al_head(i0) == int64_t{36}),
        [&]() -> AlVal {
          return al_and(
            (al_nth(int64_t{2}, i0) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(r1)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto p = al_head(al_tail(r1));
                    return ((al_head(p) == int64_t{1}) &&
                      (al_nth(int64_t{1}, p) == al_nth(int64_t{1}, i0)) &&
                      (al_nth(int64_t{2}, p) == cnt) &&
                      (!(al_nth(int64_t{1}, i0) == cnt)) &&
                      (!(al_nth(int64_t{1}, i0) == int64_t{4})) &&
                      (!(al_nth(int64_t{1}, i0) == int64_t{5})));
                  }();
                }
              );
            }
          );
        }
      );
      const auto idx_r = al_if(al_truthy(has_u), [&]() { return al_nth(int64_t{1}, i0); }, [&]() { return int64_t{-1}; });
      const auto r2 = al_if(al_truthy(has_u), [&]() { return al_tail(al_tail(r1)); }, [&]() { return r1; });
      if (al_is_null(r2) ||
        (al_truthy(has_u) && (!(al_truthy(xa_be_x64_lf_pre_idx_ok_p(acc, cnt, idx_r)))))) {
        return nullptr;
      } else {
        const auto st = al_head(r2);
        const auto sop = al_head(st);
        const auto step = [&]() -> AlVal {
          if ((sop == int64_t{14}) && (al_nth(int64_t{1}, st) == cnt) && (al_nth(int64_t{2}, st) == cnt)) {
            return al_nth(int64_t{3}, st);
          } else if ((sop == int64_t{11}) && (al_nth(int64_t{1}, st) == cnt)) {
            return al_nth(int64_t{2}, st);
          } else {
            return int64_t{0};
          }
        }();
        if ((step == int64_t{256}) || ((!al_truthy(has_u)) && (step == int64_t{32}))) {
          return al_list(kind, cnt, lim, idx_r, step, al_reverse(al_tail(r2)));
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Match the header load of lane `j` (`0..3`) at the front of `xs`, returning `(list dst base disp ix rest)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_lf_lane_hdr(auto xs, int64_t j, int64_t step, auto cnt, auto idx_r) {
  if (al_is_pair(xs) &&
    ((al_head(al_head(xs)) == int64_t{51}) || (al_head(al_head(xs)) == int64_t{191}))) {
    return xa_be_x64_lf_lane_hdr(al_tail(xs), j, step, cnt, idx_r);
  } else if (step == int64_t{32}) {
    if (al_is_null(xs)) {
      return nullptr;
    } else {
      const auto i0 = al_head(xs);
      if ((al_head(i0) == int64_t{187}) && (al_nth(int64_t{3}, i0) == cnt)) {
        return al_list(
          al_nth(int64_t{1}, i0),
          al_nth(int64_t{2}, i0),
          al_fx_sub(xa_be_x64_avx_imm4(i0), al_fx_mul(int64_t{8}, j)),
          int64_t{-1},
          al_tail(xs)
        );
      } else {
        return nullptr;
      }
    }
  } else if ((j == int64_t{0}) && (idx_r >= int64_t{0})) {
    if (al_is_null(xs)) {
      return nullptr;
    } else {
      const auto i0 = al_head(xs);
      if ((al_head(i0) == int64_t{187}) && (al_nth(int64_t{3}, i0) == idx_r)) {
        return al_list(
          al_nth(int64_t{1}, i0),
          al_nth(int64_t{2}, i0),
          xa_be_x64_avx_imm4(i0),
          idx_r,
          al_tail(xs)
        );
      } else {
        return nullptr;
      }
    }
  } else if (al_is_null(xs) || al_is_null(al_tail(xs)) || al_is_null(al_tail(al_tail(xs)))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto i1 = al_head(al_tail(xs));
    const auto i2 = al_nth(int64_t{2}, xs);
    const auto o0 = al_head(i0);
    const auto ix = [&]() -> AlVal {
      if (j == int64_t{0}) {
        if ((o0 == int64_t{1}) && (al_nth(int64_t{2}, i0) == cnt)) {
          return al_nth(int64_t{1}, i0);
        } else {
          return int64_t{-1};
        }
      } else if ((o0 == int64_t{14}) &&
        (al_nth(int64_t{2}, i0) == cnt) &&
        (al_nth(int64_t{3}, i0) == al_fx_mul(int64_t{64}, j))) {
        return al_nth(int64_t{1}, i0);
      } else {
        return int64_t{-1};
      }
    }();
    if ((ix >= int64_t{0}) &&
      (!(ix == int64_t{4})) &&
      (!(ix == int64_t{5})) &&
      (!(ix == cnt)) &&
      (al_head(i1) == int64_t{36}) &&
      (al_nth(int64_t{1}, i1) == ix) &&
      (al_nth(int64_t{2}, i1) == int64_t{3}) &&
      (al_head(i2) == int64_t{187}) &&
      (al_nth(int64_t{3}, i2) == ix)) {
      return al_list(
        al_nth(int64_t{1}, i2),
        al_nth(int64_t{2}, i2),
        xa_be_x64_avx_imm4(i2),
        ix,
        al_tail(al_tail(al_tail(xs)))
      );
    } else {
      return nullptr;
    }
  }
}

/// Return explicit 5th-operand displacement of `(187 dst base idx [disp])` (0 when omitted).
// local
[[nodiscard]] AlVal xa_be_x64_avx_imm4(auto ins) {
  if (al_is_pair(al_tail(al_tail(al_tail(al_tail(ins)))))) {
    return al_nth(int64_t{4}, ins);
  } else {
    return int64_t{0};
  }
}

/// Scan forward in `xs` collecting one lane's instructions until the next lane header `j+1` (or end when `j=3`).
// local
[[nodiscard]] AlVal xa_be_x64_lf_take_lane(auto xs, int64_t j, int64_t step, auto cnt, auto idx_r, auto acc) {
  if (al_is_null(xs)) {
    if (j == int64_t{3}) {
      return al_cons(al_reverse(acc), nullptr);
    } else {
      return nullptr;
    }
  } else if ((j < int64_t{3}) &&
    (!(al_is_null(xa_be_x64_lf_lane_hdr(xs, al_fx_add(j, int64_t{1}), step, cnt, idx_r))))) {
    return al_cons(al_reverse(acc), xs);
  } else if (al_is_null(xa_be_x64_lf_alu_rw(al_head(xs)))) {
    return nullptr;
  } else {
    return xa_be_x64_lf_take_lane(al_tail(xs), j, step, cnt, idx_r, al_cons(al_head(xs), acc));
  }
}

/// Split a 4-lane contiguous u64 load loop body into `(list dst base disp idx-mask lane0)` when all 4 lanes match.
// local
[[nodiscard]] AlVal xa_be_x64_lf_split_lanes(auto body, int64_t step, auto cnt, auto idx_r) {
  const auto h0 = xa_be_x64_lf_lane_hdr(body, int64_t{0}, step, cnt, idx_r);
  if (al_is_null(h0)) {
    return nullptr;
  } else {
    const auto dst = al_nth(int64_t{0}, h0);
    const auto base = al_nth(int64_t{1}, h0);
    const auto disp = al_nth(int64_t{2}, h0);
    const auto ix0 = al_nth(int64_t{3}, h0);
    const auto t0 = xa_be_x64_lf_take_lane(al_nth(int64_t{4}, h0), int64_t{0}, step, cnt, idx_r, nullptr);
    if (al_is_null(t0) ||
      (base == int64_t{4}) ||
      (base == int64_t{5}) ||
      (base == cnt) ||
      (dst == int64_t{4}) ||
      (dst == int64_t{5}) ||
      (dst == base) ||
      (dst == cnt) ||
      (!al_truthy(xa_be_x64_i32_fits(disp)))) {
      return nullptr;
    } else {
      const auto l0 = al_head(t0);
      const auto h1 = xa_be_x64_lf_lane_hdr(al_tail(t0), int64_t{1}, step, cnt, idx_r);
      const auto t1 = al_if(al_is_null(h1), [&]() { return nullptr; }, [&]() { return xa_be_x64_lf_take_lane(al_nth(int64_t{4}, h1), int64_t{1}, step, cnt, idx_r, nullptr); });
      const auto h2 = al_if(al_is_null(t1), [&]() { return nullptr; }, [&]() { return xa_be_x64_lf_lane_hdr(al_tail(t1), int64_t{2}, step, cnt, idx_r); });
      const auto t2 = al_if(al_is_null(h2), [&]() { return nullptr; }, [&]() { return xa_be_x64_lf_take_lane(al_nth(int64_t{4}, h2), int64_t{2}, step, cnt, idx_r, nullptr); });
      const auto h3 = al_if(al_is_null(t2), [&]() { return nullptr; }, [&]() { return xa_be_x64_lf_lane_hdr(al_tail(t2), int64_t{3}, step, cnt, idx_r); });
      const auto t3 = al_if(al_is_null(h3), [&]() { return nullptr; }, [&]() { return xa_be_x64_lf_take_lane(al_nth(int64_t{4}, h3), int64_t{3}, step, cnt, idx_r, nullptr); });
      if (al_is_null(t3) ||
        (!al_is_null(al_tail(t3))) ||
        (!((al_nth(int64_t{0}, h1) == dst) &&
          (al_nth(int64_t{1}, h1) == base) &&
          (al_nth(int64_t{2}, h1) == disp))) ||
        (!((al_nth(int64_t{0}, h2) == dst) &&
          (al_nth(int64_t{1}, h2) == base) &&
          (al_nth(int64_t{2}, h2) == disp))) ||
        (!((al_nth(int64_t{0}, h3) == dst) &&
          (al_nth(int64_t{1}, h3) == base) &&
          (al_nth(int64_t{2}, h3) == disp))) ||
        (!(al_equal(l0, al_head(t1)) && al_equal(l0, al_head(t2)) && al_equal(l0, al_head(t3))))) {
        return nullptr;
      } else {
        const auto ixm = (al_if((ix0 >= int64_t{0}), [&]() { return al_shl(int64_t{1}, ix0); }, [&]() { return int64_t{0}; }) | (al_if((al_nth(int64_t{3}, h1) >= int64_t{0}), [&]() { return al_shl(int64_t{1}, al_nth(int64_t{3}, h1)); }, [&]() { return int64_t{0}; }) | (al_if((al_nth(int64_t{3}, h2) >= int64_t{0}), [&]() { return al_shl(int64_t{1}, al_nth(int64_t{3}, h2)); }, [&]() { return int64_t{0}; }) | al_if((al_nth(int64_t{3}, h3) >= int64_t{0}), [&]() { return al_shl(int64_t{1}, al_nth(int64_t{3}, h3)); }, [&]() { return int64_t{0}; }))));
        return al_list(dst, base, disp, ixm, l0);
      }
    }
  }
}

/// Intern invariant `(tag . val)` into `inv-m`/`inv-rev` and append `('inv idx)` to reversed `nodes`.
// local
[[nodiscard]] AlVal xa_be_x64_lf_inv(auto ck, auto nodes, auto nn, auto inv_m, auto inv_rev) {
  const auto hit = al_get(inv_m, ck);
  if (!al_is_null(hit)) {
    return al_list(al_tail(hit), nodes, nn, inv_m, inv_rev);
  } else {
    const auto idx = al_len(inv_m);
    return al_list(
      nn,
      al_cons(al_list(al_sym("inv"), idx), nodes),
      al_fx_add(nn, int64_t{1}),
      al_put(inv_m, ck, al_cons(idx, nn)),
      al_cons(ck, inv_rev)
    );
  }
}

/// Resolve source register `r` in `prep` DAG: either already computed in `env` or strictly loop-invariant (`not in lane-wmask`).
// local
[[nodiscard]] AlVal xa_be_x64_lf_src(auto r, auto env, auto lane_wmask, auto nodes, auto nn, auto inv_m, auto inv_rev) {
  if (al_has(env, r)) {
    return al_list(al_get(env, r), nodes, nn, inv_m, inv_rev);
  } else if ((!(r == int64_t{4})) &&
    (!(r == int64_t{5})) &&
    ((lane_wmask & al_shl(int64_t{1}, r)) == int64_t{0})) {
    return xa_be_x64_lf_inv(al_cons(al_sym("reg"), r), nodes, nn, inv_m, inv_rev);
  } else {
    return nullptr;
  }
}

/// Build the longest pure-ALU `prep` DAG prefix of `lane`, stopping at the first loop-carried `fold` instruction.
// local
[[nodiscard]] AlVal xa_be_x64_lf_build_prep(auto xs, auto lane_wmask, auto env, auto nodes, auto nn, auto inv_m, auto inv_rev, auto pwm, auto has_mul) {
  if (al_is_null(xs)) {
    return al_list(nullptr, env, nodes, inv_rev, pwm, has_mul);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (op == int64_t{1}) {
      const auto sr = xa_be_x64_lf_src(al_nth(int64_t{2}, ins), env, lane_wmask, nodes, nn, inv_m, inv_rev);
      if (al_is_null(sr)) {
        return al_list(xs, env, nodes, inv_rev, pwm, has_mul);
      } else {
        return xa_be_x64_lf_build_prep(
          r1,
          lane_wmask,
          al_put(env, al_nth(int64_t{1}, ins), al_nth(int64_t{0}, sr)),
          al_nth(int64_t{1}, sr),
          al_nth(int64_t{2}, sr),
          al_nth(int64_t{3}, sr),
          al_nth(int64_t{4}, sr),
          (pwm | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))),
          has_mul
        );
      }
    } else if (op == int64_t{4}) {
      const auto k = al_nth(int64_t{2}, ins);
      if (!(al_is_int(k) && (!al_is_f64(k)))) {
        return al_list(xs, env, nodes, inv_rev, pwm, has_mul);
      } else {
        const auto ir = xa_be_x64_lf_inv(al_cons(al_sym("imm"), k), nodes, nn, inv_m, inv_rev);
        return xa_be_x64_lf_build_prep(
          r1,
          lane_wmask,
          al_put(env, al_nth(int64_t{1}, ins), al_nth(int64_t{0}, ir)),
          al_nth(int64_t{1}, ir),
          al_nth(int64_t{2}, ir),
          al_nth(int64_t{3}, ir),
          al_nth(int64_t{4}, ir),
          (pwm | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))),
          has_mul
        );
      }
    } else if ((op == int64_t{163}) && (al_nth(int64_t{1}, ins) == al_nth(int64_t{2}, ins))) {
      const auto ir = xa_be_x64_lf_inv(al_cons(al_sym("imm"), int64_t{0}), nodes, nn, inv_m, inv_rev);
      return xa_be_x64_lf_build_prep(
        r1,
        lane_wmask,
        al_put(env, al_nth(int64_t{1}, ins), al_nth(int64_t{0}, ir)),
        al_nth(int64_t{1}, ir),
        al_nth(int64_t{2}, ir),
        al_nth(int64_t{3}, ir),
        al_nth(int64_t{4}, ir),
        (pwm | al_shl(int64_t{1}, al_nth(int64_t{1}, ins))),
        has_mul
      );
    } else if ((op == int64_t{11}) || (op == int64_t{12}) || (op == int64_t{14})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_if((op == int64_t{14}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return d; });
      const auto k = al_if((op == int64_t{14}), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
      const auto sr = al_if((al_is_int(k) && (!al_is_f64(k))), [&]() { return xa_be_x64_lf_src(s, env, lane_wmask, nodes, nn, inv_m, inv_rev); }, [&]() { return nullptr; });
      if (al_is_null(sr)) {
        return al_list(xs, env, nodes, inv_rev, pwm, has_mul);
      } else if (k == int64_t{0}) {
        return xa_be_x64_lf_build_prep(
          r1,
          lane_wmask,
          al_put(env, d, al_nth(int64_t{0}, sr)),
          al_nth(int64_t{1}, sr),
          al_nth(int64_t{2}, sr),
          al_nth(int64_t{3}, sr),
          al_nth(int64_t{4}, sr),
          (pwm | al_shl(int64_t{1}, d)),
          has_mul
        );
      } else {
        const auto ir = xa_be_x64_lf_inv(
          al_cons(al_sym("imm"), k),
          al_nth(int64_t{1}, sr),
          al_nth(int64_t{2}, sr),
          al_nth(int64_t{3}, sr),
          al_nth(int64_t{4}, sr)
        );
        const auto bop = ((op == int64_t{12}) ? al_sym("sub") : al_sym("add"));
        const auto nd = al_list(al_sym("bin"), bop, al_nth(int64_t{0}, sr), al_nth(int64_t{0}, ir));
        return xa_be_x64_lf_build_prep(
          r1,
          lane_wmask,
          al_put(env, d, al_nth(int64_t{2}, ir)),
          al_cons(nd, al_nth(int64_t{1}, ir)),
          al_fx_add(al_nth(int64_t{2}, ir), int64_t{1}),
          al_nth(int64_t{3}, ir),
          al_nth(int64_t{4}, ir),
          (pwm | al_shl(int64_t{1}, d)),
          has_mul
        );
      }
    } else if ((op == int64_t{34}) || (op == int64_t{35}) || (op == int64_t{183})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto k = al_nth(int64_t{2}, ins);
      const auto sr = al_if(((k >= int64_t{1}) && (k <= int64_t{63})), [&]() { return xa_be_x64_lf_src(d, env, lane_wmask, nodes, nn, inv_m, inv_rev); }, [&]() { return nullptr; });
      if (al_is_null(sr)) {
        return al_list(xs, env, nodes, inv_rev, pwm, has_mul);
      } else {
        const auto nd = al_list(
          al_sym("sh"),
          [&]() -> AlVal {
            const auto xar_case_k = op;
            if (al_is_int(xar_case_k)) {
              switch (al_int(xar_case_k)) {
                case int64_t{34}:
                {
                  return al_sym("shl");
                }
                case int64_t{35}:
                {
                  return al_sym("shr");
                }
                default: break;
              }
            }
            return al_sym("ror");
          }(),
          al_nth(int64_t{0}, sr),
          k
        );
        return xa_be_x64_lf_build_prep(
          r1,
          lane_wmask,
          al_put(env, d, al_nth(int64_t{2}, sr)),
          al_cons(nd, al_nth(int64_t{1}, sr)),
          al_fx_add(al_nth(int64_t{2}, sr), int64_t{1}),
          al_nth(int64_t{3}, sr),
          al_nth(int64_t{4}, sr),
          (pwm | al_shl(int64_t{1}, d)),
          has_mul
        );
      }
    } else if ((op == int64_t{23}) ||
      (op == int64_t{24}) ||
      (op == int64_t{25}) ||
      (op == int64_t{26}) ||
      (op == int64_t{27}) ||
      (op == int64_t{37})) {
      const auto d = al_nth(int64_t{1}, ins);
      const auto s = al_nth(int64_t{2}, ins);
      const auto sa = xa_be_x64_lf_src(d, env, lane_wmask, nodes, nn, inv_m, inv_rev);
      const auto sb = [&]() -> AlVal {
        if (al_is_null(sa)) {
          return nullptr;
        } else {
          return xa_be_x64_lf_src(
            s,
            env,
            lane_wmask,
            al_nth(int64_t{1}, sa),
            al_nth(int64_t{2}, sa),
            al_nth(int64_t{3}, sa),
            al_nth(int64_t{4}, sa)
          );
        }
      }();
      if (al_is_null(sb)) {
        return al_list(xs, env, nodes, inv_rev, pwm, has_mul);
      } else {
        const auto nd = al_list(
          al_sym("bin"),
          [&]() -> AlVal {
            const auto xar_case_k = op;
            if (al_is_int(xar_case_k)) {
              switch (al_int(xar_case_k)) {
                case int64_t{23}:
                {
                  return al_sym("add");
                }
                case int64_t{24}:
                {
                  return al_sym("sub");
                }
                case int64_t{25}:
                {
                  return al_sym("or");
                }
                case int64_t{26}:
                {
                  return al_sym("and");
                }
                case int64_t{27}:
                {
                  return al_sym("xor");
                }
                default: break;
              }
            }
            return al_sym("mul");
          }(),
          al_nth(int64_t{0}, sa),
          al_nth(int64_t{0}, sb)
        );
        return xa_be_x64_lf_build_prep(
          r1,
          lane_wmask,
          al_put(env, d, al_nth(int64_t{2}, sb)),
          al_cons(nd, al_nth(int64_t{1}, sb)),
          al_fx_add(al_nth(int64_t{2}, sb), int64_t{1}),
          al_nth(int64_t{3}, sb),
          al_nth(int64_t{4}, sb),
          (pwm | al_shl(int64_t{1}, d)),
          al_or(has_mul, [&]() -> AlVal { return (op == int64_t{37}); })
        );
      }
    } else {
      return al_list(xs, env, nodes, inv_rev, pwm, has_mul);
    }
  }
}

/// Return the sole bit index (`0..15`) when 16-bit mask `m` is a power of two, else `-1`.
// local
[[nodiscard]] int64_t xa_be_x64_lf_single_bit(int64_t m, int64_t i) {
  if ((m <= int64_t{0}) || (!((m & al_fx_sub(m, int64_t{1})) == int64_t{0}))) {
    return int64_t{-1};
  } else if (!((m & al_shl(int64_t{1}, i)) == int64_t{0})) {
    return i;
  } else {
    return xa_be_x64_lf_single_bit(m, al_fx_add(i, int64_t{1}));
  }
}

/// Analyze a single-block counted loop for 4-lane AVX2 u64 load-prep + serial scalar fold; returns plan list or nil.
[[nodiscard]] AlVal xa_be_x64_lf_analyze(auto orig_rev, auto acc, auto entry_live, auto exit_live, int64_t ref_cnt) {
  if ((!(ref_cnt == int64_t{1})) ||
    (!((entry_live & int64_t{65536}) == int64_t{0})) ||
    (!((exit_live & int64_t{65536}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto lm = xa_be_x64_lf_match_latch(orig_rev, acc);
    if (al_is_null(lm)) {
      return nullptr;
    } else {
      const auto kind = al_nth(int64_t{0}, lm);
      const auto cnt = al_nth(int64_t{1}, lm);
      const auto lim = al_nth(int64_t{2}, lm);
      const auto idx_r = al_nth(int64_t{3}, lm);
      const auto step = al_nth(int64_t{4}, lm);
      const auto sp = xa_be_x64_lf_split_lanes(al_nth(int64_t{5}, lm), step, cnt, idx_r);
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        const auto dst = al_nth(int64_t{0}, sp);
        const auto base = al_nth(int64_t{1}, sp);
        const auto disp = al_nth(int64_t{2}, sp);
        const auto ixm = al_nth(int64_t{3}, sp);
        const auto lane0 = al_nth(int64_t{4}, sp);
        const auto lrw = xa_be_x64_lf_seq_rw(lane0, int64_t{0}, int64_t{0}, int64_t{0});
        if (al_is_null(lrw)) {
          return nullptr;
        } else {
          const auto lane_wm = (al_nth(int64_t{2}, lrw) | (ixm | al_shl(int64_t{1}, dst)));
          const auto lim_m = al_if(al_eq(kind, al_sym("jl-r")), [&]() { return al_shl(int64_t{1}, lim); }, [&]() { return int64_t{0}; });
          const auto fix_m = (al_shl(int64_t{1}, base) | (al_shl(int64_t{1}, cnt) | lim_m));
          if (!((lane_wm & fix_m) == int64_t{0})) {
            return nullptr;
          } else {
            const auto non_inv_wm = (lane_wm | (al_shl(int64_t{1}, cnt) | al_if((idx_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, idx_r); }, [&]() { return int64_t{0}; })));
            const auto pr = xa_be_x64_lf_build_prep(
              lane0,
              non_inv_wm,
              al_put(AlMap{}, dst, int64_t{0}),
              al_list(al_list(al_sym("ld"))),
              int64_t{1},
              AlMap{},
              nullptr,
              (ixm | al_shl(int64_t{1}, dst)),
              nullptr
            );
            const auto fold = al_nth(int64_t{0}, pr);
            const auto env = al_nth(int64_t{1}, pr);
            const auto nodes_rev = al_nth(int64_t{2}, pr);
            const auto inv_rev = al_nth(int64_t{3}, pr);
            const auto pwm = al_nth(int64_t{4}, pr);
            const auto has_mul = al_nth(int64_t{5}, pr);
            const auto frw = al_if(((!al_truthy(has_mul)) || al_is_null(fold)), [&]() { return nullptr; }, [&]() { return xa_be_x64_lf_seq_rw(fold, int64_t{0}, int64_t{0}, int64_t{0}); });
            if (al_is_null(frw)) {
              return nullptr;
            } else {
              const auto flin = al_nth(int64_t{0}, frw);
              const auto fwm = al_nth(int64_t{2}, frw);
              const auto k_out = xa_be_x64_lf_single_bit((pwm & flin), int64_t{0});
              const auto dead_pm = (pwm & ((al_if((k_out >= int64_t{0}), [&]() { return al_shl(int64_t{1}, k_out); }, [&]() { return int64_t{0}; }) | al_if((idx_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, idx_r); }, [&]() { return int64_t{0}; })) ^ int64_t{-1}));
              const auto inv_consts = al_reverse(inv_rev);
              const auto inv_rm = xa_be_x64_avx_inv_reg_mask(inv_consts, int64_t{0});
              if ((k_out < int64_t{0}) ||
                (!(al_has(env, k_out))) ||
                (!((dead_pm & exit_live) == int64_t{0})) ||
                (!((fwm & inv_rm) == int64_t{0}))) {
                return nullptr;
              } else {
                return al_list(
                  kind,
                  cnt,
                  lim,
                  idx_r,
                  step,
                  base,
                  disp,
                  xa_air_list_to_vec(al_reverse(nodes_rev)),
                  inv_consts,
                  k_out,
                  al_get(env, k_out),
                  fold,
                  lane_wm,
                  al_nth(int64_t{1}, lrw),
                  inv_rm,
                  dst,
                  lane0
                );
              }
            }
          }
        }
      }
    }
  }
}

/// Validate arity, register bounds, and imm8/lane bounds for 256-bit AVX2 integer & VEX.128 vmovq MIR opcodes 249..260.
[[nodiscard]] AlVal xa_be_x64_chk_avx2_int_ok(auto op, auto ins) {
  return al_and(
    xa_proper_list_p(ins),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(ins) == [&]() -> AlVal {
          const auto xar_case_k = op;
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{256}:
              case int64_t{259}:
              case int64_t{260}:
              {
                return int64_t{3};
              }
              case int64_t{257}:
              {
                return int64_t{5};
              }
              default: break;
            }
          }
          return int64_t{4};
        }()),
        [&]() -> AlVal {
          return al_and(
            xa_be_x64_chk_reg_p(al_nth(int64_t{1}, ins)),
            [&]() -> AlVal {
              return al_and(
                xa_be_x64_chk_reg_p(al_nth(int64_t{2}, ins)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto xar_case_k = op;
                    if (al_is_int(xar_case_k)) {
                      switch (al_int(xar_case_k)) {
                        case int64_t{249}:
                        case int64_t{250}:
                        case int64_t{251}:
                        case int64_t{252}:
                        case int64_t{264}:
                        {
                          return xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins));
                        }
                        case int64_t{253}:
                        case int64_t{254}:
                        case int64_t{255}:
                        case int64_t{265}:
                        {
                          return (al_is_int(al_nth(int64_t{3}, ins)) &&
                            (!(al_is_f64(al_nth(int64_t{3}, ins)))) &&
                            (al_nth(int64_t{3}, ins) >= int64_t{0}) &&
                            (al_nth(int64_t{3}, ins) <= int64_t{255}));
                        }
                        case int64_t{257}:
                        {
                          return al_and(
                            xa_be_x64_chk_reg_p(al_nth(int64_t{3}, ins)),
                            [&]() -> AlVal {
                              return (al_is_int(al_nth(int64_t{4}, ins)) &&
                                (!(al_is_f64(al_nth(int64_t{4}, ins)))) &&
                                ((al_nth(int64_t{4}, ins) == int64_t{0}) || (al_nth(int64_t{4}, ins) == int64_t{1})));
                            }
                          );
                        }
                        case int64_t{258}:
                        {
                          return (al_is_int(al_nth(int64_t{3}, ins)) &&
                            (!(al_is_f64(al_nth(int64_t{3}, ins)))) &&
                            ((al_nth(int64_t{3}, ins) == int64_t{0}) || (al_nth(int64_t{3}, ins) == int64_t{1})));
                        }
                        default: break;
                      }
                    }
                    return true;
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

/// Peel up to 2 trailing `cnt`-copy / `cnt>>3` setup ops from reversed latch tail `r`; returns `(list idx-r copy-r rem)`.
// local
[[nodiscard]] AlVal xa_be_x64_st_peel_tail(auto r, auto cnt, auto idx_r, auto copy_r, int64_t n) {
  if (al_is_null(r) || (n <= int64_t{0})) {
    return al_list(idx_r, copy_r, r);
  } else {
    const auto i0 = al_head(r);
    const auto op0 = al_head(i0);
    if ((idx_r < int64_t{0}) &&
      (op0 == int64_t{36}) &&
      (al_nth(int64_t{2}, i0) == int64_t{3}) &&
      al_is_pair(al_tail(r)) &&
      al_truthy([&]() -> AlVal {
        const auto p = al_head(al_tail(r));
        const auto ir = al_nth(int64_t{1}, i0);
        return ((al_head(p) == int64_t{1}) &&
          (al_nth(int64_t{1}, p) == ir) &&
          (!(ir == cnt)) &&
          (!(ir == int64_t{4})) &&
          (!(ir == int64_t{5})) &&
          (!(ir == copy_r)) &&
          ((al_nth(int64_t{2}, p) == cnt) ||
            ((copy_r >= int64_t{0}) && (al_nth(int64_t{2}, p) == copy_r))));
      }())) {
      return xa_be_x64_st_peel_tail(
        al_tail(al_tail(r)),
        cnt,
        al_nth(int64_t{1}, i0),
        copy_r,
        al_fx_sub(n, int64_t{1})
      );
    } else if ((copy_r < int64_t{0}) &&
      (op0 == int64_t{1}) &&
      (al_nth(int64_t{2}, i0) == cnt) &&
      al_truthy([&]() -> AlVal {
        const auto cr = al_nth(int64_t{1}, i0);
        return ((!(cr == cnt)) && (!(cr == int64_t{4})) && (!(cr == int64_t{5})) && (!(cr == idx_r)));
      }())) {
      return xa_be_x64_st_peel_tail(
        al_tail(r),
        cnt,
        idx_r,
        al_nth(int64_t{1}, i0),
        al_fx_sub(n, int64_t{1})
      );
    } else {
      return al_list(idx_r, copy_r, r);
    }
  }
}

/// Verify reversed preheader `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` and/or `copy-r = cnt`.
// local
[[nodiscard]] AlVal xa_be_x64_st_pre_ok_p(auto acc, auto cnt, auto idx_r, auto copy_r, auto lim_r) {
  if ((idx_r < int64_t{0}) && (copy_r < int64_t{0})) {
    return true;
  } else if (al_is_null(acc)) {
    return nullptr;
  } else {
    const auto i0 = al_head(acc);
    const auto op0 = al_head(i0);
    if (al_truthy([&]() -> AlVal {
        const auto xar_case_k = op0;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{5}:
            case int64_t{6}:
            case int64_t{10}:
            case int64_t{22}:
            case int64_t{28}:
            case int64_t{263}:
            case int64_t{51}:
            case int64_t{191}:
            {
              return true;
            }
            default: break;
          }
        }
        return nullptr;
      }()) ||
      ((lim_r >= int64_t{0}) &&
        (op0 == int64_t{2}) &&
        (al_nth(int64_t{1}, i0) == lim_r) &&
        (al_nth(int64_t{2}, i0) == int64_t{5}))) {
      return xa_be_x64_st_pre_ok_p(al_tail(acc), cnt, idx_r, copy_r, lim_r);
    } else if ((idx_r >= int64_t{0}) &&
      (op0 == int64_t{36}) &&
      (al_nth(int64_t{1}, i0) == idx_r) &&
      (al_nth(int64_t{2}, i0) == int64_t{3}) &&
      al_is_pair(al_tail(acc)) &&
      al_truthy([&]() -> AlVal {
        const auto p = al_head(al_tail(acc));
        return ((al_head(p) == int64_t{1}) &&
          (al_nth(int64_t{1}, p) == idx_r) &&
          ((al_nth(int64_t{2}, p) == cnt) ||
            ((copy_r >= int64_t{0}) && (al_nth(int64_t{2}, p) == copy_r))));
      }())) {
      return xa_be_x64_st_pre_ok_p(al_tail(al_tail(acc)), cnt, int64_t{-1}, copy_r, lim_r);
    } else if ((copy_r >= int64_t{0}) &&
      (op0 == int64_t{1}) &&
      (al_nth(int64_t{1}, i0) == copy_r) &&
      (al_nth(int64_t{2}, i0) == cnt)) {
      return xa_be_x64_st_pre_ok_p(al_tail(acc), cnt, idx_r, int64_t{-1}, lim_r);
    } else {
      return nullptr;
    }
  }
}

/// Match a bottom-tested `jl-r`/`jl-m`/`jl-i` latch for Mode 5; returns `(list kind cnt lim idx-r copy-r body-fwd)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_st_match_latch(auto orig_rev, auto acc) {
  const auto jcc = al_head(orig_rev);
  const auto r0 = al_tail(orig_rev);
  if (al_is_null(r0) ||
    (!(((al_head(jcc) == int64_t{5}) || (al_head(jcc) == int64_t{6})) &&
      al_equal(al_nth(int64_t{1}, jcc), "l")))) {
    return nullptr;
  } else {
    const auto cmp = al_head(r0);
    const auto cop = al_head(cmp);
    const auto r1 = al_tail(r0);
    const auto cm = [&]() -> AlVal {
      if ((cop == int64_t{22}) &&
        (!(al_nth(int64_t{1}, cmp) == al_nth(int64_t{2}, cmp))) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{5})) &&
        (!(al_nth(int64_t{2}, cmp) == int64_t{4})) &&
        (!(al_nth(int64_t{2}, cmp) == int64_t{5}))) {
        const auto cnt = al_nth(int64_t{1}, cmp);
        const auto lr = al_nth(int64_t{2}, cmp);
        if (al_is_pair(r1) &&
          (al_head(al_head(r1)) == int64_t{2}) &&
          (al_nth(int64_t{1}, al_head(r1)) == lr) &&
          (al_nth(int64_t{2}, al_head(r1)) == int64_t{5}) &&
          al_is_int(al_nth(int64_t{3}, al_head(r1))) &&
          (al_nth(int64_t{3}, al_head(r1)) < int64_t{0}) &&
          (!(al_nth(int64_t{3}, al_head(r1)) == int64_t{-8}))) {
          return al_list(al_sym("jl-m"), cnt, al_cons(al_nth(int64_t{3}, al_head(r1)), lr), al_tail(r1));
        } else {
          return al_list(al_sym("jl-r"), cnt, lr, r1);
        }
      } else if ((cop == int64_t{10}) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{4})) &&
        (!(al_nth(int64_t{1}, cmp) == int64_t{5})) &&
        al_is_int(al_nth(int64_t{2}, cmp)) &&
        al_truthy(xa_be_x64_i32_fits(al_nth(int64_t{2}, cmp)))) {
        return al_list(al_sym("jl-i"), al_nth(int64_t{1}, cmp), al_nth(int64_t{2}, cmp), r1);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(cm)) {
      return nullptr;
    } else {
      const auto kind = al_nth(int64_t{0}, cm);
      const auto cnt = al_nth(int64_t{1}, cm);
      const auto lim = al_nth(int64_t{2}, cm);
      const auto lim_r = al_if(al_eq(kind, al_sym("jl-m")), [&]() { return al_tail(lim); }, [&]() { return int64_t{-1}; });
      const auto pt = xa_be_x64_st_peel_tail(
        al_nth(int64_t{3}, cm),
        cnt,
        int64_t{-1},
        int64_t{-1},
        int64_t{2}
      );
      const auto idx_r = al_nth(int64_t{0}, pt);
      const auto copy_r = al_nth(int64_t{1}, pt);
      if (((lim_r < int64_t{0}) || ((!(lim_r == idx_r)) && (!(lim_r == copy_r)))) &&
        al_truthy(xa_be_x64_st_pre_ok_p(acc, cnt, idx_r, copy_r, lim_r))) {
        return al_list(kind, cnt, lim, idx_r, copy_r, al_reverse(al_nth(int64_t{2}, pt)));
      } else {
        return nullptr;
      }
    }
  }
}

/// Fail-closed check proving raw scratch slot `off` is unconditionally overwritten in `xs` before any read/branch/call.
// local
[[nodiscard]] AlVal xa_be_x64_st_slot_dead_p(auto xs, auto off, int64_t fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{0}) || (op == int64_t{51}) || (op == int64_t{191})) {
      return xa_be_x64_st_slot_dead_p(al_tail(xs), off, al_fx_sub(fuel, int64_t{1}));
    } else if (((op == int64_t{3}) || (op == int64_t{142})) &&
      (al_nth(int64_t{1}, ins) == int64_t{5}) &&
      (al_nth(int64_t{2}, ins) == off)) {
      return true;
    } else if ((op == int64_t{2}) &&
      (al_nth(int64_t{2}, ins) == int64_t{5}) &&
      ((al_nth(int64_t{3}, ins) >= al_fx_add(off, int64_t{8})) ||
        (al_fx_add(al_nth(int64_t{3}, ins), int64_t{8}) <= off))) {
      return xa_be_x64_st_slot_dead_p(al_tail(xs), off, al_fx_sub(fuel, int64_t{1}));
    } else if (al_truthy([&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{1}:
            case int64_t{3}:
            case int64_t{4}:
            case int64_t{11}:
            case int64_t{12}:
            case int64_t{14}:
            case int64_t{23}:
            case int64_t{24}:
            case int64_t{25}:
            case int64_t{26}:
            case int64_t{27}:
            case int64_t{31}:
            case int64_t{32}:
            case int64_t{33}:
            case int64_t{34}:
            case int64_t{35}:
            case int64_t{36}:
            case int64_t{37}:
            case int64_t{61}:
            case int64_t{62}:
            case int64_t{77}:
            case int64_t{142}:
            case int64_t{148}:
            case int64_t{163}:
            case int64_t{183}:
            {
              return true;
            }
            default: break;
          }
        }
        return nullptr;
      }()) &&
      (!(((op == int64_t{1}) || (op == int64_t{14})) && (al_nth(int64_t{2}, ins) == int64_t{5}))) &&
      (!((op == int64_t{148}) &&
        ((al_nth(int64_t{2}, ins) == int64_t{5}) || (al_nth(int64_t{3}, ins) == int64_t{5}))))) {
      return xa_be_x64_st_slot_dead_p(al_tail(xs), off, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Verify all scratch slots in `ws` are overwritten in `after` or strictly dead raw spills outside loop `lh`.
// local
[[nodiscard]] AlVal xa_be_x64_st_slots_dead_p(auto ws, auto after, auto ir_all, auto lh, int64_t raw_hi) {
  if (al_is_null(ws)) {
    return true;
  } else if (al_truthy(xa_be_x64_st_slot_dead_p(after, al_head(ws), int64_t{12})) ||
    ((raw_hi < int64_t{0}) &&
      (al_head(ws) < raw_hi) &&
      al_truthy(xa_be_x64_st_slot_out_ok(ir_all, lh, al_head(ws), int64_t{0})))) {
    return xa_be_x64_st_slots_dead_p(al_tail(ws), after, ir_all, lh, raw_hi);
  } else {
    return nullptr;
  }
}

/// Copy length-`n` vector `v` into a fresh `vec`.
// local
[[nodiscard]] AlVal xa_be_x64_avx_copy_vec(auto v, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    return xa_be_x64_avx_copy_vec(v, al_fx_add(i, int64_t{1}), n, al_cons(al_vec_ref(v, i), acc));
  }
}

/// Symbolically execute one body instruction for Mode 5; state `s` = `(vec env st def-m use-m base tagged loads mid-env senv wslots)`.
// local
[[nodiscard]] AlVal xa_be_x64_st_sym_step(auto ins, auto s, auto cnt) {
  const auto op = al_head(ins);
  const auto env = al_at_c<0>(s);
  const auto st = al_at_c<1>(s);
  const auto dm = al_at_c<2>(s);
  const auto um = al_at_c<3>(s);
  const auto base = al_at_c<4>(s);
  const auto tgd = al_at_c<5>(s);
  const auto lds = al_at_c<6>(s);
  const auto menv = al_at_c<7>(s);
  const auto senv = al_at_c<8>(s);
  const auto wsl = al_at_c<9>(s);
  const auto nodes = al_head(st);
  const auto nn = al_head(al_tail(st));
  if ((op == int64_t{51}) || (op == int64_t{191})) {
    return s;
  } else if (op == int64_t{1}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto sr = al_nth(int64_t{2}, ins);
    if ((d == int64_t{4}) || (d == int64_t{5}) || (sr == int64_t{4}) || (sr == int64_t{5})) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_vec_set(env, d, al_vec_ref(env, sr)),
        st,
        (dm | al_shl(int64_t{1}, d)),
        xa_be_x64_avx_read_bit(sr, dm, um),
        base,
        tgd,
        lds,
        menv,
        senv,
        wsl,
      };
    }
  } else if (op == int64_t{3}) {
    const auto off = al_nth(int64_t{2}, ins);
    const auto src = al_nth(int64_t{3}, ins);
    if ((!(al_nth(int64_t{1}, ins) == int64_t{5})) ||
      (off >= int64_t{0}) ||
      (off == int64_t{-8}) ||
      (!((off & int64_t{7}) == int64_t{0})) ||
      (src == int64_t{4}) ||
      (src == int64_t{5})) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        env,
        st,
        dm,
        xa_be_x64_avx_read_bit(src, dm, um),
        base,
        tgd,
        lds,
        menv,
        al_put(senv, off, al_vec_ref(env, src)),
        al_if(al_has(senv, off), [&]() { return wsl; }, [&]() { return al_cons(off, wsl); }),
      };
    }
  } else if (op == int64_t{2}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto off = al_nth(int64_t{3}, ins);
    if ((!(al_nth(int64_t{2}, ins) == int64_t{5})) ||
      (d == int64_t{4}) ||
      (d == int64_t{5}) ||
      (!(al_has(senv, off)))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_vec_set(env, d, al_get(senv, off)),
        st,
        (dm | al_shl(int64_t{1}, d)),
        um,
        base,
        tgd,
        lds,
        menv,
        senv,
        wsl,
      };
    }
  } else if (op == int64_t{187}) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto b = al_nth(int64_t{2}, ins);
    const auto ix = al_nth(int64_t{3}, ins);
    const auto nl = xa_list_len(lds);
    const auto bsp = al_nth(al_fx_sub(al_fx_sub(nn, int64_t{1}), al_vec_ref(env, b)), nodes);
    const auto isp = al_nth(al_fx_sub(al_fx_sub(nn, int64_t{1}), al_vec_ref(env, ix)), nodes);
    if ((nl >= int64_t{8}) ||
      (d == int64_t{4}) ||
      (d == int64_t{5}) ||
      (b == int64_t{4}) ||
      (b == int64_t{5}) ||
      (b == cnt) ||
      (ix == int64_t{4}) ||
      (ix == int64_t{5}) ||
      (!(al_eq(al_head(bsp), al_sym("init")))) ||
      ((base >= int64_t{0}) && (!(base == al_nth(int64_t{1}, bsp)))) ||
      (!(al_eq(al_head(isp), al_sym("bidx")) || al_eq(al_head(isp), al_sym("cnt"))))) {
      return nullptr;
    } else {
      const auto is_t = al_eq(al_head(isp), al_sym("bidx"));
      if ((nl > int64_t{0}) && (!(al_eq(is_t, tgd)))) {
        return nullptr;
      } else {
        const auto n = xa_be_x64_avx_intern(al_list(al_sym("ld"), nl), st);
        const auto u1 = xa_be_x64_avx_read_bit(b, dm, xa_be_x64_avx_read_bit(ix, dm, um));
        return std::vector<AlVal>{
          al_vec_set(env, d, al_head(n)),
          al_tail(n),
          (dm | al_shl(int64_t{1}, d)),
          u1,
          al_nth(int64_t{1}, bsp),
          is_t,
          al_cons(al_cons((al_nth(int64_t{1}, isp) + xa_be_x64_avx_imm4(ins)), al_head(n)), lds),
          al_if((nl == int64_t{4}), [&]() { return xa_be_x64_avx_copy_vec(env, int64_t{0}, int64_t{16}, nullptr); }, [&]() { return menv; }),
          senv,
          wsl,
        };
      }
    }
  } else if ((op == int64_t{11}) || (op == int64_t{12}) || (op == int64_t{14})) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto sr = al_if((op == int64_t{14}), [&]() { return al_nth(int64_t{2}, ins); }, [&]() { return d; });
    const auto k = al_if((op == int64_t{14}), [&]() { return al_nth(int64_t{3}, ins); }, [&]() { return al_nth(int64_t{2}, ins); });
    const auto ssp = [&]() -> AlVal {
      if ((d == int64_t{4}) ||
        (d == int64_t{5}) ||
        (sr == int64_t{4}) ||
        (sr == int64_t{5}) ||
        (!al_is_int(k)) ||
        al_is_f64(k)) {
        return nullptr;
      } else {
        return al_nth(al_fx_sub(al_fx_sub(nn, int64_t{1}), al_vec_ref(env, sr)), nodes);
      }
    }();
    if (al_is_null(ssp)) {
      return nullptr;
    } else if (al_eq(al_head(ssp), al_sym("cnt")) || al_eq(al_head(ssp), al_sym("bidx"))) {
      const auto nc = (al_nth(int64_t{1}, ssp) + al_if((op == int64_t{12}), [&]() { return (int64_t{0} - k); }, [&]() { return k; }));
      if (!al_truthy(xa_be_x64_i32_fits(nc))) {
        return nullptr;
      } else {
        const auto n = xa_be_x64_avx_intern(al_list(al_head(ssp), nc), st);
        return std::vector<AlVal>{
          al_vec_set(env, d, al_head(n)),
          al_tail(n),
          (dm | al_shl(int64_t{1}, d)),
          xa_be_x64_avx_read_bit(sr, dm, um),
          base,
          tgd,
          lds,
          menv,
          senv,
          wsl,
        };
      }
    } else if (d == cnt) {
      return nullptr;
    } else {
      const auto r = xa_be_x64_avx_sym_step(ins, env, st, dm, um, int64_t{-1}, nullptr);
      if (al_is_null(r)) {
        return nullptr;
      } else {
        return std::vector<AlVal>{
          al_nth(int64_t{0}, r),
          al_nth(int64_t{1}, r),
          al_nth(int64_t{2}, r),
          al_nth(int64_t{3}, r),
          base,
          tgd,
          lds,
          menv,
          senv,
          wsl,
        };
      }
    }
  } else if ((op == int64_t{36}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{3}) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{4})) &&
    (!(al_nth(int64_t{1}, ins) == int64_t{5})) &&
    (!(al_nth(int64_t{1}, ins) == cnt))) {
    const auto d = al_nth(int64_t{1}, ins);
    const auto dsp = al_nth(al_fx_sub(al_fx_sub(nn, int64_t{1}), al_vec_ref(env, d)), nodes);
    if (al_eq(al_head(dsp), al_sym("cnt")) &&
      ((al_nth(int64_t{1}, dsp) & int64_t{7}) == int64_t{0})) {
      const auto n = xa_be_x64_avx_intern(
        al_list(al_sym("bidx"), al_shr(al_nth(int64_t{1}, dsp), int64_t{3})),
        st
      );
      return std::vector<AlVal>{
        al_vec_set(env, d, al_head(n)),
        al_tail(n),
        (dm | al_shl(int64_t{1}, d)),
        xa_be_x64_avx_read_bit(d, dm, um),
        base,
        tgd,
        lds,
        menv,
        senv,
        wsl,
      };
    } else {
      return nullptr;
    }
  } else {
    const auto r = xa_be_x64_avx_sym_step(ins, env, st, dm, um, cnt, nullptr);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        base,
        tgd,
        lds,
        menv,
        senv,
        wsl,
      };
    }
  }
}

/// Run symbolic execution over all Mode 5 body instructions `xs`.
// local
[[nodiscard]] AlVal xa_be_x64_st_sym_loop(auto xs, auto s, auto cnt) {
  if (al_is_null(xs)) {
    return s;
  } else if (al_head(al_tail(al_at_c<1>(s))) > int64_t{240}) {
    return nullptr;
  } else {
    const auto s1 = xa_be_x64_st_sym_step(al_head(xs), s, cnt);
    if (al_is_null(s1)) {
      return nullptr;
    } else {
      return xa_be_x64_st_sym_loop(al_tail(xs), s1, cnt);
    }
  }
}

/// Verify load offsets equal `d0 + 8*k` for `k = 0..n-1` and split load node IDs into `(cons ld0 ld1)`.
// local
[[nodiscard]] AlVal xa_be_x64_st_check_lds(auto lds, auto d0, auto k, auto ld0, auto ld1) {
  if (al_is_null(lds)) {
    return al_cons(al_reverse(ld0), al_reverse(ld1));
  } else {
    const auto p = al_head(lds);
    if (!(al_equal(al_head(p), (d0 + al_fx_mul(int64_t{8}, k))))) {
      return nullptr;
    } else {
      return xa_be_x64_st_check_lds(
        al_tail(lds),
        d0,
        al_fx_add(k, int64_t{1}),
        al_if((k < int64_t{4}), [&]() { return al_cons(al_tail(p), ld0); }, [&]() { return ld0; }),
        al_if((k >= int64_t{4}), [&]() { return al_cons(al_tail(p), ld1); }, [&]() { return ld1; })
      );
    }
  }
}

/// Compute bottom-up `(reg-mask . ld-mask)` per node `0..n-1` (bit 16 of `reg-mask` marks `cnt`/`bidx` dependency).
// local
[[nodiscard]] AlVal xa_be_x64_st_masks(auto nodes, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto sp = al_vec_ref(nodes, i);
    const auto op = al_head(sp);
    const auto m = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("init"))) {
        return al_cons(al_shl(int64_t{1}, al_nth(int64_t{1}, sp)), int64_t{0});
      } else if (al_equal(xar_case_k, al_sym("cnt")) || al_equal(xar_case_k, al_sym("bidx"))) {
        return al_cons(int64_t{65536}, int64_t{0});
      } else if (al_equal(xar_case_k, al_sym("const"))) {
        return al_cons(int64_t{0}, int64_t{0});
      } else if (al_equal(xar_case_k, al_sym("ld"))) {
        return al_cons(int64_t{0}, al_shl(int64_t{1}, al_nth(int64_t{1}, sp)));
      } else if (al_equal(xar_case_k, al_sym("neg")) || al_equal(xar_case_k, al_sym("not")) || al_equal(xar_case_k, al_sym("shl")) || al_equal(xar_case_k, al_sym("shr")) || al_equal(xar_case_k, al_sym("ror"))) {
        return al_nth(al_fx_sub(al_fx_sub(i, int64_t{1}), al_nth(int64_t{1}, sp)), acc);
      } else {
        const auto a = al_nth(al_fx_sub(al_fx_sub(i, int64_t{1}), al_nth(int64_t{1}, sp)), acc);
        const auto b = al_nth(al_fx_sub(al_fx_sub(i, int64_t{1}), al_nth(int64_t{2}, sp)), acc);
        return al_cons((al_head(a) | al_head(b)), (al_tail(a) | al_tail(b)));
      }
    }();
    return xa_be_x64_st_masks(nodes, al_fx_add(i, int64_t{1}), n, al_cons(m, acc));
  }
}

/// Order 4 independent accumulators in `state-m` by lane load index `0..3`, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_st_order_accs(auto r, auto state_m, auto env0, auto masks, auto vvec) {
  if (r >= int64_t{16}) {
    if ((al_at_c<0>(vvec) >= int64_t{0}) &&
      (al_at_c<1>(vvec) >= int64_t{0}) &&
      (al_at_c<2>(vvec) >= int64_t{0}) &&
      (al_at_c<3>(vvec) >= int64_t{0})) {
      return al_list(al_at_c<0>(vvec), al_at_c<1>(vvec), al_at_c<2>(vvec), al_at_c<3>(vvec));
    } else {
      return nullptr;
    }
  } else if ((state_m & al_shl(int64_t{1}, r)) == int64_t{0}) {
    return xa_be_x64_st_order_accs(al_fx_add(r, int64_t{1}), state_m, env0, masks, vvec);
  } else {
    const auto m = al_vec_ref(masks, al_vec_ref(env0, r));
    const auto k = xa_be_x64_lf_single_bit(al_tail(m), int64_t{0});
    if ((k >= int64_t{0}) &&
      (k < int64_t{4}) &&
      (al_vec_ref(vvec, k) < int64_t{0}) &&
      ((al_head(m) & int64_t{65536}) == int64_t{0}) &&
      ((al_head(m) & state_m) == al_shl(int64_t{1}, r))) {
      return xa_be_x64_st_order_accs(
        al_fx_add(r, int64_t{1}),
        state_m,
        env0,
        masks,
        al_vec_set(vvec, k, r)
      );
    } else {
      return nullptr;
    }
  }
}

/// Iterative worklist unifier for 4 parallel stripe lanes into `(list tdag inv-consts root-tid)` (node 0 = `'ld`, 1 = `'acc`).
// local
[[nodiscard]] AlVal xa_be_x64_st_unify_wl(auto stk, auto memo, auto tdag_rev, auto ic_m, auto ic_rev, auto nodes, auto bad_rm, auto rts) {
  if (xa_list_len(tdag_rev) > int64_t{64}) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return al_list(xa_air_list_to_vec(al_reverse(tdag_rev)), al_reverse(ic_rev), al_get(memo, rts));
  } else {
    const auto top = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_eq(al_head(top), al_sym("build"))) {
      const auto b = al_tail(top);
      const auto ts = al_nth(int64_t{0}, b);
      const auto kind = al_nth(int64_t{1}, b);
      const auto op = al_nth(int64_t{2}, b);
      const auto tid = xa_list_len(tdag_rev);
      const auto tn = [&]() -> AlVal {
        if (al_eq(kind, al_sym("un"))) {
          return al_list(al_sym("un"), op, al_get(memo, al_nth(int64_t{4}, b)));
        } else if (al_eq(kind, al_sym("sh"))) {
          return al_list(al_sym("sh"), op, al_get(memo, al_nth(int64_t{4}, b)), al_nth(int64_t{3}, b));
        } else {
          return al_list(
            al_sym("bin"),
            op,
            al_get(memo, al_nth(int64_t{4}, b)),
            al_get(memo, al_nth(int64_t{5}, b))
          );
        }
      }();
      return xa_be_x64_st_unify_wl(
        rest,
        al_if(al_has(memo, ts), [&]() { return memo; }, [&]() { return al_put(memo, ts, tid); }),
        al_if(al_has(memo, ts), [&]() { return tdag_rev; }, [&]() { return al_cons(tn, tdag_rev); }),
        ic_m,
        ic_rev,
        nodes,
        bad_rm,
        rts
      );
    } else {
      const auto ts = al_tail(top);
      if (al_has(memo, ts)) {
        return xa_be_x64_st_unify_wl(rest, memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts);
      } else {
        const auto id0 = al_head(ts);
        const auto sp0 = al_vec_ref(nodes, id0);
        const auto op0 = al_head(sp0);
        const auto tid = xa_list_len(tdag_rev);
        if (al_truthy(xa_be_x64_avx_all_eq_p(al_tail(ts), id0)) &&
          (al_eq(op0, al_sym("const")) ||
            (al_eq(op0, al_sym("init")) &&
              ((bad_rm & al_shl(int64_t{1}, al_nth(int64_t{1}, sp0))) == int64_t{0})))) {
          const auto dd = xa_be_x64_avx_dedup_item(
            al_cons((al_eq(op0, al_sym("init")) ? al_sym("reg") : al_sym("imm")), al_nth(int64_t{1}, sp0)),
            ic_m,
            ic_rev
          );
          return xa_be_x64_st_unify_wl(
            rest,
            al_put(memo, ts, tid),
            al_cons(al_list(al_sym("inv"), al_head(dd)), tdag_rev),
            al_head(al_tail(dd)),
            al_tail(al_tail(dd)),
            nodes,
            bad_rm,
            rts
          );
        } else if (al_truthy([&]() -> AlVal {
          const auto is_sh = (al_eq(op0, al_sym("shl")) || al_eq(op0, al_sym("shr")) || al_eq(op0, al_sym("ror")));
          return al_and(
            al_or(
              is_sh,
              [&]() -> AlVal {
                return (al_eq(op0, al_sym("neg")) || al_eq(op0, al_sym("not")));
              }
            ),
            [&]() -> AlVal {
              return xa_be_x64_avx_same_op_p(
                al_tail(ts),
                op0,
                al_if(al_truthy(is_sh), [&]() { return al_nth(int64_t{2}, sp0); }, [&]() { return nullptr; }),
                nodes
              );
            }
          );
        }())) {
          const auto is_sh = (al_eq(op0, al_sym("shl")) || al_eq(op0, al_sym("shr")) || al_eq(op0, al_sym("ror")));
          const auto c1 = xa_be_x64_avx_nth_child(ts, int64_t{1}, nodes, nullptr);
          return xa_be_x64_st_unify_wl(
            al_cons(al_cons(al_sym("visit"), c1), al_cons(al_cons(al_sym("build"), al_list(
              ts,
              (al_truthy(is_sh) ? al_sym("sh") : al_sym("un")),
              op0,
              al_if(al_truthy(is_sh), [&]() { return al_nth(int64_t{2}, sp0); }, [&]() { return nullptr; }),
              c1,
              nullptr
            )), rest)),
            memo,
            tdag_rev,
            ic_m,
            ic_rev,
            nodes,
            bad_rm,
            rts
          );
        } else if ((al_eq(op0, al_sym("add")) ||
            al_eq(op0, al_sym("sub")) ||
            al_eq(op0, al_sym("xor")) ||
            al_eq(op0, al_sym("or")) ||
            al_eq(op0, al_sym("and")) ||
            al_eq(op0, al_sym("mul"))) &&
          al_truthy(xa_be_x64_avx_same_op_p(al_tail(ts), op0, nullptr, nodes))) {
          const auto ch = xa_be_x64_avx_bin_children(ts, (!(al_eq(op0, al_sym("sub")))), nodes);
          return xa_be_x64_st_unify_wl(
            al_cons(al_cons(al_sym("visit"), al_head(ch)), al_cons(al_cons(al_sym("visit"), al_tail(ch)), al_cons(al_cons(al_sym("build"), al_list(ts, al_sym("bin"), op0, nullptr, al_head(ch), al_tail(ch))), rest))),
            memo,
            tdag_rev,
            ic_m,
            ic_rev,
            nodes,
            bad_rm,
            rts
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Compute per-node `(has-acc . has-ld)` and `(acc-mul . ld-mul)` over unified `tdag`.
// local
[[nodiscard]] AlVal xa_be_x64_st_dag_flags(auto tdag, auto i, auto n, auto ha, auto hl, auto am, auto lm) {
  if (i >= n) {
    return al_list(ha, hl, am, lm);
  } else {
    const auto nd = al_vec_ref(tdag, i);
    const auto tag = al_head(nd);
    if (al_eq(tag, al_sym("ld")) || al_eq(tag, al_sym("acc")) || al_eq(tag, al_sym("inv"))) {
      return xa_be_x64_st_dag_flags(tdag, al_fx_add(i, int64_t{1}), n, ha, hl, am, lm);
    } else if (al_eq(tag, al_sym("un")) || al_eq(tag, al_sym("sh"))) {
      const auto a = al_nth(int64_t{2}, nd);
      return xa_be_x64_st_dag_flags(
        tdag,
        al_fx_add(i, int64_t{1}),
        n,
        al_vec_set(ha, i, al_vec_ref(ha, a)),
        al_vec_set(hl, i, al_vec_ref(hl, a)),
        am,
        lm
      );
    } else {
      const auto a = al_nth(int64_t{2}, nd);
      const auto b = al_nth(int64_t{3}, nd);
      const auto a1 = al_or(al_vec_ref(ha, a), [&]() -> AlVal { return al_vec_ref(ha, b); });
      const auto l1 = al_or(al_vec_ref(hl, a), [&]() -> AlVal { return al_vec_ref(hl, b); });
      const auto mp = al_eq(al_nth(int64_t{1}, nd), al_sym("mul"));
      return xa_be_x64_st_dag_flags(
        tdag,
        al_fx_add(i, int64_t{1}),
        n,
        al_vec_set(ha, i, a1),
        al_vec_set(hl, i, l1),
        al_or(am, [&]() -> AlVal { return al_and(mp, [&]() -> AlVal { return a1; }); }),
        al_or(
          lm,
          [&]() -> AlVal {
            return al_and(
              mp,
              [&]() -> AlVal {
                return al_and((!al_truthy(a1)), [&]() -> AlVal { return l1; });
              }
            );
          }
        )
      );
    }
  }
}

/// Extract linear scalar fold ops from `acc` (node 1) to `root`, returning `(list k-tid fold-ops)` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_st_extract_fold(auto tdag, auto invs, auto ha, auto hl, auto i, auto n, auto cur, auto k_tid, auto fops) {
  if (i >= n) {
    if ((k_tid >= int64_t{0}) && al_is_pair(fops) && (cur == al_fx_sub(n, int64_t{1}))) {
      return al_list(k_tid, al_reverse(fops));
    } else {
      return nullptr;
    }
  } else if (!(al_truthy(al_vec_ref(ha, i)))) {
    return xa_be_x64_st_extract_fold(
      tdag,
      invs,
      ha,
      hl,
      al_fx_add(i, int64_t{1}),
      n,
      cur,
      k_tid,
      fops
    );
  } else {
    const auto nd = al_vec_ref(tdag, i);
    const auto tag = al_head(nd);
    if ((al_eq(tag, al_sym("un")) || al_eq(tag, al_sym("sh"))) && (al_nth(int64_t{2}, nd) == cur)) {
      return xa_be_x64_st_extract_fold(
        tdag,
        invs,
        ha,
        hl,
        al_fx_add(i, int64_t{1}),
        n,
        i,
        k_tid,
        al_cons(al_list(
          al_nth(int64_t{1}, nd),
          al_if(al_eq(tag, al_sym("sh")), [&]() { return al_nth(int64_t{3}, nd); }, [&]() { return nullptr; })
        ), fops)
      );
    } else if (al_eq(tag, al_sym("bin"))) {
      const auto op = al_nth(int64_t{1}, nd);
      const auto a = al_nth(int64_t{2}, nd);
      const auto b = al_nth(int64_t{3}, nd);
      const auto other = [&]() -> AlVal {
        if (a == cur) {
          return b;
        } else if ((b == cur) && (!(al_eq(op, al_sym("sub"))))) {
          return a;
        } else {
          return int64_t{-1};
        }
      }();
      if (other < int64_t{0}) {
        return nullptr;
      } else {
        const auto ond = al_vec_ref(tdag, other);
        if (al_eq(al_head(ond), al_sym("inv")) &&
          al_truthy([&]() -> AlVal {
            const auto ck = al_nth(al_nth(int64_t{1}, ond), invs);
            return al_or(
              al_eq(al_head(ck), al_sym("reg")),
              [&]() -> AlVal {
                return al_or(xa_be_x64_i32_fits(al_tail(ck)), [&]() -> AlVal { return (k_tid >= int64_t{0}); });
              }
            );
          }())) {
          return xa_be_x64_st_extract_fold(
            tdag,
            invs,
            ha,
            hl,
            al_fx_add(i, int64_t{1}),
            n,
            i,
            k_tid,
            al_cons(al_list(op, al_nth(al_nth(int64_t{1}, ond), invs)), fops)
          );
        } else if (al_truthy(al_vec_ref(hl, other)) && (k_tid < int64_t{0})) {
          return xa_be_x64_st_extract_fold(
            tdag,
            invs,
            ha,
            hl,
            al_fx_add(i, int64_t{1}),
            n,
            i,
            other,
            al_cons(al_list(op, al_sym("k")), fops)
          );
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Rebuild a compact `prep` sub-DAG from nodes `0..k-tid` containing only `(ld)`, prep ops, and prep-only invariants.
// local
[[nodiscard]] AlVal xa_be_x64_st_prune_prep(auto tdag, auto invs, auto i, auto k_tid, auto id_m, auto p_rev, auto ic_m, auto ic_rev) {
  if (i > k_tid) {
    return al_list(xa_air_list_to_vec(al_reverse(p_rev)), al_reverse(ic_rev), al_get(id_m, k_tid));
  } else {
    const auto nd = al_vec_ref(tdag, i);
    const auto tag = al_head(nd);
    const auto nid = xa_list_len(p_rev);
    if (al_eq(tag, al_sym("ld"))) {
      return xa_be_x64_st_prune_prep(
        tdag,
        invs,
        al_fx_add(i, int64_t{1}),
        k_tid,
        al_put(id_m, i, int64_t{0}),
        al_cons(nd, p_rev),
        ic_m,
        ic_rev
      );
    } else if (al_eq(tag, al_sym("inv"))) {
      const auto dd = xa_be_x64_avx_dedup_item(al_nth(al_nth(int64_t{1}, nd), invs), ic_m, ic_rev);
      return xa_be_x64_st_prune_prep(
        tdag,
        invs,
        al_fx_add(i, int64_t{1}),
        k_tid,
        al_put(id_m, i, nid),
        al_cons(al_list(al_sym("inv"), al_head(dd)), p_rev),
        al_head(al_tail(dd)),
        al_tail(al_tail(dd))
      );
    } else if ((al_eq(tag, al_sym("un")) || al_eq(tag, al_sym("sh"))) &&
      al_has(id_m, al_nth(int64_t{2}, nd))) {
      return xa_be_x64_st_prune_prep(
        tdag,
        invs,
        al_fx_add(i, int64_t{1}),
        k_tid,
        al_put(id_m, i, nid),
        al_cons([&]() -> AlVal {
          if (al_eq(tag, al_sym("un"))) {
            return al_list(al_sym("un"), al_nth(int64_t{1}, nd), al_get(id_m, al_nth(int64_t{2}, nd)));
          } else {
            return al_list(
              al_sym("sh"),
              al_nth(int64_t{1}, nd),
              al_get(id_m, al_nth(int64_t{2}, nd)),
              al_nth(int64_t{3}, nd)
            );
          }
        }(), p_rev),
        ic_m,
        ic_rev
      );
    } else if (al_eq(tag, al_sym("bin")) &&
      al_has(id_m, al_nth(int64_t{2}, nd)) &&
      al_has(id_m, al_nth(int64_t{3}, nd))) {
      return xa_be_x64_st_prune_prep(
        tdag,
        invs,
        al_fx_add(i, int64_t{1}),
        k_tid,
        al_put(id_m, i, nid),
        al_cons(al_list(
          al_sym("bin"),
          al_nth(int64_t{1}, nd),
          al_get(id_m, al_nth(int64_t{2}, nd)),
          al_get(id_m, al_nth(int64_t{3}, nd))
        ), p_rev),
        ic_m,
        ic_rev
      );
    } else {
      return xa_be_x64_st_prune_prep(
        tdag,
        invs,
        al_fx_add(i, int64_t{1}),
        k_tid,
        id_m,
        p_rev,
        ic_m,
        ic_rev
      );
    }
  }
}

/// Run Mode 5 symbolic execution over `body`, returning state vector `s` or nil.
// local
[[nodiscard]] AlVal xa_be_x64_st_run_sym(auto body, auto cnt, auto idx_r, auto copy_r) {
  const auto init = xa_be_x64_avx_init_sym(int64_t{0}, nullptr, nullptr, AlMap{});
  const auto n16 = xa_be_x64_avx_intern(sexp(al_sym("cnt"), int64_t{0}), al_nth(int64_t{1}, init));
  const auto n17 = xa_be_x64_avx_intern(sexp(al_sym("bidx"), int64_t{0}), al_tail(n16));
  const auto e0 = al_vec_set(al_nth(int64_t{0}, init), cnt, al_head(n16));
  const auto e1 = al_if((copy_r >= int64_t{0}), [&]() { return al_vec_set(e0, copy_r, al_head(n16)); }, [&]() { return e0; });
  return xa_be_x64_st_sym_loop(
    body,
    std::vector<AlVal>{
      al_if((idx_r >= int64_t{0}), [&]() { return al_vec_set(e1, idx_r, al_head(n17)); }, [&]() { return e1; }),
      al_tail(n17),
      int64_t{0},
      int64_t{0},
      int64_t{-1},
      nullptr,
      nullptr,
      nullptr,
      AlMap{},
      nullptr,
    },
    cnt
  );
}

/// Build final Mode 5 plan (`pure` 5P or `hyb` 5H) from unified `(tdag invs rtid)`, or nil.
// local
[[nodiscard]] AlVal xa_be_x64_st_pick_mode(auto u0) {
  const auto tdag = al_nth(int64_t{0}, u0);
  const auto invs = al_nth(int64_t{1}, u0);
  const auto rtid = al_nth(int64_t{2}, u0);
  const auto nt = al_len(tdag);
  const auto fl = xa_be_x64_st_dag_flags(
    tdag,
    int64_t{2},
    nt,
    al_vec_set(xa_be_x64_avx_mkvec(nt, nullptr, nullptr), int64_t{1}, true),
    al_vec_set(xa_be_x64_avx_mkvec(nt, nullptr, nullptr), int64_t{0}, true),
    nullptr,
    nullptr
  );
  if ((!(al_truthy(al_nth(int64_t{2}, fl)))) && (nt >= int64_t{4})) {
    return al_list(al_sym("pure"), tdag, invs, rtid);
  } else if (al_truthy(al_nth(int64_t{3}, fl))) {
    const auto ex = xa_be_x64_st_extract_fold(
      tdag,
      invs,
      al_nth(int64_t{0}, fl),
      al_nth(int64_t{1}, fl),
      int64_t{2},
      nt,
      int64_t{1},
      int64_t{-1},
      nullptr
    );
    if (al_is_null(ex)) {
      return nullptr;
    } else {
      const auto pr = xa_be_x64_st_prune_prep(
        tdag,
        invs,
        int64_t{0},
        al_nth(int64_t{0}, ex),
        AlMap{},
        nullptr,
        AlMap{},
        nullptr
      );
      return al_list(
        al_sym("hyb"),
        al_nth(int64_t{0}, pr),
        al_nth(int64_t{1}, pr),
        al_nth(int64_t{2}, pr),
        al_nth(int64_t{1}, ex)
      );
    }
  } else {
    return nullptr;
  }
}

/// Analyze a single-block counted loop for Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or Hybrid 5H),
/// optionally proving raw intra-loop scratch slots (`< raw-hi`) dead across `ir-all`; returns plan or nil.
[[nodiscard]] AlVal xa_be_x64_st_analyze_x(auto orig_rev, auto after_jcc, auto acc, auto entry_live, auto exit_live, int64_t ref_cnt, auto ir_all, auto lh, int64_t raw_hi) {
  const auto lm = [&]() -> AlVal {
    if ((ref_cnt == int64_t{1}) &&
      ((entry_live & int64_t{65536}) == int64_t{0}) &&
      ((exit_live & int64_t{65536}) == int64_t{0})) {
      return xa_be_x64_st_match_latch(orig_rev, acc);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(lm)) {
    return nullptr;
  } else {
    const auto kind = al_nth(int64_t{0}, lm);
    const auto cnt = al_nth(int64_t{1}, lm);
    const auto lim = al_nth(int64_t{2}, lm);
    const auto idx_r = al_nth(int64_t{3}, lm);
    const auto copy_r = al_nth(int64_t{4}, lm);
    const auto s = xa_be_x64_st_run_sym(al_nth(int64_t{5}, lm), cnt, idx_r, copy_r);
    if (al_is_null(s)) {
      return nullptr;
    } else {
      const auto env = al_at_c<0>(s);
      const auto nodes = xa_air_list_to_vec(al_reverse(al_head(al_at_c<1>(s))));
      const auto nn = al_len(nodes);
      const auto dm = al_at_c<2>(s);
      const auto um = al_at_c<3>(s);
      const auto base = al_at_c<4>(s);
      const auto tgd = al_at_c<5>(s);
      const auto lds = al_reverse(al_at_c<6>(s));
      const auto nl = xa_list_len(lds);
      const auto menv = al_at_c<7>(s);
      const auto csp = al_vec_ref(nodes, al_vec_ref(env, cnt));
      const auto want_st = al_fx_mul((al_truthy(tgd) ? int64_t{64} : int64_t{8}), nl);
      const auto lim_r = [&]() -> AlVal {
        if (al_eq(kind, al_sym("jl-r"))) {
          return lim;
        } else if (al_eq(kind, al_sym("jl-m"))) {
          return al_tail(lim);
        } else {
          return int64_t{-1};
        }
      }();
      const auto skip_m = (int64_t{48} | (al_shl(int64_t{1}, cnt) | (al_if((copy_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, copy_r); }, [&]() { return int64_t{0}; }) | (al_if((idx_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, idx_r); }, [&]() { return int64_t{0}; }) | al_if((lim_r >= int64_t{0}), [&]() { return al_shl(int64_t{1}, lim_r); }, [&]() { return int64_t{0}; })))));
      const auto st_m = ((dm & (int64_t{65535} ^ skip_m)) & (um | (exit_live & int64_t{65535})));
      const auto ldp = al_if(((nl == int64_t{4}) || (nl == int64_t{8})), [&]() { return xa_be_x64_st_check_lds(lds, al_head(al_head(lds)), int64_t{0}, nullptr, nullptr); }, [&]() { return nullptr; });
      if (al_is_null(ldp) ||
        (!(al_eq(al_head(csp), al_sym("cnt")))) ||
        (!(al_nth(int64_t{1}, csp) == want_st)) ||
        (base < int64_t{0}) ||
        (!((dm & al_shl(int64_t{1}, base)) == int64_t{0})) ||
        (al_eq(kind, al_sym("jl-r")) && (!((dm & al_shl(int64_t{1}, lim)) == int64_t{0}))) ||
        (al_eq(kind, al_sym("jl-m")) && (!((um & al_shl(int64_t{1}, lim_r)) == int64_t{0}))) ||
        (!al_truthy(xa_be_x64_i32_fits(al_head(al_head(lds))))) ||
        ((nl == int64_t{8}) &&
          (!(al_truthy(xa_be_x64_i32_fits((al_head(al_head(lds)) + int64_t{32})))))) ||
        (!(al_truthy(xa_be_x64_st_slots_dead_p(al_at_c<9>(s), after_jcc, ir_all, lh, raw_hi)))) ||
        (al_eq(kind, al_sym("jl-m")) && al_has(al_at_c<8>(s), al_head(lim)))) {
        return nullptr;
      } else {
        const auto vs = xa_be_x64_st_order_accs(
          int64_t{0},
          st_m,
          al_if((nl == int64_t{8}), [&]() { return menv; }, [&]() { return env; }),
          xa_be_x64_st_masks(nodes, int64_t{0}, nn, nullptr),
          std::vector<AlVal>{int64_t{-1}, int64_t{-1}, int64_t{-1}, int64_t{-1}}
        );
        if (al_is_null(vs)) {
          return nullptr;
        } else {
          const auto ef = al_if((nl == int64_t{8}), [&]() { return menv; }, [&]() { return env; });
          const auto bad_rm = (dm | skip_m);
          const auto r0 = al_list(
            al_vec_ref(ef, al_nth(int64_t{0}, vs)),
            al_vec_ref(ef, al_nth(int64_t{1}, vs)),
            al_vec_ref(ef, al_nth(int64_t{2}, vs)),
            al_vec_ref(ef, al_nth(int64_t{3}, vs))
          );
          const auto u0 = xa_be_x64_st_unify_wl(
            al_list(al_cons(al_sym("visit"), r0)),
            al_put(al_put(AlMap{}, al_head(ldp), int64_t{0}), vs, int64_t{1}),
            al_list(sexp(al_sym("acc")), sexp(al_sym("ld"))),
            AlMap{},
            nullptr,
            nodes,
            bad_rm,
            r0
          );
          const auto r1 = al_list(
            al_vec_ref(env, al_nth(int64_t{0}, vs)),
            al_vec_ref(env, al_nth(int64_t{1}, vs)),
            al_vec_ref(env, al_nth(int64_t{2}, vs)),
            al_vec_ref(env, al_nth(int64_t{3}, vs))
          );
          const auto u1 = [&]() -> AlVal {
            if (al_is_null(u0) || (nl == int64_t{4})) {
              return u0;
            } else {
              return xa_be_x64_st_unify_wl(
                al_list(al_cons(al_sym("visit"), r1)),
                al_put(al_put(AlMap{}, al_tail(ldp), int64_t{0}), r0, int64_t{1}),
                al_list(sexp(al_sym("acc")), sexp(al_sym("ld"))),
                AlMap{},
                nullptr,
                nodes,
                bad_rm,
                r1
              );
            }
          }();
          const auto mode = al_if(((!al_is_null(u1)) && al_equal(u0, u1)), [&]() { return xa_be_x64_st_pick_mode(u0); }, [&]() { return nullptr; });
          if (al_is_null(mode)) {
            return nullptr;
          } else {
            return al_list(
              kind,
              cnt,
              lim,
              idx_r,
              copy_r,
              want_st,
              tgd,
              ((nl == int64_t{8}) ? int64_t{2} : int64_t{1}),
              base,
              al_head(al_head(lds)),
              vs,
              mode,
              xa_be_x64_avx_inv_reg_mask(al_nth(int64_t{1}, u0), int64_t{0})
            );
          }
        }
      }
    }
  }
}

/// 6-argument Mode 5 analyzer entrypoint (straight-line dead-slot check only).
[[nodiscard]] AlVal xa_be_x64_st_analyze(auto orig_rev, auto after_jcc, auto acc, auto entry_live, auto exit_live, int64_t ref_cnt) {
  return xa_be_x64_st_analyze_x(
    orig_rev,
    after_jcc,
    acc,
    entry_live,
    exit_live,
    ref_cnt,
    nullptr,
    nullptr,
    int64_t{0}
  );
}

