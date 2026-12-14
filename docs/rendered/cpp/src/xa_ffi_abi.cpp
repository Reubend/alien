// [Alien pure view (cpp) | 212 fns, 0 structs | 1 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] AlVal xa_ffi_parse_params_loop_opts(auto ps, auto seen, auto acc, auto ctx, auto allow_cfn, auto in_cfn);
[[nodiscard]] AlVal xa_ffi_sigs_equal_p(auto p1, auto r1, auto p2, auto r2);
[[nodiscard]] AlVal xa_ffi_internal_prefix(auto s);
[[nodiscard]] AlVal xa_ffi_sig_type_key(auto params, auto rty);
[[nodiscard]] AlVal xa_ffi_cb_rw_bnds(auto bnds, auto out, auto afns);
[[nodiscard]] AlVal xa_ffi_cb_rw_clauses(auto cls, auto keep_head, auto out, auto afns);
[[nodiscard]] AlVal xa_ffi_cb_rw_list(auto xs, auto out, auto afns);
[[nodiscard]] AlVal xa_ffi_append_tail(auto xs, auto tl);
[[nodiscard]] AlVal xa_ffi_append_tail_loop(auto rxs, auto acc);
[[nodiscard]] AlVal xa_ffi_push_any_ltr(auto xs, auto stk);
[[nodiscard]] AlVal xa_ffi_cmod_cb_used_p(auto cmod);
[[nodiscard]] AlVal xa_ffi_push_case_bodies(auto cls, auto cb_env, auto stk);
[[nodiscard]] AlVal xa_ffi_list_len_ok_p(auto xs);
[[nodiscard]] AlVal xa_ffi_cb_body_env(auto body);
[[nodiscard]] AlVal xa_ffi_last_elem(auto xs);
[[nodiscard]] AlVal xa_ffi_sanitize_param_loop(auto s, auto i, auto n, auto acc);
[[nodiscard]] AlVal xa_ffi_c_param_name(auto raw, auto idx);
[[nodiscard]] AlVal xa_ffi_c_fn_ty_p(auto fty);

/// Construct a normalized extern-c declaration record: (extern-c alien-name c-sym params-typed ret-type).
[[nodiscard]] AlVal xa_ffi_mk_extern(auto alien_name, auto c_sym, auto params_typed, auto ret_type) {
  return al_list(al_sym("extern-c"), alien_name, c_sym, params_typed, ret_type);
}

/// Construct a normalized export-c declaration record: (export-c c-sym alien-fn params-typed ret-type [on-error]).
[[nodiscard]] AlVal xa_ffi_mk_export(auto c_sym, auto alien_fn, auto params_typed, auto ret_type) {
  return al_list(al_sym("export-c"), c_sym, alien_fn, params_typed, ret_type);
}

/// Construct a normalized export-c declaration record with an optional non-zero integer error sentinel at slot 5.
[[nodiscard]] AlVal xa_ffi_mk_export_err(auto c_sym, auto alien_fn, auto params_typed, auto ret_type, auto on_error) {
  if (al_is_null(on_error) || al_equal(on_error, int64_t{0})) {
    return al_list(al_sym("export-c"), c_sym, alien_fn, params_typed, ret_type);
  } else {
    return al_list(al_sym("export-c"), c_sym, alien_fn, params_typed, ret_type, on_error);
  }
}

/// Return the Alien-side binding name of an extern-c declaration.
[[nodiscard]] AlVal xa_ffi_ext_alien_name(auto d) {
  return al_nth(int64_t{1}, d);
}

/// Return the logical C linker symbol name of an extern-c declaration.
[[nodiscard]] AlVal xa_ffi_ext_c_sym(auto d) {
  return al_nth(int64_t{2}, d);
}

/// Return the typed parameter list ((name . ffi-ty) ...) of an extern-c declaration.
[[nodiscard]] AlVal xa_ffi_ext_params(auto d) {
  return al_nth(int64_t{3}, d);
}

/// Return the FFI return type string of an extern-c declaration.
[[nodiscard]] AlVal xa_ffi_ext_ret(auto d) {
  return al_nth(int64_t{4}, d);
}

/// Return the logical C linker symbol name of an export-c declaration.
[[nodiscard]] AlVal xa_ffi_exp_c_sym(auto d) {
  return al_nth(int64_t{1}, d);
}

/// Return the target Alien function name of an export-c declaration.
[[nodiscard]] AlVal xa_ffi_exp_alien_fn(auto d) {
  return al_nth(int64_t{2}, d);
}

/// Return the typed parameter list ((name . ffi-ty) ...) of an export-c declaration.
[[nodiscard]] AlVal xa_ffi_exp_params(auto d) {
  return al_nth(int64_t{3}, d);
}

/// Return the FFI return type string of an export-c declaration.
[[nodiscard]] AlVal xa_ffi_exp_ret(auto d) {
  return al_nth(int64_t{4}, d);
}

/// Return the compile-time integer error sentinel of an export-c declaration (default 0).
[[nodiscard]] AlVal xa_ffi_exp_on_error(auto d) {
  const auto t5 = al_tail(al_tail(al_tail(al_tail(al_tail(d)))));
  if (al_is_pair(t5)) {
    return al_head(t5);
  } else {
    return int64_t{0};
  }
}

/// Check whether an ASCII byte code is a valid C identifier leading character (`A-Z`, `a-z`, `_`).
[[nodiscard]] AlVal xa_ffi_c_ident_start_p(auto c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    (c == int64_t{95}));
}

/// Check whether an ASCII byte code is a valid C identifier continuation character (`A-Z`, `a-z`, `0-9`, `_`).
[[nodiscard]] AlVal xa_ffi_c_ident_cont_p(auto c) {
  return al_or(
    xa_ffi_c_ident_start_p(c),
    [&]() -> AlVal {
      return ((c >= int64_t{48}) && (c <= int64_t{57}));
    }
  );
}

/// Tail-recursively verify every character in `s` from index `i` to `n` is a valid C identifier continuation.
[[nodiscard]] AlVal xa_ffi_c_ident_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xa_ffi_c_ident_cont_p(al_at(s, i)))) {
    return xa_ffi_c_ident_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Return true when `s` is a non-empty string matching `^[A-Za-z_][A-Za-z0-9_]*$`.
[[nodiscard]] AlVal xa_ffi_c_ident_p(auto s) {
  if (al_is_null(al_is_str(s)) || (al_len(s) == int64_t{0})) {
    return nullptr;
  } else if (al_truthy(xa_ffi_c_ident_start_p(al_at_c<0>(s)))) {
    return xa_ffi_c_ident_loop(s, int64_t{1}, al_len(s));
  } else {
    return nullptr;
  }
}

/// Return the first internal linker namespace matched by a C symbol spelling, or nil.
[[nodiscard]] AlVal xa_ffi_internal_sym_prefix(auto s, auto prefixes) {
  if (al_is_null(prefixes)) {
    return nullptr;
  } else {
    const auto p = al_head(prefixes);
    if ((al_len(s) >= al_len(p)) && al_equal(al_sub(s, int64_t{0}, al_len(p)), p)) {
      return p;
    } else {
      return xa_ffi_internal_sym_prefix(s, al_tail(prefixes));
    }
  }
}

/// Keep foreign declarations distinct from backend/runtime symbols, including after target mangling; a symbol in the
/// rt_/xa_/acr_ runtime namespaces also names that namespace in the diagnostic.
[[nodiscard]] AlVal xa_ffi_check_c_symbol_namespace(auto s) {
  const auto p = xa_ffi_internal_sym_prefix(
    s,
    al_list(
      "__alien_",
      "__xa_",
      "rt_",
      "xfn_",
      "xclo_",
      "xstr_",
      "xsym_",
      "xsymn_",
      "xbig_",
      "xbign_",
      "xen_",
      "xq_"
    )
  );
  const auto ip = xa_ffi_internal_prefix(s);
  if (al_is_null(p)) {
    return true;
  } else if (al_is_null(ip)) {
    throw std::runtime_error(al_str(al_cat("FFI error: C symbol uses reserved internal prefix ", al_cat(p, al_cat(": ", s)))));
  } else {
    throw std::runtime_error(al_str(al_cat("FFI error: C symbol uses reserved internal prefix ", al_cat(p, al_cat(": ", al_cat(s, al_cat(" (the internal runtime namespace ", al_cat(ip, ")"))))))));
  }
}

/// Return true when `--lib-prefix` is empty or a valid C identifier.
[[nodiscard]] AlVal xa_ffi_lib_prefix_valid_p(auto pfx) {
  return al_and(
    al_is_str(pfx),
    [&]() -> AlVal {
      return al_or((al_len(pfx) == int64_t{0}), [&]() -> AlVal { return xa_ffi_c_ident_p(pfx); });
    }
  );
}

/// Tail-recursively compute the length of a proper list, returning -1 for improper lists.
[[nodiscard]] AlVal xa_ffi_list_len_loop(auto xs, auto n) {
  if (al_is_null(xs)) {
    return n;
  } else if (al_is_pair(xs)) {
    return xa_ffi_list_len_loop(al_tail(xs), al_fx_add(n, int64_t{1}));
  } else {
    return int64_t{-1};
  }
}

/// Return the length of proper list `xs`, or -1 if `xs` is improper.
[[nodiscard]] AlVal xa_ffi_list_len(auto xs) {
  return xa_ffi_list_len_loop(xs, int64_t{0});
}

/// Test whether string `s` appears in string list `xs`.
[[nodiscard]] AlVal xa_ffi_str_in_p(auto s, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xa_ffi_str_in_p(s, al_tail(xs));
  }
}

/// Normalize an FFI type token to its ABI spelling, including `int` as an alias for `i64`.
[[nodiscard]] AlVal xa_ffi_type_tok(auto x) {
  const auto ty = [&]() -> AlVal {
    if (al_is_sym(x)) {
      return al_string_downcase(al_str(x));
    } else if (al_is_str(x)) {
      return al_string_downcase(x);
    } else {
      return nullptr;
    }
  }();
  if (al_equal(ty, "int")) {
    return "i64";
  } else {
    return ty;
  }
}

/// Return true when `ty` is in the closed atomic FFI parameter type subset (excludes `void` and `c-fn`).
[[nodiscard]] AlVal xa_ffi_atomic_param_type_valid_p(auto ty) {
  return (al_is_str(ty) &&
    (al_equal(ty, "i64") ||
      al_equal(ty, "u64") ||
      al_equal(ty, "i32") ||
      al_equal(ty, "u32") ||
      al_equal(ty, "f64") ||
      al_equal(ty, "f32") ||
      al_equal(ty, "bool") ||
      al_equal(ty, "c-ptr") ||
      al_equal(ty, "c-str") ||
      al_equal(ty, "c-bytes") ||
      al_equal(ty, "c-mut-bytes")));
}

/// Return true when `ty` is a valid FFI parameter type (atomic or structured `c-fn` callback).
[[nodiscard]] AlVal xa_ffi_param_type_valid_p(auto ty) {
  return al_or(xa_ffi_atomic_param_type_valid_p(ty), [&]() -> AlVal { return xa_ffi_c_fn_ty_p(ty); });
}

/// Return true when `ty` is in the closed FFI return type subset (excludes `c-str` and `c-fn`).
[[nodiscard]] AlVal xa_ffi_ret_type_valid_p(auto ty) {
  return (al_is_str(ty) &&
    (al_equal(ty, "i64") ||
      al_equal(ty, "u64") ||
      al_equal(ty, "i32") ||
      al_equal(ty, "u32") ||
      al_equal(ty, "f64") ||
      al_equal(ty, "f32") ||
      al_equal(ty, "bool") ||
      al_equal(ty, "c-ptr") ||
      al_equal(ty, "void")));
}

/// Return the parameter list `((name . ffi-ty) ...)` of a structured `(c-fn ...)` type AST.
[[nodiscard]] AlVal xa_ffi_c_fn_params(auto fty) {
  return al_nth(int64_t{1}, fty);
}

/// Return the return type string of a structured `(c-fn ...)` type AST.
[[nodiscard]] AlVal xa_ffi_c_fn_ret(auto fty) {
  return al_nth(int64_t{2}, fty);
}

/// Return true when raw S-expression `x` has head symbol `c-fn` (case-insensitive).
[[nodiscard]] AlVal xa_ffi_raw_c_fn_form_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    al_equal(al_string_downcase(al_str(al_head(x))), "c-fn"));
}

/// Return true when FFI type `ty` is passed/returned in a floating-point register (`f64` or `f32`).
[[nodiscard]] AlVal xa_ffi_type_is_fpr_p(auto ty) {
  return (al_is_str(ty) && (al_equal(ty, "f64") || al_equal(ty, "f32")));
}

/// Map an FFI boundary type (atomic string or `c-fn`) to its gradual-type normal form. Only `i32`/`u32` values always
/// fit the 61-bit fixnum `1` (int/i64); `i64`, `u64`, `c-ptr` and `c-fn` words marshal to a BigInt outside
/// [-2^60, 2^60-1], so they normalize to `0` (any) and never get a fixnum guard; else `"f64"`, `"bool"`, `"str"`.
[[nodiscard]] AlVal xa_ffi_type_to_alien_norm(auto ty) {
  if (al_truthy(xa_ffi_c_fn_ty_p(ty))) {
    return int64_t{0};
  } else if (al_equal(ty, "i32") || al_equal(ty, "u32")) {
    return int64_t{1};
  } else if (al_equal(ty, "f64") || al_equal(ty, "f32")) {
    return "f64";
  } else if (al_equal(ty, "bool")) {
    return "bool";
  } else if (al_equal(ty, "c-str") || al_equal(ty, "c-bytes")) {
    return "str";
  } else if (al_equal(ty, "c-mut-bytes")) {
    return "mut-bytes";
  } else {
    return int64_t{0};
  }
}

/// Extract the lowercased atomic raw type symbol string from `raw-ty`, or nil if absent/compound.
[[nodiscard]] AlVal xa_ffi_raw_type_atom(auto raw_ty) {
  if (al_is_null(raw_ty)) {
    return nullptr;
  } else if (al_is_sym(raw_ty)) {
    return al_string_downcase(al_str(raw_ty));
  } else if (al_is_str(raw_ty)) {
    return al_string_downcase(raw_ty);
  } else {
    return nullptr;
  }
}

/// Check exact §3.2 Alien type compatibility between an FFI boundary type and an Alien param/return annotation. `any`,
/// unannotated, and exact `int` (`norm-ty = "int"`) targets carry the full 64-bit range of `i64`/`u64`/`c-ptr` (BigInt
/// outside the fixnum range); `i64` and `fixnum` (`norm-ty = 1`) are the 61-bit checked form, rejected for `u64`/`c-ptr`.
[[nodiscard]] AlVal xa_ffi_alien_type_compat_p(auto ffi_ty, auto norm_ty, auto raw_ty, auto is_ret_p) {
  const auto ratom = xa_ffi_raw_type_atom(raw_ty);
  if (al_truthy(is_ret_p) && al_equal(ffi_ty, "void")) {
    return true;
  } else if (al_equal(norm_ty, int64_t{0}) && (al_is_null(ratom) || al_equal(ratom, "any"))) {
    return true;
  } else if (al_equal(ffi_ty, "i64")) {
    return ((al_equal(norm_ty, int64_t{1}) || al_equal(norm_ty, "int")) &&
      (al_is_null(ratom) ||
        al_equal(ratom, "int") ||
        al_equal(ratom, "i64") ||
        al_equal(ratom, "fixnum")));
  } else if (al_equal(ffi_ty, "u64") || al_equal(ffi_ty, "c-ptr")) {
    return (al_equal(norm_ty, "int") && (al_is_null(ratom) || al_equal(ratom, "int")));
  } else if (al_equal(ffi_ty, "i32") || al_equal(ffi_ty, "u32")) {
    return ((al_equal(norm_ty, int64_t{1}) || al_equal(norm_ty, "int")) &&
      (al_is_null(ratom) ||
        al_equal(ratom, "i64") ||
        al_equal(ratom, "int") ||
        al_equal(ratom, "fixnum")));
  } else if (al_equal(ffi_ty, "f64") || al_equal(ffi_ty, "f32")) {
    return al_equal(norm_ty, "f64");
  } else if (al_equal(ffi_ty, "bool")) {
    return al_equal(norm_ty, "bool");
  } else if (al_equal(ffi_ty, "c-str") || al_equal(ffi_ty, "c-bytes")) {
    return al_equal(norm_ty, "str");
  } else if (al_equal(ffi_ty, "c-mut-bytes")) {
    return al_equal(norm_ty, "mut-bytes");
  } else {
    return nullptr;
  }
}

/// Parse and validate a structured `(c-fn ((p0 ty0) ...) -> ret-ty)` callback type (non-nested atomic members only in v2.0).
[[nodiscard]] AlVal xa_ffi_parse_c_fn_type(auto raw, auto ctx) {
  if (al_is_null(al_is_pair(raw)) || (!(xa_ffi_list_len(raw) == int64_t{4}))) {
    throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": c-fn type requires (c-fn ((p0 ty0) ...) -> ret-ty)"))));
  } else {
    const auto raw_ps = al_nth(int64_t{1}, raw);
    const auto arrow = al_nth(int64_t{2}, raw);
    const auto raw_ret = al_nth(int64_t{3}, raw);
    if (xa_ffi_list_len(raw_ps) < int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": c-fn parameter list must be a proper list"))));
    } else if (xa_ffi_list_len(raw_ps) > int64_t{16}) {
      throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": c-fn has too many parameters (max 16)"))));
    } else if (al_is_null(al_is_sym(arrow)) || (!(al_equal(al_str(arrow), "->")))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": c-fn expected -> before return type"))));
    } else if (al_truthy(xa_ffi_raw_c_fn_form_p(raw_ret))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": nested c-fn return types are not supported in v2.0"))));
    } else {
      const auto ps = xa_ffi_parse_params_loop_opts(
        raw_ps,
        nullptr,
        nullptr,
        al_cat(ctx, " c-fn"),
        nullptr,
        true
      );
      const auto rty = xa_ffi_type_tok(raw_ret);
      if (al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes")) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": ", al_cat(rty, " is param-only and disallowed as c-fn return type"))))));
      } else if (al_is_null(xa_ffi_ret_type_valid_p(rty))) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": invalid c-fn return type ", al_str(raw_ret))))));
      } else {
        return al_list(al_sym("c-fn"), ps, rty);
      }
    }
  }
}

/// Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)`, optionally allowing `c-fn`.
[[nodiscard]] AlVal xa_ffi_parse_params_loop_opts(auto ps, auto seen, auto acc, auto ctx, auto allow_cfn, auto in_cfn) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (al_is_null(al_is_pair(p)) ||
      (!(xa_ffi_list_len(p) == int64_t{2})) ||
      al_is_null(al_is_sym(al_head(p)))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": parameter must be (name type)"))));
    } else {
      const auto pnm = al_str(al_head(p));
      const auto raw_ty = al_nth(int64_t{1}, p);
      if (al_truthy(xa_ffi_str_in_p(pnm, seen))) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": duplicate parameter name ", pnm)))));
      } else if (al_truthy(xa_ffi_raw_c_fn_form_p(raw_ty))) {
        if (al_truthy(in_cfn)) {
          throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": nested c-fn callback types are not supported in v2.0"))));
        } else if (al_is_null(allow_cfn)) {
          throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": c-fn callback types are only allowed in extern-c parameters in v2.0"))));
        } else {
          const auto cfn = xa_ffi_parse_c_fn_type(raw_ty, ctx);
          return xa_ffi_parse_params_loop_opts(
            al_tail(ps),
            al_cons(pnm, seen),
            al_cons(al_cons(pnm, cfn), acc),
            ctx,
            allow_cfn,
            in_cfn
          );
        }
      } else {
        const auto ty = xa_ffi_type_tok(raw_ty);
        if (al_equal(ty, "void")) {
          throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, ": void is only allowed as a return type"))));
        } else if ((al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")) &&
          (al_truthy(allow_cfn) || al_truthy(in_cfn))) {
          throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": ", al_cat(ty, " is only supported in export-c parameters in v1"))))));
        } else if (al_is_null(xa_ffi_atomic_param_type_valid_p(ty))) {
          throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": invalid FFI parameter type ", al_str(raw_ty))))));
        } else {
          return xa_ffi_parse_params_loop_opts(
            al_tail(ps),
            al_cons(pnm, seen),
            al_cons(al_cons(pnm, ty), acc),
            ctx,
            allow_cfn,
            in_cfn
          );
        }
      }
    }
  }
}

/// Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)` (atomic types only).
[[nodiscard]] AlVal xa_ffi_parse_params_loop(auto ps, auto seen, auto acc, auto ctx) {
  return xa_ffi_parse_params_loop_opts(ps, seen, acc, ctx, nullptr, nullptr);
}

/// Return true when downcased name `low` is a special form, a definition or reader form, or a reserved keyword (`if`,
/// `let`, `quote`, `lambda`, `setq`, `while`, `def`, `defmacro`, `match`, `fn`, ...): such a form is dispatched before
/// any call, so an extern-c binding of that name could never be called.
[[nodiscard]] AlVal xa_ffi_special_form_name_p(auto low) {
  return xa_ffi_str_in_p(
    low,
    al_list(
      "quote",
      "quasiquote",
      "unquote",
      "unquote-splicing",
      "if",
      "cond",
      "case",
      "match",
      "recv-match",
      "let",
      "let*",
      "par-let",
      "mv-let",
      "bind",
      "lambda",
      "fn",
      "progn",
      "and",
      "or",
      "def",
      "def-",
      "defun",
      "defun-local",
      "defmacro",
      "struct",
      "defstruct",
      "data",
      "module",
      "import",
      "export",
      "setq",
      "defvar",
      "while",
      "with-arena",
      "catch-return",
      "return-val",
      "values",
      "future",
      "->>",
      "extern-c",
      "export-c",
      "ffi-callback"
    )
  );
}

/// Parse and validate a top-level `(extern-c alien-name "c_sym" ((p0 ty0) ...) -> ret-ty)` form.
[[nodiscard]] AlVal xa_ffi_parse_extern(auto form) {
  if (al_is_null(al_is_pair(form)) || (!(xa_ffi_list_len(form) == int64_t{6}))) {
    throw std::runtime_error(al_str("FFI error: extern-c requires (extern-c alien-name \"c_sym\" ((p0 ty0) ...) -> ret-ty)"));
  } else {
    const auto aname_sym = al_nth(int64_t{1}, form);
    const auto c_sym = al_nth(int64_t{2}, form);
    const auto raw_ps = al_nth(int64_t{3}, form);
    const auto arrow = al_nth(int64_t{4}, form);
    const auto raw_ret = al_nth(int64_t{5}, form);
    if (al_is_null(al_is_sym(aname_sym)) || al_is_null(aname_sym) || al_eq(aname_sym, true)) {
      throw std::runtime_error(al_str("FFI error: extern-c alien-name must be a non-reserved symbol"));
    } else if (al_equal(al_string_downcase(al_str(aname_sym)), "ffi-callback")) {
      throw std::runtime_error(al_str("FFI error: extern-c alien-name ffi-callback is a reserved form"));
    } else if (al_truthy(xa_ffi_special_form_name_p(al_string_downcase(al_str(aname_sym))))) {
      throw std::runtime_error(al_str(al_cat("FFI error: extern-c alien-name ", al_cat(al_str(aname_sym), " is a special form or reserved keyword (the form would shadow every call)"))));
    } else if (al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(aname_sym));
      return ((al_len(low) >= int64_t{5}) && al_equal(al_sub(low, int64_t{0}, int64_t{5}), "__xa_"));
    }())) {
      throw std::runtime_error(al_str(al_cat("FFI error: extern-c alien-name cannot start with __xa_: ", al_str(aname_sym))));
    } else if (al_is_null(xa_ffi_c_ident_p(c_sym))) {
      throw std::runtime_error(al_str(al_cat("FFI error: extern-c C symbol must be a valid C identifier: ", al_str(c_sym))));
    } else if (xa_ffi_list_len(raw_ps) < int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("FFI error in extern-c ", al_cat(al_str(aname_sym), ": parameter list must be a proper list"))));
    } else if (xa_ffi_list_len(raw_ps) > int64_t{16}) {
      throw std::runtime_error(al_str(al_cat("FFI error in extern-c ", al_cat(al_str(aname_sym), al_cat(": too many parameters (", al_cat(al_str(xa_ffi_list_len(raw_ps)), ", max 16)"))))));
    } else if (al_is_null(al_is_sym(arrow)) || (!(al_equal(al_str(arrow), "->")))) {
      throw std::runtime_error(al_str(al_cat("FFI error in extern-c ", al_cat(al_str(aname_sym), ": expected -> before return type"))));
    } else if (al_truthy(xa_ffi_raw_c_fn_form_p(raw_ret))) {
      throw std::runtime_error(al_str(al_cat("FFI error in extern-c ", al_cat(al_str(aname_sym), ": c-fn is not allowed as a return type in v2.0"))));
    } else {
      [[maybe_unused]] const auto _ns = xa_ffi_check_c_symbol_namespace(c_sym);
      const auto ctx = al_cat("extern-c ", al_str(aname_sym));
      const auto params = xa_ffi_parse_params_loop_opts(raw_ps, nullptr, nullptr, ctx, true, nullptr);
      const auto rty = xa_ffi_type_tok(raw_ret);
      if (al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes")) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": ", al_cat(rty, " is param-only and disallowed as return type in v1"))))));
      } else if (al_is_null(xa_ffi_ret_type_valid_p(rty))) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": invalid FFI return type ", al_str(raw_ret))))));
      } else {
        return xa_ffi_mk_extern(al_str(aname_sym), c_sym, params, rty);
      }
    }
  }
}

