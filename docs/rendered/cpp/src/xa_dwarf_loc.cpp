// [Alien pure view (cpp) | 119 fns, 0 structs | 0 effectful]
// effects: pmap=1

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

[[nodiscard]] AlVal xa_dwl_any_f64_p(auto tys);
[[nodiscard]] AlVal xa_dwl_params_loop(auto ps, auto acc);
[[nodiscard]] AlVal xa_dwl_bit(auto r);
[[nodiscard]] AlVal xa_dwl_eff_pfx(auto s, auto i, auto end);
[[nodiscard]] AlVal xa_dwl_eff_op(auto s, auto i, auto end, auto rex);
[[nodiscard]] AlVal xa_dwl_eff_0f(auto s, auto i, auto end, auto rex);
[[nodiscard]] AlVal xa_dwl_not(auto x, auto a64);
[[nodiscard]] AlVal xa_dwl_s8(auto b);
[[nodiscard]] AlVal xa_dwl_s32(auto s, auto i);
[[nodiscard]] AlVal xa_dwl_x64_pfx(auto s, auto i, auto end, auto f2f3);
[[nodiscard]] AlVal xa_dwl_x64_fp_store_p(auto s, auto i, auto end, auto val, auto def_p);
[[nodiscard]] AlVal xa_dwl_x64_rbp_hit_p(auto s, auto mi, auto end, auto m, auto rex, auto val, auto sz, auto def_p);
[[nodiscard]] AlVal xa_dwl_a64_fp_store_p(auto w, auto val, auto x16o, auto x17o, auto def_p);
[[nodiscard]] AlVal xa_dwl_a64_track_x1617(auto w, auto eff, auto x16o, auto x17o);
[[nodiscard]] AlVal xa_dwl_frame_teardown_p(auto pk, auto a64);

/// Name of one parameter spec (a symbol, or `(name type ...)`), or nil for `&`-markers and destructuring patterns.
[[nodiscard]] AlVal xa_dwl_param_name(auto p) {
  if (al_is_sym(p)) {
    const auto n = al_str(p);
    if ((al_len(n) == int64_t{0}) || (al_at_c<0>(n) == int64_t{38})) {
      return nullptr;
    } else {
      return n;
    }
  } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
    return xa_dwl_param_name(al_head(p));
  } else {
    return nullptr;
  }
}

/// True when a type-table parameter type is an FP/SIMD type (passed in xmm/v0..v7 rather than GPRs; aliases are
/// already resolved there; a refinement keeps the base type at its head).
[[nodiscard]] AlVal xa_dwl_f64_type_p(auto ty) {
  if (al_is_str(ty)) {
    return (al_equal(ty, "f64") ||
      al_equal(ty, "f32") ||
      al_equal(ty, "f64x2") ||
      al_equal(ty, "f32x4") ||
      al_equal(ty, "i64x2") ||
      al_equal(ty, "i32x4") ||
      al_equal(ty, "i16x8") ||
      al_equal(ty, "i8x16"));
  } else if (al_is_sym(ty)) {
    return xa_dwl_f64_type_p(al_str(ty));
  } else if (al_is_pair(ty)) {
    return xa_dwl_f64_type_p(al_head(ty));
  } else {
    return nullptr;
  }
}

/// True when function `name` has an `f64` parameter according to the type table `ftypes` (name -> `(ptypes . rtype)`).
[[nodiscard]] AlVal xa_dwl_f64_fn_p(auto name, auto ftypes) {
  const auto hit = al_if(al_is_null(ftypes), [&]() { return nullptr; }, [&]() { return xa_sb_get(name, ftypes); });
  return al_and(
    al_is_pair(hit),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(hit)),
        [&]() -> AlVal {
          return xa_dwl_any_f64_p(al_head(al_tail(hit)));
        }
      );
    }
  );
}

/// True when a parameter type list holds an `f64`.
[[nodiscard]] AlVal xa_dwl_any_f64_p(auto tys) {
  if (!al_is_pair(tys)) {
    return nullptr;
  } else if (al_truthy(xa_dwl_f64_type_p(al_head(tys)))) {
    return true;
  } else {
    return xa_dwl_any_f64_p(al_tail(tys));
  }
}

/// Parameter names of the function table entry `rec`, or nil (none, or not describable).
[[nodiscard]] AlVal xa_dwl_params(auto rec) {
  if (al_is_pair(rec) && al_is_pair(al_tail(rec)) && al_is_pair(al_tail(al_tail(rec)))) {
    return xa_dwl_params_loop(al_nth(int64_t{2}, rec), nullptr);
  } else {
    return nullptr;
  }
}

/// Collect the names of the parameter specs `ps`; nil as soon as one cannot be described.
[[nodiscard]] AlVal xa_dwl_params_loop(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (!al_is_pair(ps)) {
    return nullptr;
  } else {
    const auto n = xa_dwl_param_name(al_head(ps));
    if (al_is_null(n)) {
      return nullptr;
    } else {
      return xa_dwl_params_loop(al_tail(ps), al_cons(n, acc));
    }
  }
}

/// Bitmask of bits `0..min(n,30)-1` for loop-invariant parameter tracking.
[[nodiscard]] AlVal xa_dwl_inv_all_mask(auto n) {
  const auto c = al_if((n < int64_t{30}), [&]() { return n; }, [&]() { return int64_t{30}; });
  if (c <= int64_t{0}) {
    return int64_t{0};
  } else {
    return al_fx_sub(al_shl(int64_t{1}, c), int64_t{1});
  }
}

/// Index of parameter name `nm` in `pnames` starting at `k`, or -1 when absent.
[[nodiscard]] AlVal xa_dwl_param_idx(auto nm, auto pnames, auto k) {
  if (al_is_null(pnames)) {
    return int64_t{-1};
  } else if (al_equal(nm, al_head(pnames))) {
    return k;
  } else {
    return xa_dwl_param_idx(nm, al_tail(pnames), al_fx_add(k, int64_t{1}));
  }
}

/// Add one bound parameter/variable name from pattern `pat` into shadow map `sh`.
[[nodiscard]] AlVal xa_dwl_sh_add_pat(auto pat, auto sh) {
  if (al_is_sym(pat)) {
    return al_put(sh, al_str(pat), true);
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
    return al_put(sh, al_str(al_head(pat)), true);
  } else {
    return sh;
  }
}

/// Add every bound name in parameter/variable list `ps` into shadow map `sh`.
[[nodiscard]] AlVal xa_dwl_sh_add_list(auto ps, auto sh) {
  if (!al_is_pair(ps)) {
    return sh;
  } else {
    return xa_dwl_sh_add_list(al_tail(ps), xa_dwl_sh_add_pat(al_head(ps), sh));
  }
}

/// Push each expression in `es` paired with shadow map `sh` onto worklist `wl`.
[[nodiscard]] AlVal xa_dwl_inv_push_exprs(auto es, auto sh, auto wl) {
  if (!al_is_pair(es)) {
    return wl;
  } else {
    return xa_dwl_inv_push_exprs(al_tail(es), sh, al_cons(al_cons(al_head(es), sh), wl));
  }
}

/// Push `let` binding init expressions under outer `sh` and collect bound names into `sh1`: `(wl . sh1)`.
[[nodiscard]] AlVal xa_dwl_inv_push_let(auto bnds, auto sh, auto wl, auto sh1) {
  if (!al_is_pair(bnds)) {
    return al_cons(wl, sh1);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b)) {
      return xa_dwl_inv_push_let(
        al_tail(bnds),
        sh,
        xa_dwl_inv_push_exprs(al_tail(b), sh, wl),
        xa_dwl_sh_add_pat(al_head(b), sh1)
      );
    } else {
      return xa_dwl_inv_push_let(al_tail(bnds), sh, wl, xa_dwl_sh_add_pat(b, sh1));
    }
  }
}

/// Push `let*` binding init expressions sequentially under cumulative `sh`: `(wl . sh1)`.
[[nodiscard]] AlVal xa_dwl_inv_push_letstar(auto bnds, auto sh, auto wl) {
  if (!al_is_pair(bnds)) {
    return al_cons(wl, sh);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b)) {
      return xa_dwl_inv_push_letstar(
        al_tail(bnds),
        xa_dwl_sh_add_pat(al_head(b), sh),
        xa_dwl_inv_push_exprs(al_tail(b), sh, wl)
      );
    } else {
      return xa_dwl_inv_push_letstar(al_tail(bnds), xa_dwl_sh_add_pat(b, sh), wl);
    }
  }
}

/// Push `case` clause bodies (skipping datum tags) under `sh` onto `wl`.
[[nodiscard]] AlVal xa_dwl_inv_push_case(auto cls, auto sh, auto wl) {
  if (!al_is_pair(cls)) {
    return wl;
  } else {
    const auto c = al_head(cls);
    return xa_dwl_inv_push_case(
      al_tail(cls),
      sh,
      al_if(al_is_pair(c), [&]() { return xa_dwl_inv_push_exprs(al_tail(c), sh, wl); }, [&]() { return wl; })
    );
  }
}

/// Push `cond` clause expressions under `sh` onto `wl`.
[[nodiscard]] AlVal xa_dwl_inv_push_cond(auto cls, auto sh, auto wl) {
  if (!al_is_pair(cls)) {
    return wl;
  } else {
    const auto c = al_head(cls);
    return xa_dwl_inv_push_cond(
      al_tail(cls),
      sh,
      al_if(al_is_pair(c), [&]() { return xa_dwl_inv_push_exprs(c, sh, wl); }, [&]() { return wl; })
    );
  }
}

/// Clear bit `k` in `inv` for every self-call argument that is not the unshadowed parameter `p_k` (0 on arity mismatch).
[[nodiscard]] AlVal xa_dwl_inv_check_call(auto args, auto pnames, auto k, auto sh, auto inv) {
  if (al_is_null(args) && al_is_null(pnames)) {
    return inv;
  } else if ((!al_is_pair(args)) || (!al_is_pair(pnames))) {
    return int64_t{0};
  } else {
    const auto a = al_head(args);
    const auto pn = al_head(pnames);
    const auto same = (al_is_sym(a) && al_equal(al_str(a), pn) && (!(al_has(sh, pn))));
    const auto inv1 = al_if((al_truthy(same) || (k >= int64_t{30})), [&]() { return inv; }, [&]() { return (inv & (xa_dwl_bit(k) ^ int64_t{1073741823})); });
    return xa_dwl_inv_check_call(
      al_tail(args),
      al_tail(pnames),
      al_fx_add(k, int64_t{1}),
      sh,
      inv1
    );
  }
}

