// [Alien pure view (cpp) | 163 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_air_ipa_svnm_insts_ok_p(auto insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_be_a64_sw_retarget_br(auto br_ins, auto new_lbl);
[[nodiscard]] AlVal xa_be_a64_w256_fresh_params(auto ps, auto valtbl, auto taken, auto acc);
[[nodiscard]] AlVal xa_be_a64_w256_fresh_names(auto ps, auto valtbl, auto taken, auto vren, auto acc);
[[nodiscard]] AlVal xa_be_a64_w256_split_alu(auto op, auto dnm, auto dty, auto args, auto valtbl, auto insts_rev, auto wmap, auto offm, auto taken);
[[nodiscard]] AlVal xa_be_a64_w256_insts_any_wide_p(auto insts, int64_t i, int64_t n, auto valtbl);

/// Emit prologue, entry parameter setup, and lowered hot+cold blocks into one AArch64 IR list.
[[nodiscard]] AlVal xa_be_a64_blk_has_fp_get_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = xa_air_inst_op(xa_air_v_inst_at(insts, i));
    return (al_eq(op, al_sym("l.fp.get")) || al_equal(op, "l.fp.get"));
  }())) {
    return true;
  } else {
    return xa_be_a64_blk_has_fp_get_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// Scan all blocks of a function to report `(has-switch-p . has-fp-get-p)`.
[[nodiscard]] AlVal xa_be_a64_fn_has_jtbl_or_fp_p(auto blks, auto i, auto n, auto has_sw, auto has_fp) {
  if (i >= n) {
    return al_cons(has_sw, has_fp);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto tm = xa_air_blk_term(blk);
    const auto sw1 = al_or(
      has_sw,
      [&]() -> AlVal {
        return ((!al_is_null(tm)) && al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "switch"));
      }
    );
    const auto insts = xa_air_blk_insts(blk);
    const auto fp1 = al_or(
      has_fp,
      [&]() -> AlVal {
        return xa_be_a64_blk_has_fp_get_p(insts, int64_t{0}, xa_air_v_ninsts(insts));
      }
    );
    return xa_be_a64_fn_has_jtbl_or_fp_p(blks, al_fx_add(i, int64_t{1}), n, sw1, fp1);
  }
}

/// Check whether an AArch64 IR instruction accesses frame-pointer (`x29`) offsets below `limit` (or computes dynamic `x29` offsets).
[[nodiscard]] AlVal xa_be_a64_ins_fp_below_p(auto ins, auto limit) {
  if (!al_is_pair(ins)) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("ldur-x")) ||
      al_eq(op, al_sym("stur-x")) ||
      al_eq(op, al_sym("ldur-w")) ||
      al_eq(op, al_sym("stur-w")) ||
      al_eq(op, al_sym("ldursw-x")) ||
      al_eq(op, al_sym("ldur-h")) ||
      al_eq(op, al_sym("stur-h")) ||
      al_eq(op, al_sym("ldursh-x")) ||
      al_eq(op, al_sym("ldur-b")) ||
      al_eq(op, al_sym("stur-b")) ||
      al_eq(op, al_sym("ldursb-x")) ||
      al_eq(op, al_sym("ldur-d")) ||
      al_eq(op, al_sym("stur-d")) ||
      al_eq(op, al_sym("ldur-s")) ||
      al_eq(op, al_sym("stur-s")) ||
      al_eq(op, al_sym("ldur-q")) ||
      al_eq(op, al_sym("stur-q"))) {
      return al_and(
        al_equal(al_nth(int64_t{2}, ins), int64_t{29}),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins)),
            [&]() -> AlVal {
              return (al_nth(int64_t{3}, ins) < limit);
            }
          );
        }
      );
    } else if (al_eq(op, al_sym("stp-off")) ||
      al_eq(op, al_sym("ldp-off")) ||
      al_eq(op, al_sym("stp-d-off")) ||
      al_eq(op, al_sym("ldp-d-off"))) {
      return al_and(
        al_equal(al_nth(int64_t{3}, ins), int64_t{29}),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins)),
            [&]() -> AlVal {
              return (al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8}) < limit);
            }
          );
        }
      );
    } else if (al_eq(op, al_sym("stp-q-off")) || al_eq(op, al_sym("ldp-q-off"))) {
      return al_and(
        al_equal(al_nth(int64_t{3}, ins), int64_t{29}),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_chk_fx_p(al_nth(int64_t{4}, ins)),
            [&]() -> AlVal {
              return (al_fx_mul(al_nth(int64_t{4}, ins), int64_t{16}) < limit);
            }
          );
        }
      );
    } else if (al_eq(op, al_sym("sub-i"))) {
      return al_and(
        al_equal(al_nth(int64_t{2}, ins), int64_t{29}),
        [&]() -> AlVal {
          return al_and(
            xa_be_a64_chk_fx_p(al_nth(int64_t{3}, ins)),
            [&]() -> AlVal {
              return (al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins)) < limit);
            }
          );
        }
      );
    } else if (al_eq(op, al_sym("sub-i12"))) {
      return al_equal(al_nth(int64_t{2}, ins), int64_t{29});
    } else if (al_eq(op, al_sym("sub-r")) ||
      al_eq(op, al_sym("add-r")) ||
      al_eq(op, al_sym("add-r-lsl")) ||
      al_eq(op, al_sym("add-r-lsr")) ||
      al_eq(op, al_sym("add-r-asr")) ||
      al_eq(op, al_sym("sub-r-lsl")) ||
      al_eq(op, al_sym("sub-r-lsr")) ||
      al_eq(op, al_sym("sub-r-asr")) ||
      al_eq(op, al_sym("ldr-rx")) ||
      al_eq(op, al_sym("ldr-rw")) ||
      al_eq(op, al_sym("ldrsw-rx")) ||
      al_eq(op, al_sym("ldr-rh")) ||
      al_eq(op, al_sym("ldrsh-rx")) ||
      al_eq(op, al_sym("ldr-rb")) ||
      al_eq(op, al_sym("ldrsb-rx")) ||
      al_eq(op, al_sym("str-rx")) ||
      al_eq(op, al_sym("str-rw")) ||
      al_eq(op, al_sym("str-rh")) ||
      al_eq(op, al_sym("str-rb")) ||
      al_eq(op, al_sym("ldr-rd")) ||
      al_eq(op, al_sym("ldr-rs")) ||
      al_eq(op, al_sym("ldr-rq")) ||
      al_eq(op, al_sym("str-rd")) ||
      al_eq(op, al_sym("str-rs")) ||
      al_eq(op, al_sym("str-rq"))) {
      return (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{3}, ins), int64_t{29}));
    } else {
      return nullptr;
    }
  }
}

/// Return true if any instruction in an AArch64 IR list accesses frame-pointer (`x29`) offsets below `limit`.
[[nodiscard]] AlVal xa_be_a64_ir_uses_fp_below_p(auto ir, auto limit) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_truthy(xa_be_a64_ins_fp_below_p(al_head(ir), limit))) {
    return true;
  } else {
    return xa_be_a64_ir_uses_fp_below_p(al_tail(ir), limit);
  }
}

/// Rewrite (or drop when 0) the prologue `sub sp, sp, old-tot` instruction before the first body block label.
[[nodiscard]] AlVal xa_be_a64_patch_prologue_sub_sp(auto xs, auto old_tot, auto new_tot, auto seen_fp, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(seen_fp) &&
      al_eq(op, al_sym("sub-i")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{3}, ins), old_tot)) {
      if (new_tot > int64_t{0}) {
        return xa_rev_prepend(
          acc,
          al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, new_tot), al_tail(xs))
        );
      } else {
        return xa_rev_prepend(acc, al_tail(xs));
      }
    } else if (al_truthy(seen_fp) && al_eq(op, al_sym("lbl"))) {
      return xa_rev_prepend(acc, xs);
    } else {
      return xa_be_a64_patch_prologue_sub_sp(
        al_tail(xs),
        old_tot,
        new_tot,
        al_or(
          seen_fp,
          [&]() -> AlVal {
            return (al_eq(op, al_sym("mov-rr")) &&
              al_equal(al_nth(int64_t{1}, ins), int64_t{29}) &&
              al_equal(al_nth(int64_t{2}, ins), int64_t{31}));
          }
        ),
        al_cons(ins, acc)
      );
    }
  }
}

/// Shrink a framed function's prologue `sub sp` when scratch slots below `pos-after-prof` were never referenced.
[[nodiscard]] AlVal xa_be_a64_trim_frame(auto ir_list, auto fr) {
  const auto pos_prof = xa_be_a64_fr_pos_after_prof(fr);
  const auto old_tot = xa_be_a64_fr_tot_below(fr);
  if (al_truthy(xa_be_a64_fr_frameless_p(fr)) ||
    (xa_be_a64_fr_alloca_base(fr) < int64_t{0}) ||
    (xa_be_a64_fr_tier2_out_bytes(fr) > int64_t{0}) ||
    al_is_null(pos_prof) ||
    (old_tot > int64_t{4095})) {
    return ir_list;
  } else {
    const auto new_tot = xa_be_a64_align_up(pos_prof, int64_t{16});
    if ((new_tot >= int64_t{16}) &&
      (new_tot < old_tot) &&
      (!(al_truthy(xa_be_a64_ir_uses_fp_below_p(ir_list, al_fx_sub(int64_t{0}, pos_prof)))))) {
      return xa_be_a64_patch_prologue_sub_sp(ir_list, old_tot, new_tot, nullptr, nullptr);
    } else {
      return ir_list;
    }
  }
}

/// Merge a callee's 8-bit GPR argument mask into `call-use-m` via bitwise OR.
[[nodiscard]] AlVal xa_be_a64_call_use_put(auto cm, auto lbl, auto mask) {
  const auto old = al_get(cm, lbl);
  return al_put(cm, lbl, al_if(al_is_null(old), [&]() { return mask; }, [&]() { return (old | mask); }));
}

/// Fast GPR argument counter avoiding `norm-rep`/`rep-kind` on common `"val"`/`"i64"`/`"ptr"` operands.
[[nodiscard]] AlVal xa_be_a64_count_gpr_args_fast(auto args, auto g, auto valtbl) {
  if (al_is_null(args) || (g >= int64_t{8})) {
    return g;
  } else {
    const auto oty = xa_air_v_op_type(al_head(args), valtbl);
    if (al_is_null(oty) ||
      al_equal(oty, "val") ||
      al_equal(oty, "i64") ||
      al_equal(oty, "ptr") ||
      (!al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(oty))))) {
      return xa_be_a64_count_gpr_args_fast(al_tail(args), al_fx_add(g, int64_t{1}), valtbl);
    } else {
      return xa_be_a64_count_gpr_args_fast(al_tail(args), g, valtbl);
    }
  }
}

/// Compute the 8-bit GPR argument register mask `((1 << min(g, 8)) - 1)` for a call's argument operands.
[[nodiscard]] AlVal xa_be_a64_args_gpr_mask(auto args, auto valtbl) {
  return al_fx_sub(al_shl(int64_t{1}, xa_be_a64_count_gpr_args_fast(args, int64_t{0}, valtbl)), int64_t{1});
}

/// Single-pass per-block scanner collecting vreg use counts, frame staging/call/fp flags, and exact callee GPR masks.
[[nodiscard]] AlVal xa_be_a64_scan_blk_all(auto insts, auto i, auto n, auto valtbl, auto fn_lbl_map, auto mx, auto hc, auto hfp, auto umap, auto cmap) {
  if (i >= n) {
    return al_list(mx, hc, hfp, umap, cmap);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto umap1 = xa_be_a64_count_ops_wl(args, umap);
    const auto op = xa_be_a64_op_str(xa_air_inst_op(ins));
    const auto c0 = al_if((al_len(op) > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
    if (c0 == int64_t{108}) {
      const auto c2 = al_if((al_len(op) > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
      if ((c2 == int64_t{97}) && al_equal(op, "l.alloc")) {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          true,
          hfp,
          umap1,
          xa_be_a64_call_use_put(cmap, "rt_alloc", int64_t{1})
        );
      } else if ((c2 == int64_t{97}) && al_equal(op, "l.alloc.fill")) {
        const auto cm1 = xa_be_a64_call_use_put(
          xa_be_a64_call_use_put(cmap, "rt_alloc", int64_t{1}),
          "rt_rem_slot",
          int64_t{3}
        );
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          xa_be_a64_max2(mx, int64_t{1}),
          true,
          hfp,
          umap1,
          cm1
        );
      } else if ((c2 == int64_t{115}) && al_equal(op, "l.store.wb")) {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          true,
          hfp,
          umap1,
          xa_be_a64_call_use_put(cmap, "rt_rem_slot", int64_t{3})
        );
      } else if ((c2 == int64_t{109}) && al_equal(op, "l.memset")) {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          true,
          hfp,
          umap1,
          cmap
        );
      } else if ((c2 == int64_t{102}) && al_equal(op, "l.fp.get")) {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          hc,
          true,
          umap1,
          cmap
        );
      } else {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          hc,
          hfp,
          umap1,
          cmap
        );
      }
    } else if (c0 == int64_t{99}) {
      if (al_equal(op, "call") || al_equal(op, "call.u")) {
        const auto flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(args), fn_lbl_map);
        const auto cm1 = xa_be_a64_call_use_put(cmap, flbl, xa_be_a64_args_gpr_mask(al_tail(args), valtbl));
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          true,
          hfp,
          umap1,
          cm1
        );
      } else if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw")) {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          true,
          hfp,
          umap1,
          cmap
        );
      } else if (al_equal(op, "call.rt")) {
        const auto rt_name = xa_air_v_callee_name(args);
        const auto var_p = al_and(al_is_str(rt_name), [&]() -> AlVal { return xa_be_a64_rt_variadic_p(rt_name); });
        const auto need = al_if(al_truthy(var_p), [&]() { return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1})); }, [&]() { return int64_t{0}; });
        const auto cm1 = [&]() -> AlVal {
          if (al_is_str(rt_name)) {
            return xa_be_a64_call_use_put(
              cmap,
              rt_name,
              al_if(al_truthy(var_p), [&]() { return int64_t{3}; }, [&]() { return xa_be_a64_args_gpr_mask(al_tail(args), valtbl); })
            );
          } else {
            return cmap;
          }
        }();
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          xa_be_a64_max2(mx, need),
          true,
          hfp,
          umap1,
          cm1
        );
      } else if (al_equal(op, "call.clo")) {
        const auto need = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
        const auto cm1 = xa_be_a64_call_use_put(cmap, "rt_call_clo", int64_t{7});
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          xa_be_a64_max2(mx, need),
          true,
          hfp,
          umap1,
          cm1
        );
      } else {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          hc,
          hfp,
          umap1,
          cmap
        );
      }
    } else if (c0 == int64_t{104}) {
      if (al_equal(op, "h.mv.call")) {
        const auto need = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(args), int64_t{1}));
        const auto cm1 = xa_be_a64_call_use_put(cmap, "rt_call_clo", int64_t{7});
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          xa_be_a64_max2(mx, need),
          true,
          hfp,
          umap1,
          cm1
        );
      } else if (al_equal(op, "h.arena.enter")) {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          true,
          hfp,
          umap1,
          xa_be_a64_call_use_put(cmap, "rt_arena_enter", int64_t{0})
        );
      } else if (al_equal(op, "h.arena.exit")) {
        const auto mv_p = (xa_list_len(xa_air_inst_dsts(ins)) > int64_t{1});
        const auto need = al_if(al_truthy(mv_p), [&]() { return xa_list_len(args); }, [&]() { return int64_t{0}; });
        const auto cm1 = xa_be_a64_call_use_put(
          cmap,
          (al_truthy(mv_p) ? "rt_arena_exit_mv" : "rt_arena_exit"),
          (al_truthy(mv_p) ? int64_t{0} : int64_t{1})
        );
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          xa_be_a64_max2(mx, need),
          true,
          hfp,
          umap1,
          cm1
        );
      } else if (al_equal(op, "h.clo.new")) {
        const auto na = xa_list_len(args);
        if (na > int64_t{1}) {
          const auto cm1 = xa_be_a64_call_use_put(
            xa_be_a64_call_use_put(cmap, "rt_alloc_clo", int64_t{15}),
            "rt_rem_slot",
            int64_t{3}
          );
          return xa_be_a64_scan_blk_all(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            fn_lbl_map,
            xa_be_a64_max2(mx, na),
            true,
            hfp,
            umap1,
            cm1
          );
        } else {
          return xa_be_a64_scan_blk_all(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            fn_lbl_map,
            mx,
            hc,
            hfp,
            umap1,
            cmap
          );
        }
      } else if (al_equal(op, "h.catch.enter")) {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          true,
          hfp,
          umap1,
          cmap
        );
      } else {
        return xa_be_a64_scan_blk_all(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx,
          hc,
          hfp,
          umap1,
          cmap
        );
      }
    } else {
      return xa_be_a64_scan_blk_all(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        fn_lbl_map,
        mx,
        hc,
        hfp,
        umap1,
        cmap
      );
    }
  }
}

/// Single-pass function scanner returning `(list (list max-stage has-call has-sw has-fp) use-cnt-m call-use-m)`.
[[nodiscard]] AlVal xa_be_a64_scan_fn_all(auto blks, auto i, auto n, auto valtbl, auto fn_lbl_map, auto mx, auto hc, auto hsw, auto hfp, auto umap, auto cmap) {
  if (i >= n) {
    return al_list(al_list(mx, hc, hsw, hfp), umap, cmap);
  } else {
    const auto blk = xa_air_v_blk_at(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto r1 = xa_be_a64_scan_blk_all(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      valtbl,
      fn_lbl_map,
      mx,
      hc,
      hfp,
      umap,
      cmap
    );
    const auto mx1 = al_nth(int64_t{0}, r1);
    const auto hc1 = al_nth(int64_t{1}, r1);
    const auto hfp1 = al_nth(int64_t{2}, r1);
    const auto um1 = al_nth(int64_t{3}, r1);
    const auto cm1 = al_nth(int64_t{4}, r1);
    const auto term = xa_air_blk_term(blk);
    if (al_is_null(term)) {
      return xa_be_a64_scan_fn_all(
        blks,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        fn_lbl_map,
        mx1,
        hc1,
        hsw,
        hfp1,
        um1,
        cm1
      );
    } else {
      const auto targs = xa_air_term_args(term);
      const auto um2 = xa_be_a64_count_ops_wl(targs, um1);
      const auto tm_op = xa_be_a64_op_str(xa_air_term_op(term));
      const auto tc0 = al_if((al_len(tm_op) > int64_t{0}), [&]() { return al_at_c<0>(tm_op); }, [&]() { return int64_t{0}; });
      if (tc0 == int64_t{116}) {
        if (al_equal(tm_op, "tailcall") || al_equal(tm_op, "tailcall.u")) {
          const auto flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map);
          const auto cm2 = xa_be_a64_call_use_put(cm1, flbl, xa_be_a64_args_gpr_mask(al_tail(targs), valtbl));
          return xa_be_a64_scan_fn_all(
            blks,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            fn_lbl_map,
            mx1,
            hc1,
            hsw,
            hfp1,
            um2,
            cm2
          );
        } else if (al_equal(tm_op, "tailcall.clo")) {
          const auto tneed = xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(targs), int64_t{1}));
          const auto cm2 = xa_be_a64_call_use_put(cm1, "rt_call_clo", int64_t{7});
          return xa_be_a64_scan_fn_all(
            blks,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            fn_lbl_map,
            xa_be_a64_max2(mx1, tneed),
            true,
            hsw,
            hfp1,
            um2,
            cm2
          );
        } else if (al_equal(tm_op, "tailcall.rt")) {
          const auto rt_name = xa_air_v_callee_name(targs);
          const auto var_p = al_and(al_is_str(rt_name), [&]() -> AlVal { return xa_be_a64_rt_variadic_p(rt_name); });
          const auto tneed = al_if(al_truthy(var_p), [&]() { return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(targs), int64_t{1})); }, [&]() { return int64_t{0}; });
          const auto cm2 = [&]() -> AlVal {
            if (al_is_str(rt_name)) {
              return xa_be_a64_call_use_put(
                cm1,
                rt_name,
                al_if(al_truthy(var_p), [&]() { return int64_t{3}; }, [&]() { return xa_be_a64_args_gpr_mask(al_tail(targs), valtbl); })
              );
            } else {
              return cm1;
            }
          }();
          return xa_be_a64_scan_fn_all(
            blks,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            fn_lbl_map,
            xa_be_a64_max2(mx1, tneed),
            true,
            hsw,
            hfp1,
            um2,
            cm2
          );
        } else if (al_equal(tm_op, "trap")) {
          const auto user_p = (al_is_pair(targs) && al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(al_head(targs))), "user"));
          const auto tneed = al_if(al_truthy(user_p), [&]() { return xa_be_a64_max2(int64_t{0}, al_fx_sub(xa_list_len(targs), int64_t{1})); }, [&]() { return int64_t{0}; });
          const auto cm2 = al_if(al_truthy(user_p), [&]() { return xa_be_a64_call_use_put(cm1, "rt_b_error", int64_t{3}); }, [&]() { return cm1; });
          return xa_be_a64_scan_fn_all(
            blks,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            fn_lbl_map,
            xa_be_a64_max2(mx1, tneed),
            al_or(hc1, [&]() -> AlVal { return user_p; }),
            hsw,
            hfp1,
            um2,
            cm2
          );
        } else {
          return xa_be_a64_scan_fn_all(
            blks,
            al_fx_add(i, int64_t{1}),
            n,
            valtbl,
            fn_lbl_map,
            mx1,
            hc1,
            hsw,
            hfp1,
            um2,
            cm1
          );
        }
      } else if ((tc0 == int64_t{115}) && al_equal(tm_op, "switch")) {
        return xa_be_a64_scan_fn_all(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx1,
          hc1,
          true,
          hfp1,
          um2,
          cm1
        );
      } else if ((tc0 == int64_t{104}) && al_equal(tm_op, "h.catch-ret")) {
        return xa_be_a64_scan_fn_all(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx1,
          true,
          hsw,
          hfp1,
          um2,
          xa_be_a64_call_use_put(cm1, "rt_arena_unwind_to", int64_t{3})
        );
      } else {
        return xa_be_a64_scan_fn_all(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          valtbl,
          fn_lbl_map,
          mx1,
          hc1,
          hsw,
          hfp1,
          um2,
          cm1
        );
      }
    }
  }
}

/// Scan `ir` for every `[x29, #off]` stack slot read and candidate non-GC store offsets; returns `'bail` if `x29` escapes.
[[nodiscard]] AlVal xa_be_a64_dss_scan(auto xs, auto gc_floor, auto safe_slot_min, auto used_m, auto cands) {
  if (al_is_null(xs)) {
    return al_cons(used_m, cands);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
        const auto off = al_nth(int64_t{3}, ins);
        return xa_be_a64_dss_scan(
          al_tail(xs),
          gc_floor,
          safe_slot_min,
          al_put(al_put(used_m, off, true), (off & int64_t{-8}), true),
          cands
        );
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("ldur-q"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
        const auto off = al_nth(int64_t{3}, ins);
        return xa_be_a64_dss_scan(
          al_tail(xs),
          gc_floor,
          safe_slot_min,
          al_put(al_put(used_m, off, true), al_fx_add(off, int64_t{8}), true),
          cands
        );
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("ldp-d-off"))) {
      if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
        const auto off = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
        return xa_be_a64_dss_scan(
          al_tail(xs),
          gc_floor,
          safe_slot_min,
          al_put(al_put(used_m, off, true), al_fx_add(off, int64_t{8}), true),
          cands
        );
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("ldp-q-off"))) {
      if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
        const auto off = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{16});
        return xa_be_a64_dss_scan(
          al_tail(xs),
          gc_floor,
          safe_slot_min,
          al_put(al_put(al_put(al_put(used_m, off, true), al_fx_add(off, int64_t{8}), true), al_fx_add(off, int64_t{16}), true), al_fx_add(off, int64_t{24}), true),
          cands
        );
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stur-s"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
        (al_nth(int64_t{3}, ins) < gc_floor) &&
        (al_nth(int64_t{3}, ins) >= safe_slot_min)) {
        return xa_be_a64_dss_scan(
          al_tail(xs),
          gc_floor,
          safe_slot_min,
          used_m,
          al_cons(al_nth(int64_t{3}, ins), cands)
        );
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("stur-q"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
        (al_fx_add(al_nth(int64_t{3}, ins), int64_t{8}) < gc_floor) &&
        (al_nth(int64_t{3}, ins) >= safe_slot_min)) {
        return xa_be_a64_dss_scan(
          al_tail(xs),
          gc_floor,
          safe_slot_min,
          used_m,
          al_cons(al_cons(al_sym("q"), al_nth(int64_t{3}, ins)), cands)
        );
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
        return al_sym("bail");
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
        al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
        return al_sym("bail");
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
      if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
        (!(al_equal(al_nth(int64_t{1}, ins), int64_t{31})))) {
        return al_sym("bail");
      } else {
        return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
      }
    } else {
      return xa_be_a64_dss_scan(al_tail(xs), gc_floor, safe_slot_min, used_m, cands);
    }
  }
}

/// Check whether any candidate non-GC store offset recorded by `dss-scan` is absent from `used-m`.
[[nodiscard]] AlVal xa_be_a64_dss_any_dead_p(auto cands, auto used_m) {
  if (al_is_null(cands)) {
    return nullptr;
  } else {
    const auto c = al_head(cands);
    if (al_is_pair(c)) {
      const auto off = al_tail(c);
      if ((!(al_has(used_m, off))) && (!(al_has(used_m, al_fx_add(off, int64_t{8}))))) {
        return true;
      } else {
        return xa_be_a64_dss_any_dead_p(al_tail(cands), used_m);
      }
    } else if ((!(al_has(used_m, c))) && (!(al_has(used_m, (c & int64_t{-8}))))) {
      return true;
    } else {
      return xa_be_a64_dss_any_dead_p(al_tail(cands), used_m);
    }
  }
}

/// Filter out single-slot stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`) with zero reads.
[[nodiscard]] AlVal xa_be_a64_dss_filter(auto xs, auto gc_floor, auto safe_slot_min, auto used_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("stur-x")) ||
        al_eq(op, al_sym("stur-w")) ||
        al_eq(op, al_sym("stur-h")) ||
        al_eq(op, al_sym("stur-b")) ||
        al_eq(op, al_sym("stur-d")) ||
        al_eq(op, al_sym("stur-s"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      const auto off = al_nth(int64_t{3}, ins);
      if ((off < gc_floor) &&
        (off >= safe_slot_min) &&
        (!(al_has(used_m, off))) &&
        (!(al_has(used_m, (off & int64_t{-8}))))) {
        return xa_be_a64_dss_filter(al_tail(xs), gc_floor, safe_slot_min, used_m, acc);
      } else {
        return xa_be_a64_dss_filter(al_tail(xs), gc_floor, safe_slot_min, used_m, al_cons(ins, acc));
      }
    } else if (al_eq(op, al_sym("stur-q")) && al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
      const auto off = al_nth(int64_t{3}, ins);
      if ((off < gc_floor) &&
        (al_fx_add(off, int64_t{8}) < gc_floor) &&
        (off >= safe_slot_min) &&
        (!(al_has(used_m, off))) &&
        (!(al_has(used_m, al_fx_add(off, int64_t{8}))))) {
        return xa_be_a64_dss_filter(al_tail(xs), gc_floor, safe_slot_min, used_m, acc);
      } else {
        return xa_be_a64_dss_filter(al_tail(xs), gc_floor, safe_slot_min, used_m, al_cons(ins, acc));
      }
    } else {
      return xa_be_a64_dss_filter(al_tail(xs), gc_floor, safe_slot_min, used_m, al_cons(ins, acc));
    }
  }
}

/// Eliminate dead writes to unread non-GC raw/scratch stack slots below `gc-floor` (zero IR allocation when none exist).
[[nodiscard]] AlVal xa_be_a64_dead_slot_stores(auto ir, auto fr, auto safe_slot_min, auto has_fp_get_p) {
  const auto gc_floor = al_if(al_truthy(xa_be_a64_fr_counted_p(fr)), [&]() { return al_fx_sub(int64_t{-8}, al_fx_mul(int64_t{8}, xa_be_a64_fr_n_tot(fr))); }, [&]() { return int64_t{-8}; });
  if (al_is_null(ir) ||
    al_truthy(has_fp_get_p) ||
    al_truthy(xa_be_a64_fr_frameless_p(fr)) ||
    (safe_slot_min >= gc_floor) ||
    (al_fx_sub(int64_t{0}, xa_be_a64_fr_tot_below(fr)) >= gc_floor)) {
    return ir;
  } else {
    const auto sc = xa_be_a64_dss_scan(ir, gc_floor, safe_slot_min, AlMap{}, nullptr);
    if (al_eq(sc, al_sym("bail")) ||
      al_is_null(al_tail(sc)) ||
      (!(al_truthy(xa_be_a64_dss_any_dead_p(al_tail(sc), al_head(sc)))))) {
      return ir;
    } else {
      return xa_be_a64_dss_filter(ir, gc_floor, safe_slot_min, al_head(sc), nullptr);
    }
  }
}

/// Build `(list cs-pairs cs-off-m cs-mask)` for callee-saved GPRs in `x19..x25` with canonical offsets in `[-248, -8]`.
[[nodiscard]] AlVal xa_be_a64_rcs_build_saved(auto raw_offs, auto pairs, auto off_m, auto mask) {
  if (al_is_null(raw_offs)) {
    return al_list(al_reverse(pairs), off_m, mask);
  } else {
    const auto p = al_head(raw_offs);
    const auto gid = xa_be_a64_gpr_id(al_head(p));
    const auto off = al_tail(p);
    if ((gid >= int64_t{19}) &&
      (gid <= int64_t{25}) &&
      (off >= int64_t{-248}) &&
      (off <= int64_t{-8}) &&
      ((off & int64_t{7}) == int64_t{0})) {
      return xa_be_a64_rcs_build_saved(
        al_tail(raw_offs),
        al_cons(al_cons(gid, off), pairs),
        al_put(off_m, off, gid),
        (mask | al_shl(int64_t{1}, gid))
      );
    } else {
      return xa_be_a64_rcs_build_saved(al_tail(raw_offs), pairs, off_m, mask);
    }
  }
}

/// Verify `op` is handled by `xa-be-a64-rcs-subst-ins` so remapping never misses a GPR operand.
[[nodiscard]] AlVal xa_be_a64_rcs_known_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-ishst")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("wfi")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-str-x")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("scvtf-dx")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("crc32cb")) || al_equal(xar_case_k, al_sym("crc32ch")) || al_equal(xar_case_k, al_sym("crc32cw")) || al_equal(xar_case_k, al_sym("crc32cx")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-gpr")) || al_equal(xar_case_k, al_sym("v-dup-elt")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Verify every reference to a candidate callee-saved slot is strictly its canonical save/restore and check for
/// catch-handler `adr-lbl`, escaping `x29`, syscalls, or unknown ops; returns `(cons ok-p has-real-call-p)`.
[[nodiscard]] AlVal xa_be_a64_rcs_check(auto xs, auto cs_off_m, auto has_call) {
  if (al_is_null(xs)) {
    return al_cons(true, has_call);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (!al_truthy(xa_be_a64_rcs_known_op_p(op))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("adr-lbl"))) {
        if (al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("blr"))) {
        return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, true);
      } else if (al_equal(xar_case_k, al_sym("bl"))) {
        const auto is_trap = al_and(
          xa_be_a64_peep_noreturn_trap_p(al_nth(int64_t{1}, ins)),
          [&]() -> AlVal {
            return (al_is_pair(al_tail(xs)) && al_eq(al_head(al_head(al_tail(xs))), al_sym("brk")));
          }
        );
        return xa_be_a64_rcs_check(
          al_tail(xs),
          cs_off_m,
          al_or(has_call, [&]() -> AlVal { return (!al_truthy(is_trap)); })
        );
      } else if (al_equal(xar_case_k, al_sym("stp-pre"))) {
        if (al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))) {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_equal(xar_case_k, al_sym("ldp-post"))) {
        if (al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        } else {
          return al_cons(nullptr, nullptr);
        }
      } else if (al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("ldur-x"))) {
        if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          al_has(cs_off_m, al_nth(int64_t{3}, ins))) {
          if (al_equal(al_nth(int64_t{1}, ins), al_get(cs_off_m, al_nth(int64_t{3}, ins)))) {
            return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
          } else {
            return al_cons(nullptr, nullptr);
          }
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off"))) {
        if (al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
          const auto o1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
          const auto o2 = al_fx_add(o1, int64_t{8});
          const auto ok1 = ((!(al_has(cs_off_m, o1))) || al_equal(al_nth(int64_t{1}, ins), al_get(cs_off_m, o1)));
          const auto ok2 = ((!(al_has(cs_off_m, o2))) || al_equal(al_nth(int64_t{2}, ins), al_get(cs_off_m, o2)));
          if (al_truthy(ok1) && al_truthy(ok2)) {
            return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
          } else {
            return al_cons(nullptr, nullptr);
          }
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("stur-s"))) {
        if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          al_has(cs_off_m, (al_nth(int64_t{3}, ins) & int64_t{-8}))) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
        if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          (al_has(cs_off_m, al_nth(int64_t{3}, ins)) ||
            al_has(cs_off_m, al_fx_add(al_nth(int64_t{3}, ins), int64_t{8})))) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off"))) {
        if (al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
          al_truthy([&]() -> AlVal {
            const auto o1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
            return (al_has(cs_off_m, o1) || al_has(cs_off_m, al_fx_add(o1, int64_t{8})));
          }())) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
        if (al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
          al_truthy([&]() -> AlVal {
            const auto o1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{16});
            return (al_has(cs_off_m, o1) ||
              al_has(cs_off_m, al_fx_add(o1, int64_t{8})) ||
              al_has(cs_off_m, al_fx_add(o1, int64_t{16})) ||
              al_has(cs_off_m, al_fx_add(o1, int64_t{24})));
          }())) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
        if (al_equal(al_nth(int64_t{2}, ins), int64_t{29})) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
        if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) ||
          al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
        if (al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
          (!(al_equal(al_nth(int64_t{1}, ins), int64_t{31})))) {
          return al_cons(nullptr, nullptr);
        } else {
          return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
        }
      } else {
        return xa_be_a64_rcs_check(al_tail(xs), cs_off_m, has_call);
      }
    }
  }
}