/// Return true when FFI return type `rty` supports a custom integer/pointer `:on-error` sentinel.
[[nodiscard]] AlVal xa_ffi_on_error_ret_valid_p(auto rty) {
  return (al_is_str(rty) &&
    (al_equal(rty, "i64") ||
      al_equal(rty, "u64") ||
      al_equal(rty, "i32") ||
      al_equal(rty, "u32") ||
      al_equal(rty, "c-ptr")));
}

/// Return true when integer `v` fits in the exact signed or unsigned range of FFI return type `rty`.
[[nodiscard]] AlVal xa_ffi_on_error_in_range_p(auto rty, auto v) {
  if (al_equal(rty, "i32")) {
    return ((v >= int64_t{-2147483648}) && (v <= int64_t{2147483647}));
  } else if (al_equal(rty, "u32")) {
    return ((v >= int64_t{0}) && (v <= int64_t{4294967295LL}));
  } else if (al_equal(rty, "i64")) {
    return ((v >= int64_t{-9223372036854775807LL-1}) && (v <= int64_t{9223372036854775807LL}));
  } else if (al_equal(rty, "u64") || al_equal(rty, "c-ptr")) {
    return ((v >= int64_t{0}) && (v <= al_big_int("18446744073709551615")));
  } else {
    return nullptr;
  }
}

/// Validate the optional trailing `:on-error <const-int>` clause of an 8-element `export-c` form.
[[nodiscard]] AlVal xa_ffi_parse_export_on_error(auto form, auto ctx, auto rty) {
  const auto kw = al_nth(int64_t{6}, form);
  const auto val = al_nth(int64_t{7}, form);
  if (al_is_null(al_is_sym(kw)) || (!(al_equal(al_string_downcase(al_str(kw)), ":on-error")))) {
    throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": unknown export-c option ", al_cat(al_str(kw), " (expected :on-error <const-int>)"))))));
  } else if (al_is_null(xa_ffi_on_error_ret_valid_p(rty))) {
    throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": :on-error is only allowed on integer/pointer return types (i64, int, u64, i32, u32, c-ptr), not ", rty)))));
  } else if (al_is_null(al_is_int(val)) || al_is_f64(val)) {
    throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": :on-error value must be a compile-time integer literal, got ", al_str(val))))));
  } else if (al_is_null(xa_ffi_on_error_in_range_p(rty, val))) {
    throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": :on-error value ", al_cat(al_str(val), al_cat(" is out of range for return type ", rty)))))));
  } else {
    return val;
  }
}

/// Parse and validate a top-level `(export-c "c_sym" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])` form.
[[nodiscard]] AlVal xa_ffi_parse_export(auto form) {
  const auto flen = al_if(al_is_pair(form), [&]() { return xa_ffi_list_len(form); }, [&]() { return int64_t{-1}; });
  if (!((flen == int64_t{6}) || (flen == int64_t{8}))) {
    throw std::runtime_error(al_str("FFI error: export-c requires (export-c \"c_sym\" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])"));
  } else {
    const auto c_sym = al_nth(int64_t{1}, form);
    const auto afn_sym = al_nth(int64_t{2}, form);
    const auto raw_ps = al_nth(int64_t{3}, form);
    const auto arrow = al_nth(int64_t{4}, form);
    const auto raw_ret = al_nth(int64_t{5}, form);
    if (al_is_null(xa_ffi_c_ident_p(c_sym))) {
      throw std::runtime_error(al_str(al_cat("FFI error: export-c C symbol must be a valid C identifier: ", al_str(c_sym))));
    } else if (al_is_null(al_is_sym(afn_sym)) || al_is_null(afn_sym) || al_eq(afn_sym, true)) {
      throw std::runtime_error(al_str("FFI error: export-c target function must be a non-reserved symbol"));
    } else if (xa_ffi_list_len(raw_ps) < int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(c_sym, ": parameter list must be a proper list"))));
    } else if (xa_ffi_list_len(raw_ps) > int64_t{16}) {
      throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(c_sym, al_cat(": too many parameters (", al_cat(al_str(xa_ffi_list_len(raw_ps)), ", max 16)"))))));
    } else if (al_is_null(al_is_sym(arrow)) || (!(al_equal(al_str(arrow), "->")))) {
      throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(c_sym, ": expected -> before return type"))));
    } else if (al_truthy(xa_ffi_raw_c_fn_form_p(raw_ret))) {
      throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(c_sym, ": c-fn is not allowed as a return type in v2.0"))));
    } else {
      [[maybe_unused]] const auto _ns = xa_ffi_check_c_symbol_namespace(c_sym);
      const auto ctx = al_cat("export-c ", c_sym);
      const auto params = xa_ffi_parse_params_loop_opts(raw_ps, nullptr, nullptr, ctx, nullptr, nullptr);
      const auto rty = xa_ffi_type_tok(raw_ret);
      if (al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes")) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": ", al_cat(rty, " is param-only and disallowed as return type in v1"))))));
      } else if (al_is_null(xa_ffi_ret_type_valid_p(rty))) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": invalid FFI return type ", al_str(raw_ret))))));
      } else {
        const auto on_err = al_if((flen == int64_t{8}), [&]() { return xa_ffi_parse_export_on_error(form, ctx, rty); }, [&]() { return int64_t{0}; });
        return xa_ffi_mk_export_err(c_sym, al_str(afn_sym), params, rty, on_err);
      }
    }
  }
}

/// Parse and validate a compile-time `(ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)` expression form.
[[nodiscard]] AlVal xa_ffi_parse_callback(auto form) {
  if (al_is_null(al_is_pair(form)) || (!(xa_ffi_list_len(form) == int64_t{5}))) {
    throw std::runtime_error(al_str("FFI error: ffi-callback requires (ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)"));
  } else {
    const auto afn_sym = al_nth(int64_t{1}, form);
    const auto raw_ps = al_nth(int64_t{2}, form);
    const auto arrow = al_nth(int64_t{3}, form);
    const auto raw_ret = al_nth(int64_t{4}, form);
    if (al_is_pair(afn_sym) &&
      al_is_sym(al_head(afn_sym)) &&
      al_equal(al_string_downcase(al_str(al_head(afn_sym))), "lambda")) {
      throw std::runtime_error(al_str("FFI error: ffi-callback target must be a top-level def function (lambdas/closures are not allowed)"));
    } else if (al_is_null(al_is_sym(afn_sym)) || al_is_null(afn_sym) || al_eq(afn_sym, true)) {
      throw std::runtime_error(al_str("FFI error: ffi-callback target must be a top-level def function symbol"));
    } else if (xa_ffi_list_len(raw_ps) < int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback ", al_cat(al_str(afn_sym), ": parameter list must be a proper list"))));
    } else if (xa_ffi_list_len(raw_ps) > int64_t{16}) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback ", al_cat(al_str(afn_sym), al_cat(": too many parameters (", al_cat(al_str(xa_ffi_list_len(raw_ps)), ", max 16)"))))));
    } else if (al_is_null(al_is_sym(arrow)) || (!(al_equal(al_str(arrow), "->")))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback ", al_cat(al_str(afn_sym), ": expected -> before return type"))));
    } else if (al_truthy(xa_ffi_raw_c_fn_form_p(raw_ret))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback ", al_cat(al_str(afn_sym), ": c-fn is not allowed as a return type in v2.0"))));
    } else {
      const auto ctx = al_cat("ffi-callback ", al_str(afn_sym));
      const auto params = xa_ffi_parse_params_loop_opts(raw_ps, nullptr, nullptr, ctx, nullptr, true);
      const auto rty = xa_ffi_type_tok(raw_ret);
      if (al_equal(rty, "c-str") || al_equal(rty, "c-bytes") || al_equal(rty, "c-mut-bytes")) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": ", al_cat(rty, " is param-only and disallowed as return type in v1"))))));
      } else if (al_is_null(xa_ffi_ret_type_valid_p(rty))) {
        throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": invalid FFI return type ", al_str(raw_ret))))));
      } else {
        return al_list(al_sym("ffi-callback"), al_str(afn_sym), params, rty);
      }
    }
  }
}

/// Tail-recursively count GPR and FPR arguments in a typed FFI parameter list.
[[nodiscard]] AlVal xa_ffi_count_regs_loop(auto params, auto gpr, auto fpr) {
  if (al_is_null(params)) {
    return al_cons(gpr, fpr);
  } else {
    const auto ty = al_tail(al_head(params));
    if (al_truthy(xa_ffi_type_is_fpr_p(ty))) {
      return xa_ffi_count_regs_loop(al_tail(params), gpr, al_fx_add(fpr, int64_t{1}));
    } else {
      return xa_ffi_count_regs_loop(al_tail(params), al_fx_add(gpr, int64_t{1}), fpr);
    }
  }
}

/// Enforce FFI v2 C ABI parameter limits (0..16 parameters on all targets).
[[nodiscard]] AlVal xa_ffi_check_abi_regs(auto params, [[maybe_unused]] auto isa, auto ctx) {
  const auto n = xa_ffi_list_len(params);
  if (n > int64_t{16}) {
    throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": too many parameters (", al_cat(al_str(n), ", max 16)"))))));
  } else {
    return true;
  }
}

/// Return the 5 core C lifecycle export names with `--lib-prefix` applied (used on Win64 and Wasm32).
[[nodiscard]] AlVal xa_ffi_lifecycle_names_core(auto lib_pfx) {
  return al_list(
    al_cat(lib_pfx, "alien_abi_version"),
    al_cat(lib_pfx, "alien_lib_init"),
    al_cat(lib_pfx, "alien_lib_thread_detach"),
    al_cat(lib_pfx, "alien_lib_shutdown"),
    al_cat(lib_pfx, "alien_last_error")
  );
}

/// Return the 13 R2 ext-bytes runtime routine names rooted by POSIX `--lib` lifecycle wrappers.
[[nodiscard]] AlVal xa_ffi_eb_rt_roots() {
  return al_list(
    "rt_lib_ext_bytes_registry_init",
    "rt_lib_ext_bytes_bind_registry",
    "rt_lib_ext_bytes_disable_host_reg",
    "rt_lib_ext_bytes_set_va_cap",
    "rt_lib_ext_bytes_va_reserve",
    "rt_lib_ext_bytes_va_release",
    "rt_lib_ext_bytes_va_quarantine_raw",
    "rt_lib_ext_bytes_register",
    "rt_lib_ext_bytes_pin",
    "rt_lib_ext_bytes_unpin",
    "rt_lib_ext_bytes_revoke",
    "rt_lib_ext_bytes_force_revoke_tag",
    "rt_lib_ext_bytes_force_revoke_thread"
  );
}

/// Return true when `tgt-desc` supports the 13 POSIX native R2 ext-bytes host-mapping lifecycle exports.
[[nodiscard]] AlVal xa_ffi_tgt_has_eb_host_p(auto tgt_desc) {
  return (al_is_null(tgt_desc) ||
    ((!al_truthy(xa_tgt_wasm_p(tgt_desc))) && (!al_truthy(xa_tgt_win64_abi_p(tgt_desc)))));
}

/// Return the 18 logical C lifecycle export names (5 core + 13 R2 ext-bytes) with `--lib-prefix` applied.
[[nodiscard]] AlVal xa_ffi_lifecycle_names(auto lib_pfx) {
  return xa_append_fast(
    xa_ffi_lifecycle_names_core(lib_pfx),
    al_list(
      al_cat(lib_pfx, "alien_ext_bytes_registry_init"),
      al_cat(lib_pfx, "alien_ext_bytes_bind_registry"),
      al_cat(lib_pfx, "alien_ext_bytes_disable_host_reg"),
      al_cat(lib_pfx, "alien_ext_bytes_set_va_cap"),
      al_cat(lib_pfx, "alien_ext_bytes_va_reserve"),
      al_cat(lib_pfx, "alien_ext_bytes_va_release"),
      al_cat(lib_pfx, "alien_ext_bytes_va_quarantine_raw"),
      al_cat(lib_pfx, "alien_ext_bytes_register"),
      al_cat(lib_pfx, "alien_ext_bytes_pin"),
      al_cat(lib_pfx, "alien_ext_bytes_unpin"),
      al_cat(lib_pfx, "alien_ext_bytes_revoke"),
      al_cat(lib_pfx, "alien_ext_bytes_force_revoke_tag"),
      al_cat(lib_pfx, "alien_ext_bytes_force_revoke_thread")
    )
  );
}

/// Target-aware lifecycle export list: 18 names on POSIX native targets, 5 core names on Win64 and Wasm32.
[[nodiscard]] AlVal xa_ffi_lifecycle_names_for_tgt(auto lib_pfx, auto tgt_desc) {
  if (al_truthy(xa_ffi_tgt_has_eb_host_p(tgt_desc))) {
    return xa_ffi_lifecycle_names(lib_pfx);
  } else {
    return xa_ffi_lifecycle_names_core(lib_pfx);
  }
}

/// Normalize a logical C symbol name to its target linker symbol name by prepending `sym-pfx`.
[[nodiscard]] AlVal xa_ffi_norm_sym(auto sym_pfx, auto c_name) {
  return al_cat(sym_pfx, c_name);
}

/// Compare two FFI types (atomic strings or structured `c-fn` ASTs) for structural equality (ignoring param names).
[[nodiscard]] AlVal xa_ffi_type_eq_p(auto t1, auto t2) {
  if (al_truthy(xa_ffi_c_fn_ty_p(t1)) && al_truthy(xa_ffi_c_fn_ty_p(t2))) {
    return xa_ffi_sigs_equal_p(
      xa_ffi_c_fn_params(t1),
      xa_ffi_c_fn_ret(t1),
      xa_ffi_c_fn_params(t2),
      xa_ffi_c_fn_ret(t2)
    );
  } else {
    return al_equal(t1, t2);
  }
}

/// Compare two FFI parameter lists for structurally identical boundary type sequences.
[[nodiscard]] AlVal xa_ffi_param_types_eq_p(auto p1, auto p2) {
  if (al_is_null(p1) && al_is_null(p2)) {
    return true;
  } else if (al_is_null(p1) || al_is_null(p2)) {
    return nullptr;
  } else if (al_truthy(xa_ffi_type_eq_p(al_tail(al_head(p1)), al_tail(al_head(p2))))) {
    return xa_ffi_param_types_eq_p(al_tail(p1), al_tail(p2));
  } else {
    return nullptr;
  }
}

/// Return true when two FFI declarations have structurally identical C parameter types and return type.
[[nodiscard]] AlVal xa_ffi_sigs_equal_p(auto p1, auto r1, auto p2, auto r2) {
  return al_and(xa_ffi_type_eq_p(r1, r2), [&]() -> AlVal { return xa_ffi_param_types_eq_p(p1, p2); });
}

/// Return the internal runtime namespace prefix ("rt_", "xa_" or "acr_") that C symbol s starts with, or nil:
/// the compiled object defines its runtime routines, trampolines and globals under these prefixes.
[[nodiscard]] AlVal xa_ffi_internal_prefix(auto s) {
  if ((al_len(s) >= int64_t{3}) && al_equal(al_sub(s, int64_t{0}, int64_t{3}), "rt_")) {
    return "rt_";
  } else if ((al_len(s) >= int64_t{3}) && al_equal(al_sub(s, int64_t{0}, int64_t{3}), "xa_")) {
    return "xa_";
  } else if ((al_len(s) >= int64_t{4}) && al_equal(al_sub(s, int64_t{0}, int64_t{4}), "acr_")) {
    return "acr_";
  } else {
    return nullptr;
  }
}

/// Test whether s is a core libc/libm/loader symbol that a library export must never interpose process-wide.
[[nodiscard]] AlVal xa_ffi_libc_reserved_p(auto s) {
  return xa_ffi_str_in_p(
    s,
    al_list(
      "malloc",
      "free",
      "calloc",
      "realloc",
      "reallocarray",
      "posix_memalign",
      "aligned_alloc",
      "memalign",
      "valloc",
      "pvalloc",
      "malloc_usable_size",
      "memcpy",
      "memmove",
      "memset",
      "memcmp",
      "memchr",
      "strlen",
      "strnlen",
      "strcmp",
      "strncmp",
      "strcpy",
      "strncpy",
      "strcat",
      "strdup",
      "strndup",
      "strchr",
      "strrchr",
      "strstr",
      "abort",
      "exit",
      "_exit",
      "_Exit",
      "atexit",
      "at_quick_exit",
      "quick_exit",
      "errno",
      "environ",
      "getauxval",
      "dlopen",
      "dlsym",
      "dlclose",
      "dlerror",
      "dladdr",
      "signal",
      "sigaction",
      "sigprocmask",
      "raise",
      "fork",
      "vfork",
      "execve",
      "execvp",
      "system",
      "getpid",
      "gettid",
      "syscall",
      "setjmp",
      "longjmp",
      "sigsetjmp",
      "siglongjmp",
      "printf",
      "fprintf",
      "sprintf",
      "snprintf",
      "puts",
      "fputs",
      "fwrite",
      "fread",
      "fflush",
      "fopen",
      "fclose",
      "stdin",
      "stdout",
      "stderr",
      "_init",
      "_fini"
    )
  );
}

/// Explain why an export-c C symbol is reserved (internal runtime namespace, C-reserved identifier, the pthread or
/// runtime-import namespace, or a core libc name whose global definition would interpose the host process), or nil.
[[nodiscard]] AlVal xa_ffi_export_reserved_why(auto s, auto pal_imports) {
  const auto ip = xa_ffi_internal_prefix(s);
  if (!al_is_null(ip)) {
    return al_cat("the internal runtime namespace ", ip);
  } else if ((al_len(s) >= int64_t{2}) && al_equal(al_sub(s, int64_t{0}, int64_t{2}), "__")) {
    return "a reserved C identifier (leading __)";
  } else if ((al_len(s) >= int64_t{2}) &&
    (al_at_c<0>(s) == int64_t{95}) &&
    (al_at_c<1>(s) >= int64_t{65}) &&
    (al_at_c<1>(s) <= int64_t{90})) {
    return "a reserved C identifier (leading _ and an uppercase letter)";
  } else if ((al_len(s) >= int64_t{8}) && al_equal(al_sub(s, int64_t{0}, int64_t{8}), "pthread_")) {
    return "the pthread namespace the runtime imports";
  } else if (al_truthy(xa_ffi_str_in_p(s, pal_imports))) {
    return "a libc/libSystem symbol the Alien runtime imports";
  } else if (al_truthy(xa_ffi_libc_reserved_p(s))) {
    return "a core libc/loader symbol (a global definition would interpose it)";
  } else if ((al_len(s) >= int64_t{1}) && (al_at_c<0>(s) == int64_t{95}) && (!(al_equal(s, "_start")))) {
    return "a reserved C file-scope identifier (leading _)";
  } else {
    return nullptr;
  }
}

/// Return the first reserved-name explanation (`<symbol> is reserved: <why>`) among the generated lifecycle symbol
/// names, or nil.
[[nodiscard]] AlVal xa_ffi_lifecycle_reserved_loop(auto names) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    const auto why = xa_ffi_export_reserved_why(al_head(names), nullptr);
    if (al_is_null(why)) {
      return xa_ffi_lifecycle_reserved_loop(al_tail(names));
    } else {
      return al_cat(al_head(names), al_cat(" is reserved: ", why));
    }
  }
}

/// Explain why `--lib-prefix` pfx is reserved, or nil: a leading underscore is reserved for C file-scope identifiers
/// (and turns into a double underscore in Apple Mach-O names), and every generated lifecycle symbol (pfx +
/// alien_lib_init, ...) must pass the export-c reserved-name rules (runtime rt_/xa_/acr_ namespaces, __, _[A-Z],
/// pthread_).
[[nodiscard]] AlVal xa_ffi_lib_prefix_reserved_why(auto pfx) {
  if ((!al_is_str(pfx)) || (al_len(pfx) == int64_t{0})) {
    return nullptr;
  } else if (al_at_c<0>(pfx) == int64_t{95}) {
    return "a leading underscore is reserved for C file-scope identifiers";
  } else {
    return xa_ffi_lifecycle_reserved_loop(xa_ffi_lifecycle_names(pfx));
  }
}

/// Seed a symbol collision map with a list of normalized reserved/lifecycle symbol names.
[[nodiscard]] AlVal xa_ffi_seed_sym_map(auto names, auto sym_pfx, auto tag, auto tbl) {
  if (al_is_null(names)) {
    return tbl;
  } else {
    const auto nsym = xa_ffi_norm_sym(sym_pfx, al_head(names));
    const auto hit = xa_sb_get_val(nsym, tbl);
    if (!al_is_null(hit)) {
      throw std::runtime_error(al_str(al_cat("FFI error: linker symbol collision on ", nsym)));
    } else {
      return xa_ffi_seed_sym_map(
        al_tail(names),
        sym_pfx,
        tag,
        xa_sb_put(nsym, al_cons(tag, al_head(names)), tbl)
      );
    }
  }
}

/// Validate all `(extern-c ...)` declarations for ABI limits, internal runtime namespaces (an rt_/xa_/acr_ import
/// would bind to the object's own routine with the C ABI), duplicate or function-shadowing Alien bindings, and linker
/// symbol collisions.
[[nodiscard]] AlVal xa_ffi_validate_externs_loop(auto exts, auto isa, auto sym_pfx, auto funs, auto tbl) {
  if (al_is_null(exts)) {
    return tbl;
  } else {
    const auto d = al_head(exts);
    const auto anm = xa_ffi_ext_alien_name(d);
    const auto csym = xa_ffi_ext_c_sym(d);
    const auto ps = xa_ffi_ext_params(d);
    const auto rty = xa_ffi_ext_ret(d);
    const auto nsym = xa_ffi_norm_sym(sym_pfx, csym);
    const auto akey = al_cat(" ?extern-c-binding:", al_string_downcase(anm));
    const auto ahit = xa_sb_get_val(akey, tbl);
    const auto ip = xa_ffi_internal_prefix(csym);
    [[maybe_unused]] const auto _ns = al_if(al_is_null(ip), [&]() { return xa_ffi_check_c_symbol_namespace(nsym); }, [&]() { return true; });
    [[maybe_unused]] const auto _rok = xa_ffi_check_abi_regs(ps, isa, al_cat("extern-c ", anm));
    const auto hit = xa_sb_get_val(nsym, tbl);
    if (!al_is_null(ip)) {
      throw std::runtime_error(al_str(al_cat("FFI error: extern-c symbol ", al_cat(csym, al_cat(" uses the internal runtime namespace ", ip)))));
    } else if ((!al_is_null(ahit)) &&
      (!(al_equal(al_head(ahit), csym) &&
        al_truthy(xa_ffi_sigs_equal_p(ps, rty, al_nth(int64_t{1}, ahit), al_nth(int64_t{2}, ahit)))))) {
      throw std::runtime_error(al_str(al_cat("FFI error: duplicate extern-c binding ", al_cat(anm, " with a different C symbol or signature"))));
    } else if ((!al_is_null(funs)) && (!(al_is_null(xa_sb_get_val(al_string_downcase(anm), funs))))) {
      throw std::runtime_error(al_str(al_cat("FFI error: extern-c binding ", al_cat(anm, " collides with a defined function"))));
    } else if (al_is_null(hit)) {
      return xa_ffi_validate_externs_loop(
        al_tail(exts),
        isa,
        sym_pfx,
        funs,
        xa_sb_put(
          akey,
          al_list(csym, ps, rty),
          xa_sb_put(nsym, al_list(al_sym("extern-c"), ps, rty, anm), tbl)
        )
      );
    } else if (al_eq(al_head(hit), al_sym("extern-c"))) {
      if (al_truthy(xa_ffi_sigs_equal_p(ps, rty, al_nth(int64_t{1}, hit), al_nth(int64_t{2}, hit)))) {
        return xa_ffi_validate_externs_loop(
          al_tail(exts),
          isa,
          sym_pfx,
          funs,
          xa_sb_put(akey, al_list(csym, ps, rty), tbl)
        );
      } else {
        throw std::runtime_error(al_str(al_cat("FFI error: conflicting extern-c signatures for C symbol ", csym)));
      }
    } else {
      throw std::runtime_error(al_str(al_cat("FFI error: extern-c symbol collides with ", al_cat(al_str(al_head(hit)), al_cat(" symbol ", nsym)))));
    }
  }
}

/// Return true when object-CLI flag `a` consumes a following value argument after `--`.
[[nodiscard]] AlVal xa_ffi_cli_obj_val_flag_p(auto a) {
  return xa_ffi_str_in_p(
    a,
    al_list(
      "--target",
      "--out-obj",
      "--gc-size",
      "--lib-prefix",
      "--emit-header",
      "--emit-modulemap",
      "--minos",
      "--sdk-version",
      "--caps",
      "--file",
      "--aln-manifest",
      "--wasm-min-pages",
      "--wasm-max-pages",
      "--wasm-stack-size",
      "--debug-comp-dir",
      "--debug-src",
      "--debug-rt",
      "--debug-rt-root"
    )
  );
}

/// Scan compiler argv after `--` for `--strict-c-abi`, skipping values of value-taking object flags.
[[nodiscard]] AlVal xa_ffi_cli_strict_c_abi_after_dd_p(auto argv, auto seen_dd) {
  if (!al_is_pair(argv)) {
    return nullptr;
  } else {
    const auto a = al_head(argv);
    const auto rest = al_tail(argv);
    if (!al_truthy(seen_dd)) {
      return xa_ffi_cli_strict_c_abi_after_dd_p(rest, al_equal(a, "--"));
    } else if (al_equal(a, "--strict-c-abi")) {
      return true;
    } else if (al_truthy(xa_ffi_cli_obj_val_flag_p(a))) {
      if (al_is_pair(rest)) {
        return xa_ffi_cli_strict_c_abi_after_dd_p(al_tail(rest), true);
      } else {
        return nullptr;
      }
    } else {
      return xa_ffi_cli_strict_c_abi_after_dd_p(rest, true);
    }
  }
}