/// Iterative tail-recursive AST walk computing `(inv-mask . mut-mask)` for function `fname` with `pnames`.
/// A parameter stays in `inv-mask` only if never `setq`'d and passed unchanged in every self-call; fails closed.
[[nodiscard]] AlVal xa_dwl_inv_walk(auto wl, auto fname, auto pnames, auto inv, auto mut) {
  if (al_is_null(wl)) {
    return al_cons(inv, mut);
  } else {
    const auto item = al_head(wl);
    const auto expr = al_head(item);
    const auto sh = al_tail(item);
    const auto rest = al_tail(wl);
    if (!al_is_pair(expr)) {
      return xa_dwl_inv_walk(rest, fname, pnames, inv, mut);
    } else if (al_is_sym(al_head(expr))) {
      const auto hn = al_string_downcase(al_str(al_head(expr)));
      const auto args = al_tail(expr);
      if (al_equal(hn, "quote")) {
        return xa_dwl_inv_walk(rest, fname, pnames, inv, mut);
      } else if (al_equal(hn, "setq") || al_equal(hn, "__xa_setq")) {
        const auto vs = al_if((al_is_pair(args) && al_is_sym(al_head(args))), [&]() { return al_str(al_head(args)); }, [&]() { return nullptr; });
        const auto idx = al_if(((!al_is_null(vs)) && (!(al_has(sh, vs)))), [&]() { return xa_dwl_param_idx(vs, pnames, int64_t{0}); }, [&]() { return int64_t{-1}; });
        const auto bit = al_if(((idx >= int64_t{0}) && (idx < int64_t{30})), [&]() { return xa_dwl_bit(idx); }, [&]() { return int64_t{0}; });
        const auto inv1 = (inv & (bit ^ int64_t{1073741823}));
        const auto mut1 = (mut | bit);
        const auto wl1 = al_if(al_is_pair(args), [&]() { return xa_dwl_inv_push_exprs(al_tail(args), sh, rest); }, [&]() { return rest; });
        return xa_dwl_inv_walk(wl1, fname, pnames, inv1, mut1);
      } else if (al_equal(hn, "let") || al_equal(hn, "par-let")) {
        if (al_is_pair(args)) {
          const auto lr = xa_dwl_inv_push_let(al_head(args), sh, rest, sh);
          const auto wl1 = xa_dwl_inv_push_exprs(al_tail(args), al_tail(lr), al_head(lr));
          return xa_dwl_inv_walk(wl1, fname, pnames, inv, mut);
        } else {
          return xa_dwl_inv_walk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "let*")) {
        if (al_is_pair(args)) {
          const auto lr = xa_dwl_inv_push_letstar(al_head(args), sh, rest);
          const auto wl1 = xa_dwl_inv_push_exprs(al_tail(args), al_tail(lr), al_head(lr));
          return xa_dwl_inv_walk(wl1, fname, pnames, inv, mut);
        } else {
          return xa_dwl_inv_walk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "lambda") || al_equal(hn, "fn")) {
        if (al_is_pair(args)) {
          const auto wl1 = xa_dwl_inv_push_exprs(al_tail(args), xa_dwl_sh_add_list(al_head(args), sh), rest);
          return xa_dwl_inv_walk(wl1, fname, pnames, inv, mut);
        } else {
          return xa_dwl_inv_walk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind") || al_equal(hn, "multiple-value-bind")) {
        if (al_is_pair(args) && al_is_pair(al_tail(args))) {
          const auto wl1 = al_cons(al_cons(al_head(al_tail(args)), sh), rest);
          const auto wl2 = xa_dwl_inv_push_exprs(
            al_tail(al_tail(args)),
            xa_dwl_sh_add_list(al_head(args), sh),
            wl1
          );
          return xa_dwl_inv_walk(wl2, fname, pnames, inv, mut);
        } else {
          return xa_dwl_inv_walk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_pair(args)) {
          return xa_dwl_inv_walk(
            xa_dwl_inv_push_case(al_tail(args), sh, al_cons(al_cons(al_head(args), sh), rest)),
            fname,
            pnames,
            inv,
            mut
          );
        } else {
          return xa_dwl_inv_walk(rest, fname, pnames, inv, mut);
        }
      } else if (al_equal(hn, "cond")) {
        return xa_dwl_inv_walk(xa_dwl_inv_push_cond(args, sh, rest), fname, pnames, inv, mut);
      } else if (al_equal(hn, "funcall") || al_equal(hn, "apply")) {
        const auto inv1 = [&]() -> AlVal {
          if (al_is_pair(args) &&
            al_is_sym(al_head(args)) &&
            al_equal(al_string_downcase(al_str(al_head(args))), fname) &&
            (!(al_has(sh, al_str(al_head(args)))))) {
            return int64_t{0};
          } else {
            return inv;
          }
        }();
        return xa_dwl_inv_walk(xa_dwl_inv_push_exprs(args, sh, rest), fname, pnames, inv1, mut);
      } else {
        const auto inv1 = al_if((al_equal(hn, fname) && (!(al_has(sh, al_str(al_head(expr)))))), [&]() { return xa_dwl_inv_check_call(args, pnames, int64_t{0}, sh, inv); }, [&]() { return inv; });
        return xa_dwl_inv_walk(xa_dwl_inv_push_exprs(args, sh, rest), fname, pnames, inv1, mut);
      }
    } else {
      return xa_dwl_inv_walk(
        xa_dwl_inv_push_exprs(al_tail(expr), sh, al_cons(al_cons(al_head(expr), sh), rest)),
        fname,
        pnames,
        inv,
        mut
      );
    }
  }
}

/// Compute `(inv-mask . mut-mask)` for function `fname` from its `funs` record `rec` and `pnames`; fails closed `(0 . 0)`.
[[nodiscard]] AlVal xa_dwl_fn_inv(auto fname, auto rec, auto pnames) {
  if (al_is_str(fname) &&
    al_is_pair(rec) &&
    al_is_pair(al_tail(rec)) &&
    al_is_pair(al_tail(al_tail(rec))) &&
    al_is_pair(al_tail(al_tail(al_tail(rec)))) &&
    (!(al_is_null(al_nth(int64_t{3}, rec))))) {
    return xa_dwl_inv_walk(
      al_list(al_cons(al_nth(int64_t{3}, rec), AlMap{})),
      al_string_downcase(fname),
      pnames,
      xa_dwl_inv_all_mask(al_len(pnames)),
      int64_t{0}
    );
  } else {
    return al_cons(int64_t{0}, int64_t{0});
  }
}

/// Mask of the x86-64 registers a call may change: rax, rcx, rdx, rsi, rdi and r8-r11 (rbx, r14 and r15 are
/// preserved, r12, r13, rbp and rsp pinned).
[[nodiscard]] AlVal xa_dwl_call_mask() {
  return int64_t{4039};
}

/// Mask of the AArch64 registers a call may change: x0..x18, x26, x27 and x30 (x19..x25, x28 and x29 survive calls).
[[nodiscard]] AlVal xa_dwl_call_mask_a64() {
  return int64_t{1275592703};
}

/// Bit of hardware register `r`.
[[nodiscard]] AlVal xa_dwl_bit(auto r) {
  return al_shl(int64_t{1}, r);
}

/// Bit of AArch64 GPR `r` (0 for xzr/sp = 31).
[[nodiscard]] AlVal xa_dwl_a64_bit(auto r) {
  if ((r < int64_t{0}) || (r >= int64_t{31})) {
    return int64_t{0};
  } else {
    return al_shl(int64_t{1}, r);
  }
}

/// Write-mask effect for a single AArch64 destination GPR `r` (xzr/sp writes no tracked register).
[[nodiscard]] AlVal xa_dwl_a64_w1(auto r) {
  return al_list(int64_t{1}, xa_dwl_a64_bit(r));
}

/// ModRM reg field extended by REX.R.
[[nodiscard]] AlVal xa_dwl_reg(auto m, auto rex) {
  return ((al_shr(m, int64_t{3}) & int64_t{7}) | (((rex & int64_t{4}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
}

/// ModRM rm field extended by REX.B.
[[nodiscard]] AlVal xa_dwl_rm(auto m, auto rex) {
  return ((m & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
}

/// Register in the low three opcode bits, extended by REX.B.
[[nodiscard]] AlVal xa_dwl_opreg(auto op, auto rex) {
  return ((op & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
}

/// Write effect on the rm operand: its register when the operand is a register (mod 3), nothing for memory.
[[nodiscard]] AlVal xa_dwl_rm_write(auto m, auto rex) {
  return al_list(
    int64_t{1},
    al_if((al_shr(m, int64_t{6}) == int64_t{3}), [&]() { return xa_dwl_bit(xa_dwl_rm(m, rex)); }, [&]() { return int64_t{0}; })
  );
}

/// Effect of the instruction `[i, end)` of `s` (decoded length known).
[[nodiscard]] AlVal xa_dwl_effect(auto s, auto i, auto end) {
  return xa_dwl_eff_pfx(s, i, end);
}

/// Skip legacy prefixes, then a REX byte, and classify the opcode.
[[nodiscard]] AlVal xa_dwl_eff_pfx(auto s, auto i, auto end) {
  if (i >= end) {
    return al_list(int64_t{4});
  } else {
    const auto b = al_at(s, i);
    if (al_truthy(xa_dwc_legacy_pfx_p(b))) {
      return xa_dwl_eff_pfx(s, al_fx_add(i, int64_t{1}), end);
    } else if ((b >= int64_t{64}) && (b <= int64_t{79})) {
      return xa_dwl_eff_op(s, al_fx_add(i, int64_t{1}), end, b);
    } else {
      return xa_dwl_eff_op(s, i, end, int64_t{0});
    }
  }
}

/// ALU block `00`-`3F`: rows 0-6 write their destination, `cmp` (row 7) writes nothing.
[[nodiscard]] AlVal xa_dwl_eff_alu(auto op, auto m, auto rex) {
  const auto lo = (op & int64_t{7});
  if (lo >= int64_t{6}) {
    return al_list(int64_t{4});
  } else if ((op & int64_t{56}) == int64_t{56}) {
    return al_list(int64_t{1}, int64_t{0});
  } else if (lo < int64_t{2}) {
    return xa_dwl_rm_write(m, rex);
  } else if (lo < int64_t{4}) {
    return al_list(int64_t{1}, xa_dwl_bit(xa_dwl_reg(m, rex)));
  } else {
    return al_list(int64_t{1}, int64_t{1});
  }
}

/// Groups `F6`/`F7` (test, not, neg, mul/imul/div/idiv) and `FE`/`FF` (inc, dec, call, jmp, push) by ModRM reg `g`.
[[nodiscard]] AlVal xa_dwl_eff_grp(auto op, auto g, auto m, auto rex) {
  if (op < int64_t{254}) {
    if (g < int64_t{2}) {
      return al_list(int64_t{1}, int64_t{0});
    } else if (g < int64_t{4}) {
      return xa_dwl_rm_write(m, rex);
    } else {
      return al_list(int64_t{1}, int64_t{5});
    }
  } else if (g < int64_t{2}) {
    return xa_dwl_rm_write(m, rex);
  } else if (g < int64_t{4}) {
    return al_list(int64_t{3});
  } else if (g < int64_t{6}) {
    return al_list(int64_t{0});
  } else if (g == int64_t{6}) {
    return al_list(int64_t{1}, int64_t{0});
  } else {
    return al_list(int64_t{4});
  }
}

/// One-byte opcodes `40`-`FF`.
[[nodiscard]] AlVal xa_dwl_eff_1b(auto op, auto m, auto rex) {
  const auto w = (!((rex & int64_t{8}) == int64_t{0}));
  const auto mod3 = (al_shr(m, int64_t{6}) == int64_t{3});
  const auto reg = xa_dwl_reg(m, rex);
  if ((op >= int64_t{80}) && (op <= int64_t{87})) {
    return al_list(int64_t{1}, int64_t{0});
  } else if ((op >= int64_t{88}) && (op <= int64_t{95})) {
    return al_list(int64_t{1}, xa_dwl_bit(xa_dwl_opreg(op, rex)));
  } else if ((op == int64_t{104}) ||
    (op == int64_t{106}) ||
    (op == int64_t{132}) ||
    (op == int64_t{133}) ||
    (op == int64_t{168}) ||
    (op == int64_t{169})) {
    return al_list(int64_t{1}, int64_t{0});
  } else if ((op == int64_t{105}) ||
    (op == int64_t{107}) ||
    (op == int64_t{138}) ||
    (op == int64_t{141})) {
    return al_list(int64_t{1}, xa_dwl_bit(reg));
  } else if ((op >= int64_t{112}) && (op <= int64_t{127})) {
    return al_list(int64_t{1}, int64_t{0});
  } else if ((op >= int64_t{128}) && (op <= int64_t{131})) {
    if ((al_shr(m, int64_t{3}) & int64_t{7}) == int64_t{7}) {
      return al_list(int64_t{1}, int64_t{0});
    } else {
      return xa_dwl_rm_write(m, rex);
    }
  } else if ((op == int64_t{134}) || (op == int64_t{135})) {
    return al_list(
      int64_t{1},
      (xa_dwl_bit(reg) | al_if(al_truthy(mod3), [&]() { return xa_dwl_bit(xa_dwl_rm(m, rex)); }, [&]() { return int64_t{0}; }))
    );
  } else if (op == int64_t{136}) {
    return xa_dwl_rm_write(m, rex);
  } else if (op == int64_t{137}) {
    if (al_truthy(mod3) && al_truthy(w)) {
      return al_list(int64_t{2}, xa_dwl_rm(m, rex), reg);
    } else {
      return xa_dwl_rm_write(m, rex);
    }
  } else if (op == int64_t{139}) {
    if (al_truthy(mod3) && al_truthy(w)) {
      return al_list(int64_t{2}, reg, xa_dwl_rm(m, rex));
    } else {
      return al_list(int64_t{1}, xa_dwl_bit(reg));
    }
  } else if ((op >= int64_t{144}) && (op <= int64_t{151})) {
    const auto r = xa_dwl_opreg(op, rex);
    if (r == int64_t{0}) {
      return al_list(int64_t{1}, int64_t{0});
    } else {
      return al_list(int64_t{1}, (int64_t{1} | xa_dwl_bit(r)));
    }
  } else if (op == int64_t{152}) {
    return al_list(int64_t{1}, int64_t{1});
  } else if (op == int64_t{153}) {
    return al_list(int64_t{1}, int64_t{4});
  } else if ((op >= int64_t{176}) && (op <= int64_t{191})) {
    return al_list(int64_t{1}, xa_dwl_bit(xa_dwl_opreg(op, rex)));
  } else if ((op == int64_t{192}) ||
    (op == int64_t{193}) ||
    ((op >= int64_t{208}) && (op <= int64_t{211})) ||
    (op == int64_t{198}) ||
    (op == int64_t{199})) {
    return xa_dwl_rm_write(m, rex);
  } else if ((op == int64_t{194}) ||
    (op == int64_t{195}) ||
    (op == int64_t{204}) ||
    (op == int64_t{205}) ||
    (op == int64_t{233}) ||
    (op == int64_t{235})) {
    return al_list(int64_t{0});
  } else if (op == int64_t{201}) {
    return al_list(int64_t{1}, int64_t{48});
  } else if (op == int64_t{232}) {
    return al_list(int64_t{3});
  } else if ((op == int64_t{246}) ||
    (op == int64_t{247}) ||
    (op == int64_t{254}) ||
    (op == int64_t{255})) {
    return xa_dwl_eff_grp(op, (al_shr(m, int64_t{3}) & int64_t{7}), m, rex);
  } else {
    return al_list(int64_t{4});
  }
}

/// Opcode at `i` (after prefixes and REX `rex`).
[[nodiscard]] AlVal xa_dwl_eff_op(auto s, auto i, auto end, auto rex) {
  if (i >= end) {
    return al_list(int64_t{4});
  } else {
    const auto op = al_at(s, i);
    const auto m = al_if((al_fx_add(i, int64_t{1}) < end), [&]() { return al_at(s, al_fx_add(i, int64_t{1})); }, [&]() { return int64_t{0}; });
    if (op == int64_t{15}) {
      return xa_dwl_eff_0f(s, al_fx_add(i, int64_t{1}), end, rex);
    } else if (op < int64_t{64}) {
      return xa_dwl_eff_alu(op, m, rex);
    } else {
      return xa_dwl_eff_1b(op, m, rex);
    }
  }
}

/// Two-byte opcodes `0F xx`: the general-register forms used by the code generator and the SSE forms whose only
/// destination is a vector register (or memory or flags).
[[nodiscard]] AlVal xa_dwl_eff_0f(auto s, auto i, auto end, auto rex) {
  if (i >= end) {
    return al_list(int64_t{4});
  } else {
    const auto op = al_at(s, i);
    const auto m = al_if((al_fx_add(i, int64_t{1}) < end), [&]() { return al_at(s, al_fx_add(i, int64_t{1})); }, [&]() { return int64_t{0}; });
    const auto reg = xa_dwl_reg(m, rex);
    if (op == int64_t{5}) {
      return al_list(int64_t{1}, int64_t{2051});
    } else if (op == int64_t{11}) {
      return al_list(int64_t{0});
    } else if ((op == int64_t{31}) ||
      (op == int64_t{163}) ||
      ((op >= int64_t{128}) && (op <= int64_t{143}))) {
      return al_list(int64_t{1}, int64_t{0});
    } else if (op == int64_t{49}) {
      return al_list(int64_t{1}, int64_t{5});
    } else if (op == int64_t{162}) {
      return al_list(int64_t{1}, int64_t{15});
    } else if (((op >= int64_t{64}) && (op <= int64_t{79})) ||
      (op == int64_t{175}) ||
      (op == int64_t{182}) ||
      (op == int64_t{183}) ||
      (op == int64_t{190}) ||
      (op == int64_t{191}) ||
      (op == int64_t{188}) ||
      (op == int64_t{189}) ||
      (op == int64_t{184}) ||
      (op == int64_t{44}) ||
      (op == int64_t{45}) ||
      (op == int64_t{80}) ||
      (op == int64_t{197}) ||
      (op == int64_t{215})) {
      return al_list(int64_t{1}, xa_dwl_bit(reg));
    } else if (((op >= int64_t{144}) && (op <= int64_t{159})) ||
      (op == int64_t{171}) ||
      (op == int64_t{179}) ||
      (op == int64_t{187}) ||
      (op == int64_t{164}) ||
      (op == int64_t{165}) ||
      (op == int64_t{172}) ||
      (op == int64_t{173}) ||
      (op == int64_t{126})) {
      return xa_dwl_rm_write(m, rex);
    } else if (op == int64_t{186}) {
      if ((al_shr(m, int64_t{3}) & int64_t{7}) == int64_t{4}) {
        return al_list(int64_t{1}, int64_t{0});
      } else {
        return xa_dwl_rm_write(m, rex);
      }
    } else if ((op >= int64_t{200}) && (op <= int64_t{207})) {
      return al_list(int64_t{1}, xa_dwl_bit(xa_dwl_opreg(op, rex)));
    } else if ((op == int64_t{16}) ||
      (op == int64_t{17}) ||
      (op == int64_t{40}) ||
      (op == int64_t{41}) ||
      (op == int64_t{46}) ||
      (op == int64_t{47}) ||
      ((op >= int64_t{81}) && (op <= int64_t{95})) ||
      (op == int64_t{110}) ||
      (op == int64_t{194}) ||
      (op == int64_t{198}) ||
      (op == int64_t{214}) ||
      (op == int64_t{127}) ||
      (op == int64_t{111})) {
      return al_list(int64_t{1}, int64_t{0});
    } else {
      return al_list(int64_t{4});
    }
  }
}

/// AArch64 branch, exception and system register effects.
[[nodiscard]] AlVal xa_dwl_eff_a64_br(auto w) {
  if ((w & int64_t{4227858432LL}) == int64_t{335544320}) {
    return al_list(int64_t{0});
  } else if ((w & int64_t{4227858432LL}) == int64_t{2483027968LL}) {
    return al_list(int64_t{3});
  } else if (((w & int64_t{4278190096LL}) == int64_t{1409286144}) ||
    ((w & int64_t{2113929216}) == int64_t{872415232}) ||
    ((w & int64_t{2113929216}) == int64_t{905969664})) {
    return al_list(int64_t{1}, int64_t{0});
  } else if ((w & int64_t{4294966303LL}) == int64_t{3592355840LL}) {
    return al_list(int64_t{0});
  } else if ((w & int64_t{4294966303LL}) == int64_t{3594452992LL}) {
    return al_list(int64_t{3});
  } else if ((w & int64_t{4294966303LL}) == int64_t{3596550144LL}) {
    return al_list(int64_t{0});
  } else if (((w & int64_t{4292870175LL}) == int64_t{3558866944LL}) ||
    (al_shr(w, int64_t{16}) == int64_t{0})) {
    return al_list(int64_t{0});
  } else if ((((w & int64_t{4294967071LL}) == int64_t{3573751839LL}) && (w <= int64_t{3573751999LL})) ||
    ((w & int64_t{4294967103LL}) == int64_t{3573752863LL}) ||
    (w == int64_t{3573752479LL}) ||
    ((w & int64_t{4294963231LL}) == int64_t{3573755935LL})) {
    return al_list(int64_t{1}, int64_t{0});
  } else if ((w & int64_t{4293918720LL}) == int64_t{3576692736LL}) {
    return xa_dwl_a64_w1((w & int64_t{31}));
  } else {
    return al_list(int64_t{4});
  }
}

/// AArch64 data-processing immediate register effects.
[[nodiscard]] AlVal xa_dwl_eff_a64_imm(auto w) {
  const auto rd = (w & int64_t{31});
  const auto rn = (al_shr(w, int64_t{5}) & int64_t{31});
  if (((w & int64_t{4294966272LL}) == int64_t{2432696320LL}) &&
    (rd < int64_t{31}) &&
    (rn < int64_t{31})) {
    return al_list(int64_t{2}, rd, rn);
  } else if (((w & int64_t{520093696}) == int64_t{268435456}) ||
    ((w & int64_t{520093696}) == int64_t{285212672}) ||
    ((w & int64_t{528482304}) == int64_t{301989888}) ||
    ((w & int64_t{528482304}) == int64_t{310378496}) ||
    ((w & int64_t{528482304}) == int64_t{318767104}) ||
    ((w & int64_t{528482304}) == int64_t{327155712})) {
    return xa_dwl_a64_w1(rd);
  } else {
    return al_list(int64_t{4});
  }
}

/// AArch64 data-processing register effects (GPR instructions).
[[nodiscard]] AlVal xa_dwl_eff_a64_reg(auto w) {
  const auto rd = (w & int64_t{31});
  const auto rm = (al_shr(w, int64_t{16}) & int64_t{31});
  if ((w & int64_t{4292935648LL}) == int64_t{2852127712LL}) {
    if ((rd < int64_t{31}) && (rm < int64_t{31})) {
      return al_list(int64_t{2}, rd, rm);
    } else {
      return xa_dwl_a64_w1(rd);
    }
  } else if ((w & int64_t{534773760}) == int64_t{440401920}) {
    return al_list(int64_t{1}, int64_t{0});
  } else {
    return xa_dwl_a64_w1(rd);
  }
}

/// AArch64 load/store register effects (pairs, single-reg unscaled/scaled/reg-offset, literals).
[[nodiscard]] AlVal xa_dwl_eff_a64_ldst(auto w) {
  const auto rt = (w & int64_t{31});
  const auto rn = (al_shr(w, int64_t{5}) & int64_t{31});
  const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
  const auto v = (!((w & int64_t{67108864}) == int64_t{0}));
  if ((w & int64_t{973078528}) == int64_t{671088640}) {
    const auto load = (!((w & int64_t{4194304}) == int64_t{0}));
    const auto idx = (al_shr(w, int64_t{23}) & int64_t{3});
    const auto wb = ((idx == int64_t{1}) || (idx == int64_t{3}));
    const auto m0 = al_if((al_truthy(load) && (!al_truthy(v))), [&]() { return (xa_dwl_a64_bit(rt) | xa_dwl_a64_bit(rt2)); }, [&]() { return int64_t{0}; });
    return al_list(
      int64_t{1},
      al_if(al_truthy(wb), [&]() { return (m0 | xa_dwl_a64_bit(rn)); }, [&]() { return m0; })
    );
  } else if (((w & int64_t{991952896}) == int64_t{941621248}) &&
    (!((w & int64_t{3072}) == int64_t{2048}))) {
    return al_list(int64_t{4});
  } else if (((w & int64_t{989855744}) == int64_t{939524096}) ||
    ((w & int64_t{989855744}) == int64_t{956301312})) {
    const auto opc = (al_shr(w, int64_t{22}) & int64_t{3});
    const auto wb = ((w & int64_t{18875392}) == int64_t{1024});
    const auto m0 = al_if(((!al_truthy(v)) && (!(opc == int64_t{0}))), [&]() { return xa_dwl_a64_bit(rt); }, [&]() { return int64_t{0}; });
    return al_list(
      int64_t{1},
      al_if(al_truthy(wb), [&]() { return (m0 | xa_dwl_a64_bit(rn)); }, [&]() { return m0; })
    );
  } else if ((w & int64_t{989855744}) == int64_t{402653184}) {
    if (al_truthy(v)) {
      return al_list(int64_t{1}, int64_t{0});
    } else {
      return xa_dwl_a64_w1(rt);
    }
  } else {
    return al_list(int64_t{4});
  }
}

/// AArch64 scalar FP and Advanced SIMD register effects (vector-only ops write no GPR; FP/SIMD-to-GPR writes Rd).
[[nodiscard]] AlVal xa_dwl_eff_a64_fp(auto w) {
  if (((w & int64_t{1595935744}) == int64_t{505415680}) ||
    ((w & int64_t{1595964416}) == int64_t{505430016}) ||
    ((w & int64_t{1593835520}) == int64_t{520093696}) ||
    ((w & int64_t{1595935744}) == int64_t{505416704}) ||
    ((w & int64_t{1595939840}) == int64_t{505417728}) ||
    ((w & int64_t{1595948032}) == int64_t{505421824})) {
    return al_list(int64_t{1}, int64_t{0});
  } else if ((w & int64_t{520093696}) == int64_t{234881024}) {
    if (((w & int64_t{3219192832LL}) == int64_t{234892288}) ||
      ((w & int64_t{3219192832LL}) == int64_t{234896384})) {
      return xa_dwl_a64_w1((w & int64_t{31}));
    } else {
      return al_list(int64_t{1}, int64_t{0});
    }
  } else {
    return xa_dwl_a64_w1((w & int64_t{31}));
  }
}

/// General-register effect of one 32-bit AArch64 instruction word `w`.
[[nodiscard]] AlVal xa_dwl_effect_a64(auto w) {
  const auto op0 = (al_shr(w, int64_t{25}) & int64_t{15});
  if ((op0 & int64_t{14}) == int64_t{10}) {
    return xa_dwl_eff_a64_br(w);
  } else if ((op0 & int64_t{14}) == int64_t{8}) {
    return xa_dwl_eff_a64_imm(w);
  } else if ((op0 & int64_t{5}) == int64_t{4}) {
    return xa_dwl_eff_a64_ldst(w);
  } else if ((op0 & int64_t{7}) == int64_t{5}) {
    return xa_dwl_eff_a64_reg(w);
  } else if ((op0 & int64_t{7}) == int64_t{7}) {
    return xa_dwl_eff_a64_fp(w);
  } else {
    if (al_shr(w, int64_t{16}) == int64_t{0}) {
      return al_list(int64_t{0});
    } else {
      return al_list(int64_t{4});
    }
  }
}

/// Decode every instruction in `[i, end)` of `s` into `(ok . ascending-rel-pk-list)`.
[[nodiscard]] AlVal xa_dwl_decode_all(auto s, auto i, auto end, auto base, auto acc, auto a64) {
  if (i >= end) {
    return al_cons((i == end), al_reverse(acc));
  } else {
    const auto pk = al_if(al_truthy(a64), [&]() { return xa_dwa_decode(s, i, end); }, [&]() { return xa_dwc_decode(s, i, end); });
    if (pk == int64_t{0}) {
      return al_cons(nullptr, nullptr);
    } else {
      return xa_dwl_decode_all(
        s,
        al_fx_add(i, xa_dwc_pk_len(pk)),
        end,
        base,
        al_cons(al_cons(al_fx_sub(i, base), pk), acc),
        a64
      );
    }
  }
}

/// Extract exact signed displacement `disp` when x86-64 ModRM `m` at `mi` addresses `[rbp + disp]` with no index.
[[nodiscard]] AlVal xa_dwl_x64_rbp_disp(auto s, auto mi, auto end, auto m, auto rex) {
  const auto md = al_shr(m, int64_t{6});
  const auto rm = (m & int64_t{7});
  if (!((rex & int64_t{1}) == int64_t{0})) {
    return nullptr;
  } else if (rm == int64_t{5}) {
    if ((md == int64_t{1}) && (al_fx_add(mi, int64_t{1}) < end)) {
      return xa_dwl_s8(al_at(s, al_fx_add(mi, int64_t{1})));
    } else if ((md == int64_t{2}) && (al_fx_add(mi, int64_t{4}) < end)) {
      return xa_dwl_s32(s, al_fx_add(mi, int64_t{1}));
    } else {
      return nullptr;
    }
  } else if ((rm == int64_t{4}) &&
    ((md == int64_t{1}) || (md == int64_t{2})) &&
    (al_fx_add(mi, int64_t{1}) < end)) {
    const auto sib = al_at(s, al_fx_add(mi, int64_t{1}));
    if ((!((sib & int64_t{7}) == int64_t{5})) ||
      (!((rex & int64_t{2}) == int64_t{0})) ||
      (!((al_shr(sib, int64_t{3}) & int64_t{7}) == int64_t{4}))) {
      return nullptr;
    } else if ((md == int64_t{1}) && (al_fx_add(mi, int64_t{2}) < end)) {
      return xa_dwl_s8(al_at(s, al_fx_add(mi, int64_t{2})));
    } else if ((md == int64_t{2}) && (al_fx_add(mi, int64_t{5}) < end)) {
      return xa_dwl_s32(s, al_fx_add(mi, int64_t{2}));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Decode x86-64 64-bit `mov %reg, disp(%rbp)` (want-op = 137) or `mov disp(%rbp), %reg` (want-op = 139): `(reg . disp)` or nil.
[[nodiscard]] AlVal xa_dwl_x64_fp_mov(auto s, auto i, auto end, auto want_op) {
  const auto pf = xa_dwl_x64_pfx(s, i, end, nullptr);
  const auto oi = al_at_c<0>(pf);
  const auto rex = al_at_c<1>(pf);
  if ((al_fx_add(oi, int64_t{1}) >= end) ||
    ((rex & int64_t{8}) == int64_t{0}) ||
    (!(al_at(s, oi) == want_op))) {
    return nullptr;
  } else {
    const auto mi = al_fx_add(oi, int64_t{1});
    const auto m = al_at(s, mi);
    const auto d = xa_dwl_x64_rbp_disp(s, mi, end, m, rex);
    if (al_is_null(d)) {
      return nullptr;
    } else {
      return al_cons(xa_dwl_reg(m, rex), d);
    }
  }
}

/// Decode AArch64 64-bit GPR store (`stur`/`str`/`stp`) or load (`ldur`/`ldr`/`ldp`) relative to `x29`/`x16`/`x17`:
/// returns list of `(reg . fp-off)` pairs or nil.
[[nodiscard]] AlVal xa_dwl_a64_fp_mem_ops(auto w, auto x16o, auto x17o, auto load_p) {
  const auto rn = (al_shr(w, int64_t{5}) & int64_t{31});
  const auto boff = [&]() -> AlVal {
    if (rn == int64_t{29}) {
      return int64_t{0};
    } else if (rn == int64_t{16}) {
      return x16o;
    } else if (rn == int64_t{17}) {
      return x17o;
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(boff)) {
    return nullptr;
  } else {
    const auto rt = (w & int64_t{31});
    const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
    if ((w & int64_t{4292873216LL}) == (al_truthy(load_p) ? int64_t{4164943872LL} : int64_t{4160749568LL})) {
      const auto imm9 = (al_shr(w, int64_t{12}) & int64_t{511});
      const auto d = al_fx_add(boff, al_if((imm9 >= int64_t{256}), [&]() { return al_fx_sub(imm9, int64_t{512}); }, [&]() { return imm9; }));
      if ((!al_truthy(load_p)) || (rt < int64_t{31})) {
        return al_list(al_cons(rt, d));
      } else {
        return nullptr;
      }
    } else if ((w & int64_t{4290772992LL}) == (al_truthy(load_p) ? int64_t{4181721088LL} : int64_t{4177526784LL})) {
      const auto d = al_fx_add(boff, al_fx_mul(int64_t{8}, (al_shr(w, int64_t{10}) & int64_t{4095})));
      if ((!al_truthy(load_p)) || (rt < int64_t{31})) {
        return al_list(al_cons(rt, d));
      } else {
        return nullptr;
      }
    } else if ((w & int64_t{4290772992LL}) == (al_truthy(load_p) ? int64_t{2839543808LL} : int64_t{2835349504LL})) {
      const auto imm7 = (al_shr(w, int64_t{15}) & int64_t{127});
      const auto d = al_fx_add(boff, al_fx_mul(int64_t{8}, al_if((imm7 >= int64_t{64}), [&]() { return al_fx_sub(imm7, int64_t{128}); }, [&]() { return imm7; })));
      const auto a1 = al_if(((!al_truthy(load_p)) || (rt2 < int64_t{31})), [&]() { return al_list(al_cons(rt2, al_fx_add(d, int64_t{8}))); }, [&]() { return nullptr; });
      if ((!al_truthy(load_p)) || (rt < int64_t{31})) {
        return al_cons(al_cons(rt, d), a1);
      } else {
        return a1;
      }
    } else {
      return nullptr;
    }
  }
}

/// Insert integer `x` into ascending deduplicated list `xs`.
[[nodiscard]] AlVal xa_dwl_slot_add(auto xs, auto x, auto acc) {
  if (al_is_null(xs)) {
    return xa_dwc_rev_onto(acc, al_list(x));
  } else if (al_head(xs) == x) {
    return xa_dwc_rev_onto(acc, xs);
  } else if (al_head(xs) > x) {
    return xa_dwc_rev_onto(acc, al_cons(x, xs));
  } else {
    return xa_dwl_slot_add(al_tail(xs), x, al_cons(al_head(xs), acc));
  }
}

/// Remove any slot in `xs` overlapping `[lo, hi)`.
[[nodiscard]] AlVal xa_dwl_slot_kill_rng(auto xs, auto lo, auto hi, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if ((al_head(xs) < hi) && (al_fx_add(al_head(xs), int64_t{8}) > lo)) {
    return xa_dwl_slot_kill_rng(al_tail(xs), lo, hi, acc);
  } else {
    return xa_dwl_slot_kill_rng(al_tail(xs), lo, hi, al_cons(al_head(xs), acc));
  }
}

/// Remove any slot in `xs` that instruction `[i, end)` / `w` may overwrite.
[[nodiscard]] AlVal xa_dwl_slot_kill_inst(auto xs, auto s, auto i, auto end, auto w, auto x16o, auto x17o, auto a64, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto sl = al_head(xs);
    const auto hit = al_if(al_truthy(a64), [&]() { return xa_dwl_a64_fp_store_p(w, sl, x16o, x17o, nullptr); }, [&]() { return xa_dwl_x64_fp_store_p(s, i, end, sl, nullptr); });
    return xa_dwl_slot_kill_inst(
      al_tail(xs),
      s,
      i,
      end,
      w,
      x16o,
      x17o,
      a64,
      al_if(al_truthy(hit), [&]() { return acc; }, [&]() { return al_cons(sl, acc); })
    );
  }
}

/// Intersect two ascending integer lists `a` and `b`.
[[nodiscard]] AlVal xa_dwl_slots_inter(auto a, auto b, auto acc) {
  if (al_is_null(a) || al_is_null(b)) {
    return al_reverse(acc);
  } else if (al_head(a) == al_head(b)) {
    return xa_dwl_slots_inter(al_tail(a), al_tail(b), al_cons(al_head(a), acc));
  } else if (al_head(a) < al_head(b)) {
    return xa_dwl_slots_inter(al_tail(a), b, acc);
  } else {
    return xa_dwl_slots_inter(a, al_tail(b), acc);
  }
}

/// True when integer `x` occurs in ascending list `xs`.
[[nodiscard]] AlVal xa_dwl_slot_has_p(auto xs, auto x) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_head(xs) == x) {
    return true;
  } else if (al_head(xs) > x) {
    return nullptr;
  } else {
    return xa_dwl_slot_has_p(al_tail(xs), x);
  }
}

/// Build initial multi-block parameter list for `n` parameters (`(reg-mask . mem-slots)` per param),
/// dropping any parameter marked mutated by `setq` in `mut-mask`.
[[nodiscard]] AlVal xa_dwl_df_init_ps(auto k, auto n, auto acc, auto a64, auto mut_mask) {
  if (k >= n) {
    return al_reverse(acc);
  } else {
    const auto mut_p = ((k < int64_t{30}) && (!((mut_mask & xa_dwl_bit(k)) == int64_t{0})));
    const auto r = [&]() -> AlVal {
      if (al_truthy(mut_p)) {
        return int64_t{-1};
      } else if (al_truthy(a64)) {
        if (k < int64_t{8}) {
          return k;
        } else {
          return int64_t{-1};
        }
      } else if (k < int64_t{6}) {
        return al_nth(k, al_list(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}));
      } else {
        return int64_t{-1};
      }
    }();
    return xa_dwl_df_init_ps(
      al_fx_add(k, int64_t{1}),
      n,
      al_cons(al_cons(al_if((r < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_dwl_bit(r); }), nullptr), acc),
      a64,
      mut_mask
    );
  }
}

/// Initial dataflow state `#(fp-ok x16o x17o params)` at function entry.
[[nodiscard]] AlVal xa_dwl_df_init(auto n, auto a64, auto mut_mask) {
  return std::vector<AlVal>{
    nullptr,
    nullptr,
    nullptr,
    xa_dwl_df_init_ps(int64_t{0}, n, nullptr, a64, mut_mask),
  };
}

/// Drop entry-value homes for every parameter `k` not proven loop-invariant in `inv-mask`.
[[nodiscard]] AlVal xa_dwl_ps_kill_varying(auto ps, auto k, auto inv_mask, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto keep = ((k < int64_t{30}) && (!((inv_mask & xa_dwl_bit(k)) == int64_t{0})));
    return xa_dwl_ps_kill_varying(
      al_tail(ps),
      al_fx_add(k, int64_t{1}),
      inv_mask,
      al_cons(al_if(al_truthy(keep), [&]() { return al_head(ps); }, [&]() { return al_cons(int64_t{0}, nullptr); }), acc)
    );
  }
}

/// Clear non-invariant parameter homes on dataflow state `st` when crossing a backward branch edge.
[[nodiscard]] AlVal xa_dwl_st_kill_varying(auto st, auto inv_mask) {
  if (al_is_null(st)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      xa_dwl_ps_kill_varying(al_at_c<3>(st), int64_t{0}, inv_mask, nullptr),
    };
  }
}

/// Meet two parameter lists component-wise (intersection of reg-masks and, when `fp`, mem-slots).
[[nodiscard]] AlVal xa_dwl_ps_meet(auto a, auto b, auto fp, auto acc) {
  if (al_is_null(a) || al_is_null(b)) {
    return al_reverse(acc);
  } else {
    const auto p1 = al_head(a);
    const auto p2 = al_head(b);
    return xa_dwl_ps_meet(
      al_tail(a),
      al_tail(b),
      fp,
      al_cons(al_cons((al_head(p1) & al_head(p2)), al_if(al_truthy(fp), [&]() { return xa_dwl_slots_inter(al_tail(p1), al_tail(p2), nullptr); }, [&]() { return nullptr; })), acc)
    );
  }
}

/// Meet two dataflow states `a` and `b` (nil is top / unreached).
[[nodiscard]] AlVal xa_dwl_st_meet(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else {
    const auto fp = al_and(al_at_c<0>(a), [&]() -> AlVal { return al_at_c<0>(b); });
    return std::vector<AlVal>{
      fp,
      al_if((al_truthy(fp) && al_equal(al_at_c<1>(a), al_at_c<1>(b))), [&]() { return al_at_c<1>(a); }, [&]() { return nullptr; }),
      al_if((al_truthy(fp) && al_equal(al_at_c<2>(a), al_at_c<2>(b))), [&]() { return al_at_c<2>(a); }, [&]() { return nullptr; }),
      xa_dwl_ps_meet(al_at_c<3>(a), al_at_c<3>(b), fp, nullptr),
    };
  }
}

/// Apply spill pairs `spills` (`(reg . fp-off)`) to one parameter `(mask . slots)`.
[[nodiscard]] AlVal xa_dwl_apply_spills(auto mask, auto slots, auto spills) {
  if (al_is_null(spills)) {
    return slots;
  } else {
    const auto sp = al_head(spills);
    const auto r = al_head(sp);
    const auto d = al_tail(sp);
    const auto s1 = xa_dwl_slot_kill_rng(slots, d, al_fx_add(d, int64_t{8}), nullptr);
    const auto s2 = al_if(((r >= int64_t{0}) && (r < int64_t{31}) && (!((mask & xa_dwl_bit(r)) == int64_t{0}))), [&]() { return xa_dwl_slot_add(s1, d, nullptr); }, [&]() { return s1; });
    return xa_dwl_apply_spills(mask, s2, al_tail(spills));
  }
}

/// Apply reload pairs `loads` (`(dst . fp-off)`) to one parameter `(mask . slots)`, returning updated `mask`.
[[nodiscard]] AlVal xa_dwl_apply_loads(auto mask, auto slots, auto loads, auto a64) {
  if (al_is_null(loads)) {
    return mask;
  } else {
    const auto ld = al_head(loads);
    const auto r = al_head(ld);
    const auto d = al_tail(ld);
    const auto m1 = (mask & xa_dwl_not(xa_dwl_bit(r), a64));
    const auto m2 = al_if(al_truthy(xa_dwl_slot_has_p(slots, d)), [&]() { return (m1 | xa_dwl_bit(r)); }, [&]() { return m1; });
    return xa_dwl_apply_loads(m2, slots, al_tail(loads), a64);
  }
}

/// Transfer one parameter `(mask . slots)` through a single instruction's decoded effects.
[[nodiscard]] AlVal xa_dwl_step_one_p(auto p, auto eff, auto fp_ok, auto clear_mem, auto spills, auto loads, auto s, auto i, auto end, auto w, auto x16o, auto x17o, auto a64) {
  const auto m0 = al_head(p);
  const auto s0 = al_if((al_truthy(clear_mem) || (!al_truthy(fp_ok))), [&]() { return nullptr; }, [&]() { return al_tail(p); });
  const auto k = al_head(eff);
  if (k == int64_t{4}) {
    return al_cons(int64_t{0}, nullptr);
  } else {
    const auto s1 = [&]() -> AlVal {
      if (!al_truthy(fp_ok)) {
        return nullptr;
      } else if (!al_is_null(spills)) {
        return xa_dwl_apply_spills(m0, s0, spills);
      } else if (al_is_null(s0)) {
        return nullptr;
      } else {
        return xa_dwl_slot_kill_inst(s0, s, i, end, w, x16o, x17o, a64, nullptr);
      }
    }();
    const auto m1 = [&]() -> AlVal {
      if (!al_is_null(loads)) {
        return xa_dwl_apply_loads(m0, s0, loads, a64);
      } else if (k == int64_t{1}) {
        return (m0 & xa_dwl_not(al_head(al_tail(eff)), a64));
      } else if (k == int64_t{2}) {
        const auto dstb = xa_dwl_bit(al_head(al_tail(eff)));
        if ((m0 & xa_dwl_bit(al_nth(int64_t{2}, eff))) == int64_t{0}) {
          return (m0 & xa_dwl_not(dstb, a64));
        } else {
          return ((m0 & xa_dwl_not(dstb, a64)) | dstb);
        }
      } else if (k == int64_t{3}) {
        return (m0 & xa_dwl_not(
          al_if(al_truthy(a64), [&]() { return xa_dwl_call_mask_a64(); }, [&]() { return xa_dwl_call_mask(); }),
          a64
        ));
      } else {
        return m0;
      }
    }();
    return al_cons(m1, s1);
  }
}

/// Transfer all parameters in `ps` through one instruction.
[[nodiscard]] AlVal xa_dwl_step_ps(auto ps, auto eff, auto fp_ok, auto clear_mem, auto spills, auto loads, auto s, auto i, auto end, auto w, auto x16o, auto x17o, auto a64, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_dwl_step_ps(
      al_tail(ps),
      eff,
      fp_ok,
      clear_mem,
      spills,
      loads,
      s,
      i,
      end,
      w,
      x16o,
      x17o,
      a64,
      al_cons(xa_dwl_step_one_p(
        al_head(ps),
        eff,
        fp_ok,
        clear_mem,
        spills,
        loads,
        s,
        i,
        end,
        w,
        x16o,
        x17o,
        a64
      ), acc)
    );
  }
}

/// Transfer full dataflow state `st` across instruction `[rel, nxt)` (`pk`): returns `(post-st . call-p)`.
[[nodiscard]] AlVal xa_dwl_step_inst(auto st, auto s, auto off, auto rel, auto nxt, auto pk, auto a64) {
  const auto i = al_fx_add(off, rel);
  const auto end = al_fx_add(off, nxt);
  const auto w = al_if(al_truthy(a64), [&]() { return xa_dwa_word(s, i); }, [&]() { return int64_t{0}; });
  const auto eff = al_if(al_truthy(a64), [&]() { return xa_dwl_effect_a64(w); }, [&]() { return xa_dwl_effect(s, i, end); });
  const auto kind = xa_dwc_pk_kind(pk);
  const auto fp0 = al_at_c<0>(st);
  const auto x16o = al_at_c<1>(st);
  const auto x17o = al_at_c<2>(st);
  const auto setup_p = (kind == int64_t{5});
  const auto td_p = al_and((!al_truthy(setup_p)), [&]() -> AlVal { return xa_dwl_frame_teardown_p(pk, a64); });
  const auto fp1 = [&]() -> AlVal {
    if (al_truthy(setup_p)) {
      return true;
    } else if (al_truthy(td_p)) {
      return nullptr;
    } else {
      return fp0;
    }
  }();
  const auto clear_mem = al_or(
    setup_p,
    [&]() -> AlVal {
      return al_or(td_p, [&]() -> AlVal { return (!al_truthy(fp1)); });
    }
  );
  const auto spills = [&]() -> AlVal {
    if (al_truthy(fp0) && (!al_truthy(clear_mem))) {
      if (al_truthy(a64)) {
        return xa_dwl_a64_fp_mem_ops(w, x16o, x17o, nullptr);
      } else {
        const auto mv = xa_dwl_x64_fp_mov(s, i, end, int64_t{137});
        if (al_is_null(mv)) {
          return nullptr;
        } else {
          return al_list(mv);
        }
      }
    } else {
      return nullptr;
    }
  }();
  const auto loads = [&]() -> AlVal {
    if (al_truthy(fp0) && (!al_truthy(clear_mem))) {
      if (al_truthy(a64)) {
        return xa_dwl_a64_fp_mem_ops(w, x16o, x17o, true);
      } else {
        const auto mv = xa_dwl_x64_fp_mov(s, i, end, int64_t{139});
        if (al_is_null(mv)) {
          return nullptr;
        } else {
          return al_list(mv);
        }
      }
    } else {
      return nullptr;
    }
  }();
  const auto ps1 = xa_dwl_step_ps(
    al_at_c<3>(st),
    eff,
    fp1,
    clear_mem,
    spills,
    loads,
    s,
    i,
    end,
    w,
    x16o,
    x17o,
    a64,
    nullptr
  );
  const auto nx = al_if((al_truthy(a64) && al_truthy(fp1) && (!al_truthy(setup_p))), [&]() { return xa_dwl_a64_track_x1617(w, eff, x16o, x17o); }, [&]() { return al_cons(nullptr, nullptr); });
  return al_cons(std::vector<AlVal>{fp1, al_head(nx), al_tail(nx), ps1}, (al_head(eff) == int64_t{3}));
}

/// Propagate edge state `edge` into `in-map` at target `tg`: returns `(in-map1 . changed-p)`.
[[nodiscard]] AlVal xa_dwl_df_edge(auto in_map, auto tg, auto edge, auto changed) {
  const auto old = al_get(in_map, tg);
  const auto nv = xa_dwl_st_meet(old, edge);
  if (al_equal(old, nv)) {
    return al_cons(in_map, changed);
  } else {
    return al_cons(al_put(in_map, tg, nv), true);
  }
}

/// Propagate edge state `edge` from `rel` to every jump-table target in `tgs`, killing loop-varying parameters
/// on backward edges (`tg <= rel`): returns `(in-map1 . changed-p)`.
[[nodiscard]] AlVal xa_dwl_df_edges(auto in_map, auto tgs, auto edge, auto rel, auto inv_mask, auto changed) {
  if (al_is_null(tgs)) {
    return al_cons(in_map, changed);
  } else {
    const auto tg = al_head(tgs);
    const auto e1 = al_if((tg <= rel), [&]() { return xa_dwl_st_kill_varying(edge, inv_mask); }, [&]() { return edge; });
    const auto r = xa_dwl_df_edge(in_map, tg, e1, changed);
    return xa_dwl_df_edges(al_head(r), al_tail(tgs), edge, rel, inv_mask, al_tail(r));
  }
}

/// True when x86-64 instruction at `off + rel` of length `ln` is the 2-byte `pause` (`F3 90`) trap tail.
[[nodiscard]] AlVal xa_dwl_x64_pause_p(auto s, auto off, auto rel, auto ln, auto a64) {
  return ((!al_truthy(a64)) &&
    (ln == int64_t{2}) &&
    (al_at(s, al_fx_add(off, rel)) == int64_t{243}) &&
    (al_at(s, al_fx_add(off, al_fx_add(rel, int64_t{1}))) == int64_t{144}));
}

/// One forward dataflow sweep over ascending `decs`: returns `(in-map1 . changed-p)`.
/// Any backward edge (`tg <= rel`) kills entry-value homes for parameters not proven loop-invariant in `inv-mask`.
[[nodiscard]] AlVal xa_dwl_df_sweep(auto decs, auto s, auto off, auto fnlen, auto tgts, auto jt_rels, auto in_map, auto cur, auto prev_call, auto changed, auto inv_mask, auto a64) {
  if (al_is_null(decs)) {
    return al_cons(in_map, changed);
  } else {
    const auto d = al_head(decs);
    const auto rel = al_head(d);
    const auto pk = al_tail(d);
    const auto ln = xa_dwc_pk_len(pk);
    const auto nxt = al_fx_add(rel, ln);
    const auto tgt_p = al_has(tgts, rel);
    const auto st = xa_dwl_st_meet(cur, al_get(in_map, rel));
    if (al_is_null(st)) {
      return xa_dwl_df_sweep(
        al_tail(decs),
        s,
        off,
        fnlen,
        tgts,
        jt_rels,
        in_map,
        nullptr,
        nullptr,
        changed,
        inv_mask,
        a64
      );
    } else {
      const auto r0 = al_if(al_truthy(tgt_p), [&]() { return xa_dwl_df_edge(in_map, rel, st, changed); }, [&]() { return al_cons(in_map, changed); });
      const auto im0 = al_head(r0);
      const auto ch0 = al_tail(r0);
      const auto sr = xa_dwl_step_inst(st, s, off, rel, nxt, pk, a64);
      const auto post = al_head(sr);
      const auto kind = xa_dwc_pk_kind(pk);
      const auto trap_pause = al_and(
        prev_call,
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(tgt_p)),
            [&]() -> AlVal {
              return xa_dwl_x64_pause_p(s, off, rel, ln, a64);
            }
          );
        }
      );
      const auto tg = al_if(((kind == int64_t{9}) || (kind == int64_t{10})), [&]() { return xa_dwc_ev_target(d, fnlen, a64); }, [&]() { return int64_t{-1}; });
      const auto r1 = [&]() -> AlVal {
        if (tg >= int64_t{0}) {
          return xa_dwl_df_edge(
            im0,
            tg,
            al_if((tg <= rel), [&]() { return xa_dwl_st_kill_varying(post, inv_mask); }, [&]() { return post; }),
            ch0
          );
        } else if (kind == int64_t{11}) {
          return xa_dwl_df_edges(im0, jt_rels, post, rel, inv_mask, ch0);
        } else {
          return al_cons(im0, ch0);
        }
      }();
      const auto cur2 = [&]() -> AlVal {
        if (al_truthy(trap_pause) ||
          (kind == int64_t{8}) ||
          (kind == int64_t{9}) ||
          (kind == int64_t{11}) ||
          (kind == int64_t{12})) {
          return nullptr;
        } else {
          return post;
        }
      }();
      return xa_dwl_df_sweep(
        al_tail(decs),
        s,
        off,
        fnlen,
        tgts,
        jt_rels,
        al_head(r1),
        cur2,
        (kind == int64_t{18}),
        al_tail(r1),
        inv_mask,
        a64
      );
    }
  }
}

/// Iterate `xa-dwl-df-sweep` until fixed point (at most `left` passes); returns converged `in-map` or nil.
[[nodiscard]] AlVal xa_dwl_df_fix(auto decs, auto s, auto off, auto fnlen, auto tgts, auto jt_rels, auto in_map, auto left, auto inv_mask, auto a64) {
  const auto r = xa_dwl_df_sweep(
    decs,
    s,
    off,
    fnlen,
    tgts,
    jt_rels,
    in_map,
    nullptr,
    nullptr,
    nullptr,
    inv_mask,
    a64
  );
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (left <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_dwl_df_fix(
      decs,
      s,
      off,
      fnlen,
      tgts,
      jt_rels,
      al_head(r),
      al_fx_sub(left, int64_t{1}),
      inv_mask,
      a64
    );
  }
}

/// Lowest register of a non-zero mask.
[[nodiscard]] AlVal xa_dwl_low(auto mask, auto r) {
  if ((mask & xa_dwl_bit(r)) == int64_t{0}) {
    return xa_dwl_low(mask, al_fx_add(r, int64_t{1}));
  } else {
    return r;
  }
}

/// Complement of `x` within the target's general-purpose register bits (16 on x86-64, 31 on AArch64).
[[nodiscard]] AlVal xa_dwl_not(auto x, auto a64) {
  const auto all = (al_truthy(a64) ? int64_t{2147483647} : int64_t{65535});
  return ((x ^ all) & all);
}

/// Bitmask of preferred callee-saved GPRs for parameter home selection (`rbx/r14/r15` on x64; `x19..x25` on AArch64).
[[nodiscard]] AlVal xa_dwl_cs_pref_mask(auto a64) {
  if (al_truthy(a64)) {
    return int64_t{66584576};
  } else {
    return int64_t{49160};
  }
}

/// True when `home` (integer GPR or `(mem . fp-off)`) is still valid in parameter state `p` (`(mask . slots)`).
[[nodiscard]] AlVal xa_dwl_home_valid_p(auto home, auto p) {
  if (al_is_null(home)) {
    return nullptr;
  } else if (al_is_int(home)) {
    return (!((al_head(p) & xa_dwl_bit(home)) == int64_t{0}));
  } else if (al_is_pair(home) && al_eq(al_head(home), al_sym("mem"))) {
    return xa_dwl_slot_has_p(al_tail(p), al_tail(home));
  } else {
    return nullptr;
  }
}

/// Choose the best home for parameter state `p`: keep `cur-home` if still valid, else prefer callee-saved GPR,
/// else lowest GPR, else first frame slot, else nil.
[[nodiscard]] AlVal xa_dwl_pick_home(auto cur_home, auto p, auto a64) {
  if (al_truthy(xa_dwl_home_valid_p(cur_home, p))) {
    return cur_home;
  } else {
    const auto m = al_head(p);
    const auto csm = (m & xa_dwl_cs_pref_mask(a64));
    if (!(csm == int64_t{0})) {
      return xa_dwl_low(csm, int64_t{0});
    } else if (!(m == int64_t{0})) {
      return xa_dwl_low(m, int64_t{0});
    } else if (al_is_pair(al_tail(p))) {
      return al_cons(al_sym("mem"), al_head(al_tail(p)));
    } else {
      return nullptr;
    }
  }
}

/// Update per-parameter range accumulators `#(home start end ranges)` for instruction `[rel, nxt)` with state `ps`.
/// Splits contiguous ranges at branch targets (`tgt-p`) so no single `.debug_loc` entry straddles an incoming branch.
[[nodiscard]] AlVal xa_dwl_emit_step(auto accs, auto ps, auto rel, auto nxt, auto tgt_p, auto a64, auto out) {
  if (al_is_null(accs)) {
    return al_reverse(out);
  } else {
    const auto a = al_head(accs);
    const auto ch = al_at_c<0>(a);
    const auto cs = al_at_c<1>(a);
    const auto ce = al_at_c<2>(a);
    const auto rs = al_at_c<3>(a);
    const auto nh = al_if(al_is_null(ps), [&]() { return nullptr; }, [&]() { return xa_dwl_pick_home(ch, al_head(ps), a64); });
    const auto na = [&]() -> AlVal {
      if ((!al_is_null(nh)) && al_equal(nh, ch) && (ce == rel) && (!al_truthy(tgt_p))) {
        return std::vector<AlVal>{ch, cs, nxt, rs};
      } else {
        const auto rs1 = al_if(((!al_is_null(ch)) && (cs < ce)), [&]() { return al_cons(al_list(cs, ce, ch), rs); }, [&]() { return rs; });
        if (al_is_null(nh)) {
          return std::vector<AlVal>{nullptr, int64_t{0}, int64_t{0}, rs1};
        } else {
          return std::vector<AlVal>{nh, rel, nxt, rs1};
        }
      }
    }();
    return xa_dwl_emit_step(
      al_tail(accs),
      al_if(al_is_null(ps), [&]() { return nullptr; }, [&]() { return al_tail(ps); }),
      rel,
      nxt,
      tgt_p,
      a64,
      al_cons(na, out)
    );
  }
}

/// Build initial empty range accumulators for `n` parameters.
[[nodiscard]] AlVal xa_dwl_emit_init(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_dwl_emit_init(
      al_fx_sub(n, int64_t{1}),
      al_cons(std::vector<AlVal>{nullptr, int64_t{0}, int64_t{0}, nullptr}, acc)
    );
  }
}

/// Finalize per-parameter range accumulators into ascending `(begin end home)` lists.
[[nodiscard]] AlVal xa_dwl_emit_finish(auto accs, auto out) {
  if (al_is_null(accs)) {
    return al_reverse(out);
  } else {
    const auto a = al_head(accs);
    const auto rs = al_if(((!al_is_null(al_at_c<0>(a))) && (al_at_c<1>(a) < al_at_c<2>(a))), [&]() { return al_cons(al_list(al_at_c<1>(a), al_at_c<2>(a), al_at_c<0>(a)), al_at_c<3>(a)); }, [&]() { return al_at_c<3>(a); });
    return xa_dwl_emit_finish(al_tail(accs), al_cons(al_reverse(rs), out));
  }
}

/// Single linear emission pass over `decs` using converged `in-map`, returning per-parameter range lists.
[[nodiscard]] AlVal xa_dwl_emit_sweep(auto decs, auto s, auto off, auto tgts, auto in_map, auto cur, auto prev_call, auto accs, auto a64) {
  if (al_is_null(decs)) {
    return xa_dwl_emit_finish(accs, nullptr);
  } else {
    const auto d = al_head(decs);
    const auto rel = al_head(d);
    const auto pk = al_tail(d);
    const auto ln = xa_dwc_pk_len(pk);
    const auto nxt = al_fx_add(rel, ln);
    const auto tgt_p = al_has(tgts, rel);
    const auto st = xa_dwl_st_meet(cur, al_get(in_map, rel));
    if (al_is_null(st)) {
      return xa_dwl_emit_sweep(
        al_tail(decs),
        s,
        off,
        tgts,
        in_map,
        nullptr,
        nullptr,
        xa_dwl_emit_step(accs, nullptr, rel, nxt, tgt_p, a64, nullptr),
        a64
      );
    } else {
      const auto sr = xa_dwl_step_inst(st, s, off, rel, nxt, pk, a64);
      const auto eff_st = al_if(al_truthy(al_tail(sr)), [&]() { return al_head(sr); }, [&]() { return st; });
      const auto accs1 = xa_dwl_emit_step(accs, al_at_c<3>(eff_st), rel, nxt, tgt_p, a64, nullptr);
      const auto kind = xa_dwc_pk_kind(pk);
      const auto trap_pause = al_and(
        prev_call,
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(tgt_p)),
            [&]() -> AlVal {
              return xa_dwl_x64_pause_p(s, off, rel, ln, a64);
            }
          );
        }
      );
      const auto cur2 = [&]() -> AlVal {
        if (al_truthy(trap_pause) ||
          (kind == int64_t{8}) ||
          (kind == int64_t{9}) ||
          (kind == int64_t{11}) ||
          (kind == int64_t{12})) {
          return nullptr;
        } else {
          return al_head(sr);
        }
      }();
      return xa_dwl_emit_sweep(
        al_tail(decs),
        s,
        off,
        tgts,
        in_map,
        cur2,
        (kind == int64_t{18}),
        accs1,
        a64
      );
    }
  }
}