/// Strip canonical saves/restores for candidate slots in `off-m`, splitting mixed `stp-off`/`ldp-off` pairs.
[[nodiscard]] AlVal xa_be_a64_rcs_mask_sr(auto xs, auto off_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("ldur-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_has(off_m, al_nth(int64_t{3}, ins))) {
      return xa_be_a64_rcs_mask_sr(al_tail(xs), off_m, acc);
    } else if ((al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("ldp-off"))) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      const auto o1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto o2 = al_fx_add(o1, int64_t{8});
      const auto h1 = al_has(off_m, o1);
      const auto h2 = al_has(off_m, o2);
      const auto sop = (al_eq(op, al_sym("stp-off")) ? al_sym("stur-x") : al_sym("ldur-x"));
      if (al_truthy(h1) && al_truthy(h2)) {
        return xa_be_a64_rcs_mask_sr(al_tail(xs), off_m, acc);
      } else if (al_truthy(h1)) {
        return xa_be_a64_rcs_mask_sr(
          al_tail(xs),
          off_m,
          al_cons(al_list(sop, al_nth(int64_t{2}, ins), int64_t{29}, o2), acc)
        );
      } else if (al_truthy(h2)) {
        return xa_be_a64_rcs_mask_sr(
          al_tail(xs),
          off_m,
          al_cons(al_list(sop, al_nth(int64_t{1}, ins), int64_t{29}, o1), acc)
        );
      } else {
        return xa_be_a64_rcs_mask_sr(al_tail(xs), off_m, al_cons(ins, acc));
      }
    } else {
      return xa_be_a64_rcs_mask_sr(al_tail(xs), off_m, al_cons(ins, acc));
    }
  }
}

/// Partition masked IR into basic blocks for callee-saved interference liveness (excluding `cs-mask` from `ret` exits).
/// When `raw-mv-p` is true, `(ret)` keeps `x1..x7` live even after `(str-x 31 28 224)`.
[[nodiscard]] AlVal xa_be_a64_rcs_split_blks_ex(auto xs, auto bid, auto cur_rev, auto cur_nonlbl, auto seen_clr, auto buse, auto bdef, auto cs_mask, auto call_use_m, auto raw_mv_p, auto lbl_m, auto acc) {
  if (al_is_null(xs)) {
    const auto acc1 = al_if(al_is_null(cur_rev), [&]() { return acc; }, [&]() { return al_cons(al_list(bid, cur_rev, buse, bdef, nullptr, int64_t{536870911}, nullptr), acc); });
    return al_cons(acc1, lbl_m);
  } else {
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto l = al_nth(int64_t{1}, ins);
      if (al_truthy(cur_nonlbl)) {
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_be_a64_rcs_split_blks_ex(
          r1,
          nbid,
          al_list(ins),
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          cs_mask,
          call_use_m,
          raw_mv_p,
          al_put(lbl_m, l, nbid),
          al_cons(al_list(bid, cur_rev, buse, bdef, nullptr, int64_t{0}, true), acc)
        );
      } else {
        return xa_be_a64_rcs_split_blks_ex(
          r1,
          bid,
          al_cons(ins, cur_rev),
          nullptr,
          seen_clr,
          buse,
          bdef,
          cs_mask,
          call_use_m,
          raw_mv_p,
          al_put(lbl_m, l, bid),
          acc
        );
      }
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      return xa_be_a64_rcs_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        cs_mask,
        call_use_m,
        raw_mv_p,
        lbl_m,
        al_cons(al_list(
          bid,
          al_cons(ins, cur_rev),
          buse,
          bdef,
          al_list(al_nth(int64_t{1}, ins)),
          int64_t{0},
          nullptr
        ), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{469766143}, int64_t{469762049}, call_use_m);
      const auto buse1 = (buse | ((ud & int64_t{536870911}) & (int64_t{536870911} ^ bdef)));
      const auto tgt = [&]() -> AlVal {
        if (al_eq(op, al_sym("tbz")) ||
          al_eq(op, al_sym("tbz-far")) ||
          al_eq(op, al_sym("tbnz")) ||
          al_eq(op, al_sym("tbnz-far"))) {
          return al_nth(int64_t{3}, ins);
        } else {
          return al_nth(int64_t{2}, ins);
        }
      }();
      return xa_be_a64_rcs_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        cs_mask,
        call_use_m,
        raw_mv_p,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse1, bdef, al_list(tgt), int64_t{0}, true), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("ret"))) {
      const auto ex = (((al_truthy(seen_clr) && (!al_truthy(raw_mv_p))) ? int64_t{536346625} : int64_t{536346879}) & (int64_t{536870911} ^ cs_mask));
      return xa_be_a64_rcs_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        cs_mask,
        call_use_m,
        raw_mv_p,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse, bdef, nullptr, ex, nullptr), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("brk"))) {
      return xa_be_a64_rcs_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        cs_mask,
        call_use_m,
        raw_mv_p,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse, bdef, nullptr, int64_t{0}, nullptr), acc)
      );
    } else if (al_equal(xar_case_k, al_sym("br"))) {
      const auto u = xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins));
      const auto buse1 = (buse | (u & (int64_t{536870911} ^ bdef)));
      return xa_be_a64_rcs_split_blks_ex(
        r1,
        al_fx_add(bid, int64_t{1}),
        nullptr,
        nullptr,
        nullptr,
        int64_t{0},
        int64_t{0},
        cs_mask,
        call_use_m,
        raw_mv_p,
        lbl_m,
        al_cons(al_list(bid, al_cons(ins, cur_rev), buse1, bdef, nullptr, int64_t{536870911}, nullptr), acc)
      );
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{469766143}, int64_t{469762049}, call_use_m);
      const auto u = (ud & int64_t{536870911});
      const auto d = al_shr(ud, int64_t{29});
      const auto buse1 = (buse | (u & (int64_t{536870911} ^ bdef)));
      const auto bdef1 = (bdef | d);
      const auto sc1 = [&]() -> AlVal {
        if (al_eq(op, al_sym("str-x")) &&
          al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
          al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
          return al_equal(al_nth(int64_t{1}, ins), int64_t{31});
        } else if (al_eq(op, al_sym("bl")) || al_eq(op, al_sym("blr"))) {
          return nullptr;
        } else {
          return seen_clr;
        }
      }();
      return xa_be_a64_rcs_split_blks_ex(
        r1,
        bid,
        al_cons(ins, cur_rev),
        true,
        sc1,
        buse1,
        bdef1,
        cs_mask,
        call_use_m,
        raw_mv_p,
        lbl_m,
        acc
      );
    }
  }
}

/// Legacy wrapper for `xa-be-a64-rcs-split-blks-ex` (`raw-mv-p = nil`).
[[nodiscard]] AlVal xa_be_a64_rcs_split_blks(auto xs, auto bid, auto cur_rev, auto cur_nonlbl, auto seen_clr, auto buse, auto bdef, auto cs_mask, auto call_use_m, auto lbl_m, auto acc) {
  return xa_be_a64_rcs_split_blks_ex(
    xs,
    bid,
    cur_rev,
    cur_nonlbl,
    seen_clr,
    buse,
    bdef,
    cs_mask,
    call_use_m,
    nullptr,
    lbl_m,
    acc
  );
}

/// Compute block `live-out` for callee-saved interference (masking out `cs-mask` on external tailcall exits).
[[nodiscard]] AlVal xa_be_a64_rcs_blk_live_out(auto succ_lbls, auto exit_live, auto ft_p, auto next_bid, auto lbl_m, auto lin_m, auto cs_mask, auto call_use_m) {
  const auto m0 = [&]() -> AlVal {
    if (al_truthy(ft_p)) {
      const auto v = al_get(lin_m, next_bid);
      return (exit_live | al_if(al_is_null(v), [&]() { return int64_t{0}; }, [&]() { return v; }));
    } else {
      return exit_live;
    }
  }();
  if (al_is_null(succ_lbls)) {
    return m0;
  } else {
    const auto l = al_head(succ_lbls);
    const auto tbid = al_get(lbl_m, l);
    if (!al_is_null(tbid)) {
      const auto v = al_get(lin_m, tbid);
      return (m0 | al_if(al_is_null(v), [&]() { return int64_t{0}; }, [&]() { return v; }));
    } else if (al_truthy(xa_be_a64_peep_noreturn_trap_p(l))) {
      return (m0 | int64_t{469762049});
    } else if ((!al_is_null(call_use_m)) && al_has(call_use_m, l)) {
      const auto v = al_get(call_use_m, l);
      return (m0 | ((int64_t{536346624} | al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; })) & (int64_t{536870911} ^ cs_mask)));
    } else {
      return (m0 | (int64_t{536870911} & (int64_t{536870911} ^ cs_mask)));
    }
  }
}

/// Perform one backward sweep updating `lin-m` for callee-saved interference liveness.
[[nodiscard]] AlVal xa_be_a64_rcs_live_sweep(auto rev_blks, auto lbl_m, auto lin_m, auto cs_mask, auto call_use_m, auto changed) {
  if (al_is_null(rev_blks)) {
    return al_cons(changed, lin_m);
  } else {
    const auto blk = al_head(rev_blks);
    const auto bid = al_nth(int64_t{0}, blk);
    const auto bu = al_nth(int64_t{2}, blk);
    const auto bd = al_nth(int64_t{3}, blk);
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
    const auto nlin = ((lout & (int64_t{536870911} ^ bd)) | bu);
    const auto old = al_get(lin_m, bid);
    if ((!al_is_null(old)) && (old == nlin)) {
      return xa_be_a64_rcs_live_sweep(al_tail(rev_blks), lbl_m, lin_m, cs_mask, call_use_m, changed);
    } else {
      return xa_be_a64_rcs_live_sweep(
        al_tail(rev_blks),
        lbl_m,
        al_put(lin_m, bid, nlin),
        cs_mask,
        call_use_m,
        true
      );
    }
  }
}

/// Solve exact 29-bit liveness for callee-saved remapping; returns nil if fixed point exceeds `iters`.
[[nodiscard]] AlVal xa_be_a64_rcs_live_solve(auto rev_blks, auto lbl_m, auto lin_m, auto cs_mask, auto call_use_m, auto iters) {
  if (iters <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_be_a64_rcs_live_sweep(rev_blks, lbl_m, lin_m, cs_mask, call_use_m, nullptr);
    if (!al_truthy(al_head(r))) {
      return al_tail(r);
    } else {
      return xa_be_a64_rcs_live_solve(
        rev_blks,
        lbl_m,
        al_tail(r),
        cs_mask,
        call_use_m,
        al_fx_sub(iters, int64_t{1})
      );
    }
  }
}

/// Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (`536870911`).
[[nodiscard]] AlVal xa_be_a64_rcs_ban_entry_live(auto cs_list, auto entry_in, auto interf) {
  if (al_is_null(cs_list)) {
    return interf;
  } else {
    const auto cs = al_head(al_head(cs_list));
    return xa_be_a64_rcs_ban_entry_live(
      al_tail(cs_list),
      entry_in,
      al_if((!((entry_in & al_shl(int64_t{1}, cs)) == int64_t{0})), [&]() { return al_put(interf, cs, int64_t{536870911}); }, [&]() { return interf; })
    );
  }
}

/// Update 29-bit GPR interference masks for each candidate `cs` at one instruction (allowing clean `mov-rr` coalescing).
[[nodiscard]] AlVal xa_be_a64_rcs_upd_interf(auto cs_list, auto ins, auto def_m, auto use_m, auto live, auto nlive, auto interf) {
  if (al_is_null(cs_list)) {
    return interf;
  } else {
    const auto cs = al_head(al_head(cs_list));
    const auto csb = al_shl(int64_t{1}, cs);
    const auto coal_p = (al_eq(al_head(ins), al_sym("mov-rr")) &&
      al_equal(al_nth(int64_t{1}, ins), cs) &&
      (!(al_equal(al_nth(int64_t{2}, ins), cs))) &&
      ((live & xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))) == int64_t{0}));
    const auto add_m = [&]() -> AlVal {
      if (al_truthy(coal_p)) {
        return (def_m | live);
      } else if (!(((def_m | (live | nlive)) & csb) == int64_t{0})) {
        return (def_m | (use_m | (live | nlive)));
      } else {
        return int64_t{0};
      }
    }();
    return xa_be_a64_rcs_upd_interf(
      al_tail(cs_list),
      ins,
      def_m,
      use_m,
      live,
      nlive,
      [&]() -> AlVal {
        if (add_m == int64_t{0}) {
          return interf;
        } else {
          const auto cur = al_get(interf, cs);
          return al_put(interf, cs, (al_if(al_is_null(cur), [&]() { return int64_t{0}; }, [&]() { return cur; }) | add_m));
        }
      }()
    );
  }
}

/// Walk one block's reversed instructions backward accumulating exact 29-bit GPR interference for `cs-list`.
[[nodiscard]] AlVal xa_be_a64_rcs_interf_blk(auto rev_insns, auto live, auto cs_list, auto call_use_m, auto interf) {
  if (al_is_null(rev_insns)) {
    return interf;
  } else {
    const auto ins = al_head(rev_insns);
    const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{469766143}, int64_t{469762049}, call_use_m);
    const auto use_m = (ud & int64_t{536870911});
    const auto def_m0 = al_shr(ud, int64_t{29});
    const auto def_m = al_if(al_eq(al_head(ins), al_sym("movk")), [&]() { return (def_m0 | xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins))); }, [&]() { return def_m0; });
    const auto nlive = ((live & (int64_t{536870911} ^ def_m0)) | use_m);
    const auto i1 = xa_be_a64_rcs_upd_interf(cs_list, ins, def_m, use_m, live, nlive, interf);
    return xa_be_a64_rcs_interf_blk(al_tail(rev_insns), nlive, cs_list, call_use_m, i1);
  }
}

/// Accumulate exact 29-bit GPR interference across all blocks in `rev-blks`.
[[nodiscard]] AlVal xa_be_a64_rcs_interf_blks(auto rev_blks, auto lbl_m, auto lin_m, auto cs_list, auto cs_mask, auto call_use_m, auto interf) {
  if (al_is_null(rev_blks)) {
    return interf;
  } else {
    const auto blk = al_head(rev_blks);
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
    const auto i1 = xa_be_a64_rcs_interf_blk(al_nth(int64_t{1}, blk), lout, cs_list, call_use_m, interf);
    return xa_be_a64_rcs_interf_blks(
      al_tail(rev_blks),
      lbl_m,
      lin_m,
      cs_list,
      cs_mask,
      call_use_m,
      i1
    );
  }
}

/// Pick the first candidate caller-saved GPR whose bit is clear in interference mask `im`, or -1.
[[nodiscard]] AlVal xa_be_a64_rcs_pick_free(auto im, auto cands) {
  if (al_is_null(cands)) {
    return int64_t{-1};
  } else if ((im & al_shl(int64_t{1}, al_head(cands))) == int64_t{0}) {
    return al_head(cands);
  } else {
    return xa_be_a64_rcs_pick_free(im, al_tail(cands));
  }
}

/// Greedily assign distinct free caller-saved GPRs from `x9..x15, x8..x0` to non-interfering callee-saved GPRs.
[[nodiscard]] AlVal xa_be_a64_rcs_assign(auto cs_list, auto interf, auto used_t, auto remap_m, auto drop_off_m) {
  if (al_is_null(cs_list)) {
    return al_cons(remap_m, drop_off_m);
  } else {
    const auto p = al_head(cs_list);
    const auto cs = al_head(p);
    const auto off = al_tail(p);
    const auto im0 = al_get(interf, cs);
    const auto im = (al_if(al_is_null(im0), [&]() { return int64_t{0}; }, [&]() { return im0; }) | used_t);
    const auto t_reg = xa_be_a64_rcs_pick_free(
      im,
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
        int64_t{1},
        int64_t{0}
      )
    );
    if (t_reg < int64_t{0}) {
      return xa_be_a64_rcs_assign(al_tail(cs_list), interf, used_t, remap_m, drop_off_m);
    } else {
      return xa_be_a64_rcs_assign(
        al_tail(cs_list),
        interf,
        (used_t | al_shl(int64_t{1}, t_reg)),
        al_put(remap_m, cs, t_reg),
        al_put(drop_off_m, off, cs)
      );
    }
  }
}

/// Lookup remapped GPR id for `r` in `remap-m`, returning `r` unchanged when unmapped.
[[nodiscard]] AlVal xa_be_a64_rcs_r(auto r, auto remap_m) {
  const auto h = al_get(remap_m, r);
  if (al_is_null(h)) {
    return r;
  } else {
    return h;
  }
}

/// Substitute every GPR operand of `ins` according to `remap-m` (returns `'drop` on self-move `(mov-rr r r)`).
[[nodiscard]] AlVal xa_be_a64_rcs_subst_ins(auto ins, auto remap_m) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-elt"))) {
    return ins;
  } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    const auto d = xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m);
    const auto s = xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m);
    if (d == s) {
      return al_sym("drop");
    } else {
      return al_list(al_sym("mov-rr"), d, s);
    }
  } else if (al_equal(xar_case_k, al_sym("blr")) || al_equal(xar_case_k, al_sym("br"))) {
    return al_list(op, xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m));
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd"))) {
    return al_list(op, xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m), al_nth(int64_t{2}, ins));
  } else if (al_equal(xar_case_k, al_sym("ccmp-i"))) {
    return al_list(
      al_sym("ccmp-i"),
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins),
      al_nth(int64_t{4}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return al_list(
      op,
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      al_nth(int64_t{2}, ins),
      al_nth(int64_t{3}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
    return al_list(
      al_sym("adr-ldr-x"),
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      al_nth(int64_t{2}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("adr-str-x"))) {
    return al_list(
      al_sym("adr-str-x"),
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      al_nth(int64_t{3}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b"))) {
    return al_list(
      op,
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m)
    );
  } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
    return al_list(op, al_nth(int64_t{1}, ins), xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m));
  } else if (al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b"))) {
    return al_list(
      op,
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      al_nth(int64_t{3}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
    return al_list(
      op,
      al_nth(int64_t{1}, ins),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      al_nth(int64_t{3}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm"))) {
    return al_list(
      op,
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      al_nth(int64_t{3}, ins),
      al_nth(int64_t{4}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("crc32cb")) || al_equal(xar_case_k, al_sym("crc32ch")) || al_equal(xar_case_k, al_sym("crc32cw")) || al_equal(xar_case_k, al_sym("crc32cx")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return al_list(
      op,
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{3}, ins), remap_m)
    );
  } else if (al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post")) || al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off"))) {
    return al_list(
      op,
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
      al_nth(int64_t{4}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return al_list(
      op,
      al_nth(int64_t{1}, ins),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
      al_nth(int64_t{4}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return al_list(
      op,
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      xa_be_a64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
      al_nth(int64_t{4}, ins)
    );
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return al_list(
      al_sym("v-dup-gpr"),
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      xa_be_a64_rcs_r(al_nth(int64_t{3}, ins), remap_m)
    );
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return al_list(
      op,
      xa_be_a64_rcs_r(al_nth(int64_t{1}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{2}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{3}, ins), remap_m),
      xa_be_a64_rcs_r(al_nth(int64_t{4}, ins), remap_m)
    );
  } else {
    return ins;
  }
}

/// Rewrite IR applying `remap-m`, dropping saves/restores in `drop-off-m`, and splitting mixed `stp-off`/`ldp-off` pairs.
[[nodiscard]] AlVal xa_be_a64_rcs_rewrite(auto xs, auto remap_m, auto drop_off_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("stur-x")) || al_eq(op, al_sym("ldur-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_has(drop_off_m, al_nth(int64_t{3}, ins))) {
      return xa_be_a64_rcs_rewrite(al_tail(xs), remap_m, drop_off_m, acc);
    } else if ((al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("ldp-off"))) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29})) {
      const auto o1 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto o2 = al_fx_add(o1, int64_t{8});
      const auto h1 = al_has(drop_off_m, o1);
      const auto h2 = al_has(drop_off_m, o2);
      const auto sop = (al_eq(op, al_sym("stp-off")) ? al_sym("stur-x") : al_sym("ldur-x"));
      if (al_truthy(h1) && al_truthy(h2)) {
        return xa_be_a64_rcs_rewrite(al_tail(xs), remap_m, drop_off_m, acc);
      } else if (al_truthy(h1)) {
        return xa_be_a64_rcs_rewrite(
          al_tail(xs),
          remap_m,
          drop_off_m,
          al_cons(xa_be_a64_rcs_subst_ins(al_list(sop, al_nth(int64_t{2}, ins), int64_t{29}, o2), remap_m), acc)
        );
      } else if (al_truthy(h2)) {
        return xa_be_a64_rcs_rewrite(
          al_tail(xs),
          remap_m,
          drop_off_m,
          al_cons(xa_be_a64_rcs_subst_ins(al_list(sop, al_nth(int64_t{1}, ins), int64_t{29}, o1), remap_m), acc)
        );
      } else {
        return xa_be_a64_rcs_rewrite(
          al_tail(xs),
          remap_m,
          drop_off_m,
          al_cons(xa_be_a64_rcs_subst_ins(ins, remap_m), acc)
        );
      }
    } else {
      const auto rw = xa_be_a64_rcs_subst_ins(ins, remap_m);
      return xa_be_a64_rcs_rewrite(
        al_tail(xs),
        remap_m,
        drop_off_m,
        al_if(al_eq(rw, al_sym("drop")), [&]() { return acc; }, [&]() { return al_cons(rw, acc); })
      );
    }
  }
}

/// Return true if `ins` touches `x29`, `x30`, or `sp` (31 in a stack-pointer slot, allowing `xzr` in value slots).
[[nodiscard]] AlVal xa_be_a64_rcs_uses_fp_sp_lr_p(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("lbl")) || al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("bl")) || al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("nop")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("dmb-oshld")) || al_equal(xar_case_k, al_sym("dmb-osh")) || al_equal(xar_case_k, al_sym("dmb-ishld")) || al_equal(xar_case_k, al_sym("dmb-ish")) || al_equal(xar_case_k, al_sym("dsb-ish")) || al_equal(xar_case_k, al_sym("dsb-sy")) || al_equal(xar_case_k, al_sym("isb")) || al_equal(xar_case_k, al_sym("yield")) || al_equal(xar_case_k, al_sym("clrex")) || al_equal(xar_case_k, al_sym("fadd-d")) || al_equal(xar_case_k, al_sym("fsub-d")) || al_equal(xar_case_k, al_sym("fmul-d")) || al_equal(xar_case_k, al_sym("fdiv-d")) || al_equal(xar_case_k, al_sym("fsqrt-d")) || al_equal(xar_case_k, al_sym("frintm-d")) || al_equal(xar_case_k, al_sym("frintp-d")) || al_equal(xar_case_k, al_sym("frintz-d")) || al_equal(xar_case_k, al_sym("fmadd-d")) || al_equal(xar_case_k, al_sym("fmsub-d")) || al_equal(xar_case_k, al_sym("fcmp-d")) || al_equal(xar_case_k, al_sym("fcsel-d")) || al_equal(xar_case_k, al_sym("fmov-dd")) || al_equal(xar_case_k, al_sym("fadd-s")) || al_equal(xar_case_k, al_sym("fsub-s")) || al_equal(xar_case_k, al_sym("fmul-s")) || al_equal(xar_case_k, al_sym("fdiv-s")) || al_equal(xar_case_k, al_sym("fsqrt-s")) || al_equal(xar_case_k, al_sym("fmadd-s")) || al_equal(xar_case_k, al_sym("fmsub-s")) || al_equal(xar_case_k, al_sym("fcmp-s")) || al_equal(xar_case_k, al_sym("fmov-ss")) || al_equal(xar_case_k, al_sym("fcvt-ds")) || al_equal(xar_case_k, al_sym("fcvt-sd")) || al_equal(xar_case_k, al_sym("fcvt-sh")) || al_equal(xar_case_k, al_sym("fcvt-hs")) || al_equal(xar_case_k, al_sym("v-fcvtl-h")) || al_equal(xar_case_k, al_sym("v-fcvtl2-h")) || al_equal(xar_case_k, al_sym("v-fcvtn-h")) || al_equal(xar_case_k, al_sym("v-fcvtn2-h")) || al_equal(xar_case_k, al_sym("cnt-8b")) || al_equal(xar_case_k, al_sym("addv-8b")) || al_equal(xar_case_k, al_sym("v-mov")) || al_equal(xar_case_k, al_sym("v-fcvtl")) || al_equal(xar_case_k, al_sym("v-fcvtl2")) || al_equal(xar_case_k, al_sym("v-sxtl")) || al_equal(xar_case_k, al_sym("v-addp-d")) || al_equal(xar_case_k, al_sym("v-faddp-d")) || al_equal(xar_case_k, al_sym("v-dup-s")) || al_equal(xar_case_k, al_sym("v-dup-d")) || al_equal(xar_case_k, al_sym("v-movi0")) || al_equal(xar_case_k, al_sym("fmov-di")) || al_equal(xar_case_k, al_sym("v-add")) || al_equal(xar_case_k, al_sym("v-sub")) || al_equal(xar_case_k, al_sym("v-mul")) || al_equal(xar_case_k, al_sym("v-mla")) || al_equal(xar_case_k, al_sym("v-smin")) || al_equal(xar_case_k, al_sym("v-smax")) || al_equal(xar_case_k, al_sym("v-cmeq")) || al_equal(xar_case_k, al_sym("v-cmgt")) || al_equal(xar_case_k, al_sym("v-fadd")) || al_equal(xar_case_k, al_sym("v-fsub")) || al_equal(xar_case_k, al_sym("v-fmul")) || al_equal(xar_case_k, al_sym("v-fdiv")) || al_equal(xar_case_k, al_sym("v-fsqrt")) || al_equal(xar_case_k, al_sym("v-fmla")) || al_equal(xar_case_k, al_sym("v-fmls")) || al_equal(xar_case_k, al_sym("v-fcmeq")) || al_equal(xar_case_k, al_sym("v-fcmgt")) || al_equal(xar_case_k, al_sym("v-orr")) || al_equal(xar_case_k, al_sym("v-and")) || al_equal(xar_case_k, al_sym("v-eor")) || al_equal(xar_case_k, al_sym("v-bsl")) || al_equal(xar_case_k, al_sym("v-rev32")) || al_equal(xar_case_k, al_sym("v-sha1c")) || al_equal(xar_case_k, al_sym("v-sha1p")) || al_equal(xar_case_k, al_sym("v-sha1m")) || al_equal(xar_case_k, al_sym("v-sha1su0")) || al_equal(xar_case_k, al_sym("v-sha1h")) || al_equal(xar_case_k, al_sym("v-sha1su1")) || al_equal(xar_case_k, al_sym("v-sha256h")) || al_equal(xar_case_k, al_sym("v-sha256h2")) || al_equal(xar_case_k, al_sym("v-sha256su0")) || al_equal(xar_case_k, al_sym("v-sha256su1")) || al_equal(xar_case_k, al_sym("v-smull-h8")) || al_equal(xar_case_k, al_sym("v-smull2-h8")) || al_equal(xar_case_k, al_sym("v-smull-s4")) || al_equal(xar_case_k, al_sym("v-smull2-s4")) || al_equal(xar_case_k, al_sym("v-addp-s4")) || al_equal(xar_case_k, al_sym("v-saddlp-s4")) || al_equal(xar_case_k, al_sym("v-sdot-s4")) || al_equal(xar_case_k, al_sym("v-ushr")) || al_equal(xar_case_k, al_sym("v-usra")) || al_equal(xar_case_k, al_sym("v-addv")) || al_equal(xar_case_k, al_sym("v-sminv")) || al_equal(xar_case_k, al_sym("v-smaxv")) || al_equal(xar_case_k, al_sym("v-dup-elt"))) {
    return nullptr;
  } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12"))) {
    return ((al_nth(int64_t{1}, ins) >= int64_t{29}) || (al_nth(int64_t{2}, ins) >= int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("add-ext")) || al_equal(xar_case_k, al_sym("sub-ext"))) {
    return ((al_nth(int64_t{1}, ins) >= int64_t{29}) ||
      (al_nth(int64_t{2}, ins) >= int64_t{29}) ||
      (al_nth(int64_t{3}, ins) == int64_t{29}) ||
      (al_nth(int64_t{3}, ins) == int64_t{30}));
  } else if (al_equal(xar_case_k, al_sym("cmp-sp")) || al_equal(xar_case_k, al_sym("stp-pre")) || al_equal(xar_case_k, al_sym("ldp-post"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x")) || al_equal(xar_case_k, al_sym("str-x")) || al_equal(xar_case_k, al_sym("stur-x")) || al_equal(xar_case_k, al_sym("str-w")) || al_equal(xar_case_k, al_sym("stur-w")) || al_equal(xar_case_k, al_sym("str-h")) || al_equal(xar_case_k, al_sym("stur-h")) || al_equal(xar_case_k, al_sym("str-b")) || al_equal(xar_case_k, al_sym("stur-b")) || al_equal(xar_case_k, al_sym("ldar-x")) || al_equal(xar_case_k, al_sym("stlr-x")) || al_equal(xar_case_k, al_sym("ldar-w")) || al_equal(xar_case_k, al_sym("stlr-w")) || al_equal(xar_case_k, al_sym("ldar-h")) || al_equal(xar_case_k, al_sym("stlr-h")) || al_equal(xar_case_k, al_sym("ldar-b")) || al_equal(xar_case_k, al_sym("stlr-b")) || al_equal(xar_case_k, al_sym("ldaxr-x")) || al_equal(xar_case_k, al_sym("ldaxr-w")) || al_equal(xar_case_k, al_sym("ldaxr-h")) || al_equal(xar_case_k, al_sym("ldaxr-b"))) {
    return ((al_nth(int64_t{1}, ins) == int64_t{29}) ||
      (al_nth(int64_t{1}, ins) == int64_t{30}) ||
      (al_nth(int64_t{2}, ins) >= int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("ldr-d")) || al_equal(xar_case_k, al_sym("ldur-d")) || al_equal(xar_case_k, al_sym("ldr-s")) || al_equal(xar_case_k, al_sym("ldur-s")) || al_equal(xar_case_k, al_sym("ldr-q")) || al_equal(xar_case_k, al_sym("ldur-q")) || al_equal(xar_case_k, al_sym("str-d")) || al_equal(xar_case_k, al_sym("stur-d")) || al_equal(xar_case_k, al_sym("str-s")) || al_equal(xar_case_k, al_sym("stur-s")) || al_equal(xar_case_k, al_sym("str-q")) || al_equal(xar_case_k, al_sym("stur-q"))) {
    return (al_nth(int64_t{2}, ins) >= int64_t{29});
  } else if (al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx")) || al_equal(xar_case_k, al_sym("str-rx")) || al_equal(xar_case_k, al_sym("str-rw")) || al_equal(xar_case_k, al_sym("str-rh")) || al_equal(xar_case_k, al_sym("str-rb"))) {
    return ((al_nth(int64_t{1}, ins) == int64_t{29}) ||
      (al_nth(int64_t{1}, ins) == int64_t{30}) ||
      (al_nth(int64_t{2}, ins) >= int64_t{29}) ||
      (al_nth(int64_t{3}, ins) >= int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("ldr-rd")) || al_equal(xar_case_k, al_sym("ldr-rs")) || al_equal(xar_case_k, al_sym("ldr-rq")) || al_equal(xar_case_k, al_sym("str-rd")) || al_equal(xar_case_k, al_sym("str-rs")) || al_equal(xar_case_k, al_sym("str-rq"))) {
    return ((al_nth(int64_t{2}, ins) >= int64_t{29}) || (al_nth(int64_t{3}, ins) >= int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("stp-off")) || al_equal(xar_case_k, al_sym("ldp-off")) || al_equal(xar_case_k, al_sym("casal-x")) || al_equal(xar_case_k, al_sym("casal-w")) || al_equal(xar_case_k, al_sym("casal-h")) || al_equal(xar_case_k, al_sym("casal-b")) || al_equal(xar_case_k, al_sym("ldaddal-x")) || al_equal(xar_case_k, al_sym("ldaddal-w")) || al_equal(xar_case_k, al_sym("ldaddal-h")) || al_equal(xar_case_k, al_sym("ldaddal-b")) || al_equal(xar_case_k, al_sym("swpal-x")) || al_equal(xar_case_k, al_sym("swpal-w")) || al_equal(xar_case_k, al_sym("swpal-h")) || al_equal(xar_case_k, al_sym("swpal-b")) || al_equal(xar_case_k, al_sym("ldsetal-x")) || al_equal(xar_case_k, al_sym("ldsetal-w")) || al_equal(xar_case_k, al_sym("ldclral-x")) || al_equal(xar_case_k, al_sym("ldclral-w"))) {
    return ((al_nth(int64_t{1}, ins) == int64_t{29}) ||
      (al_nth(int64_t{1}, ins) == int64_t{30}) ||
      (al_nth(int64_t{2}, ins) == int64_t{29}) ||
      (al_nth(int64_t{2}, ins) == int64_t{30}) ||
      (al_nth(int64_t{3}, ins) >= int64_t{29}));
  } else if (al_equal(xar_case_k, al_sym("stp-d-off")) || al_equal(xar_case_k, al_sym("ldp-d-off")) || al_equal(xar_case_k, al_sym("stp-q-off")) || al_equal(xar_case_k, al_sym("ldp-q-off"))) {
    return (al_nth(int64_t{3}, ins) >= int64_t{29});
  } else if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movk")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("br")) || al_equal(xar_case_k, al_sym("fmov-xd")) || al_equal(xar_case_k, al_sym("fmov-xs")) || al_equal(xar_case_k, al_sym("fcvtzs-xd")) || al_equal(xar_case_k, al_sym("v-umov-b")) || al_equal(xar_case_k, al_sym("v-umov-h")) || al_equal(xar_case_k, al_sym("v-umov-s")) || al_equal(xar_case_k, al_sym("v-umov-d")) || al_equal(xar_case_k, al_sym("v-smov-b")) || al_equal(xar_case_k, al_sym("v-smov-h")) || al_equal(xar_case_k, al_sym("v-smov-s"))) {
    return ((al_nth(int64_t{1}, ins) == int64_t{29}) || (al_nth(int64_t{1}, ins) == int64_t{30}));
  } else if (al_equal(xar_case_k, al_sym("blr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
    return ((al_nth(int64_t{1}, ins) == int64_t{29}) ||
      (al_nth(int64_t{1}, ins) == int64_t{30}) ||
      (al_nth(int64_t{2}, ins) == int64_t{29}) ||
      (al_nth(int64_t{2}, ins) == int64_t{30}));
  } else if (al_equal(xar_case_k, al_sym("fmov-dx")) || al_equal(xar_case_k, al_sym("fmov-sx")) || al_equal(xar_case_k, al_sym("scvtf-dx"))) {
    return ((al_nth(int64_t{2}, ins) == int64_t{29}) || (al_nth(int64_t{2}, ins) == int64_t{30}));
  } else if (al_equal(xar_case_k, al_sym("v-dup-gpr"))) {
    return ((al_nth(int64_t{3}, ins) == int64_t{29}) || (al_nth(int64_t{3}, ins) == int64_t{30}));
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("sdiv")) || al_equal(xar_case_k, al_sym("udiv")) || al_equal(xar_case_k, al_sym("udiv32")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("stlxr-x")) || al_equal(xar_case_k, al_sym("stlxr-w")) || al_equal(xar_case_k, al_sym("stlxr-h")) || al_equal(xar_case_k, al_sym("stlxr-b"))) {
    return ((al_nth(int64_t{1}, ins) == int64_t{29}) ||
      (al_nth(int64_t{1}, ins) == int64_t{30}) ||
      (al_nth(int64_t{2}, ins) == int64_t{29}) ||
      (al_nth(int64_t{2}, ins) == int64_t{30}) ||
      (al_nth(int64_t{3}, ins) == int64_t{29}) ||
      (al_nth(int64_t{3}, ins) == int64_t{30}));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return ((al_nth(int64_t{1}, ins) == int64_t{29}) ||
      (al_nth(int64_t{1}, ins) == int64_t{30}) ||
      (al_nth(int64_t{2}, ins) == int64_t{29}) ||
      (al_nth(int64_t{2}, ins) == int64_t{30}) ||
      (al_nth(int64_t{3}, ins) == int64_t{29}) ||
      (al_nth(int64_t{3}, ins) == int64_t{30}) ||
      (al_nth(int64_t{4}, ins) == int64_t{29}) ||
      (al_nth(int64_t{4}, ins) == int64_t{30}));
  } else {
    return true;
  }
}

/// Advance past optional canonical `sub sp` instructions `(sub-i|sub-i12 31 31 _)` right after `(mov-rr 29 31)`.
[[nodiscard]] AlVal xa_be_a64_rcs_skip_subsp(auto xs) {
  if (al_is_pair(xs) &&
    al_eq(al_head(al_head(xs)), al_sym("sub-i12")) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), int64_t{31}) &&
    al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{31})) {
    const auto r1 = al_tail(xs);
    if (al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("sub-i")) &&
      al_equal(al_nth(int64_t{1}, al_head(r1)), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{31})) {
      return al_tail(r1);
    } else {
      return r1;
    }
  } else if (al_is_pair(xs) &&
    al_eq(al_head(al_head(xs)), al_sym("sub-i")) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), int64_t{31}) &&
    al_equal(al_nth(int64_t{2}, al_head(xs)), int64_t{31})) {
    return al_tail(xs);
  } else {
    return xs;
  }
}