/// Return true when `--strict-c-abi` was passed after `--` in the compiler process argv (nil under Stage-0 VM).
// effects: (!io !try)
[[nodiscard]] AlVal xa_ffi_cli_strict_c_abi_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_ffi_cli_strict_c_abi_after_dd_p(al_tail(al_at_c<1>(r)), nullptr);
  } else {
    return nullptr;
  }
}

/// Return true when C FFI parameter type `fty` is `i64` (int64_t) targeting a narrow 61-bit Alien `i64`/`fixnum` param.
[[nodiscard]] AlVal xa_ffi_strict_i64_narrow_p(auto fty, auto nty, auto raw_ty) {
  return al_and(
    al_equal(fty, "i64"),
    [&]() -> AlVal {
      return al_or(
        al_equal(nty, int64_t{1}),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto ratom = xa_ffi_raw_type_atom(raw_ty);
            return (al_equal(ratom, "i64") || al_equal(ratom, "fixnum"));
          }();
        }
      );
    }
  );
}

/// Raise an actionable `--strict-c-abi` diagnostic for a narrow 61-bit Alien parameter paired with C `i64`.
[[nodiscard]] AlVal xa_ffi_strict_i64_err(auto ctx, auto idx, auto afn, auto raw_ty) {
  const auto ratom = xa_ffi_raw_type_atom(raw_ty);
  const auto disp = al_if((al_equal(ratom, "i64") || al_equal(ratom, "fixnum")), [&]() { return ratom; }, [&]() { return "i64"; });
  throw std::runtime_error(al_str(al_cat("FFI error in ", al_cat(ctx, al_cat(": --strict-c-abi rejects narrow 61-bit Alien parameter ", al_cat(al_str(idx), al_cat(" (", al_cat(disp, al_cat(") of ", al_cat(afn, " for C i64 (int64_t); declare the Alien parameter as full 64-bit int (or narrow the C ABI type to i32/u32)"))))))))));
}

/// Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types, enforcing
/// `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
[[nodiscard]] AlVal xa_ffi_check_exp_params_loop_opts(auto ffi_ps, auto norm_ps, auto raw_ps, auto idx, auto csym, auto afn, auto strict_p) {
  if (al_is_null(ffi_ps)) {
    return true;
  } else {
    const auto fty = al_tail(al_head(ffi_ps));
    const auto nty = al_if(al_is_pair(norm_ps), [&]() { return al_head(norm_ps); }, [&]() { return int64_t{0}; });
    const auto rty = al_if(al_is_pair(raw_ps), [&]() { return al_head(raw_ps); }, [&]() { return nullptr; });
    if (al_truthy(strict_p) && al_truthy(xa_ffi_strict_i64_narrow_p(fty, nty, rty))) {
      return xa_ffi_strict_i64_err(al_cat("export-c ", csym), idx, afn, rty);
    } else if (al_truthy(xa_ffi_alien_type_compat_p(fty, nty, rty, nullptr))) {
      return xa_ffi_check_exp_params_loop_opts(
        al_tail(ffi_ps),
        al_if(al_is_pair(norm_ps), [&]() { return al_tail(norm_ps); }, [&]() { return nullptr; }),
        al_if(al_is_pair(raw_ps), [&]() { return al_tail(raw_ps); }, [&]() { return nullptr; }),
        al_fx_add(idx, int64_t{1}),
        csym,
        afn,
        strict_p
      );
    } else {
      throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": parameter ", al_cat(al_str(idx), al_cat(" of ", al_cat(afn, al_cat(" is incompatible with FFI type ", fty)))))))));
    }
  }
}

/// Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types.
[[nodiscard]] AlVal xa_ffi_check_exp_params_loop(auto ffi_ps, auto norm_ps, auto raw_ps, auto idx, auto csym, auto afn) {
  return xa_ffi_check_exp_params_loop_opts(ffi_ps, norm_ps, raw_ps, idx, csym, afn, nullptr);
}

/// Detect optional-arity markers even when parsed as ordinary parameter names.
[[nodiscard]] AlVal xa_ffi_optional_param_p(auto ps) {
  return al_and(
    al_is_pair(ps),
    [&]() -> AlVal {
      return al_or(
        al_equal(al_string_downcase(al_str(al_head(ps))), "&optional"),
        [&]() -> AlVal {
          return xa_ffi_optional_param_p(al_tail(ps));
        }
      );
    }
  );
}

/// Use scanner metadata to detect variadic functions even after &rest was normalized to a list parameter.
[[nodiscard]] AlVal xa_ffi_fixed_target_p(auto afn, auto frec, auto stypes) {
  return (al_is_null(xa_sb_get(al_cat(" ?rest:", afn), stypes)) &&
    (!(al_truthy(xa_ffi_optional_param_p(al_nth(int64_t{2}, frec))))));
}

/// Validate all `(export-c ...)` declarations against target functions, ABI limits, reserved names (internal runtime
/// namespaces, C-reserved identifiers, pthread/runtime imports and core libc symbols), and linker symbol uniqueness.
[[nodiscard]] AlVal xa_ffi_validate_exports_loop(auto exps, auto mod, auto isa, auto sym_pfx, auto funs, auto ftypes, auto stypes, auto utbl, auto pal_imports, auto tbl) {
  if (al_is_null(exps)) {
    return tbl;
  } else {
    const auto d = al_head(exps);
    const auto csym = xa_ffi_exp_c_sym(d);
    const auto afn = xa_ffi_exp_alien_fn(d);
    const auto ps = xa_ffi_exp_params(d);
    const auto rty = xa_ffi_exp_ret(d);
    const auto on_err = xa_ffi_exp_on_error(d);
    const auto strict_p = xa_cmod_strict_c_abi_p(mod);
    const auto nsym = xa_ffi_norm_sym(sym_pfx, csym);
    [[maybe_unused]] const auto _ns = al_if(al_is_null(xa_ffi_internal_prefix(csym)), [&]() { return xa_ffi_check_c_symbol_namespace(nsym); }, [&]() { return true; });
    const auto why = xa_ffi_export_reserved_why(csym, pal_imports);
    [[maybe_unused]] const auto _why = [&]() -> AlVal {
      if (al_is_null(why)) {
        return true;
      } else {
        throw std::runtime_error(al_str(al_cat("FFI error: export-c symbol ", al_cat(csym, al_cat(" is reserved: ", why)))));
      }
    }();
    [[maybe_unused]] const auto _rok = xa_ffi_check_abi_regs(ps, isa, al_cat("export-c ", csym));
    [[maybe_unused]] const auto _werr = [&]() -> AlVal {
      if (al_equal(isa, "wasm32") && al_equal(rty, "c-ptr") && (on_err > int64_t{4294967295LL})) {
        throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, ": :on-error value for wasm32 c-ptr must fit in u32 [0, 4294967295]"))));
      } else {
        return true;
      }
    }();
    const auto hit = xa_sb_get_val(nsym, tbl);
    if (!al_is_null(hit)) {
      throw std::runtime_error(al_str(al_cat("FFI error: export-c symbol collides with ", al_cat(al_str(al_head(hit)), al_cat(" symbol ", nsym)))));
    } else {
      const auto frec = xa_sb_get_val(afn, funs);
      if (al_is_null(frec)) {
        throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": undefined target function ", afn)))));
      } else if (!(al_truthy(xa_ffi_fixed_target_p(afn, frec, stypes)))) {
        throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": target must have fixed arity (no &rest or &optional): ", afn)))));
      } else if ((!(al_is_null(xa_sb_get_val(al_cat(" ?gfntp:", afn), stypes)))) ||
        (!(al_is_null(xa_sb_get_val(al_cat(" ?gfneff:", afn), stypes))))) {
        throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": target function ", al_cat(afn, " cannot be generic"))))));
      } else if (al_truthy([&]() -> AlVal {
        const auto rc = xa_cmod_declared_retcnt(afn, mod);
        return (al_is_int(rc) && (!(rc == int64_t{1})));
      }())) {
        throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": target function ", al_cat(afn, " cannot return multiple values"))))));
      } else if (!(al_nth(int64_t{1}, frec) == xa_ffi_list_len(ps))) {
        throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": arity mismatch for ", al_cat(afn, al_cat(" (expected ", al_cat(al_str(al_nth(int64_t{1}, frec)), al_cat(", got ", al_cat(al_str(xa_ffi_list_len(ps)), ")"))))))))));
      } else if (!(al_is_null(xa_sb_get_val(afn, utbl)))) {
        throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": target function ", al_cat(afn, " cannot use affine !T types"))))));
      } else {
        const auto ft = al_if(al_is_null(ftypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(afn, ftypes); });
        const auto norm_ps = al_if(al_is_pair(ft), [&]() { return al_head(ft); }, [&]() { return nullptr; });
        const auto norm_ret = al_if(al_is_pair(ft), [&]() { return al_tail(ft); }, [&]() { return int64_t{0}; });
        const auto raw_rec = al_if(al_is_null(stypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?ffi_raw:", afn), stypes); });
        const auto raw_ps = al_if(al_is_pair(raw_rec), [&]() { return al_head(raw_rec); }, [&]() { return nullptr; });
        const auto raw_ret = al_if(al_is_pair(raw_rec), [&]() { return al_tail(raw_rec); }, [&]() { return nullptr; });
        [[maybe_unused]] const auto _pok = xa_ffi_check_exp_params_loop_opts(ps, norm_ps, raw_ps, int64_t{0}, csym, afn, strict_p);
        if (al_is_null(xa_ffi_alien_type_compat_p(rty, norm_ret, raw_ret, true))) {
          throw std::runtime_error(al_str(al_cat("FFI error in export-c ", al_cat(csym, al_cat(": return type of ", al_cat(afn, al_cat(" is incompatible with FFI type ", rty)))))));
        } else {
          return xa_ffi_validate_exports_loop(
            al_tail(exps),
            mod,
            isa,
            sym_pfx,
            funs,
            ftypes,
            stypes,
            utbl,
            pal_imports,
            xa_sb_put(nsym, al_list(al_sym("export-c"), ps, rty, afn), tbl)
          );
        }
      }
    }
  }
}

/// Reject any function whose declared capabilities intersect deny-mask (the target's denied set, plus ffi on builds
/// that are not --out-obj); sound because functions are pure by default (declared caps cover every inferred use).
[[nodiscard]] AlVal xa_ffi_check_denied_caps_loop(auto names, auto fncaps, auto deny_mask) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto fn = al_head(names);
    const auto cs = xa_sb_get_val(fn, fncaps);
    const auto caps = al_if(al_is_pair(cs), [&]() { return al_head(cs); }, [&]() { return nullptr; });
    const auto cmask = xa_caps_to_mask(caps);
    const auto bad = (cmask & deny_mask);
    if (!(bad == int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Target error in ", al_cat(fn, al_cat(": capability not supported on target: ", al_head(xa_mask_to_caps(bad)))))));
    } else {
      return xa_ffi_check_denied_caps_loop(al_tail(names), fncaps, deny_mask);
    }
  }
}

/// Build a canonical structural type key string for an FFI parameter list (ignoring parameter names).
[[nodiscard]] AlVal xa_ffi_param_types_key_loop(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto ty = al_tail(al_head(ps));
    const auto ts = al_if(al_truthy(xa_ffi_c_fn_ty_p(ty)), [&]() { return al_cat("cfn(", al_cat(xa_ffi_sig_type_key(xa_ffi_c_fn_params(ty), xa_ffi_c_fn_ret(ty)), ")")); }, [&]() { return al_str(ty); });
    const auto nacc = al_if((al_len(acc) == int64_t{0}), [&]() { return ts; }, [&]() { return al_cat(acc, al_cat(",", ts)); });
    return xa_ffi_param_types_key_loop(al_tail(ps), nacc);
  }
}

/// Build a canonical structural signature key string for `(params -> ret)` (ignoring parameter names).
[[nodiscard]] AlVal xa_ffi_sig_type_key(auto params, auto rty) {
  return al_cat(xa_ffi_param_types_key_loop(params, ""), al_cat("->", al_str(rty)));
}

/// Build a deterministic deduplication key for a `(ffi-callback afn params -> ret)` descriptor.
[[nodiscard]] AlVal xa_ffi_cb_sig_key(auto afn, auto params, auto rty) {
  return al_cat(afn, al_cat("|", xa_ffi_sig_type_key(params, rty)));
}

/// Sanitize an Alien function name into a lowercase C/assembler symbol suffix for callback labels.
[[nodiscard]] AlVal xa_ffi_cb_sanitize_fn(auto s) {
  if (al_is_str(s) && (al_len(s) > int64_t{0})) {
    return al_string_downcase(xa_ffi_sanitize_param_loop(s, int64_t{0}, al_len(s), ""));
  } else {
    return "fn";
  }
}

/// Return true when `e` is a pair whose head is the (reader-downcased) symbol `nm`.
[[nodiscard]] AlVal xa_ffi_head_is_p(auto e, auto nm) {
  return (al_is_pair(e) && al_eq(al_head(e), nm));
}

/// Join sanitized C parameter names of `ps` with commas (the canonical `__xa_ffi_cb` name field).
[[nodiscard]] AlVal xa_ffi_cb_names_loop(auto ps, auto idx, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    const auto nm = xa_ffi_c_param_name(al_head(al_head(ps)), idx);
    const auto nacc = al_if((idx == int64_t{0}), [&]() { return nm; }, [&]() { return al_cat(acc, al_cat(",", nm)); });
    return xa_ffi_cb_names_loop(al_tail(ps), al_fx_add(idx, int64_t{1}), nacc);
  }
}

/// Encode a parsed `(ffi-callback afn params rty)` into the opaque canonical `(__xa_ffi_cb "afn" "names" "sig")` form.
[[nodiscard]] AlVal xa_ffi_cb_encode(auto cb) {
  return al_list(
    al_sym("__xa_ffi_cb"),
    al_nth(int64_t{1}, cb),
    xa_ffi_cb_names_loop(al_nth(int64_t{2}, cb), int64_t{0}, ""),
    xa_ffi_sig_type_key(al_nth(int64_t{2}, cb), al_nth(int64_t{3}, cb))
  );
}

/// Return true when `e` is a canonical `(__xa_ffi_cb "afn" "names" "sig")` form with three string operands.
[[nodiscard]] AlVal xa_ffi_cb_canon_p(auto e) {
  return al_and(
    xa_ffi_head_is_p(e, al_sym("__xa_ffi_cb")),
    [&]() -> AlVal {
      return ((xa_ffi_list_len(e) == int64_t{4}) &&
        al_is_str(al_nth(int64_t{1}, e)) &&
        al_is_str(al_nth(int64_t{2}, e)) &&
        al_is_str(al_nth(int64_t{3}, e)));
    }
  );
}

/// Split string `s` on byte `sep` from index `i`, collecting the reversed field list into `acc`.
[[nodiscard]] AlVal xa_ffi_split_loop(auto s, auto sep, auto i, auto start, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(al_cons(al_sub(s, start, n), acc));
  } else if (al_at(s, i) == sep) {
    return xa_ffi_split_loop(
      s,
      sep,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return xa_ffi_split_loop(s, sep, al_fx_add(i, int64_t{1}), start, n, acc);
  }
}

/// Split string `s` on byte `sep`, returning nil for the empty string.
[[nodiscard]] AlVal xa_ffi_split(auto s, auto sep) {
  if (al_len(s) == int64_t{0}) {
    return nullptr;
  } else {
    return xa_ffi_split_loop(s, sep, int64_t{0}, int64_t{0}, al_len(s), nullptr);
  }
}

/// Zip callback parameter names and atomic type strings into `((name . ty) ...)`, failing closed on mismatch.
[[nodiscard]] AlVal xa_ffi_cb_zip_loop(auto names, auto tys, auto acc) {
  if (al_is_null(names) && al_is_null(tys)) {
    return al_reverse(acc);
  } else if (al_is_null(names) || al_is_null(tys)) {
    throw std::runtime_error(al_str("FFI error: malformed internal ffi-callback descriptor"));
  } else if (al_is_null(xa_ffi_atomic_param_type_valid_p(al_head(tys)))) {
    throw std::runtime_error(al_str(al_cat("FFI error: invalid ffi-callback parameter type ", al_head(tys))));
  } else {
    return xa_ffi_cb_zip_loop(
      al_tail(names),
      al_tail(tys),
      al_cons(al_cons(al_head(names), al_head(tys)), acc)
    );
  }
}

/// Decode a canonical `(__xa_ffi_cb ...)` form back into the parsed `(ffi-callback afn params rty)` shape.
[[nodiscard]] AlVal xa_ffi_cb_decode(auto e) {
  const auto afn = al_nth(int64_t{1}, e);
  const auto sig = al_nth(int64_t{3}, e);
  const auto ai = al_string_find(sig, "->", int64_t{0});
  if (al_is_null(ai) || (ai < int64_t{0})) {
    throw std::runtime_error(al_str("FFI error: malformed internal ffi-callback signature"));
  } else {
    const auto tys = xa_ffi_split(al_sub(sig, int64_t{0}, ai), int64_t{44});
    const auto rty = al_sub(sig, al_fx_add(ai, int64_t{2}), al_len(sig));
    const auto ps = xa_ffi_cb_zip_loop(xa_ffi_split(al_nth(int64_t{2}, e), int64_t{44}), tys, nullptr);
    if (al_is_null(xa_ffi_ret_type_valid_p(rty))) {
      throw std::runtime_error(al_str(al_cat("FFI error: invalid ffi-callback return type ", rty)));
    } else {
      return al_list(al_sym("ffi-callback"), afn, ps, rty);
    }
  }
}

/// Push elements of proper list `xs` onto worklist `stk` in left-to-right evaluation order.
[[nodiscard]] AlVal xa_ffi_push_list_ltr(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_ffi_push_list_ltr(al_tail(xs), al_cons(al_head(xs), stk));
  }
}

/// Push every element (including an improper dotted tail) of `xs` onto worklist `stk`.
[[nodiscard]] AlVal xa_ffi_push_any(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xa_ffi_push_any(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Iteratively test whether any raw `(ffi-callback ...)` form occurs outside quoted data in worklist `stk`.
[[nodiscard]] AlVal xa_ffi_cb_has_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_ffi_cb_has_p(rem);
    } else if (al_truthy(xa_ffi_head_is_p(e, al_sym("quote"))) ||
      al_truthy(xa_ffi_head_is_p(e, al_sym("__xa_vec_lit")))) {
      return xa_ffi_cb_has_p(rem);
    } else if (al_truthy(xa_ffi_head_is_p(e, al_sym("ffi-callback")))) {
      return true;
    } else {
      return xa_ffi_cb_has_p(xa_ffi_push_any(e, rem));
    }
  }
}

/// Rewrite one expression, replacing raw `(ffi-callback ...)` forms in expression positions by canonical `__xa_ffi_cb`
/// forms (binders, `case` keys and quoted data are never rewritten); returns `(expr . afns)`.
[[nodiscard]] AlVal xa_ffi_cb_rw_expr(auto e, auto afns) {
  if (al_is_null(al_is_pair(e))) {
    return al_cons(e, afns);
  } else if (al_truthy(xa_ffi_head_is_p(e, al_sym("quote"))) ||
    al_truthy(xa_ffi_head_is_p(e, al_sym("__xa_vec_lit")))) {
    return al_cons(e, afns);
  } else if (al_truthy(xa_ffi_head_is_p(e, al_sym("ffi-callback")))) {
    const auto cb = xa_ffi_parse_callback(e);
    return al_cons(xa_ffi_cb_encode(cb), al_cons(al_nth(int64_t{1}, cb), afns));
  } else if ((al_truthy(xa_ffi_head_is_p(e, al_sym("let"))) ||
      al_truthy(xa_ffi_head_is_p(e, al_sym("let*")))) &&
    al_is_pair(al_tail(e))) {
    const auto rb = xa_ffi_cb_rw_bnds(al_nth(int64_t{1}, e), nullptr, afns);
    const auto rr = xa_ffi_cb_rw_list(al_tail(al_tail(e)), nullptr, al_tail(rb));
    return al_cons(al_cons(al_head(e), al_cons(al_head(rb), al_head(rr))), al_tail(rr));
  } else if ((al_truthy(xa_ffi_head_is_p(e, al_sym("lambda"))) ||
      al_truthy(xa_ffi_head_is_p(e, al_sym("mv-let"))) ||
      al_truthy(xa_ffi_head_is_p(e, al_sym("__xa_setq")))) &&
    al_is_pair(al_tail(e))) {
    const auto rr = xa_ffi_cb_rw_list(al_tail(al_tail(e)), nullptr, afns);
    return al_cons(al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), al_head(rr))), al_tail(rr));
  } else if (al_truthy(xa_ffi_head_is_p(e, al_sym("case"))) && al_is_pair(al_tail(e))) {
    const auto rk = xa_ffi_cb_rw_list(al_list(al_nth(int64_t{1}, e)), nullptr, afns);
    const auto rc = xa_ffi_cb_rw_clauses(al_tail(al_tail(e)), true, nullptr, al_tail(rk));
    return al_cons(al_cons(al_head(e), al_cons(al_head(al_head(rk)), al_head(rc))), al_tail(rc));
  } else if (al_truthy(xa_ffi_head_is_p(e, al_sym("cond")))) {
    const auto rc = xa_ffi_cb_rw_clauses(al_tail(e), nullptr, nullptr, afns);
    return al_cons(al_cons(al_head(e), al_head(rc)), al_tail(rc));
  } else {
    return xa_ffi_cb_rw_list(e, nullptr, afns);
  }
}

/// Rewrite `let`/`let*` bindings: binder names and type annotations are kept, only each binding's RHS is rewritten.
[[nodiscard]] AlVal xa_ffi_cb_rw_bnds(auto bnds, auto out, auto afns) {
  if (al_is_null(bnds)) {
    return al_cons(al_reverse(out), afns);
  } else if (al_is_null(al_is_pair(bnds))) {
    return al_cons(xa_ffi_append_tail(al_reverse(out), bnds), afns);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && (xa_ffi_list_len(b) >= int64_t{2})) {
      const auto rb = al_reverse(b);
      const auto rr = xa_ffi_cb_rw_expr(al_head(rb), afns);
      return xa_ffi_cb_rw_bnds(
        al_tail(bnds),
        al_cons(al_reverse(al_cons(al_head(rr), al_tail(rb))), out),
        al_tail(rr)
      );
    } else {
      return xa_ffi_cb_rw_bnds(al_tail(bnds), al_cons(b, out), afns);
    }
  }
}

/// Rewrite `case` (`keep-head` t: clause keys kept) or `cond` (every clause element is an expression) clauses.
[[nodiscard]] AlVal xa_ffi_cb_rw_clauses(auto cls, auto keep_head, auto out, auto afns) {
  if (al_is_null(cls)) {
    return al_cons(al_reverse(out), afns);
  } else if (al_is_null(al_is_pair(cls))) {
    return al_cons(xa_ffi_append_tail(al_reverse(out), cls), afns);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_ffi_cb_rw_clauses(al_tail(cls), keep_head, al_cons(cl, out), afns);
    } else if (al_truthy(keep_head)) {
      const auto rr = xa_ffi_cb_rw_list(al_tail(cl), nullptr, afns);
      return xa_ffi_cb_rw_clauses(
        al_tail(cls),
        keep_head,
        al_cons(al_cons(al_head(cl), al_head(rr)), out),
        al_tail(rr)
      );
    } else {
      const auto rr = xa_ffi_cb_rw_list(cl, nullptr, afns);
      return xa_ffi_cb_rw_clauses(al_tail(cls), keep_head, al_cons(al_head(rr), out), al_tail(rr));
    }
  }
}

/// Rewrite each element of (possibly improper) list `xs` via `xa-ffi-cb-rw-expr`, accumulating reversed output.
[[nodiscard]] AlVal xa_ffi_cb_rw_list(auto xs, auto out, auto afns) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(out), afns);
  } else if (al_is_pair(xs)) {
    const auto r = xa_ffi_cb_rw_expr(al_head(xs), afns);
    return xa_ffi_cb_rw_list(al_tail(xs), al_cons(al_head(r), out), al_tail(r));
  } else {
    const auto r = xa_ffi_cb_rw_expr(xs, afns);
    return al_cons(xa_ffi_append_tail(al_reverse(out), al_head(r)), al_tail(r));
  }
}

/// Rebuild proper list `xs` with improper dotted tail `tl` (used for dotted forms during callback rewriting).
[[nodiscard]] AlVal xa_ffi_append_tail(auto xs, auto tl) {
  if (al_is_null(xs)) {
    return tl;
  } else {
    return xa_ffi_append_tail_loop(al_reverse(xs), tl);
  }
}

/// Tail-recursively cons reversed elements `rxs` onto tail `acc`.
[[nodiscard]] AlVal xa_ffi_append_tail_loop(auto rxs, auto acc) {
  if (al_is_null(rxs)) {
    return acc;
  } else {
    return xa_ffi_append_tail_loop(al_tail(rxs), al_cons(al_head(rxs), acc));
  }
}

/// Rewrite all raw `(ffi-callback ...)` forms in expression list `body`; returns `(new-body . target-fn-names)`.
[[nodiscard]] AlVal xa_ffi_cb_rewrite_body(auto body) {
  if (al_is_null(xa_ffi_cb_has_p(xa_ffi_push_any(body, nullptr)))) {
    return al_cons(body, nullptr);
  } else {
    return xa_ffi_cb_rw_list(body, nullptr, nullptr);
  }
}