/// Collect function-relative jump-table target offsets from sorted absolute `jts` within `[flo, fhi)`.
[[nodiscard]] AlVal xa_dwl_jt_rel_list(auto jts, auto flo, auto fhi, auto acc) {
  if (al_is_null(jts) || (al_head(jts) >= fhi)) {
    return al_reverse(acc);
  } else if (al_head(jts) < flo) {
    return xa_dwl_jt_rel_list(al_tail(jts), flo, fhi, acc);
  } else {
    return xa_dwl_jt_rel_list(al_tail(jts), flo, fhi, al_cons(al_fx_sub(al_head(jts), flo), acc));
  }
}

/// Count occurrences of each internal branch target offset in `xs`.
[[nodiscard]] AlVal xa_dwl_target_counts(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto k = al_head(xs);
    const auto c = al_get(m, k);
    return xa_dwl_target_counts(
      al_tail(xs),
      al_put(m, k, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }))
    );
  }
}

/// Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`,
/// killing non-invariant parameters on backward edges (`inv-mask`) and `setq`-mutated parameters at entry (`mut-mask`).
[[nodiscard]] AlVal xa_dwl_fn_locs_jt_inv(auto s, auto off, auto fnlen, auto n, auto a64, auto jt_rels, auto inv_mask, auto mut_mask) {
  if ((n <= int64_t{0}) || (fnlen <= int64_t{0})) {
    return nullptr;
  } else {
    const auto dec = xa_dwl_decode_all(s, off, al_fx_add(off, fnlen), off, nullptr, a64);
    if (!al_truthy(al_head(dec))) {
      return nullptr;
    } else {
      const auto decs = al_tail(dec);
      const auto tlist0 = xa_dwc_fn_targets(decs, fnlen, nullptr, a64);
      const auto tlist = xa_dwc_dedup(xa_dwc_isort(al_append(tlist0, jt_rels)), int64_t{-1}, nullptr);
      if (!(al_truthy(xa_dwc_fn_check_targets(s, off, al_fx_add(off, fnlen), off, tlist, a64)))) {
        return nullptr;
      } else {
        const auto tgts = xa_dwl_target_counts(tlist, AlMap{});
        const auto im0 = al_put(AlMap{}, int64_t{0}, xa_dwl_df_init(n, a64, mut_mask));
        const auto im = xa_dwl_df_fix(decs, s, off, fnlen, tgts, jt_rels, im0, int64_t{12}, inv_mask, a64);
        if (al_is_null(im)) {
          return nullptr;
        } else {
          return xa_dwl_emit_sweep(
            decs,
            s,
            off,
            tgts,
            im,
            nullptr,
            nullptr,
            xa_dwl_emit_init(n, nullptr),
            a64
          );
        }
      }
    }
  }
}

/// Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`
/// (fails closed on backward edges when loop invariance is unknown).
[[nodiscard]] AlVal xa_dwl_fn_locs_jt(auto s, auto off, auto fnlen, auto n, auto a64, auto jt_rels) {
  return xa_dwl_fn_locs_jt_inv(s, off, fnlen, n, a64, jt_rels, int64_t{0}, int64_t{0});
}

/// Per-parameter ascending `(begin end home)` ranges (offsets in the function) of `n` parameters of the
/// function `[off, off+fnlen)` of `s`, or nil when its code does not decode.
[[nodiscard]] AlVal xa_dwl_fn_locs(auto s, auto off, auto fnlen, auto n, auto a64) {
  return xa_dwl_fn_locs_jt(s, off, fnlen, n, a64, nullptr);
}

/// DWARF register number of hardware register `r`: on AArch64 x0..x30 map directly to 0..30; on x86-64
/// rax 0, rdx 1, rcx 2, rbx 3, rsi 4, rdi 5, rbp 6, rsp 7, r8-r15.
[[nodiscard]] AlVal xa_dwl_dwreg(auto r, auto a64) {
  if (al_truthy(a64)) {
    return r;
  } else if (r >= int64_t{8}) {
    return r;
  } else {
    return al_nth(r, al_list(
      int64_t{0},
      int64_t{2},
      int64_t{1},
      int64_t{3},
      int64_t{7},
      int64_t{6},
      int64_t{4},
      int64_t{5}
    ));
  }
}