/// Check whether an uncounted leaf IR list uses `x29`/`x30`/`sp` ONLY in canonical prologue/epilogue and entry stack guard.
[[nodiscard]] AlVal xa_be_a64_rcs_can_strip_frame_p(auto xs, auto seen_pro) {
  if (al_is_null(xs)) {
    return seen_pro;
  } else {
    const auto ins = al_head(xs);
    if ((!al_truthy(seen_pro)) && al_truthy(xa_be_a64_tier2_in_p(xs))) {
      return nullptr;
    } else if (al_equal(ins, sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16}))) {
      return xa_be_a64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
    } else if ((!al_truthy(seen_pro)) &&
      al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
      const auto after_sp = xa_be_a64_rcs_skip_subsp(al_tail(al_tail(xs)));
      if (al_is_pair(after_sp) &&
        al_equal(al_head(after_sp), sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-8}))) {
        return xa_be_a64_rcs_can_strip_frame_p(al_tail(after_sp), true);
      } else {
        return nullptr;
      }
    } else if (al_truthy(seen_pro) &&
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      return xa_be_a64_rcs_can_strip_frame_p(al_tail(al_tail(xs)), true);
    } else if (al_eq(al_head(ins), al_sym("bl"))) {
      if (al_truthy(xa_be_a64_peep_noreturn_trap_p(al_nth(int64_t{1}, ins))) &&
        al_is_pair(al_tail(xs)) &&
        al_eq(al_head(al_head(al_tail(xs))), al_sym("brk"))) {
        return xa_be_a64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
      return nullptr;
    } else {
      return xa_be_a64_rcs_can_strip_frame_p(al_tail(xs), seen_pro);
    }
  }
}

/// Strip canonical uncounted prologue/epilogues, adding minimal `(stp-pre 29 30 31 -2) (mov-rr 29 31)` before any cold trap `bl`.
[[nodiscard]] AlVal xa_be_a64_rcs_strip_frame(auto xs, auto seen_pro, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    if ((!al_truthy(seen_pro)) &&
      al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
      const auto after_sp = xa_be_a64_rcs_skip_subsp(al_tail(al_tail(xs)));
      return xa_be_a64_rcs_strip_frame(al_tail(after_sp), true, acc);
    } else if (al_truthy(seen_pro) &&
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}))) {
      return xa_be_a64_rcs_strip_frame(al_tail(al_tail(xs)), true, acc);
    } else if (al_eq(al_head(ins), al_sym("bl"))) {
      return xa_be_a64_rcs_strip_frame(
        al_tail(xs),
        seen_pro,
        al_cons(ins, al_cons(sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}), al_cons(sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}), acc)))
      );
    } else {
      return xa_be_a64_rcs_strip_frame(al_tail(xs), seen_pro, al_cons(ins, acc));
    }
  }
}

/// True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `[x28 + 512..]`.
// local
[[nodiscard]] AlVal xa_be_a64_tc_ovf_noreturn_p(auto lbl) {
  return (al_is_str(lbl) &&
    (!(al_equal(lbl, "rt_err_i64_msg"))) &&
    (((al_len(lbl) > int64_t{7}) && al_equal(al_sub(lbl, int64_t{0}, int64_t{7}), "rt_err_")) ||
      al_equal(lbl, "rt_prim_oob") ||
      al_equal(lbl, "rt_prim_oob_val") ||
      al_equal(lbl, "rt_div_zero") ||
      al_equal(lbl, "rt_fx_ovf") ||
      al_equal(lbl, "rt_sb_cap_err") ||
      al_equal(lbl, "rt_sb_stack_err") ||
      al_equal(lbl, "rt_sandbox_fuel_err") ||
      al_equal(lbl, "rt_gc_oom") ||
      al_equal(lbl, "rt_fatal_str") ||
      al_equal(lbl, "rt_b_error")));
}

/// True when `ins` touches `x28` (reg 28) outside safe `[x28 + off]` loads, `[x28 + off<512]` stores, or noreturn `bl`.
// local
[[nodiscard]] AlVal xa_be_a64_tc_ovf_bad_x28_p(auto op, auto ins) {
  if (al_eq(op, al_sym("bl"))) {
    return nullptr;
  } else if (al_eq(op, al_sym("ldr-x"))) {
    return al_equal(al_nth(int64_t{1}, ins), int64_t{28});
  } else if (al_eq(op, al_sym("str-x"))) {
    return (al_equal(al_nth(int64_t{1}, ins), int64_t{28}) ||
      (al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
        (al_nth(int64_t{3}, ins) >= int64_t{512})));
  } else {
    const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{469766143}, int64_t{469762049}, nullptr);
    const auto u = (ud & int64_t{536870911});
    const auto d = al_shr(ud, int64_t{29});
    return ((!((u & int64_t{268435456}) == int64_t{0})) || (!((d & int64_t{268435456}) == int64_t{0})));
  }
}

/// Build local CFG adjacency map `lbl -> succ-lbls` for AArch64 IR acyclicity checking.
// local
[[nodiscard]] AlVal xa_be_a64_tc_ovf_cfg_build(auto xs, auto cur_lbl, auto defs, auto succs_m) {
  if (al_is_null(xs)) {
    return succs_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("lbl"))) {
      const auto nlbl = al_nth(int64_t{1}, ins);
      const auto sm1 = al_if(al_is_null(cur_lbl), [&]() { return succs_m; }, [&]() { return al_put(succs_m, cur_lbl, al_cons(nlbl, al_get(succs_m, cur_lbl))); });
      return xa_be_a64_tc_ovf_cfg_build(r1, nlbl, defs, sm1);
    } else if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far"))) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto sm1 = al_if(((!al_is_null(cur_lbl)) && al_has(defs, tgt)), [&]() { return al_put(succs_m, cur_lbl, al_cons(tgt, al_get(succs_m, cur_lbl))); }, [&]() { return succs_m; });
      return xa_be_a64_tc_ovf_cfg_build(r1, nullptr, defs, sm1);
    } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far"))) {
      const auto tgt = [&]() -> AlVal {
        if (al_eq(op, al_sym("tbz")) ||
          al_eq(op, al_sym("tbz-far")) ||
          al_eq(op, al_sym("tbnz")) ||
          al_eq(op, al_sym("tbnz-far"))) {
          return al_nth(int64_t{3}, ins);
        } else {
          return al_nth(int64_t{2}, ins);
        }
      }();
      const auto sm1 = al_if(((!al_is_null(cur_lbl)) && al_has(defs, tgt)), [&]() { return al_put(succs_m, cur_lbl, al_cons(tgt, al_get(succs_m, cur_lbl))); }, [&]() { return succs_m; });
      return xa_be_a64_tc_ovf_cfg_build(r1, cur_lbl, defs, sm1);
    } else if (al_equal(xar_case_k, al_sym("ret")) || al_equal(xar_case_k, al_sym("brk")) || al_equal(xar_case_k, al_sym("bl"))) {
      return xa_be_a64_tc_ovf_cfg_build(r1, nullptr, defs, succs_m);
    } else {
      return xa_be_a64_tc_ovf_cfg_build(r1, cur_lbl, defs, succs_m);
    }
  }
}

/// Whole-function fail-closed safety scan for AArch64 acyclic call-free direct-TC overflow-arg reads.
// local
[[nodiscard]] AlVal xa_be_a64_tc_ovf_scan(auto xs, auto defs, auto ref_lbls, auto wr_cnt, auto bad_slot, auto has_ovf) {
  if (al_is_null(xs)) {
    if (al_truthy(has_ovf)) {
      return al_list(defs, ref_lbls, wr_cnt, bad_slot);
    } else {
      return nullptr;
    }
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("blr")) || al_eq(op, al_sym("br")) || al_eq(op, al_sym("svc"))) {
      return nullptr;
    } else if (al_eq(op, al_sym("bl")) &&
      (!(al_truthy(xa_be_a64_tc_ovf_noreturn_p(al_nth(int64_t{1}, ins)))))) {
      return nullptr;
    } else if (al_truthy(xa_be_a64_tc_ovf_bad_x28_p(op, ins))) {
      return nullptr;
    } else if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_tc_ovf_scan(
        r1,
        al_put(defs, al_nth(int64_t{1}, ins), true),
        ref_lbls,
        wr_cnt,
        bad_slot,
        has_ovf
      );
    } else if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("b-far"))) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if ((!al_is_str(tgt)) ||
        al_truthy(xa_be_a64_tc_ovf_noreturn_p(tgt)) ||
        ((al_len(tgt) > int64_t{0}) && al_equal(al_sub(tgt, int64_t{0}, int64_t{1}), "."))) {
        return xa_be_a64_tc_ovf_scan(r1, defs, al_put(ref_lbls, tgt, true), wr_cnt, bad_slot, has_ovf);
      } else {
        return nullptr;
      }
    } else if (al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      const auto tgt = [&]() -> AlVal {
        if (al_eq(op, al_sym("tbz")) ||
          al_eq(op, al_sym("tbz-far")) ||
          al_eq(op, al_sym("tbnz")) ||
          al_eq(op, al_sym("tbnz-far"))) {
          return al_nth(int64_t{3}, ins);
        } else {
          return al_nth(int64_t{2}, ins);
        }
      }();
      return xa_be_a64_tc_ovf_scan(r1, defs, al_put(ref_lbls, tgt, true), wr_cnt, bad_slot, has_ovf);
    } else if (al_eq(op, al_sym("ldr-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{512})) {
      return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, true);
    } else if (al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2})) ||
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31})) ||
      al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) ||
      al_equal(ins, sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) ||
      al_equal(ins, sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16})) ||
      ((al_eq(op, al_sym("sub-i")) || al_eq(op, al_sym("sub-i12"))) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
        al_equal(al_nth(int64_t{2}, ins), int64_t{31}))) {
      return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf);
    } else if ((al_eq(op, al_sym("stp-off")) || al_eq(op, al_sym("ldp-off"))) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      (al_nth(int64_t{4}, ins) < int64_t{0})) {
      const auto d0 = al_fx_mul(al_nth(int64_t{4}, ins), int64_t{8});
      const auto bs1 = al_put(al_put(bad_slot, d0, true), al_fx_add(d0, int64_t{8}), true);
      return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bs1, has_ovf);
    } else if (al_eq(op, al_sym("stur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0})) {
      const auto disp = al_nth(int64_t{3}, ins);
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{29}) || (!((disp & int64_t{7}) == int64_t{0}))) {
        return nullptr;
      } else {
        const auto prev = al_get(wr_cnt, disp);
        return xa_be_a64_tc_ovf_scan(
          r1,
          defs,
          ref_lbls,
          al_put(wr_cnt, disp, al_if(al_is_null(prev), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(prev, int64_t{1}); })),
          bad_slot,
          has_ovf
        );
      }
    } else if (al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0})) {
      if (al_equal(al_nth(int64_t{1}, ins), int64_t{29}) ||
        (!((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0}))) {
        return nullptr;
      } else {
        return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf);
      }
    } else if (al_eq(op, al_sym("sub-i")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) > int64_t{256}) &&
      (al_nth(int64_t{3}, ins) <= int64_t{4095}) &&
      ((al_nth(int64_t{3}, ins) & int64_t{7}) == int64_t{0}) &&
      (!(al_equal(al_nth(int64_t{1}, ins), int64_t{29}))) &&
      al_is_pair(r1)) {
      const auto areg = al_nth(int64_t{1}, ins);
      const auto disp = al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins));
      const auto nx = al_head(r1);
      const auto nop = al_head(nx);
      if (al_eq(nop, al_sym("str-x")) &&
        al_equal(areg, int64_t{17}) &&
        al_equal(al_nth(int64_t{2}, nx), int64_t{17}) &&
        al_equal(al_nth(int64_t{3}, nx), int64_t{0}) &&
        (!(al_equal(al_nth(int64_t{1}, nx), int64_t{17}))) &&
        (!(al_equal(al_nth(int64_t{1}, nx), int64_t{29}))) &&
        (!(al_equal(al_nth(int64_t{1}, nx), int64_t{28})))) {
        const auto prev = al_get(wr_cnt, disp);
        return xa_be_a64_tc_ovf_scan(
          al_tail(r1),
          defs,
          ref_lbls,
          al_put(wr_cnt, disp, al_if(al_is_null(prev), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(prev, int64_t{1}); })),
          bad_slot,
          has_ovf
        );
      } else if (al_eq(nop, al_sym("ldr-x")) &&
        al_equal(al_nth(int64_t{2}, nx), areg) &&
        al_equal(al_nth(int64_t{3}, nx), int64_t{0}) &&
        (al_equal(areg, int64_t{17}) || al_equal(areg, al_nth(int64_t{1}, nx))) &&
        (!(al_equal(al_nth(int64_t{1}, nx), int64_t{29}))) &&
        (!(al_equal(al_nth(int64_t{1}, nx), int64_t{28})))) {
        return xa_be_a64_tc_ovf_scan(al_tail(r1), defs, ref_lbls, wr_cnt, bad_slot, has_ovf);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
      return nullptr;
    } else {
      return xa_be_a64_tc_ovf_scan(r1, defs, ref_lbls, wr_cnt, bad_slot, has_ovf);
    }
  }
}

/// Walk the straight-line entry dominator prefix to map single-write `[x29+disp]` overflow spill slots to `[x28+off]`.
// local
[[nodiscard]] AlVal xa_be_a64_tc_ovf_find_slots(auto xs, auto ref_lbls, auto wr_cnt, auto bad_slot, auto reg_m, auto slot_m) {
  if (al_is_null(xs)) {
    return slot_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk"))) {
      return slot_m;
    } else if (al_eq(op, al_sym("lbl")) && al_has(ref_lbls, al_nth(int64_t{1}, ins))) {
      return slot_m;
    } else if (al_eq(op, al_sym("ldr-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{512})) {
      return xa_be_a64_tc_ovf_find_slots(
        r1,
        ref_lbls,
        wr_cnt,
        bad_slot,
        al_put(reg_m, al_nth(int64_t{1}, ins), al_nth(int64_t{3}, ins)),
        slot_m
      );
    } else if (al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_has(slot_m, al_nth(int64_t{3}, ins))) {
      return xa_be_a64_tc_ovf_find_slots(
        r1,
        ref_lbls,
        wr_cnt,
        bad_slot,
        al_put(reg_m, al_nth(int64_t{1}, ins), al_get(slot_m, al_nth(int64_t{3}, ins))),
        slot_m
      );
    } else if (al_eq(op, al_sym("mov-rr"))) {
      const auto dst = al_nth(int64_t{1}, ins);
      const auto src = al_nth(int64_t{2}, ins);
      const auto rm1 = al_if(al_has(reg_m, src), [&]() { return al_put(reg_m, dst, al_get(reg_m, src)); }, [&]() { return al_del(reg_m, dst); });
      return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, rm1, slot_m);
    } else if (al_eq(op, al_sym("stur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0})) {
      const auto disp = al_nth(int64_t{3}, ins);
      const auto src = al_nth(int64_t{1}, ins);
      const auto sm1 = [&]() -> AlVal {
        if ((!(al_has(bad_slot, disp))) &&
          al_equal(al_get(wr_cnt, disp), int64_t{1}) &&
          al_has(reg_m, src)) {
          return al_put(slot_m, disp, al_get(reg_m, src));
        } else {
          return slot_m;
        }
      }();
      return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, reg_m, sm1);
    } else if (al_eq(op, al_sym("sub-i")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) > int64_t{256}) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("str-x")) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{17}) &&
      al_equal(al_nth(int64_t{3}, al_head(r1)), int64_t{0})) {
      const auto disp = al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins));
      const auto src = al_nth(int64_t{1}, al_head(r1));
      const auto sm1 = [&]() -> AlVal {
        if ((!(al_has(bad_slot, disp))) &&
          al_equal(al_get(wr_cnt, disp), int64_t{1}) &&
          al_has(reg_m, src)) {
          return al_put(slot_m, disp, al_get(reg_m, src));
        } else {
          return slot_m;
        }
      }();
      return xa_be_a64_tc_ovf_find_slots(
        al_tail(r1),
        ref_lbls,
        wr_cnt,
        bad_slot,
        al_del(reg_m, int64_t{17}),
        sm1
      );
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{469766143}, int64_t{469762049}, nullptr);
      const auto d = al_shr(ud, int64_t{29});
      if (d == int64_t{0}) {
        return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, reg_m, slot_m);
      } else {
        const auto rm1 = [&]() -> AlVal {
          if (al_is_int(al_nth(int64_t{1}, ins)) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{30}) &&
            (d == al_shl(int64_t{1}, al_nth(int64_t{1}, ins)))) {
            return al_del(reg_m, al_nth(int64_t{1}, ins));
          } else {
            return AlMap{};
          }
        }();
        return xa_be_a64_tc_ovf_find_slots(r1, ref_lbls, wr_cnt, bad_slot, rm1, slot_m);
      }
    }
  }
}

/// True when scratch `x16` is overwritten or dead before any read in `xs` (straight-line check).
// local
[[nodiscard]] AlVal xa_be_a64_x16_dead_at_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far"))) {
      return true;
    } else if (al_eq(op, al_sym("ldr-x")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      (!(al_equal(al_nth(int64_t{2}, ins), int64_t{16})))) {
      return true;
    } else if (al_eq(op, al_sym("str-x")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28})) {
      return xa_be_a64_x16_dead_at_p(al_tail(xs));
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbnz-far")) ||
      al_eq(op, al_sym("bl"))) {
      return nullptr;
    } else {
      const auto ud = xa_be_a64_peep_live_ud(ins, int64_t{469766143}, int64_t{469762049}, nullptr);
      const auto u = (ud & int64_t{536870911});
      const auto d = al_shr(ud, int64_t{29});
      if (!((u & int64_t{65536}) == int64_t{0})) {
        return nullptr;
      } else if (!((d & int64_t{65536}) == int64_t{0})) {
        return true;
      } else {
        return xa_be_a64_x16_dead_at_p(al_tail(xs));
      }
    }
  }
}

/// Drop single-write `[x28+512..] -> [x29+disp]` entry copies and rewrite every `[x29+disp]` read directly to `ldr-x rd, [x28, #off]`.
// local
[[nodiscard]] AlVal xa_be_a64_tc_ovf_rewrite(auto xs, auto slot_m, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto r1 = al_tail(xs);
    if (al_eq(op, al_sym("ldr-x")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{512}) &&
      al_is_pair(r1) &&
      al_truthy([&]() -> AlVal {
        const auto n1 = al_head(r1);
        return (al_eq(al_head(n1), al_sym("stur-x")) &&
          al_equal(al_nth(int64_t{1}, n1), int64_t{16}) &&
          al_equal(al_nth(int64_t{2}, n1), int64_t{29}) &&
          al_has(slot_m, al_nth(int64_t{3}, n1)));
      }()) &&
      al_truthy(xa_be_a64_x16_dead_at_p(al_tail(r1)))) {
      return xa_be_a64_tc_ovf_rewrite(al_tail(r1), slot_m, acc);
    } else if (al_eq(op, al_sym("ldr-x")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      (al_nth(int64_t{3}, ins) >= int64_t{512}) &&
      al_is_pair(r1) &&
      al_is_pair(al_tail(r1)) &&
      al_truthy([&]() -> AlVal {
        const auto n1 = al_head(r1);
        const auto n2 = al_head(al_tail(r1));
        return (al_eq(al_head(n1), al_sym("sub-i")) &&
          al_equal(al_nth(int64_t{1}, n1), int64_t{17}) &&
          al_equal(al_nth(int64_t{2}, n1), int64_t{29}) &&
          al_has(slot_m, al_fx_sub(int64_t{0}, al_nth(int64_t{3}, n1))) &&
          al_eq(al_head(n2), al_sym("str-x")) &&
          al_equal(al_nth(int64_t{1}, n2), int64_t{16}) &&
          al_equal(al_nth(int64_t{2}, n2), int64_t{17}) &&
          al_equal(al_nth(int64_t{3}, n2), int64_t{0}));
      }()) &&
      al_truthy(xa_be_a64_x16_dead_at_p(al_tail(al_tail(r1))))) {
      return xa_be_a64_tc_ovf_rewrite(al_tail(al_tail(r1)), slot_m, acc);
    } else if (al_eq(op, al_sym("stur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_has(slot_m, al_nth(int64_t{3}, ins))) {
      return xa_be_a64_tc_ovf_rewrite(r1, slot_m, acc);
    } else if (al_eq(op, al_sym("sub-i")) &&
      al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_has(slot_m, al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins))) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("str-x")) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{17}) &&
      al_equal(al_nth(int64_t{3}, al_head(r1)), int64_t{0})) {
      return xa_be_a64_tc_ovf_rewrite(al_tail(r1), slot_m, acc);
    } else if (al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_has(slot_m, al_nth(int64_t{3}, ins))) {
      return xa_be_a64_tc_ovf_rewrite(
        r1,
        slot_m,
        al_cons(al_list(
          al_sym("ldr-x"),
          al_nth(int64_t{1}, ins),
          int64_t{28},
          al_get(slot_m, al_nth(int64_t{3}, ins))
        ), acc)
      );
    } else if (al_eq(op, al_sym("sub-i")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      al_has(slot_m, al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins))) &&
      al_is_pair(r1) &&
      al_eq(al_head(al_head(r1)), al_sym("ldr-x")) &&
      al_equal(al_nth(int64_t{2}, al_head(r1)), al_nth(int64_t{1}, ins)) &&
      al_equal(al_nth(int64_t{3}, al_head(r1)), int64_t{0})) {
      return xa_be_a64_tc_ovf_rewrite(
        al_tail(r1),
        slot_m,
        al_cons(al_list(
          al_sym("ldr-x"),
          al_nth(int64_t{1}, al_head(r1)),
          int64_t{28},
          al_get(slot_m, al_fx_sub(int64_t{0}, al_nth(int64_t{3}, ins)))
        ), acc)
      );
    } else {
      return xa_be_a64_tc_ovf_rewrite(r1, slot_m, al_cons(ins, acc));
    }
  }
}

/// Eliminate eager `[x28+512..] -> [x29-k]` prologue copies in acyclic call-free uncounted AArch64 leaves.
[[nodiscard]] AlVal xa_be_a64_tc_ovf_leaf_fwd(auto ir) {
  if (al_is_null(ir)) {
    return ir;
  } else {
    const auto sc = xa_be_a64_tc_ovf_scan(ir, AlMap{}, AlMap{}, AlMap{}, AlMap{}, nullptr);
    if (al_is_null(sc)) {
      return ir;
    } else {
      const auto defs = al_nth(int64_t{0}, sc);
      const auto succs_m = xa_be_a64_tc_ovf_cfg_build(ir, nullptr, defs, AlMap{});
      if (!(al_truthy(xa_be_x64_tc_ovf_acyclic_p(al_map_keys(defs), AlMap{}, succs_m)))) {
        return ir;
      } else {
        const auto slot_m = xa_be_a64_tc_ovf_find_slots(
          ir,
          al_nth(int64_t{1}, sc),
          al_nth(int64_t{2}, sc),
          al_nth(int64_t{3}, sc),
          AlMap{},
          AlMap{}
        );
        if (al_len(slot_m) == int64_t{0}) {
          return ir;
        } else {
          return xa_be_a64_tc_ovf_rewrite(ir, slot_m, nullptr);
        }
      }
    }
  }
}

/// True when AArch64 IR `xs` has no `[x28+224]` loads or non-xzr stores, so `sv-nomv` stripping is 100% safe.
// local
[[nodiscard]] AlVal xa_be_a64_sv_nomv_safe_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((al_eq(op, al_sym("ldr-x")) || al_eq(op, al_sym("ldur-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224})) {
      return nullptr;
    } else if ((al_eq(op, al_sym("ldp-off")) || al_eq(op, al_sym("stp-off"))) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{28}) &&
      (al_equal(al_nth(int64_t{4}, ins), int64_t{27}) ||
        al_equal(al_nth(int64_t{4}, ins), int64_t{28}))) {
      return nullptr;
    } else if ((al_eq(op, al_sym("str-x")) || al_eq(op, al_sym("stur-x"))) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{28}) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{224}) &&
      (!(al_equal(al_nth(int64_t{1}, ins), int64_t{31})))) {
      return nullptr;
    } else {
      return xa_be_a64_sv_nomv_safe_p(al_tail(xs));
    }
  }
}

/// Drop `(str-x 31 28 224)` clears from a verified `"sv-nomv"` AArch64 function.
// local
[[nodiscard]] AlVal xa_be_a64_sv_nomv_drop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}))) {
    return xa_be_a64_sv_nomv_drop(al_tail(xs), acc);
  } else {
    return xa_be_a64_sv_nomv_drop(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Fail-closed elision of `(str-x 31 28 224)` on AArch64 functions tagged `"sv-nomv"` or `"sv-nomv-a64"`.
[[nodiscard]] AlVal xa_be_a64_strip_sv_nomv(auto ir, auto air_fn) {
  const auto attrs = xa_air_fn_attrs(air_fn);
  if (al_is_pair(ir) &&
    (al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv-a64"))) &&
    al_truthy(xa_be_a64_sv_nomv_safe_p(ir))) {
    return xa_be_a64_sv_nomv_drop(ir, nullptr);
  } else {
    return ir;
  }
}

/// True when `fn` omits return `mv_count = 0` clears (`raw-mv`, `sv-nomv`, or `sv-nomv-a64`), so it must not enter `sv-m`.
[[nodiscard]] AlVal xa_air_fn_no_sv_clear_p(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  return al_or(
    xa_air_int_fn_raw_mv_p(fn),
    [&]() -> AlVal {
      return al_or(
        xa_air_v_has_attr_p(attrs, "sv-nomv"),
        [&]() -> AlVal {
          return xa_air_v_has_attr_p(attrs, "sv-nomv-a64");
        }
      );
    }
  );
}

/// True when x86-64 IR `xs` has no `gs:[224]` reads/writes, `h.catch.enter`, or raw TC-base loads.
// local
[[nodiscard]] AlVal xa_be_x64_sv_nomv_safe_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if ((op == int64_t{70}) &&
      ((al_nth(int64_t{2}, ins) == int64_t{224}) || (al_nth(int64_t{2}, ins) == int64_t{0}))) {
      return nullptr;
    } else if ((op == int64_t{71}) &&
      ((al_nth(int64_t{1}, ins) == int64_t{224}) || (al_nth(int64_t{1}, ins) == int64_t{208}))) {
      return nullptr;
    } else {
      return xa_be_x64_sv_nomv_safe_p(al_tail(xs));
    }
  }
}

/// Drop `(150 224 0)` clears from a verified `"sv-nomv"` x86-64 function.
// local
[[nodiscard]] AlVal xa_be_x64_sv_nomv_drop(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), sexp(int64_t{150}, int64_t{224}, int64_t{0}))) {
    return xa_be_x64_sv_nomv_drop(al_tail(xs), acc);
  } else {
    return xa_be_x64_sv_nomv_drop(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Fail-closed elision of `(150 224 0)` on x86-64 functions tagged `"sv-nomv"`.
[[nodiscard]] AlVal xa_be_x64_strip_sv_nomv(auto ir, auto air_fn) {
  if (al_is_pair(ir) &&
    al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "sv-nomv")) &&
    al_truthy(xa_be_x64_sv_nomv_safe_p(ir))) {
    return xa_be_x64_sv_nomv_drop(ir, nullptr);
  } else {
    return ir;
  }
}