/// Iteratively walk expression worklist `stk` to collect and deduplicate callback descriptors `(lbl afn ps rty)`.
[[nodiscard]] AlVal xa_ffi_collect_cbs_loop(auto stk, auto seen, auto idx, auto acc) {
  if (al_is_null(stk)) {
    return al_cons(al_reverse(acc), seen);
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_ffi_collect_cbs_loop(rem, seen, idx, acc);
    } else if (al_truthy(xa_ffi_head_is_p(e, al_sym("quote"))) ||
      al_truthy(xa_ffi_head_is_p(e, al_sym("__xa_vec_lit")))) {
      return xa_ffi_collect_cbs_loop(rem, seen, idx, acc);
    } else if (al_truthy(xa_ffi_cb_canon_p(e))) {
      const auto cb = xa_ffi_cb_decode(e);
      const auto afn = al_nth(int64_t{1}, cb);
      const auto ps = al_nth(int64_t{2}, cb);
      const auto rty = al_nth(int64_t{3}, cb);
      const auto key = xa_ffi_cb_sig_key(afn, ps, rty);
      if (al_has(seen, key)) {
        return xa_ffi_collect_cbs_loop(rem, seen, idx, acc);
      } else {
        const auto lbl = al_cat("__alien_cb_", al_cat(al_str(idx), al_cat("_", xa_ffi_cb_sanitize_fn(afn))));
        const auto desc = al_list(lbl, afn, ps, rty);
        return xa_ffi_collect_cbs_loop(
          rem,
          al_put(seen, key, lbl),
          al_fx_add(idx, int64_t{1}),
          al_cons(desc, acc)
        );
      }
    } else {
      return xa_ffi_collect_cbs_loop(xa_ffi_push_any_ltr(e, rem), seen, idx, acc);
    }
  }
}

/// Push all elements (and any dotted tail) of `xs` onto `stk` so they pop in left-to-right order.
[[nodiscard]] AlVal xa_ffi_push_any_ltr(auto xs, auto stk) {
  return xa_ffi_push_list_ltr(xa_ffi_push_any(xs, nullptr), stk);
}

/// Collect expression roots from all compiled functions in `funord` followed by top-level forms `tops`.
[[nodiscard]] AlVal xa_ffi_cmod_all_exprs_loop(auto names, auto funs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto hit = xa_sb_get(al_head(names), funs);
    if (al_is_null(hit)) {
      return xa_ffi_cmod_all_exprs_loop(al_tail(names), funs, acc);
    } else {
      return xa_ffi_cmod_all_exprs_loop(
        al_tail(names),
        funs,
        xa_ffi_push_list_ltr(al_nth(int64_t{3}, al_tail(hit)), acc)
      );
    }
  }
}

/// Collect `(descs . key-to-label-map)` deterministically across all functions and top-level forms in `cmod`.
[[nodiscard]] AlVal xa_ffi_collect_callbacks_full(auto cmod) {
  if (al_is_null(cmod) || al_is_null(xa_ffi_cmod_cb_used_p(cmod))) {
    return al_cons(nullptr, AlMap{});
  } else {
    const auto fexprs = xa_ffi_cmod_all_exprs_loop(xa_cmod_xcmfunord(cmod), xa_cmod_xcmfuns(cmod), nullptr);
    const auto all_rev = xa_ffi_push_list_ltr(xa_cmod_xcmtops(cmod), fexprs);
    const auto stk0 = al_reverse(all_rev);
    return xa_ffi_collect_cbs_loop(stk0, AlMap{}, int64_t{0}, nullptr);
  }
}

/// Return true when the scanner recorded at least one `ffi-callback` in `cmod` (the `" ?ffi_cb_used"` stypes marker).
[[nodiscard]] AlVal xa_ffi_cmod_cb_used_p(auto cmod) {
  const auto tt = xa_cmod_typtbl(cmod);
  return (al_is_pair(tt) &&
    al_is_pair(al_tail(tt)) &&
    (!(al_is_null(xa_sb_get_val(" ?ffi_cb_used", al_head(al_tail(tt)))))));
}

/// Collect `(descs . key-to-label-map)` deterministically from a raw top-level form list (AIR forms-lowering path).
[[nodiscard]] AlVal xa_ffi_collect_callbacks_forms(auto forms) {
  return xa_ffi_collect_cbs_loop(forms, AlMap{}, int64_t{0}, nullptr);
}

/// Build a map from `(xa-ffi-cb-sig-key afn params rty)` to `"__alien_cb_<N>_<fn>"` for `cmod`.
[[nodiscard]] AlVal xa_ffi_collect_callback_map(auto cmod) {
  return al_tail(xa_ffi_collect_callbacks_full(cmod));
}

/// Return the callback label for parsed callback `cb` from key map `cb-map`, or nil when unregistered.
[[nodiscard]] AlVal xa_ffi_cb_label_of(auto cb, auto cb_map) {
  if (al_is_null(cb_map)) {
    return nullptr;
  } else {
    return al_get(cb_map, xa_ffi_cb_sig_key(
      al_nth(int64_t{1}, cb),
      al_nth(int64_t{2}, cb),
      al_nth(int64_t{3}, cb)
    ));
  }
}

/// Convert internal `((name . ty) ...)` callback params into the frozen `((name ty) ...)` descriptor format.
[[nodiscard]] AlVal xa_ffi_cb_params_2list(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xa_ffi_cb_params_2list(
      al_tail(ps),
      al_cons(al_list(al_head(al_head(ps)), al_tail(al_head(ps))), acc)
    );
  }
}

/// Convert internal callback descriptors into the frozen `(cb-label alien-fn-name ((name ty) ...) ret-ty)` format.
[[nodiscard]] AlVal xa_ffi_cb_descs_frozen(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    return xa_ffi_cb_descs_frozen(
      al_tail(ds),
      al_cons(al_list(
        al_nth(int64_t{0}, d),
        al_nth(int64_t{1}, d),
        xa_ffi_cb_params_2list(al_nth(int64_t{2}, d), nullptr),
        al_nth(int64_t{3}, d)
      ), acc)
    );
  }
}

/// Check every callback parameter type against the target Alien function's normalized and raw parameter types,
/// enforcing `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
[[nodiscard]] AlVal xa_ffi_check_cb_params_loop_opts(auto ffi_ps, auto norm_ps, auto raw_ps, auto idx, auto afn, auto strict_p) {
  if (al_is_null(ffi_ps)) {
    return true;
  } else {
    const auto fty = al_tail(al_head(ffi_ps));
    const auto nty = al_if(al_is_pair(norm_ps), [&]() { return al_head(norm_ps); }, [&]() { return int64_t{0}; });
    const auto rty = al_if(al_is_pair(raw_ps), [&]() { return al_head(raw_ps); }, [&]() { return nullptr; });
    if (al_truthy(strict_p) && al_truthy(xa_ffi_strict_i64_narrow_p(fty, nty, rty))) {
      return xa_ffi_strict_i64_err(al_cat("ffi-callback ", afn), idx, afn, rty);
    } else if (al_truthy(xa_ffi_alien_type_compat_p(fty, nty, rty, nullptr))) {
      return xa_ffi_check_cb_params_loop_opts(
        al_tail(ffi_ps),
        al_if(al_is_pair(norm_ps), [&]() { return al_tail(norm_ps); }, [&]() { return nullptr; }),
        al_if(al_is_pair(raw_ps), [&]() { return al_tail(raw_ps); }, [&]() { return nullptr; }),
        al_fx_add(idx, int64_t{1}),
        afn,
        strict_p
      );
    } else {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback ", al_cat(afn, al_cat(": parameter ", al_cat(al_str(idx), al_cat(" of ", al_cat(afn, al_cat(" is incompatible with FFI type ", fty)))))))));
    }
  }
}

/// Check every callback parameter type against the target Alien function's normalized and raw parameter types.
[[nodiscard]] AlVal xa_ffi_check_cb_params_loop(auto ffi_ps, auto norm_ps, auto raw_ps, auto idx, auto afn) {
  return xa_ffi_check_cb_params_loop_opts(ffi_ps, norm_ps, raw_ps, idx, afn, nullptr);
}

/// Validate all collected callback descriptors against their target top-level Alien `def` functions.
[[nodiscard]] AlVal xa_ffi_validate_callbacks_loop(auto cbs, auto mod, auto isa, auto funs, auto ftypes, auto stypes, auto utbl) {
  if (al_is_null(cbs)) {
    return true;
  } else {
    const auto d = al_head(cbs);
    const auto afn = al_nth(int64_t{1}, d);
    const auto ps = al_nth(int64_t{2}, d);
    const auto rty = al_nth(int64_t{3}, d);
    [[maybe_unused]] const auto _rok = xa_ffi_check_abi_regs(ps, isa, al_cat("ffi-callback ", afn));
    const auto frec = xa_sb_get_val(afn, funs);
    if (al_is_null(frec)) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback: target must be a defined top-level def function: ", afn)));
    } else if (!(al_truthy(xa_ffi_fixed_target_p(afn, frec, stypes)))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback: target must have fixed arity (no &rest or &optional): ", afn)));
    } else if ((!(al_is_null(xa_sb_get_val(al_cat(" ?gfntp:", afn), stypes)))) ||
      (!(al_is_null(xa_sb_get_val(al_cat(" ?gfneff:", afn), stypes))))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback: target function ", al_cat(afn, " cannot be generic"))));
    } else if (al_truthy([&]() -> AlVal {
      const auto rc = xa_cmod_declared_retcnt(afn, mod);
      return (al_is_int(rc) && (!(rc == int64_t{1})));
    }())) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback: target function ", al_cat(afn, " cannot return multiple values"))));
    } else if (!(al_nth(int64_t{1}, frec) == xa_ffi_list_len(ps))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback: arity mismatch for ", al_cat(afn, al_cat(" (expected ", al_cat(al_str(al_nth(int64_t{1}, frec)), al_cat(", got ", al_cat(al_str(xa_ffi_list_len(ps)), ")"))))))));
    } else if (!(al_is_null(xa_sb_get_val(afn, utbl)))) {
      throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback: target function ", al_cat(afn, " cannot use affine !T types"))));
    } else {
      const auto ft = al_if(al_is_null(ftypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(afn, ftypes); });
      const auto norm_ps = al_if(al_is_pair(ft), [&]() { return al_head(ft); }, [&]() { return nullptr; });
      const auto norm_ret = al_if(al_is_pair(ft), [&]() { return al_tail(ft); }, [&]() { return int64_t{0}; });
      const auto raw_rec = al_if(al_is_null(stypes), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?ffi_raw:", afn), stypes); });
      const auto raw_ps = al_if(al_is_pair(raw_rec), [&]() { return al_head(raw_rec); }, [&]() { return nullptr; });
      const auto raw_ret = al_if(al_is_pair(raw_rec), [&]() { return al_tail(raw_rec); }, [&]() { return nullptr; });
      [[maybe_unused]] const auto _pok = xa_ffi_check_cb_params_loop_opts(
        ps,
        norm_ps,
        raw_ps,
        int64_t{0},
        afn,
        xa_cmod_strict_c_abi_p(mod)
      );
      if (al_is_null(xa_ffi_alien_type_compat_p(rty, norm_ret, raw_ret, true))) {
        throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback ", al_cat(afn, al_cat(": return type of ", al_cat(afn, al_cat(" is incompatible with FFI type ", rty)))))));
      } else {
        return xa_ffi_validate_callbacks_loop(al_tail(cbs), mod, isa, funs, ftypes, stypes, utbl);
      }
    }
  }
}

/// Find callback-typed parameters that require static call-site verification.
[[nodiscard]] AlVal xa_ffi_has_c_fn_param_p(auto ps) {
  return al_and(
    al_is_pair(ps),
    [&]() -> AlVal {
      return al_or(
        xa_ffi_c_fn_ty_p(al_tail(al_head(ps))),
        [&]() -> AlVal {
          return xa_ffi_has_c_fn_param_p(al_tail(ps));
        }
      );
    }
  );
}

/// Map every extern-c Alien name to its complete parameter list: the call-site checker verifies c-fn arguments of direct
/// calls and rejects any extern-c binding used as a first-class value.
[[nodiscard]] AlVal xa_ffi_extern_params_map_loop(auto exts, auto tbl) {
  if (al_is_null(exts)) {
    return tbl;
  } else {
    const auto d = al_head(exts);
    return xa_ffi_extern_params_map_loop(
      al_tail(exts),
      al_put(tbl, xa_ffi_ext_alien_name(d), xa_ffi_ext_params(d))
    );
  }
}

/// Reject extern-c binding nm used as a value: it names a C symbol with no closure object, so it can only be called
/// directly (a direct call is also what lets the checker verify c-fn callback arguments).
[[nodiscard]] AlVal xa_ffi_first_class_extern_err(auto nm, auto ps) {
  if (al_truthy(xa_ffi_has_c_fn_param_p(ps))) {
    throw std::runtime_error(al_str(al_cat("FFI error: extern-c with c-fn parameters requires a direct call: ", nm)));
  } else {
    throw std::runtime_error(al_str(al_cat("FFI error: extern-c ", al_cat(nm, " is not a first-class function value; call it directly (wrap the call in a lambda or def to pass it as a function)"))));
  }
}

/// Raise the standard callback signature mismatch error for parameter `idx` of extern-c `ext-name`.
[[nodiscard]] AlVal xa_ffi_cb_mismatch_err(auto ext_name, auto idx, auto cb, auto exp_ps, auto exp_rty) {
  throw std::runtime_error(al_str(al_cat("FFI error in call to extern-c ", al_cat(ext_name, al_cat(" parameter ", al_cat(al_str(idx), al_cat(": ffi-callback signature mismatch (got ", al_cat(xa_ffi_sig_type_key(al_nth(int64_t{2}, cb), al_nth(int64_t{3}, cb)), al_cat(", expected ", al_cat(xa_ffi_sig_type_key(exp_ps, exp_rty), ")"))))))))));
}

/// Collect the possible result expressions of a cond with an unshadowed final `t` clause.
[[nodiscard]] AlVal xa_ffi_cb_cond_results(auto cls, auto env, auto acc) {
  if (al_is_null(cls) || (!al_is_pair(al_head(cls)))) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    const auto res = xa_ffi_last_elem(cl);
    const auto out = al_cons(res, acc);
    if (al_is_null(al_tail(cls))) {
      if (al_eq(al_head(cl), true) && (!(al_has(env, "t")))) {
        return out;
      } else {
        return nullptr;
      }
    } else {
      return xa_ffi_cb_cond_results(al_tail(cls), env, out);
    }
  }
}

/// Prove every possible result has one known callback ABI; nil means this flow cannot be checked.
[[nodiscard]] AlVal xa_ffi_cb_prove_loop(auto stk, auto env, auto proven) {
  if (al_is_null(stk)) {
    return proven;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    const auto cb = [&]() -> AlVal {
      if (al_truthy(xa_ffi_cb_canon_p(e))) {
        return xa_ffi_cb_decode(e);
      } else if (al_is_sym(e) && (!al_is_null(e)) && al_has(env, al_str(e))) {
        return al_get(env, al_str(e));
      } else {
        return nullptr;
      }
    }();
    if (al_is_pair(cb)) {
      if (al_is_null(proven) ||
        al_truthy(xa_ffi_sigs_equal_p(
          al_nth(int64_t{2}, cb),
          al_nth(int64_t{3}, cb),
          al_nth(int64_t{2}, proven),
          al_nth(int64_t{3}, proven)
        ))) {
        return xa_ffi_cb_prove_loop(rem, env, cb);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(e) && al_eq(al_head(e), al_sym("if")) && (xa_ffi_list_len(e) == int64_t{4})) {
      return xa_ffi_cb_prove_loop(
        al_cons(al_nth(int64_t{2}, e), al_cons(al_nth(int64_t{3}, e), rem)),
        env,
        proven
      );
    } else if (al_is_pair(e) && al_eq(al_head(e), al_sym("cond"))) {
      const auto rs = xa_ffi_cb_cond_results(al_tail(e), env, nullptr);
      if (al_truthy(rs)) {
        return xa_ffi_cb_prove_loop(xa_rev_prepend(rs, rem), env, proven);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Require a proven callback ABI at each c-fn parameter, not merely an integer address.
[[nodiscard]] AlVal xa_ffi_check_ext_call_args(auto ext_name, auto args, auto params, auto idx, auto cb_env) {
  if (al_is_null(args) || al_is_null(params)) {
    return true;
  } else {
    const auto arg = al_head(args);
    const auto fty = al_tail(al_head(params));
    if (al_truthy(xa_ffi_c_fn_ty_p(fty))) {
      const auto exp_ps = xa_ffi_c_fn_params(fty);
      const auto exp_rty = xa_ffi_c_fn_ret(fty);
      const auto cb = xa_ffi_cb_prove_loop(al_list(arg), cb_env, nullptr);
      if (al_truthy(xa_ffi_head_is_p(arg, al_sym("lambda"))) ||
        al_truthy(xa_ffi_head_is_p(arg, al_sym("fn")))) {
        throw std::runtime_error(al_str(al_cat("FFI error in call to extern-c ", al_cat(ext_name, al_cat(" parameter ", al_cat(al_str(idx), ": lambda/closure cannot be passed as c-fn callback; use (ffi-callback top-level-fn ...)"))))));
      } else if (al_is_null(cb)) {
        throw std::runtime_error(al_str(al_cat("FFI error in call to extern-c ", al_cat(ext_name, al_cat(" parameter ", al_cat(al_str(idx), ": ffi-callback passed to c-fn parameter must be statically known on every path"))))));
      } else if (!(al_truthy(xa_ffi_sigs_equal_p(al_nth(int64_t{2}, cb), al_nth(int64_t{3}, cb), exp_ps, exp_rty)))) {
        return xa_ffi_cb_mismatch_err(ext_name, idx, cb, exp_ps, exp_rty);
      } else {
        return xa_ffi_check_ext_call_args(
          ext_name,
          al_tail(args),
          al_tail(params),
          al_fx_add(idx, int64_t{1}),
          cb_env
        );
      }
    } else {
      return xa_ffi_check_ext_call_args(
        ext_name,
        al_tail(args),
        al_tail(params),
        al_fx_add(idx, int64_t{1}),
        cb_env
      );
    }
  }
}

/// Pair each initializer with its actual lexical scope and record proven, immutable callback aliases.
[[nodiscard]] AlVal xa_ffi_cb_env_bind_loop(auto bnds, auto cur_env, auto orig_env, auto seq_p, auto stk) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_cons(cur_env, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_is_sym(al_head(b)) &&
      (!al_is_null(al_head(b))) &&
      al_is_pair(al_tail(b))) {
      const auto vn = al_str(al_head(b));
      const auto rhs = xa_ffi_last_elem(b);
      const auto lookup_env = al_if(al_truthy(seq_p), [&]() { return cur_env; }, [&]() { return orig_env; });
      const auto mutated = al_get(cur_env, al_sym("ffi-mutated"));
      const auto cb = al_if(al_truthy(xa_avl_get(vn, mutated)), [&]() { return nullptr; }, [&]() { return xa_ffi_cb_prove_loop(al_list(rhs), lookup_env, nullptr); });
      const auto nenv = al_put(cur_env, vn, al_if(al_truthy(cb), [&]() { return cb; }, [&]() { return true; }));
      return xa_ffi_cb_env_bind_loop(
        al_tail(bnds),
        nenv,
        orig_env,
        seq_p,
        al_cons(al_cons(rhs, lookup_env), stk)
      );
    } else if (al_is_sym(b) && (!al_is_null(b))) {
      return xa_ffi_cb_env_bind_loop(
        al_tail(bnds),
        al_put(cur_env, al_str(b), true),
        orig_env,
        seq_p,
        stk
      );
    } else {
      return xa_ffi_cb_env_bind_loop(al_tail(bnds), cur_env, orig_env, seq_p, stk);
    }
  }
}

/// Mark every symbol bound by a lambda/def/mv-let parameter list as a plain (non-callback) local in `env`.
[[nodiscard]] AlVal xa_ffi_cb_env_unbind_params(auto ps, auto env) {
  if (al_is_null(ps)) {
    return env;
  } else if (al_is_sym(ps)) {
    return al_put(env, al_str(ps), true);
  } else if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(p)) {
        return p;
      } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return al_head(p);
      } else {
        return nullptr;
      }
    }();
    return xa_ffi_cb_env_unbind_params(
      al_tail(ps),
      al_if(al_is_null(nm), [&]() { return env; }, [&]() { return al_put(env, al_str(nm), true); })
    );
  } else {
    return env;
  }
}

/// Push `(expr . cb-env)` items for a list of expressions onto the call-site checker worklist.
[[nodiscard]] AlVal xa_ffi_push_env_exprs(auto xs, auto cb_env, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xa_ffi_push_env_exprs(al_tail(xs), cb_env, al_cons(al_cons(al_head(xs), cb_env), stk));
  } else {
    return al_cons(al_cons(xs, cb_env), stk);
  }
}

/// Reject a callback form whose target name is shadowed by a local binding (closures can never be C callbacks).
[[nodiscard]] AlVal xa_ffi_check_cb_target_local(auto e, auto cb_env) {
  const auto cb = xa_ffi_cb_decode(e);
  if (al_has(cb_env, al_nth(int64_t{1}, cb))) {
    throw std::runtime_error(al_str(al_cat("FFI error in ffi-callback: target ", al_cat(al_nth(int64_t{1}, cb), " is a local binding (lambdas/closures are not allowed); it must name a top-level def function"))));
  } else {
    return true;
  }
}

/// Iteratively verify all call sites in `stk` (the scanner has already expanded `->>` into direct calls): `c-fn`
/// callback signatures at `extern-c` calls, callback targets, and that every extern-c binding is only called directly.
[[nodiscard]] AlVal xa_ffi_check_cb_calls_loop(auto stk, auto ext_map) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto item = al_head(stk);
    const auto e = al_head(item);
    const auto cb_env = al_tail(item);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      if (al_is_sym(e) &&
        (!al_is_null(e)) &&
        al_has(ext_map, al_str(e)) &&
        (!(al_has(cb_env, al_str(e))))) {
        return xa_ffi_first_class_extern_err(al_str(e), al_get(ext_map, al_str(e)));
      } else {
        return xa_ffi_check_cb_calls_loop(rem, ext_map);
      }
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_is_null(al_is_sym(hd)) || al_is_null(hd)) {
        return xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(e, cb_env, rem), ext_map);
      } else {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_ffi_check_cb_calls_loop(rem, ext_map);
        } else if (al_truthy(xa_ffi_cb_canon_p(e))) {
          [[maybe_unused]] const auto _ok = xa_ffi_check_cb_target_local(e, cb_env);
          return xa_ffi_check_cb_calls_loop(rem, ext_map);
        } else if (al_equal(hn, "case") && al_is_pair(args)) {
          return xa_ffi_check_cb_calls_loop(
            al_cons(al_cons(al_head(args), cb_env), xa_ffi_push_case_bodies(al_tail(args), cb_env, rem)),
            ext_map
          );
        } else if (al_equal(hn, "cond")) {
          return xa_ffi_check_cb_calls_loop(
            xa_ffi_push_env_exprs(xa_leaf_cond_push(args, nullptr), cb_env, rem),
            ext_map
          );
        } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
          al_is_pair(args) &&
          al_truthy(xa_ffi_list_len_ok_p(al_head(args)))) {
          const auto bound = xa_ffi_cb_env_bind_loop(al_head(args), cb_env, cb_env, al_equal(hn, "let*"), rem);
          return xa_ffi_check_cb_calls_loop(
            xa_ffi_push_env_exprs(al_tail(args), al_head(bound), al_tail(bound)),
            ext_map
          );
        } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
          return xa_ffi_check_cb_calls_loop(
            xa_ffi_push_env_exprs(
              al_tail(args),
              xa_ffi_cb_env_unbind_params(al_head(args), cb_env),
              rem
            ),
            ext_map
          );
        } else if (al_equal(hn, "mv-let") && al_is_pair(args) && al_is_pair(al_tail(args))) {
          return xa_ffi_check_cb_calls_loop(
            al_cons(al_cons(al_nth(int64_t{1}, args), cb_env), xa_ffi_push_env_exprs(
              al_tail(al_tail(args)),
              xa_ffi_cb_env_unbind_params(al_head(args), cb_env),
              rem
            )),
            ext_map
          );
        } else if (al_has(ext_map, al_str(hd)) && (!(al_has(cb_env, al_str(hd))))) {
          [[maybe_unused]] const auto _ok = xa_ffi_check_ext_call_args(
            al_str(hd),
            args,
            al_get(ext_map, al_str(hd)),
            int64_t{0},
            cb_env
          );
          return xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(args, cb_env, rem), ext_map);
        } else {
          return xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(args, cb_env, rem), ext_map);
        }
      }
    }
  }
}

/// Push the body expressions (never the keys) of every `case` clause onto the checker worklist.
[[nodiscard]] AlVal xa_ffi_push_case_bodies(auto cls, auto cb_env, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    return xa_ffi_push_case_bodies(
      al_tail(cls),
      cb_env,
      al_if(al_is_pair(cl), [&]() { return xa_ffi_push_env_exprs(al_tail(cl), cb_env, stk); }, [&]() { return stk; })
    );
  }
}

/// Return true when `xs` is a proper (possibly empty) list.
[[nodiscard]] AlVal xa_ffi_list_len_ok_p(auto xs) {
  return (xa_ffi_list_len(xs) >= int64_t{0});
}

/// Collect the top-level function bodies of `mod` into checker worklist items paired with an empty callback env.
[[nodiscard]] AlVal xa_ffi_cmod_env_items_loop(auto names, auto funs, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto hit = xa_sb_get(al_head(names), funs);
    if (al_is_null(hit)) {
      return xa_ffi_cmod_env_items_loop(al_tail(names), funs, acc);
    } else {
      const auto frec = al_tail(hit);
      const auto body = al_nth(int64_t{3}, frec);
      const auto env0 = xa_ffi_cb_env_unbind_params(al_nth(int64_t{2}, frec), xa_ffi_cb_body_env(body));
      return xa_ffi_cmod_env_items_loop(al_tail(names), funs, xa_ffi_push_env_exprs(body, env0, acc));
    }
  }
}

/// Conservatively forget aliases of any names assigned within the same function or top-level body.
[[nodiscard]] AlVal xa_ffi_cb_body_env(auto body) {
  return al_put(AlMap{}, al_sym("ffi-mutated"), xa_typ_scan_mset_loop(body, nullptr));
}