/// True when DWARF type key `ty` names a tagged heap struct/ADT pointer (`struct:*` or `data:*`).
[[nodiscard]] AlVal xa_dwl_ptr_type_p(auto ty) {
  return al_and(
    al_is_str(ty),
    [&]() -> AlVal {
      return al_or(xa_dw_prefix_p(ty, "struct:"), [&]() -> AlVal { return xa_dw_prefix_p(ty, "data:"); });
    }
  );
}

/// Location expression of a value in register `r`: the tagged word, shown untagged (`word >> 3`) when it is a fixnum
/// (low three bits clear), as a computed value.
[[nodiscard]] AlVal xa_dwl_expr(auto r, auto a64) {
  return xa_dwc_bytes(
    al_reverse(al_list(
      al_fx_add(int64_t{112}, xa_dwl_dwreg(r, a64)),
      int64_t{0},
      int64_t{18},
      int64_t{55},
      int64_t{26},
      int64_t{40},
      int64_t{2},
      int64_t{0},
      int64_t{51},
      int64_t{38},
      int64_t{159}
    ))
  );
}

/// Location expression of a tagged heap pointer in register `r`: clears the 3-bit low heap tag (`word & ~7`)
/// before `DW_OP_stack_value` so `DW_TAG_pointer_type` dereferences (`p *p`) read the real heap object.
[[nodiscard]] AlVal xa_dwl_expr_ptr(auto r, auto a64) {
  return xa_dwc_bytes(
    al_reverse(al_list(
      al_fx_add(int64_t{112}, xa_dwl_dwreg(r, a64)),
      int64_t{0},
      int64_t{55},
      int64_t{32},
      int64_t{26},
      int64_t{159}
    ))
  );
}

/// Location expression for a parameter home (`r` GPR integer or `(mem . fp-off)` frame-pointer slot).
[[nodiscard]] AlVal xa_dwl_home_expr(auto home, auto a64, auto ptr_p) {
  if (al_is_pair(home) && al_eq(al_head(home), al_sym("mem"))) {
    const auto base = al_cat(xa_dw_u8((al_truthy(a64) ? int64_t{141} : int64_t{118})), xa_dw_sleb(al_tail(home)));
    if (al_truthy(ptr_p)) {
      return al_cat(base, xa_dwc_bytes(al_reverse(al_list(int64_t{6}, int64_t{55}, int64_t{32}, int64_t{26}, int64_t{159}))));
    } else {
      return al_cat(base, xa_dwc_bytes(
        al_reverse(al_list(
          int64_t{6},
          int64_t{18},
          int64_t{55},
          int64_t{26},
          int64_t{40},
          int64_t{2},
          int64_t{0},
          int64_t{51},
          int64_t{38},
          int64_t{159}
        ))
      ));
    }
  } else if (al_truthy(ptr_p)) {
    return xa_dwl_expr_ptr(home, a64);
  } else {
    return xa_dwl_expr(home, a64);
  }
}

/// Location-list bytes of ranges `rs` in a function at address `base`, terminated by the end-of-list entry.
[[nodiscard]] AlVal xa_dwl_loclist(auto rs, auto base, auto acc, auto a64, auto ptr_p) {
  if (al_is_null(rs)) {
    return xa_dw_join(al_reverse(al_cons(xa_dw_join(al_list(xa_dw_u64(int64_t{0}), xa_dw_u64(int64_t{0}))), acc)));
  } else {
    const auto r = al_head(rs);
    const auto e = xa_dwl_home_expr(al_nth(int64_t{2}, r), a64, ptr_p);
    return xa_dwl_loclist(
      al_tail(rs),
      base,
      al_cons(xa_dw_join(
        al_list(
          xa_dw_u64(al_fx_add(base, al_nth(int64_t{0}, r))),
          xa_dw_u64(al_fx_add(base, al_nth(int64_t{1}, r))),
          xa_dw_u16(al_len(e)),
          e
        )
      ), acc),
      a64,
      ptr_p
    );
  }
}

/// Parameter entries `(name . loclist-offset-or-nil)` of one function, appending its lists to `loc` (reversed byte
/// strings, `pos` bytes so far); returns `(entries pos . loc)`.
[[nodiscard]] AlVal xa_dwl_fn_params(auto names, auto ranges, auto base, auto pos, auto loc, auto acc, auto a64) {
  if (al_is_null(names)) {
    return al_cons(al_reverse(acc), al_cons(pos, loc));
  } else {
    const auto rs = al_if(al_is_pair(ranges), [&]() { return al_head(ranges); }, [&]() { return nullptr; });
    if (al_is_null(rs)) {
      return xa_dwl_fn_params(
        al_tail(names),
        al_if(al_is_pair(ranges), [&]() { return al_tail(ranges); }, [&]() { return nullptr; }),
        base,
        pos,
        loc,
        al_cons(al_cons(al_head(names), nullptr), acc),
        a64
      );
    } else {
      const auto ll = xa_dwl_loclist(rs, base, nullptr, a64, nullptr);
      return xa_dwl_fn_params(
        al_tail(names),
        al_tail(ranges),
        base,
        al_fx_add(pos, al_len(ll)),
        al_cons(ll, loc),
        al_cons(al_cons(al_head(names), pos), acc),
        a64
      );
    }
  }
}

/// Parameter information of the user records `fs` over the image `img` (mapped at `vb`), the function table `funs`
/// and the type table `ftypes`: `(start->entries . debug-loc-bytes)`.
[[nodiscard]] AlVal xa_dwl_cu_params(auto fs, auto funs, auto ftypes, auto img, auto vb, auto m, auto pos, auto loc, auto a64) {
  if (al_is_null(fs)) {
    return al_cons(m, xa_dw_join(al_reverse(loc)));
  } else {
    const auto f = al_head(fs);
    const auto rec = [&]() -> AlVal {
      if (al_truthy(al_at_c<3>(f)) &&
        (al_at_c<6>(f) == int64_t{0}) &&
        (!(al_truthy(xa_dwl_f64_fn_p(al_at_c<2>(f), ftypes))))) {
        return xa_sb_get_val(al_at_c<2>(f), funs);
      } else {
        return nullptr;
      }
    }();
    const auto names = al_if(al_is_null(rec), [&]() { return nullptr; }, [&]() { return xa_dwl_params(rec); });
    if (al_is_null(names)) {
      return xa_dwl_cu_params(al_tail(fs), funs, ftypes, img, vb, m, pos, loc, a64);
    } else {
      const auto im = xa_dwl_fn_inv(al_at_c<2>(f), rec, names);
      const auto rngs = xa_dwl_fn_locs_jt_inv(
        img,
        al_fx_sub(al_at_c<0>(f), vb),
        al_fx_sub(al_at_c<1>(f), al_at_c<0>(f)),
        al_len(names),
        a64,
        nullptr,
        al_head(im),
        al_tail(im)
      );
      const auto r = xa_dwl_fn_params(names, rngs, al_at_c<0>(f), pos, loc, nullptr, a64);
      return xa_dwl_cu_params(
        al_tail(fs),
        funs,
        ftypes,
        img,
        vb,
        al_put(m, al_at_c<0>(f), al_head(r)),
        al_head(al_tail(r)),
        al_tail(al_tail(r)),
        a64
      );
    }
  }
}

/// DWARF 4 location expression bytes for local variable type `vty` (`"val"`, `"i64"`, `"f64"`, `"b1"`, or
/// `"struct:*"`/`"data:*"`) at resolved location `xloc` (`(gpr . r)`, `(xmm . r)`, `(fpr . r)`, or `(mem . fp-off)`).
[[nodiscard]] AlVal xa_dwl_local_expr(auto vty, auto xloc, auto a64) {
  const auto tag = al_head(xloc);
  const auto val = al_tail(xloc);
  const auto ptr_p = xa_dwl_ptr_type_p(vty);
  if (al_eq(tag, al_sym("gpr"))) {
    if (al_truthy(ptr_p)) {
      return xa_dwl_expr_ptr(val, a64);
    } else if (al_equal(vty, "val")) {
      return xa_dwl_expr(val, a64);
    } else {
      return xa_dw_u8(al_fx_add(int64_t{80}, xa_dwl_dwreg(val, a64)));
    }
  } else if (al_eq(tag, al_sym("xmm")) || al_eq(tag, al_sym("fpr"))) {
    const auto dwr = al_if(al_truthy(a64), [&]() { return al_fx_add(int64_t{64}, val); }, [&]() { return al_fx_add(int64_t{17}, val); });
    if (dwr < int64_t{32}) {
      return xa_dw_u8(al_fx_add(int64_t{80}, dwr));
    } else {
      return al_cat(xa_dw_u8(int64_t{144}), xa_dw_uleb(dwr));
    }
  } else if (al_eq(tag, al_sym("mem"))) {
    const auto fb = al_cat(xa_dw_u8(int64_t{145}), xa_dw_sleb(al_fx_sub(val, int64_t{16})));
    if (al_truthy(ptr_p)) {
      return al_cat(fb, xa_dwc_bytes(al_reverse(al_list(int64_t{6}, int64_t{55}, int64_t{32}, int64_t{26}, int64_t{159}))));
    } else if (al_equal(vty, "val")) {
      return al_cat(fb, xa_dwc_bytes(
        al_reverse(al_list(
          int64_t{6},
          int64_t{18},
          int64_t{55},
          int64_t{26},
          int64_t{40},
          int64_t{2},
          int64_t{0},
          int64_t{51},
          int64_t{38},
          int64_t{159}
        ))
      ));
    } else {
      return fb;
    }
  } else {
    return "";
  }
}

/// Sign-extend an 8-bit unsigned byte `b`.
[[nodiscard]] AlVal xa_dwl_s8(auto b) {
  if (b >= int64_t{128}) {
    return al_fx_sub(b, int64_t{256});
  } else {
    return b;
  }
}

/// Read a signed 32-bit little-endian integer at byte offset `i` of `s`.
[[nodiscard]] AlVal xa_dwl_s32(auto s, auto i) {
  const auto u = (al_at(s, i) | (al_shl(al_at(s, al_fx_add(i, int64_t{1})), int64_t{8}) | (al_shl(al_at(s, al_fx_add(i, int64_t{2})), int64_t{16}) | al_shl(al_at(s, al_fx_add(i, int64_t{3})), int64_t{24}))));
  if (u >= int64_t{2147483648LL}) {
    return al_fx_sub(u, int64_t{4294967296LL});
  } else {
    return u;
  }
}

/// Skip x86-64 legacy prefixes and optional REX byte: returns `#(op-idx rex has-f2f3)`.
[[nodiscard]] AlVal xa_dwl_x64_pfx(auto s, auto i, auto end, auto f2f3) {
  if (i >= end) {
    return std::vector<AlVal>{i, int64_t{0}, f2f3};
  } else {
    const auto b = al_at(s, i);
    if (al_truthy(xa_dwc_legacy_pfx_p(b))) {
      return xa_dwl_x64_pfx(
        s,
        al_fx_add(i, int64_t{1}),
        end,
        al_or(f2f3, [&]() -> AlVal { return ((b == int64_t{242}) || (b == int64_t{243})); })
      );
    } else if ((b >= int64_t{64}) && (b <= int64_t{79})) {
      return std::vector<AlVal>{al_fx_add(i, int64_t{1}), b, f2f3};
    } else {
      return std::vector<AlVal>{i, int64_t{0}, f2f3};
    }
  }
}