/// Mark every `'imm-sym` operand inside `ops` (recursing into `blk-ref`/`sw-arm`) as escaped in `bad-m`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_esc_ops(auto ops, auto bad_m) {
  if (al_is_null(ops)) {
    return bad_m;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return al_head(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("imm-sym"))) {
      return xa_air_ipa_svnm_esc_ops(
        al_tail(ops),
        al_put(bad_m, al_str(al_nth(int64_t{1}, op)), true)
      );
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_air_ipa_svnm_esc_ops(xa_append_fast(al_nth(int64_t{2}, op), al_tail(ops)), bad_m);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_air_ipa_svnm_esc_ops(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), bad_m);
    } else {
      return xa_air_ipa_svnm_esc_ops(al_tail(ops), bad_m);
    }
  }
}

/// True when `blks[i..n)` contains zero `h.catch.enter` ops and only single-value `ret` / direct `tailcall` exits.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_body_ok_p(auto blks, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    if (!(al_truthy(xa_air_ipa_svnm_insts_ok_p(insts, int64_t{0}, al_len(insts))))) {
      return nullptr;
    } else {
      const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
      if (al_equal(top, "tailcall.clo") ||
        al_equal(top, "tailcall.rt") ||
        al_equal(top, "h.catch-ret")) {
        return nullptr;
      } else if (al_equal(top, "ret") && (xa_list_len(xa_air_term_args(tm)) > int64_t{1})) {
        return nullptr;
      } else {
        return xa_air_ipa_svnm_body_ok_p(blks, al_fx_add(i, int64_t{1}), n);
      }
    }
  }
}

/// True when `insts[i..n)` contains no `h.catch.enter` instruction.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_insts_ok_p(auto insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else if (al_equal(al_str(xa_air_inst_op(al_vec_ref(insts, i))), "h.catch.enter")) {
    return nullptr;
  } else {
    return xa_air_ipa_svnm_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when `fn` is a strictly module-private single-value candidate for `"sv-nomv"` elision.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_cand_p(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto blks = xa_air_fn_blocks(fn);
  return al_and(
    al_or(
      xa_air_v_has_attr_p(attrs, "mod-local"),
      [&]() -> AlVal {
        return (!(al_is_null(xa_air_v_get_attr(attrs, "ipa-owner"))));
      }
    ),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_air_v_has_attr_p(attrs, "entry")))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(attrs, "raw-mv")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(attrs, "var-results")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_air_v_has_attr_p(attrs, "isr")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_air_v_has_attr_p(attrs, "noguard")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv")))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_truthy(xa_air_v_has_attr_p(attrs, "sv-nomv-a64")))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (xa_list_len(xa_air_fn_rets(fn)) <= int64_t{1}),
                                            [&]() -> AlVal {
                                              return xa_air_ipa_svnm_body_ok_p(blks, int64_t{0}, al_len(blks));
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

/// Scan instructions of one block for direct calls, MV call sites, and non-callee symbol escapes.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_scan_insts(auto insts, int64_t i, int64_t n, auto cnm, auto bad_m, auto all_c) {
  if (i >= n) {
    return al_cons(bad_m, all_c);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto attrs = xa_air_inst_attrs(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u")) &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
      const auto tgt = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto mv_p = al_or(
        (xa_list_len(xa_air_inst_dsts(ins)) > int64_t{1}),
        [&]() -> AlVal {
          return al_or(
            xa_air_v_has_attr_p(attrs, "ret-guard"),
            [&]() -> AlVal {
              return xa_air_v_has_attr_p(attrs, "abi");
            }
          );
        }
      );
      const auto bm1 = xa_air_ipa_svnm_esc_ops(
        al_tail(args),
        al_if(al_truthy(mv_p), [&]() { return al_put(bad_m, tgt, true); }, [&]() { return bad_m; })
      );
      const auto ac1 = al_put(all_c, tgt, al_cons(cnm, al_get(all_c, tgt)));
      return xa_air_ipa_svnm_scan_insts(insts, al_fx_add(i, int64_t{1}), n, cnm, bm1, ac1);
    } else {
      return xa_air_ipa_svnm_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cnm,
        xa_air_ipa_svnm_esc_ops(args, bad_m),
        all_c
      );
    }
  }
}

/// Scan all blocks of `caller` recording escapes/MV sites in `bad-m`, all callers in `all-c`, and tail-callers in `tc-c`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_scan_blks(auto blks, int64_t i, int64_t n, auto cnm, auto bad_m, auto all_c, auto tc_c) {
  if (i >= n) {
    return al_list(bad_m, all_c, tc_c);
  } else {
    const auto blk = al_vec_ref(blks, i);
    const auto insts = xa_air_blk_insts(blk);
    const auto ir = xa_air_ipa_svnm_scan_insts(insts, int64_t{0}, al_len(insts), cnm, bad_m, all_c);
    const auto bm1 = al_head(ir);
    const auto ac1 = al_tail(ir);
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return xa_air_ipa_svnm_scan_blks(blks, al_fx_add(i, int64_t{1}), n, cnm, bm1, ac1, tc_c);
    } else {
      const auto top = al_str(xa_air_term_op(tm));
      const auto targs = xa_air_term_args(tm);
      const auto tattrs = xa_air_term_attrs(tm);
      if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_is_pair(targs) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
        const auto tgt = al_str(xa_air_v_op_arg1(al_head(targs)));
        const auto bad_tc = al_or(
          xa_air_v_has_attr_p(tattrs, "ret-guard"),
          [&]() -> AlVal {
            return xa_air_v_has_attr_p(tattrs, "abi");
          }
        );
        const auto bm2 = xa_air_ipa_svnm_esc_ops(
          al_tail(targs),
          al_if(al_truthy(bad_tc), [&]() { return al_put(bm1, tgt, true); }, [&]() { return bm1; })
        );
        const auto ac2 = al_put(ac1, tgt, al_cons(cnm, al_get(ac1, tgt)));
        const auto tc2 = al_put(tc_c, tgt, al_cons(cnm, al_get(tc_c, tgt)));
        return xa_air_ipa_svnm_scan_blks(blks, al_fx_add(i, int64_t{1}), n, cnm, bm2, ac2, tc2);
      } else {
        return xa_air_ipa_svnm_scan_blks(
          blks,
          al_fx_add(i, int64_t{1}),
          n,
          cnm,
          xa_air_ipa_svnm_esc_ops(targs, bm1),
          ac1,
          tc_c
        );
      }
    }
  }
}

/// Scan all module functions to collect `(bad-m all-c tc-c)` for `"sv-nomv"` analysis.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_scan_fns(auto fns, auto bad_m, auto all_c, auto tc_c) {
  if (al_is_null(fns)) {
    return al_list(bad_m, all_c, tc_c);
  } else {
    const auto fn = al_head(fns);
    const auto blks = xa_air_fn_blocks(fn);
    const auto r = xa_air_ipa_svnm_scan_blks(
      blks,
      int64_t{0},
      al_len(blks),
      xa_air_fn_name(fn),
      bad_m,
      all_c,
      tc_c
    );
    return xa_air_ipa_svnm_scan_fns(
      al_tail(fns),
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

/// True when every caller name in `cs` is present in `ok-m`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_all_in_p(auto cs, auto ok_m) {
  if (al_is_null(cs)) {
    return true;
  } else if (!(al_has(ok_m, al_head(cs)))) {
    return nullptr;
  } else {
    return xa_air_ipa_svnm_all_in_p(al_tail(cs), ok_m);
  }
}

/// One greatest-fixpoint pruning sweep over candidate names `ks` (`x64-p` enforces caller closure for non-IPA fns).
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_prune_pass(auto ks, auto ok_m, auto ipa_m, auto all_c, auto tc_c, auto x64_p, auto keep, auto chg) {
  if (al_is_null(ks)) {
    return al_list(ok_m, keep, chg);
  } else {
    const auto nm = al_head(ks);
    if (al_truthy(xa_air_ipa_svnm_all_in_p(al_get(tc_c, nm), ok_m)) &&
      ((!al_truthy(x64_p)) ||
        al_has(ipa_m, nm) ||
        al_truthy(xa_air_ipa_svnm_all_in_p(al_get(all_c, nm), ok_m)))) {
      return xa_air_ipa_svnm_prune_pass(
        al_tail(ks),
        ok_m,
        ipa_m,
        all_c,
        tc_c,
        x64_p,
        al_cons(nm, keep),
        chg
      );
    } else {
      return xa_air_ipa_svnm_prune_pass(
        al_tail(ks),
        al_del(ok_m, nm),
        ipa_m,
        all_c,
        tc_c,
        x64_p,
        keep,
        true
      );
    }
  }
}

/// Iterate greatest-fixpoint pruning until `ok-m` stabilizes.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_fixpoint(auto ks, auto ok_m, auto ipa_m, auto all_c, auto tc_c, auto x64_p) {
  const auto r = xa_air_ipa_svnm_prune_pass(ks, ok_m, ipa_m, all_c, tc_c, x64_p, nullptr, nullptr);
  if (al_truthy(al_nth(int64_t{2}, r))) {
    return xa_air_ipa_svnm_fixpoint(
      al_nth(int64_t{1}, r),
      al_nth(int64_t{0}, r),
      ipa_m,
      all_c,
      tc_c,
      x64_p
    );
  } else {
    return al_nth(int64_t{0}, r);
  }
}

/// Seed initial `(ok-m ipa-m ks)` from candidate functions not in `bad-m`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_seed(auto fns, auto bad_m, auto ok_m, auto ipa_m, auto ks) {
  if (al_is_null(fns)) {
    return al_list(ok_m, ipa_m, ks);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    if ((!(al_has(bad_m, nm))) && al_truthy(xa_air_ipa_svnm_cand_p(fn))) {
      const auto is_ipa = (!(al_is_null(xa_air_v_get_attr(xa_air_fn_attrs(fn), "ipa-owner"))));
      return xa_air_ipa_svnm_seed(
        al_tail(fns),
        bad_m,
        al_put(ok_m, nm, true),
        al_if(al_truthy(is_ipa), [&]() { return al_put(ipa_m, nm, true); }, [&]() { return ipa_m; }),
        al_cons(nm, ks)
      );
    } else {
      return xa_air_ipa_svnm_seed(al_tail(fns), bad_m, ok_m, ipa_m, ks);
    }
  }
}

/// Attach `"sv-nomv"` (both backends) or `"sv-nomv-a64"` (AArch64 only) to functions surviving in `ok-m` / `a64-m`.
// local
[[nodiscard]] AlVal xa_air_ipa_svnm_apply(auto fns, auto ok_m, auto a64_m, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto tag = [&]() -> AlVal {
      if (al_has(ok_m, nm)) {
        return "sv-nomv";
      } else if (al_has(a64_m, nm)) {
        return "sv-nomv-a64";
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(tag)) {
      return xa_air_ipa_svnm_apply(
        al_tail(fns),
        ok_m,
        a64_m,
        al_cons(xa_air_mk_fn(
          nm,
          xa_air_fn_params(fn),
          xa_air_fn_rets(fn),
          xa_air_fn_effects(fn),
          xa_air_fn_caps(fn),
          xa_air_fn_blocks(fn),
          xa_air_fn_valtbl(fn),
          xa_air_fn_valord(fn),
          xa_air_fn_blkidx(fn),
          al_cons(tag, xa_air_fn_attrs(fn))
        ), acc)
      );
    } else {
      return xa_air_ipa_svnm_apply(al_tail(fns), ok_m, a64_m, al_cons(fn, acc));
    }
  }
}

/// Whole-program conservative `"sv-nomv"` tagging: marks module-private non-escaping single-value functions
/// provably never observed by any multi-value call site so backends may elide return `mv_count = 0` clears.
[[nodiscard]] AlVal xa_air_ipa_mark_sv_nomv(auto funcs) {
  const auto sc = xa_air_ipa_svnm_scan_fns(funcs, AlMap{}, AlMap{}, AlMap{});
  const auto sd = xa_air_ipa_svnm_seed(funcs, al_nth(int64_t{0}, sc), AlMap{}, AlMap{}, nullptr);
  if (al_is_null(al_nth(int64_t{2}, sd))) {
    return funcs;
  } else {
    const auto a64_m = xa_air_ipa_svnm_fixpoint(
      al_nth(int64_t{2}, sd),
      al_nth(int64_t{0}, sd),
      al_nth(int64_t{1}, sd),
      al_nth(int64_t{1}, sc),
      al_nth(int64_t{2}, sc),
      nullptr
    );
    const auto ok0 = xa_air_ipa_svnm_fixpoint(
      al_nth(int64_t{2}, sd),
      al_nth(int64_t{0}, sd),
      al_nth(int64_t{1}, sd),
      al_nth(int64_t{1}, sc),
      al_nth(int64_t{2}, sc),
      true
    );
    const auto ok_m = xa_air_ipa_svnm_x64_clean(funcs, a64_m, ok0);
    if ((al_len(ok_m) == int64_t{0}) && (al_len(a64_m) == int64_t{0})) {
      return funcs;
    } else {
      return xa_air_ipa_svnm_apply(funcs, ok_m, a64_m, nullptr);
    }
  }
}

/// Post-liveness AArch64 callee-saved GPR remapper (`x19..x25` in uncounted frames, `x23..x25` raw saves in counted frames):
/// remaps non-interfering callee-saved GPRs into free caller-saved `x9..x15`/`x8..x0`, drops their saves/restores,
/// and recovers a 100% frameless leaf when all callee saves, calls, and frame accesses are eliminated.
/// When `raw-mv-p` is true, keeps `x1..x7` interfering with `(ret)` even after `(str-x 31 28 224)`.
[[nodiscard]] AlVal xa_be_a64_remap_callee_saved_ex(auto ir0, auto fr, auto clo_self_vids, auto has_fp_get_p, auto call_use_m, auto raw_mv_p) {
  if (al_is_null(ir0) ||
    al_truthy(xa_be_a64_fr_frameless_p(fr)) ||
    (!al_is_null(xa_be_a64_fr_prof_fid(fr))) ||
    al_truthy(xa_be_a64_fr_has_simd(fr)) ||
    (xa_be_a64_fr_alloca_base(fr) < int64_t{0}) ||
    al_truthy(has_fp_get_p)) {
    return ir0;
  } else {
    const auto counted_p = xa_be_a64_fr_counted_p(fr);
    const auto ir = al_if(al_truthy(counted_p), [&]() { return ir0; }, [&]() { return xa_be_a64_tc_ovf_leaf_fwd(ir0); });
    const auto cands = al_if(al_truthy(counted_p), [&]() { return xa_be_a64_fr_saved_rawsave(fr); }, [&]() { return xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr)); });
    if (al_is_null(cands)) {
      if ((!al_truthy(counted_p)) &&
        al_is_null(xa_be_a64_fr_saved_fpsave(fr)) &&
        al_truthy(xa_be_a64_rcs_can_strip_frame_p(ir, nullptr))) {
        return xa_be_a64_rcs_strip_frame(ir, nullptr, nullptr);
      } else {
        return ir;
      }
    } else {
      const auto sb = xa_be_a64_rcs_build_saved(cands, nullptr, AlMap{}, int64_t{0});
      const auto cs_list = al_nth(int64_t{0}, sb);
      const auto cs_off_m = al_nth(int64_t{1}, sb);
      const auto cs_mask = al_nth(int64_t{2}, sb);
      if (al_is_null(cs_list)) {
        return ir;
      } else {
        const auto chk = xa_be_a64_rcs_check(ir, cs_off_m, nullptr);
        if (!al_truthy(al_head(chk))) {
          return ir;
        } else {
          const auto has_call = al_tail(chk);
          const auto ir_m = xa_be_a64_rcs_mask_sr(ir, cs_off_m, nullptr);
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
            return ir;
          } else {
            const auto lin_m = xa_be_a64_rcs_live_solve(rev_blks, lbl_m, AlMap{}, cs_mask, call_use_m, int64_t{12});
            if (al_is_null(lin_m)) {
              return ir;
            } else {
              const auto entry_in0 = al_get(lin_m, int64_t{0});
              const auto entry_in = (al_if(al_is_null(entry_in0), [&]() { return int64_t{0}; }, [&]() { return entry_in0; }) | (al_is_pair(clo_self_vids) ? int64_t{512} : int64_t{0}));
              const auto init_i = xa_be_a64_rcs_ban_entry_live(cs_list, entry_in, AlMap{});
              const auto i0 = xa_be_a64_rcs_interf_blks(rev_blks, lbl_m, lin_m, cs_list, cs_mask, call_use_m, init_i);
              const auto asgn = xa_be_a64_rcs_assign(
                cs_list,
                i0,
                (al_is_pair(clo_self_vids) ? int64_t{512} : int64_t{0}),
                AlMap{},
                AlMap{}
              );
              const auto remap_m = al_head(asgn);
              const auto drop_off_m = al_tail(asgn);
              if (al_len(remap_m) == int64_t{0}) {
                return ir;
              } else {
                const auto ir_rw = xa_be_a64_rcs_rewrite(ir, remap_m, drop_off_m, nullptr);
                if ((!al_truthy(counted_p)) &&
                  al_is_null(xa_be_a64_fr_saved_fpsave(fr)) &&
                  (!al_truthy(has_call)) &&
                  (al_len(drop_off_m) == xa_list_len(cs_list)) &&
                  al_truthy(xa_be_a64_rcs_can_strip_frame_p(ir_rw, nullptr))) {
                  return xa_be_a64_rcs_strip_frame(ir_rw, nullptr, nullptr);
                } else {
                  return ir_rw;
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Legacy wrapper for `xa-be-a64-remap-callee-saved-ex` (`raw-mv-p = nil`).
[[nodiscard]] AlVal xa_be_a64_remap_callee_saved(auto ir, auto fr, auto clo_self_vids, auto has_fp_get_p, auto call_use_m) {
  return xa_be_a64_remap_callee_saved_ex(
    ir,
    fr,
    clo_self_vids,
    has_fp_get_p,
    call_use_m,
    nullptr
  );
}

/// Recognize a v31 pair store used only immediately after the canonical prologue's nil broadcast.
[[nodiscard]] AlVal xa_be_a64_sw_nil_quad_p(auto ins) {
  return (al_eq(al_head(ins), al_sym("stp-q-off")) &&
    al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
    al_equal(al_nth(int64_t{2}, ins), int64_t{31}) &&
    al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
    (al_nth(int64_t{4}, ins) < int64_t{0}));
}

/// Verify a contiguous `(movk 16 ...)` tail terminates in a prologue `[x29, #-off]` store of `x16`.
/// Verify that a prologue `movz`/`movk x16` (or `movz x17, #7`) feeds an immediate frame store or vector nil broadcast.
[[nodiscard]] AlVal xa_be_a64_sw_x16_pro_store_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto nx = al_head(xs);
    const auto nop = al_head(nx);
    if (al_eq(nop, al_sym("movk")) && al_equal(al_nth(int64_t{1}, nx), int64_t{16})) {
      return xa_be_a64_sw_x16_pro_store_p(al_tail(xs));
    } else if (al_eq(nop, al_sym("movz")) &&
      al_equal(al_nth(int64_t{1}, nx), int64_t{17}) &&
      al_equal(al_nth(int64_t{2}, nx), int64_t{7}) &&
      al_equal(al_nth(int64_t{3}, nx), int64_t{0})) {
      return xa_be_a64_sw_x16_pro_store_p(al_tail(xs));
    } else if (al_eq(nop, al_sym("stur-x")) &&
      (al_equal(al_nth(int64_t{1}, nx), int64_t{16}) ||
        al_equal(al_nth(int64_t{1}, nx), int64_t{17})) &&
      al_equal(al_nth(int64_t{2}, nx), int64_t{29}) &&
      (al_nth(int64_t{3}, nx) < int64_t{0})) {
      return true;
    } else if (al_eq(nop, al_sym("stp-off")) &&
      al_equal(al_nth(int64_t{3}, nx), int64_t{29}) &&
      (al_nth(int64_t{4}, nx) < int64_t{0}) &&
      (al_equal(al_nth(int64_t{1}, nx), int64_t{16}) ||
        al_equal(al_nth(int64_t{2}, nx), int64_t{16}) ||
        al_equal(al_nth(int64_t{1}, nx), int64_t{17}) ||
        al_equal(al_nth(int64_t{2}, nx), int64_t{17}))) {
      return true;
    } else if ((al_equal(nx, sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{16})) ||
        al_equal(nx, sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{17}))) &&
      al_is_pair(al_tail(xs)) &&
      al_truthy(xa_be_a64_sw_nil_quad_p(al_nth(int64_t{1}, xs)))) {
      return true;
    } else {
      return nullptr;
    }
  }
}

/// Absorb a contiguous run of vector nil stores into the same prologue as its broadcast.
[[nodiscard]] AlVal xa_be_a64_sw_take_nil_quads(auto xs, auto acc) {
  if (al_is_pair(xs) && al_truthy(xa_be_a64_sw_nil_quad_p(al_head(xs)))) {
    return xa_be_a64_sw_take_nil_quads(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return al_cons(acc, xs);
  }
}

/// Split a framed AArch64 function into `(list pre-pro pro rest spill-m)` for early-exit prologue shrink-wrapping,
/// absorbing canonical `stp/mov x29, sp/sub sp/header/callee saves/nil inits` and up to 4 initial entry-param spills.
[[nodiscard]] AlVal xa_be_a64_sw_split_pro(auto xs, auto phase, auto pre_acc, auto pro_acc, auto seen_hdr, auto pro_has_16, auto nsp, auto spill_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto xar_case_k = phase;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          if (al_eq(op, al_sym("lbl")) ||
            al_equal(ins, sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504})) ||
            al_equal(ins, sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16})) ||
            al_equal(ins, sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"))) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{0},
              al_cons(ins, pre_acc),
              pro_acc,
              seen_hdr,
              nullptr,
              nsp,
              spill_m
            );
          } else if (al_equal(ins, sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}))) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{1},
              pre_acc,
              al_cons(ins, pro_acc),
              seen_hdr,
              nullptr,
              nsp,
              spill_m
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{1}:
        {
          if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}))) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{2},
              pre_acc,
              al_cons(ins, pro_acc),
              seen_hdr,
              nullptr,
              nsp,
              spill_m
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{2}:
        {
          if (al_eq(op, al_sym("sub-i")) &&
            al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
            al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              seen_hdr,
              nullptr,
              nsp,
              spill_m
            );
          } else if (al_eq(op, al_sym("sub-i12")) &&
            al_equal(al_nth(int64_t{1}, ins), int64_t{31}) &&
            al_equal(al_nth(int64_t{2}, ins), int64_t{31})) {
            const auto r1 = al_tail(xs);
            if (al_is_pair(r1) &&
              al_eq(al_head(al_head(r1)), al_sym("sub-i")) &&
              al_equal(al_nth(int64_t{1}, al_head(r1)), int64_t{31}) &&
              al_equal(al_nth(int64_t{2}, al_head(r1)), int64_t{31})) {
              return xa_be_a64_sw_split_pro(
                al_tail(r1),
                int64_t{3},
                pre_acc,
                al_cons(al_head(r1), al_cons(ins, pro_acc)),
                seen_hdr,
                nullptr,
                nsp,
                spill_m
              );
            } else {
              return xa_be_a64_sw_split_pro(
                r1,
                int64_t{3},
                pre_acc,
                al_cons(ins, pro_acc),
                seen_hdr,
                nullptr,
                nsp,
                spill_m
              );
            }
          } else if (al_eq(op, al_sym("movz")) &&
            al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
            al_is_pair(al_tail(xs)) &&
            al_equal(al_head(al_tail(xs)), sexp(al_sym("sub-ext"), int64_t{31}, int64_t{31}, int64_t{16}))) {
            return xa_be_a64_sw_split_pro(
              al_tail(al_tail(xs)),
              int64_t{3},
              pre_acc,
              al_cons(al_head(al_tail(xs)), al_cons(ins, pro_acc)),
              seen_hdr,
              true,
              nsp,
              spill_m
            );
          } else {
            return xa_be_a64_sw_split_pro(
              xs,
              int64_t{3},
              pre_acc,
              pro_acc,
              seen_hdr,
              nullptr,
              nsp,
              spill_m
            );
          }
        }
        case int64_t{3}:
        {
          if (al_eq(op, al_sym("stur-x")) &&
            al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
            (al_nth(int64_t{3}, ins) < int64_t{0}) &&
            al_truthy([&]() -> AlVal {
              const auto r = al_nth(int64_t{1}, ins);
              return al_or(
                (r == int64_t{31}),
                [&]() -> AlVal {
                  return al_or(
                    al_and(pro_has_16, [&]() -> AlVal { return ((r == int64_t{16}) || (r == int64_t{17})); }),
                    [&]() -> AlVal {
                      return ((r >= int64_t{19}) && (r <= int64_t{25}));
                    }
                  );
                }
              );
            }())) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              al_or(seen_hdr, [&]() -> AlVal { return al_equal(al_nth(int64_t{3}, ins), int64_t{-8}); }),
              pro_has_16,
              nsp,
              spill_m
            );
          } else if (al_eq(op, al_sym("stp-off")) &&
            al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
            (al_nth(int64_t{4}, ins) < int64_t{0}) &&
            al_truthy([&]() -> AlVal {
              const auto r1 = al_nth(int64_t{1}, ins);
              const auto r2 = al_nth(int64_t{2}, ins);
              return al_and(
                al_or(
                  (r1 == int64_t{31}),
                  [&]() -> AlVal {
                    return al_or(
                      al_and(pro_has_16, [&]() -> AlVal { return ((r1 == int64_t{16}) || (r1 == int64_t{17})); }),
                      [&]() -> AlVal {
                        return ((r1 >= int64_t{19}) && (r1 <= int64_t{25}));
                      }
                    );
                  }
                ),
                [&]() -> AlVal {
                  return al_or(
                    (r2 == int64_t{31}),
                    [&]() -> AlVal {
                      return al_or(
                        al_and(pro_has_16, [&]() -> AlVal { return ((r2 == int64_t{16}) || (r2 == int64_t{17})); }),
                        [&]() -> AlVal {
                          return ((r2 >= int64_t{19}) && (r2 <= int64_t{25}));
                        }
                      );
                    }
                  );
                }
              );
            }())) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              al_or(seen_hdr, [&]() -> AlVal { return al_equal(al_nth(int64_t{4}, ins), int64_t{-2}); }),
              pro_has_16,
              nsp,
              spill_m
            );
          } else if (al_eq(op, al_sym("stur-d")) &&
            al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
            (al_nth(int64_t{3}, ins) < int64_t{0}) &&
            (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{15})) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              seen_hdr,
              pro_has_16,
              nsp,
              spill_m
            );
          } else if (al_eq(op, al_sym("stp-d-off")) &&
            al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
            (al_nth(int64_t{4}, ins) < int64_t{0}) &&
            (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{15}) &&
            (al_nth(int64_t{2}, ins) >= int64_t{8}) &&
            (al_nth(int64_t{2}, ins) <= int64_t{15})) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              seen_hdr,
              pro_has_16,
              nsp,
              spill_m
            );
          } else if (al_truthy(seen_hdr) &&
            al_truthy(pro_has_16) &&
            (al_equal(ins, sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{16})) ||
              al_equal(ins, sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{17}))) &&
            al_is_pair(al_tail(xs)) &&
            al_truthy(xa_be_a64_sw_nil_quad_p(al_nth(int64_t{1}, xs)))) {
            const auto run = xa_be_a64_sw_take_nil_quads(al_tail(xs), al_cons(ins, pro_acc));
            return xa_be_a64_sw_split_pro(
              al_tail(run),
              int64_t{3},
              pre_acc,
              al_head(run),
              seen_hdr,
              pro_has_16,
              nsp,
              spill_m
            );
          } else if (((al_equal(al_nth(int64_t{1}, ins), int64_t{16}) &&
                (al_eq(op, al_sym("movz")) ||
                  (al_eq(op, al_sym("movk")) &&
                    al_is_pair(pro_acc) &&
                    (al_eq(al_head(al_head(pro_acc)), al_sym("movz")) ||
                      al_eq(al_head(al_head(pro_acc)), al_sym("movk"))) &&
                    al_equal(al_nth(int64_t{1}, al_head(pro_acc)), int64_t{16})))) ||
              ((!al_truthy(seen_hdr)) &&
                al_truthy(pro_has_16) &&
                al_eq(op, al_sym("movz")) &&
                al_equal(al_nth(int64_t{1}, ins), int64_t{17}) &&
                al_equal(al_nth(int64_t{2}, ins), int64_t{7}) &&
                al_equal(al_nth(int64_t{3}, ins), int64_t{0}))) &&
            al_truthy(xa_be_a64_sw_x16_pro_store_p(al_tail(xs)))) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{3},
              pre_acc,
              al_cons(ins, pro_acc),
              seen_hdr,
              true,
              nsp,
              spill_m
            );
          } else if (al_truthy(seen_hdr)) {
            return xa_be_a64_sw_split_pro(
              xs,
              int64_t{4},
              pre_acc,
              pro_acc,
              seen_hdr,
              pro_has_16,
              nsp,
              spill_m
            );
          } else {
            return nullptr;
          }
        }
        case int64_t{4}:
        {
          if ((nsp < int64_t{4}) &&
            al_eq(op, al_sym("stur-x")) &&
            al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
            (al_nth(int64_t{3}, ins) < int64_t{-8}) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{8})) {
            return xa_be_a64_sw_split_pro(
              al_tail(xs),
              int64_t{4},
              pre_acc,
              al_cons(ins, pro_acc),
              seen_hdr,
              pro_has_16,
              al_fx_add(nsp, int64_t{1}),
              (spill_m | al_shl(int64_t{1}, al_nth(int64_t{1}, ins)))
            );
          } else {
            return al_list(al_reverse(pre_acc), al_reverse(pro_acc), xs, spill_m);
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Return `(cons rmask wmask)` for a pure GPR/load/cmp instruction safe to hoist before prologue or run in an exit stub,
/// else nil (rejecting calls, stores, branches, labels, FP ops, and any `x29`/`x30`/`sp` use).
[[nodiscard]] AlVal xa_be_a64_sw_pure_info(auto ins) {
  if (al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins))) {
    return nullptr;
  } else {
    const auto op = al_head(ins);
    const auto xar_case_k = op;
    if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
      return al_cons(int64_t{0}, xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
    } else if (al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
      if (al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{2}, ins)))) {
        return nullptr;
      } else {
        return al_cons(int64_t{0}, xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
      }
    } else if (al_equal(xar_case_k, al_sym("movk"))) {
      const auto b = xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins));
      return al_cons(b, b);
    } else if (al_equal(xar_case_k, al_sym("mov-rr")) || al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x"))) {
      return al_cons(xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)), xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
    } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
      return al_cons((xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins))), xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
    } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
      return al_cons((xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins)) | (xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{4}, ins)))), xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)));
    } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0"))) {
      return al_cons(xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)), int64_t{0});
    } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
      return al_cons((xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))), int64_t{0});
    } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
      return al_cons(xa_be_a64_peep_gbit(al_nth(int64_t{3}, ins)), (xa_be_a64_peep_gbit(al_nth(int64_t{1}, ins)) | xa_be_a64_peep_gbit(al_nth(int64_t{2}, ins))));
    } else {
      return nullptr;
    }
  }
}

/// Return true for integer local labels or in-function jump-table target labels (`xjtb_*`).
[[nodiscard]] AlVal xa_be_a64_sw_in_fn_lbl_p(auto l) {
  return al_or(
    xa_be_a64_peep_local_lbl_p(l),
    [&]() -> AlVal {
      return (al_is_str(l) &&
        (al_len(l) >= int64_t{5}) &&
        al_equal(al_sub(l, int64_t{0}, int64_t{5}), "xjtb_"));
    }
  );
}