/// Check all functions and top-level expressions of a module with callbacks or extern-c declarations.
[[nodiscard]] AlVal xa_ffi_check_callback_call_sites(auto mod, auto exts, auto cbs) {
  const auto ext_map = xa_ffi_extern_params_map_loop(exts, AlMap{});
  if (al_is_null(cbs) && (al_len(ext_map) == int64_t{0})) {
    return true;
  } else {
    const auto tops = xa_cmod_xcmtops(mod);
    const auto fitems = xa_ffi_cmod_env_items_loop(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), nullptr);
    return xa_ffi_check_cb_calls_loop(
      xa_ffi_push_env_exprs(tops, xa_ffi_cb_body_env(tops), fitems),
      ext_map
    );
  }
}

/// Return the last element of non-empty proper list `xs` (the RHS of a plain or typed `let` binding).
[[nodiscard]] AlVal xa_ffi_last_elem(auto xs) {
  if (al_is_null(al_is_pair(al_tail(xs)))) {
    return al_head(xs);
  } else {
    return xa_ffi_last_elem(al_tail(xs));
  }
}

/// Reject callbacks outside object mode and check targets and call sites before dead code can be removed.
[[nodiscard]] AlVal xa_ffi_check_callbacks_early(auto mod) {
  const auto cbs = al_head(xa_ffi_collect_callbacks_full(mod));
  const auto ffi = xa_cmod_ffi(mod);
  const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
  if (al_is_null(cbs)) {
    if (al_is_null(exts)) {
      return true;
    } else {
      return xa_ffi_check_callback_call_sites(mod, exts, nullptr);
    }
  } else if (!al_truthy(xa_cmod_out_obj_p(mod))) {
    throw std::runtime_error(al_str("FFI error: ffi-callback requires --out-obj <path.o>"));
  } else {
    const auto td = xa_cmod_target_desc(mod);
    const auto isa = al_if(al_is_null(td), [&]() { return nullptr; }, [&]() { return xa_tgt_isa(td); });
    const auto tt = xa_cmod_typtbl(mod);
    const auto ftypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
    const auto stypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    [[maybe_unused]] const auto _v = xa_ffi_validate_callbacks_loop(
      cbs,
      mod,
      isa,
      xa_cmod_xcmfuns(mod),
      ftypes,
      stypes,
      nullptr
    );
    return xa_ffi_check_callback_call_sites(mod, exts, cbs);
  }
}

/// Run full §2.1, §3.3, and §6 static validation for FFI declarations, callbacks, `--lib-prefix`, target-denied caps, and `--out-elf` gates.
[[nodiscard]] AlVal xa_ffi_validate_mod(auto mod) {
  const auto td = xa_cmod_target_desc(mod);
  const auto isa = xa_tgt_isa(td);
  const auto sym_pfx = xa_tgt_sym_pfx(td);
  const auto out_obj_p = xa_cmod_out_obj_p(mod);
  const auto lib_p = xa_cmod_lib_mode_p(mod);
  const auto lib_pfx = xa_cmod_lib_prefix(mod);
  const auto ffi = xa_cmod_ffi(mod);
  const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
  const auto exps = al_if(al_is_pair(ffi), [&]() { return al_tail(ffi); }, [&]() { return nullptr; });
  const auto cbs = al_head(xa_ffi_collect_callbacks_full(mod));
  if (al_is_null(xa_ffi_lib_prefix_valid_p(lib_pfx))) {
    throw std::runtime_error(al_str(al_cat("FFI error: invalid --lib-prefix identifier: ", al_str(lib_pfx))));
  } else if (al_truthy(lib_p) && (!al_is_null(xa_ffi_lib_prefix_reserved_why(lib_pfx)))) {
    throw std::runtime_error(al_str(al_cat("FFI error: --lib-prefix ", al_cat(lib_pfx, al_cat(" is reserved: ", xa_ffi_lib_prefix_reserved_why(lib_pfx))))));
  } else if (al_truthy(lib_p) && (!al_truthy(out_obj_p))) {
    throw std::runtime_error(al_str("Target error: --lib requires --out-obj <path.o>"));
  } else if (al_truthy(lib_p) && (!al_is_null(xa_cmod_xcmglobord(mod)))) {
    throw std::runtime_error(al_str("FFI error: --lib mode forbids mutable defvar globals"));
  } else if ((!al_truthy(out_obj_p)) && (!al_is_null(exts))) {
    throw std::runtime_error(al_str("FFI error: extern-c requires --out-obj <path.o> (not supported in static --out-elf mode)"));
  } else if ((!al_truthy(out_obj_p)) && (!al_is_null(exps))) {
    throw std::runtime_error(al_str("FFI error: export-c requires --out-obj <path.o> (not supported in static --out-elf mode)"));
  } else if ((!al_truthy(out_obj_p)) && (!al_is_null(cbs))) {
    throw std::runtime_error(al_str("FFI error: ffi-callback requires --out-obj <path.o> (not supported in static --out-elf mode)"));
  } else {
    const auto eff_deny = xa_caps_eff_deny_mask(mod);
    [[maybe_unused]] const auto _dok = al_if((eff_deny == int64_t{0}), [&]() { return true; }, [&]() { return xa_ffi_check_denied_caps_loop(xa_cmod_xcmfunord(mod), xa_cmod_fncaps(mod), eff_deny); });
    const auto has_ffi = al_or(
      (!al_is_null(exts)),
      [&]() -> AlVal {
        return al_or(
          (!al_is_null(exps)),
          [&]() -> AlVal {
            return al_or((!al_is_null(cbs)), [&]() -> AlVal { return lib_p; });
          }
        );
      }
    );
    if (al_is_null(has_ffi)) {
      return mod;
    } else {
      const auto t0 = xa_ffi_seed_sym_map(al_list("main", "_start"), sym_pfx, al_sym("reserved"), AlMap{});
      const auto t1 = xa_ffi_seed_sym_map(xa_ffi_lifecycle_names(lib_pfx), sym_pfx, al_sym("lifecycle"), t0);
      const auto t2 = xa_ffi_validate_externs_loop(exts, isa, sym_pfx, xa_cmod_xcmfuns(mod), t1);
      const auto tt = xa_cmod_typtbl(mod);
      const auto ftypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
      const auto stypes = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
      const auto pal_imports = al_if(al_is_null(exps), [&]() { return nullptr; }, [&]() { return xa_air_rt_pal_import_names(); });
      [[maybe_unused]] const auto _t3 = xa_ffi_validate_exports_loop(
        exps,
        mod,
        isa,
        sym_pfx,
        xa_cmod_xcmfuns(mod),
        ftypes,
        stypes,
        xa_cmod_utbl(mod),
        pal_imports,
        t2
      );
      [[maybe_unused]] const auto _t4 = xa_ffi_validate_callbacks_loop(
        cbs,
        mod,
        isa,
        xa_cmod_xcmfuns(mod),
        ftypes,
        stypes,
        xa_cmod_utbl(mod)
      );
      [[maybe_unused]] const auto _t5 = al_if((al_is_null(exts) && al_is_null(cbs)), [&]() { return true; }, [&]() { return xa_ffi_check_callback_call_sites(mod, exts, cbs); });
      return mod;
    }
  }
}

/// Tail-recursively collect and parse `(extern-c ...)` and `(export-c ...)` forms from a top-level form list.
[[nodiscard]] AlVal xa_ffi_collect_decls_loop(auto forms, auto exts, auto exps) {
  if (al_is_null(forms)) {
    return al_cons(al_reverse(exts), al_reverse(exps));
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "extern-c")) {
        return xa_ffi_collect_decls_loop(rem, al_cons(xa_ffi_parse_extern(f), exts), exps);
      } else if (al_equal(hn, "export-c")) {
        return xa_ffi_collect_decls_loop(rem, exts, al_cons(xa_ffi_parse_export(f), exps));
      } else {
        return xa_ffi_collect_decls_loop(rem, exts, exps);
      }
    } else {
      return xa_ffi_collect_decls_loop(rem, exts, exps);
    }
  }
}

/// Collect and parse all `(extern-c ...)` and `(export-c ...)` declarations from `forms`, returning `(externs . exports)`.
[[nodiscard]] AlVal xa_ffi_collect_decls(auto forms) {
  return xa_ffi_collect_decls_loop(forms, nullptr, nullptr);
}

/// Convert an ASCII string to uppercase for deterministic C header include guards.
[[nodiscard]] AlVal xa_ffi_upper_ascii_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    const auto ch = al_if(((c >= int64_t{97}) && (c <= int64_t{122})), [&]() { return al_sub("ABCDEFGHIJKLMNOPQRSTUVWXYZ", al_fx_sub(c, int64_t{97}), al_fx_sub(c, int64_t{96})); }, [&]() { return al_sub(s, i, al_fx_add(i, int64_t{1})); });
    return xa_ffi_upper_ascii_loop(s, al_fx_add(i, int64_t{1}), n, al_cat(acc, ch));
  }
}

/// Return the uppercase ASCII version of string `s`.
[[nodiscard]] AlVal xa_ffi_upper_ascii(auto s) {
  return xa_ffi_upper_ascii_loop(s, int64_t{0}, al_len(s), "");
}

/// Map an FFI boundary type string to its C99 type spelling for `--emit-header`.
[[nodiscard]] AlVal xa_ffi_type_to_c99(auto ty) {
  if (al_equal(ty, "i64")) {
    return "int64_t";
  } else if (al_equal(ty, "u64")) {
    return "uint64_t";
  } else if (al_equal(ty, "i32")) {
    return "int32_t";
  } else if (al_equal(ty, "u32")) {
    return "uint32_t";
  } else if (al_equal(ty, "f64")) {
    return "double";
  } else if (al_equal(ty, "f32")) {
    return "float";
  } else if (al_equal(ty, "bool")) {
    return "bool";
  } else if (al_equal(ty, "c-ptr")) {
    return "void *";
  } else if (al_equal(ty, "c-str")) {
    return "const char *";
  } else if (al_equal(ty, "c-bytes")) {
    return "const uint8_t *";
  } else if (al_equal(ty, "c-mut-bytes")) {
    return "uint8_t *";
  } else if (al_equal(ty, "void")) {
    return "void";
  } else {
    throw std::runtime_error(al_str(al_cat("FFI error: unknown FFI type for C99 header: ", al_str(ty))));
  }
}

/// Recognize C/C++ keywords, predefined tokens and names supplied by the header's standard includes.
[[nodiscard]] AlVal xa_ffi_c_keyword_p(auto s) {
  return xa_ffi_str_in_p(
    s,
    al_list(
      "auto",
      "break",
      "case",
      "char",
      "const",
      "continue",
      "default",
      "do",
      "double",
      "else",
      "enum",
      "extern",
      "float",
      "for",
      "goto",
      "if",
      "inline",
      "int",
      "long",
      "register",
      "restrict",
      "return",
      "short",
      "signed",
      "sizeof",
      "static",
      "struct",
      "switch",
      "typedef",
      "union",
      "unsigned",
      "void",
      "volatile",
      "while",
      "bool",
      "true",
      "false",
      "class",
      "namespace",
      "template",
      "typename",
      "new",
      "delete",
      "operator",
      "private",
      "protected",
      "public",
      "virtual",
      "this",
      "try",
      "catch",
      "throw",
      "using",
      "nullptr",
      "alignas",
      "alignof",
      "and",
      "and_eq",
      "asm",
      "bitand",
      "bitor",
      "char8_t",
      "char16_t",
      "char32_t",
      "compl",
      "concept",
      "consteval",
      "constexpr",
      "constinit",
      "const_cast",
      "co_await",
      "co_return",
      "co_yield",
      "decltype",
      "dynamic_cast",
      "explicit",
      "export",
      "friend",
      "mutable",
      "noexcept",
      "not",
      "not_eq",
      "or",
      "or_eq",
      "reinterpret_cast",
      "requires",
      "static_assert",
      "static_cast",
      "thread_local",
      "typeid",
      "wchar_t",
      "xor",
      "xor_eq",
      "typeof",
      "typeof_unqual",
      "NULL",
      "offsetof",
      "max_align_t",
      "ptrdiff_t",
      "size_t",
      "nullptr_t",
      "intptr_t",
      "uintptr_t",
      "intmax_t",
      "uintmax_t",
      "rsize_t"
    )
  );
}

/// Recognize stdint typedef families without blocking unrelated private identifiers ending in `_t`.
[[nodiscard]] AlVal xa_ffi_c_stdint_name_p(auto s) {
  const auto p = xa_ffi_internal_sym_prefix(
    s,
    al_list("uint_fast", "int_fast", "uint_least", "int_least", "uint", "int")
  );
  return al_and(
    p,
    [&]() -> AlVal {
      return xa_ffi_str_in_p(al_sub(s, al_len(p), al_len(s)), al_list("8_t", "16_t", "32_t", "64_t"));
    }
  );
}

/// Reject implementation-reserved names, header typedefs/macros (`ExtBytesRegistry`, `EXT_BYTES_*`), and standard macros.
[[nodiscard]] AlVal xa_ffi_c_header_reserved_p(auto s) {
  return al_or(
    (al_at_c<0>(s) == int64_t{95}),
    [&]() -> AlVal {
      return al_or(
        al_equal(s, "ExtBytesRegistry"),
        [&]() -> AlVal {
          return al_or(
            xa_ffi_c_keyword_p(s),
            [&]() -> AlVal {
              return al_or(
                xa_ffi_c_stdint_name_p(s),
                [&]() -> AlVal {
                  return xa_ffi_internal_sym_prefix(
                    s,
                    al_list(
                      "ALIEN_FFI_",
                      "ALIEN_EXT_BYTES_",
                      "EXT_BYTES_",
                      "INT8_",
                      "INT16_",
                      "INT32_",
                      "INT64_",
                      "UINT8_",
                      "UINT16_",
                      "UINT32_",
                      "UINT64_",
                      "INT_LEAST",
                      "UINT_LEAST",
                      "INT_FAST",
                      "UINT_FAST",
                      "INTPTR_",
                      "UINTPTR_",
                      "INTMAX_",
                      "UINTMAX_",
                      "PTRDIFF_",
                      "SIG_ATOMIC_",
                      "SIZE_",
                      "RSIZE_",
                      "WCHAR_",
                      "WINT_"
                    )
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

/// Replace non-C-identifier characters in parameter name `s` with `_` for clean C99/C++ prototypes.
[[nodiscard]] AlVal xa_ffi_sanitize_param_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    const auto ch = al_if(al_truthy(xa_ffi_c_ident_cont_p(c)), [&]() { return al_sub(s, i, al_fx_add(i, int64_t{1})); }, [&]() { return "_"; });
    return xa_ffi_sanitize_param_loop(s, al_fx_add(i, int64_t{1}), n, al_cat(acc, ch));
  }
}

/// Produce a valid, non-keyword C99/C++ parameter identifier from an Alien parameter name and index.
[[nodiscard]] AlVal xa_ffi_c_param_name(auto raw, auto idx) {
  const auto s0 = al_if((al_is_str(raw) && (al_len(raw) > int64_t{0})), [&]() { return xa_ffi_sanitize_param_loop(raw, int64_t{0}, al_len(raw), ""); }, [&]() { return al_cat("arg", al_str(idx)); });
  const auto s1 = al_if(al_truthy(xa_ffi_c_ident_start_p(al_at_c<0>(s0))), [&]() { return s0; }, [&]() { return al_cat("p_", s0); });
  if (al_truthy(xa_ffi_c_header_reserved_p(s1))) {
    return al_cat("p_", s1);
  } else {
    return s1;
  }
}

/// Format a C99 declaration pair (`type` + `name`) without a redundant space after `*`.
[[nodiscard]] AlVal xa_ffi_c99_decl(auto cty, auto name) {
  const auto n = al_len(cty);
  if ((n > int64_t{0}) && (al_at(cty, al_fx_sub(n, int64_t{1})) == int64_t{42})) {
    return al_cat(cty, name);
  } else {
    return al_cat(cty, al_cat(" ", name));
  }
}

/// Suffix a colliding C99 parameter candidate with _<k> until unique in seen.
[[nodiscard]] AlVal xa_ffi_c99_dedup_param_k(auto cand, auto k, auto seen) {
  const auto nm = al_cat(cand, al_cat("_", al_str(k)));
  if (!(al_has(seen, nm))) {
    return nm;
  } else {
    return xa_ffi_c99_dedup_param_k(cand, al_fx_add(k, int64_t{1}), seen);
  }
}

/// Resolve a sanitized C99 parameter name against seen names, appending _<idx> on collision.
[[nodiscard]] AlVal xa_ffi_c99_dedup_param(auto base, auto idx, auto seen) {
  if (!(al_has(seen, base))) {
    return base;
  } else {
    const auto cand = al_cat(base, al_cat("_", al_str(idx)));
    if (!(al_has(seen, cand))) {
      return cand;
    } else {
      return xa_ffi_c99_dedup_param_k(cand, int64_t{1}, seen);
    }
  }
}

/// Map an FFI boundary type (atomic or `c-fn` looked up in `cb-map`) to its C99 type spelling.
[[nodiscard]] AlVal xa_ffi_type_to_c99_with_cb(auto ty, auto cb_map) {
  if (al_truthy(xa_ffi_c_fn_ty_p(ty))) {
    const auto key = xa_ffi_sig_type_key(xa_ffi_c_fn_params(ty), xa_ffi_c_fn_ret(ty));
    if ((!al_is_null(cb_map)) && al_has(cb_map, key)) {
      return al_get(cb_map, key);
    } else {
      return "void *";
    }
  } else {
    return xa_ffi_type_to_c99(ty);
  }
}

/// Collect all callback typedef names recorded in `cb-map` into a set so parameter names never shadow typedefs.
// local
[[nodiscard]] AlVal xa_ffi_cb_typedef_set_loop(auto ks, auto cb_map, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_ffi_cb_typedef_set_loop(
      al_tail(ks),
      cb_map,
      al_put(acc, al_get(cb_map, al_head(ks)), true)
    );
  }
}

/// Build a lookup set of emitted callback typedef names from `cb-map` (empty map when `cb-map` is nil).
// local
[[nodiscard]] AlVal xa_ffi_cb_typedef_set(auto cb_map) {
  if (al_is_null(cb_map)) {
    return AlMap{};
  } else {
    return xa_ffi_cb_typedef_set_loop(al_map_keys(cb_map), cb_map, AlMap{});
  }
}

/// Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty), resolving `c-fn` via `cb-map`.
[[nodiscard]] AlVal xa_ffi_c99_params_loop_cb(auto ps, auto idx, auto seen, auto cb_map, auto acc) {
  if (al_is_null(ps)) {
    if (idx == int64_t{0}) {
      return "void";
    } else {
      return acc;
    }
  } else {
    const auto p = al_head(ps);
    const auto cb_set = xa_ffi_cb_typedef_set(cb_map);
    const auto pnm_raw = xa_ffi_c_param_name(al_head(p), idx);
    const auto pnm0 = al_if(al_has(cb_set, pnm_raw), [&]() { return al_cat("p_", pnm_raw); }, [&]() { return pnm_raw; });
    const auto pnm = xa_ffi_c99_dedup_param(pnm0, idx, seen);
    const auto nseen0 = al_put(seen, pnm, true);
    const auto is_cb = (al_equal(al_tail(p), "c-bytes") || al_equal(al_tail(p), "c-mut-bytes"));
    const auto lnm0 = al_if(al_truthy(is_cb), [&]() { return al_cat(pnm, "_len"); }, [&]() { return ""; });
    const auto lnm = [&]() -> AlVal {
      if (al_truthy(is_cb)) {
        return xa_ffi_c99_dedup_param(
          al_if(al_has(cb_set, lnm0), [&]() { return al_cat("p_", lnm0); }, [&]() { return lnm0; }),
          idx,
          nseen0
        );
      } else {
        return "";
      }
    }();
    const auto nseen = al_if(al_truthy(is_cb), [&]() { return al_put(nseen0, lnm, true); }, [&]() { return nseen0; });
    const auto cty = xa_ffi_type_to_c99_with_cb(al_tail(p), cb_map);
    const auto decl = al_if(al_truthy(is_cb), [&]() { return al_cat(xa_ffi_c99_decl(cty, pnm), al_cat(", ", xa_ffi_c99_decl("size_t", lnm))); }, [&]() { return xa_ffi_c99_decl(cty, pnm); });
    const auto nacc = al_if((idx == int64_t{0}), [&]() { return decl; }, [&]() { return al_cat(acc, al_cat(", ", decl)); });
    return xa_ffi_c99_params_loop_cb(al_tail(ps), al_fx_add(idx, int64_t{1}), nseen, cb_map, nacc);
  }
}

/// Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty).
[[nodiscard]] AlVal xa_ffi_c99_params_loop(auto ps, auto idx, auto seen, auto acc) {
  return xa_ffi_c99_params_loop_cb(ps, idx, seen, nullptr, acc);
}

/// Generate a numbered callback typedef identifier, leaving user-exported names available unchanged.
[[nodiscard]] AlVal xa_ffi_next_cb_typedef(auto pfx, auto idx, auto exports) {
  const auto nm = al_cat(pfx, al_cat("cb_", al_cat(al_str(idx), "_t")));
  if (al_has(exports, nm)) {
    return xa_ffi_next_cb_typedef(pfx, al_fx_add(idx, int64_t{1}), exports);
  } else {
    return al_cons(nm, al_fx_add(idx, int64_t{1}));
  }
}

/// Collect structurally deduplicated C99 callback `typedef`s from one parameter list into `(cb-map idx lines-rev)`.
[[nodiscard]] AlVal xa_ffi_collect_cb_typedefs_params(auto ps, auto pfx, auto cb_map, auto idx, auto lines_rev, auto exports) {
  if (al_is_null(ps)) {
    return al_list(cb_map, idx, lines_rev);
  } else {
    const auto ty = al_tail(al_head(ps));
    if (al_truthy(xa_ffi_c_fn_ty_p(ty))) {
      const auto cps = xa_ffi_c_fn_params(ty);
      const auto crty = xa_ffi_c_fn_ret(ty);
      const auto key = xa_ffi_sig_type_key(cps, crty);
      if (al_has(cb_map, key)) {
        return xa_ffi_collect_cb_typedefs_params(al_tail(ps), pfx, cb_map, idx, lines_rev, exports);
      } else {
        const auto td = xa_ffi_next_cb_typedef(pfx, idx, exports);
        const auto td_name = al_head(td);
        const auto cb_map1 = al_put(cb_map, key, td_name);
        const auto ret_c = xa_ffi_type_to_c99(crty);
        const auto ps_c = xa_ffi_c99_params_loop_cb(cps, int64_t{0}, AlMap{}, cb_map1, "");
        const auto sep = [&]() -> AlVal {
          if ((al_len(ret_c) > int64_t{0}) &&
            (al_at(ret_c, al_fx_sub(al_len(ret_c), int64_t{1})) == int64_t{42})) {
            return "";
          } else {
            return " ";
          }
        }();
        const auto line = al_cat("typedef ", al_cat(ret_c, al_cat(sep, al_cat("(*", al_cat(td_name, al_cat(")(", al_cat(ps_c, ");\n")))))));
        return xa_ffi_collect_cb_typedefs_params(
          al_tail(ps),
          pfx,
          cb_map1,
          al_tail(td),
          al_cons(line, lines_rev),
          exports
        );
      }
    } else {
      return xa_ffi_collect_cb_typedefs_params(al_tail(ps), pfx, cb_map, idx, lines_rev, exports);
    }
  }
}

/// Collect structurally deduplicated C99 callback `typedef`s across a list of `extern-c` or `export-c` declarations.
[[nodiscard]] AlVal xa_ffi_collect_cb_typedefs_decls(auto decls, auto pfx, auto cb_map, auto idx, auto lines_rev, auto exports) {
  if (al_is_null(decls)) {
    return al_list(cb_map, idx, lines_rev);
  } else {
    const auto d = al_head(decls);
    const auto ps = al_nth(int64_t{3}, d);
    const auto res = xa_ffi_collect_cb_typedefs_params(ps, pfx, cb_map, idx, lines_rev, exports);
    return xa_ffi_collect_cb_typedefs_decls(
      al_tail(decls),
      pfx,
      al_nth(int64_t{0}, res),
      al_nth(int64_t{1}, res),
      al_nth(int64_t{2}, res),
      exports
    );
  }
}

/// Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for callback typedefs and
/// annotating non-zero `:on-error` sentinels with `<pfx>alien_last_error()`.
[[nodiscard]] AlVal xa_ffi_emit_exports_loop_cb_pfx(auto exps, auto cb_map, auto pfx, auto acc) {
  if (al_is_null(exps)) {
    return acc;
  } else {
    const auto d = al_head(exps);
    const auto csym = xa_ffi_exp_c_sym(d);
    const auto ps = xa_ffi_exp_params(d);
    const auto rty = xa_ffi_exp_ret(d);
    const auto on_err = xa_ffi_exp_on_error(d);
    const auto ret_c = xa_ffi_type_to_c99(rty);
    const auto ps_c = xa_ffi_c99_params_loop_cb(ps, int64_t{0}, AlMap{}, cb_map, "");
    const auto note = al_if(al_equal(on_err, int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" /* returns ", al_cat(al_str(on_err), al_cat(" on runtime/lifecycle error; inspect ", al_cat(pfx, "alien_last_error() */")))); });
    const auto line = al_cat(xa_ffi_c99_decl(ret_c, csym), al_cat("(", al_cat(ps_c, al_cat(");", al_cat(note, "\n")))));
    return xa_ffi_emit_exports_loop_cb_pfx(al_tail(exps), cb_map, pfx, al_cat(acc, line));
  }
}

/// Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for any callback typedefs.
[[nodiscard]] AlVal xa_ffi_emit_exports_loop_cb(auto exps, auto cb_map, auto acc) {
  return xa_ffi_emit_exports_loop_cb_pfx(exps, cb_map, "", acc);
}

/// Format all `(export-c ...)` entries into C99 function prototype lines.
[[nodiscard]] AlVal xa_ffi_emit_exports_loop(auto exps, auto acc) {
  return xa_ffi_emit_exports_loop_cb(exps, nullptr, acc);
}

/// Concatenate a list of strings in order into a single string.
[[nodiscard]] AlVal xa_ffi_join_strs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_ffi_join_strs(al_tail(xs), al_cat(acc, al_head(xs)));
  }
}

/// Record public C export names and reject names that cannot be spelled unchanged in a portable header.
[[nodiscard]] AlVal xa_ffi_header_export_names(auto exports, auto seen) {
  if (al_is_null(exports)) {
    return seen;
  } else {
    const auto nm = xa_ffi_exp_c_sym(al_head(exports));
    if (al_truthy(xa_ffi_c_header_reserved_p(nm))) {
      throw std::runtime_error(al_str(al_cat("FFI error: cannot emit header for reserved C/C++ export name: ", nm)));
    } else {
      return xa_ffi_header_export_names(al_tail(exports), al_put(seen, nm, true));
    }
  }
}

/// Hex-encode ASCII prefix bytes so case-distinct prefixes (e.g. `db_` vs `DB_`) get collision-free header guards.
// local
[[nodiscard]] AlVal xa_ffi_hex_nibble(auto n) {
  return al_sub("0123456789ABCDEF", n, al_fx_add(n, int64_t{1}));
}

/// Tail-recursively hex-encode `s` from index `i` to `n`.
// local
[[nodiscard]] AlVal xa_ffi_hex_encode_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_ffi_join_strs(al_reverse(acc), "");
  } else {
    const auto b = al_at(s, i);
    const auto hi = xa_ffi_hex_nibble((al_shr(b, int64_t{4}) & int64_t{15}));
    const auto lo = xa_ffi_hex_nibble((b & int64_t{15}));
    return xa_ffi_hex_encode_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_cat(hi, lo), acc));
  }
}