/// True when x86-64 instruction `[i, end)` of `s` may store to frame slot `[rbp + val, rbp + val + 8)`.
/// When `def-p` is nil (clobber check), unknown/VEX/indexed stores fail closed as t; when `def-p` is t
/// (defining-store check), only proven overlapping stores to `[rbp + disp]` return t.
[[nodiscard]] AlVal xa_dwl_x64_fp_store_p(auto s, auto i, auto end, auto val, auto def_p) {
  const auto pf = xa_dwl_x64_pfx(s, i, end, nullptr);
  const auto oi = al_at_c<0>(pf);
  const auto rex = al_at_c<1>(pf);
  const auto f2f3 = al_at_c<2>(pf);
  if (oi >= end) {
    return nullptr;
  } else {
    const auto op = al_at(s, oi);
    if ((op == int64_t{196}) || (op == int64_t{197})) {
      return (!al_truthy(def_p));
    } else if (op == int64_t{15}) {
      if (al_fx_add(oi, int64_t{2}) >= end) {
        return nullptr;
      } else {
        const auto op2 = al_at(s, al_fx_add(oi, int64_t{1}));
        const auto mi = al_fx_add(oi, int64_t{2});
        const auto m = al_at(s, mi);
        if ((op2 == int64_t{56}) || (op2 == int64_t{58})) {
          return (!al_truthy(def_p));
        } else {
          const auto is_w = ((op2 == int64_t{17}) ||
            (op2 == int64_t{19}) ||
            (op2 == int64_t{23}) ||
            (op2 == int64_t{41}) ||
            (op2 == int64_t{43}) ||
            (op2 == int64_t{126}) ||
            (op2 == int64_t{127}) ||
            (op2 == int64_t{214}) ||
            (op2 == int64_t{231}) ||
            (op2 == int64_t{171}) ||
            (op2 == int64_t{179}) ||
            (op2 == int64_t{187}) ||
            (op2 == int64_t{186}) ||
            (op2 == int64_t{164}) ||
            (op2 == int64_t{165}) ||
            (op2 == int64_t{172}) ||
            (op2 == int64_t{173}) ||
            (op2 == int64_t{176}) ||
            (op2 == int64_t{177}) ||
            (op2 == int64_t{192}) ||
            (op2 == int64_t{193}) ||
            (op2 == int64_t{199}) ||
            ((op2 >= int64_t{144}) && (op2 <= int64_t{159})));
          const auto sz = [&]() -> AlVal {
            if ((op2 == int64_t{41}) ||
              (op2 == int64_t{43}) ||
              (op2 == int64_t{127}) ||
              (op2 == int64_t{231}) ||
              ((op2 == int64_t{17}) && (!al_truthy(f2f3)))) {
              return int64_t{16};
            } else {
              return int64_t{8};
            }
          }();
          if (al_truthy(is_w)) {
            return xa_dwl_x64_rbp_hit_p(s, mi, end, m, rex, val, sz, def_p);
          } else {
            return nullptr;
          }
        }
      }
    } else {
      if (al_fx_add(oi, int64_t{1}) >= end) {
        return nullptr;
      } else {
        const auto mi = al_fx_add(oi, int64_t{1});
        const auto m = al_at(s, mi);
        const auto g = (al_shr(m, int64_t{3}) & int64_t{7});
        const auto is_w = (((op < int64_t{56}) && ((op & int64_t{7}) < int64_t{2})) ||
          ((op >= int64_t{128}) && (op <= int64_t{131}) && (!(g == int64_t{7}))) ||
          (op == int64_t{134}) ||
          (op == int64_t{135}) ||
          (op == int64_t{136}) ||
          (op == int64_t{137}) ||
          ((op == int64_t{143}) && (g == int64_t{0})) ||
          (op == int64_t{192}) ||
          (op == int64_t{193}) ||
          (op == int64_t{198}) ||
          (op == int64_t{199}) ||
          ((op >= int64_t{208}) && (op <= int64_t{211})) ||
          (((op == int64_t{246}) || (op == int64_t{247})) && ((g == int64_t{2}) || (g == int64_t{3}))) ||
          (((op == int64_t{254}) || (op == int64_t{255})) && (g < int64_t{2})));
        if (al_truthy(is_w)) {
          return xa_dwl_x64_rbp_hit_p(s, mi, end, m, rex, val, int64_t{8}, def_p);
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// True when ModRM `m` at `mi` targets `[rbp + disp]` overlapping `[rbp + val, rbp + val + 8)` with store width `sz`.
[[nodiscard]] AlVal xa_dwl_x64_rbp_hit_p(auto s, auto mi, auto end, auto m, auto rex, auto val, auto sz, auto def_p) {
  const auto md = al_shr(m, int64_t{6});
  const auto rm = (m & int64_t{7});
  if (!((rex & int64_t{1}) == int64_t{0})) {
    return nullptr;
  } else if (rm == int64_t{5}) {
    if ((md == int64_t{1}) && (al_fx_add(mi, int64_t{1}) < end)) {
      const auto d = xa_dwl_s8(al_at(s, al_fx_add(mi, int64_t{1})));
      return ((d < al_fx_add(val, int64_t{8})) && (al_fx_add(d, sz) > val));
    } else if ((md == int64_t{2}) && (al_fx_add(mi, int64_t{4}) < end)) {
      const auto d = xa_dwl_s32(s, al_fx_add(mi, int64_t{1}));
      return ((d < al_fx_add(val, int64_t{8})) && (al_fx_add(d, sz) > val));
    } else {
      return nullptr;
    }
  } else if ((rm == int64_t{4}) &&
    ((md == int64_t{1}) || (md == int64_t{2})) &&
    (al_fx_add(mi, int64_t{1}) < end)) {
    const auto sib = al_at(s, al_fx_add(mi, int64_t{1}));
    if (!((sib & int64_t{7}) == int64_t{5})) {
      return nullptr;
    } else if (!(((rex & int64_t{2}) == int64_t{0}) &&
      ((al_shr(sib, int64_t{3}) & int64_t{7}) == int64_t{4}))) {
      return (!al_truthy(def_p));
    } else if ((md == int64_t{1}) && (al_fx_add(mi, int64_t{2}) < end)) {
      const auto d = xa_dwl_s8(al_at(s, al_fx_add(mi, int64_t{2})));
      return ((d < al_fx_add(val, int64_t{8})) && (al_fx_add(d, sz) > val));
    } else if ((md == int64_t{2}) && (al_fx_add(mi, int64_t{5}) < end)) {
      const auto d = xa_dwl_s32(s, al_fx_add(mi, int64_t{2}));
      return ((d < al_fx_add(val, int64_t{8})) && (al_fx_add(d, sz) > val));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when 32-bit AArch64 instruction `w` may store to frame slot `[x29 + val, x29 + val + 8)`.
/// Tracks `x16`/`x17` relative to `x29` via `x16o`/`x17o`; fails closed as `(not def-p)` on untracked base or writeback.
[[nodiscard]] AlVal xa_dwl_a64_fp_store_p(auto w, auto val, auto x16o, auto x17o, auto def_p) {
  const auto op0 = (al_shr(w, int64_t{25}) & int64_t{15});
  if (!((op0 & int64_t{5}) == int64_t{4})) {
    return nullptr;
  } else {
    const auto rn = (al_shr(w, int64_t{5}) & int64_t{31});
    const auto v = (!((w & int64_t{67108864}) == int64_t{0}));
    const auto has_b = ((rn == int64_t{29}) || (rn == int64_t{16}) || (rn == int64_t{17}));
    const auto boff = [&]() -> AlVal {
      if (rn == int64_t{29}) {
        return int64_t{0};
      } else if (rn == int64_t{16}) {
        return x16o;
      } else if (rn == int64_t{17}) {
        return x17o;
      } else {
        return nullptr;
      }
    }();
    if (!al_truthy(has_b)) {
      return nullptr;
    } else if ((w & int64_t{973078528}) == int64_t{671088640}) {
      if (!((w & int64_t{4194304}) == int64_t{0})) {
        return nullptr;
      } else if (al_is_null(boff)) {
        return (!al_truthy(def_p));
      } else {
        const auto imm7 = (al_shr(w, int64_t{15}) & int64_t{127});
        const auto si7 = al_if((imm7 >= int64_t{64}), [&]() { return al_fx_sub(imm7, int64_t{128}); }, [&]() { return imm7; });
        const auto opc = (al_shr(w, int64_t{30}) & int64_t{3});
        const auto sc = [&]() -> AlVal {
          if (al_truthy(v)) {
            return al_shl(int64_t{4}, opc);
          } else if (opc == int64_t{2}) {
            return int64_t{8};
          } else {
            return int64_t{4};
          }
        }();
        const auto d = al_fx_add(boff, al_fx_mul(si7, sc));
        return ((d < al_fx_add(val, int64_t{8})) && (al_fx_add(d, al_fx_mul(int64_t{2}, sc)) > val));
      }
    } else if ((w & int64_t{989855744}) == int64_t{939524096}) {
      const auto opc = (al_shr(w, int64_t{22}) & int64_t{3});
      if (!((opc == int64_t{0}) || (al_truthy(v) && (opc == int64_t{2})))) {
        return nullptr;
      } else if (al_is_null(boff) || (!((w & int64_t{3072}) == int64_t{0}))) {
        return (!al_truthy(def_p));
      } else {
        const auto imm9 = (al_shr(w, int64_t{12}) & int64_t{511});
        const auto d = al_fx_add(boff, al_if((imm9 >= int64_t{256}), [&]() { return al_fx_sub(imm9, int64_t{512}); }, [&]() { return imm9; }));
        const auto sz = al_if((al_truthy(v) && (opc == int64_t{2})), [&]() { return int64_t{16}; }, [&]() { return al_shl(int64_t{1}, (al_shr(w, int64_t{30}) & int64_t{3})); });
        return ((d < al_fx_add(val, int64_t{8})) && (al_fx_add(d, sz) > val));
      }
    } else if ((w & int64_t{989855744}) == int64_t{956301312}) {
      const auto opc = (al_shr(w, int64_t{22}) & int64_t{3});
      if (!((opc == int64_t{0}) || (al_truthy(v) && (opc == int64_t{2})))) {
        return nullptr;
      } else if (al_is_null(boff)) {
        return (!al_truthy(def_p));
      } else {
        const auto imm12 = (al_shr(w, int64_t{10}) & int64_t{4095});
        const auto sz = al_if((al_truthy(v) && (opc == int64_t{2})), [&]() { return int64_t{16}; }, [&]() { return al_shl(int64_t{1}, (al_shr(w, int64_t{30}) & int64_t{3})); });
        const auto d = al_fx_add(boff, al_fx_mul(imm12, sz));
        return ((d < al_fx_add(val, int64_t{8})) && (al_fx_add(d, sz) > val));
      }
    } else {
      return nullptr;
    }
  }
}

/// Update tracked `(x16-off . x17-off)` offsets relative to `x29` after 32-bit AArch64 instruction `w` with `eff`.
[[nodiscard]] AlVal xa_dwl_a64_track_x1617(auto w, auto eff, auto x16o, auto x17o) {
  const auto k = al_head(eff);
  const auto wm = [&]() -> AlVal {
    if (k == int64_t{1}) {
      return al_head(al_tail(eff));
    } else if (k == int64_t{2}) {
      return xa_dwl_a64_bit(al_head(al_tail(eff)));
    } else {
      return int64_t{-1};
    }
  }();
  const auto n16 = al_if(((wm < int64_t{0}) || (!((wm & int64_t{65536}) == int64_t{0}))), [&]() { return nullptr; }, [&]() { return x16o; });
  const auto n17 = al_if(((wm < int64_t{0}) || (!((wm & int64_t{131072}) == int64_t{0}))), [&]() { return nullptr; }, [&]() { return x17o; });
  const auto hi9 = (w & int64_t{4286578688LL});
  const auto is_add = (hi9 == int64_t{2432696320LL});
  const auto is_sub = (hi9 == int64_t{3506438144LL});
  if (!(al_truthy(is_add) || al_truthy(is_sub))) {
    return al_cons(n16, n17);
  } else {
    const auto rd = (w & int64_t{31});
    const auto rn = (al_shr(w, int64_t{5}) & int64_t{31});
    if (!((rd == int64_t{16}) || (rd == int64_t{17}))) {
      return al_cons(n16, n17);
    } else {
      const auto base = [&]() -> AlVal {
        if (rn == int64_t{29}) {
          return int64_t{0};
        } else if (rn == int64_t{16}) {
          return x16o;
        } else if (rn == int64_t{17}) {
          return x17o;
        } else {
          return nullptr;
        }
      }();
      const auto imm12 = (al_shr(w, int64_t{10}) & int64_t{4095});
      const auto sh = (al_shr(w, int64_t{22}) & int64_t{1});
      const auto mag = al_if((sh == int64_t{1}), [&]() { return al_shl(imm12, int64_t{12}); }, [&]() { return imm12; });
      const auto nv = [&]() -> AlVal {
        if (al_is_null(base)) {
          return nullptr;
        } else if (al_truthy(is_add)) {
          return al_fx_add(base, mag);
        } else {
          return al_fx_sub(base, mag);
        }
      }();
      if (rd == int64_t{16}) {
        return al_cons(nv, n17);
      } else {
        return al_cons(n16, nv);
      }
    }
  }
}

/// Bitmask of XMM registers written by x86-64 instruction `[i, end)` of `s`, or -1 when unknown/VEX.
[[nodiscard]] AlVal xa_dwl_fp_write_mask_x64(auto s, auto i, auto end) {
  const auto pf = xa_dwl_x64_pfx(s, i, end, nullptr);
  const auto oi = al_at_c<0>(pf);
  const auto rex = al_at_c<1>(pf);
  const auto f2f3 = al_at_c<2>(pf);
  if (oi >= end) {
    return int64_t{0};
  } else {
    const auto op = al_at(s, oi);
    if ((op == int64_t{196}) || (op == int64_t{197})) {
      return int64_t{-1};
    } else if (!(op == int64_t{15})) {
      return int64_t{0};
    } else if (al_fx_add(oi, int64_t{2}) >= end) {
      return int64_t{0};
    } else {
      const auto op2 = al_at(s, al_fx_add(oi, int64_t{1}));
      const auto m = al_at(s, al_fx_add(oi, int64_t{2}));
      const auto reg = xa_dwl_reg(m, rex);
      const auto mod3 = (al_shr(m, int64_t{6}) == int64_t{3});
      if ((op2 == int64_t{16}) ||
        ((op2 >= int64_t{18}) && (op2 <= int64_t{22})) ||
        (op2 == int64_t{40}) ||
        (op2 == int64_t{42}) ||
        ((op2 >= int64_t{81}) && (op2 <= int64_t{95})) ||
        (op2 == int64_t{110}) ||
        (op2 == int64_t{111}) ||
        ((op2 == int64_t{126}) && al_truthy(f2f3)) ||
        (op2 == int64_t{194}) ||
        (op2 == int64_t{198}) ||
        ((op2 >= int64_t{208}) && (op2 <= int64_t{213})) ||
        ((op2 >= int64_t{216}) && (op2 <= int64_t{255}))) {
        return xa_dwl_bit(reg);
      } else if ((op2 == int64_t{17}) ||
        (op2 == int64_t{41}) ||
        (op2 == int64_t{127}) ||
        (op2 == int64_t{214})) {
        if (al_truthy(mod3)) {
          return xa_dwl_bit(xa_dwl_rm(m, rex));
        } else {
          return int64_t{0};
        }
      } else if (op2 == int64_t{126}) {
        return int64_t{0};
      } else if ((op2 == int64_t{46}) ||
        (op2 == int64_t{47}) ||
        (op2 == int64_t{44}) ||
        (op2 == int64_t{45}) ||
        (op2 == int64_t{80}) ||
        (op2 == int64_t{197}) ||
        (op2 == int64_t{215}) ||
        (op2 == int64_t{5}) ||
        (op2 == int64_t{11}) ||
        (op2 == int64_t{31}) ||
        (op2 == int64_t{49}) ||
        (op2 == int64_t{162}) ||
        (op2 == int64_t{163}) ||
        ((op2 >= int64_t{64}) && (op2 <= int64_t{79})) ||
        ((op2 >= int64_t{128}) && (op2 <= int64_t{159})) ||
        (op2 == int64_t{164}) ||
        (op2 == int64_t{165}) ||
        (op2 == int64_t{171}) ||
        (op2 == int64_t{172}) ||
        (op2 == int64_t{173}) ||
        (op2 == int64_t{175}) ||
        (op2 == int64_t{179}) ||
        (op2 == int64_t{182}) ||
        (op2 == int64_t{183}) ||
        (op2 == int64_t{184}) ||
        (op2 == int64_t{186}) ||
        (op2 == int64_t{187}) ||
        (op2 == int64_t{188}) ||
        (op2 == int64_t{189}) ||
        (op2 == int64_t{190}) ||
        (op2 == int64_t{191}) ||
        ((op2 >= int64_t{200}) && (op2 <= int64_t{207}))) {
        return int64_t{0};
      } else {
        return int64_t{-1};
      }
    }
  }
}

/// Bitmask of AArch64 FP/SIMD registers `v0..v31` written by 32-bit instruction `w`, or -1 when unknown.
[[nodiscard]] AlVal xa_dwl_fp_write_mask_a64(auto w) {
  const auto op0 = (al_shr(w, int64_t{25}) & int64_t{15});
  if ((op0 & int64_t{7}) == int64_t{7}) {
    if (((w & int64_t{4280351751LL}) == int64_t{505421824}) ||
      ((w & int64_t{4280290304LL}) == int64_t{505414656})) {
      return int64_t{0};
    } else {
      return al_shl(int64_t{1}, (w & int64_t{31}));
    }
  } else if ((op0 & int64_t{5}) == int64_t{4}) {
    if ((w & int64_t{67108864}) == int64_t{0}) {
      return int64_t{0};
    } else {
      const auto rt = (w & int64_t{31});
      const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
      if ((w & int64_t{973078528}) == int64_t{671088640}) {
        if (!((w & int64_t{4194304}) == int64_t{0})) {
          return (al_shl(int64_t{1}, rt) | al_shl(int64_t{1}, rt2));
        } else {
          return int64_t{0};
        }
      } else if (((w & int64_t{989855744}) == int64_t{939524096}) ||
        ((w & int64_t{989855744}) == int64_t{956301312})) {
        const auto opc = (al_shr(w, int64_t{22}) & int64_t{3});
        if ((opc == int64_t{0}) || (opc == int64_t{2})) {
          return int64_t{0};
        } else {
          return al_shl(int64_t{1}, rt);
        }
      } else if ((w & int64_t{989855744}) == int64_t{402653184}) {
        return al_shl(int64_t{1}, rt);
      } else {
        return int64_t{-1};
      }
    }
  } else {
    return int64_t{0};
  }
}

/// Map each instruction's end offset `nxt` to its start offset `rel` across `[off, off + fnlen)`.
[[nodiscard]] AlVal xa_dwl_prev_map(auto s, auto off, auto fnlen, auto rel, auto m, auto a64) {
  if (rel >= fnlen) {
    return m;
  } else {
    const auto pk = al_if(al_truthy(a64), [&]() { return xa_dwa_decode(s, al_fx_add(off, rel), al_fx_add(off, fnlen)); }, [&]() { return xa_dwc_decode(s, al_fx_add(off, rel), al_fx_add(off, fnlen)); });
    if (pk == int64_t{0}) {
      return m;
    } else {
      const auto nxt = al_fx_add(rel, xa_dwc_pk_len(pk));
      return xa_dwl_prev_map(s, off, fnlen, nxt, al_put(m, nxt, rel), a64);
    }
  }
}

/// True when the single machine instruction `[i, end)` of `s` writes the register in `xloc` (`gpr`/`xmm`/`fpr`),
/// or unconditionally true for `mem` locations.
[[nodiscard]] AlVal xa_dwl_inst_writes_loc_p(auto s, auto i, auto end, auto xloc, auto a64) {
  const auto tag = al_head(xloc);
  if (al_eq(tag, al_sym("mem"))) {
    return true;
  } else if (al_eq(tag, al_sym("gpr"))) {
    const auto r = al_tail(xloc);
    const auto bit = al_if(al_truthy(a64), [&]() { return xa_dwl_a64_bit(r); }, [&]() { return xa_dwl_bit(r); });
    const auto eff = al_if(al_truthy(a64), [&]() { return xa_dwl_effect_a64(xa_dwa_word(s, i)); }, [&]() { return xa_dwl_effect(s, i, end); });
    const auto k = al_head(eff);
    if (k == int64_t{1}) {
      return (!((al_head(al_tail(eff)) & bit) == int64_t{0}));
    } else if (k == int64_t{2}) {
      return (al_head(al_tail(eff)) == r);
    } else if (k == int64_t{3}) {
      return al_or(
        (r == int64_t{0}),
        [&]() -> AlVal {
          return (al_truthy(a64) ? (r == int64_t{1}) : (r == int64_t{2}));
        }
      );
    } else {
      return nullptr;
    }
  } else {
    const auto r = al_tail(xloc);
    const auto w = al_if(al_truthy(a64), [&]() { return xa_dwa_word(s, i); }, [&]() { return int64_t{0}; });
    const auto eff = al_if(al_truthy(a64), [&]() { return xa_dwl_effect_a64(w); }, [&]() { return xa_dwl_effect(s, i, end); });
    const auto fpm = al_if(al_truthy(a64), [&]() { return xa_dwl_fp_write_mask_a64(w); }, [&]() { return xa_dwl_fp_write_mask_x64(s, i, end); });
    if (al_head(eff) == int64_t{3}) {
      return (r == int64_t{0});
    } else if (fpm < int64_t{0}) {
      return nullptr;
    } else {
      return (!((fpm & al_shl(int64_t{1}, r)) == int64_t{0}));
    }
  }
}

/// Collect sorted addresses of jump-table landing labels (`xjta_`/`xjtd_`/`xjtb_`) in `tbl` within `[lo, hi)`.
[[nodiscard]] AlVal xa_dwl_jt_addrs(auto lbls, auto tbl, auto lo, auto hi, auto acc) {
  if (al_is_null(lbls)) {
    return xa_dwc_isort(acc);
  } else {
    const auto l = al_head(lbls);
    if (al_is_str(l) &&
      (al_truthy(xa_dw_prefix_p(l, "xjta_")) ||
        al_truthy(xa_dw_prefix_p(l, "xjtd_")) ||
        al_truthy(xa_dw_prefix_p(l, "xjtb_")))) {
      const auto a = xa_dw_lbl_addr(al_get(tbl, l));
      return xa_dwl_jt_addrs(
        al_tail(lbls),
        tbl,
        lo,
        hi,
        al_if((al_is_int(a) && (a >= lo) && (a < hi)), [&]() { return al_cons(a, acc); }, [&]() { return acc; })
      );
    } else {
      return xa_dwl_jt_addrs(al_tail(lbls), tbl, lo, hi, acc);
    }
  }
}

/// Mark any jump-table landing addresses in `jts` falling within `[flo, fhi)` as internal branch targets in `tcnt`.
[[nodiscard]] AlVal xa_dwl_add_jt_targets(auto jts, auto flo, auto fhi, auto tcnt) {
  if (al_is_null(jts) || (al_head(jts) >= fhi)) {
    return tcnt;
  } else if (al_head(jts) < flo) {
    return xa_dwl_add_jt_targets(al_tail(jts), flo, fhi, tcnt);
  } else {
    const auto rel = al_fx_sub(al_head(jts), flo);
    return xa_dwl_add_jt_targets(
      al_tail(jts),
      flo,
      fhi,
      al_put(tcnt, rel, al_fx_add(al_if(al_has(tcnt, rel), [&]() { return al_get(tcnt, rel); }, [&]() { return int64_t{0}; }), int64_t{1}))
    );
  }
}

/// Collect offsets immediately following no-fall-through instructions in decoded list `decs` of `[off, off+fnlen)`.
[[nodiscard]] AlVal xa_dwl_nofall_set(auto s, auto off, auto decs, auto m, auto a64) {
  if (al_is_null(decs)) {
    return m;
  } else {
    const auto d = al_head(decs);
    const auto rel = al_head(d);
    const auto pk = al_tail(d);
    const auto nxt = al_fx_add(rel, xa_dwc_pk_len(pk));
    const auto eff = al_if(al_truthy(a64), [&]() { return xa_dwl_effect_a64(xa_dwa_word(s, al_fx_add(off, rel))); }, [&]() { return xa_dwl_effect(s, al_fx_add(off, rel), al_fx_add(off, nxt)); });
    return xa_dwl_nofall_set(
      s,
      off,
      al_tail(decs),
      al_if((al_head(eff) == int64_t{0}), [&]() { return al_put(m, nxt, true); }, [&]() { return m; }),
      a64
    );
  }
}

/// True when decoded instruction `pk` tears down or modifies the frame pointer (`rbp`/`x29`).
[[nodiscard]] AlVal xa_dwl_frame_teardown_p(auto pk, auto a64) {
  const auto kind = xa_dwc_pk_kind(pk);
  if (al_truthy(a64)) {
    return ((kind == int64_t{5}) ||
      (kind == int64_t{6}) ||
      (kind == int64_t{14}) ||
      (kind == int64_t{15}) ||
      (kind == int64_t{20}));
  } else {
    return ((kind == int64_t{5}) ||
      (kind == int64_t{6}) ||
      (kind == int64_t{7}) ||
      (kind == int64_t{14}) ||
      (kind == int64_t{15}) ||
      (kind == int64_t{17}) ||
      ((kind == int64_t{2}) && (xa_dwc_pk_arg(pk) == int64_t{5})));
  }
}

/// Walk final machine code `[off + i, off + fnlen)` to find the sound end offset of a local variable at `xloc`,
/// stopping at overwrites (GPR/FPR/frame-slot), calls, frame teardown, unknown ops, terminators, and branch targets.
[[nodiscard]] AlVal xa_dwl_local_end_off(auto s, auto off, auto fnlen, auto i, auto start_off, auto tcnt, auto xloc, auto x16o, auto x17o, auto a64) {
  if ((i >= fnlen) || ((i > start_off) && al_is_map(tcnt) && al_has(tcnt, i))) {
    return i;
  } else {
    const auto pk = al_if(al_truthy(a64), [&]() { return xa_dwa_decode(s, al_fx_add(off, i), al_fx_add(off, fnlen)); }, [&]() { return xa_dwc_decode(s, al_fx_add(off, i), al_fx_add(off, fnlen)); });
    if (pk == int64_t{0}) {
      return i;
    } else {
      const auto nxt = al_fx_add(i, xa_dwc_pk_len(pk));
      const auto tag = al_head(xloc);
      const auto w = al_if(al_truthy(a64), [&]() { return xa_dwa_word(s, al_fx_add(off, i)); }, [&]() { return int64_t{0}; });
      const auto eff = al_if(al_truthy(a64), [&]() { return xa_dwl_effect_a64(w); }, [&]() { return xa_dwl_effect(s, al_fx_add(off, i), al_fx_add(off, nxt)); });
      const auto k = al_head(eff);
      if (al_eq(tag, al_sym("mem"))) {
        const auto td = xa_dwl_frame_teardown_p(pk, a64);
        if (al_truthy(td) || (k == int64_t{4})) {
          return i;
        } else if (k == int64_t{0}) {
          return nxt;
        } else if (al_truthy(al_if(al_truthy(a64), [&]() { return xa_dwl_a64_fp_store_p(w, al_tail(xloc), x16o, x17o, nullptr); }, [&]() { return xa_dwl_x64_fp_store_p(s, al_fx_add(off, i), al_fx_add(off, nxt), al_tail(xloc), nullptr); }))) {
          return i;
        } else {
          const auto nx = al_if(al_truthy(a64), [&]() { return xa_dwl_a64_track_x1617(w, eff, x16o, x17o); }, [&]() { return nullptr; });
          return xa_dwl_local_end_off(
            s,
            off,
            fnlen,
            nxt,
            start_off,
            tcnt,
            xloc,
            al_if(al_truthy(a64), [&]() { return al_head(nx); }, [&]() { return nullptr; }),
            al_if(al_truthy(a64), [&]() { return al_tail(nx); }, [&]() { return nullptr; }),
            a64
          );
        }
      } else if (k == int64_t{4}) {
        return i;
      } else if (k == int64_t{0}) {
        return nxt;
      } else if (al_eq(tag, al_sym("gpr"))) {
        const auto r = al_tail(xloc);
        const auto bit = al_if(al_truthy(a64), [&]() { return xa_dwl_a64_bit(r); }, [&]() { return xa_dwl_bit(r); });
        const auto cs = xa_dws_cs_gpr_p(r, a64);
        if ((k == int64_t{3}) && (!al_truthy(cs))) {
          return i;
        } else if ((k == int64_t{1}) && (!((al_head(al_tail(eff)) & bit) == int64_t{0}))) {
          return i;
        } else if ((k == int64_t{2}) && (al_head(al_tail(eff)) == r)) {
          return i;
        } else {
          return xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, x16o, x17o, a64);
        }
      } else {
        const auto r = al_tail(xloc);
        const auto cs_fp = al_and(a64, [&]() -> AlVal { return ((r >= int64_t{8}) && (r <= int64_t{15})); });
        const auto fpm = al_if(al_truthy(a64), [&]() { return xa_dwl_fp_write_mask_a64(w); }, [&]() { return xa_dwl_fp_write_mask_x64(s, al_fx_add(off, i), al_fx_add(off, nxt)); });
        if ((k == int64_t{3}) && (!al_truthy(cs_fp))) {
          return i;
        } else if ((fpm < int64_t{0}) || (!((fpm & al_shl(int64_t{1}, r)) == int64_t{0}))) {
          return i;
        } else {
          return xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, x16o, x17o, a64);
        }
      }
    }
  }
}

/// Recover `(x16o . x17o)` offsets relative to `x29` from up to two straight-line AArch64 instructions before `rel`.
[[nodiscard]] AlVal xa_dwl_a64_prev_x1617(auto s, auto off, auto rel, auto tcnt, auto nofall, auto pmap) {
  const auto p1 = [&]() -> AlVal {
    if (al_is_map(pmap) &&
      (!(al_is_map(tcnt) && al_has(tcnt, rel))) &&
      (!(al_is_map(nofall) && al_has(nofall, rel)))) {
      return al_get(pmap, rel);
    } else {
      return nullptr;
    }
  }();
  if (!al_is_int(p1)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto p2 = al_if(((!(al_is_map(tcnt) && al_has(tcnt, p1))) && (!(al_is_map(nofall) && al_has(nofall, p1)))), [&]() { return al_get(pmap, p1); }, [&]() { return nullptr; });
    const auto st0 = [&]() -> AlVal {
      if (al_is_int(p2)) {
        const auto w2 = xa_dwa_word(s, al_fx_add(off, p2));
        return xa_dwl_a64_track_x1617(w2, xa_dwl_effect_a64(w2), nullptr, nullptr);
      } else {
        return al_cons(nullptr, nullptr);
      }
    }();
    const auto w1 = xa_dwa_word(s, al_fx_add(off, p1));
    return xa_dwl_a64_track_x1617(w1, xa_dwl_effect_a64(w1), al_head(st0), al_tail(st0));
  }
}

/// True when a proven straight-line store to frame slot `[fp + val, fp + val + 8)` precedes `cur` within `steps`
/// instructions without crossing a branch target, call, frame teardown, or unknown instruction.
[[nodiscard]] AlVal xa_dwl_mem_written_p(auto s, auto off, auto fnlen, auto cur, auto soff, auto val, auto tcnt, auto nofall, auto pmap, auto a64, auto steps) {
  if ((steps <= int64_t{0}) ||
    ((cur < soff) &&
      ((al_is_map(tcnt) && al_has(tcnt, cur)) || (al_is_map(nofall) && al_has(nofall, cur))))) {
    return nullptr;
  } else {
    const auto prel = al_if(al_is_map(pmap), [&]() { return al_get(pmap, cur); }, [&]() { return nullptr; });
    if (!al_is_int(prel)) {
      return nullptr;
    } else {
      const auto pk = al_if(al_truthy(a64), [&]() { return xa_dwa_decode(s, al_fx_add(off, prel), al_fx_add(off, fnlen)); }, [&]() { return xa_dwc_decode(s, al_fx_add(off, prel), al_fx_add(off, fnlen)); });
      if ((pk == int64_t{0}) || al_truthy(xa_dwl_frame_teardown_p(pk, a64))) {
        return nullptr;
      } else {
        const auto w = al_if(al_truthy(a64), [&]() { return xa_dwa_word(s, al_fx_add(off, prel)); }, [&]() { return int64_t{0}; });
        const auto eff = al_if(al_truthy(a64), [&]() { return xa_dwl_effect_a64(w); }, [&]() { return xa_dwl_effect(s, al_fx_add(off, prel), al_fx_add(off, cur)); });
        const auto k = al_head(eff);
        if ((k == int64_t{0}) || (k == int64_t{3}) || (k == int64_t{4})) {
          return nullptr;
        } else if (al_truthy([&]() -> AlVal {
          if (al_truthy(a64)) {
            const auto xo = xa_dwl_a64_prev_x1617(s, off, prel, tcnt, nofall, pmap);
            return xa_dwl_a64_fp_store_p(w, val, al_head(xo), al_tail(xo), true);
          } else {
            return xa_dwl_x64_fp_store_p(s, al_fx_add(off, prel), al_fx_add(off, cur), val, true);
          }
        }())) {
          return true;
        } else {
          return xa_dwl_mem_written_p(
            s,
            off,
            fnlen,
            prel,
            soff,
            val,
            tcnt,
            nofall,
            pmap,
            a64,
            al_fx_sub(steps, int64_t{1})
          );
        }
      }
    }
  }
}

/// Find the first label in `lbls` that has an entry in `m`, returning `(lbl . val)` or nil.
[[nodiscard]] AlVal xa_dwl_find_fn_entry(auto lbls, auto m) {
  if (al_is_null(lbls) || (!al_is_map(m))) {
    return nullptr;
  } else if (al_has(m, al_head(lbls))) {
    return al_cons(al_head(lbls), al_get(m, al_head(lbls)));
  } else {
    return xa_dwl_find_fn_entry(al_tail(lbls), m);
  }
}

/// Append one `.debug_loc` single-range list `(saddr, eaddr, expr)` at offset `pos`, returning `(bytes . relocs)`.
[[nodiscard]] AlVal xa_dwl_one_loclist(auto saddr, auto eaddr, auto expr, auto pos, auto rel1) {
  const auto bytes = xa_dw_join(
    al_list(
      xa_dw_u64(saddr),
      xa_dw_u64(eaddr),
      xa_dw_u16(al_len(expr)),
      expr,
      xa_dw_u64(int64_t{0}),
      xa_dw_u64(int64_t{0})
    )
  );
  const auto rels = al_if(al_is_null(rel1), [&]() { return nullptr; }, [&]() { return al_list(al_cons(al_fx_add(pos, int64_t{8}), rel1), al_cons(pos, rel1)); });
  return al_cons(bytes, rels);
}

/// Validate one local record `rec` at its `xdbg_vs_*` start address, verifying branch-target, no-fall-through, and
/// preceding-instruction register/frame-slot write checks; returns `#(nm file line vty saddr eaddr expr nil)` or nil.
[[nodiscard]] AlVal xa_dwl_try_one_var(auto rec, auto fstarts, auto flo, auto fhi, auto img, auto vb, auto tcnt, auto nofall, auto pmap, auto a64) {
  const auto idx = al_at_c<0>(rec);
  const auto saddr = al_if(al_is_map(fstarts), [&]() { return al_get(fstarts, idx); }, [&]() { return nullptr; });
  if ((!al_is_int(saddr)) || (saddr < flo) || (saddr >= fhi)) {
    return nullptr;
  } else {
    const auto soff = al_fx_sub(saddr, flo);
    if ((al_is_map(tcnt) && al_has(tcnt, soff)) || (al_is_map(nofall) && al_has(nofall, soff))) {
      return nullptr;
    } else {
      const auto xloc = al_at_c<5>(rec);
      const auto off = al_fx_sub(flo, vb);
      const auto fnlen = al_fx_sub(fhi, flo);
      const auto prel = al_if(al_is_map(pmap), [&]() { return al_get(pmap, soff); }, [&]() { return nullptr; });
      const auto w_ok = [&]() -> AlVal {
        if (al_eq(al_head(xloc), al_sym("mem"))) {
          return xa_dwl_mem_written_p(
            img,
            off,
            fnlen,
            soff,
            soff,
            al_tail(xloc),
            tcnt,
            nofall,
            pmap,
            a64,
            int64_t{4}
          );
        } else {
          return al_and(
            al_is_int(prel),
            [&]() -> AlVal {
              return xa_dwl_inst_writes_loc_p(img, al_fx_add(off, prel), al_fx_add(off, soff), xloc, a64);
            }
          );
        }
      }();
      if (!al_truthy(w_ok)) {
        return nullptr;
      } else {
        const auto eoff = xa_dwl_local_end_off(img, off, fnlen, soff, soff, tcnt, xloc, nullptr, nullptr, a64);
        const auto eaddr = al_fx_add(flo, eoff);
        const auto expr = xa_dwl_local_expr(al_at_c<4>(rec), xloc, a64);
        if ((eaddr <= saddr) || (eaddr > fhi) || (al_len(expr) == int64_t{0})) {
          return nullptr;
        } else {
          return std::vector<AlVal>{
            al_at_c<1>(rec),
            al_at_c<2>(rec),
            al_at_c<3>(rec),
            al_at_c<4>(rec),
            saddr,
            eaddr,
            expr,
            nullptr,
          };
        }
      }
    }
  }
}

/// Collect raw local variable records for one function, falling back to the boxed `val` record (slot 7) if an
/// unboxed candidate fails machine-byte verification.
[[nodiscard]] AlVal xa_dwl_collect_raw_vars(auto recs, auto fstarts, auto flo, auto fhi, auto img, auto vb, auto tcnt, auto nofall, auto pmap, auto a64, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto rec = al_head(recs);
    const auto hit0 = xa_dwl_try_one_var(rec, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64);
    const auto fb = al_if((al_is_null(hit0) && (al_len(rec) > int64_t{7})), [&]() { return al_at_c<7>(rec); }, [&]() { return nullptr; });
    const auto hit = [&]() -> AlVal {
      if (!al_is_null(hit0)) {
        return hit0;
      } else if (al_is_vec(fb)) {
        return xa_dwl_try_one_var(fb, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64);
      } else {
        return nullptr;
      }
    }();
    return xa_dwl_collect_raw_vars(
      al_tail(recs),
      fstarts,
      flo,
      fhi,
      img,
      vb,
      tcnt,
      nofall,
      pmap,
      a64,
      al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return al_cons(hit, acc); })
    );
  }
}

/// Clip any earlier local record in `done` with the same name as `nm` that overlaps `[inner-s, inner-e)`.
[[nodiscard]] AlVal xa_dwl_clip_outer(auto done, auto nm, auto inner_s, auto inner_e, auto acc) {
  if (al_is_null(done)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(done);
    if (al_equal(al_at_c<0>(it), nm) && (al_at_c<4>(it) < inner_e) && (al_at_c<5>(it) > inner_s)) {
      return xa_dwl_clip_outer(
        al_tail(done),
        nm,
        inner_s,
        inner_e,
        [&]() -> AlVal {
          if (al_at_c<4>(it) < inner_s) {
            return al_cons(std::vector<AlVal>{
              al_at_c<0>(it),
              al_at_c<1>(it),
              al_at_c<2>(it),
              al_at_c<3>(it),
              al_at_c<4>(it),
              inner_s,
              al_at_c<6>(it),
              al_at_c<7>(it),
            }, acc);
          } else if (al_at_c<5>(it) > inner_e) {
            return al_cons(std::vector<AlVal>{
              al_at_c<0>(it),
              al_at_c<1>(it),
              al_at_c<2>(it),
              al_at_c<3>(it),
              inner_e,
              al_at_c<5>(it),
              al_at_c<6>(it),
              al_at_c<7>(it),
            }, acc);
          } else {
            return acc;
          }
        }()
      );
    } else {
      return xa_dwl_clip_outer(al_tail(done), nm, inner_s, inner_e, al_cons(it, acc));
    }
  }
}

/// Resolve shadowed `let` bindings in `raws`: mark each shadowed inner binding for `DW_TAG_lexical_block` and clip
/// any overlapping earlier binding of the same name while preserving disjoint sibling-branch bindings.
[[nodiscard]] AlVal xa_dwl_resolve_shadows(auto raws, auto seen, auto done) {
  if (al_is_null(raws)) {
    return done;
  } else {
    const auto it = al_head(raws);
    const auto nm = al_at_c<0>(it);
    if (al_has(seen, nm)) {
      const auto done1 = xa_dwl_clip_outer(done, nm, al_at_c<4>(it), al_at_c<5>(it), nullptr);
      const auto nit = std::vector<AlVal>{
        al_at_c<0>(it),
        al_at_c<1>(it),
        al_at_c<2>(it),
        al_at_c<3>(it),
        al_at_c<4>(it),
        al_at_c<5>(it),
        al_at_c<6>(it),
        true,
      };
      return xa_dwl_resolve_shadows(al_tail(raws), seen, al_append(done1, al_list(nit)));
    } else {
      return xa_dwl_resolve_shadows(
        al_tail(raws),
        al_put(seen, nm, true),
        al_append(done, al_list(it))
      );
    }
  }
}

/// Emit `.debug_loc` entries for shadow-resolved local records, producing
/// `#(nm file line vty loc-off expr-or-nil block-p saddr eaddr)`: `(entries pos loc rels)`.
[[nodiscard]] AlVal xa_dwl_emit_var_locs(auto items, auto pos, auto loc, auto rels, auto rel1, auto acc) {
  if (al_is_null(items)) {
    return al_list(al_reverse(acc), pos, loc, rels);
  } else {
    const auto it = al_head(items);
    const auto saddr = al_at_c<4>(it);
    const auto eaddr = al_at_c<5>(it);
    const auto ll = xa_dwl_one_loclist(saddr, eaddr, al_at_c<6>(it), pos, rel1);
    return xa_dwl_emit_var_locs(
      al_tail(items),
      al_fx_add(pos, al_len(al_head(ll))),
      al_cons(al_head(ll), loc),
      al_append(al_tail(ll), rels),
      rel1,
      al_cons(std::vector<AlVal>{
        al_at_c<0>(it),
        al_at_c<1>(it),
        al_at_c<2>(it),
        al_at_c<3>(it),
        pos,
        nullptr,
        al_at_c<7>(it),
        saddr,
        eaddr,
      }, acc)
    );
  }
}

/// Build `DW_TAG_variable` entries for one function's resolved locals using branch-target, no-fall-through, and
/// preceding-instruction write guards. Fails closed (drops locals) when instruction decoding fails.
[[nodiscard]] AlVal xa_dwl_fn_vars(auto recs, auto fstarts, auto flo, auto fhi, auto img, auto vb, auto pos, auto loc, auto rels, auto a64, auto rel1, auto jts, auto acc) {
  const auto off = al_fx_sub(flo, vb);
  const auto fnlen = al_fx_sub(fhi, flo);
  const auto dec = xa_dwc_fn_decode(img, off, al_fx_add(off, fnlen), off, nullptr, a64);
  if (!al_truthy(al_head(dec))) {
    return al_list(nullptr, pos, loc, rels);
  } else {
    const auto decs = al_reverse(al_tail(dec));
    const auto tcnt0 = xa_dwl_target_counts(xa_dwc_fn_targets(decs, fnlen, nullptr, a64), AlMap{});
    const auto tcnt = xa_dwl_add_jt_targets(jts, flo, fhi, tcnt0);
    const auto nofall = xa_dwl_nofall_set(img, off, decs, AlMap{}, a64);
    const auto pmap = xa_dwl_prev_map(img, off, fnlen, int64_t{0}, AlMap{}, a64);
    const auto raws = xa_dwl_collect_raw_vars(
      recs,
      fstarts,
      flo,
      fhi,
      img,
      vb,
      tcnt,
      nofall,
      pmap,
      a64,
      nullptr
    );
    const auto resolved = xa_dwl_resolve_shadows(raws, AlMap{}, nullptr);
    return xa_dwl_emit_var_locs(resolved, pos, loc, rels, rel1, acc);
  }
}

/// Parameter location-list relocations for Mach-O 64 (`rel1` non-nil) across ranges `rs` starting at `pos`.
[[nodiscard]] AlVal xa_dwl_param_loc_rels(auto rs, auto pos, auto rel1, auto a64, auto ptr_p, auto acc) {
  if (al_is_null(rs) || al_is_null(rel1)) {
    return acc;
  } else {
    const auto r = al_head(rs);
    const auto e = xa_dwl_home_expr(al_nth(int64_t{2}, r), a64, ptr_p);
    const auto esz = al_fx_add(int64_t{18}, al_len(e));
    return xa_dwl_param_loc_rels(
      al_tail(rs),
      al_fx_add(pos, esz),
      rel1,
      a64,
      ptr_p,
      al_cons(al_cons(al_fx_add(pos, int64_t{8}), rel1), al_cons(al_cons(pos, rel1), acc))
    );
  }
}

/// Normalize a type-table parameter type into a DWARF type-map key (`"struct:<name>"`, `"data:<name>"`, or `"val"`).
[[nodiscard]] AlVal xa_dwl_param_type_key(auto ty) {
  if (al_is_str(ty)) {
    const auto s = al_string_downcase(ty);
    if (al_truthy(xa_dw_prefix_p(s, "struct:")) || al_truthy(xa_dw_prefix_p(s, "data:"))) {
      return s;
    } else {
      return "val";
    }
  } else if (al_is_sym(ty)) {
    return xa_dwl_param_type_key(al_str(ty));
  } else if (al_is_pair(ty)) {
    return xa_dwl_param_type_key(al_head(ty));
  } else {
    return "val";
  }
}

/// Parameter type-key list for function `name` from `ftypes` (nil when unavailable).
[[nodiscard]] AlVal xa_dwl_fn_ptypes(auto name, auto ftypes) {
  const auto hit = al_if(al_is_null(ftypes), [&]() { return nullptr; }, [&]() { return xa_sb_get(name, ftypes); });
  if (al_is_pair(hit) && al_is_pair(al_tail(hit)) && al_is_pair(al_head(al_tail(hit)))) {
    return al_head(al_tail(hit));
  } else {
    return nullptr;
  }
}

/// Like `xa-dwl-fn-params`, also collecting Mach-O 64 `rel1` relocations on `.debug_loc` range entries and
/// carrying per-parameter type keys `(list name loc-off-or-nil ty-key)`.
[[nodiscard]] AlVal xa_dwl_fn_params_rel(auto names, auto ptys, auto ranges, auto base, auto pos, auto loc, auto rels, auto acc, auto a64, auto rel1) {
  if (al_is_null(names)) {
    return al_list(al_reverse(acc), pos, loc, rels);
  } else {
    const auto rs = al_if(al_is_pair(ranges), [&]() { return al_head(ranges); }, [&]() { return nullptr; });
    const auto tk = al_if(al_is_pair(ptys), [&]() { return xa_dwl_param_type_key(al_head(ptys)); }, [&]() { return "val"; });
    const auto pt1 = al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; });
    if (al_is_null(rs)) {
      return xa_dwl_fn_params_rel(
        al_tail(names),
        pt1,
        al_if(al_is_pair(ranges), [&]() { return al_tail(ranges); }, [&]() { return nullptr; }),
        base,
        pos,
        loc,
        rels,
        al_cons(al_list(al_head(names), nullptr, tk), acc),
        a64,
        rel1
      );
    } else {
      const auto ptr_p = xa_dwl_ptr_type_p(tk);
      const auto ll = xa_dwl_loclist(rs, base, nullptr, a64, ptr_p);
      const auto pr = xa_dwl_param_loc_rels(rs, pos, rel1, a64, ptr_p, rels);
      return xa_dwl_fn_params_rel(
        al_tail(names),
        pt1,
        al_tail(ranges),
        base,
        al_fx_add(pos, al_len(ll)),
        al_cons(ll, loc),
        pr,
        al_cons(al_list(al_head(names), pos, tk), acc),
        a64,
        rel1
      );
    }
  }
}

/// Compute both formal parameters and local variables for all user records `fs`:
/// returns `#(param-map var-map debug-loc-bytes loc-rels)`.
[[nodiscard]] AlVal xa_dwl_cu_all(auto fs, auto funs, auto ftypes, auto img, auto vb, auto fn_locals_map, auto var_starts, auto jts, auto a64, auto rel1, auto pm, auto vm, auto pos, auto loc, auto rels) {
  if (al_is_null(fs)) {
    return std::vector<AlVal>{pm, vm, xa_dw_join(al_reverse(loc)), rels};
  } else {
    const auto f = al_head(fs);
    const auto flo = al_at_c<0>(f);
    const auto fhi = al_at_c<1>(f);
    const auto jts1 = xa_dws_skip_below(jts, flo);
    const auto rec = [&]() -> AlVal {
      if ((!al_is_null(funs)) &&
        al_truthy(al_at_c<3>(f)) &&
        (al_at_c<6>(f) == int64_t{0}) &&
        (!(al_truthy(xa_dwl_f64_fn_p(al_at_c<2>(f), ftypes))))) {
        return xa_sb_get_val(al_at_c<2>(f), funs);
      } else {
        return nullptr;
      }
    }();
    const auto pnames = al_if(al_is_null(rec), [&]() { return nullptr; }, [&]() { return xa_dwl_params(rec); });
    const auto ptys = al_if(al_is_null(pnames), [&]() { return nullptr; }, [&]() { return xa_dwl_fn_ptypes(al_at_c<2>(f), ftypes); });
    const auto im = al_if(al_is_null(pnames), [&]() { return al_cons(int64_t{0}, int64_t{0}); }, [&]() { return xa_dwl_fn_inv(al_at_c<2>(f), rec, pnames); });
    const auto pr = [&]() -> AlVal {
      if (al_is_null(pnames)) {
        return al_list(nullptr, pos, loc, rels);
      } else {
        return xa_dwl_fn_params_rel(
          pnames,
          ptys,
          xa_dwl_fn_locs_jt_inv(
            img,
            al_fx_sub(flo, vb),
            al_fx_sub(fhi, flo),
            al_len(pnames),
            a64,
            xa_dwl_jt_rel_list(jts1, flo, fhi, nullptr),
            al_head(im),
            al_tail(im)
          ),
          flo,
          pos,
          loc,
          rels,
          nullptr,
          a64,
          rel1
        );
      }
    }();
    const auto pm1 = al_if(al_is_null(al_nth(int64_t{0}, pr)), [&]() { return pm; }, [&]() { return al_put(pm, flo, al_nth(int64_t{0}, pr)); });
    const auto lhit = al_if((al_truthy(al_at_c<3>(f)) && al_is_map(fn_locals_map)), [&]() { return xa_dwl_find_fn_entry(al_at_c<7>(f), fn_locals_map); }, [&]() { return nullptr; });
    const auto vr = [&]() -> AlVal {
      if (al_is_null(lhit)) {
        return al_list(nullptr, al_nth(int64_t{1}, pr), al_nth(int64_t{2}, pr), al_nth(int64_t{3}, pr));
      } else {
        return xa_dwl_fn_vars(
          al_tail(lhit),
          al_if(al_is_map(var_starts), [&]() { return al_get(var_starts, al_head(lhit)); }, [&]() { return nullptr; }),
          flo,
          fhi,
          img,
          vb,
          al_nth(int64_t{1}, pr),
          al_nth(int64_t{2}, pr),
          al_nth(int64_t{3}, pr),
          a64,
          rel1,
          jts1,
          nullptr
        );
      }
    }();
    const auto vm1 = al_if(al_is_null(al_nth(int64_t{0}, vr)), [&]() { return vm; }, [&]() { return al_put(vm, flo, al_nth(int64_t{0}, vr)); });
    return xa_dwl_cu_all(
      al_tail(fs),
      funs,
      ftypes,
      img,
      vb,
      fn_locals_map,
      var_starts,
      jts1,
      a64,
      rel1,
      pm1,
      vm1,
      al_nth(int64_t{1}, vr),
      al_nth(int64_t{2}, vr),
      al_nth(int64_t{3}, vr)
    );
  }
}