/// Extract `(list op read-reg tgt)` for an in-function conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`), else nil.
[[nodiscard]] AlVal xa_be_a64_sw_br_info(auto ins) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("bcond"))) {
    const auto t1 = al_nth(int64_t{2}, ins);
    if (al_truthy(xa_be_a64_sw_in_fn_lbl_p(t1))) {
      return al_list(op, int64_t{-1}, t1);
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
    const auto r = al_nth(int64_t{1}, ins);
    const auto t1 = al_nth(int64_t{2}, ins);
    if ((r >= int64_t{0}) && (r < int64_t{29}) && al_truthy(xa_be_a64_sw_in_fn_lbl_p(t1))) {
      return al_list(op, r, t1);
    } else {
      return nullptr;
    }
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    const auto r = al_nth(int64_t{1}, ins);
    const auto t1 = al_nth(int64_t{3}, ins);
    if ((r >= int64_t{0}) && (r < int64_t{29}) && al_truthy(xa_be_a64_sw_in_fn_lbl_p(t1))) {
      return al_list(op, r, t1);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Map source GPR `r` through active shrink-wrap rename map `ren-m`, falling back to `cs-copy-m`, else unchanged.
[[nodiscard]] AlVal xa_be_a64_sw_map_src(auto r, auto cs_copy_m, auto ren_m) {
  if ((!al_is_null(ren_m)) && al_has(ren_m, r)) {
    return al_get(ren_m, r);
  } else if ((!al_is_null(cs_copy_m)) && al_has(cs_copy_m, r)) {
    return al_get(cs_copy_m, r);
  } else {
    return r;
  }
}

/// Substitute source GPRs in a pure or conditional-branch instruction via `(cs-copy-m, ren-m)` and optionally override
/// its destination GPR with `dst-ov` (`>= 0`). Returns `'drop` for a no-op `mov-rr d d`.
[[nodiscard]] AlVal xa_be_a64_sw_subst_r6(auto ins, auto cs_copy_m, auto ren_m, auto dst_ov) {
  const auto op = al_head(ins);
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("movz")) || al_equal(xar_case_k, al_sym("movn")) || al_equal(xar_case_k, al_sym("cset")) || al_equal(xar_case_k, al_sym("adr-ldr-x")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add"))) {
    if (dst_ov >= int64_t{0}) {
      return al_cons(op, al_cons(dst_ov, al_tail(al_tail(ins))));
    } else {
      return ins;
    }
  } else if (al_equal(xar_case_k, al_sym("mov-rr"))) {
    const auto d = al_if((dst_ov >= int64_t{0}), [&]() { return dst_ov; }, [&]() { return al_nth(int64_t{1}, ins); });
    const auto s = xa_be_a64_sw_map_src(al_nth(int64_t{2}, ins), cs_copy_m, ren_m);
    if (d == s) {
      return al_sym("drop");
    } else {
      return al_list(al_sym("mov-rr"), d, s);
    }
  } else if (al_equal(xar_case_k, al_sym("mvn-r")) || al_equal(xar_case_k, al_sym("neg-r")) || al_equal(xar_case_k, al_sym("clz")) || al_equal(xar_case_k, al_sym("rbit")) || al_equal(xar_case_k, al_sym("rev")) || al_equal(xar_case_k, al_sym("rev32")) || al_equal(xar_case_k, al_sym("ror-i32")) || al_equal(xar_case_k, al_sym("ror-i64")) || al_equal(xar_case_k, al_sym("add-i")) || al_equal(xar_case_k, al_sym("sub-i")) || al_equal(xar_case_k, al_sym("add-i12")) || al_equal(xar_case_k, al_sym("sub-i12")) || al_equal(xar_case_k, al_sym("adds-i")) || al_equal(xar_case_k, al_sym("subs-i")) || al_equal(xar_case_k, al_sym("adds-i12")) || al_equal(xar_case_k, al_sym("subs-i12")) || al_equal(xar_case_k, al_sym("and-bm")) || al_equal(xar_case_k, al_sym("and-bm0")) || al_equal(xar_case_k, al_sym("orr-bm")) || al_equal(xar_case_k, al_sym("orr-bm0")) || al_equal(xar_case_k, al_sym("eor-bm")) || al_equal(xar_case_k, al_sym("eor-bm0")) || al_equal(xar_case_k, al_sym("ubfm")) || al_equal(xar_case_k, al_sym("sbfm")) || al_equal(xar_case_k, al_sym("ldr-x")) || al_equal(xar_case_k, al_sym("ldur-x")) || al_equal(xar_case_k, al_sym("ldr-w")) || al_equal(xar_case_k, al_sym("ldur-w")) || al_equal(xar_case_k, al_sym("ldrsw-x")) || al_equal(xar_case_k, al_sym("ldursw-x")) || al_equal(xar_case_k, al_sym("ldr-h")) || al_equal(xar_case_k, al_sym("ldur-h")) || al_equal(xar_case_k, al_sym("ldrsh-x")) || al_equal(xar_case_k, al_sym("ldursh-x")) || al_equal(xar_case_k, al_sym("ldr-b")) || al_equal(xar_case_k, al_sym("ldur-b")) || al_equal(xar_case_k, al_sym("ldrsb-x")) || al_equal(xar_case_k, al_sym("ldursb-x"))) {
    return al_cons(op, al_cons(al_if((dst_ov >= int64_t{0}), [&]() { return dst_ov; }, [&]() { return al_nth(int64_t{1}, ins); }), al_cons(xa_be_a64_sw_map_src(al_nth(int64_t{2}, ins), cs_copy_m, ren_m), al_tail(al_tail(al_tail(ins))))));
  } else if (al_equal(xar_case_k, al_sym("add-r")) || al_equal(xar_case_k, al_sym("sub-r")) || al_equal(xar_case_k, al_sym("adds-r")) || al_equal(xar_case_k, al_sym("subs-r")) || al_equal(xar_case_k, al_sym("add-r-lsl")) || al_equal(xar_case_k, al_sym("add-r-lsr")) || al_equal(xar_case_k, al_sym("add-r-asr")) || al_equal(xar_case_k, al_sym("sub-r-lsl")) || al_equal(xar_case_k, al_sym("sub-r-lsr")) || al_equal(xar_case_k, al_sym("sub-r-asr")) || al_equal(xar_case_k, al_sym("and-r")) || al_equal(xar_case_k, al_sym("bic-r")) || al_equal(xar_case_k, al_sym("orr-r")) || al_equal(xar_case_k, al_sym("eor-r")) || al_equal(xar_case_k, al_sym("orn-r")) || al_equal(xar_case_k, al_sym("and-r-lsl")) || al_equal(xar_case_k, al_sym("and-r-lsr")) || al_equal(xar_case_k, al_sym("and-r-asr")) || al_equal(xar_case_k, al_sym("orr-r-lsl")) || al_equal(xar_case_k, al_sym("orr-r-lsr")) || al_equal(xar_case_k, al_sym("orr-r-asr")) || al_equal(xar_case_k, al_sym("eor-r-lsl")) || al_equal(xar_case_k, al_sym("eor-r-lsr")) || al_equal(xar_case_k, al_sym("eor-r-asr")) || al_equal(xar_case_k, al_sym("mul")) || al_equal(xar_case_k, al_sym("smulh")) || al_equal(xar_case_k, al_sym("umulh")) || al_equal(xar_case_k, al_sym("lslv")) || al_equal(xar_case_k, al_sym("lsrv")) || al_equal(xar_case_k, al_sym("asrv")) || al_equal(xar_case_k, al_sym("rorv")) || al_equal(xar_case_k, al_sym("rorv32")) || al_equal(xar_case_k, al_sym("csel")) || al_equal(xar_case_k, al_sym("csinc")) || al_equal(xar_case_k, al_sym("csinv")) || al_equal(xar_case_k, al_sym("csneg")) || al_equal(xar_case_k, al_sym("ldr-rx")) || al_equal(xar_case_k, al_sym("ldr-rw")) || al_equal(xar_case_k, al_sym("ldrsw-rx")) || al_equal(xar_case_k, al_sym("ldr-rh")) || al_equal(xar_case_k, al_sym("ldrsh-rx")) || al_equal(xar_case_k, al_sym("ldr-rb")) || al_equal(xar_case_k, al_sym("ldrsb-rx"))) {
    return al_cons(op, al_cons(al_if((dst_ov >= int64_t{0}), [&]() { return dst_ov; }, [&]() { return al_nth(int64_t{1}, ins); }), al_cons(xa_be_a64_sw_map_src(al_nth(int64_t{2}, ins), cs_copy_m, ren_m), al_cons(xa_be_a64_sw_map_src(al_nth(int64_t{3}, ins), cs_copy_m, ren_m), al_tail(al_tail(al_tail(al_tail(ins))))))));
  } else if (al_equal(xar_case_k, al_sym("madd")) || al_equal(xar_case_k, al_sym("msub"))) {
    return al_list(
      op,
      al_if((dst_ov >= int64_t{0}), [&]() { return dst_ov; }, [&]() { return al_nth(int64_t{1}, ins); }),
      xa_be_a64_sw_map_src(al_nth(int64_t{2}, ins), cs_copy_m, ren_m),
      xa_be_a64_sw_map_src(al_nth(int64_t{3}, ins), cs_copy_m, ren_m),
      xa_be_a64_sw_map_src(al_nth(int64_t{4}, ins), cs_copy_m, ren_m)
    );
  } else if (al_equal(xar_case_k, al_sym("cmp-i")) || al_equal(xar_case_k, al_sym("cmn-i")) || al_equal(xar_case_k, al_sym("cmp-i12")) || al_equal(xar_case_k, al_sym("cmn-i12")) || al_equal(xar_case_k, al_sym("ccmp-i")) || al_equal(xar_case_k, al_sym("tst-bm")) || al_equal(xar_case_k, al_sym("tst-bm0")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    return al_cons(op, al_cons(xa_be_a64_sw_map_src(al_nth(int64_t{1}, ins), cs_copy_m, ren_m), al_tail(al_tail(ins))));
  } else if (al_equal(xar_case_k, al_sym("cmp-r")) || al_equal(xar_case_k, al_sym("cmp-r-asr63")) || al_equal(xar_case_k, al_sym("cmp-r-lsl")) || al_equal(xar_case_k, al_sym("cmp-r-lsr")) || al_equal(xar_case_k, al_sym("cmp-r-asr")) || al_equal(xar_case_k, al_sym("tst-r")) || al_equal(xar_case_k, al_sym("tst-r-lsl")) || al_equal(xar_case_k, al_sym("tst-r-lsr")) || al_equal(xar_case_k, al_sym("tst-r-asr"))) {
    return al_cons(op, al_cons(xa_be_a64_sw_map_src(al_nth(int64_t{1}, ins), cs_copy_m, ren_m), al_cons(xa_be_a64_sw_map_src(al_nth(int64_t{2}, ins), cs_copy_m, ren_m), al_tail(al_tail(al_tail(ins))))));
  } else if (al_equal(xar_case_k, al_sym("ldp-off"))) {
    return al_list(
      al_sym("ldp-off"),
      al_nth(int64_t{1}, ins),
      al_nth(int64_t{2}, ins),
      xa_be_a64_sw_map_src(al_nth(int64_t{3}, ins), cs_copy_m, ren_m),
      al_nth(int64_t{4}, ins)
    );
  } else {
    return ins;
  }
}

/// Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a mapping in `cs-copy-m` or `ren-m`.
[[nodiscard]] AlVal xa_be_a64_sw_cs_reads_ok_r6(auto rmask, auto cs_copy_m, auto ren_m, auto r) {
  if (r > int64_t{25}) {
    return true;
  } else if ((!((rmask & al_shl(int64_t{1}, r)) == int64_t{0})) &&
    (!(al_has(cs_copy_m, r))) &&
    (al_is_null(ren_m) || (!(al_has(ren_m, r))))) {
    return nullptr;
  } else {
    return xa_be_a64_sw_cs_reads_ok_r6(rmask, cs_copy_m, ren_m, al_fx_add(r, int64_t{1}));
  }
}

/// Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a sunk copy in `cs-copy-m`.
[[nodiscard]] AlVal xa_be_a64_sw_cs_reads_ok_p(auto rmask, auto cs_copy_m, auto r) {
  return xa_be_a64_sw_cs_reads_ok_r6(rmask, cs_copy_m, nullptr, r);
}

/// Pick the first free guaranteed-dead entry scratch GPR from `pool` (`10..15, 8`) not set in `used-m`.
[[nodiscard]] AlVal xa_be_a64_sw_pick_ren(auto pool, auto used_m) {
  if (al_is_null(pool)) {
    return int64_t{-1};
  } else if ((used_m & al_shl(int64_t{1}, al_head(pool))) == int64_t{0}) {
    return al_head(pool);
  } else {
    return xa_be_a64_sw_pick_ren(al_tail(pool), used_m);
  }
}

/// Build `(mov-rr orig-d temp-r)` restore moves for every renamed entry in `ren-m` (for framed transitions after `sunk-movs`).
[[nodiscard]] AlVal xa_be_a64_sw_ren_restores(auto ks, auto ren_m, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ks);
    return xa_be_a64_sw_ren_restores(
      al_tail(ks),
      ren_m,
      al_cons(al_list(al_sym("mov-rr"), d, al_get(ren_m, d)), acc)
    );
  }
}

/// Normalize a shrink-wrap `def1617` state (`nil` -> 0, `t` -> 1, or 2-bit mask `0..3`: bit 0 = `x16`, bit 1 = `x17`).
// local
[[nodiscard]] AlVal xa_be_a64_sw_d1617(auto d) {
  if (al_is_int(d)) {
    return d;
  } else if (al_is_null(d)) {
    return int64_t{0};
  } else {
    return int64_t{1};
  }
}

/// Check whether an instruction with read mask `rm` reads `x16` or `x17` before it has been defined in `d1617`.
// local
[[nodiscard]] AlVal xa_be_a64_sw_raw1617_p(auto rm, auto d1617) {
  const auto dm = xa_be_a64_sw_d1617(d1617);
  return ((((dm & int64_t{1}) == int64_t{0}) && (!((rm & int64_t{65536}) == int64_t{0}))) ||
    (((dm & int64_t{2}) == int64_t{0}) && (!((rm & int64_t{131072}) == int64_t{0}))));
}

/// Check whether branch read register `rr` reads `x16` or `x17` before it has been defined in `d1617`.
// local
[[nodiscard]] AlVal xa_be_a64_sw_br_raw1617_p(auto rr, auto d1617) {
  const auto dm = xa_be_a64_sw_d1617(d1617);
  return ((((dm & int64_t{1}) == int64_t{0}) && (rr == int64_t{16})) ||
    (((dm & int64_t{2}) == int64_t{0}) && (rr == int64_t{17})));
}

/// Advance 2-bit `def1617` mask after a pure instruction reading `rm` and writing `wm`.
// local
[[nodiscard]] AlVal xa_be_a64_sw_next_d1617(auto d1617, auto rm, auto wm) {
  const auto dm = xa_be_a64_sw_d1617(d1617);
  const auto b16 = ((((rm & int64_t{65536}) == int64_t{0}) && (!((wm & int64_t{65536}) == int64_t{0}))) ? int64_t{1} : int64_t{0});
  const auto b17 = ((((rm & int64_t{131072}) == int64_t{0}) && (!((wm & int64_t{131072}) == int64_t{0}))) ? int64_t{2} : int64_t{0});
  return (dm | (b16 | b17));
}

/// Fast O(1) prefix scan collecting candidate local early-exit branch targets (including across renamable pure ops
/// and at most one post-branch join label), stopping on any `pro -> pfx` RAW read of `x16` or `x17`.
[[nodiscard]] AlVal xa_be_a64_sw_prefix_cands(auto xs, auto cs_copy_m, auto def_cs_m, auto forbid_wm, auto def1617, auto seen_br, auto seen_join, auto cand_m) {
  if (al_is_null(xs)) {
    return cand_m;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto bi = xa_be_a64_sw_br_info(ins);
    if ((!al_truthy(seen_join)) &&
      al_eq(op, al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      return xa_be_a64_sw_prefix_cands(
        al_tail(xs),
        cs_copy_m,
        def_cs_m,
        forbid_wm,
        def1617,
        seen_br,
        true,
        cand_m
      );
    } else if (!al_is_null(bi)) {
      const auto rr = al_nth(int64_t{1}, bi);
      if (al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617)) ||
        ((rr >= int64_t{19}) &&
          (rr <= int64_t{25}) &&
          (!(al_has(cs_copy_m, rr))) &&
          (!(al_has(def_cs_m, rr))))) {
        return cand_m;
      } else {
        return xa_be_a64_sw_prefix_cands(
          al_tail(xs),
          cs_copy_m,
          def_cs_m,
          forbid_wm,
          def1617,
          true,
          seen_join,
          al_put(al_if(al_is_null(cand_m), [&]() { return AlMap{}; }, [&]() { return cand_m; }), al_nth(int64_t{2}, bi), true)
        );
      }
    } else if ((!al_truthy(seen_br)) &&
      (!al_truthy(seen_join)) &&
      al_eq(op, al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{7}) &&
      (!(al_has(cs_copy_m, al_nth(int64_t{1}, ins))))) {
      return xa_be_a64_sw_prefix_cands(
        al_tail(xs),
        al_put(cs_copy_m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
        def_cs_m,
        (forbid_wm | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
        def1617,
        nullptr,
        nullptr,
        cand_m
      );
    } else {
      const auto pi = xa_be_a64_sw_pure_info(ins);
      if ((!al_is_null(pi)) &&
        (!(al_truthy(xa_be_a64_sw_raw1617_p(al_head(pi), def1617)))) &&
        al_truthy(xa_be_a64_sw_cs_reads_ok_r6(al_head(pi), cs_copy_m, def_cs_m, int64_t{19}))) {
        const auto wm = al_tail(pi);
        const auto d1617 = xa_be_a64_sw_next_d1617(def1617, al_head(pi), wm);
        const auto ok_w = (((wm & forbid_wm) == int64_t{0}) ||
          ((!(al_eq(op, al_sym("movk")))) &&
            (!(al_eq(op, al_sym("ldp-off")))) &&
            (al_nth(int64_t{1}, ins) >= int64_t{0}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{25}) &&
            (!(al_has(cs_copy_m, al_nth(int64_t{1}, ins))))));
        const auto dcs1 = [&]() -> AlVal {
          if (al_truthy(ok_w) &&
            (!(wm == int64_t{0})) &&
            (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
            (al_nth(int64_t{1}, ins) <= int64_t{25})) {
            return al_put(def_cs_m, al_nth(int64_t{1}, ins), true);
          } else {
            return def_cs_m;
          }
        }();
        if (al_truthy(ok_w)) {
          return xa_be_a64_sw_prefix_cands(
            al_tail(xs),
            cs_copy_m,
            dcs1,
            forbid_wm,
            d1617,
            seen_br,
            seen_join,
            cand_m
          );
        } else {
          return cand_m;
        }
      } else {
        return cand_m;
      }
    }
  }
}

/// Parse a clean framed epilogue tail (optional inner `lbl`, optional `str xzr, [x28,#224]`, 0..8 callee restores,
/// `mov sp, x29; ldp x29, x30; ret | b ext`, or 1-hop `b L_epi`); returns `(list kind arg mvclr has-inner)` or nil.
[[nodiscard]] AlVal xa_be_a64_sw_parse_epi(auto xs, auto nrest, auto mvclr, auto has_inner, auto epi_lbl_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_eq(op, al_sym("lbl"))) {
      return xa_be_a64_sw_parse_epi(al_tail(xs), nrest, mvclr, true, epi_lbl_m);
    } else if ((!al_truthy(mvclr)) &&
      (nrest == int64_t{0}) &&
      al_equal(ins, sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}))) {
      return xa_be_a64_sw_parse_epi(al_tail(xs), nrest, true, has_inner, epi_lbl_m);
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldur-x")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25})) {
      return xa_be_a64_sw_parse_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        mvclr,
        has_inner,
        epi_lbl_m
      );
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldp-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      (al_nth(int64_t{4}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{25})) {
      return xa_be_a64_sw_parse_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        mvclr,
        has_inner,
        epi_lbl_m
      );
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldur-d")) &&
      al_equal(al_nth(int64_t{2}, ins), int64_t{29}) &&
      (al_nth(int64_t{3}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{15})) {
      return xa_be_a64_sw_parse_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        mvclr,
        has_inner,
        epi_lbl_m
      );
    } else if ((nrest < int64_t{8}) &&
      al_eq(op, al_sym("ldp-d-off")) &&
      al_equal(al_nth(int64_t{3}, ins), int64_t{29}) &&
      (al_nth(int64_t{4}, ins) < int64_t{0}) &&
      (al_nth(int64_t{1}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{15}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{8}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{15})) {
      return xa_be_a64_sw_parse_epi(
        al_tail(xs),
        al_fx_add(nrest, int64_t{1}),
        mvclr,
        has_inner,
        epi_lbl_m
      );
    } else if (al_equal(ins, sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29})) &&
      al_is_pair(al_tail(xs)) &&
      al_equal(al_nth(int64_t{1}, xs), sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2})) &&
      al_is_pair(al_tail(al_tail(xs)))) {
      const auto tm = al_nth(int64_t{2}, xs);
      const auto top = al_head(tm);
      if (al_eq(top, al_sym("ret"))) {
        return al_list(al_sym("ret"), nullptr, mvclr, has_inner);
      } else if (al_eq(top, al_sym("b")) &&
        (!al_truthy(mvclr)) &&
        (!(al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, tm)))))) {
        return al_list(al_sym("tail"), al_nth(int64_t{1}, tm), nullptr, has_inner);
      } else {
        return nullptr;
      }
    } else if ((nrest == int64_t{0}) &&
      al_eq(op, al_sym("b")) &&
      (!al_is_null(epi_lbl_m)) &&
      al_has(epi_lbl_m, al_nth(int64_t{1}, ins))) {
      return al_list(
        al_sym("ret"),
        nullptr,
        al_or(mvclr, [&]() -> AlVal { return al_get(epi_lbl_m, al_nth(int64_t{1}, ins)); }),
        has_inner
      );
    } else {
      return nullptr;
    }
  }
}

/// Collect local shared-epilogue labels (`L -> mvclr-p`) starting immediately with a canonical framed `ret` epilogue.
[[nodiscard]] AlVal xa_be_a64_sw_collect_epi_lbls(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto ep = xa_be_a64_sw_parse_epi(al_tail(xs), int64_t{0}, nullptr, nullptr, nullptr);
      return xa_be_a64_sw_collect_epi_lbls(
        al_tail(xs),
        al_if(((!al_is_null(ep)) && al_eq(al_nth(int64_t{0}, ep), al_sym("ret"))), [&]() { return al_put(m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ep)); }, [&]() { return m; })
      );
    } else {
      return xa_be_a64_sw_collect_epi_lbls(al_tail(xs), m);
    }
  }
}

/// Parse a clean early-exit block body (0..6 pure ops + epilogue `ret`/`tail`, or 0..3 pure ops + noreturn trap `bl; brk`).
/// Returns `(list kind body arg mvclr has-inner)` or nil.
[[nodiscard]] AlVal xa_be_a64_sw_parse_exit_body(auto xs, auto k, auto acc, auto epi_lbl_m) {
  const auto epi = xa_be_a64_sw_parse_epi(xs, int64_t{0}, nullptr, nullptr, epi_lbl_m);
  if (!al_is_null(epi)) {
    return al_list(
      al_nth(int64_t{0}, epi),
      al_reverse(acc),
      al_nth(int64_t{1}, epi),
      al_nth(int64_t{2}, epi),
      al_nth(int64_t{3}, epi)
    );
  } else if (al_is_null(xs)) {
    return nullptr;
  } else if ((k <= int64_t{3}) &&
    al_eq(al_head(al_head(xs)), al_sym("bl")) &&
    al_truthy(xa_be_a64_peep_noreturn_trap_p(al_nth(int64_t{1}, al_head(xs)))) &&
    al_is_pair(al_tail(xs)) &&
    al_eq(al_head(al_head(al_tail(xs))), al_sym("brk"))) {
    return al_list(
      al_sym("trap"),
      al_reverse(acc),
      al_nth(int64_t{1}, al_head(xs)),
      nullptr,
      nullptr
    );
  } else if (k >= int64_t{6}) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto pi = xa_be_a64_sw_pure_info(ins);
    if ((!al_is_null(pi)) && ((al_tail(pi) & int64_t{536608768}) == int64_t{0})) {
      return xa_be_a64_sw_parse_exit_body(
        al_tail(xs),
        al_fx_add(k, int64_t{1}),
        al_cons(ins, acc),
        epi_lbl_m
      );
    } else {
      return nullptr;
    }
  }
}

/// Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (direct `bl` never reads `x16`/`x17`).
[[nodiscard]] AlVal xa_be_a64_sw_scratch_dead_bl_p(auto xs, auto r, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r))) {
      return true;
    } else if (al_eq(op, al_sym("ret")) || al_eq(op, al_sym("bl"))) {
      return true;
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("blr"))) {
      return nullptr;
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
      return xa_be_a64_sw_scratch_dead_bl_p(al_tail(xs), r, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Verify local label `tgt` appears in `xs` and scratch `r` (`x16`/`x17`) is dead immediately after `(lbl tgt)`.
[[nodiscard]] AlVal xa_be_a64_sw_lbl_scratch_dead_p(auto xs, auto tgt, auto r) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(xs)), al_sym("lbl")) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), tgt)) {
    return xa_be_a64_sw_scratch_dead_bl_p(al_tail(xs), r, int64_t{12});
  } else {
    return xa_be_a64_sw_lbl_scratch_dead_p(al_tail(xs), tgt, r);
  }
}

/// Parse a 1-hop split early-exit block (`0..3` pure ops + conditional branch to local `L_framed` where `x16`/`x17` are
/// dead + clean `ret`/`tail` exit), returning `(list 'split chk-body br-ins lfrm eb)` or nil.
[[nodiscard]] AlVal xa_be_a64_sw_parse_split_exit(auto xs, auto k, auto acc, auto epi_lbl_m, auto full_rest) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto bi = xa_be_a64_sw_br_info(ins);
    if (!al_is_null(bi)) {
      const auto lfrm = al_nth(int64_t{2}, bi);
      if (al_truthy(xa_be_a64_peep_local_lbl_p(lfrm)) &&
        al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, lfrm, int64_t{16})) &&
        al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, lfrm, int64_t{17}))) {
        const auto eb = xa_be_a64_sw_parse_exit_body(al_tail(xs), int64_t{0}, nullptr, epi_lbl_m);
        if ((!al_is_null(eb)) &&
          (al_eq(al_nth(int64_t{0}, eb), al_sym("ret")) ||
            al_eq(al_nth(int64_t{0}, eb), al_sym("tail")))) {
          return al_list(al_sym("split"), al_reverse(acc), ins, lfrm, eb);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (k >= int64_t{3}) {
      return nullptr;
    } else {
      const auto pi = xa_be_a64_sw_pure_info(ins);
      if ((!al_is_null(pi)) && ((al_tail(pi) & int64_t{536608768}) == int64_t{0})) {
        return xa_be_a64_sw_parse_split_exit(
          al_tail(xs),
          al_fx_add(k, int64_t{1}),
          al_cons(ins, acc),
          epi_lbl_m,
          full_rest
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Collect all clean direct `'ret`/`'tail` exit blocks across `xs` into map `lbl -> eb` for 2-way/inverted split matching.
[[nodiscard]] AlVal xa_be_a64_sw_collect_all_exits(auto xs, auto epi_lbl_m, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      const auto eb = xa_be_a64_sw_parse_exit_body(al_tail(xs), int64_t{0}, nullptr, epi_lbl_m);
      return xa_be_a64_sw_collect_all_exits(
        al_tail(xs),
        epi_lbl_m,
        [&]() -> AlVal {
          if ((!al_is_null(eb)) &&
            (al_eq(al_nth(int64_t{0}, eb), al_sym("ret")) ||
              al_eq(al_nth(int64_t{0}, eb), al_sym("tail")))) {
            return al_put(m, al_nth(int64_t{1}, ins), eb);
          } else {
            return m;
          }
        }()
      );
    } else {
      return xa_be_a64_sw_collect_all_exits(al_tail(xs), epi_lbl_m, m);
    }
  }
}

/// Parse a pure 2-way all-exit block (`1..2` pure guard-and-branch steps targeting clean `'ret`/`'tail` exits in
/// `all-exit-m`, followed by a clean `'ret`/`'tail` fallthrough, tolerating a leading label before the fallthrough).
[[nodiscard]] AlVal xa_be_a64_sw_parse_exit2(auto xs, auto k, auto cur_acc, auto steps, auto nsteps, auto all_exit_m, auto epi_lbl_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto xs_ft = al_if(((nsteps > int64_t{0}) && al_eq(al_head(al_head(xs)), al_sym("lbl"))), [&]() { return al_tail(xs); }, [&]() { return xs; });
    const auto ft = al_if((nsteps > int64_t{0}), [&]() { return xa_be_a64_sw_parse_exit_body(xs_ft, int64_t{0}, nullptr, epi_lbl_m); }, [&]() { return nullptr; });
    if ((!al_is_null(ft)) &&
      (al_eq(al_nth(int64_t{0}, ft), al_sym("ret")) ||
        al_eq(al_nth(int64_t{0}, ft), al_sym("tail")))) {
      return al_list(al_sym("exit2"), al_reverse(steps), ft);
    } else {
      const auto ins = al_head(xs);
      const auto bi = xa_be_a64_sw_br_info(ins);
      if ((!al_is_null(bi)) && (nsteps < int64_t{2}) && al_has(all_exit_m, al_nth(int64_t{2}, bi))) {
        return xa_be_a64_sw_parse_exit2(
          al_tail(xs),
          int64_t{0},
          nullptr,
          al_cons(al_list(al_reverse(cur_acc), ins, al_get(all_exit_m, al_nth(int64_t{2}, bi))), steps),
          al_fx_add(nsteps, int64_t{1}),
          all_exit_m,
          epi_lbl_m
        );
      } else if (k >= int64_t{2}) {
        return nullptr;
      } else {
        const auto pi = xa_be_a64_sw_pure_info(ins);
        if ((!al_is_null(pi)) && (al_tail(pi) == int64_t{0})) {
          return xa_be_a64_sw_parse_exit2(
            al_tail(xs),
            al_fx_add(k, int64_t{1}),
            al_cons(ins, cur_acc),
            steps,
            nsteps,
            all_exit_m,
            epi_lbl_m
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Collect pure 2-way all-exit blocks into `all-exit-m` (second pass after direct exits).
[[nodiscard]] AlVal xa_be_a64_sw_collect_exit2s(auto xs, auto all_exit_m, auto epi_lbl_m, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto ins = al_head(xs);
    if (al_eq(al_head(ins), al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins))) &&
      (!(al_has(all_exit_m, al_nth(int64_t{1}, ins))))) {
      const auto e2 = xa_be_a64_sw_parse_exit2(
        al_tail(xs),
        int64_t{0},
        nullptr,
        nullptr,
        int64_t{0},
        all_exit_m,
        epi_lbl_m
      );
      return xa_be_a64_sw_collect_exit2s(
        al_tail(xs),
        all_exit_m,
        epi_lbl_m,
        al_if(al_is_null(e2), [&]() { return m; }, [&]() { return al_put(m, al_nth(int64_t{1}, ins), e2); })
      );
    } else {
      return xa_be_a64_sw_collect_exit2s(al_tail(xs), all_exit_m, epi_lbl_m, m);
    }
  }
}

/// Parse an inverted split early-exit block at local `lbl` (where `x16`/`x17` and NZCV flags are dead at `lbl`):
/// `1..3` flag-only (`wm == 0`) guard checks branching to clean exits in `ex2-m`, with fallthrough entering `<pro>; b lbl`.
[[nodiscard]] AlVal xa_be_a64_sw_parse_inv_split(auto lbl, auto xs, auto k, auto cur_acc, auto steps, auto nsteps, auto ex2_m) {
  if ((nsteps == int64_t{0}) &&
    (k == int64_t{0}) &&
    (!(al_truthy(xa_be_a64_peep_flags_dead_blk_p(xs, nullptr, int64_t{8}))))) {
    return nullptr;
  } else if (al_is_null(xs)) {
    if ((nsteps > int64_t{0}) && al_is_null(cur_acc)) {
      return al_list(al_sym("inv-split"), lbl, al_reverse(steps));
    } else {
      return nullptr;
    }
  } else if (nsteps >= int64_t{3}) {
    return al_list(al_sym("inv-split"), lbl, al_reverse(steps));
  } else {
    const auto ins = al_head(xs);
    const auto bi = xa_be_a64_sw_br_info(ins);
    if ((!al_is_null(bi)) && al_has(ex2_m, al_nth(int64_t{2}, bi))) {
      return xa_be_a64_sw_parse_inv_split(
        lbl,
        al_tail(xs),
        int64_t{0},
        nullptr,
        al_cons(al_list(al_reverse(cur_acc), ins, al_get(ex2_m, al_nth(int64_t{2}, bi))), steps),
        al_fx_add(nsteps, int64_t{1}),
        ex2_m
      );
    } else if ((k < int64_t{2}) &&
      al_truthy([&]() -> AlVal {
        const auto pi = xa_be_a64_sw_pure_info(ins);
        return ((!al_is_null(pi)) && (al_tail(pi) == int64_t{0}));
      }())) {
      return xa_be_a64_sw_parse_inv_split(
        lbl,
        al_tail(xs),
        al_fx_add(k, int64_t{1}),
        al_cons(ins, cur_acc),
        steps,
        nsteps,
        ex2_m
      );
    } else if (nsteps > int64_t{0}) {
      return al_list(al_sym("inv-split"), lbl, al_reverse(steps));
    } else {
      return nullptr;
    }
  }
}

/// Single-pass scan over `rest` collecting clean direct, 1-hop split, 2-way, or inverted-split exit specs for `cand-m`.
[[nodiscard]] AlVal xa_be_a64_sw_scan_exits(auto xs, auto full_rest, auto cand_m, auto epi_lbl_m, auto ex2_m, auto allow_split_p, auto x16_ok, auto x17_ok, auto prev_term, auto clean_m, auto ref_m, auto fall_m) {
  if (al_is_null(xs)) {
    return al_list(clean_m, ref_m, fall_m);
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    const auto ref_lbl = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("b")) || al_equal(xar_case_k, al_sym("b-far")) || al_equal(xar_case_k, al_sym("u64-lbl")) || al_equal(xar_case_k, al_sym("addr"))) {
        return al_nth(int64_t{1}, ins);
      } else if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("bcond-far")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbz-far")) || al_equal(xar_case_k, al_sym("cbnz")) || al_equal(xar_case_k, al_sym("cbnz-far")) || al_equal(xar_case_k, al_sym("adr-lbl")) || al_equal(xar_case_k, al_sym("adr-lbl-add")) || al_equal(xar_case_k, al_sym("adr-ldr-x"))) {
        return al_nth(int64_t{2}, ins);
      } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbz-far")) || al_equal(xar_case_k, al_sym("tbnz")) || al_equal(xar_case_k, al_sym("tbnz-far")) || al_equal(xar_case_k, al_sym("adr-str-x"))) {
        return al_nth(int64_t{3}, ins);
      } else {
        return nullptr;
      }
    }();
    const auto ref_m1 = [&]() -> AlVal {
      if ((!al_is_null(ref_lbl)) && al_has(cand_m, ref_lbl)) {
        const auto c = al_get(ref_m, ref_lbl);
        return al_put(ref_m, ref_lbl, al_if(al_is_null(c), [&]() { return int64_t{1}; }, [&]() { return al_fx_add(c, int64_t{1}); }));
      } else {
        return ref_m;
      }
    }();
    const auto is_term = (al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("ret")) ||
      al_eq(op, al_sym("brk")) ||
      al_eq(op, al_sym("br")));
    if (al_eq(op, al_sym("lbl")) && al_has(cand_m, al_nth(int64_t{1}, ins))) {
      const auto l = al_nth(int64_t{1}, ins);
      const auto eb0 = xa_be_a64_sw_parse_exit_body(al_tail(xs), int64_t{0}, nullptr, epi_lbl_m);
      const auto eb = [&]() -> AlVal {
        if (!al_is_null(eb0)) {
          return eb0;
        } else if (al_truthy(allow_split_p) && al_has(ex2_m, l)) {
          return al_get(ex2_m, l);
        } else if (al_truthy(allow_split_p)) {
          const auto sp1 = xa_be_a64_sw_parse_split_exit(al_tail(xs), int64_t{0}, nullptr, epi_lbl_m, full_rest);
          if (!al_is_null(sp1)) {
            return sp1;
          } else if (al_truthy(xa_be_a64_peep_local_lbl_p(l)) &&
            (al_truthy(x16_ok) || al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, l, int64_t{16}))) &&
            (al_truthy(x17_ok) || al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, l, int64_t{17})))) {
            return xa_be_a64_sw_parse_inv_split(
              l,
              al_tail(xs),
              int64_t{0},
              nullptr,
              nullptr,
              int64_t{0},
              ex2_m
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      }();
      const auto cm1 = al_if(al_is_null(eb), [&]() { return clean_m; }, [&]() { return al_put(clean_m, l, eb); });
      const auto fm1 = al_if(al_truthy(prev_term), [&]() { return fall_m; }, [&]() { return al_put(fall_m, l, true); });
      return xa_be_a64_sw_scan_exits(
        al_tail(xs),
        full_rest,
        cand_m,
        epi_lbl_m,
        ex2_m,
        allow_split_p,
        x16_ok,
        x17_ok,
        nullptr,
        cm1,
        ref_m1,
        fm1
      );
    } else {
      return xa_be_a64_sw_scan_exits(
        al_tail(xs),
        full_rest,
        cand_m,
        epi_lbl_m,
        ex2_m,
        allow_split_p,
        x16_ok,
        x17_ok,
        al_if(al_eq(op, al_sym("lbl")), [&]() { return nullptr; }, [&]() { return is_term; }),
        clean_m,
        ref_m1,
        fall_m
      );
    }
  }
}