/// Emit the shared versioned ExtBytesRegistry v1 typedef and constants wrapped in ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED.
// local
[[nodiscard]] AlVal xa_ffi_emit_eb_registry_block() {
  return xa_ffi_join_strs(
    al_list(
      "#ifndef ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED\n",
      "#define ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED 1\n",
      "#define EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
      "#define ALIEN_EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
      "#define EXT_BYTES_REGISTRY_ABI_V1 1U\n",
      "#define EXT_BYTES_UNMAP_NONE 0U\n",
      "#define EXT_BYTES_UNMAP_MUNMAP 1U\n",
      "#define EXT_BYTES_REVOKE_RETRYABLE 0U\n",
      "#define EXT_BYTES_REVOKE_QUARANTINE 1U\n",
      "#define EXT_BYTES_OK 0\n",
      "#define EXT_BYTES_ERR_INVAL (-1)\n",
      "#define EXT_BYTES_ERR_BUSY (-2)\n",
      "#define EXT_BYTES_ERR_NOMEM (-3)\n",
      "#define EXT_BYTES_ERR_VA_CAP (-4)\n",
      "#define EXT_BYTES_ERR_RANGE (-5)\n",
      "#define EXT_BYTES_ERR_ALIGN (-6)\n",
      "#define EXT_BYTES_ERR_OVERLAP (-7)\n",
      "#define EXT_BYTES_ERR_OWNER_EXHAUSTED (-8)\n",
      "#define EXT_BYTES_ERR_GEN_EXHAUSTED (-9)\n",
      "#define EXT_BYTES_ERR_ACTIVE_FRAME (-10)\n",
      "#define EXT_BYTES_ERR_PINNED (-11)\n",
      "#define EXT_BYTES_ERR_INVALID_SLOT (-12)\n",
      "#define EXT_BYTES_ERR_UNMAP_FAILED (-13)\n",
      "#define EXT_BYTES_ERR_TABLE_FULL (-14)\n",
      "typedef struct ExtBytesRegistry {\n",
      "    uint64_t magic;\n",
      "    uint32_t abi_version;\n",
      "    uint32_t reg_size;\n",
      "    uint64_t va_lock;\n",
      "    uint64_t next_owner_id;\n",
      "    uint64_t next_gen;\n",
      "    uint64_t va_cap;\n",
      "    uint64_t va_reserved;\n",
      "    uint64_t r_ptr;\n",
      "    uint64_t r_len;\n",
      "    uint64_t r_cap;\n",
      "    uint64_t next_res_id;\n",
      "    uint64_t f_ptr;\n",
      "    uint64_t f_len;\n",
      "    uint64_t f_cap;\n",
      "    uint64_t reserved0;\n",
      "    uint64_t reserved1;\n",
      "} ExtBytesRegistry;\n",
      "#endif /* ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED */\n\n"
    ),
    ""
  );
}

/// Target-aware C99/C++-compatible header emitter with explicit ext-bytes lifecycle toggle `has-eb`.
[[nodiscard]] AlVal xa_ffi_emit_header_for_tgt_opts(auto exports, auto externs, auto lib_pfx, [[maybe_unused]] auto tgt_desc, auto has_eb) {
  const auto pfx = al_if(al_is_null(lib_pfx), [&]() { return ""; }, [&]() { return lib_pfx; });
  if (al_is_null(xa_ffi_lib_prefix_valid_p(pfx))) {
    throw std::runtime_error(al_str(al_cat("FFI error: invalid --lib-prefix identifier: ", al_str(pfx))));
  } else {
    const auto guard = al_if((al_len(pfx) > int64_t{0}), [&]() { return al_cat("ALIEN_FFI_HDR_", al_cat(xa_ffi_hex_encode_loop(pfx, int64_t{0}, al_len(pfx), nullptr), "_H")); }, [&]() { return "ALIEN_FFI_EXPORTS_H"; });
    const auto export_names = xa_ffi_header_export_names(exports, AlMap{});
    const auto cb_r1 = xa_ffi_collect_cb_typedefs_decls(
      externs,
      pfx,
      AlMap{},
      int64_t{0},
      nullptr,
      export_names
    );
    const auto cb_r2 = xa_ffi_collect_cb_typedefs_decls(
      exports,
      pfx,
      al_nth(int64_t{0}, cb_r1),
      al_nth(int64_t{1}, cb_r1),
      al_nth(int64_t{2}, cb_r1),
      export_names
    );
    const auto cb_map = al_nth(int64_t{0}, cb_r2);
    const auto cb_lines = al_reverse(al_nth(int64_t{2}, cb_r2));
    const auto cb_sec = al_if(al_is_null(cb_lines), [&]() { return ""; }, [&]() { return al_cat("/* Callback function-pointer typedefs */\n", al_cat(xa_ffi_join_strs(cb_lines, ""), "\n")); });
    const auto hdr = xa_ffi_join_strs(
      al_list(
        "/* Auto-generated by Alien (--emit-header). Do not edit by hand.\n",
        " *\n",
        " * Safety and ABI Contract (v1):\n",
        " * - c-str is param-only in v1 (disallowed as return values).\n",
        " * - ",
        pfx,
        "alien_last_error() returns a thread-local NUL-terminated UTF-8\n",
        " *   error string (or NULL) valid until the next Alien call or thread\n",
        " *   detach on the same thread.\n",
        " * - Throwing C++ exceptions, calling longjmp(), or POSIX thread\n",
        " *   cancellation across active Alien frames is Undefined Behavior.\n",
        " * - The host must quiesce all concurrent calls into this library and\n",
        " *   detach or join all worker threads before calling\n",
        " *   ",
        pfx,
        "alien_lib_shutdown() or dlclose().\n",
        " */\n#ifndef ",
        guard,
        "\n#define ",
        guard,
        "\n\n"
      ),
      ""
    );
    const auto incs = al_cat("#include <stdint.h>\n#include <stddef.h>\n#include <stdbool.h>\n\n", "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n");
    const auto eb_reg = al_if(al_truthy(has_eb), [&]() { return xa_ffi_emit_eb_registry_block(); }, [&]() { return ""; });
    const auto eb_life = [&]() -> AlVal {
      if (al_truthy(has_eb)) {
        return xa_ffi_join_strs(
          al_list(
            "/* Runtime Request R2 ext-bytes host mapping lifecycle exports */\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_registry_init(ExtBytesRegistry *reg, size_t reg_size, uint32_t abi_version);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_bind_registry(ExtBytesRegistry *reg);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_disable_host_reg(void);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_set_va_cap(uint64_t cap_bytes);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_va_reserve(uint64_t byte_len, uint64_t *out_res_id);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_va_release(uint64_t res_id);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_va_quarantine_raw(uint64_t res_id, uint64_t foot_lo, uint64_t foot_hi);\n",
            "int64_t ",
            pfx,
            "alien_ext_bytes_register(const void *base, size_t len, uint64_t owner_tag, uint32_t unmap_mode, uint64_t res_id);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_pin(int64_t slot_tok);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_unpin(int64_t slot_tok);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_revoke(int64_t slot_tok);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_force_revoke_tag(uint64_t owner_tag, uint32_t flags);\n",
            "int32_t ",
            pfx,
            "alien_ext_bytes_force_revoke_thread(uint32_t flags);\n\n"
          ),
          ""
        );
      } else {
        return "\n";
      }
    }();
    const auto life = xa_ffi_join_strs(
      al_list(
        "/* Alien library lifecycle and error-reporting exports */\n",
        "uint32_t ",
        pfx,
        "alien_abi_version(void);\n",
        "int32_t ",
        pfx,
        "alien_lib_init(void);\n",
        "int32_t ",
        pfx,
        "alien_lib_thread_detach(void);\n",
        "int32_t ",
        pfx,
        "alien_lib_shutdown(void);\n",
        "const char *",
        pfx,
        "alien_last_error(void);\n",
        eb_life
      ),
      ""
    );
    const auto body = al_if(al_is_null(exports), [&]() { return ""; }, [&]() { return al_cat("/* User-exported Alien functions (export-c) */\n", al_cat(xa_ffi_emit_exports_loop_cb_pfx(exports, cb_map, pfx, ""), "\n")); });
    const auto ftr = al_cat("#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", al_cat(guard, " */\n"));
    return xa_ffi_join_strs(al_list(hdr, incs, eb_reg, cb_sec, life, body, ftr), "");
  }
}

/// Target-aware C99/C++-compatible header emitter: omits the 13 POSIX R2 host-mapping exports on Win64 and Wasm32.
[[nodiscard]] AlVal xa_ffi_emit_header_for_tgt(auto exports, auto externs, auto lib_pfx, auto tgt_desc) {
  return xa_ffi_emit_header_for_tgt_opts(
    exports,
    externs,
    lib_pfx,
    tgt_desc,
    xa_ffi_tgt_has_eb_host_p(tgt_desc)
  );
}

/// Emit a deterministic, C99/C++-compatible header with deduplicated callback typedefs, lifecycle exports, and user exports.
[[nodiscard]] AlVal xa_ffi_emit_header_ext(auto exports, auto externs, auto lib_pfx) {
  return xa_ffi_emit_header_for_tgt(exports, externs, lib_pfx, nullptr);
}

/// Emit a deterministic, C99/C++-compatible header declaring the 5 lifecycle exports and every `(export-c ...)` entry.
[[nodiscard]] AlVal xa_ffi_emit_header(auto exports, auto lib_pfx) {
  return xa_ffi_emit_header_ext(exports, nullptr, lib_pfx);
}

/// Report whether an FFI type AST represents a structured `(c-fn ...)` callback type.
[[nodiscard]] AlVal xa_ffi_c_fn_ty_p(auto fty) {
  return (al_is_pair(fty) && al_equal(al_head(fty), al_sym("c-fn")));
}

/// Extract the FFI type from a parameter entry of the form `(name . ty)`, `(name ty)`, or bare `ty`.
[[nodiscard]] AlVal xa_ffi_param_ty_of(auto p) {
  if (al_truthy(xa_ffi_c_fn_ty_p(p))) {
    return p;
  } else if (al_is_str(p)) {
    return p;
  } else if (al_is_pair(p)) {
    const auto d = al_tail(p);
    const auto ty = al_if((al_is_pair(d) && al_is_null(al_tail(d)) && al_is_null(xa_ffi_c_fn_ty_p(d))), [&]() { return al_head(d); }, [&]() { return d; });
    if (al_is_sym(ty)) {
      return al_str(ty);
    } else {
      return ty;
    }
  } else {
    return al_str(p);
  }
}

/// Return the natural C ABI scalar byte size for an FFI boundary type (`bool`=1, `i32`/`u32`/`f32`=4, 64-bit/ptr/`c-fn`=8).
[[nodiscard]] AlVal xa_ffi_type_size(auto ty) {
  if (al_truthy(xa_ffi_c_fn_ty_p(ty))) {
    return int64_t{8};
  } else if (al_equal(ty, "bool")) {
    return int64_t{1};
  } else if (al_equal(ty, "i32") || al_equal(ty, "u32") || al_equal(ty, "f32")) {
    return int64_t{4};
  } else {
    return int64_t{8};
  }
}

/// Round non-negative byte offset `off` up to the next multiple of power-of-two `align`.
[[nodiscard]] AlVal xa_ffi_align_up(auto off, auto align) {
  if (align <= int64_t{1}) {
    return off;
  } else {
    const auto rem = (off & al_fx_sub(align, int64_t{1}));
    if (rem == int64_t{0}) {
      return off;
    } else {
      return al_fx_add(off, al_fx_sub(align, rem));
    }
  }
}

/// Classify Win64 x86-64 arguments: single positional slot 0..3 in regs, 4..15 at `[rsp + 32 + (slot - 4)*8]` (`c-bytes` takes 2 slots).
[[nodiscard]] AlVal xa_ffi_classify_win64_at(auto ps, auto idx, auto pos, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto ty = xa_ffi_param_ty_of(al_head(ps));
    const auto sz = xa_ffi_type_size(ty);
    if (al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")) {
      const auto p_cls = ((pos < int64_t{4}) ? "gpr" : "stack");
      const auto p_slot = al_if((pos < int64_t{4}), [&]() { return pos; }, [&]() { return al_fx_add(int64_t{32}, al_fx_mul(al_fx_sub(pos, int64_t{4}), int64_t{8})); });
      const auto p1 = al_fx_add(pos, int64_t{1});
      const auto l_cls = ((p1 < int64_t{4}) ? "gpr" : "stack");
      const auto l_slot = al_if((p1 < int64_t{4}), [&]() { return p1; }, [&]() { return al_fx_add(int64_t{32}, al_fx_mul(al_fx_sub(p1, int64_t{4}), int64_t{8})); });
      return xa_ffi_classify_win64_at(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(pos, int64_t{2}),
        al_cons(al_list(idx, "cbytes", al_cons(p_cls, p_slot), al_cons(l_cls, l_slot)), acc)
      );
    } else {
      const auto cls = [&]() -> AlVal {
        if (pos < int64_t{4}) {
          if (al_truthy(xa_ffi_type_is_fpr_p(ty))) {
            return "fpr";
          } else {
            return "gpr";
          }
        } else {
          return "stack";
        }
      }();
      const auto slot = al_if((pos < int64_t{4}), [&]() { return pos; }, [&]() { return al_fx_add(int64_t{32}, al_fx_mul(al_fx_sub(pos, int64_t{4}), int64_t{8})); });
      return xa_ffi_classify_win64_at(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(pos, int64_t{1}),
        al_cons(al_list(idx, cls, slot, sz), acc)
      );
    }
  }
}

/// Wrapper for Win64 argument classification starting at positional slot `idx`.
[[nodiscard]] AlVal xa_ffi_classify_win64_loop(auto ps, auto idx, auto acc) {
  return xa_ffi_classify_win64_at(ps, idx, idx, acc);
}

/// Classify independent-counter 8-byte-stack ABI arguments (SysV x86-64 with max-gpr=6; Linux AAPCS64 with max-gpr=8).
[[nodiscard]] AlVal xa_ffi_classify_indep8_loop(auto ps, auto idx, auto gpr, auto fpr, auto stk_off, auto max_gpr, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto ty = xa_ffi_param_ty_of(al_head(ps));
    const auto sz = xa_ffi_type_size(ty);
    const auto is_fpr = xa_ffi_type_is_fpr_p(ty);
    if (al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")) {
      const auto p_cls = ((gpr < max_gpr) ? "gpr" : "stack");
      const auto p_slot = al_if((gpr < max_gpr), [&]() { return gpr; }, [&]() { return stk_off; });
      const auto g1 = al_if((gpr < max_gpr), [&]() { return al_fx_add(gpr, int64_t{1}); }, [&]() { return gpr; });
      const auto s1 = al_if((gpr < max_gpr), [&]() { return stk_off; }, [&]() { return al_fx_add(stk_off, int64_t{8}); });
      const auto l_cls = ((g1 < max_gpr) ? "gpr" : "stack");
      const auto l_slot = al_if((g1 < max_gpr), [&]() { return g1; }, [&]() { return s1; });
      const auto g2 = al_if((g1 < max_gpr), [&]() { return al_fx_add(g1, int64_t{1}); }, [&]() { return g1; });
      const auto s2 = al_if((g1 < max_gpr), [&]() { return s1; }, [&]() { return al_fx_add(s1, int64_t{8}); });
      return xa_ffi_classify_indep8_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        g2,
        fpr,
        s2,
        max_gpr,
        al_cons(al_list(idx, "cbytes", al_cons(p_cls, p_slot), al_cons(l_cls, l_slot)), acc)
      );
    } else if (al_truthy(is_fpr) && (fpr < int64_t{8})) {
      return xa_ffi_classify_indep8_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        gpr,
        al_fx_add(fpr, int64_t{1}),
        stk_off,
        max_gpr,
        al_cons(al_list(idx, "fpr", fpr, sz), acc)
      );
    } else if (al_is_null(is_fpr) && (gpr < max_gpr)) {
      return xa_ffi_classify_indep8_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(gpr, int64_t{1}),
        fpr,
        stk_off,
        max_gpr,
        al_cons(al_list(idx, "gpr", gpr, sz), acc)
      );
    } else {
      return xa_ffi_classify_indep8_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        gpr,
        fpr,
        al_fx_add(stk_off, int64_t{8}),
        max_gpr,
        al_cons(al_list(idx, "stack", stk_off, sz), acc)
      );
    }
  }
}

/// Classify Apple arm64 (AAPCS64-Darwin) arguments: packed naturally-aligned fixed stack args, 8-byte variadic stack slots.
[[nodiscard]] AlVal xa_ffi_classify_apple_a64_loop(auto ps, auto idx, auto gpr, auto fpr, auto stk_off, auto nfixed, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto ty = xa_ffi_param_ty_of(al_head(ps));
    const auto sz = xa_ffi_type_size(ty);
    const auto is_fpr = xa_ffi_type_is_fpr_p(ty);
    const auto is_var = ((nfixed > int64_t{0}) && (idx >= nfixed));
    if (al_equal(ty, "c-bytes") || al_equal(ty, "c-mut-bytes")) {
      const auto p_cls = ((gpr < int64_t{8}) ? "gpr" : "stack");
      const auto p_off = al_if((gpr < int64_t{8}), [&]() { return gpr; }, [&]() { return xa_ffi_align_up(stk_off, int64_t{8}); });
      const auto g1 = al_if((gpr < int64_t{8}), [&]() { return al_fx_add(gpr, int64_t{1}); }, [&]() { return gpr; });
      const auto s1 = al_if((gpr < int64_t{8}), [&]() { return stk_off; }, [&]() { return al_fx_add(p_off, int64_t{8}); });
      const auto l_cls = ((g1 < int64_t{8}) ? "gpr" : "stack");
      const auto l_off = al_if((g1 < int64_t{8}), [&]() { return g1; }, [&]() { return xa_ffi_align_up(s1, int64_t{8}); });
      const auto g2 = al_if((g1 < int64_t{8}), [&]() { return al_fx_add(g1, int64_t{1}); }, [&]() { return g1; });
      const auto s2 = al_if((g1 < int64_t{8}), [&]() { return s1; }, [&]() { return al_fx_add(l_off, int64_t{8}); });
      return xa_ffi_classify_apple_a64_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        g2,
        fpr,
        s2,
        nfixed,
        al_cons(al_list(idx, "cbytes", al_cons(p_cls, p_off), al_cons(l_cls, l_off)), acc)
      );
    } else if (al_truthy(is_var)) {
      const auto off = xa_ffi_align_up(stk_off, int64_t{8});
      return xa_ffi_classify_apple_a64_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        gpr,
        fpr,
        al_fx_add(off, int64_t{8}),
        nfixed,
        al_cons(al_list(idx, "stack", off, int64_t{8}), acc)
      );
    } else if (al_truthy(is_fpr) && (fpr < int64_t{8})) {
      return xa_ffi_classify_apple_a64_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        gpr,
        al_fx_add(fpr, int64_t{1}),
        stk_off,
        nfixed,
        al_cons(al_list(idx, "fpr", fpr, sz), acc)
      );
    } else if (al_is_null(is_fpr) && (gpr < int64_t{8})) {
      return xa_ffi_classify_apple_a64_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        al_fx_add(gpr, int64_t{1}),
        fpr,
        stk_off,
        nfixed,
        al_cons(al_list(idx, "gpr", gpr, sz), acc)
      );
    } else {
      const auto off = xa_ffi_align_up(stk_off, sz);
      return xa_ffi_classify_apple_a64_loop(
        al_tail(ps),
        al_fx_add(idx, int64_t{1}),
        gpr,
        fpr,
        al_fx_add(off, sz),
        nfixed,
        al_cons(al_list(idx, "stack", off, sz), acc)
      );
    }
  }
}

/// Classify FFI parameter list into `(list param-index class slot size)` entries for target descriptor `td` and `nfixed`.
[[nodiscard]] AlVal xa_ffi_classify_args(auto params, auto td, auto nfixed) {
  const auto nf = al_if((al_is_int(nfixed) && (nfixed > int64_t{0})), [&]() { return nfixed; }, [&]() { return int64_t{0}; });
  if (al_truthy(xa_tgt_win64_abi_p(td))) {
    return xa_ffi_classify_win64_loop(params, int64_t{0}, nullptr);
  } else if (al_truthy(xa_tgt_x64_p(td))) {
    return xa_ffi_classify_indep8_loop(
      params,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      nullptr
    );
  } else if (al_truthy(xa_tgt_a64_p(td)) && al_truthy(xa_tgt_apple_p(td))) {
    return xa_ffi_classify_apple_a64_loop(
      params,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      nf,
      nullptr
    );
  } else {
    return xa_ffi_classify_indep8_loop(
      params,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{8},
      nullptr
    );
  }
}

/// Clang's modulemap lexer retains escapes in header names; reject ambiguous path bytes rather than changing the lookup path.
[[nodiscard]] AlVal xa_ffi_modulemap_path_safe_p(auto path, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto c = al_at(path, i);
    return al_and(
      (c >= int64_t{32}),
      [&]() -> AlVal {
        return al_and(
          (!(c == int64_t{127})),
          [&]() -> AlVal {
            return al_and(
              (!(c == int64_t{34})),
              [&]() -> AlVal {
                return al_and(
                  (!(c == int64_t{92})),
                  [&]() -> AlVal {
                    return xa_ffi_modulemap_path_safe_p(path, al_fx_add(i, int64_t{1}), n);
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

/// Return true when `mod-name` is a valid C identifier and not a reserved Clang/Swift modulemap directive keyword.
[[nodiscard]] AlVal xa_ffi_modulemap_name_valid_p(auto mod_name) {
  return al_and(
    xa_ffi_c_ident_p(mod_name),
    [&]() -> AlVal {
      return (!(al_truthy(xa_ffi_str_in_p(
        mod_name,
        al_list(
          "module",
          "explicit",
          "framework",
          "extern",
          "export",
          "export_as",
          "use",
          "requires",
          "header",
          "umbrella",
          "textual",
          "private",
          "exclude",
          "link",
          "config_macros",
          "conflict"
        )
      ))));
    }
  );
}

/// Emit a validated Clang/Swift `module.modulemap` referencing `hdr-file` for module `mod-name`.
[[nodiscard]] AlVal xa_ffi_emit_modulemap(auto mod_name, auto hdr_file) {
  if (!al_truthy(xa_ffi_modulemap_name_valid_p(mod_name))) {
    throw std::runtime_error(al_str(al_cat("FFI error: invalid modulemap module name: ", al_str(mod_name))));
  } else if (al_is_null(al_is_str(hdr_file)) || (al_len(hdr_file) == int64_t{0})) {
    throw std::runtime_error(al_str("FFI error: modulemap header path must be a non-empty string"));
  } else if (!(al_truthy(xa_ffi_modulemap_path_safe_p(hdr_file, int64_t{0}, al_len(hdr_file))))) {
    throw std::runtime_error(al_str("FFI error: modulemap header path cannot contain quotes, backslashes, or control bytes"));
  } else {
    return al_cat("module ", al_cat(mod_name, al_cat(" {\n  header \"", al_cat(hdr_file, "\"\n  export *\n}\n"))));
  }
}

/// Collect static `ffi-callback` descriptors `(list cb-label alien-fn-name ((name ty) ...) ret-ty)` recorded in `cmod`.
[[nodiscard]] AlVal xa_ffi_collect_callbacks(auto cmod) {
  return xa_ffi_cb_descs_frozen(al_head(xa_ffi_collect_callbacks_full(cmod)), nullptr);
}

/// Map a whitelisted read-only string runtime builtin to its `no-tc` borrowed-descriptor-aware helper, or nil.
[[nodiscard]] AlVal xa_ffi_cstr_rt_map(auto nm) {
  if (al_equal(nm, "rt_b_string_find")) {
    return "rt_lib_cstr_find";
  } else if (al_equal(nm, "rt_b_bytes_find_byte")) {
    return "rt_lib_cstr_find_byte";
  } else if (al_equal(nm, "rt_b_bytes_find_byte_in")) {
    return "rt_lib_cstr_find_byte_in";
  } else if (al_equal(nm, "rt_b_string_eq_at")) {
    return "rt_lib_cstr_eq_at";
  } else if (al_equal(nm, "rt_b_bytes_skip_ws")) {
    return "rt_lib_cstr_skip_ws";
  } else if (al_equal(nm, "rt_b_bytes_find_json_special")) {
    return "rt_lib_cstr_find_json_special";
  } else if (al_equal(nm, "rt_b_bytes_find_html_special")) {
    return "rt_lib_cstr_find_html_special";
  } else {
    return nullptr;
  }
}

/// Report whether a whitelisted `rt_b_*` string builtin always returns a tagged fixnum (not a boolean).
[[nodiscard]] AlVal xa_ffi_cstr_rt_fix_p(auto nm) {
  return xa_be_x64_leaf_in_p(
    nm,
    sexp(
      "rt_b_string_find",
      "rt_b_bytes_find_byte",
      "rt_b_bytes_find_byte_in",
      "rt_b_bytes_skip_ws",
      "rt_b_bytes_find_json_special",
      "rt_b_bytes_find_html_special"
    )
  );
}

/// Report whether runtime routine `nm` is a cold trap or arithmetic overflow fallback safe to convert into leaf bailout.
[[nodiscard]] AlVal xa_ffi_cstr_rt_bail_p(auto nm) {
  return al_and(
    al_is_str(nm),
    [&]() -> AlVal {
      return al_or(
        ((al_len(nm) >= int64_t{7}) && al_string_eq_at(nm, int64_t{0}, "rt_err_")),
        [&]() -> AlVal {
          return al_or(
            ((al_len(nm) >= int64_t{11}) && al_string_eq_at(nm, int64_t{0}, "rt_w1d_err_")),
            [&]() -> AlVal {
              return xa_be_x64_leaf_in_p(
                nm,
                sexp(
                  "rt_prim_oob",
                  "rt_prim_oob_val",
                  "rt_div_zero",
                  "rt_b_error",
                  "rt_sb_stack_err",
                  "rt_b_char_code_at",
                  "rt_b_string_length",
                  "rt_add2",
                  "rt_sub2",
                  "rt_mul2",
                  "rt_div2",
                  "rt_mod2",
                  "rt_b_lt",
                  "rt_b_le",
                  "rt_b_gt",
                  "rt_b_ge",
                  "rt_b_num_eq"
                )
              );
            }
          );
        }
      );
    }
  );
}

/// Report whether an AIR-L fact list carries `(kind string)`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_facts_str_p(auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_str(al_head(al_head(facts))), "kind") &&
    al_is_pair(al_tail(al_head(facts))) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(facts))), "string")) {
    return true;
  } else {
    return xa_ffi_cstr_facts_str_p(al_tail(facts));
  }
}

/// Extract SSA variable name from operand `o`, or nil.
// local
[[nodiscard]] AlVal xa_ffi_cstr_op_var(auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
    return al_nth(int64_t{1}, o);
  } else {
    return nullptr;
  }
}

/// Extract integer immediate value from operand `o`, or nil.
// local
[[nodiscard]] AlVal xa_ffi_cstr_op_immi(auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-i")) && al_is_int(al_nth(int64_t{1}, o))) {
    return al_nth(int64_t{1}, o);
  } else {
    return nullptr;
  }
}

/// Extract symbol string from an `imm-sym` operand, or nil.
// local
[[nodiscard]] AlVal xa_ffi_cstr_op_sym(auto o) {
  if (al_is_pair(o) && al_eq(al_head(o), al_sym("imm-sym"))) {
    return al_str(al_nth(int64_t{1}, o));
  } else {
    return nullptr;
  }
}

/// Report whether an AIR-L opcode is an allowed pure scalar instruction for `c-str` leaf closures.
// local
[[nodiscard]] AlVal xa_ffi_cstr_air_op_ok_p(auto op) {
  return al_or(
    xa_be_x64_leaf_air_op_ok_p(op),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_p(op, sexp("l.add.ovf", "l.sub.ovf", "l.mul.ovf"));
    }
  );
}

/// Classify a string `l.load` / `l.loadx` instruction: returns `(cons kind base-op)` or nil if disallowed.
// local
[[nodiscard]] AlVal xa_ffi_cstr_load_check(auto op, auto args) {
  const auto has_ty = (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")));
  const auto mty = al_if(al_truthy(has_ty), [&]() { return al_str(xa_air_v_op_arg1(al_head(args))); }, [&]() { return ""; });
  const auto rem = al_if(al_truthy(has_ty), [&]() { return al_tail(args); }, [&]() { return args; });
  const auto nrem = xa_list_len(rem);
  if ((al_equal(op, "l.load") || al_equal(op, "l.load.zext")) && (nrem == int64_t{2})) {
    const auto b = al_nth(int64_t{0}, rem);
    const auto d = xa_ffi_cstr_op_immi(al_nth(int64_t{1}, rem));
    if (al_equal(op, "l.load") &&
      al_equal(mty, "i64") &&
      al_equal(d, int64_t{6}) &&
      (!al_is_null(xa_ffi_cstr_op_var(b)))) {
      return al_cons(al_sym("len"), b);
    } else if (al_equal(mty, "i8") &&
      al_is_int(d) &&
      (d >= int64_t{14}) &&
      (!al_is_null(xa_ffi_cstr_op_var(b)))) {
      return al_cons(al_sym("byte"), b);
    } else {
      return nullptr;
    }
  } else if ((al_equal(op, "l.loadx") || al_equal(op, "l.loadx.zext")) && (nrem == int64_t{4})) {
    const auto b = al_nth(int64_t{0}, rem);
    const auto sc = xa_ffi_cstr_op_immi(al_nth(int64_t{2}, rem));
    const auto d = xa_ffi_cstr_op_immi(al_nth(int64_t{3}, rem));
    if (al_equal(mty, "i8") &&
      al_equal(sc, int64_t{1}) &&
      al_is_int(d) &&
      (d >= int64_t{14}) &&
      (!al_is_null(xa_ffi_cstr_op_var(b)))) {
      return al_cons(al_sym("bytex"), b);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Record fixnum, string, and borrowed-propagation rules for one pure instruction onto `st`.
/// `st` is `(defs fix-rules str-rules bs-rules lit-p load-bases ucalls has-bail)`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_add_inst_rules(auto op, auto args, auto facts, auto d0, auto fn_lbl_map, auto idx, auto st) {
  const auto defs = al_nth(int64_t{0}, st);
  const auto fr = al_nth(int64_t{1}, st);
  const auto sr = al_nth(int64_t{2}, st);
  const auto br = al_nth(int64_t{3}, st);
  const auto lit = al_nth(int64_t{4}, st);
  const auto lbs = al_nth(int64_t{5}, st);
  const auto ucs = al_nth(int64_t{6}, st);
  const auto hb = al_nth(int64_t{7}, st);
  const auto a0 = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  if (al_equal(op, "h.const")) {
    if (al_is_pair(a0) &&
      (al_eq(al_head(a0), al_sym("imm-i")) ||
        al_eq(al_head(a0), al_sym("imm-nil")) ||
        al_eq(al_head(a0), al_sym("imm-t")))) {
      return al_list(defs, xa_be_x64_leaf_inst_rule(op, args, d0, fr), sr, br, lit, lbs, ucs, hb);
    } else if (al_is_pair(a0) &&
      al_eq(al_head(a0), al_sym("imm-data")) &&
      al_truthy(xa_ffi_cstr_facts_str_p(facts)) &&
      (!al_is_null(d0))) {
      return al_list(defs, fr, al_cons(al_cons(d0, nullptr), sr), br, true, lbs, ucs, hb);
    } else {
      return al_sym("fail");
    }
  } else if (al_truthy(xa_ffi_cstr_air_op_ok_p(op))) {
    const auto fr1 = xa_be_x64_leaf_inst_rule(op, args, d0, fr);
    const auto sr1 = [&]() -> AlVal {
      if (al_is_null(d0)) {
        return sr;
      } else if (al_equal(op, "h.refine") && al_is_pair(a0)) {
        return al_cons(al_cons(d0, al_list(a0)), sr);
      } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3})) {
        return al_cons(al_cons(d0, al_tail(args)), sr);
      } else {
        return sr;
      }
    }();
    const auto br1 = [&]() -> AlVal {
      if (al_is_null(d0)) {
        return br;
      } else if (al_equal(op, "h.refine") && al_is_pair(a0)) {
        return al_cons(al_cons(d0, al_list(a0)), br);
      } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3})) {
        return al_cons(al_cons(d0, al_tail(args)), br);
      } else {
        return br;
      }
    }();
    return al_list(defs, fr1, sr1, br1, lit, lbs, ucs, hb);
  } else if (al_equal(op, "l.load") ||
    al_equal(op, "l.load.zext") ||
    al_equal(op, "l.loadx") ||
    al_equal(op, "l.loadx.zext")) {
    const auto lc = xa_ffi_cstr_load_check(op, args);
    if (al_is_null(lc)) {
      return al_sym("fail");
    } else {
      return al_list(defs, fr, sr, br, lit, al_cons(al_tail(lc), lbs), ucs, hb);
    }
  } else if (al_equal(op, "call.rt")) {
    const auto rt = xa_ffi_cstr_op_sym(a0);
    if (al_is_null(rt)) {
      return al_sym("fail");
    } else if (!al_is_null(xa_ffi_cstr_rt_map(rt))) {
      const auto fr1 = al_if(((!al_is_null(d0)) && al_truthy(xa_ffi_cstr_rt_fix_p(rt))), [&]() { return al_cons(al_cons(d0, nullptr), fr); }, [&]() { return fr; });
      return al_list(defs, fr1, sr, br, lit, lbs, ucs, hb);
    } else if (al_truthy(xa_ffi_cstr_rt_bail_p(rt))) {
      return al_list(defs, fr, sr, br, lit, lbs, ucs, true);
    } else {
      return al_sym("fail");
    }
  } else if (al_equal(op, "call")) {
    const auto cnm = xa_ffi_cstr_op_sym(a0);
    const auto clbl = al_if(al_is_null(cnm), [&]() { return nullptr; }, [&]() { return xa_obj_resolve_fn_lbl(cnm, fn_lbl_map); });
    const auto hit = al_if(al_is_null(clbl), [&]() { return nullptr; }, [&]() { return al_get(idx, clbl); });
    const auto cargs = al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; });
    if (al_is_null(hit) || (!(xa_list_len(cargs) == xa_list_len(xa_air_fn_params(al_head(hit)))))) {
      return al_sym("fail");
    } else {
      const auto fr1 = al_if(al_is_null(d0), [&]() { return fr; }, [&]() { return al_cons(al_cons(d0, al_list(al_list(al_sym("fn-ret"), clbl))), fr); });
      return al_list(
        defs,
        fr1,
        sr,
        br,
        lit,
        lbs,
        al_cons(al_list(clbl, cargs, d0, nullptr), ucs),
        hb
      );
    }
  } else {
    return al_sym("fail");
  }
}

/// Scan instructions `i..n-1` of one AIR-L block, returning updated block state or `'fail`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_scan_insts(auto insts, auto i, auto n, auto fn_lbl_map, auto idx, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto facts = xa_air_inst_facts(ins);
    const auto ndefs = xa_be_x64_leaf_add_defs(dsts, al_nth(int64_t{0}, st));
    if (al_eq(ndefs, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
      const auto st1 = al_list(
        ndefs,
        al_nth(int64_t{1}, st),
        al_nth(int64_t{2}, st),
        al_nth(int64_t{3}, st),
        al_nth(int64_t{4}, st),
        al_nth(int64_t{5}, st),
        al_nth(int64_t{6}, st),
        al_nth(int64_t{7}, st)
      );
      const auto st2 = xa_ffi_cstr_add_inst_rules(op, args, facts, d0, fn_lbl_map, idx, st1);
      if (al_eq(st2, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_ffi_cstr_scan_insts(insts, al_fx_add(i, int64_t{1}), n, fn_lbl_map, idx, st2);
      }
    }
  }
}

/// Scan all blocks of an AIR-L function into a summary record, omitting outgoing edges from unconditional bailout blocks.
/// `acc` is `(defs fr sr br lit lbs ucalls edges rets bpm pns bail-blks)`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_scan_blks(auto blks, auto b, auto nb, auto entry, auto fn_lbl_map, auto idx, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto bpm0 = al_nth(int64_t{9}, acc);
    const auto dup = ((b > int64_t{0}) && (al_has(bpm0, bname) || al_equal(bname, entry)));
    const auto bps = al_if((b == int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_air_blk_params(blk); });
    const auto bnames = xa_be_x64_leaf_names(bps, nullptr);
    const auto defs1 = xa_be_x64_leaf_add_defs(bps, al_nth(int64_t{0}, acc));
    const auto insts = xa_air_blk_insts(blk);
    const auto bst = [&]() -> AlVal {
      if (al_truthy(dup) || al_eq(defs1, al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_ffi_cstr_scan_insts(
          insts,
          int64_t{0},
          xa_air_v_ninsts(insts),
          fn_lbl_map,
          idx,
          al_list(
            defs1,
            al_nth(int64_t{1}, acc),
            al_nth(int64_t{2}, acc),
            al_nth(int64_t{3}, acc),
            al_nth(int64_t{4}, acc),
            nullptr,
            nullptr,
            nullptr
          )
        );
      }
    }();
    const auto tm = xa_air_blk_term(blk);
    const auto top = xa_air_term_op(tm);
    const auto targs = xa_air_term_args(tm);
    if (al_eq(bst, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      const auto hb = al_nth(int64_t{7}, bst);
      const auto is_trap = (al_equal(top, "trap") || al_equal(top, "unreachable"));
      const auto is_bail = al_or(hb, [&]() -> AlVal { return is_trap; });
      const auto bpm = al_if((b == int64_t{0}), [&]() { return bpm0; }, [&]() { return al_put(bpm0, bname, bnames); });
      const auto pns = xa_rev_prepend(bnames, al_nth(int64_t{10}, acc));
      const auto lbs = al_if(al_truthy(is_bail), [&]() { return al_nth(int64_t{5}, acc); }, [&]() { return xa_rev_prepend(al_nth(int64_t{5}, bst), al_nth(int64_t{5}, acc)); });
      const auto ucs = xa_rev_prepend(al_nth(int64_t{6}, bst), al_nth(int64_t{6}, acc));
      const auto bblks = al_if(al_truthy(is_bail), [&]() { return al_put(al_nth(int64_t{11}, acc), bname, true); }, [&]() { return al_nth(int64_t{11}, acc); });
      const auto edges = al_nth(int64_t{7}, acc);
      const auto rets = al_nth(int64_t{8}, acc);
      if ((b == int64_t{0}) && al_truthy(is_bail)) {
        return al_sym("fail");
      } else if (al_truthy(is_bail)) {
        return xa_ffi_cstr_scan_blks(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          entry,
          fn_lbl_map,
          idx,
          al_list(
            al_nth(int64_t{0}, bst),
            al_nth(int64_t{1}, bst),
            al_nth(int64_t{2}, bst),
            al_nth(int64_t{3}, bst),
            al_nth(int64_t{4}, bst),
            lbs,
            ucs,
            edges,
            rets,
            bpm,
            pns,
            bblks
          )
        );
      } else if (al_equal(top, "ret") && (xa_list_len(targs) == int64_t{1})) {
        return xa_ffi_cstr_scan_blks(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          entry,
          fn_lbl_map,
          idx,
          al_list(
            al_nth(int64_t{0}, bst),
            al_nth(int64_t{1}, bst),
            al_nth(int64_t{2}, bst),
            al_nth(int64_t{3}, bst),
            al_nth(int64_t{4}, bst),
            lbs,
            ucs,
            edges,
            al_cons(al_head(targs), rets),
            bpm,
            pns,
            bblks
          )
        );
      } else if (al_equal(top, "jump") &&
        (xa_list_len(targs) == int64_t{1}) &&
        al_truthy(xa_be_x64_leaf_bref_p(al_head(targs))) &&
        (!(al_equal(al_nth(int64_t{1}, al_head(targs)), entry)))) {
        return xa_ffi_cstr_scan_blks(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          entry,
          fn_lbl_map,
          idx,
          al_list(
            al_nth(int64_t{0}, bst),
            al_nth(int64_t{1}, bst),
            al_nth(int64_t{2}, bst),
            al_nth(int64_t{3}, bst),
            al_nth(int64_t{4}, bst),
            lbs,
            ucs,
            al_cons(al_cons(al_nth(int64_t{1}, al_head(targs)), al_nth(int64_t{2}, al_head(targs))), edges),
            rets,
            bpm,
            pns,
            bblks
          )
        );
      } else if (al_equal(top, "br") &&
        (xa_list_len(targs) == int64_t{3}) &&
        al_truthy(xa_be_x64_leaf_bref_p(al_nth(int64_t{1}, targs))) &&
        al_truthy(xa_be_x64_leaf_bref_p(al_nth(int64_t{2}, targs))) &&
        (!(al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, targs)), entry))) &&
        (!(al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, targs)), entry)))) {
        return xa_ffi_cstr_scan_blks(
          blks,
          al_fx_add(b, int64_t{1}),
          nb,
          entry,
          fn_lbl_map,
          idx,
          al_list(
            al_nth(int64_t{0}, bst),
            al_nth(int64_t{1}, bst),
            al_nth(int64_t{2}, bst),
            al_nth(int64_t{3}, bst),
            al_nth(int64_t{4}, bst),
            lbs,
            ucs,
            al_cons(al_cons(al_nth(int64_t{1}, al_nth(int64_t{1}, targs)), al_nth(int64_t{2}, al_nth(int64_t{1}, targs))), al_cons(al_cons(al_nth(int64_t{1}, al_nth(int64_t{2}, targs)), al_nth(int64_t{2}, al_nth(int64_t{2}, targs))), edges)),
            rets,
            bpm,
            pns,
            bblks
          )
        );
      } else if (al_equal(top, "tailcall.rt") && al_is_pair(targs)) {
        const auto rt = xa_ffi_cstr_op_sym(al_head(targs));
        if (al_is_null(rt)) {
          return al_sym("fail");
        } else if (!al_is_null(xa_ffi_cstr_rt_map(rt))) {
          const auto rets1 = al_if(al_truthy(xa_ffi_cstr_rt_fix_p(rt)), [&]() { return rets; }, [&]() { return al_cons(al_list(al_sym("non-fix")), rets); });
          return xa_ffi_cstr_scan_blks(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            entry,
            fn_lbl_map,
            idx,
            al_list(
              al_nth(int64_t{0}, bst),
              al_nth(int64_t{1}, bst),
              al_nth(int64_t{2}, bst),
              al_nth(int64_t{3}, bst),
              al_nth(int64_t{4}, bst),
              lbs,
              ucs,
              edges,
              rets1,
              bpm,
              pns,
              bblks
            )
          );
        } else if (al_truthy(xa_ffi_cstr_rt_bail_p(rt))) {
          if (b == int64_t{0}) {
            return al_sym("fail");
          } else {
            return xa_ffi_cstr_scan_blks(
              blks,
              al_fx_add(b, int64_t{1}),
              nb,
              entry,
              fn_lbl_map,
              idx,
              al_list(
                al_nth(int64_t{0}, bst),
                al_nth(int64_t{1}, bst),
                al_nth(int64_t{2}, bst),
                al_nth(int64_t{3}, bst),
                al_nth(int64_t{4}, bst),
                al_nth(int64_t{5}, acc),
                ucs,
                edges,
                rets,
                bpm,
                pns,
                al_put(al_nth(int64_t{11}, acc), bname, true)
              )
            );
          }
        } else {
          return al_sym("fail");
        }
      } else if (al_equal(top, "tailcall") && al_is_pair(targs)) {
        const auto cnm = xa_ffi_cstr_op_sym(al_head(targs));
        const auto clbl = al_if(al_is_null(cnm), [&]() { return nullptr; }, [&]() { return xa_obj_resolve_fn_lbl(cnm, fn_lbl_map); });
        const auto hit = al_if(al_is_null(clbl), [&]() { return nullptr; }, [&]() { return al_get(idx, clbl); });
        const auto cargs = al_tail(targs);
        if (al_is_null(hit) || (!(xa_list_len(cargs) == xa_list_len(xa_air_fn_params(al_head(hit)))))) {
          return al_sym("fail");
        } else {
          return xa_ffi_cstr_scan_blks(
            blks,
            al_fx_add(b, int64_t{1}),
            nb,
            entry,
            fn_lbl_map,
            idx,
            al_list(
              al_nth(int64_t{0}, bst),
              al_nth(int64_t{1}, bst),
              al_nth(int64_t{2}, bst),
              al_nth(int64_t{3}, bst),
              al_nth(int64_t{4}, bst),
              lbs,
              al_cons(al_list(clbl, cargs, nullptr, true), ucs),
              edges,
              al_cons(al_list(al_sym("fn-ret"), clbl), rets),
              bpm,
              pns,
              bblks
            )
          );
        }
      } else {
        return al_sym("fail");
      }
    }
  }
}

/// Seed parameter rules for boolean mask `mask` (`t` adds `(param-name)` to `rules`).
// local
[[nodiscard]] AlVal xa_ffi_cstr_mask_rules(auto fps, auto mask, auto rules) {
  if (al_is_null(fps) || al_is_null(mask)) {
    return rules;
  } else {
    return xa_ffi_cstr_mask_rules(
      al_tail(fps),
      al_tail(mask),
      al_if(al_truthy(al_head(mask)), [&]() { return al_cons(al_cons(xa_air_v_param_name(al_head(fps)), nullptr), rules); }, [&]() { return rules; })
    );
  }
}

/// Report whether any operand in `os` is a variable marked in map `m`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_any_in_p(auto os, auto m) {
  if (al_is_null(os)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto v = xa_ffi_cstr_op_var(al_head(os));
    return al_and((!al_is_null(v)), [&]() -> AlVal { return al_get(m, v); });
  }())) {
    return true;
  } else {
    return xa_ffi_cstr_any_in_p(al_tail(os), m);
  }
}

/// One least-fixpoint sweep for borrowed-string membership `bsm` (union across all incoming sources).
// local
[[nodiscard]] AlVal xa_ffi_cstr_bs_sweep(auto rules, auto bsm, auto changed) {
  if (al_is_null(rules)) {
    return al_cons(bsm, changed);
  } else {
    const auto r = al_head(rules);
    if ((!(al_truthy(al_get(bsm, al_head(r))))) &&
      (al_is_null(al_tail(r)) || al_truthy(xa_ffi_cstr_any_in_p(al_tail(r), bsm)))) {
      return xa_ffi_cstr_bs_sweep(al_tail(rules), al_put(bsm, al_head(r), true), true);
    } else {
      return xa_ffi_cstr_bs_sweep(al_tail(rules), bsm, changed);
    }
  }
}

/// Compute least fixpoint of `bsm` (every SSA name that may hold a borrowed `c-str` descriptor), or `'fail`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_bs_fix(auto rules, auto bsm, auto fuel) {
  const auto r = xa_ffi_cstr_bs_sweep(rules, bsm, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (fuel <= int64_t{0}) {
    return al_sym("fail");
  } else {
    return xa_ffi_cstr_bs_fix(rules, al_head(r), al_fx_sub(fuel, int64_t{1}));
  }
}

/// Check whether `(op a b)` is `(op v imm)` or `(op imm v)` with `v` in `m` and immediate equal to `k`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_bin_imm_p(auto args, auto m, auto k) {
  if (!(xa_list_len(args) == int64_t{2})) {
    return nullptr;
  } else {
    const auto v0 = xa_ffi_cstr_op_var(al_nth(int64_t{0}, args));
    const auto v1 = xa_ffi_cstr_op_var(al_nth(int64_t{1}, args));
    const auto i0 = xa_ffi_cstr_op_immi(al_nth(int64_t{0}, args));
    const auto i1 = xa_ffi_cstr_op_immi(al_nth(int64_t{1}, args));
    return al_or(
      al_and(
        (!al_is_null(v0)),
        [&]() -> AlVal {
          return al_and(al_get(m, v0), [&]() -> AlVal { return al_equal(i1, k); });
        }
      ),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(v1)),
          [&]() -> AlVal {
            return al_and(al_get(m, v1), [&]() -> AlVal { return al_equal(i0, k); });
          }
        );
      }
    );
  }
}

/// Collect `bs-bits` (`l.val.bits` of borrowed `c-str`) and `bs-sub` (`(l.sub bits 2)`) sets across non-bailout blocks.
// local
[[nodiscard]] AlVal xa_ffi_cstr_collect_bs_bits(auto insts, auto i, auto n, auto bsm, auto bb, auto bs) {
  if (i >= n) {
    return al_cons(bb, bs);
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
    if (al_equal(op, "l.val.bits") &&
      (!al_is_null(d0)) &&
      al_is_pair(args) &&
      al_truthy([&]() -> AlVal {
        const auto v = xa_ffi_cstr_op_var(al_head(args));
        return al_and((!al_is_null(v)), [&]() -> AlVal { return al_get(bsm, v); });
      }())) {
      return xa_ffi_cstr_collect_bs_bits(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bsm,
        al_put(bb, d0, true),
        bs
      );
    } else if (al_equal(op, "l.sub") &&
      (!al_is_null(d0)) &&
      (xa_list_len(args) == int64_t{2}) &&
      al_truthy([&]() -> AlVal {
        const auto v = xa_ffi_cstr_op_var(al_nth(int64_t{0}, args));
        return al_and((!al_is_null(v)), [&]() -> AlVal { return al_get(bb, v); });
      }()) &&
      al_equal(xa_ffi_cstr_op_immi(al_nth(int64_t{1}, args)), int64_t{2})) {
      return xa_ffi_cstr_collect_bs_bits(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        bsm,
        bb,
        al_put(bs, d0, true)
      );
    } else {
      return xa_ffi_cstr_collect_bs_bits(insts, al_fx_add(i, int64_t{1}), n, bsm, bb, bs);
    }
  }
}