/// Verify no register read by `rmask` maps through `(cs-copy-m, ren-m)` to a physical register already overwritten in `written`.
[[nodiscard]] AlVal xa_be_a64_sw_srcs_unclob_r6(auto rmask, auto cs_copy_m, auto ren_m, auto written, auto r) {
  if (r > int64_t{25}) {
    return true;
  } else if (!((rmask & al_shl(int64_t{1}, r)) == int64_t{0})) {
    const auto pr = xa_be_a64_sw_map_src(r, cs_copy_m, ren_m);
    if ((!(pr == r)) && (!((written & al_shl(int64_t{1}, pr)) == int64_t{0}))) {
      return nullptr;
    } else {
      return xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, ren_m, written, al_fx_add(r, int64_t{1}));
    }
  } else {
    return xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, ren_m, written, al_fx_add(r, int64_t{1}));
  }
}

/// Compute the 29-bit mask of all active physical scratch temp registers (`tr`) currently held in `ren-m`.
[[nodiscard]] AlVal xa_be_a64_sw_ren_tr_mask(auto ks, auto ren_m, auto mask) {
  if (al_is_null(ks)) {
    return mask;
  } else {
    return xa_be_a64_sw_ren_tr_mask(
      al_tail(ks),
      ren_m,
      (mask | al_shl(int64_t{1}, al_get(ren_m, al_head(ks))))
    );
  }
}

/// Emit `(mov-rr d tr)` restores for every remaining renamed ABI arg/return reg (`x0` when `only-x0-p`, else `x0..x7`).
[[nodiscard]] AlVal xa_be_a64_sw_exit_ren_restores(auto ks, auto ren_m, auto only_x0_p, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ks);
    if (al_truthy((al_truthy(only_x0_p) ? (d == int64_t{0}) : ((d >= int64_t{0}) && (d <= int64_t{7}))))) {
      return xa_be_a64_sw_exit_ren_restores(
        al_tail(ks),
        ren_m,
        only_x0_p,
        al_cons(al_list(al_sym("mov-rr"), d, al_get(ren_m, d)), acc)
      );
    } else {
      return xa_be_a64_sw_exit_ren_restores(al_tail(ks), ren_m, only_x0_p, acc);
    }
  }
}

/// Remove overwritten destination register(s) of `ins` from `ren-m` when `wm != 0`.
[[nodiscard]] AlVal xa_be_a64_sw_ren_del_dst(auto ins, auto wm, auto ren_m) {
  if ((wm == int64_t{0}) || al_is_null(ren_m) || (al_len(ren_m) == int64_t{0})) {
    return ren_m;
  } else if (al_eq(al_head(ins), al_sym("ldp-off"))) {
    const auto r0 = al_if(al_has(ren_m, al_nth(int64_t{1}, ins)), [&]() { return al_del(ren_m, al_nth(int64_t{1}, ins)); }, [&]() { return ren_m; });
    if (al_has(r0, al_nth(int64_t{2}, ins))) {
      return al_del(r0, al_nth(int64_t{2}, ins));
    } else {
      return r0;
    }
  } else if (al_has(ren_m, al_nth(int64_t{1}, ins))) {
    return al_del(ren_m, al_nth(int64_t{1}, ins));
  } else {
    return ren_m;
  }
}

/// Forward-substitute `(cs-copy-m, ren-m)` into a pure body while enforcing `forbid-wm` and `def1617`,
/// returning `(list ok-p rewritten-body written-mask def1617-out ren-m-out)`.
[[nodiscard]] AlVal xa_be_a64_sw_subst_body_r6(auto body, auto cs_copy_m, auto ren_m, auto written, auto forbid_wm, auto def1617, auto acc) {
  if (al_is_null(body)) {
    return al_list(true, al_reverse(acc), written, xa_be_a64_sw_d1617(def1617), ren_m);
  } else {
    const auto ins = al_head(body);
    const auto pi = xa_be_a64_sw_pure_info(ins);
    if (al_is_null(pi)) {
      return al_list(nullptr, nullptr, int64_t{0}, int64_t{0}, ren_m);
    } else {
      const auto rm = al_head(pi);
      const auto wm = al_tail(pi);
      if (!((wm & forbid_wm) == int64_t{0})) {
        return al_list(nullptr, nullptr, int64_t{0}, int64_t{0}, ren_m);
      } else if (al_eq(al_head(ins), al_sym("movk")) &&
        (!al_is_null(ren_m)) &&
        al_has(ren_m, al_nth(int64_t{1}, ins))) {
        return al_list(nullptr, nullptr, int64_t{0}, int64_t{0}, ren_m);
      } else if (al_truthy(xa_be_a64_sw_raw1617_p(rm, def1617))) {
        return al_list(nullptr, nullptr, int64_t{0}, int64_t{0}, ren_m);
      } else if (!(al_truthy(xa_be_a64_sw_cs_reads_ok_r6(rm, cs_copy_m, ren_m, int64_t{19})))) {
        return al_list(nullptr, nullptr, int64_t{0}, int64_t{0}, ren_m);
      } else if (!(al_truthy(xa_be_a64_sw_srcs_unclob_r6(rm, cs_copy_m, ren_m, written, int64_t{0})))) {
        return al_list(nullptr, nullptr, int64_t{0}, int64_t{0}, ren_m);
      } else {
        const auto rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, int64_t{-1});
        const auto rm1 = xa_be_a64_sw_ren_del_dst(ins, wm, ren_m);
        const auto d1617 = xa_be_a64_sw_next_d1617(def1617, rm, wm);
        if (al_eq(rw, al_sym("drop"))) {
          return xa_be_a64_sw_subst_body_r6(
            al_tail(body),
            cs_copy_m,
            rm1,
            written,
            forbid_wm,
            d1617,
            acc
          );
        } else {
          return xa_be_a64_sw_subst_body_r6(
            al_tail(body),
            cs_copy_m,
            rm1,
            (written | wm),
            forbid_wm,
            d1617,
            al_cons(rw, acc)
          );
        }
      }
    }
  }
}

/// Forward-substitute `cs-copy-m` into a pure body while enforcing `forbid-wm` and `def1617` (compatibility wrapper).
[[nodiscard]] AlVal xa_be_a64_sw_subst_body_ex(auto body, auto cs_copy_m, auto written, auto forbid_wm, auto def1617, auto acc) {
  const auto r = xa_be_a64_sw_subst_body_r6(body, cs_copy_m, nullptr, written, forbid_wm, def1617, acc);
  return al_list(
    al_nth(int64_t{0}, r),
    al_nth(int64_t{1}, r),
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r)
  );
}

/// Forward-substitute `(cs-copy-m, ren-m)` into a clean exit body.
[[nodiscard]] AlVal xa_be_a64_sw_subst_exit_body(auto body, auto cs_copy_m, auto written, auto def1617, auto acc) {
  const auto r = xa_be_a64_sw_subst_body_r6(
    body,
    cs_copy_m,
    nullptr,
    written,
    int64_t{536608768},
    def1617,
    acc
  );
  return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r));
}

/// Verify no `cs` register in `19..25` read by `rmask` maps to a source register already overwritten in `written`.
[[nodiscard]] AlVal xa_be_a64_sw_cs_srcs_unclob_p(auto rmask, auto cs_copy_m, auto written, auto r) {
  return xa_be_a64_sw_srcs_unclob_r6(rmask, cs_copy_m, nullptr, written, r);
}

/// Build a flat direct exit stub instruction list for `'ret`/`'tail`/`'trap` under `(cs-copy-m, ren-m, written, def1617)`.
/// Protects live renamed temp registers in `ren-m` and restores any remaining renamed `x0..x7` before exiting.
[[nodiscard]] AlVal xa_be_a64_sw_build_direct_stub(auto eb, auto cs_copy_m, auto ren_m, auto written, auto def1617) {
  const auto tr_mask = al_if((al_is_null(ren_m) || (al_len(ren_m) == int64_t{0})), [&]() { return int64_t{0}; }, [&]() { return xa_be_a64_sw_ren_tr_mask(al_map_keys(ren_m), ren_m, int64_t{0}); });
  const auto sb = xa_be_a64_sw_subst_body_r6(
    al_nth(int64_t{1}, eb),
    cs_copy_m,
    ren_m,
    written,
    (int64_t{536608768} | tr_mask),
    def1617,
    nullptr
  );
  if (!(al_truthy(al_nth(int64_t{0}, sb)))) {
    return nullptr;
  } else {
    const auto kind = al_nth(int64_t{0}, eb);
    const auto arg = al_nth(int64_t{2}, eb);
    const auto mvclr = al_nth(int64_t{3}, eb);
    const auto rm_after = al_nth(int64_t{4}, sb);
    const auto ex_rest = [&]() -> AlVal {
      if (al_is_null(rm_after) || (al_len(rm_after) == int64_t{0})) {
        return nullptr;
      } else {
        return xa_be_a64_sw_exit_ren_restores(
          al_map_keys(rm_after),
          rm_after,
          al_and(al_eq(kind, al_sym("ret")), [&]() -> AlVal { return mvclr; }),
          nullptr
        );
      }
    }();
    const auto body = al_if(al_is_null(ex_rest), [&]() { return al_nth(int64_t{1}, sb); }, [&]() { return xa_append_fast(al_nth(int64_t{1}, sb), ex_rest); });
    const auto xar_case_k = kind;
    if (al_equal(xar_case_k, al_sym("ret"))) {
      return xa_append_fast(
        body,
        [&]() -> AlVal {
          if (al_truthy(mvclr)) {
            return al_list(
              sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
              sexp(al_sym("ret"))
            );
          } else {
            return al_list(sexp(al_sym("ret")));
          }
        }()
      );
    } else if (al_equal(xar_case_k, al_sym("tail"))) {
      return xa_append_fast(body, al_list(al_list(al_sym("b"), arg)));
    } else if (al_equal(xar_case_k, al_sym("trap"))) {
      return xa_append_fast(
        body,
        al_list(
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          al_list(al_sym("bl"), arg),
          sexp(al_sym("brk"), int64_t{0})
        )
      );
    } else {
      return nullptr;
    }
  }
}

/// Validate and substitute flat `steps` (each targeting a direct exit) under `(cs-copy-m, ren-m, def1617)`.
[[nodiscard]] AlVal xa_be_a64_sw_build_flat_steps(auto steps, auto cs_copy_m, auto ren_m, auto def1617, auto acc) {
  if (al_is_null(steps)) {
    return al_reverse(acc);
  } else {
    const auto st = al_head(steps);
    const auto chk = al_nth(int64_t{0}, st);
    const auto br_ins = al_nth(int64_t{1}, st);
    const auto teb = al_nth(int64_t{2}, st);
    const auto sb = xa_be_a64_sw_subst_body_r6(
      chk,
      cs_copy_m,
      ren_m,
      int64_t{0},
      int64_t{536870911},
      def1617,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{0}, sb)))) {
      return nullptr;
    } else {
      const auto bi = xa_be_a64_sw_br_info(br_ins);
      const auto rr = al_nth(int64_t{1}, bi);
      const auto br_ok = [&]() -> AlVal {
        if (rr < int64_t{0}) {
          return true;
        } else if (al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617))) {
          return nullptr;
        } else if ((rr >= int64_t{19}) && (rr <= int64_t{25})) {
          return (al_has(cs_copy_m, rr) || al_has(ren_m, rr));
        } else {
          return true;
        }
      }();
      if (!al_truthy(br_ok)) {
        return nullptr;
      } else {
        const auto br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, ren_m, int64_t{-1});
        const auto tstub = xa_be_a64_sw_build_direct_stub(teb, cs_copy_m, ren_m, int64_t{0}, def1617);
        if (al_is_null(tstub)) {
          return nullptr;
        } else {
          return xa_be_a64_sw_build_flat_steps(
            al_tail(steps),
            cs_copy_m,
            ren_m,
            def1617,
            al_cons(al_list(al_nth(int64_t{1}, sb), br_rw, tstub), acc)
          );
        }
      }
    }
  }
}

/// Validate and substitute `steps` of an `'inv-split` spec (targeting direct or `'exit2` exits) under `(cs-copy-m, ren-m, def1617)`.
[[nodiscard]] AlVal xa_be_a64_sw_build_steps(auto steps, auto cs_copy_m, auto ren_m, auto def1617, auto acc) {
  if (al_is_null(steps)) {
    return al_reverse(acc);
  } else {
    const auto st = al_head(steps);
    const auto chk = al_nth(int64_t{0}, st);
    const auto br_ins = al_nth(int64_t{1}, st);
    const auto teb = al_nth(int64_t{2}, st);
    const auto sb = xa_be_a64_sw_subst_body_r6(
      chk,
      cs_copy_m,
      ren_m,
      int64_t{0},
      int64_t{536870911},
      def1617,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{0}, sb)))) {
      return nullptr;
    } else {
      const auto bi = xa_be_a64_sw_br_info(br_ins);
      const auto rr = al_nth(int64_t{1}, bi);
      const auto br_ok = [&]() -> AlVal {
        if (rr < int64_t{0}) {
          return true;
        } else if (al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617))) {
          return nullptr;
        } else if ((rr >= int64_t{19}) && (rr <= int64_t{25})) {
          return (al_has(cs_copy_m, rr) || al_has(ren_m, rr));
        } else {
          return true;
        }
      }();
      if (!al_truthy(br_ok)) {
        return nullptr;
      } else {
        const auto br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, ren_m, int64_t{-1});
        const auto tstub = [&]() -> AlVal {
          if (al_eq(al_nth(int64_t{0}, teb), al_sym("exit2"))) {
            const auto s2 = xa_be_a64_sw_build_flat_steps(
              al_nth(int64_t{1}, teb),
              cs_copy_m,
              ren_m,
              def1617,
              nullptr
            );
            const auto f2 = xa_be_a64_sw_build_direct_stub(
              al_nth(int64_t{2}, teb),
              cs_copy_m,
              ren_m,
              int64_t{0},
              def1617
            );
            if (al_is_null(s2) || al_is_null(f2)) {
              return nullptr;
            } else {
              return al_list(al_sym("exit2"), s2, f2);
            }
          } else {
            return xa_be_a64_sw_build_direct_stub(teb, cs_copy_m, ren_m, int64_t{0}, def1617);
          }
        }();
        if (al_is_null(tstub)) {
          return nullptr;
        } else {
          return xa_be_a64_sw_build_steps(
            al_tail(steps),
            cs_copy_m,
            ren_m,
            def1617,
            al_cons(al_list(al_nth(int64_t{1}, sb), br_rw, tstub), acc)
          );
        }
      }
    }
  }
}

/// Materialize a frameless exit stub (flat list, `'split`, `'exit2`, or `'inv-split`) under `(cs-copy-m, ren-m, forbid-wm, restore-movs, def1617)`.
[[nodiscard]] AlVal xa_be_a64_sw_build_stub_r6(auto eb, auto cs_copy_m, auto ren_m, auto forbid_wm, auto restore_movs, auto def1617) {
  const auto kind = al_nth(int64_t{0}, eb);
  if (al_eq(kind, al_sym("split"))) {
    const auto chk_body = al_nth(int64_t{1}, eb);
    const auto br_ins = al_nth(int64_t{2}, eb);
    const auto lfrm = al_nth(int64_t{3}, eb);
    const auto inner_eb = al_nth(int64_t{4}, eb);
    const auto sb1 = xa_be_a64_sw_subst_body_r6(
      chk_body,
      cs_copy_m,
      ren_m,
      int64_t{0},
      forbid_wm,
      def1617,
      nullptr
    );
    if (!(al_truthy(al_nth(int64_t{0}, sb1)))) {
      return nullptr;
    } else {
      const auto chk_rw = al_nth(int64_t{1}, sb1);
      const auto w1 = al_nth(int64_t{2}, sb1);
      const auto d1617 = al_nth(int64_t{3}, sb1);
      const auto rm1 = al_nth(int64_t{4}, sb1);
      const auto bi = xa_be_a64_sw_br_info(br_ins);
      const auto rr = al_nth(int64_t{1}, bi);
      const auto br_ok = [&]() -> AlVal {
        if (rr < int64_t{0}) {
          return true;
        } else if (al_truthy(xa_be_a64_sw_br_raw1617_p(rr, d1617))) {
          return nullptr;
        } else if ((rr >= int64_t{19}) && (rr <= int64_t{25})) {
          return ((al_has(cs_copy_m, rr) || al_has(rm1, rr)) &&
            ((w1 & al_shl(int64_t{1}, xa_be_a64_sw_map_src(rr, cs_copy_m, rm1))) == int64_t{0}));
        } else {
          return true;
        }
      }();
      if (!al_truthy(br_ok)) {
        return nullptr;
      } else {
        const auto br_rw = xa_be_a64_sw_subst_r6(br_ins, cs_copy_m, rm1, int64_t{-1});
        const auto istub = xa_be_a64_sw_build_direct_stub(inner_eb, cs_copy_m, rm1, w1, d1617);
        if (al_is_null(istub)) {
          return nullptr;
        } else {
          return al_list(al_sym("split"), chk_rw, br_rw, lfrm, istub, restore_movs);
        }
      }
    }
  } else if (al_eq(kind, al_sym("exit2"))) {
    const auto sts = xa_be_a64_sw_build_flat_steps(
      al_nth(int64_t{1}, eb),
      cs_copy_m,
      ren_m,
      def1617,
      nullptr
    );
    const auto ft = xa_be_a64_sw_build_direct_stub(
      al_nth(int64_t{2}, eb),
      cs_copy_m,
      ren_m,
      int64_t{0},
      def1617
    );
    if (al_is_null(sts) || al_is_null(ft)) {
      return nullptr;
    } else {
      return al_list(al_sym("exit2"), sts, ft);
    }
  } else if (al_eq(kind, al_sym("inv-split"))) {
    const auto sts = xa_be_a64_sw_build_steps(al_nth(int64_t{2}, eb), cs_copy_m, ren_m, def1617, nullptr);
    if (al_is_null(sts)) {
      return nullptr;
    } else {
      return al_list(al_sym("inv-split"), al_nth(int64_t{1}, eb), sts, restore_movs);
    }
  } else {
    return xa_be_a64_sw_build_direct_stub(eb, cs_copy_m, ren_m, int64_t{0}, def1617);
  }
}

/// Materialize a frameless exit stub (compatibility wrapper without rename map).
[[nodiscard]] AlVal xa_be_a64_sw_build_stub(auto eb, auto cs_copy_m, auto forbid_wm, auto sunk_movs, auto def1617) {
  return xa_be_a64_sw_build_stub_r6(
    eb,
    cs_copy_m,
    nullptr,
    forbid_wm,
    al_reverse(sunk_movs),
    def1617
  );
}

/// Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (never crosses labels/branches).
[[nodiscard]] AlVal xa_be_a64_sw_scratch_dead_p(auto xs, auto r, auto fuel) {
  if (al_is_null(xs) || (fuel <= int64_t{0})) {
    return nullptr;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_head(ins);
    if (al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r))) {
      return true;
    } else if (al_eq(op, al_sym("ret"))) {
      return true;
    } else if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("br")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("blr"))) {
      return nullptr;
    } else if (al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r))) {
      return xa_be_a64_sw_scratch_dead_p(al_tail(xs), r, al_fx_sub(fuel, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Scan the entry prefix of `rest` for the longest hoistable cut with at least one `'ret`/`'tail`/`'split`/`'exit2`/`'inv-split`
/// exit, supporting guaranteed-dead scratch temp renaming (`x10..x15, x8`), up to 2 framed-target prefix branches,
/// and crossing at most one cold-branch join `(lbl L_join)` after `nfr >= 1` (keeping `(lbl L_join)` intact in framed body).
/// `st` is `(vec full-rest clean-m allow-fr x16-ok x17-ok pro-len)`.
[[nodiscard]] AlVal xa_be_a64_sw_scan_prefix_r6(auto xs, auto st, auto cs_copy_m, auto ren_m, auto sunk_movs, auto forbid_wm, auto written, auto dirty1617, auto def1617, auto nfr, auto join_lbl, auto join_rev, auto pfx_acc, auto has_real, auto best) {
  if (al_is_null(xs)) {
    return best;
  } else {
    const auto full_rest = al_at_c<0>(st);
    const auto clean_m = al_at_c<1>(st);
    const auto allow_fr = al_at_c<2>(st);
    const auto x16_ok = al_at_c<3>(st);
    const auto x17_ok = al_at_c<4>(st);
    const auto pro_len = al_at_c<5>(st);
    const auto ins = al_head(xs);
    const auto r1 = al_tail(xs);
    const auto op = al_head(ins);
    const auto bi = xa_be_a64_sw_br_info(ins);
    const auto jrev1 = al_if(al_is_null(join_lbl), [&]() { return nullptr; }, [&]() { return al_cons(ins, join_rev); });
    if (((nfr >= int64_t{1}) || (al_truthy(allow_fr) && (pro_len >= int64_t{6}))) &&
      al_is_null(join_lbl) &&
      al_eq(op, al_sym("lbl")) &&
      al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(int64_t{1}, ins)))) {
      return xa_be_a64_sw_scan_prefix_r6(
        r1,
        st,
        cs_copy_m,
        ren_m,
        sunk_movs,
        forbid_wm,
        written,
        dirty1617,
        def1617,
        nfr,
        al_nth(int64_t{1}, ins),
        al_list(ins),
        pfx_acc,
        has_real,
        best
      );
    } else if (!al_is_null(bi)) {
      const auto rr = al_nth(int64_t{1}, bi);
      const auto tgt = al_nth(int64_t{2}, bi);
      const auto eb = al_get(clean_m, tgt);
      const auto rr_ok = ((!(al_truthy(xa_be_a64_sw_br_raw1617_p(rr, def1617)))) &&
        ((rr < int64_t{19}) || (rr > int64_t{25}) || al_has(cs_copy_m, rr) || al_has(ren_m, rr)));
      const auto ren_movs = al_if((al_len(ren_m) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_a64_sw_ren_restores(al_map_keys(ren_m), ren_m, nullptr); });
      const auto restores = xa_append_fast(al_reverse(sunk_movs), ren_movs);
      if (!al_truthy(rr_ok)) {
        return best;
      } else if ((!al_is_null(eb)) &&
        ((pro_len >= int64_t{6}) || ((nfr == int64_t{0}) && (al_len(ren_m) == int64_t{0})))) {
        const auto stub = xa_be_a64_sw_build_stub_r6(eb, cs_copy_m, ren_m, forbid_wm, restores, def1617);
        if (al_is_null(stub)) {
          return best;
        } else {
          const auto br_rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, int64_t{-1});
          const auto pfx1 = al_cons(al_list(al_sym("sw-br"), br_rw, tgt, stub), pfx_acc);
          const auto hr1 = al_or(
            has_real,
            [&]() -> AlVal {
              return (!(al_eq(al_nth(int64_t{0}, eb), al_sym("trap"))));
            }
          );
          const auto ok1617 = al_and(
            al_or(
              ((dirty1617 & int64_t{1}) == int64_t{0}),
              [&]() -> AlVal {
                return al_or(
                  xa_be_a64_sw_scratch_dead_p(r1, int64_t{16}, int64_t{10}),
                  [&]() -> AlVal {
                    return xa_be_a64_peep_x16_dead_tail_p(r1, x16_ok, int64_t{12});
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_or(
                ((dirty1617 & int64_t{2}) == int64_t{0}),
                [&]() -> AlVal {
                  return xa_be_a64_sw_scratch_dead_p(r1, int64_t{17}, int64_t{10});
                }
              );
            }
          );
          const auto nbest = [&]() -> AlVal {
            if (al_truthy(hr1) &&
              al_truthy(ok1617) &&
              (al_is_null(join_lbl) || (nfr >= int64_t{1}) || (xa_list_len(jrev1) <= int64_t{12}))) {
              return al_list(
                pfx1,
                restores,
                r1,
                join_lbl,
                al_if(al_is_null(join_lbl), [&]() { return nullptr; }, [&]() { return al_reverse(jrev1); })
              );
            } else {
              return best;
            }
          }();
          return xa_be_a64_sw_scan_prefix_r6(
            r1,
            st,
            cs_copy_m,
            ren_m,
            sunk_movs,
            forbid_wm,
            written,
            dirty1617,
            def1617,
            nfr,
            join_lbl,
            jrev1,
            pfx1,
            hr1,
            nbest
          );
        }
      } else if (al_truthy(allow_fr) &&
        (pro_len >= int64_t{6}) &&
        (nfr < int64_t{2}) &&
        al_truthy(xa_be_a64_peep_local_lbl_p(tgt)) &&
        (al_truthy(x16_ok) ||
          al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, int64_t{16}))) &&
        (al_truthy(x17_ok) ||
          al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, int64_t{17})))) {
        const auto br_rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, int64_t{-1});
        const auto pfx1 = al_cons(al_list(al_sym("sw-br"), br_rw, tgt, al_list(al_sym("framed"), tgt, restores)), pfx_acc);
        return xa_be_a64_sw_scan_prefix_r6(
          r1,
          st,
          cs_copy_m,
          ren_m,
          sunk_movs,
          forbid_wm,
          written,
          dirty1617,
          def1617,
          al_fx_add(nfr, int64_t{1}),
          join_lbl,
          jrev1,
          pfx1,
          has_real,
          best
        );
      } else {
        return best;
      }
    } else if ((nfr == int64_t{0}) &&
      al_is_null(join_lbl) &&
      al_eq(op, al_sym("mov-rr")) &&
      (al_nth(int64_t{1}, ins) >= int64_t{19}) &&
      (al_nth(int64_t{1}, ins) <= int64_t{25}) &&
      (al_nth(int64_t{2}, ins) >= int64_t{0}) &&
      (al_nth(int64_t{2}, ins) <= int64_t{7}) &&
      (!(al_has(cs_copy_m, al_nth(int64_t{1}, ins)))) &&
      (!(al_has(ren_m, al_nth(int64_t{1}, ins)))) &&
      (!(al_has(ren_m, al_nth(int64_t{2}, ins)))) &&
      ((written & al_shl(int64_t{1}, al_nth(int64_t{2}, ins))) == int64_t{0})) {
      return xa_be_a64_sw_scan_prefix_r6(
        r1,
        st,
        al_put(cs_copy_m, al_nth(int64_t{1}, ins), al_nth(int64_t{2}, ins)),
        ren_m,
        al_cons(ins, sunk_movs),
        (forbid_wm | al_shl(int64_t{1}, al_nth(int64_t{2}, ins))),
        written,
        dirty1617,
        def1617,
        nfr,
        join_lbl,
        jrev1,
        pfx_acc,
        has_real,
        best
      );
    } else {
      const auto pi = xa_be_a64_sw_pure_info(ins);
      if (al_is_null(pi) ||
        al_truthy(xa_be_a64_sw_raw1617_p(al_head(pi), def1617)) ||
        (!((al_head(pi) & (int64_t{64768} & (int64_t{536870911} ^ written))) == int64_t{0})) ||
        (!(al_truthy(xa_be_a64_sw_cs_reads_ok_r6(al_head(pi), cs_copy_m, ren_m, int64_t{19}))))) {
        return best;
      } else {
        const auto rm = al_head(pi);
        const auto wm = al_tail(pi);
        if ((wm & forbid_wm) == int64_t{0}) {
          const auto rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, int64_t{-1});
          const auto rm1 = xa_be_a64_sw_ren_del_dst(ins, wm, ren_m);
          const auto d16 = ((!((wm & int64_t{65536}) == int64_t{0})) ? int64_t{1} : int64_t{0});
          const auto d17 = ((!((wm & int64_t{131072}) == int64_t{0})) ? int64_t{2} : int64_t{0});
          const auto nd = (dirty1617 | (d16 | d17));
          const auto def1617n = xa_be_a64_sw_next_d1617(def1617, rm, wm);
          return xa_be_a64_sw_scan_prefix_r6(
            r1,
            st,
            cs_copy_m,
            rm1,
            sunk_movs,
            forbid_wm,
            (written | wm),
            nd,
            def1617n,
            nfr,
            join_lbl,
            jrev1,
            al_if(al_eq(rw, al_sym("drop")), [&]() { return pfx_acc; }, [&]() { return al_cons(rw, pfx_acc); }),
            has_real,
            best
          );
        } else if ((pro_len >= int64_t{6}) &&
          (!(al_eq(op, al_sym("movk")))) &&
          (!(al_eq(op, al_sym("ldp-off")))) &&
          al_truthy([&]() -> AlVal {
            const auto d = al_nth(int64_t{1}, ins);
            return ((((d >= int64_t{0}) && (d <= int64_t{7})) || ((d >= int64_t{19}) && (d <= int64_t{25}))) &&
              (!(al_has(cs_copy_m, d))));
          }())) {
          const auto d = al_nth(int64_t{1}, ins);
          const auto tr = [&]() -> AlVal {
            if (al_has(ren_m, d)) {
              return al_get(ren_m, d);
            } else {
              return xa_be_a64_sw_pick_ren(
                sexp(
                  int64_t{10},
                  int64_t{11},
                  int64_t{12},
                  int64_t{13},
                  int64_t{14},
                  int64_t{15},
                  int64_t{8}
                ),
                (written | forbid_wm)
              );
            }
          }();
          if (tr < int64_t{0}) {
            return best;
          } else {
            const auto rw = xa_be_a64_sw_subst_r6(ins, cs_copy_m, ren_m, tr);
            const auto tbit = al_shl(int64_t{1}, tr);
            return xa_be_a64_sw_scan_prefix_r6(
              r1,
              st,
              cs_copy_m,
              al_put(ren_m, d, tr),
              sunk_movs,
              (forbid_wm | tbit),
              (written | tbit),
              dirty1617,
              def1617,
              nfr,
              join_lbl,
              jrev1,
              al_if(al_eq(rw, al_sym("drop")), [&]() { return pfx_acc; }, [&]() { return al_cons(rw, pfx_acc); }),
              has_real,
              best
            );
          }
        } else {
          return best;
        }
      }
    }
  }
}

/// Emit flat guard-branch steps `(list chk-rw br-rw direct-stub)` for an `'exit2` block (strictly tail-recursive).
[[nodiscard]] AlVal xa_be_a64_sw_emit_flat_steps(auto steps, auto cmod, auto body_acc, auto stubs_acc) {
  if (al_is_null(steps)) {
    return al_list(body_acc, stubs_acc, cmod);
  } else {
    const auto st = al_head(steps);
    const auto lp = xa_cmod_label(".Lsw_", cmod);
    const auto tlbl = al_head(lp);
    const auto sa1 = xa_rev_prepend(al_nth(int64_t{2}, st), al_cons(al_list(al_sym("lbl"), tlbl), stubs_acc));
    return xa_be_a64_sw_emit_flat_steps(
      al_tail(steps),
      al_tail(lp),
      al_cons(xa_be_a64_sw_retarget_br(al_nth(int64_t{1}, st), tlbl), xa_rev_prepend(al_nth(int64_t{0}, st), body_acc)),
      sa1
    );
  }
}

/// Emit guard-branch steps `(list chk-rw br-rw target-stub)` for `'exit2` / `'inv-split` with stub deduplication.
[[nodiscard]] AlVal xa_be_a64_sw_emit_steps(auto steps, auto pro, auto cmod, auto seen_m, auto body_acc, auto stubs_acc) {
  if (al_is_null(steps)) {
    return al_list(body_acc, stubs_acc, cmod);
  } else {
    const auto st = al_head(steps);
    const auto chk = al_nth(int64_t{0}, st);
    const auto br_ins = al_nth(int64_t{1}, st);
    const auto tstub = al_nth(int64_t{2}, st);
    if (al_has(seen_m, tstub)) {
      return xa_be_a64_sw_emit_steps(
        al_tail(steps),
        pro,
        cmod,
        seen_m,
        al_cons(xa_be_a64_sw_retarget_br(br_ins, al_get(seen_m, tstub)), xa_rev_prepend(chk, body_acc)),
        stubs_acc
      );
    } else {
      const auto lp = xa_cmod_label(".Lsw_", cmod);
      const auto tlbl = al_head(lp);
      const auto cmod1 = al_tail(lp);
      const auto seen1 = al_put(seen_m, tstub, tlbl);
      if (al_is_pair(tstub) && al_eq(al_head(tstub), al_sym("exit2"))) {
        const auto sub = xa_be_a64_sw_emit_flat_steps(
          al_nth(int64_t{1}, tstub),
          cmod1,
          al_list(al_list(al_sym("lbl"), tlbl)),
          stubs_acc
        );
        const auto st1 = xa_rev_prepend(al_nth(int64_t{2}, tstub), al_nth(int64_t{0}, sub));
        const auto sa1 = xa_append_fast(st1, al_nth(int64_t{1}, sub));
        return xa_be_a64_sw_emit_steps(
          al_tail(steps),
          pro,
          al_nth(int64_t{2}, sub),
          seen1,
          al_cons(xa_be_a64_sw_retarget_br(br_ins, tlbl), xa_rev_prepend(chk, body_acc)),
          sa1
        );
      } else {
        const auto sa1 = xa_rev_prepend(tstub, al_cons(al_list(al_sym("lbl"), tlbl), stubs_acc));
        return xa_be_a64_sw_emit_steps(
          al_tail(steps),
          pro,
          cmod1,
          seen1,
          al_cons(xa_be_a64_sw_retarget_br(br_ins, tlbl), xa_rev_prepend(chk, body_acc)),
          sa1
        );
      }
    }
  }
}

/// Replace the branch target label in a conditional branch instruction (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`).
[[nodiscard]] AlVal xa_be_a64_sw_retarget_br(auto br_ins, auto new_lbl) {
  const auto xar_case_k = al_head(br_ins);
  if (al_equal(xar_case_k, al_sym("bcond")) || al_equal(xar_case_k, al_sym("cbz")) || al_equal(xar_case_k, al_sym("cbnz"))) {
    return al_list(al_head(br_ins), al_nth(int64_t{1}, br_ins), new_lbl);
  } else if (al_equal(xar_case_k, al_sym("tbz")) || al_equal(xar_case_k, al_sym("tbnz"))) {
    return al_list(
      al_head(br_ins),
      al_nth(int64_t{1}, br_ins),
      al_nth(int64_t{2}, br_ins),
      new_lbl
    );
  } else {
    return br_ins;
  }
}

/// Return the 128-bit half vector type for a 32-byte vector type `(vec E 2*N)`, or nil for any other type.
// local
[[nodiscard]] AlVal xa_be_a64_w256_half_ty(auto ty) {
  if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("vec"))) {
    const auto vi = xa_be_a64_vec_info(ty);
    const auto n = al_nth(int64_t{1}, vi);
    if ((al_nth(int64_t{3}, vi) == int64_t{32}) &&
      (n >= int64_t{2}) &&
      ((n & int64_t{1}) == int64_t{0})) {
      return al_list(al_sym("vec"), al_nth(int64_t{0}, vi), al_shr(n, int64_t{1}));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when `op` is a binary vector opcode legalized lane-wise by splitting into two 128-bit NEON ops.
// local
[[nodiscard]] AlVal xa_be_a64_w256_bin_p(auto op) {
  return (al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.xor") ||
    al_equal(op, "v.or") ||
    al_equal(op, "v.and") ||
    al_equal(op, "v.min") ||
    al_equal(op, "v.max"));
}

/// True when no block parameter in `ps` carries a vector type wider than 16 bytes.
// local
[[nodiscard]] AlVal xa_be_a64_w256_params_ok_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_be_a64_v_wide_ty_p(al_nth(int64_t{1}, al_head(ps))))) {
    return nullptr;
  } else {
    return xa_be_a64_w256_params_ok_p(al_tail(ps));
  }
}

/// True when all operands `ops` (flattened through `blk-ref` and `sw-arm`) are non-wide (`<= 16B` type).
// local
[[nodiscard]] AlVal xa_be_a64_w256_ops_narrow_p(auto ops, auto valtbl) {
  if (!al_is_pair(ops)) {
    return true;
  } else {
    const auto op = al_head(ops);
    const auto tag = al_if(al_is_pair(op), [&]() { return xa_air_v_op_tag(op); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("imm-type")) && al_truthy(xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(op)))) {
      return nullptr;
    } else if (al_eq(tag, al_sym("var")) &&
      al_truthy(xa_be_a64_v_wide_ty_p(xa_air_v_op_type(op, valtbl)))) {
      return nullptr;
    } else if (al_eq(tag, al_sym("blk-ref"))) {
      return xa_be_a64_w256_ops_narrow_p(al_append(al_nth(int64_t{2}, op), al_tail(ops)), valtbl);
    } else if (al_eq(tag, al_sym("sw-arm"))) {
      return xa_be_a64_w256_ops_narrow_p(al_cons(al_nth(int64_t{2}, op), al_tail(ops)), valtbl);
    } else {
      return xa_be_a64_w256_ops_narrow_p(al_tail(ops), valtbl);
    }
  }
}

/// True when operand `op` is a variable whose declared type in `valtbl` equals `ty`.
// local
[[nodiscard]] AlVal xa_be_a64_w256_var_ty_p(auto op, auto ty, auto valtbl) {
  return al_and(
    al_is_pair(op),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(op), al_sym("var")),
        [&]() -> AlVal {
          return xa_air_type_eq_p(xa_air_v_op_type(op, valtbl), ty);
        }
      );
    }
  );
}

/// True when instruction `ins` either uses no wide vector or is a legalizable 32-byte vector instruction.
// local
[[nodiscard]] AlVal xa_be_a64_w256_inst_ok_p(auto ins, auto valtbl) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto ds = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_head(ds); }, [&]() { return nullptr; });
  const auto dty = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_type(d0); });
  const auto has_w = al_or(
    xa_be_a64_v_wide_ty_p(dty),
    [&]() -> AlVal {
      return xa_be_a64_v_wide_ops_p(args, valtbl);
    }
  );
  if (al_equal(op, "v.zeroupper")) {
    return (al_is_null(ds) && al_is_null(args));
  } else if (!al_truthy(has_w)) {
    return true;
  } else if (al_equal(op, "v.broadcast")) {
    const auto hty = xa_be_a64_w256_half_ty(dty);
    const auto has_t = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_t), [&]() { return al_tail(args); }, [&]() { return args; });
    return ((!al_is_null(hty)) &&
      (xa_list_len(rem) == int64_t{1}) &&
      (!(al_truthy(xa_be_a64_v_wide_ops_p(rem, valtbl)))));
  } else if (al_equal(op, "v.load")) {
    const auto hty = xa_be_a64_w256_half_ty(dty);
    const auto has_t = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_t), [&]() { return al_tail(args); }, [&]() { return args; });
    return ((!al_is_null(hty)) &&
      (xa_list_len(rem) == int64_t{2}) &&
      (!(al_truthy(xa_be_a64_v_wide_ops_p(rem, valtbl)))));
  } else if (al_equal(op, "v.store")) {
    const auto has_t = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_t), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto vty = [&]() -> AlVal {
      if (al_truthy(has_t)) {
        return xa_air_v_op_arg1(al_head(args));
      } else if (xa_list_len(rem) >= int64_t{3}) {
        return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl);
      } else {
        return nullptr;
      }
    }();
    return al_and(
      al_is_null(ds),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(xa_be_a64_w256_half_ty(vty))),
          [&]() -> AlVal {
            return al_and(
              (xa_list_len(rem) == int64_t{3}),
              [&]() -> AlVal {
                return al_and(
                  xa_be_a64_w256_var_ty_p(al_nth(int64_t{2}, rem), vty, valtbl),
                  [&]() -> AlVal {
                    return (!(al_truthy(xa_be_a64_v_wide_ops_p(
                      al_list(al_nth(int64_t{0}, rem), al_nth(int64_t{1}, rem)),
                      valtbl
                    ))));
                  }
                );
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "v.sqrt")) {
    return al_and(
      (!al_is_null(xa_be_a64_w256_half_ty(dty))),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(args) == int64_t{1}),
          [&]() -> AlVal {
            return xa_be_a64_w256_var_ty_p(al_nth(int64_t{0}, args), dty, valtbl);
          }
        );
      }
    );
  } else if (al_truthy(xa_be_a64_w256_bin_p(op))) {
    return al_and(
      (!al_is_null(xa_be_a64_w256_half_ty(dty))),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(args) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              xa_be_a64_w256_var_ty_p(al_nth(int64_t{0}, args), dty, valtbl),
              [&]() -> AlVal {
                return xa_be_a64_w256_var_ty_p(al_nth(int64_t{1}, args), dty, valtbl);
              }
            );
          }
        );
      }
    );
  } else if (al_equal(op, "v.fma")) {
    return al_and(
      (!al_is_null(xa_be_a64_w256_half_ty(dty))),
      [&]() -> AlVal {
        return al_and(
          (xa_list_len(args) == int64_t{3}),
          [&]() -> AlVal {
            return al_and(
              xa_be_a64_w256_var_ty_p(al_nth(int64_t{0}, args), dty, valtbl),
              [&]() -> AlVal {
                return al_and(
                  xa_be_a64_w256_var_ty_p(al_nth(int64_t{1}, args), dty, valtbl),
                  [&]() -> AlVal {
                    return xa_be_a64_w256_var_ty_p(al_nth(int64_t{2}, args), dty, valtbl);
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

/// Validate instructions `insts[i..n)` of one block for 256->2x128 legalization.
// local
[[nodiscard]] AlVal xa_be_a64_w256_insts_ok_p(auto insts, int64_t i, int64_t n, auto valtbl) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_be_a64_w256_inst_ok_p(al_vec_ref(insts, i), valtbl))) {
    return xa_be_a64_w256_insts_ok_p(insts, al_fx_add(i, int64_t{1}), n, valtbl);
  } else {
    return nullptr;
  }
}

/// Validate all blocks `blocks[b..nb)` have narrow params/terminators and only legalizable 32-byte vector ops.
// local
[[nodiscard]] AlVal xa_be_a64_w256_blks_ok_p(auto blocks, int64_t b, int64_t nb, auto valtbl) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    if (al_truthy(xa_be_a64_w256_params_ok_p(xa_air_blk_params(blk))) &&
      al_truthy(xa_be_a64_w256_insts_ok_p(insts, int64_t{0}, al_len(insts), valtbl)) &&
      (al_is_null(term) || al_truthy(xa_be_a64_w256_ops_narrow_p(xa_air_term_args(term), valtbl)))) {
      return xa_be_a64_w256_blks_ok_p(blocks, al_fx_add(b, int64_t{1}), nb, valtbl);
    } else {
      return nullptr;
    }
  }
}

/// Return the upper-bound operand `lim` of the last `l.le` comparison in vector header `blk`, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_w256_hdr_lim(auto insts, int64_t i, int64_t n, auto found) {
  if (i >= n) {
    return found;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    return xa_be_a64_w256_hdr_lim(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_if((al_equal(op, "l.le") && (xa_list_len(args) == int64_t{2})), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return found; })
    );
  }
}

/// True when two parameter lists have the exact same length and element-wise types.
// local
[[nodiscard]] AlVal xa_be_a64_w256_ptys_eq_p(auto p1, auto p2) {
  if (al_is_null(p1) && al_is_null(p2)) {
    return true;
  } else if (al_is_null(p1) || al_is_null(p2)) {
    return nullptr;
  } else if (al_truthy(xa_air_type_eq_p(al_nth(int64_t{1}, al_head(p1)), al_nth(int64_t{1}, al_head(p2))))) {
    return xa_be_a64_w256_ptys_eq_p(al_tail(p1), al_tail(p2));
  } else {
    return nullptr;
  }
}

/// True when `vz` holds at most one `v.zeroupper` instruction and no other instruction.
// local
[[nodiscard]] AlVal xa_be_a64_w256_vz_insts_p(auto insts) {
  const auto n = al_len(insts);
  return ((n == int64_t{0}) ||
    ((n == int64_t{1}) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_at_c<0>(insts))), "v.zeroupper")));
}

/// Extract the single target `(name . args)` of a `jump` terminator, or nil.
// local
[[nodiscard]] AlVal xa_be_a64_w256_jmp_ref(auto blk) {
  const auto term = xa_air_blk_term(blk);
  const auto args = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  if ((!al_is_null(term)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump") &&
    (xa_list_len(args) == int64_t{1}) &&
    al_truthy(xa_air_opt_loop_ref_p(al_head(args)))) {
    return al_cons(al_nth(int64_t{1}, al_head(args)), al_nth(int64_t{2}, al_head(args)));
  } else {
    return nullptr;
  }
}

/// True when `h2i`'s predecessors in `preds-m` are strictly `b` and at most `h2`'s single loop body `b2i`.
// local
[[nodiscard]] AlVal xa_be_a64_w256_h2_preds_ok_p(int64_t h2i, int64_t b, auto blocks, auto blkidx, auto preds_m) {
  const auto h2 = al_vec_ref(blocks, h2i);
  const auto t2 = xa_air_blk_term(h2);
  const auto a2 = al_if(al_is_null(t2), [&]() { return nullptr; }, [&]() { return xa_air_term_args(t2); });
  const auto b2i = [&]() -> AlVal {
    if ((!al_is_null(t2)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(t2)), "br") &&
      (xa_list_len(a2) == int64_t{3}) &&
      al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{1}, a2)))) {
      return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, a2)));
    } else {
      return nullptr;
    }
  }();
  const auto ps = al_get(preds_m, h2i);
  return (al_equal(ps, al_list(b)) ||
    (al_is_int(b2i) && (al_equal(ps, al_list(b, b2i)) || al_equal(ps, al_list(b2i, b)))));
}

/// Position index of operand `op` in header-parameter variable list `vars`, or -1 when absent.
// local
[[nodiscard]] AlVal xa_be_a64_w256_var_idx(auto op, auto vars, int64_t k) {
  if (al_is_null(vars)) {
    return int64_t{-1};
  } else if (al_equal(op, al_head(vars))) {
    return k;
  } else {
    return xa_be_a64_w256_var_idx(op, al_tail(vars), al_fx_add(k, int64_t{1}));
  }
}

/// True when exit argument lists `as4` and `as2` pass the same header-parameter slots (position-by-position)
/// or the same outside invariant operands to their shared remainder block.
// local
[[nodiscard]] AlVal xa_be_a64_w256_exits_match_p(auto as4, auto as2, auto h4vs, auto h2vs) {
  if (al_is_null(as4) && al_is_null(as2)) {
    return true;
  } else if (al_is_null(as4) || al_is_null(as2)) {
    return nullptr;
  } else {
    const auto p4 = xa_be_a64_w256_var_idx(al_head(as4), h4vs, int64_t{0});
    const auto p2 = xa_be_a64_w256_var_idx(al_head(as2), h2vs, int64_t{0});
    if (al_truthy((((p4 >= int64_t{0}) || (p2 >= int64_t{0})) ? (p4 == p2) : al_equal(al_head(as4), al_head(as2))))) {
      return xa_be_a64_w256_exits_match_p(al_tail(as4), al_tail(as2), h4vs, h2vs);
    } else {
      return nullptr;
    }
  }
}

/// Build renaming map `old-param-name -> (var new-param-name)` across parallel parameter lists `ps1` and `ps2`.
// local
[[nodiscard]] AlVal xa_be_a64_w256_param_vren(auto ps1, auto ps2, auto m) {
  if (al_is_null(ps1) || al_is_null(ps2)) {
    return m;
  } else {
    return xa_be_a64_w256_param_vren(
      al_tail(ps1),
      al_tail(ps2),
      al_put(m, xa_air_v_param_name(al_head(ps1)), al_list(al_sym("var"), xa_air_v_param_name(al_head(ps2))))
    );
  }
}

/// True when `h4`'s parameter facts cover `h2`'s parameter facts (modulo `h2 -> h4` parameter renaming).
// local
[[nodiscard]] AlVal xa_be_a64_w256_pfacts_ok_p(auto p4s, auto p2s, auto vren) {
  if (al_is_null(p4s) && al_is_null(p2s)) {
    return true;
  } else if (al_is_null(p4s) || al_is_null(p2s)) {
    return nullptr;
  } else {
    const auto f4 = xa_air_v_param_facts(al_head(p4s));
    const auto f2 = xa_air_opt_bw_ren_facts(xa_air_v_param_facts(al_head(p2s)), vren, nullptr);
    if (al_truthy(xa_air_opt_licm_facts_sub_p(f2, f4))) {
      return xa_be_a64_w256_pfacts_ok_p(al_tail(p4s), al_tail(p2s), vren);
    } else {
      return nullptr;
    }
  }
}

/// Remove `"lv-avx2"` from block attribute list `attrs`, preserving any other attributes.
// local
[[nodiscard]] AlVal xa_be_a64_w256_drop_avx2_attr(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(attrs), "lv-avx2")) {
    return xa_be_a64_w256_drop_avx2_attr(al_tail(attrs), acc);
  } else {
    return xa_be_a64_w256_drop_avx2_attr(al_tail(attrs), al_cons(al_head(attrs), acc));
  }
}

/// Validate one `lv-avx2` select block `b` (either preheader-based `p4`/`p2` or CFG-threaded directly to `h4`/`h2`):
/// returns `(list b ent4 p2i h2i vzi h0nm hv h4vars mode)` (`mode`: `'direct`, `'pre2`, or `'hdr2`) or nil.
// local
[[nodiscard]] AlVal xa_be_a64_w256_one_sel(int64_t b, auto blocks, auto blkidx, auto preds_m) {
  const auto blk = al_vec_ref(blocks, b);
  const auto term = xa_air_blk_term(blk);
  const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
  const auto ok0 = al_and(
    (!al_is_null(term)),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(targs) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_loop_ref_p(al_nth(int64_t{1}, targs)),
                [&]() -> AlVal {
                  return xa_air_opt_loop_ref_p(al_nth(int64_t{2}, targs));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto t1i = al_if(al_truthy(ok0), [&]() { return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{1}, targs))); }, [&]() { return nullptr; });
  const auto t2i = al_if(al_truthy(ok0), [&]() { return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, targs))); }, [&]() { return nullptr; });
  if (!(al_is_int(t1i) && al_is_int(t2i) && (!(t1i == t2i)))) {
    return nullptr;
  } else {
    const auto a1 = al_nth(int64_t{2}, al_nth(int64_t{1}, targs));
    const auto a2 = al_nth(int64_t{2}, al_nth(int64_t{2}, targs));
    const auto b1 = al_vec_ref(blocks, t1i);
    const auto b2 = al_vec_ref(blocks, t2i);
    const auto pre_p = (al_is_null(a1) &&
      al_is_null(a2) &&
      al_is_null(xa_air_blk_params(b1)) &&
      al_is_null(xa_air_blk_params(b2)) &&
      al_equal(al_get(preds_m, t2i), al_list(b)));
    const auto j4 = al_if(al_truthy(pre_p), [&]() { return xa_be_a64_w256_jmp_ref(b1); }, [&]() { return nullptr; });
    const auto j2 = al_if(al_truthy(pre_p), [&]() { return xa_be_a64_w256_jmp_ref(b2); }, [&]() { return nullptr; });
    const auto thr_p = al_and(
      (!al_truthy(pre_p)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_tag_p(xa_air_blk_attrs(b1), "loop-header"),
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_tag_p(xa_air_blk_attrs(b2), "loop-header"),
              [&]() -> AlVal {
                return xa_be_a64_w256_h2_preds_ok_p(t2i, b, blocks, blkidx, preds_m);
              }
            );
          }
        );
      }
    );
    const auto h4i = [&]() -> AlVal {
      if (!al_is_null(j4)) {
        return al_get(blkidx, al_head(j4));
      } else if (al_truthy(thr_p)) {
        return t1i;
      } else {
        return nullptr;
      }
    }();
    const auto h2i = [&]() -> AlVal {
      if (!al_is_null(j2)) {
        return al_get(blkidx, al_head(j2));
      } else if (al_truthy(thr_p)) {
        return t2i;
      } else {
        return nullptr;
      }
    }();
    const auto e4 = [&]() -> AlVal {
      if (!al_is_null(j4)) {
        return al_tail(j4);
      } else if (al_truthy(thr_p)) {
        return a1;
      } else {
        return nullptr;
      }
    }();
    const auto e2 = [&]() -> AlVal {
      if (!al_is_null(j2)) {
        return al_tail(j2);
      } else if (al_truthy(thr_p)) {
        return a2;
      } else {
        return nullptr;
      }
    }();
    const auto h4 = al_if((al_is_int(h4i) && al_is_int(h2i) && (!(h4i == h2i))), [&]() { return al_vec_ref(blocks, h4i); }, [&]() { return nullptr; });
    const auto h2 = al_if(al_is_null(h4), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, h2i); });
    const auto ht = al_if(al_is_null(h4), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(h4); });
    const auto ha = al_if(al_is_null(ht), [&]() { return nullptr; }, [&]() { return xa_air_term_args(ht); });
    const auto ht2 = al_if(al_is_null(h2), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(h2); });
    const auto ha2 = al_if(al_is_null(ht2), [&]() { return nullptr; }, [&]() { return xa_air_term_args(ht2); });
    const auto ex2 = [&]() -> AlVal {
      if ((!al_is_null(ht2)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ht2)), "br") &&
        (xa_list_len(ha2) == int64_t{3}) &&
        al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, ha2)))) {
        return al_nth(int64_t{2}, ha2);
      } else {
        return nullptr;
      }
    }();
    const auto vzi = [&]() -> AlVal {
      if ((!al_is_null(ht)) &&
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ht)), "br") &&
        (xa_list_len(ha) == int64_t{3}) &&
        al_truthy(xa_air_opt_loop_ref_p(al_nth(int64_t{2}, ha))) &&
        al_is_null(al_nth(int64_t{2}, al_nth(int64_t{2}, ha)))) {
        return al_get(blkidx, al_nth(int64_t{1}, al_nth(int64_t{2}, ha)));
      } else {
        return nullptr;
      }
    }();
    const auto vz = al_if((al_is_int(vzi) && al_equal(al_get(preds_m, vzi), al_list(h4i))), [&]() { return al_vec_ref(blocks, vzi); }, [&]() { return nullptr; });
    const auto jvz = [&]() -> AlVal {
      if ((!al_is_null(vz)) &&
        al_is_null(xa_air_blk_params(vz)) &&
        al_truthy(xa_be_a64_w256_vz_insts_p(xa_air_blk_insts(vz)))) {
        return xa_be_a64_w256_jmp_ref(vz);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(h2) || al_is_null(jvz)) {
      return nullptr;
    } else {
      const auto lim4 = xa_be_a64_w256_hdr_lim(
        xa_air_blk_insts(h4),
        int64_t{0},
        al_len(xa_air_blk_insts(h4)),
        nullptr
      );
      const auto lim2 = xa_be_a64_w256_hdr_lim(
        xa_air_blk_insts(h2),
        int64_t{0},
        al_len(xa_air_blk_insts(h2)),
        nullptr
      );
      const auto same_lim = ((!al_is_null(lim4)) && al_equal(lim4, lim2));
      const auto h4ps = xa_air_blk_params(h4);
      const auto h2ps = xa_air_blk_params(h2);
      const auto h4vs = xa_air_opt_loop_param_vars(h4ps, nullptr);
      const auto h2vs = xa_air_opt_loop_param_vars(h2ps, nullptr);
      const auto ex_ok = al_and(
        (!al_is_null(ex2)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_head(jvz), al_nth(int64_t{1}, ex2)),
            [&]() -> AlVal {
              return xa_be_a64_w256_exits_match_p(al_tail(jvz), al_nth(int64_t{2}, ex2), h4vs, h2vs);
            }
          );
        }
      );
      const auto chain_ok = al_and(
        ex_ok,
        [&]() -> AlVal {
          return al_and(
            al_equal(e4, e2),
            [&]() -> AlVal {
              return al_and(
                xa_be_a64_w256_ptys_eq_p(h4ps, h2ps),
                [&]() -> AlVal {
                  return xa_be_a64_w256_pfacts_ok_p(h4ps, h2ps, xa_be_a64_w256_param_vren(h2ps, h4ps, AlMap{}));
                }
              );
            }
          );
        }
      );
      const auto ent4 = al_nth(int64_t{1}, targs);
      if (al_truthy(same_lim)) {
        return al_list(
          b,
          ent4,
          al_if(al_truthy(pre_p), [&]() { return t2i; }, [&]() { return int64_t{-1}; }),
          h2i,
          vzi,
          al_head(jvz),
          al_tail(jvz),
          h4vs,
          al_sym("direct")
        );
      } else if (al_truthy(chain_ok)) {
        return al_list(
          b,
          ent4,
          al_if(al_truthy(pre_p), [&]() { return t2i; }, [&]() { return int64_t{-1}; }),
          h2i,
          vzi,
          al_head(jvz),
          al_tail(jvz),
          h4vs,
          (al_truthy(pre_p) ? al_sym("pre2") : al_sym("hdr2"))
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Collect validated `lv-avx2` select plans across `blocks[b..nb)`, returning `'bad` on any malformed select.
// local
[[nodiscard]] AlVal xa_be_a64_w256_sels(auto blocks, auto blkidx, auto preds_m, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-avx2"))) {
    const auto s = xa_be_a64_w256_one_sel(b, blocks, blkidx, preds_m);
    if (al_is_null(s)) {
      return al_sym("bad");
    } else {
      return xa_be_a64_w256_sels(
        blocks,
        blkidx,
        preds_m,
        al_fx_add(b, int64_t{1}),
        nb,
        al_cons(s, acc)
      );
    }
  } else {
    return xa_be_a64_w256_sels(blocks, blkidx, preds_m, al_fx_add(b, int64_t{1}), nb, acc);
  }
}

/// Apply the CFG updates for each validated select plan into `bmap` (id -> blk), returning `(bmap . taken)`.
// local
[[nodiscard]] AlVal xa_be_a64_w256_apply_cfg(auto sels, auto blocks, auto valtbl, auto bmap, auto taken) {
  if (al_is_null(sels)) {
    return al_cons(bmap, taken);
  } else {
    const auto s = al_head(sels);
    const auto b = al_nth(int64_t{0}, s);
    const auto ent4 = al_nth(int64_t{1}, s);
    const auto p2i = al_nth(int64_t{2}, s);
    const auto h2i = al_nth(int64_t{3}, s);
    const auto vzi = al_nth(int64_t{4}, s);
    const auto h0nm = al_nth(int64_t{5}, s);
    const auto hv = al_nth(int64_t{6}, s);
    const auto h4vs = al_nth(int64_t{7}, s);
    const auto mode = al_nth(int64_t{8}, s);
    const auto sblk = al_vec_ref(blocks, b);
    const auto h2blk = al_vec_ref(blocks, h2i);
    const auto h2nm = xa_air_blk_name(h2blk);
    const auto vzblk = al_vec_ref(blocks, vzi);
    const auto nsblk = xa_air_mk_blk(
      xa_air_blk_id(sblk),
      xa_air_blk_name(sblk),
      xa_air_blk_params(sblk),
      xa_air_blk_insts(sblk),
      xa_air_opt_loop_jump(ent4),
      xa_be_a64_w256_drop_avx2_attr(xa_air_blk_attrs(sblk), nullptr)
    );
    const auto vref = [&]() -> AlVal {
      if (al_eq(mode, al_sym("pre2"))) {
        return al_list(al_sym("blk-ref"), xa_air_blk_name(al_vec_ref(blocks, p2i)), h4vs);
      } else if (al_eq(mode, al_sym("hdr2"))) {
        return al_list(al_sym("blk-ref"), h2nm, h4vs);
      } else {
        return al_list(al_sym("blk-ref"), h0nm, hv);
      }
    }();
    const auto nvz = xa_air_mk_blk(
      xa_air_blk_id(vzblk),
      xa_air_blk_name(vzblk),
      nullptr,
      std::vector<AlVal>{},
      xa_air_opt_loop_jump(vref),
      xa_air_blk_attrs(vzblk)
    );
    const auto bm1 = al_put(al_put(bmap, b, nsblk), vzi, nvz);
    if (!(al_eq(mode, al_sym("pre2")))) {
      return xa_be_a64_w256_apply_cfg(al_tail(sels), blocks, valtbl, bm1, taken);
    } else {
      const auto p2blk = al_vec_ref(blocks, p2i);
      const auto h2ps = xa_air_blk_params(h2blk);
      const auto rn = xa_be_a64_w256_fresh_params(h2ps, valtbl, taken, nullptr);
      const auto p2ps = al_head(rn);
      const auto p2vs = xa_air_opt_loop_param_vars(p2ps, nullptr);
      const auto np2 = xa_air_mk_blk(
        xa_air_blk_id(p2blk),
        xa_air_blk_name(p2blk),
        p2ps,
        xa_air_blk_insts(p2blk),
        xa_air_opt_loop_jump(al_list(al_sym("blk-ref"), h2nm, p2vs)),
        xa_air_blk_attrs(p2blk)
      );
      return xa_be_a64_w256_apply_cfg(
        al_tail(sels),
        blocks,
        valtbl,
        al_put(bm1, p2i, np2),
        al_tail(rn)
      );
    }
  }
}

/// Allocate fresh parameter names matching parameter list `ps`, renaming intra-list `len-of` facts: returns `(new-params . taken)`.
// local
[[nodiscard]] AlVal xa_be_a64_w256_fresh_params(auto ps, auto valtbl, auto taken, [[maybe_unused]] auto acc) {
  const auto r = xa_be_a64_w256_fresh_names(ps, valtbl, taken, AlMap{}, nullptr);
  const auto vren = al_nth(int64_t{0}, r);
  const auto rps = xa_air_opt_bw_ren_defs(ps, vren, nullptr);
  return al_cons(rps, al_nth(int64_t{1}, r));
}

/// Allocate one fresh `a64w_p_*` name per param in `ps`, populating `vren` (`old -> (var new)`): returns `(vren taken)`.
// local
[[nodiscard]] AlVal xa_be_a64_w256_fresh_names(auto ps, auto valtbl, auto taken, auto vren, auto acc) {
  if (al_is_null(ps)) {
    return al_list(vren, taken);
  } else {
    const auto p = al_head(ps);
    const auto nm = xa_air_opt_licm_fresh("a64w_p", "_", int64_t{0}, valtbl, taken);
    return xa_be_a64_w256_fresh_names(
      al_tail(ps),
      valtbl,
      al_put(taken, nm, true),
      al_put(vren, xa_air_v_param_name(p), al_list(al_sym("var"), nm)),
      al_cons(nm, acc)
    );
  }
}

/// Emit or reuse `off + 16` for a paired 128-bit load/store: returns `(list off2 insts-rev offm taken)`.
// local
[[nodiscard]] AlVal xa_be_a64_w256_off16(auto off, auto valtbl, auto insts_rev, auto offm, auto taken) {
  if (al_is_pair(off) && al_eq(xa_air_v_op_tag(off), al_sym("imm-i"))) {
    return al_list(
      al_list(al_sym("imm-i"), al_fx_add(xa_air_v_op_arg1(off), int64_t{16})),
      insts_rev,
      offm,
      taken
    );
  } else if (al_has(offm, al_str(off))) {
    return al_list(al_get(offm, al_str(off)), insts_rev, offm, taken);
  } else {
    const auto nm = xa_air_opt_licm_fresh("a64w_o", "_", int64_t{0}, valtbl, taken);
    const auto op = al_list(al_sym("var"), nm);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(nm, "i64")),
      "l.add",
      al_list(off, al_list(al_sym("imm-i"), int64_t{16})),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      op,
      al_cons(ins, insts_rev),
      al_put(offm, al_str(off), op),
      al_put(taken, nm, true)
    );
  }
}