/// Verify every instruction in a non-bailout block uses `bsm`, `bb`, and `bs` only in non-escaping, pointer-oblivious ops.
// local
[[nodiscard]] AlVal xa_ffi_cstr_check_inst_uses(auto insts, auto i, auto n, auto bsm, auto bb, auto bs) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_inst_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto uses_bsm = xa_ffi_cstr_any_in_p(args, bsm);
    const auto uses_bb = xa_ffi_cstr_any_in_p(args, bb);
    const auto uses_bs = xa_ffi_cstr_any_in_p(args, bs);
    if (al_truthy(uses_bsm) &&
      (!(al_equal(op, "h.refine") ||
        al_equal(op, "l.val.bits") ||
        al_equal(op, "l.select") ||
        al_equal(op, "l.load") ||
        al_equal(op, "l.load.zext") ||
        al_equal(op, "l.loadx") ||
        al_equal(op, "l.loadx.zext") ||
        al_equal(op, "call.rt") ||
        al_equal(op, "call")))) {
      return nullptr;
    } else if (al_truthy(uses_bsm) &&
      al_equal(op, "l.select") &&
      al_truthy([&]() -> AlVal {
        const auto cv = xa_ffi_cstr_op_var(al_head(args));
        return al_and((!al_is_null(cv)), [&]() -> AlVal { return al_get(bsm, cv); });
      }())) {
      return nullptr;
    } else if (al_truthy(uses_bsm) &&
      (al_equal(op, "l.loadx") || al_equal(op, "l.loadx.zext")) &&
      al_truthy([&]() -> AlVal {
        const auto rem = al_if((al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))), [&]() { return al_tail(args); }, [&]() { return args; });
        const auto iv = xa_ffi_cstr_op_var(al_nth(int64_t{1}, rem));
        return al_and((!al_is_null(iv)), [&]() -> AlVal { return al_get(bsm, iv); });
      }())) {
      return nullptr;
    } else if (al_truthy(uses_bb) &&
      (!((al_equal(op, "l.and") && al_truthy(xa_ffi_cstr_bin_imm_p(args, bb, int64_t{7}))) ||
        ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
          al_truthy(xa_ffi_cstr_bin_imm_p(args, bb, int64_t{7}))) ||
        (al_equal(op, "l.sub") &&
          (xa_list_len(args) == int64_t{2}) &&
          al_truthy([&]() -> AlVal {
            const auto v0 = xa_ffi_cstr_op_var(al_nth(int64_t{0}, args));
            return al_and((!al_is_null(v0)), [&]() -> AlVal { return al_get(bb, v0); });
          }()) &&
          al_equal(xa_ffi_cstr_op_immi(al_nth(int64_t{1}, args)), int64_t{2}))))) {
      return nullptr;
    } else if (al_truthy(uses_bs) &&
      (!(al_equal(op, "l.and") && al_truthy(xa_ffi_cstr_bin_imm_p(args, bs, int64_t{7}))))) {
      return nullptr;
    } else {
      return xa_ffi_cstr_check_inst_uses(insts, al_fx_add(i, int64_t{1}), n, bsm, bb, bs);
    }
  }
}

/// Verify non-escape and pointer-identity obliviousness across all non-bailout blocks of `blks`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_check_blks_uses(auto blks, auto b, auto nb, auto bblks, auto bsm, auto bb, auto bs) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto bname = xa_air_blk_name(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = xa_air_v_ninsts(insts);
    const auto tm = xa_air_blk_term(blk);
    const auto top = xa_air_term_op(tm);
    const auto targs = xa_air_term_args(tm);
    if (al_truthy(al_get(bblks, bname))) {
      return xa_ffi_cstr_check_blks_uses(blks, al_fx_add(b, int64_t{1}), nb, bblks, bsm, bb, bs);
    } else if (!(al_truthy(xa_ffi_cstr_check_inst_uses(insts, int64_t{0}, ni, bsm, bb, bs)))) {
      return nullptr;
    } else if (al_equal(top, "ret") &&
      (al_truthy(xa_ffi_cstr_any_in_p(targs, bsm)) ||
        al_truthy(xa_ffi_cstr_any_in_p(targs, bb)) ||
        al_truthy(xa_ffi_cstr_any_in_p(targs, bs)))) {
      return nullptr;
    } else if (al_equal(top, "br") &&
      al_truthy([&]() -> AlVal {
        const auto cv = xa_ffi_cstr_op_var(al_head(targs));
        return al_and(
          (!al_is_null(cv)),
          [&]() -> AlVal {
            return al_or(
              al_get(bsm, cv),
              [&]() -> AlVal {
                return al_or(al_get(bb, cv), [&]() -> AlVal { return al_get(bs, cv); });
              }
            );
          }
        );
      }())) {
      return nullptr;
    } else if ((al_equal(top, "jump") || al_equal(top, "br")) &&
      al_truthy([&]() -> AlVal {
        const auto ea = [&]() -> AlVal {
          if (al_equal(top, "jump")) {
            return al_nth(int64_t{2}, al_head(targs));
          } else {
            return xa_append_fast(
              al_nth(int64_t{2}, al_nth(int64_t{1}, targs)),
              al_nth(int64_t{2}, al_nth(int64_t{2}, targs))
            );
          }
        }();
        return al_or(xa_ffi_cstr_any_in_p(ea, bb), [&]() -> AlVal { return xa_ffi_cstr_any_in_p(ea, bs); });
      }())) {
      return nullptr;
    } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.rt")) &&
      (al_truthy(xa_ffi_cstr_any_in_p(al_tail(targs), bb)) ||
        al_truthy(xa_ffi_cstr_any_in_p(al_tail(targs), bs)))) {
      return nullptr;
    } else {
      return xa_ffi_cstr_check_blks_uses(blks, al_fx_add(b, int64_t{1}), nb, bblks, bsm, bb, bs);
    }
  }
}

/// Collect `bs-bits` and `bs-sub` maps over all non-bailout blocks in two passes (ensuring `bb` is complete before `bs`).
// local
[[nodiscard]] AlVal xa_ffi_cstr_blks_bs_bits(auto blks, auto b, auto nb, auto bblks, auto bsm, auto bb, auto bs) {
  if (b >= nb) {
    return al_cons(bb, bs);
  } else {
    const auto blk = xa_air_v_blk_at(blks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto r = al_if(al_truthy(al_get(bblks, xa_air_blk_name(blk))), [&]() { return al_cons(bb, bs); }, [&]() { return xa_ffi_cstr_collect_bs_bits(insts, int64_t{0}, xa_air_v_ninsts(insts), bsm, bb, bs); });
    return xa_ffi_cstr_blks_bs_bits(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      bblks,
      bsm,
      al_head(r),
      al_tail(r)
    );
  }
}

/// Build a boolean parameter mask indicating which call arguments are marked in map `m`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_args_mask(auto args, auto m, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto v = xa_ffi_cstr_op_var(al_head(args));
    return xa_ffi_cstr_args_mask(
      al_tail(args),
      m,
      al_cons(((!al_is_null(v)) && (!(al_is_null(al_get(m, v))))), acc)
    );
  }
}

/// Build initial `(list bs-mask str-mask fix-mask)` for root export `params`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_root_masks(auto params, auto bacc, auto facc) {
  if (al_is_null(params)) {
    const auto bm = al_reverse(bacc);
    return al_list(bm, bm, al_reverse(facc));
  } else {
    const auto fty = xa_be_x64_param_fty(al_head(params));
    return xa_ffi_cstr_root_masks(
      al_tail(params),
      al_cons(al_equal(fty, "c-str"), bacc),
      al_cons(xa_be_x64_leaf_int_fty_p(fty), facc)
    );
  }
}

/// Merge two boolean masks componentwise: logical OR when `or-p` is true, logical AND otherwise.
// local
[[nodiscard]] AlVal xa_ffi_cstr_merge_mask(auto a, auto b, auto or_p, auto acc) {
  if (al_is_null(a) || al_is_null(b)) {
    return al_reverse(acc);
  } else {
    return xa_ffi_cstr_merge_mask(
      al_tail(a),
      al_tail(b),
      or_p,
      al_cons(al_if(al_truthy(or_p), [&]() { return al_or(al_head(a), [&]() -> AlVal { return al_head(b); }); }, [&]() { return al_and(al_head(a), [&]() -> AlVal { return al_head(b); }); }), acc)
    );
  }
}

/// Verify one AIR-L function under `(bs-mask str-mask fix-mask)`, returning `(fr rets has-lit ucalls bsm sm fm-loc)` or `'fail`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_verify_one(auto fn, auto bs_mask, auto str_mask, auto fix_mask, auto fn_lbl_map, auto idx) {
  const auto fps = xa_air_fn_params(fn);
  const auto rets = xa_air_fn_rets(fn);
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = xa_air_v_nblks(blks);
  const auto b0 = al_if((nb > int64_t{0}), [&]() { return xa_air_v_blk_at(blks, int64_t{0}); }, [&]() { return nullptr; });
  const auto defs0 = xa_be_x64_leaf_add_defs(fps, AlMap{});
  const auto st = [&]() -> AlVal {
    if (al_is_null(b0) ||
      al_eq(defs0, al_sym("fail")) ||
      (!al_truthy(xa_be_x64_leaf_all_val_p(fps))) ||
      (!(al_is_pair(rets) &&
        al_is_null(al_tail(rets)) &&
        al_truthy(xa_air_v_type_is_p(al_head(rets), "val")))) ||
      (!(xa_list_len(fps) == xa_list_len(bs_mask))) ||
      (!(al_equal(xa_be_x64_leaf_names(xa_air_blk_params(b0), nullptr), xa_be_x64_leaf_names(fps, nullptr))))) {
      return al_sym("fail");
    } else {
      return xa_ffi_cstr_scan_blks(
        blks,
        int64_t{0},
        nb,
        xa_air_blk_name(b0),
        fn_lbl_map,
        idx,
        al_list(
          defs0,
          xa_ffi_cstr_mask_rules(fps, fix_mask, nullptr),
          xa_ffi_cstr_mask_rules(fps, str_mask, nullptr),
          xa_ffi_cstr_mask_rules(fps, bs_mask, nullptr),
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          AlMap{},
          nullptr,
          AlMap{}
        )
      );
    }
  }();
  const auto srcs = al_if(al_eq(st, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_be_x64_leaf_edge_srcs(al_nth(int64_t{7}, st), al_nth(int64_t{9}, st), AlMap{}); });
  const auto fr = al_if(al_eq(srcs, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_bparam_rules(al_nth(int64_t{10}, st), srcs, al_nth(int64_t{1}, st)); });
  const auto sr = al_if(al_eq(srcs, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_bparam_rules(al_nth(int64_t{10}, st), srcs, al_nth(int64_t{2}, st)); });
  const auto br = al_if(al_eq(srcs, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_bparam_rules(al_nth(int64_t{10}, st), srcs, al_nth(int64_t{3}, st)); });
  const auto sm = [&]() -> AlVal {
    if (al_eq(srcs, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_fm_fix(
        sr,
        xa_be_x64_leaf_fm_init(sr, AlMap{}),
        al_fx_add(xa_list_len(sr), int64_t{1})
      );
    }
  }();
  const auto bsm = al_if(al_eq(sm, al_sym("fail")), [&]() { return al_sym("fail"); }, [&]() { return xa_ffi_cstr_bs_fix(br, AlMap{}, al_fx_add(xa_list_len(br), int64_t{2})); });
  const auto fm_local = [&]() -> AlVal {
    if (al_eq(bsm, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_x64_leaf_fm_fix(
        fr,
        xa_be_x64_leaf_fm_init(fr, AlMap{}),
        al_fx_add(xa_list_len(fr), int64_t{1})
      );
    }
  }();
  if (al_eq(sm, al_sym("fail")) ||
    al_eq(bsm, al_sym("fail")) ||
    al_eq(fm_local, al_sym("fail")) ||
    (!(al_truthy(xa_be_x64_leaf_all_fix_p(al_nth(int64_t{5}, st), sm))))) {
    return al_sym("fail");
  } else {
    const auto bblks = al_nth(int64_t{11}, st);
    const auto p1 = xa_ffi_cstr_blks_bs_bits(blks, int64_t{0}, nb, bblks, bsm, AlMap{}, AlMap{});
    const auto p2 = xa_ffi_cstr_blks_bs_bits(blks, int64_t{0}, nb, bblks, bsm, al_head(p1), al_tail(p1));
    if (!(al_truthy(xa_ffi_cstr_check_blks_uses(blks, int64_t{0}, nb, bblks, bsm, al_head(p2), al_tail(p2))))) {
      return al_sym("fail");
    } else {
      return al_list(
        fr,
        al_nth(int64_t{8}, st),
        al_nth(int64_t{4}, st),
        al_nth(int64_t{6}, st),
        bsm,
        sm,
        fm_local
      );
    }
  }
}

/// Enqueue call-site targets from `ucalls` onto `wl`, merging `(bs-mask str-mask fix-mask)` when a callee is revisited.
// local
[[nodiscard]] AlVal xa_ffi_cstr_enq_calls(auto ucalls, auto bsm, auto sm, auto fm_loc, auto masks, auto wl, auto order) {
  if (al_is_null(ucalls)) {
    return al_list(masks, wl, order);
  } else {
    const auto uc = al_head(ucalls);
    const auto clbl = al_nth(int64_t{0}, uc);
    const auto cargs = al_nth(int64_t{1}, uc);
    const auto nbm = xa_ffi_cstr_args_mask(cargs, bsm, nullptr);
    const auto nsm = xa_ffi_cstr_args_mask(cargs, sm, nullptr);
    const auto nfm = xa_ffi_cstr_args_mask(cargs, fm_loc, nullptr);
    const auto prev = al_get(masks, clbl);
    if (al_is_null(prev)) {
      return xa_ffi_cstr_enq_calls(
        al_tail(ucalls),
        bsm,
        sm,
        fm_loc,
        al_put(masks, clbl, al_list(nbm, nsm, nfm)),
        al_cons(clbl, wl),
        al_cons(clbl, order)
      );
    } else {
      const auto mbm = xa_ffi_cstr_merge_mask(al_nth(int64_t{0}, prev), nbm, true, nullptr);
      const auto msm = xa_ffi_cstr_merge_mask(al_nth(int64_t{1}, prev), nsm, nullptr, nullptr);
      const auto mfm = xa_ffi_cstr_merge_mask(al_nth(int64_t{2}, prev), nfm, nullptr, nullptr);
      if (al_equal(mbm, al_nth(int64_t{0}, prev)) &&
        al_equal(msm, al_nth(int64_t{1}, prev)) &&
        al_equal(mfm, al_nth(int64_t{2}, prev))) {
        return xa_ffi_cstr_enq_calls(al_tail(ucalls), bsm, sm, fm_loc, masks, wl, order);
      } else {
        return xa_ffi_cstr_enq_calls(
          al_tail(ucalls),
          bsm,
          sm,
          fm_loc,
          al_put(masks, clbl, al_list(mbm, msm, mfm)),
          al_cons(clbl, wl),
          order
        );
      }
    }
  }
}

/// Check operand `o` under fixnum map `fm` and closure return-fixnum map `fn-fm`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_op_fix_p(auto o, auto fm, auto fn_fm) {
  if (al_truthy(xa_be_x64_leaf_fix_opnd_p(o, fm))) {
    return true;
  } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("fn-ret"))) {
    return (!(al_is_null(al_get(fn_fm, al_nth(int64_t{1}, o)))));
  } else {
    return nullptr;
  }
}

/// Report whether every operand in `os` holds a tagged fixnum under `fm` and `fn-fm`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_all_op_fix_p(auto os, auto fm, auto fn_fm) {
  if (al_is_null(os)) {
    return true;
  } else if (al_truthy(xa_ffi_cstr_op_fix_p(al_head(os), fm, fn_fm))) {
    return xa_ffi_cstr_all_op_fix_p(al_tail(os), fm, fn_fm);
  } else {
    return nullptr;
  }
}

/// One sweep of `xa-ffi-cstr-fm-fix` with `fn-ret` dependencies.
// local
[[nodiscard]] AlVal xa_ffi_cstr_fm_sweep(auto rules, auto fm, auto fn_fm, auto changed) {
  if (al_is_null(rules)) {
    return al_cons(fm, changed);
  } else {
    const auto r = al_head(rules);
    if (al_truthy(al_get(fm, al_head(r))) &&
      (!(al_truthy(xa_ffi_cstr_all_op_fix_p(al_tail(r), fm, fn_fm))))) {
      return xa_ffi_cstr_fm_sweep(al_tail(rules), al_put(fm, al_head(r), nullptr), fn_fm, true);
    } else {
      return xa_ffi_cstr_fm_sweep(al_tail(rules), fm, fn_fm, changed);
    }
  }
}

/// Greatest fixpoint for one function's fixnum map given closure `fn-fm`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_fm_fix(auto rules, auto fm, auto fn_fm, auto fuel) {
  const auto r = xa_ffi_cstr_fm_sweep(rules, fm, fn_fm, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (fuel <= int64_t{0}) {
    return al_sym("fail");
  } else {
    return xa_ffi_cstr_fm_fix(rules, al_head(r), fn_fm, al_fx_sub(fuel, int64_t{1}));
  }
}

/// One greatest-fixpoint sweep across all verified functions in `order` for closure return-fixnum proof.
// local
[[nodiscard]] AlVal xa_ffi_cstr_fn_fix_sweep(auto order, auto summaries, auto fn_fm, auto changed) {
  if (al_is_null(order)) {
    return al_cons(fn_fm, changed);
  } else {
    const auto lbl = al_head(order);
    if (!(al_truthy(al_get(fn_fm, lbl)))) {
      return xa_ffi_cstr_fn_fix_sweep(al_tail(order), summaries, fn_fm, changed);
    } else {
      const auto sum = al_get(summaries, lbl);
      const auto fr = al_nth(int64_t{0}, sum);
      const auto rets = al_nth(int64_t{1}, sum);
      const auto fm = xa_ffi_cstr_fm_fix(
        fr,
        xa_be_x64_leaf_fm_init(fr, AlMap{}),
        fn_fm,
        al_fx_add(xa_list_len(fr), int64_t{1})
      );
      if ((!(al_eq(fm, al_sym("fail")))) && al_truthy(xa_ffi_cstr_all_op_fix_p(rets, fm, fn_fm))) {
        return xa_ffi_cstr_fn_fix_sweep(al_tail(order), summaries, fn_fm, changed);
      } else {
        return xa_ffi_cstr_fn_fix_sweep(al_tail(order), summaries, al_put(fn_fm, lbl, nullptr), true);
      }
    }
  }
}

/// Run closure return-fixnum greatest fixpoint over `order`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_fn_fix_all(auto order, auto summaries, auto fn_fm, auto fuel) {
  const auto r = xa_ffi_cstr_fn_fix_sweep(order, summaries, fn_fm, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (fuel <= int64_t{0}) {
    return AlMap{};
  } else {
    return xa_ffi_cstr_fn_fix_all(order, summaries, al_head(r), al_fx_sub(fuel, int64_t{1}));
  }
}

/// Seed `fn-fm` with `t` for every function label in `order`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_init_fn_fm(auto order, auto m) {
  if (al_is_null(order)) {
    return m;
  } else {
    return xa_ffi_cstr_init_fn_fm(al_tail(order), al_put(m, al_head(order), true));
  }
}

/// Collect direct callee labels from call-site list `ucalls`.
// local
[[nodiscard]] AlVal xa_ffi_cstr_uc_lbls(auto ucalls, auto acc) {
  if (al_is_null(ucalls)) {
    return acc;
  } else {
    return xa_ffi_cstr_uc_lbls(al_tail(ucalls), al_cons(al_nth(int64_t{0}, al_head(ucalls)), acc));
  }
}

/// Report whether `target` is reachable from `wl` along call graph `cg` (all tail and non-tail edges).
// local
[[nodiscard]] AlVal xa_ffi_cstr_cg_reaches_p(auto wl, auto target, auto cg, auto seen) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if (al_equal(al_head(wl), target)) {
    return true;
  } else if (al_truthy(al_get(seen, al_head(wl)))) {
    return xa_ffi_cstr_cg_reaches_p(al_tail(wl), target, cg, seen);
  } else {
    return xa_ffi_cstr_cg_reaches_p(
      xa_ffi_cstr_uc_lbls(al_get(cg, al_head(wl)), al_tail(wl)),
      target,
      cg,
      al_put(seen, al_head(wl), true)
    );
  }
}

/// Verify no non-tail call edge of `u` lies on a cycle in `cg` (bounds total stack depth to O(|order|)).
// local
[[nodiscard]] AlVal xa_ffi_cstr_u_acyclic_p(auto u, auto ucalls, auto cg) {
  if (al_is_null(ucalls)) {
    return true;
  } else if (al_truthy(al_nth(int64_t{3}, al_head(ucalls)))) {
    return xa_ffi_cstr_u_acyclic_p(u, al_tail(ucalls), cg);
  } else if (al_truthy(xa_ffi_cstr_cg_reaches_p(al_list(al_nth(int64_t{0}, al_head(ucalls))), u, cg, AlMap{}))) {
    return nullptr;
  } else {
    return xa_ffi_cstr_u_acyclic_p(u, al_tail(ucalls), cg);
  }
}

/// Verify the closure call graph has no cycle containing any stack-growing non-tail call.
// local
[[nodiscard]] AlVal xa_ffi_cstr_cg_acyclic_p(auto order, auto cg) {
  if (al_is_null(order)) {
    return true;
  } else if (al_truthy(xa_ffi_cstr_u_acyclic_p(al_head(order), al_get(cg, al_head(order)), cg))) {
    return xa_ffi_cstr_cg_acyclic_p(al_tail(order), cg);
  } else {
    return nullptr;
  }
}

/// Verify transitive closure of pure user functions from `flbl`; returns `(order summaries has-lit cg)` or nil.
// local
[[nodiscard]] AlVal xa_ffi_cstr_verify_closure_wl(auto wl, auto fn_lbl_map, auto idx, auto masks, auto summaries, auto order, auto has_lit, auto cg, auto fuel) {
  if (al_is_null(wl)) {
    return al_list(al_reverse(order), summaries, has_lit, cg);
  } else if ((fuel <= int64_t{0}) || (xa_list_len(order) > int64_t{16})) {
    return nullptr;
  } else {
    const auto lbl = al_head(wl);
    const auto hit = al_get(idx, lbl);
    const auto ms = al_get(masks, lbl);
    const auto res = [&]() -> AlVal {
      if (al_is_null(hit)) {
        return al_sym("fail");
      } else {
        return xa_ffi_cstr_verify_one(
          al_head(hit),
          al_nth(int64_t{0}, ms),
          al_nth(int64_t{1}, ms),
          al_nth(int64_t{2}, ms),
          fn_lbl_map,
          idx
        );
      }
    }();
    if (al_eq(res, al_sym("fail"))) {
      return nullptr;
    } else {
      const auto enq = xa_ffi_cstr_enq_calls(
        al_nth(int64_t{3}, res),
        al_nth(int64_t{4}, res),
        al_nth(int64_t{5}, res),
        al_nth(int64_t{6}, res),
        masks,
        al_tail(wl),
        order
      );
      const auto lit1 = al_or(has_lit, [&]() -> AlVal { return al_nth(int64_t{2}, res); });
      return xa_ffi_cstr_verify_closure_wl(
        al_nth(int64_t{1}, enq),
        fn_lbl_map,
        idx,
        al_nth(int64_t{0}, enq),
        al_put(summaries, lbl, al_list(al_nth(int64_t{0}, res), al_nth(int64_t{1}, res))),
        al_nth(int64_t{2}, enq),
        lit1,
        al_put(cg, lbl, al_nth(int64_t{3}, res)),
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Run full AIR-L closure verification for export root `(flbl, params, ret-ty)`; returns `(order has-lit root-called)` or nil.
[[nodiscard]] AlVal xa_ffi_cstr_air_closure_ok(auto flbl, auto params, auto ret_ty, auto fn_lbl_map, auto idx) {
  const auto rm = xa_ffi_cstr_root_masks(params, nullptr, nullptr);
  const auto r = xa_ffi_cstr_verify_closure_wl(
    al_list(flbl),
    fn_lbl_map,
    idx,
    al_put(AlMap{}, flbl, rm),
    AlMap{},
    al_list(flbl),
    nullptr,
    AlMap{},
    int64_t{64}
  );
  if (al_is_null(r)) {
    return nullptr;
  } else {
    const auto order = al_nth(int64_t{0}, r);
    const auto sums = al_nth(int64_t{1}, r);
    const auto has_lit = al_nth(int64_t{2}, r);
    const auto cg = al_nth(int64_t{3}, r);
    const auto rcalled = xa_ffi_cstr_cg_reaches_p(
      xa_ffi_cstr_uc_lbls(al_get(cg, flbl), nullptr),
      flbl,
      cg,
      AlMap{}
    );
    if (!(al_truthy(xa_ffi_cstr_cg_acyclic_p(order, cg)))) {
      return nullptr;
    } else if (!al_truthy(xa_ffi_cstr_ret_fix_p(ret_ty))) {
      return al_list(order, has_lit, rcalled);
    } else {
      const auto fn_fm = xa_ffi_cstr_fn_fix_all(
        order,
        sums,
        xa_ffi_cstr_init_fn_fm(order, AlMap{}),
        al_fx_add(xa_list_len(order), int64_t{2})
      );
      if (al_truthy(al_get(fn_fm, flbl))) {
        return al_list(order, has_lit, rcalled);
      } else {
        return nullptr;
      }
    }
  }
}