/// Lookup wide variable pair `(lo . hi)` in `wmap` for operand `op`, or nil if missing.
// local
[[nodiscard]] AlVal xa_be_a64_w256_get(auto op, auto wmap) {
  if (al_is_pair(op) &&
    al_eq(xa_air_v_op_tag(op), al_sym("var")) &&
    al_has(wmap, xa_air_v_op_arg1(op))) {
    return al_get(wmap, xa_air_v_op_arg1(op));
  } else {
    return nullptr;
  }
}

/// Split one instruction `ins` into 128-bit NEON equivalents: returns `(list insts-rev wmap offm taken)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_w256_split_one(auto ins, auto valtbl, auto insts_rev, auto wmap, auto offm, auto taken) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto ds = xa_air_inst_dsts(ins);
  const auto args = xa_air_inst_args(ins);
  const auto d0 = al_if(al_is_pair(ds), [&]() { return al_head(ds); }, [&]() { return nullptr; });
  const auto dnm = al_if(al_is_null(d0), [&]() { return ""; }, [&]() { return xa_air_v_dst_name(d0); });
  const auto dty = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_type(d0); });
  const auto has_w = al_or(
    xa_be_a64_v_wide_ty_p(dty),
    [&]() -> AlVal {
      return xa_be_a64_v_wide_ops_p(args, valtbl);
    }
  );
  if (al_equal(op, "v.zeroupper")) {
    return al_list(insts_rev, wmap, offm, taken);
  } else if (!al_truthy(has_w)) {
    return al_list(al_cons(ins, insts_rev), wmap, offm, taken);
  } else if (al_equal(op, "v.broadcast")) {
    const auto hty = xa_be_a64_w256_half_ty(dty);
    const auto has_t = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto src = al_if(al_truthy(has_t), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
    const auto n0 = xa_air_opt_licm_fresh("a64w_b", "_", int64_t{0}, valtbl, taken);
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(n0, hty)),
      "v.broadcast",
      al_list(al_list(al_sym("imm-type"), hty), src),
      nullptr,
      nullptr,
      nullptr
    );
    const auto v0 = al_list(al_sym("var"), n0);
    return al_list(
      al_cons(i0, insts_rev),
      al_put(wmap, dnm, al_cons(v0, v0)),
      offm,
      al_put(taken, n0, true)
    );
  } else if (al_equal(op, "v.load")) {
    const auto hty = xa_be_a64_w256_half_ty(dty);
    const auto has_t = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_t), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto base = al_nth(int64_t{0}, rem);
    const auto off = al_nth(int64_t{1}, rem);
    const auto o16 = xa_be_a64_w256_off16(off, valtbl, insts_rev, offm, taken);
    const auto n0 = xa_air_opt_licm_fresh("a64w_l", "_", int64_t{0}, valtbl, al_nth(int64_t{3}, o16));
    const auto t1 = al_put(al_nth(int64_t{3}, o16), n0, true);
    const auto n1 = xa_air_opt_licm_fresh("a64w_h", "_", int64_t{0}, valtbl, t1);
    const auto i0 = xa_air_mk_inst(
      al_list(al_list(n0, hty)),
      "v.load",
      al_list(al_list(al_sym("imm-type"), hty), base, off),
      nullptr,
      nullptr,
      nullptr
    );
    const auto i1 = xa_air_mk_inst(
      al_list(al_list(n1, hty)),
      "v.load",
      al_list(al_list(al_sym("imm-type"), hty), base, al_nth(int64_t{0}, o16)),
      nullptr,
      nullptr,
      nullptr
    );
    return al_list(
      al_cons(i1, al_cons(i0, al_nth(int64_t{1}, o16))),
      al_put(wmap, dnm, al_cons(al_list(al_sym("var"), n0), al_list(al_sym("var"), n1))),
      al_nth(int64_t{2}, o16),
      al_put(t1, n1, true)
    );
  } else if (al_equal(op, "v.store")) {
    const auto has_t = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
    const auto rem = al_if(al_truthy(has_t), [&]() { return al_tail(args); }, [&]() { return args; });
    const auto vty = al_if(al_truthy(has_t), [&]() { return xa_air_v_op_arg1(al_head(args)); }, [&]() { return xa_air_v_op_type(al_nth(int64_t{2}, rem), valtbl); });
    const auto hty = xa_be_a64_w256_half_ty(vty);
    const auto vh = xa_be_a64_w256_get(al_nth(int64_t{2}, rem), wmap);
    if (al_is_null(vh)) {
      return nullptr;
    } else {
      const auto base = al_nth(int64_t{0}, rem);
      const auto off = al_nth(int64_t{1}, rem);
      const auto o16 = xa_be_a64_w256_off16(off, valtbl, insts_rev, offm, taken);
      const auto i0 = xa_air_mk_inst(
        nullptr,
        "v.store",
        al_list(al_list(al_sym("imm-type"), hty), base, off, al_head(vh)),
        nullptr,
        nullptr,
        nullptr
      );
      const auto i1 = xa_air_mk_inst(
        nullptr,
        "v.store",
        al_list(al_list(al_sym("imm-type"), hty), base, al_nth(int64_t{0}, o16), al_tail(vh)),
        nullptr,
        nullptr,
        nullptr
      );
      return al_list(
        al_cons(i1, al_cons(i0, al_nth(int64_t{1}, o16))),
        wmap,
        al_nth(int64_t{2}, o16),
        al_nth(int64_t{3}, o16)
      );
    }
  } else {
    return xa_be_a64_w256_split_alu(op, dnm, dty, args, valtbl, insts_rev, wmap, offm, taken);
  }
}

/// Split a wide unary (`v.sqrt`), binary (`v.add`..`v.max`), or ternary (`v.fma`) op into two 128-bit NEON ops.
// local
[[nodiscard]] AlVal xa_be_a64_w256_split_alu(auto op, auto dnm, auto dty, auto args, auto valtbl, auto insts_rev, auto wmap, auto offm, auto taken) {
  const auto hty = xa_be_a64_w256_half_ty(dty);
  const auto a = xa_be_a64_w256_get(al_nth(int64_t{0}, args), wmap);
  const auto b = al_if((xa_list_len(args) >= int64_t{2}), [&]() { return xa_be_a64_w256_get(al_nth(int64_t{1}, args), wmap); }, [&]() { return nullptr; });
  const auto c = al_if((xa_list_len(args) >= int64_t{3}), [&]() { return xa_be_a64_w256_get(al_nth(int64_t{2}, args), wmap); }, [&]() { return nullptr; });
  const auto ok = [&]() -> AlVal {
    if (al_equal(op, "v.sqrt")) {
      return (!al_is_null(a));
    } else if (al_equal(op, "v.fma")) {
      return ((!al_is_null(a)) && (!al_is_null(b)) && (!al_is_null(c)));
    } else {
      return ((!al_is_null(a)) && (!al_is_null(b)));
    }
  }();
  if (al_is_null(hty) || (!al_truthy(ok))) {
    return nullptr;
  } else {
    const auto n0 = xa_air_opt_licm_fresh("a64w_l", "_", int64_t{0}, valtbl, taken);
    const auto t1 = al_put(taken, n0, true);
    const auto n1 = xa_air_opt_licm_fresh("a64w_h", "_", int64_t{0}, valtbl, t1);
    const auto a0 = [&]() -> AlVal {
      if (al_equal(op, "v.sqrt")) {
        return al_list(al_head(a));
      } else if (al_equal(op, "v.fma")) {
        return al_list(al_head(a), al_head(b), al_head(c));
      } else {
        return al_list(al_head(a), al_head(b));
      }
    }();
    const auto a1 = [&]() -> AlVal {
      if (al_equal(op, "v.sqrt")) {
        return al_list(al_tail(a));
      } else if (al_equal(op, "v.fma")) {
        return al_list(al_tail(a), al_tail(b), al_tail(c));
      } else {
        return al_list(al_tail(a), al_tail(b));
      }
    }();
    const auto i0 = xa_air_mk_inst(al_list(al_list(n0, hty)), op, a0, nullptr, nullptr, nullptr);
    const auto i1 = xa_air_mk_inst(al_list(al_list(n1, hty)), op, a1, nullptr, nullptr, nullptr);
    return al_list(
      al_cons(i1, al_cons(i0, insts_rev)),
      al_put(wmap, dnm, al_cons(al_list(al_sym("var"), n0), al_list(al_sym("var"), n1))),
      offm,
      al_put(t1, n1, true)
    );
  }
}

/// Split instructions `insts[i..n)` of one block: returns `(list new-insts-vec wmap taken)` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_w256_split_insts(auto insts, int64_t i, int64_t n, auto valtbl, auto acc, auto wmap, auto offm, auto taken) {
  if (i >= n) {
    return al_list(xa_air_list_to_vec(al_reverse(acc)), wmap, taken);
  } else {
    const auto r = xa_be_a64_w256_split_one(al_vec_ref(insts, i), valtbl, acc, wmap, offm, taken);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_be_a64_w256_split_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        valtbl,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r)
      );
    }
  }
}

/// Walk RPO block ids `rpo`, splitting all 256-bit instructions in each block into `bmap`: returns `bmap` or nil.
// local
[[nodiscard]] AlVal xa_be_a64_w256_walk_rpo(auto rpo, auto blocks, auto valtbl, auto bmap, auto wmap, auto taken) {
  if (al_is_null(rpo)) {
    return bmap;
  } else {
    const auto bid = al_head(rpo);
    const auto blk = al_if(al_has(bmap, bid), [&]() { return al_get(bmap, bid); }, [&]() { return al_vec_ref(blocks, bid); });
    const auto insts = xa_air_blk_insts(blk);
    const auto sr = xa_be_a64_w256_split_insts(
      insts,
      int64_t{0},
      al_len(insts),
      valtbl,
      nullptr,
      wmap,
      AlMap{},
      taken
    );
    if (al_is_null(sr)) {
      return nullptr;
    } else {
      const auto nb = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        al_nth(int64_t{0}, sr),
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
      );
      return xa_be_a64_w256_walk_rpo(
        al_tail(rpo),
        blocks,
        valtbl,
        al_put(bmap, bid, nb),
        al_nth(int64_t{1}, sr),
        al_nth(int64_t{2}, sr)
      );
    }
  }
}

/// Materialize updated blocks `0..nb-1` from `bmap` (falling back to original `blocks`) as a list.
// local
[[nodiscard]] AlVal xa_be_a64_w256_out_blks(auto blocks, auto bmap, int64_t b, int64_t nb, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    return xa_be_a64_w256_out_blks(
      blocks,
      bmap,
      al_fx_add(b, int64_t{1}),
      nb,
      al_cons(al_if(al_has(bmap, b), [&]() { return al_get(bmap, b); }, [&]() { return al_vec_ref(blocks, b); }), acc)
    );
  }
}

/// True when any block in `blocks[b..nb)` still defines or uses a vector type wider than 16 bytes.
// local
[[nodiscard]] AlVal xa_be_a64_w256_any_wide_p(auto blocks, int64_t b, int64_t nb, auto valtbl) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    if ((!al_truthy(xa_be_a64_w256_params_ok_p(xa_air_blk_params(blk)))) ||
      al_truthy(xa_be_a64_w256_insts_any_wide_p(insts, int64_t{0}, al_len(insts), valtbl))) {
      return true;
    } else {
      return xa_be_a64_w256_any_wide_p(blocks, al_fx_add(b, int64_t{1}), nb, valtbl);
    }
  }
}

/// True when any instruction in `insts[i..n)` still defines or uses a vector type wider than 16 bytes.
// local
[[nodiscard]] AlVal xa_be_a64_w256_insts_any_wide_p(auto insts, int64_t i, int64_t n, auto valtbl) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dty = al_if(al_is_pair(ds), [&]() { return xa_air_v_dst_type(al_head(ds)); }, [&]() { return nullptr; });
    if (al_truthy(xa_be_a64_v_wide_ty_p(dty)) ||
      al_truthy(xa_be_a64_v_wide_ops_p(xa_air_inst_args(ins), valtbl))) {
      return true;
    } else {
      return xa_be_a64_w256_insts_any_wide_p(insts, al_fx_add(i, int64_t{1}), n, valtbl);
    }
  }
}

/// Legalize dual-width `lv-avx2` 256-bit vector arms in `fn` into unconditional 2x128-bit NEON loops (chaining to the
/// 128-bit tail arm when `lim4 < lim2`), or fall back to `xa-air-opt-lv-avx2-strip-fn` on any unsupported shape.
[[nodiscard]] AlVal xa_be_a64_neon_w256_fn(auto fn) {
  if (!al_truthy(xa_air_opt_lv_avx2_p(fn))) {
    return fn;
  } else {
    const auto blocks = xa_air_fn_blocks(fn);
    const auto nb = al_len(blocks);
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pri = al_if(al_is_null(blkidx), [&]() { return nullptr; }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
    const auto sels = al_if(((!al_is_null(pri)) && al_truthy(xa_be_a64_w256_blks_ok_p(blocks, int64_t{0}, nb, valtbl))), [&]() { return xa_be_a64_w256_sels(blocks, blkidx, al_nth(int64_t{0}, pri), int64_t{0}, nb, nullptr); }, [&]() { return al_sym("bad"); });
    if (al_eq(sels, al_sym("bad")) || al_is_null(sels)) {
      return xa_air_opt_lv_avx2_strip_fn(fn);
    } else {
      const auto rw = xa_air_opt_lv_avx2_names(blocks, int64_t{0}, nb, AlMap{});
      const auto cfg = xa_be_a64_w256_apply_cfg(sels, blocks, valtbl, AlMap{}, AlMap{});
      const auto bm2 = xa_be_a64_w256_walk_rpo(
        al_nth(int64_t{1}, pri),
        blocks,
        valtbl,
        al_head(cfg),
        AlMap{},
        al_tail(cfg)
      );
      if (al_is_null(bm2)) {
        return xa_air_opt_lv_avx2_strip_fn(fn);
      } else {
        const auto f1 = xa_air_opt_l_cfg_dce(
          xa_air_opt_rebuild_fn(
            fn,
            xa_air_list_to_vec(xa_be_a64_w256_out_blks(blocks, bm2, int64_t{0}, nb, nullptr))
          )
        );
        const auto b1 = xa_air_fn_blocks(f1);
        const auto n1 = al_len(b1);
        const auto f2 = xa_air_opt_rebuild_fn(
          f1,
          xa_air_list_to_vec(
            xa_air_opt_loop_dce_blks(
              b1,
              int64_t{0},
              n1,
              rw,
              xa_air_pwf_uses(b1, int64_t{0}, n1, AlMap{}),
              nullptr
            )
          )
        );
        const auto b2 = xa_air_fn_blocks(f2);
        if (al_truthy(xa_air_opt_loop_attr_any_p(b2, int64_t{0}, al_len(b2), "lv-avx2")) ||
          al_truthy(xa_be_a64_w256_any_wide_p(b2, int64_t{0}, al_len(b2), xa_air_fn_valtbl(f2)))) {
          return xa_air_opt_lv_avx2_strip_fn(fn);
        } else {
          return f2;
        }
      }
    }
  }
}

/// True when `ty` is `(vec f32 4)`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_vf32_p(auto ty) {
  return (al_is_pair(ty) &&
    al_eq(al_head(ty), al_sym("vec")) &&
    al_equal(al_str(al_nth(int64_t{1}, ty)), "f32") &&
    al_equal(al_nth(int64_t{2}, ty), int64_t{4}));
}

/// True when `op` is a scalar `f32` producer whose result cannot be an unquieted sNaN.
// local
[[nodiscard]] AlVal xa_be_a64_fq_sf32_quiet_p(auto op) {
  return (al_equal(op, "l.cvt.f32.f64") ||
    al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc") ||
    al_equal(op, "l.fma"));
}

/// True when `op` is a `(vec f32 4)` op whose result cannot hold an unquieted sNaN.
// local
[[nodiscard]] AlVal xa_be_a64_fq_vf32_quiet_p(auto op) {
  return (al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.sqrt") ||
    al_equal(op, "v.fma"));
}

/// True when `op` is a `(vec f32 4)` binary op whose 2nd operand must be quieted for ARMv8 sNaN-priority parity.
// local
[[nodiscard]] AlVal xa_be_a64_fq_bin_p(auto op) {
  return (al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.min") ||
    al_equal(op, "v.max"));
}

/// Scan `insts[i..n)` collecting quiet scalar `f32` names in `sqm` and quiet `(vec f32 4)` names in `vqm`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_scan_insts(auto insts, int64_t i, int64_t n, auto sqm, auto vqm) {
  if (i >= n) {
    return al_cons(sqm, vqm);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_head(ds); }, [&]() { return nullptr; });
    const auto op = al_if(al_is_null(d0), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
    const auto dnm = al_if(al_is_null(d0), [&]() { return ""; }, [&]() { return al_nth(int64_t{0}, d0); });
    const auto dty = al_if(al_is_null(d0), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_type(d0); });
    const auto args = xa_air_inst_args(ins);
    const auto s1 = al_if((al_equal(dty, "f32") && al_truthy(xa_be_a64_fq_sf32_quiet_p(op))), [&]() { return al_put(sqm, dnm, true); }, [&]() { return sqm; });
    const auto v1 = [&]() -> AlVal {
      if (!al_truthy(xa_be_a64_fq_vf32_p(dty))) {
        return vqm;
      } else if (al_truthy(xa_be_a64_fq_vf32_quiet_p(op))) {
        return al_put(vqm, dnm, true);
      } else if (al_equal(op, "v.broadcast") && al_is_pair(args)) {
        const auto src = al_if(al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_head(args); });
        if (al_is_pair(src) &&
          (al_eq(xa_air_v_op_tag(src), al_sym("imm-f")) ||
            (al_eq(xa_air_v_op_tag(src), al_sym("var")) && al_has(s1, al_nth(int64_t{1}, src))))) {
          return al_put(vqm, dnm, true);
        } else {
          return vqm;
        }
      } else {
        return vqm;
      }
    }();
    return xa_be_a64_fq_scan_insts(insts, al_fx_add(i, int64_t{1}), n, s1, v1);
  }
}

/// Scan all blocks `blocks[b..nb)` in order to build `(sqm . vqm)` of guaranteed-quiet `f32`/`(vec f32 4)` defs.
// local
[[nodiscard]] AlVal xa_be_a64_fq_scan_blks(auto blocks, int64_t b, int64_t nb, auto sqm, auto vqm) {
  if (b >= nb) {
    return vqm;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    const auto r = xa_be_a64_fq_scan_insts(insts, int64_t{0}, al_len(insts), sqm, vqm);
    return xa_be_a64_fq_scan_blks(blocks, al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r));
  }
}

/// True when operand `a` is already guaranteed quiet in `vqm`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_op_quiet_p(auto a, auto vqm) {
  return (al_is_pair(a) &&
    al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
    al_has(vqm, al_nth(int64_t{1}, a)));
}

/// True when any instruction in `insts[i..n)` needs an `f32` operand quieted under `vqm`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_need_insts_p(auto insts, int64_t i, int64_t n, auto vqm) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dty = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_type(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_if(al_truthy(xa_be_a64_fq_vf32_p(dty)), [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); }, [&]() { return ""; });
    const auto args = xa_air_inst_args(ins);
    const auto hit = al_or(
      al_and(
        xa_be_a64_fq_bin_p(op),
        [&]() -> AlVal {
          return ((xa_list_len(args) == int64_t{2}) &&
            (!(al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(int64_t{1}, args), vqm)))));
        }
      ),
      [&]() -> AlVal {
        return (al_equal(op, "v.fma") &&
          (xa_list_len(args) == int64_t{3}) &&
          ((!(al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(int64_t{1}, args), vqm)))) ||
            (!(al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(int64_t{2}, args), vqm))))));
      }
    );
    if (al_truthy(hit)) {
      return true;
    } else {
      return xa_be_a64_fq_need_insts_p(insts, al_fx_add(i, int64_t{1}), n, vqm);
    }
  }
}

/// Collect block ids in `blocks[b..nb)` that need `f32` operand quieting under `vqm`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_need_blks(auto blocks, int64_t b, int64_t nb, auto vqm, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_be_a64_fq_need_blks(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      vqm,
      al_if(al_truthy(xa_be_a64_fq_need_insts_p(insts, int64_t{0}, al_len(insts), vqm)), [&]() { return al_cons(b, acc); }, [&]() { return acc; })
    );
  }
}

/// Filter predecessor id `drop` out of predecessor list `ps`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_drop_pred(auto ps, int64_t drop, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_head(ps) == drop) {
    return xa_be_a64_fq_drop_pred(al_tail(ps), drop, acc);
  } else {
    return xa_be_a64_fq_drop_pred(al_tail(ps), drop, al_cons(al_head(ps), acc));
  }
}

/// Dominating call-free preheader id for loop body `b`, or `b` itself when `b` has no unique outside preheader.
// local
[[nodiscard]] AlVal xa_be_a64_fq_pre_id(int64_t b, auto preds_m) {
  const auto ps = al_get(preds_m, b);
  if (al_is_pair(ps) &&
    al_is_null(al_tail(ps)) &&
    (!(al_head(ps) == b)) &&
    (!(al_head(ps) == int64_t{0}))) {
    const auto out = xa_be_a64_fq_drop_pred(al_get(preds_m, al_head(ps)), b, nullptr);
    if (al_is_pair(out) &&
      al_is_null(al_tail(out)) &&
      (!(al_head(out) == b)) &&
      (!(al_head(out) == al_head(ps)))) {
      return al_head(out);
    } else {
      return b;
    }
  } else {
    return b;
  }
}

/// Build the 3 instructions materializing `(vec f32 4)` `-0.0f` broadcast: returns `(list var-op insts-list taken)`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_mk_nz(auto valtbl, auto taken) {
  const auto n0 = xa_air_opt_licm_fresh("fq_nz", "_", int64_t{0}, valtbl, taken);
  const auto t0 = al_put(taken, n0, true);
  const auto n1 = xa_air_opt_licm_fresh("fq_nf", "_", int64_t{0}, valtbl, t0);
  const auto t1 = al_put(t0, n1, true);
  const auto n2 = xa_air_opt_licm_fresh("fq_vnz", "_", int64_t{0}, valtbl, t1);
  const auto t2 = al_put(t1, n2, true);
  const auto vty = sexp(al_sym("vec"), "f32", int64_t{4});
  const auto i0 = xa_air_mk_inst(
    al_list(al_list(n0, "f64")),
    "l.bitcast",
    al_list(
      al_list(al_sym("imm-type"), "f64"),
      al_list(al_sym("imm-i"), int64_t{-9223372036854775807LL-1})
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i1 = xa_air_mk_inst(
    al_list(al_list(n1, "f32")),
    "l.cvt.f32.f64",
    al_list(al_list(al_sym("var"), n0)),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i2 = xa_air_mk_inst(
    al_list(al_list(n2, vty)),
    "v.broadcast",
    al_list(al_list(al_sym("imm-type"), vty), al_list(al_sym("var"), n1)),
    nullptr,
    nullptr,
    nullptr
  );
  return al_list(al_list(al_sym("var"), n2), al_list(i0, i1, i2), t2);
}

/// Quiet one `(vec f32 4)` operand `a` via `(v.add a vnz)` memoized in `bqm`: returns `(list opnd insts-rev bqm taken)`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_quiet_one(auto a, auto vnz, auto vqm, auto valtbl, auto acc, auto bqm, auto taken) {
  if (al_truthy(xa_be_a64_fq_op_quiet_p(a, vqm))) {
    return al_list(a, acc, bqm, taken);
  } else if (al_is_pair(a) &&
    al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
    al_has(bqm, al_nth(int64_t{1}, a))) {
    return al_list(al_get(bqm, al_nth(int64_t{1}, a)), acc, bqm, taken);
  } else {
    const auto nm = xa_air_opt_licm_fresh("fq_v", "_", int64_t{0}, valtbl, taken);
    const auto vo = al_list(al_sym("var"), nm);
    const auto ins = xa_air_mk_inst(
      al_list(al_list(nm, sexp(al_sym("vec"), "f32", int64_t{4}))),
      "v.add",
      al_list(a, vnz),
      nullptr,
      nullptr,
      nullptr
    );
    const auto bqm1 = al_if((al_is_pair(a) && al_eq(xa_air_v_op_tag(a), al_sym("var"))), [&]() { return al_put(bqm, al_nth(int64_t{1}, a), vo); }, [&]() { return bqm; });
    return al_list(vo, al_cons(ins, acc), bqm1, al_put(taken, nm, true));
  }
}

/// Rewrite instructions `insts[i..n)` of one block using `-0.0f` vector `vnz`: returns `(list new-insts-list taken)`.
// local
[[nodiscard]] AlVal xa_be_a64_fq_rw_insts(auto insts, int64_t i, int64_t n, auto vnz, auto vqm, auto valtbl, auto acc, auto bqm, auto taken) {
  if (i >= n) {
    return al_list(al_reverse(acc), taken);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dty = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_air_v_dst_type(al_head(ds)); }, [&]() { return nullptr; });
    const auto op = al_if(al_truthy(xa_be_a64_fq_vf32_p(dty)), [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); }, [&]() { return ""; });
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_be_a64_fq_bin_p(op)) &&
      (xa_list_len(args) == int64_t{2}) &&
      (!(al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(int64_t{1}, args), vqm))))) {
      const auto q1 = xa_be_a64_fq_quiet_one(al_nth(int64_t{1}, args), vnz, vqm, valtbl, acc, bqm, taken);
      const auto ni = xa_air_mk_inst(
        ds,
        op,
        al_list(al_nth(int64_t{0}, args), al_nth(int64_t{0}, q1)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_be_a64_fq_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vnz,
        vqm,
        valtbl,
        al_cons(ni, al_nth(int64_t{1}, q1)),
        al_nth(int64_t{2}, q1),
        al_nth(int64_t{3}, q1)
      );
    } else if (al_equal(op, "v.fma") &&
      (xa_list_len(args) == int64_t{3}) &&
      ((!(al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(int64_t{1}, args), vqm)))) ||
        (!(al_truthy(xa_be_a64_fq_op_quiet_p(al_nth(int64_t{2}, args), vqm)))))) {
      const auto q1 = xa_be_a64_fq_quiet_one(al_nth(int64_t{1}, args), vnz, vqm, valtbl, acc, bqm, taken);
      const auto q2 = xa_be_a64_fq_quiet_one(
        al_nth(int64_t{2}, args),
        vnz,
        vqm,
        valtbl,
        al_nth(int64_t{1}, q1),
        al_nth(int64_t{2}, q1),
        al_nth(int64_t{3}, q1)
      );
      const auto ni = xa_air_mk_inst(
        ds,
        op,
        al_list(al_nth(int64_t{0}, args), al_nth(int64_t{0}, q1), al_nth(int64_t{0}, q2)),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_be_a64_fq_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vnz,
        vqm,
        valtbl,
        al_cons(ni, al_nth(int64_t{1}, q2)),
        al_nth(int64_t{2}, q2),
        al_nth(int64_t{3}, q2)
      );
    } else {
      return xa_be_a64_fq_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        vnz,
        vqm,
        valtbl,
        al_cons(ins, acc),
        bqm,
        taken
      );
    }
  }
}

/// Apply `f32` operand quieting across all needed block ids `bids`, hoisting `-0.0f` into preheaders when possible.
// local
[[nodiscard]] AlVal xa_be_a64_fq_apply(auto bids, auto blocks, auto preds_m, auto vqm, auto valtbl, auto bmap, auto pnz, auto taken) {
  if (al_is_null(bids)) {
    return bmap;
  } else {
    const auto bid = al_head(bids);
    const auto pid = xa_be_a64_fq_pre_id(bid, preds_m);
    const auto have = al_has(pnz, pid);
    const auto mk = al_if(al_truthy(have), [&]() { return nullptr; }, [&]() { return xa_be_a64_fq_mk_nz(valtbl, taken); });
    const auto vnz = al_if(al_truthy(have), [&]() { return al_get(pnz, pid); }, [&]() { return al_nth(int64_t{0}, mk); });
    const auto t1 = al_if(al_truthy(have), [&]() { return taken; }, [&]() { return al_nth(int64_t{2}, mk); });
    const auto pnz1 = al_if(al_truthy(have), [&]() { return pnz; }, [&]() { return al_put(pnz, pid, vnz); });
    const auto bm1 = [&]() -> AlVal {
      if (al_truthy(have) || (pid == bid)) {
        return bmap;
      } else {
        const auto pb = al_if(al_has(bmap, pid), [&]() { return al_get(bmap, pid); }, [&]() { return al_vec_ref(blocks, pid); });
        const auto pis = xa_air_opt_vec_to_rev_list(
          xa_air_blk_insts(pb),
          int64_t{0},
          al_len(xa_air_blk_insts(pb)),
          nullptr
        );
        const auto npi = xa_air_list_to_vec(al_append(al_reverse(pis), al_nth(int64_t{1}, mk)));
        return al_put(bmap, pid, xa_air_mk_blk(
          xa_air_blk_id(pb),
          xa_air_blk_name(pb),
          xa_air_blk_params(pb),
          npi,
          xa_air_blk_term(pb),
          xa_air_blk_attrs(pb)
        ));
      }
    }();
    const auto blk = al_if(al_has(bm1, bid), [&]() { return al_get(bm1, bid); }, [&]() { return al_vec_ref(blocks, bid); });
    const auto insts = xa_air_blk_insts(blk);
    const auto rw = xa_be_a64_fq_rw_insts(
      insts,
      int64_t{0},
      al_len(insts),
      vnz,
      vqm,
      valtbl,
      nullptr,
      AlMap{},
      t1
    );
    const auto out_l = al_if(((!al_truthy(have)) && (pid == bid)), [&]() { return al_append(al_nth(int64_t{1}, mk), al_nth(int64_t{0}, rw)); }, [&]() { return al_nth(int64_t{0}, rw); });
    const auto nb = xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      xa_air_list_to_vec(out_l),
      xa_air_blk_term(blk),
      xa_air_blk_attrs(blk)
    );
    return xa_be_a64_fq_apply(
      al_tail(bids),
      blocks,
      preds_m,
      vqm,
      valtbl,
      al_put(bm1, bid, nb),
      pnz1,
      al_nth(int64_t{1}, rw)
    );
  }
}

/// AArch64-only pre-RA pass quieting non-quiet `(vec f32 4)` second/third operands (`v.add`/`v.sub`/`v.mul`/`v.min`/
/// `v.max`/`v.fma`) so `(qNaN, sNaN)` matches scalar widened `fcvt d, s` NaN priority bit-for-bit.
[[nodiscard]] AlVal xa_be_a64_neon_f32_quiet_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  const auto vqm = xa_be_a64_fq_scan_blks(blocks, int64_t{0}, nb, AlMap{}, AlMap{});
  const auto bids = xa_be_a64_fq_need_blks(blocks, int64_t{0}, nb, vqm, nullptr);
  if (al_is_null(bids)) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto pri = al_if(al_is_null(blkidx), [&]() { return nullptr; }, [&]() { return xa_air_opt_blks_pri(blocks, blkidx); });
    const auto preds_m = al_if(al_is_null(pri), [&]() { return AlMap{}; }, [&]() { return al_nth(int64_t{0}, pri); });
    const auto bmap = xa_be_a64_fq_apply(
      bids,
      blocks,
      preds_m,
      vqm,
      xa_air_fn_valtbl(fn),
      AlMap{},
      AlMap{},
      AlMap{}
    );
    return xa_air_opt_rebuild_fn(
      fn,
      xa_air_list_to_vec(xa_be_a64_w256_out_blks(blocks, bmap, int64_t{0}, nb, nullptr))
    );
  }
}

