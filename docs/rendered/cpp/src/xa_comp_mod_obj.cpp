// [Alien pure view (cpp) | 213 fns, 0 structs | 24 effectful]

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
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_air_prep_cmod_mt_stash(auto forms, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto mt_opts, auto allow_stash);
[[nodiscard]] AlVal xa_obj_rt_extra_roots_opts(auto lib_p, auto has_ffi_p, auto exact_ffi_p, auto bclo_flbls);
[[nodiscard]] AlVal xa_obj_str_set_loop(auto xs, auto m);
[[nodiscard]] AlVal xa_obj_extern_c_syms(auto exts, auto acc);
[[nodiscard]] AlVal xa_obj_init_rt_roots_qs(auto cmod, auto f64_p, auto qs_p);
[[nodiscard]] AlVal xa_obj_init_rt_roots_for(auto cmod, auto f64_p);
[[nodiscard]] AlVal xa_obj_init_rt_roots(auto cmod);
[[nodiscard]] AlVal xa_obj_x64_compile_fns_td_ir(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto td, auto check_p, auto acc);
[[nodiscard]] AlVal xa_obj_a64_compile_fns_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto nhr, auto check_p, auto acc);
[[nodiscard]] AlVal xa_obj_prep_lmod_fpc(auto forms, auto td, auto lib_p, auto pfx, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto allow_stash, auto fp_contract);
[[nodiscard]] AlVal xa_obj_wasm_unspec_print_mod(auto lmod);
[[nodiscard]] AlVal xa_obj_wasm_no_simd_p(auto td);
[[nodiscard]] AlVal xa_obj_wasm_compact_p(auto td);
[[nodiscard]] AlVal xa_obj_add_fn_attr_mod(auto hmod, auto attr);
[[nodiscard]] AlVal xa_obj_add_fn_attr_fns(auto fns, auto attr, auto acc);
[[nodiscard]] AlVal xa_obj_no_loop_vec_mod(auto hmod);
[[nodiscard]] AlVal xa_obj_no_loop_vec_fns(auto fns, auto acc);
[[nodiscard]] AlVal xa_compile_air_obj_opts_stash(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto modmap_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto nursery_bytes, auto allow_stash);
[[nodiscard]] AlVal xa_compile_air_obj_opts_ir(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto modmap_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto nursery_bytes, auto allow_stash, auto check_p);
[[nodiscard]] AlVal xa_compile_air_obj_opts_ir_fpc(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto modmap_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto nursery_bytes, auto allow_stash, auto check_p, auto fp_contract);
[[nodiscard]] AlVal xa_obj_cli_after_dd(auto av);
[[nodiscard]] AlVal xa_obj_cli_wasm_opt(auto a, auto rest, auto opts);
[[nodiscard]] AlVal xa_compile_air_obj_cli_hosted(auto av);
[[nodiscard]] AlVal xa_obj_cli_hosted_defaults();
[[nodiscard]] AlVal xa_compile_air_obj_cli_opts(auto opts);
[[nodiscard]] AlVal xa_mpm_put_syms(auto syms, auto acc);
[[nodiscard]] AlVal xa_mpm_mg_span(auto s);
[[nodiscard]] AlVal xa_mpm_digits_end(auto s, auto i, auto n);

/// Parse a dotted major.minor[.patch] Apple version string into packed Mach-O LC_BUILD_VERSION u32 (0 if nil/empty).
[[nodiscard]] AlVal xa_obj_parse_ver_parts(auto s, auto i, auto n, auto cur, auto parts) {
  if (i >= n) {
    return al_reverse(al_cons(cur, parts));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{46}) {
      return xa_obj_parse_ver_parts(s, al_fx_add(i, int64_t{1}), n, int64_t{0}, al_cons(cur, parts));
    } else {
      return xa_obj_parse_ver_parts(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_fx_mul(cur, int64_t{10}), al_fx_sub(c, int64_t{48})),
        parts
      );
    }
  }
}

/// Convert an optional version string ("14.0" / "17.2.1") or integer into Mach-O packed u32 version.
[[nodiscard]] AlVal xa_obj_parse_ver(auto v) {
  if (al_is_null(v)) {
    return int64_t{0};
  } else if (al_is_int(v)) {
    return v;
  } else if ((!al_is_str(v)) || (al_len(v) == int64_t{0})) {
    return int64_t{0};
  } else {
    const auto ps = xa_obj_parse_ver_parts(v, int64_t{0}, al_len(v), int64_t{0}, nullptr);
    const auto maj = al_if(al_is_pair(ps), [&]() { return al_head(ps); }, [&]() { return int64_t{0}; });
    const auto min = al_if((al_is_pair(ps) && al_is_pair(al_tail(ps))), [&]() { return al_head(al_tail(ps)); }, [&]() { return int64_t{0}; });
    const auto pat = al_if((al_is_pair(ps) && al_is_pair(al_tail(ps)) && al_is_pair(al_tail(al_tail(ps)))), [&]() { return al_head(al_tail(al_tail(ps))); }, [&]() { return int64_t{0}; });
    return xa_macho_pack_ver(maj, min, pat);
  }
}

/// Extract lowercased alien-fn names from export-c declarations so tree-shaking retains all C-exported roots.
[[nodiscard]] AlVal xa_obj_export_fn_names(auto exps, auto acc) {
  if (al_is_null(exps)) {
    return al_reverse(acc);
  } else {
    const auto afn = al_string_downcase(al_str(xa_ffi_exp_alien_fn(al_head(exps))));
    return xa_obj_export_fn_names(al_tail(exps), al_cons(afn, acc));
  }
}

/// Extract C symbol names from export-c declarations for object-file global symbol table export.
[[nodiscard]] AlVal xa_obj_export_c_syms(auto exps, auto acc) {
  if (al_is_null(exps)) {
    return al_reverse(acc);
  } else {
    return xa_obj_export_c_syms(al_tail(exps), al_cons(xa_ffi_exp_c_sym(al_head(exps)), acc));
  }
}

/// Extract lowercased Alien function names from static ffi-callback descriptors for tree-shaker rooting.
[[nodiscard]] AlVal xa_obj_cb_fn_names(auto cbs, auto acc) {
  if (al_is_null(cbs)) {
    return al_reverse(acc);
  } else {
    const auto afn = al_string_downcase(al_str(al_nth(int64_t{1}, al_head(cbs))));
    return xa_obj_cb_fn_names(al_tail(cbs), al_cons(afn, acc));
  }
}

/// Prepare a cmod for multi-target --out-obj compilation with mt-opts attached and export-c, callback, and
/// standalone C-main entry (`xa-cli-main`/`main` outside --lib) roots preserved; `&rest` calls are normalized before the
/// `-O2` arity precheck and the `apply` proper-list guard prelude is kept, exactly as in `xa-air-prep-cmod-head`.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_prep_cmod_mt(auto forms, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto mt_opts) {
  return xa_air_prep_cmod_mt_stash(
    forms,
    caps_str,
    shk,
    o2,
    contracts,
    tc_mode,
    mt_opts,
    nullptr
  );
}

/// `xa-air-prep-cmod-mt` with `allow-stash` admitting the host actor stash ops (`__xa_recv_stash_take` /
/// `__xa_recv_stash_put`) like `xa-compile-air-m4b-elf-eval`, for the trusted `tools/xa_eval_ext.aln` evaluator object.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_prep_cmod_mt_stash(auto forms, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto mt_opts, auto allow_stash) {
  const auto cspec = xa_parse_caps_spec(caps_str);
  const auto cflags0 = al_if((al_truthy(contracts) || (!al_is_null(cspec))), [&]() { return al_list(contracts, cspec, nullptr, nullptr); }, [&]() { return nullptr; });
  const auto strict_tc = al_eq(tc_mode, al_sym("strict"));
  const auto no_tc = ((!al_truthy(strict_tc)) && (!al_is_null(tc_mode)));
  const auto cflags1 = xa_cflags_with_tc(cflags0, no_tc, strict_tc);
  const auto cflags = xa_cflags_with_mt(cflags1, mt_opts);
  const auto upm = xa_expand_user_macros_pm(forms, allow_stash, nullptr);
  const auto uforms = al_head(upm);
  const auto has_user_std = (!(al_is_null(xa_prep_user_std_defs(uforms, nullptr))));
  const auto hmask = xa_air_needed_hook_mask(uforms, true, has_user_std);
  const auto needs_plp = xa_air_rest_apply_plp_p(uforms);
  const auto need_embed = al_or(
    has_user_std,
    [&]() -> AlVal {
      return al_or(needs_plp, [&]() -> AlVal { return (!((hmask & int64_t{96}) == int64_t{0})); });
    }
  );
  const auto pforms = xa_mod_localize_gen_privs(
    xa_prep_forms_opts(uforms, need_embed, allow_stash),
    al_tail(upm)
  );
  const auto std_roots0a = xa_air_std_roots(
    true,
    al_if(al_truthy(shk), [&]() { return int64_t{0}; }, [&]() { return hmask; }),
    nullptr
  );
  const auto std_roots0 = al_if(al_truthy(needs_plp), [&]() { return al_cons("xa-std-proper-list-p", std_roots0a); }, [&]() { return std_roots0a; });
  const auto mod0a = xa_cmod_new();
  const auto xcmo2 = al_list(o2, nullptr, nullptr, cflags);
  const auto mod0 = xa_cmod_upd(
    mod0a,
    al_sym(":prof"),
    nullptr,
    al_sym(":pure"),
    true,
    al_sym(":o2"),
    xcmo2
  );
  const auto mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0));
  const auto ffi = xa_cmod_ffi(mod1);
  const auto exps = al_if(al_is_pair(ffi), [&]() { return al_tail(ffi); }, [&]() { return nullptr; });
  const auto cbs = xa_ffi_collect_callbacks(mod1);
  const auto exp_roots = xa_obj_export_fn_names(exps, nullptr);
  const auto cb_roots = xa_obj_cb_fn_names(cbs, nullptr);
  const auto ent_roots = al_if((al_is_pair(mt_opts) && al_is_null(al_nth(int64_t{2}, mt_opts))), [&]() { return al_list("xa-cli-main", "main"); }, [&]() { return nullptr; });
  const auto std_roots = xa_append_fast(
    ent_roots,
    xa_append_fast(cb_roots, xa_append_fast(exp_roots, std_roots0))
  );
  const auto mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, al_is_null(shk)));
  const auto mod1s = xa_air_shake_mod(mod1u, shk, std_roots, has_user_std);
  [[maybe_unused]] const auto _dead = xa_air_check_dropped_user_fns(mod1u, mod1s);
  const auto mod1c = xa_check_caps_mod(al_if((al_is_null(shk) || al_is_null(xa_cmod_caps(mod1s))), [&]() { return mod1s; }, [&]() { return xa_check_fn_caps_mod(mod1s, true); }));
  const auto mres0 = al_if(al_truthy(o2), [&]() { return xa_o2_mres_build(xa_cmod_xcmfunord(mod1c), xa_cmod_xcmfuns(mod1c), nullptr); }, [&]() { return nullptr; });
  const auto prety = al_if(al_truthy(o2), [&]() { return xa_o2_precheck_types_with(mod1c, mres0); }, [&]() { return nullptr; });
  return xa_trace_cache_retcounts(al_head(xa_nte_stage(mod1c, mres0, o2, (!al_is_null(prety)), nullptr)));
}

/// Build the extra runtime root list required by --out-obj (--lib lifecycle, FFI marshalers, PAL, and main init).
/// BigInt literals and quoted constants (xa_init_program decodes them with rt_cstr_to_num / rt_w2p_alloc_vec_nil)
/// add their roots in xa-obj-rt-roots-for. When `exact-ffi-p` is true (compact `--lib`), FFI marshalers are scanned
/// directly from `exp-ir`/`cb-ir`/`u-irs` instead of rooting all 18 marshalers unconditionally.
[[nodiscard]] AlVal xa_obj_rt_extra_roots(auto lib_p, auto has_ffi_p, auto bclo_flbls) {
  return xa_obj_rt_extra_roots_opts(lib_p, has_ffi_p, nullptr, bclo_flbls);
}

/// Option-taking core of `xa-obj-rt-extra-roots`: when `exact-ffi-p` is true, omits dead GC/intern/arena/error roots
/// and the bulk 18-entry FFI marshaler list (the caller supplies exact `rt_*` symbols scanned from emitted IR).
[[nodiscard]] AlVal xa_obj_rt_extra_roots_opts(auto lib_p, auto has_ffi_p, auto exact_ffi_p, auto bclo_flbls) {
  const auto base0 = [&]() -> AlVal {
    if (al_truthy(exact_ffi_p)) {
      return al_list(
        "rt_err_arity",
        "rt_err_notfn",
        "rt_sb_stack_err",
        "rt_freeze_const_globals",
        "rt_pal_init_fsgsbase",
        "rt_pal_mmap_anon_raw",
        "rt_pal_munmap_raw",
        "rt_pal_stack_limit_raw",
        "rt_pal_futex_table_init",
        "rt_pal_futex_table_destroy",
        "rt_pal_exit"
      );
    } else {
      return al_list(
        "rt_gc_run",
        "rt_alloc_slow",
        "rt_cons_slow",
        "rt_err_arity_clo",
        "rt_err_arity",
        "rt_err_notfn",
        "rt_err_not_vec",
        "rt_sb_stack_err",
        "rt_err_catch_depth",
        "rt_bad_ret",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_freeze_const_globals",
        "rt_intern_buf",
        "rt_b_vec",
        "rt_rem_slot",
        "rt_pal_init_fsgsbase",
        "rt_pal_mmap_anon_raw",
        "rt_pal_munmap_raw",
        "rt_pal_stack_limit_raw",
        "rt_pal_futex_table_init",
        "rt_pal_futex_table_destroy",
        "rt_pal_exit"
      );
    }
  }();
  const auto ffi_roots = [&]() -> AlVal {
    if (al_truthy(has_ffi_p) && (!al_truthy(exact_ffi_p))) {
      return al_list(
        "rt_ffi_i64_to_val",
        "rt_ffi_u64_to_val",
        "rt_ffi_val_to_i64",
        "rt_ffi_val_to_u64",
        "rt_ffi_val_to_i32",
        "rt_ffi_val_to_u32",
        "rt_ffi_box_f64",
        "rt_ffi_val_to_f64",
        "rt_ffi_val_to_f32",
        "rt_ffi_val_to_bool",
        "rt_ffi_bool_to_val",
        "rt_ffi_cstr_to_val",
        "rt_ffi_cbytes_to_val",
        "rt_ffi_cmutbytes_to_val",
        "rt_ffi_val_to_cstr_buf",
        "rt_ffi_cleanup_unwind",
        "rt_ffi_cleanup_pop_one",
        "rt_ffi_set_last_err",
        "rt_ffi_clear_last_err",
        "rt_ffi_set_last_err_val"
      );
    } else if (al_truthy(has_ffi_p)) {
      return al_list("rt_ffi_cleanup_unwind");
    } else {
      return nullptr;
    }
  }();
  const auto mode_roots = [&]() -> AlVal {
    if (al_truthy(lib_p)) {
      return al_list(
        "rt_lib_init",
        "rt_lib_attach_tc",
        "rt_lib_thread_detach",
        "rt_lib_shutdown",
        "rt_lib_last_error",
        "rt_lib_init_globals_on_tc",
        "rt_lib_tc_destroy",
        "rt_ffi_cleanup_unwind",
        "rt_ffi_set_last_err_val"
      );
    } else {
      return al_list("rt_init_main_tc");
    }
  }();
  return xa_append_fast(bclo_flbls, xa_append_fast(mode_roots, xa_append_fast(ffi_roots, base0)));
}

/// Extend the --out-obj runtime roots with the xa_init_program roots of xa-obj-init-rt-roots.
[[nodiscard]] AlVal xa_obj_rt_roots_for(auto cmod, auto lib_p, auto has_ffi_p, auto bclo_flbls) {
  return xa_append_fast(
    xa_obj_init_rt_roots(cmod),
    xa_obj_rt_extra_roots(lib_p, has_ffi_p, bclo_flbls)
  );
}

/// Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs, `f64-p` (`t` on x86-64, `nil` on AArch64),
/// and `qs-p` (when static pair quotes unpack lazily in `.bss` instead of calling `rt_b_cons` at startup).
// local
[[nodiscard]] AlVal xa_obj_rt_roots_for_opts_qs(auto cmod, auto lib_p, auto has_ffi_p, auto exact_ffi_p, auto f64_p, auto qs_p, auto ir_refs, auto bclo_flbls) {
  return xa_append_fast(
    xa_obj_init_rt_roots_qs(cmod, f64_p, qs_p),
    xa_append_fast(
      ir_refs,
      xa_obj_rt_extra_roots_opts(lib_p, has_ffi_p, exact_ffi_p, bclo_flbls)
    )
  );
}

/// Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs and `f64-p` (`t` on x86-64, `nil` on AArch64).
// local
[[nodiscard]] AlVal xa_obj_rt_roots_for_opts(auto cmod, auto lib_p, auto has_ffi_p, auto exact_ffi_p, auto f64_p, auto ir_refs, auto bclo_flbls) {
  return xa_obj_rt_roots_for_opts_qs(
    cmod,
    lib_p,
    has_ffi_p,
    exact_ffi_p,
    f64_p,
    nullptr,
    ir_refs,
    bclo_flbls
  );
}

/// Build the set of legitimate external symbols of a relocatable object: every libc/libSystem symbol the runtime
/// imports (PAL call-ext targets) plus the user's extern-c C symbols.
[[nodiscard]] AlVal xa_obj_allowed_exts(auto exts) {
  const auto m0 = xa_obj_str_set_loop(xa_air_rt_pal_import_names(), AlMap{});
  return xa_obj_str_set_loop(xa_obj_extern_c_syms(exts, nullptr), m0);
}

/// Target-aware xa-obj-allowed-exts: Windows objects also import the Win32 PAL symbols (kernel32 and friends) and the
/// GetLastError/SetLastError pair the Win64 entry wrappers call to preserve the caller's last-error value.
[[nodiscard]] AlVal xa_obj_allowed_exts_td(auto exts, auto td) {
  const auto m = xa_obj_allowed_exts(exts);
  if ((!al_is_null(td)) && al_truthy(xa_air_rt_target_windows_p(td))) {
    return xa_obj_str_set_loop(
      al_cons("GetLastError", al_cons("SetLastError", xa_air_rt_pal_win_import_names())),
      m
    );
  } else {
    return m;
  }
}

/// Insert every string of xs into map m as a key mapped to t.
[[nodiscard]] AlVal xa_obj_str_set_loop(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xa_obj_str_set_loop(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Collect the C symbols of extern-c declarations.
[[nodiscard]] AlVal xa_obj_extern_c_syms(auto exts, auto acc) {
  if (al_is_null(exts)) {
    return al_reverse(acc);
  } else {
    return xa_obj_extern_c_syms(al_tail(exts), al_cons(xa_ffi_ext_c_sym(al_head(exts)), acc));
  }
}

/// Fail closed at compile time when an undefined reference is not a runtime import or user extern-c symbol: a
/// missing internal rt_*/xa_* routine or label must never become an undefined import resolved by the host link.
[[nodiscard]] AlVal xa_obj_check_exts(auto ext_syms, auto allowed) {
  if (al_is_null(ext_syms)) {
    return true;
  } else if (al_has(allowed, al_head(ext_syms))) {
    return xa_obj_check_exts(al_tail(ext_syms), allowed);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-compile-air-obj: unresolved internal symbol ", al_cat(al_str(al_head(ext_syms)), " (not a runtime libc import or extern-c symbol)"))));
  }
}

/// Reject extern-c C symbols that name a label defined inside the object: the call would bind to the internal
/// routine with the C ABI instead of the foreign function.
[[nodiscard]] AlVal xa_obj_check_extern_collisions(auto exts, auto def_m) {
  if (al_is_null(exts)) {
    return true;
  } else if (al_has(def_m, xa_ffi_ext_c_sym(al_head(exts)))) {
    throw std::runtime_error(al_str(al_cat("FFI error: extern-c symbol ", al_cat(xa_ffi_ext_c_sym(al_head(exts)), " collides with an internal symbol of the compiled object"))));
  } else {
    return xa_obj_check_extern_collisions(al_tail(exts), def_m);
  }
}

/// Fail closed when an exported global name (export-c or lifecycle/main symbol, the keys of watch) is defined twice
/// in a normalized x86-64 IR stream: an export colliding with an internal label would otherwise silently resolve to
/// whichever definition the assembler saw last. Returns the updated seen map.
[[nodiscard]] AlVal xa_obj_x64_check_dup_labels(auto insts, auto watch, auto seen) {
  if (al_is_null(insts)) {
    return seen;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) && (al_head(ins) == int64_t{0}) && al_has(watch, al_nth(int64_t{1}, ins))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_has(seen, lbl)) {
        throw std::runtime_error(al_str(al_cat("FFI error: exported symbol ", al_cat(al_str(lbl), " collides with an internal symbol"))));
      } else {
        return xa_obj_x64_check_dup_labels(al_tail(insts), watch, al_put(seen, lbl, true));
      }
    } else {
      return xa_obj_x64_check_dup_labels(al_tail(insts), watch, seen);
    }
  }
}

/// AArch64 twin of xa-obj-x64-check-dup-labels over `(lbl NAME)` code/data forms.
[[nodiscard]] AlVal xa_obj_a64_check_dup_labels(auto forms, auto watch, auto seen) {
  if (al_is_null(forms)) {
    return seen;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("lbl")) && al_has(watch, al_nth(int64_t{1}, f))) {
      const auto lbl = al_nth(int64_t{1}, f);
      if (al_has(seen, lbl)) {
        throw std::runtime_error(al_str(al_cat("FFI error: exported symbol ", al_cat(al_str(lbl), " collides with an internal symbol"))));
      } else {
        return xa_obj_a64_check_dup_labels(al_tail(forms), watch, al_put(seen, lbl, true));
      }
    } else {
      return xa_obj_a64_check_dup_labels(al_tail(forms), watch, seen);
    }
  }
}

/// Insert the car of every (label . offset) pair (relocated .bss buffers) into map m as a key mapped to t.
[[nodiscard]] AlVal xa_obj_pair_key_set(auto pairs, auto m) {
  if (al_is_null(pairs)) {
    return m;
  } else {
    return xa_obj_pair_key_set(al_tail(pairs), al_put(m, al_head(al_head(pairs)), true));
  }
}

/// Index every `(lbl NAME)` of an AArch64 code/data form list into map m.
[[nodiscard]] AlVal xa_obj_a64_label_set(auto forms, auto m) {
  if (al_is_null(forms)) {
    return m;
  } else {
    const auto f = al_head(forms);
    return xa_obj_a64_label_set(
      al_tail(forms),
      al_if((al_is_pair(f) && al_eq(al_head(f), al_sym("lbl"))), [&]() { return al_put(m, al_nth(int64_t{1}, f), true); }, [&]() { return m; })
    );
  }
}

/// Drop `"rt_b_cons"` from a quote root list: static-quote DAGs unpack cons cells in `.bss` via `xa_qs_fix` instead.
// local
[[nodiscard]] AlVal xa_obj_drop_cons_root(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(rs), "rt_b_cons")) {
    return xa_obj_drop_cons_root(al_tail(rs), acc);
  } else {
    return xa_obj_drop_cons_root(al_tail(rs), al_cons(al_head(rs), acc));
  }
}

/// Partition `(qid . datum)` quotes into `(eager . static)` for lazy static-quote DAG root scanning.
// local
[[nodiscard]] AlVal xa_obj_split_qs_quos(auto quos, auto eager, auto static_) {
  if (al_is_null(quos)) {
    return al_cons(eager, static_);
  } else {
    const auto ent = al_head(quos);
    if (al_truthy(xa_qs_static_p(al_tail(ent)))) {
      return xa_obj_split_qs_quos(al_tail(quos), eager, al_cons(ent, static_));
    } else {
      return xa_obj_split_qs_quos(al_tail(quos), al_cons(ent, eager), static_);
    }
  }
}

/// Runtime roots `xa_init_program` needs beyond the user module when `qs-p` offloads static pair quotes to the `.bss`
/// DAG: eager quotes keep all roots while static quotes keep only atom initializers (f64, BigInt, symbol).
// local
[[nodiscard]] AlVal xa_obj_init_rt_roots_qs(auto cmod, auto f64_p, auto qs_p) {
  if (!al_truthy(qs_p)) {
    return xa_obj_init_rt_roots_for(cmod, f64_p);
  } else {
    const auto r0 = al_if(al_is_null(xa_cmod_xcmbigord(cmod)), [&]() { return nullptr; }, [&]() { return al_list("rt_cstr_to_num"); });
    const auto sp = xa_obj_split_qs_quos(xa_cmod_xcmquos(cmod), nullptr, nullptr);
    const auto r1 = xa_air_rt_scan_quos_roots(al_head(sp), f64_p, r0);
    const auto sr = xa_obj_drop_cons_root(xa_air_rt_scan_quos_roots(al_tail(sp), f64_p, nullptr), nullptr);
    return xa_append_fast(sr, r1);
  }
}

/// Runtime roots `xa_init_program` needs beyond the user module: `rt_cstr_to_num` for BigInt literals plus only the
/// exact initializer helpers required by quoted constants (`xa-air-rt-scan-quos-roots`).
[[nodiscard]] AlVal xa_obj_init_rt_roots_for(auto cmod, auto f64_p) {
  const auto r0 = al_if(al_is_null(xa_cmod_xcmbigord(cmod)), [&]() { return nullptr; }, [&]() { return al_list("rt_cstr_to_num"); });
  return xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod), f64_p, r0);
}

/// Default x86-64 wrapper for `xa-obj-init-rt-roots-for`.
[[nodiscard]] AlVal xa_obj_init_rt_roots(auto cmod) {
  return xa_obj_init_rt_roots_for(cmod, true);
}

/// Resolve an export-c alien-fn symbol to its mangled AIR function label from fn-lbl-map.
[[nodiscard]] AlVal xa_obj_resolve_fn_lbl(auto fname, auto fn_lbl_map) {
  const auto k = al_string_downcase(al_str(fname));
  const auto hit = xa_sb_get(k, fn_lbl_map);
  if (al_is_null(hit)) {
    throw std::runtime_error(al_str(al_cat("xa-compile-air-obj: export-c function label not found: ", k)));
  } else {
    return al_head(al_tail(hit));
  }
}

/// Pick standalone C main entry label ("xa-cli-main" or "main") from fn-lbl-map, or nil if none defined.
[[nodiscard]] AlVal xa_obj_pick_entry_lbl(auto fn_lbl_map) {
  const auto h1 = xa_sb_get("xa-cli-main", fn_lbl_map);
  if (!al_is_null(h1)) {
    return al_head(al_tail(h1));
  } else {
    const auto h2 = xa_sb_get("main", fn_lbl_map);
    if (!al_is_null(h2)) {
      return al_head(al_tail(h2));
    } else {
      return nullptr;
    }
  }
}

/// Compile a list of AIR-L functions to x86-64 peepholed IR lists for target descriptor td, threading cmod; checked
/// builds re-check each peepholed function, since the post-emission check inside the backend precedes the peephole.
// local
[[nodiscard]] AlVal xa_obj_x64_compile_fns_td_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto td, auto check_p, auto nogc, auto nhr_ctx, auto fpre, auto qs_p, auto acc) {
  if (al_is_null(funcs)) {
    return al_cons(cmod, al_reverse(acc));
  } else {
    const auto res = [&]() -> AlVal {
      if (al_truthy(fpre)) {
        return xa_be_x64_compile_fn_legalized(
          xa_be_x64_legalize_fpx(al_head(funcs), fpre, true),
          fn_lbl_map,
          data_map,
          cmod,
          nullptr,
          check_p,
          ra_tgt,
          nullptr,
          td,
          nogc,
          nhr_ctx,
          nullptr
        );
      } else {
        return xa_be_x64_compile_fn_td_nhr(
          al_head(funcs),
          fn_lbl_map,
          data_map,
          cmod,
          nullptr,
          check_p,
          ra_tgt,
          td,
          nogc,
          nhr_ctx
        );
      }
    }();
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto pl = al_tail(res);
      const auto new_mod = al_nth(int64_t{1}, pl);
      const auto ir0 = xa_peephole_for_mod(al_nth(int64_t{0}, pl), new_mod);
      const auto e = al_if(al_truthy(check_p), [&]() { return xa_be_x64_final_ir_err(xa_air_fn_name(al_head(funcs)), ir0, al_nth(int64_t{2}, pl)); }, [&]() { return nullptr; });
      const auto qsl = al_if(al_truthy(qs_p), [&]() { return xa_qs_new_lbls(xa_cmod_xcmquos(new_mod), xa_cmod_xcmquos(cmod), new_mod, nullptr); }, [&]() { return nullptr; });
      const auto ir = al_if(al_is_null(qsl), [&]() { return ir0; }, [&]() { return xa_qs_rewrite_ir(ir0, qsl, nullptr); });
      if (al_truthy(e)) {
        throw std::runtime_error(al_str(e));
      } else {
        return xa_obj_x64_compile_fns_td_loop(
          al_tail(funcs),
          fn_lbl_map,
          data_map,
          xa_cmod_upd(new_mod, al_sym(":code"), nullptr),
          ra_tgt,
          td,
          check_p,
          nogc,
          nhr_ctx,
          fpre,
          qs_p,
          al_cons(ir, acc)
        );
      }
    }
  }
}

/// Compile a list of AIR-L functions to x86-64 IR for td, threading module-wide nogc and no-heap-regs facts.
[[nodiscard]] AlVal xa_obj_x64_compile_fns_td(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto td, auto acc) {
  return xa_obj_x64_compile_fns_td_ir(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    ra_tgt,
    td,
    nullptr,
    acc
  );
}

/// Compile x86-64 user functions with optional backend IR checks.
[[nodiscard]] AlVal xa_obj_x64_compile_fns_td_ir(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto td, auto check_p, auto acc) {
  const auto qs_p = al_and(
    (!al_is_null(td)),
    [&]() -> AlVal {
      return al_and(xa_tgt_coff_p(td), [&]() -> AlVal { return (!al_truthy(xa_cmod_sandbox_p(cmod))); });
    }
  );
  return xa_obj_x64_compile_fns_td_loop(
    funcs,
    xa_be_x64_fpx_label_map(fn_lbl_map),
    data_map,
    cmod,
    ra_tgt,
    td,
    check_p,
    xa_be_x64_compute_nogc_fns(funcs),
    xa_be_x64_mk_nhr_ctx(funcs, ra_tgt),
    nullptr,
    qs_p,
    acc
  );
}

/// Runtime object bodies inherit checked whole-runtime FP feature preconditions from the template shards.
[[nodiscard]] AlVal xa_obj_x64_compile_rt_td(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto td) {
  return xa_obj_x64_compile_fns_td_loop(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    ra_tgt,
    td,
    nullptr,
    xa_be_x64_compute_nogc_fns(funcs),
    xa_be_x64_mk_nhr_ctx(funcs, ra_tgt),
    xa_be_x64_fpx_user_table(),
    nullptr,
    nullptr
  );
}

/// Compile a list of AIR-L functions to x86-64 peepholed IR lists, threading cmod.
[[nodiscard]] AlVal xa_obj_x64_compile_fns(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto acc) {
  return xa_obj_x64_compile_fns_td(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    xa_air_ra_target_x64(),
    nullptr,
    acc
  );
}

/// Flatten a list of IR instruction lists into one forward IR list tail-recursively.
[[nodiscard]] AlVal xa_obj_flatten_irs_rev(auto irs, auto acc) {
  if (al_is_null(irs)) {
    return al_reverse(acc);
  } else {
    return xa_obj_flatten_irs_rev(al_tail(irs), xa_rev_prepend(al_head(irs), acc));
  }
}

/// Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map and target td.
[[nodiscard]] AlVal xa_obj_x64_emit_tramps_td(auto exps, auto lib_pfx, auto td, auto fn_lbl_map, auto acc) {
  if (al_is_null(exps)) {
    return xa_obj_flatten_irs_rev(al_reverse(acc), nullptr);
  } else {
    const auto d = al_head(exps);
    const auto flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
    const auto tir = xa_be_x64_emit_export_c_tramp_lbl_td(d, lib_pfx, flbl, td);
    return xa_obj_x64_emit_tramps_td(al_tail(exps), lib_pfx, td, fn_lbl_map, al_cons(tir, acc));
  }
}

/// Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
[[nodiscard]] AlVal xa_obj_x64_emit_tramps(auto exps, auto lib_pfx, auto fn_lbl_map, auto acc) {
  return xa_obj_x64_emit_tramps_td(exps, lib_pfx, nullptr, fn_lbl_map, acc);
}

/// Emit a GC-scannable 2-root prologue for tc-r15 mode (pushing tagged nil in slot -32 to preserve -40-slot*8 offsets).
/// A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
[[nodiscard]] AlVal xa_obj_x64_pro_r15(auto nslots, auto acc) {
  [[maybe_unused]] const auto _n = xa_frame_slots_check(nslots);
  const auto buf = xa_asm(acc, push(int64_t{5}));
  const auto buf_2 = xa_asm(buf, mov_rr(int64_t{5}, int64_t{4}));
  const auto buf_3 = xa_asm(buf_2, push_i(nslots));
  const auto buf_4 = xa_asm(buf_3, push(int64_t{3}));
  const auto buf_5 = xa_asm(buf_4, push(int64_t{14}));
  const auto buf_6 = xa_asm(buf_5, push_i(int64_t{7}));
  return xa_rt_pro_slots((nslots - int64_t{3}), buf_6);
}

/// Emit a 2-root epilogue for tc-r15 mode restoring r14/rbx/rsp/rbp without touching r15.
[[nodiscard]] AlVal xa_obj_x64_epi_r15(auto acc) {
  return xa_asm(
    acc,
    mov_rm(int64_t{14}, int64_t{5}, int64_t{-24}),
    mov_rm(int64_t{3}, int64_t{5}, int64_t{-16}),
    mov_rr(int64_t{4}, int64_t{5}),
    pop(int64_t{5}),
    ret()
  );
}

/// Emit x86-64 xa_init_program IR over explicit emission-ordered quotes `rquos` for relocatable object builds.
[[nodiscard]] AlVal xa_obj_x64_init_program_ir_for(auto qmod0, auto rquos, auto top_fn, auto tc_r15_p) {
  const auto initregs = al_if(al_truthy(tc_r15_p), [&]() { return al_list(int64_t{3}, int64_t{14}); }, [&]() { return al_list(int64_t{3}, int64_t{14}, int64_t{15}); });
  const auto ctx0 = make_xa_fnctx(
    "",
    "",
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    initregs,
    int64_t{0},
    nullptr
  );
  const auto rq = xa_init_quotes_loop(rquos, ctx0, qmod0);
  const auto ctx2 = al_head(rq);
  const auto qmod1 = al_tail(rq);
  const auto quocode = al_reverse(xa_cmod_xcmcode(qmod1));
  const auto smod2 = xa_cmod_upd(qmod1, al_sym(":code"), nullptr);
  const auto objpfx = xa_cmod_xcmobjpfx(smod2);
  const auto nslots0 = (int64_t{3} + xa_fnctx_xfcmaxslot(ctx2));
  const auto nslots = al_if(((nslots0 & int64_t{1}) == int64_t{0}), [&]() { return al_fx_add(nslots0, int64_t{1}); }, [&]() { return nslots0; });
  const auto buf = xa_asm(nullptr, label("xa_init_program"));
  const auto buf_2 = al_if(al_truthy(tc_r15_p), [&]() { return xa_obj_x64_pro_r15(nslots, buf); }, [&]() { return xa_rt_pro_with(nslots, int64_t{0}, buf); });
  const auto buf_3 = xa_init_syms_buf(al_reverse(xa_cmod_xcmsymord(smod2)), objpfx, buf_2);
  const auto buf_4 = xa_init_bigs_buf(al_reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_3);
  const auto buf_5 = xa_rev_prepend(quocode, buf_4);
  const auto buf_6 = xa_asm(buf_5, call("rt_freeze_const_globals"));
  const auto topcode = al_if(al_is_null(xa_cmod_xcmtops(smod2)), [&]() { return nullptr; }, [&]() { return xa_asm(nullptr, call(al_cat("xfn_", top_fn))); });
  const auto tpr = xa_emit_init_topcode(topcode, true, smod2, buf_6);
  const auto smod2b = al_tail(tpr);
  const auto buf_7 = al_if(al_truthy(tc_r15_p), [&]() { return xa_obj_x64_epi_r15(al_head(tpr)); }, [&]() { return xa_rt_epi_onto(al_head(tpr)); });
  const auto opt = xa_peephole_for_mod(al_reverse(buf_7), smod2b);
  return al_cons(xa_cmod_upd(smod2b, al_sym(":code"), nullptr), opt);
}

/// Emit x86-64 xa_init_program IR list for relocatable object builds with optional tc-r15 2-root mode.
[[nodiscard]] AlVal xa_obj_x64_init_program_ir_opts(auto cmod, auto top_fn, auto tc_r15_p) {
  const auto qmod0 = xa_cmod_upd(cmod, al_sym(":code"), nullptr, al_sym(":cold"), nullptr);
  return xa_obj_x64_init_program_ir_for(
    qmod0,
    al_reverse(xa_cmod_xcmquos(qmod0)),
    top_fn,
    tc_r15_p
  );
}

/// Emit x86-64 xa_init_program IR list for relocatable object builds, returning (cmod . ir-list).
[[nodiscard]] AlVal xa_obj_x64_init_program_ir(auto cmod, auto top_fn) {
  return xa_obj_x64_init_program_ir_opts(cmod, top_fn, nullptr);
}

/// Index all defined labels in normalized x86-64 IR into a map.
[[nodiscard]] AlVal xa_obj_x64_collect_defs(auto insts, auto m) {
  if (al_is_null(insts)) {
    return m;
  } else {
    const auto ins = al_head(insts);
    if (al_is_pair(ins) && (al_head(ins) == int64_t{0})) {
      return xa_obj_x64_collect_defs(al_tail(insts), al_put(m, al_nth(int64_t{1}, ins), true));
    } else {
      return xa_obj_x64_collect_defs(al_tail(insts), m);
    }
  }
}

/// Scan normalized x86-64 code IR for external undefined symbol references not in def-m.
[[nodiscard]] AlVal xa_obj_x64_collect_exts(auto insts, auto def_m, auto seen, auto acc) {
  if (al_is_null(insts)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto lbl = [&]() -> AlVal {
      if ((op == int64_t{7}) || (op == int64_t{9})) {
        return al_nth(int64_t{1}, ins);
      } else if ((op == int64_t{15}) || (op == int64_t{16})) {
        return al_nth(int64_t{2}, ins);
      } else if (op == int64_t{17}) {
        return al_nth(int64_t{1}, ins);
      } else {
        return nullptr;
      }
    }();
    if (al_is_str(lbl) && al_is_null(al_get(def_m, lbl)) && al_is_null(al_get(seen, lbl))) {
      return xa_obj_x64_collect_exts(
        al_tail(insts),
        def_m,
        al_put(seen, lbl, true),
        al_cons(lbl, acc)
      );
    } else {
      return xa_obj_x64_collect_exts(al_tail(insts), def_m, seen, acc);
    }
  }
}

/// Compile a list of AIR-L functions to AArch64 IR lists for tgt-desc, threading cmod.
[[nodiscard]] AlVal xa_obj_a64_compile_fns(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto acc) {
  return xa_obj_a64_compile_fns_nhr(
    funcs,
    fn_lbl_map,
    data_map,
    cmod,
    ra_tgt,
    nullptr,
    nullptr,
    acc
  );
}

/// `xa-obj-a64-compile-fns` with AArch64 no-heap-regs facts `nhr` (a module map from `xa-be-a64-user-nhr-fns`, or nil).
[[nodiscard]] AlVal xa_obj_a64_compile_fns_nhr(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto ra_tgt, auto nhr, auto check_p, auto acc) {
  if (al_is_null(funcs)) {
    return al_cons(cmod, al_reverse(acc));
  } else {
    const auto res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
      al_head(funcs),
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      check_p,
      ra_tgt,
      nullptr,
      nhr
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto pl = al_tail(res);
      const auto ir = al_nth(int64_t{0}, pl);
      const auto ncmod = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, pl));
      return xa_obj_a64_compile_fns_nhr(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        ncmod,
        ra_tgt,
        nhr,
        check_p,
        al_cons(ir, acc)
      );
    }
  }
}

/// Emit AArch64 export-c trampolines with shared TC save/restore helpers, optionally adding a verified leaf entry.
[[nodiscard]] AlVal xa_obj_a64_emit_tramps_indexed_loop(auto exps, auto lib_pfx, auto tgt_desc, auto fn_lbl_map, auto lib_p, auto idx, auto lse_p, auto out_p, auto acc) {
  if (al_is_null(exps)) {
    const auto base = xa_obj_flatten_irs_rev(al_reverse(acc), nullptr);
    if (al_truthy(out_p)) {
      return xa_append_fast(base, xa_be_a64_tramp_shared_helpers());
    } else {
      return base;
    }
  } else {
    const auto d = al_head(exps);
    const auto flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
    const auto tir = xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(
      d,
      lib_pfx,
      tgt_desc,
      flbl,
      lib_p,
      lse_p,
      out_p
    );
    return xa_obj_a64_emit_tramps_indexed_loop(
      al_tail(exps),
      lib_pfx,
      tgt_desc,
      fn_lbl_map,
      lib_p,
      idx,
      lse_p,
      out_p,
      al_cons(xa_be_a64_leaf_tramp_td(d, flbl, idx, tir, tgt_desc), acc)
    );
  }
}

/// Emit AArch64 export-c trampolines, optionally replacing the entry with a verified leaf and outlining shared TC helpers.
[[nodiscard]] AlVal xa_obj_a64_emit_tramps_indexed(auto exps, auto lib_pfx, auto tgt_desc, auto fn_lbl_map, auto lib_p, auto idx, auto lse_p, auto acc) {
  return xa_obj_a64_emit_tramps_indexed_loop(
    exps,
    lib_pfx,
    tgt_desc,
    fn_lbl_map,
    lib_p,
    idx,
    lse_p,
    al_is_pair(exps),
    acc
  );
}

/// Preserve the general entry at call sites without matched AIR and MIR bodies.
[[nodiscard]] AlVal xa_obj_a64_emit_tramps_opts(auto exps, auto lib_pfx, auto tgt_desc, auto fn_lbl_map, auto lib_p, auto acc) {
  return xa_obj_a64_emit_tramps_indexed(
    exps,
    lib_pfx,
    tgt_desc,
    fn_lbl_map,
    lib_p,
    nullptr,
    ((!al_is_null(tgt_desc)) &&
      (al_equal(xa_tgt_os(tgt_desc), "darwin") || al_equal(xa_tgt_os(tgt_desc), "ios-sim"))),
    acc
  );
}

/// Emit AArch64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
[[nodiscard]] AlVal xa_obj_a64_emit_tramps(auto exps, auto lib_pfx, auto tgt_desc, auto fn_lbl_map, auto acc) {
  return xa_obj_a64_emit_tramps_opts(exps, lib_pfx, tgt_desc, fn_lbl_map, true, acc);
}

/// Report whether an AIR function list defines the routine named nm (used to detect the Apple pthread trampoline
/// placeholder that the runtime shaker kept because rt_pal_thread_spawn_tc is reachable).
[[nodiscard]] AlVal xa_obj_a64_has_fn_p(auto fns, auto nm) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_equal(xa_air_fn_name(al_head(fns)), nm)) {
    return true;
  } else {
    return xa_obj_a64_has_fn_p(al_tail(fns), nm);
  }
}

/// Apple and Android objects (pthread-p): replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
/// machine-level trampoline (x28/x27/x26 setup, terminated frame chain, [tc+192] release store, zero TPIDR_EL0 writes).
/// Returns (rt-fns . extra-tramp-ir); objects that never start a thread keep their runtime list and get no extra IR.
[[nodiscard]] AlVal xa_obj_a64_apple_pthread_swap(auto pthread_p, auto fns) {
  if (al_truthy(pthread_p) && al_truthy(xa_obj_a64_has_fn_p(fns, "rt_pal_pthread_trampoline"))) {
    return al_cons(xa_air_rt_pal_drop_fallback_tramp(fns, nullptr), xa_air_rt_pal_a64_pthread_tramp_ir());
  } else {
    return al_cons(fns, nullptr);
  }
}

/// x86-64 Android (tc-r15) objects: replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
/// machine-level tc-r15 trampoline (r15/r12/r13 setup, terminated frame, [tc+192] store, zero %gs/arch_prctl).
/// Returns (rt-fns . extra-tramp-ir); other x86-64 objects keep their runtime list unchanged and get no extra IR.
[[nodiscard]] AlVal xa_obj_x64_android_pthread_swap(auto android_p, auto fns) {
  if (al_truthy(android_p) && al_truthy(xa_obj_a64_has_fn_p(fns, "rt_pal_pthread_trampoline"))) {
    return al_cons(xa_air_rt_pal_drop_fallback_tramp(fns, nullptr), xa_air_rt_pal_x64_pthread_tramp_ir());
  } else {
    return al_cons(fns, nullptr);
  }
}

/// Add the runtime routines the Darwin C main (xa-be-a64-emit-darwin-main) calls beyond the stock --out-obj roots
/// (rt_sigaction_ign_pipe) to roots for Apple executables; libraries and non-Apple objects keep roots unchanged.
[[nodiscard]] AlVal xa_obj_a64_darwin_main_roots(auto apple_p, auto lib_p, auto roots) {
  if (al_truthy(apple_p) && (!al_truthy(lib_p))) {
    return al_cons("rt_sigaction_ign_pipe", roots);
  } else {
    return roots;
  }
}

/// Strip Linux-only rt_clone_thread (containing svc 0 and msr-tpidr) from xa-be-a64-tramp-core-ir on Apple targets.
[[nodiscard]] AlVal xa_obj_a64_strip_clone_loop(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ir), al_list(al_sym("lbl"), "rt_clone_thread"))) {
    return al_reverse(al_cons(al_list(al_sym("ret")), al_cons(al_list(al_sym("movn"), int64_t{0}, int64_t{0}, int64_t{0}), al_cons(al_list(al_sym("lbl"), "rt_clone_thread"), acc))));
  } else {
    return xa_obj_a64_strip_clone_loop(al_tail(ir), al_cons(al_head(ir), acc));
  }
}

/// Return shaken AArch64 object trampolines omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, and sandbox paths.
[[nodiscard]] AlVal xa_obj_a64_rt_tramps_shaken(auto strip_clone_p, auto ffi_p, auto uses_jit_p, auto gc_rt_p, auto ref_m, auto shani_p, auto crc32c_p, auto cpu_det_p) {
  const auto gc_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(gc_rt_p, [&]() -> AlVal { return xa_sb_has_p("rt_gc_entry", ref_m); });
    }
  );
  const auto tguard_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_tail_guard", ref_m),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_tail_guard_chk", ref_m);
        }
      );
    }
  );
  const auto cvec_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_call_clo_vec", ref_m); });
  const auto clone_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_clone_thread", ref_m); });
  const auto try_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_b_xa_try", ref_m),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_try_catch", ref_m);
        }
      );
    }
  );
  const auto catch_p = al_or(
    xa_sb_has_p("rt_catch_barrier", ref_m),
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_unwind_return", ref_m),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_bad_ret", ref_m);
        }
      );
    }
  );
  const auto sblj_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        try_p,
        [&]() -> AlVal {
          return al_or(
            ffi_p,
            [&]() -> AlVal {
              return al_or(
                xa_sb_has_p("rt_sb_longjmp", ref_m),
                [&]() -> AlVal {
                  return xa_sb_has_p("rt_jit_invoke_tramp", ref_m);
                }
              );
            }
          );
        }
      );
    }
  );
  return xa_append_fast(
    xa_be_a64_tramp_core_ir_shaken(gc_p, tguard_p, cvec_p, clone_p, strip_clone_p),
    xa_append_fast(
      [&]() -> AlVal {
        if (al_truthy(try_p)) {
          return xa_be_a64_tramp_try_ir_opts(ffi_p);
        } else if (al_truthy(catch_p)) {
          return xa_be_a64_tramp_catch_only_ir();
        } else {
          return nullptr;
        }
      }(),
      al_if(al_truthy(uses_jit_p), [&]() { return xa_be_a64_tramp_sb_ir_opts_cpu(shani_p, crc32c_p, cpu_det_p); }, [&]() { return xa_be_a64_tramp_sb_raw_ir(sblj_p, shani_p, crc32c_p, cpu_det_p); })
    )
  );
}

/// Return AArch64 runtime trampolines without Linux `_start`, omitting unused SHA-256, CRC32C, and CPU-detect leaves.
[[nodiscard]] AlVal xa_obj_a64_rt_tramps_opts(auto strip_clone_p, auto ffi_p, auto shani_p, auto crc32c_p, auto cpu_det_p) {
  const auto core = al_if(al_truthy(strip_clone_p), [&]() { return xa_obj_a64_strip_clone_loop(xa_be_a64_tramp_core_ir(), nullptr); }, [&]() { return xa_be_a64_tramp_core_ir(); });
  return xa_append_fast(
    core,
    xa_append_fast(
      xa_be_a64_tramp_try_ir_opts(ffi_p),
      xa_be_a64_tramp_sb_ir_opts_cpu(shani_p, crc32c_p, cpu_det_p)
    )
  );
}

/// Return AArch64 runtime trampolines without Linux _start; strip-clone-p (Apple, Android) replaces rt_clone_thread with
/// a -1 stub (zero svc on Apple, no TPIDR_EL0 write on Android). ffi-p selects the try trampoline that also unwinds
/// c-str FFI buffers when a try catches a trap.
[[nodiscard]] AlVal xa_obj_a64_rt_tramps(auto strip_clone_p, auto ffi_p) {
  return xa_obj_a64_rt_tramps_opts(strip_clone_p, ffi_p, true, true, true);
}

/// Convert frozen callback param descriptors `(name ty)` to dotted `(name . ty)` pairs for x86-64 trampolines.
[[nodiscard]] AlVal xa_obj_norm_cb_params_loop(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto pair = [&]() -> AlVal {
      if (!al_is_pair(p)) {
        return al_cons("a", p);
      } else if (al_is_pair(al_tail(p)) && al_is_null(al_tail(al_tail(p)))) {
        return al_cons(al_head(p), al_head(al_tail(p)));
      } else {
        return p;
      }
    }();
    return xa_obj_norm_cb_params_loop(al_tail(ps), al_cons(pair, acc));
  }
}

/// Normalize frozen `xa-ffi-collect-callbacks` descriptors so `xa-be-x64-emit-callback-tramps` receives `(name . ty)` params.
[[nodiscard]] AlVal xa_obj_norm_cbs_for_x64_loop(auto cbs, auto acc) {
  if (al_is_null(cbs)) {
    return al_reverse(acc);
  } else {
    const auto cb = al_head(cbs);
    return xa_obj_norm_cbs_for_x64_loop(
      al_tail(cbs),
      al_cons(al_list(
        al_nth(int64_t{0}, cb),
        al_nth(int64_t{1}, cb),
        xa_obj_norm_cb_params_loop(al_nth(int64_t{2}, cb), nullptr),
        al_nth(int64_t{3}, cb)
      ), acc)
    );
  }
}

/// Return t when a standalone (non --lib) object defines export-c or ffi-callback entries needing the main-TC anchor.
[[nodiscard]] AlVal xa_obj_sa_anchor_p(auto lib_p, auto exps, auto cbs) {
  return ((!al_truthy(lib_p)) && (al_is_pair(exps) || al_is_pair(cbs)));
}

/// Return ir with the instruction list ins spliced right after the first instruction equal to pat (error if absent).
[[nodiscard]] AlVal xa_obj_ir_insert_after(auto ir, auto pat, auto ins, auto acc) {
  if (al_is_null(ir)) {
    throw std::runtime_error(al_str("xa-obj-ir-insert-after: anchor instruction not found"));
  } else if (al_equal(al_head(ir), pat)) {
    return xa_rev_prepend(al_cons(al_head(ir), acc), xa_append_fast(ins, al_tail(ir)));
  } else {
    return xa_obj_ir_insert_after(al_tail(ir), pat, ins, al_cons(al_head(ir), acc));
  }
}

/// Emit minimal standalone `rt_lib_enter` stub for x86-64 non-`--lib` objects that define export-c or callback entries.
/// Delegates tc-r15/Win64 and SysV stubs to `xa_be_x64.aln` helpers.
[[nodiscard]] AlVal xa_obj_x64_standalone_cb_enter_ir(auto tc_r15_p) {
  if (al_truthy(tc_r15_p)) {
    return xa_be_x64_standalone_cb_enter_tcr15_ir();
  } else {
    return xa_be_x64_standalone_cb_enter_sysv_ir();
  }
}

/// Zero-initialized 8-byte-aligned standalone main-TC anchor and live-thread list slots (x86-64 IR data forms).
[[nodiscard]] AlVal xa_obj_x64_sa_anchor_data() {
  return al_list(
    al_list(int64_t{50}),
    al_list(int64_t{0}, "rt_sa_main_tc"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_sa_main_sp_hi"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_sa_thr_lock"),
    al_list(int64_t{46}, int64_t{0}),
    al_list(int64_t{0}, "rt_sa_thr_head"),
    al_list(int64_t{46}, int64_t{0})
  );
}

/// Zero-initialized 8-byte-aligned standalone main-TC anchor slots (AArch64 data forms).
[[nodiscard]] AlVal xa_obj_a64_sa_anchor_data() {
  return al_list(
    al_list(al_sym("align8")),
    al_list(al_sym("lbl"), "rt_sa_main_tc"),
    al_list(al_sym("u64"), int64_t{0}),
    al_list(al_sym("lbl"), "rt_sa_main_sp_hi"),
    al_list(al_sym("u64"), int64_t{0})
  );
}

/// Register the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and the C main frame rsp right after rt_init_main_tc.
[[nodiscard]] AlVal xa_obj_x64_sa_anchor_main(auto main_ir, auto tc_r15_p) {
  return xa_obj_ir_insert_after(
    main_ir,
    al_list(int64_t{9}, "rt_init_main_tc"),
    xa_be_x64_sa_anchor_ins(tc_r15_p),
    nullptr
  );
}

/// Register the main TC (x28) and the C main frame sp as the standalone anchor right after rt_init_main_tc (AArch64).
[[nodiscard]] AlVal xa_obj_a64_sa_anchor_main(auto main_ir) {
  return xa_obj_ir_insert_after(
    main_ir,
    al_list(al_sym("bl"), "rt_init_main_tc"),
    al_list(
      al_list(al_sym("adr-str-x"), int64_t{28}, int64_t{16}, "rt_sa_main_tc"),
      al_list(al_sym("add-i"), int64_t{17}, int64_t{31}, int64_t{0}),
      al_list(al_sym("adr-str-x"), int64_t{17}, int64_t{16}, "rt_sa_main_sp_hi")
    ),
    nullptr
  );
}

/// Collect distinct `rt_*` symbol references from an x86-64 IR list (call/jmp/jcc/rip-rel operands).
// local
[[nodiscard]] AlVal xa_obj_x64_ir_rt_refs(auto insts, auto seen, auto acc) {
  if (al_is_null(insts)) {
    return al_cons(seen, acc);
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    const auto lbl = [&]() -> AlVal {
      if ((op == int64_t{7}) || (op == int64_t{9}) || (op == int64_t{17})) {
        return al_nth(int64_t{1}, ins);
      } else if ((op == int64_t{5}) || (op == int64_t{15}) || (op == int64_t{16})) {
        return al_nth(int64_t{2}, ins);
      } else {
        return nullptr;
      }
    }();
    if (al_is_str(lbl) && al_string_eq_at(lbl, int64_t{0}, "rt_") && al_is_null(al_get(seen, lbl))) {
      return xa_obj_x64_ir_rt_refs(al_tail(insts), al_put(seen, lbl, true), al_cons(lbl, acc));
    } else {
      return xa_obj_x64_ir_rt_refs(al_tail(insts), seen, acc);
    }
  }
}

/// Collect distinct `rt_*` symbol references across a list of x86-64 IR lists.
// local
[[nodiscard]] AlVal xa_obj_x64_irs_rt_refs(auto irs, auto seen, auto acc) {
  if (al_is_null(irs)) {
    return acc;
  } else {
    const auto r = xa_obj_x64_ir_rt_refs(al_head(irs), seen, acc);
    return xa_obj_x64_irs_rt_refs(al_tail(irs), al_head(r), al_tail(r));
  }
}

/// Collect distinct `rt_*` symbol references from an AArch64 IR instruction list (inspecting every string operand).
// local
[[nodiscard]] AlVal xa_obj_a64_form_rt_refs(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(seen, acc);
  } else {
    const auto a = al_head(xs);
    if (al_is_str(a) && al_string_eq_at(a, int64_t{0}, "rt_") && al_is_null(al_get(seen, a))) {
      return xa_obj_a64_form_rt_refs(al_tail(xs), al_put(seen, a, true), al_cons(a, acc));
    } else {
      return xa_obj_a64_form_rt_refs(al_tail(xs), seen, acc);
    }
  }
}

/// Scan one AArch64 IR list for `rt_*` symbol references, skipping `(lbl ...)` definitions.
// local
[[nodiscard]] AlVal xa_obj_a64_ir_rt_refs(auto forms, auto seen, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(seen, acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && (!(al_eq(al_head(f), al_sym("lbl"))))) {
      const auto r = xa_obj_a64_form_rt_refs(al_tail(f), seen, acc);
      return xa_obj_a64_ir_rt_refs(al_tail(forms), al_head(r), al_tail(r));
    } else {
      return xa_obj_a64_ir_rt_refs(al_tail(forms), seen, acc);
    }
  }
}

/// Collect distinct `rt_*` symbol references across a list of AArch64 IR lists.
// local
[[nodiscard]] AlVal xa_obj_a64_irs_rt_refs(auto irs, auto seen, auto acc) {
  if (al_is_null(irs)) {
    return acc;
  } else {
    const auto r = xa_obj_a64_ir_rt_refs(al_head(irs), seen, acc);
    return xa_obj_a64_irs_rt_refs(al_tail(irs), al_head(r), al_tail(r));
  }
}

/// Collect external runtime references from user and runtime modules for conditional x86-64 leaf emission.
// local
[[nodiscard]] AlVal xa_obj_x64_rt_refs(auto lmod, auto rt_mod) {
  return xa_air_rt_shake_scan_mod_fns(
    xa_air_mod_funcs(rt_mod),
    xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), nullptr)
  );
}

/// Accumulate `(all-val-p . ffi-flt-p)` flags from one FFI type descriptor `ty`.
// local
[[nodiscard]] AlVal xa_obj_ffi_ty_step(auto ty, auto st) {
  const auto s = al_if(al_is_str(ty), [&]() { return ty; }, [&]() { return al_str(ty); });
  if (al_equal(s, "val") || al_equal(s, "any")) {
    return al_cons(true, true);
  } else if (al_equal(s, "f64") || al_equal(s, "f32")) {
    return al_cons(al_head(st), true);
  } else {
    return st;
  }
}

/// Scan an FFI param list `((name . ty) ...)` or `((name ty) ...)` for raw `val` or float types.
// local
[[nodiscard]] AlVal xa_obj_ffi_params_flags(auto ps, auto st) {
  if (al_is_null(ps)) {
    return st;
  } else {
    const auto p = al_head(ps);
    const auto ty = [&]() -> AlVal {
      if (!al_is_pair(p)) {
        return p;
      } else if (al_is_pair(al_tail(p)) && al_is_null(al_tail(al_tail(p)))) {
        return al_head(al_tail(p));
      } else {
        return al_tail(p);
      }
    }();
    return xa_obj_ffi_params_flags(al_tail(ps), xa_obj_ffi_ty_step(ty, st));
  }
}

/// Scan `export-c`, `extern-c`, and `ffi-callback` boundaries for raw `val` or float inputs entering Alien code.
// local
[[nodiscard]] AlVal xa_obj_ffi_exps_flags(auto exps, auto st) {
  if (al_is_null(exps)) {
    return st;
  } else {
    return xa_obj_ffi_exps_flags(
      al_tail(exps),
      xa_obj_ffi_params_flags(xa_ffi_exp_params(al_head(exps)), st)
    );
  }
}

/// Scan `extern-c` return types for raw `val` or float values produced by foreign C functions.
// local
[[nodiscard]] AlVal xa_obj_ffi_exts_flags(auto exts, auto st) {
  if (al_is_null(exts)) {
    return st;
  } else {
    return xa_obj_ffi_exts_flags(
      al_tail(exts),
      xa_obj_ffi_ty_step(xa_ffi_ext_ret(al_head(exts)), st)
    );
  }
}

/// Scan `ffi-callback` parameter lists for raw `val` or float values passed in by foreign C callers.
// local
[[nodiscard]] AlVal xa_obj_ffi_cbs_flags(auto cbs, auto st) {
  if (al_is_null(cbs)) {
    return st;
  } else {
    return xa_obj_ffi_cbs_flags(
      al_tail(cbs),
      xa_obj_ffi_params_flags(al_nth(int64_t{2}, al_head(cbs)), st)
    );
  }
}

/// Return `(all-val-p . ffi-flt-p)` across all FFI entry boundaries (`exps`, `exts`, `cbs`).
// local
[[nodiscard]] AlVal xa_obj_ffi_ty_flags(auto exps, auto exts, auto cbs) {
  return xa_obj_ffi_cbs_flags(
    cbs,
    xa_obj_ffi_exts_flags(exts, xa_obj_ffi_exps_flags(exps, al_cons(nullptr, nullptr)))
  );
}

/// Insert every string operand of list `xs` into reference map `m`.
// local
[[nodiscard]] AlVal xa_obj_add_str_ops(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto a = al_head(xs);
    return xa_obj_add_str_ops(
      al_tail(xs),
      al_if(al_is_str(a), [&]() { return xa_sb_put(a, true, m); }, [&]() { return m; })
    );
  }
}

/// Collect all string label references from normalized x86-64 IR `insts` (skipping label definitions and raw byte/data payloads).
// local
[[nodiscard]] AlVal xa_obj_x64_collect_ref_lbls(auto insts, auto m) {
  if (al_is_null(insts)) {
    return m;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if (al_eq(op, int64_t{0}) ||
      al_eq(op, al_sym("label")) ||
      al_eq(op, int64_t{46}) ||
      al_eq(op, int64_t{48}) ||
      al_eq(op, int64_t{49}) ||
      al_eq(op, int64_t{50}) ||
      al_eq(op, int64_t{51})) {
      return xa_obj_x64_collect_ref_lbls(al_tail(insts), m);
    } else if (al_is_pair(ins)) {
      return xa_obj_x64_collect_ref_lbls(al_tail(insts), xa_obj_add_str_ops(al_tail(ins), m));
    } else {
      return xa_obj_x64_collect_ref_lbls(al_tail(insts), m);
    }
  }
}

/// Collect all string label references across a list of x86-64 IR lists.
// local
[[nodiscard]] AlVal xa_obj_x64_irs_collect_ref_lbls(auto irs, auto m) {
  if (al_is_null(irs)) {
    return m;
  } else {
    return xa_obj_x64_irs_collect_ref_lbls(
      al_tail(irs),
      xa_obj_x64_collect_ref_lbls(al_head(irs), m)
    );
  }
}

/// Collect all string label references from AArch64 IR or data forms (skipping `lbl`/`bytes`/`u64`/`zeros`/`align*`).
// local
[[nodiscard]] AlVal xa_obj_a64_collect_ref_lbls(auto forms, auto m) {
  if (al_is_null(forms)) {
    return m;
  } else {
    const auto f = al_head(forms);
    const auto op = al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("lbl")) ||
      al_eq(op, al_sym("bytes")) ||
      al_eq(op, al_sym("u64")) ||
      al_eq(op, al_sym("zeros")) ||
      al_eq(op, al_sym("align8")) ||
      al_eq(op, al_sym("align16"))) {
      return xa_obj_a64_collect_ref_lbls(al_tail(forms), m);
    } else if (al_is_pair(f)) {
      return xa_obj_a64_collect_ref_lbls(al_tail(forms), xa_obj_add_str_ops(al_tail(f), m));
    } else {
      return xa_obj_a64_collect_ref_lbls(al_tail(forms), m);
    }
  }
}

/// Collect all string label references across a list of AArch64 IR lists.
// local
[[nodiscard]] AlVal xa_obj_a64_irs_collect_ref_lbls(auto irs, auto m) {
  if (al_is_null(irs)) {
    return m;
  } else {
    return xa_obj_a64_irs_collect_ref_lbls(
      al_tail(irs),
      xa_obj_a64_collect_ref_lbls(al_head(irs), m)
    );
  }
}

/// Shake normalized x86-64 PAL `.data` directives down to blocks whose label is referenced in `live-lbls`.
// local
[[nodiscard]] AlVal xa_obj_x64_shake_pal_data(auto xs, auto live_lbls, auto keep, auto pend_align, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    const auto op = al_if(al_is_pair(it), [&]() { return al_head(it); }, [&]() { return int64_t{-1}; });
    if (al_eq(op, int64_t{50}) || al_eq(op, int64_t{51})) {
      return xa_obj_x64_shake_pal_data(al_tail(xs), live_lbls, keep, it, acc);
    } else if (al_eq(op, int64_t{0}) || al_eq(op, al_sym("label"))) {
      if (al_truthy(xa_sb_has_p(al_nth(int64_t{1}, it), live_lbls))) {
        const auto a1 = al_if(al_is_null(pend_align), [&]() { return acc; }, [&]() { return al_cons(pend_align, acc); });
        return xa_obj_x64_shake_pal_data(al_tail(xs), live_lbls, true, nullptr, al_cons(it, a1));
      } else {
        return xa_obj_x64_shake_pal_data(al_tail(xs), live_lbls, nullptr, nullptr, acc);
      }
    } else if (al_truthy(keep)) {
      return xa_obj_x64_shake_pal_data(al_tail(xs), live_lbls, true, pend_align, al_cons(it, acc));
    } else {
      return xa_obj_x64_shake_pal_data(al_tail(xs), live_lbls, nullptr, pend_align, acc);
    }
  }
}

/// True when an AArch64 runtime `.data` label is pinned or referenced in `live-lbls`.
// local
[[nodiscard]] AlVal xa_obj_a64_rt_data_keep_p(auto nm, auto live_lbls) {
  return al_or(
    xa_sb_has_p(nm, live_lbls),
    [&]() -> AlVal {
      return (al_string_eq_at(nm, int64_t{0}, "rt_clo_") ||
        al_string_eq_at(nm, int64_t{0}, "rt_jsym_") ||
        al_equal(nm, "rt_jit_symtab") ||
        al_equal(nm, "rt_jit_symtab_end"));
    }
  );
}

/// Shake AArch64 runtime `.data` + PAL `.data` forms by `live-lbls`, preserving GC root and core scalar spans.
// local
[[nodiscard]] AlVal xa_obj_a64_shake_rt_data_loop(auto xs, auto live_lbls, auto pin, auto keep, auto pend_align, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(xs);
    const auto op = al_if(al_is_pair(it), [&]() { return al_head(it); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("align8")) || al_eq(op, al_sym("align16"))) {
      return xa_obj_a64_shake_rt_data_loop(al_tail(xs), live_lbls, pin, keep, it, acc);
    } else if (al_eq(op, al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, it);
      const auto acc_a = al_if(al_is_null(pend_align), [&]() { return acc; }, [&]() { return al_cons(pend_align, acc); });
      if (al_eq(pin, al_sym("roots"))) {
        if (al_equal(nm, "rt_static_roots_end")) {
          return xa_obj_a64_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            nullptr,
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        } else {
          return xa_obj_a64_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            al_sym("roots"),
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        }
      } else if (al_eq(pin, al_sym("semi"))) {
        if (al_equal(nm, "rt_semi_size")) {
          return xa_obj_a64_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            nullptr,
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        } else {
          return xa_obj_a64_shake_rt_data_loop(
            al_tail(xs),
            live_lbls,
            al_sym("semi"),
            true,
            nullptr,
            al_cons(it, acc_a)
          );
        }
      } else if (al_equal(nm, "a64_static_roots_start") || al_equal(nm, "rt_static_roots_start")) {
        return xa_obj_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          al_sym("roots"),
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else if (al_equal(nm, "rt_cli_argc")) {
        return xa_obj_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          al_sym("semi"),
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else if (al_truthy(xa_obj_a64_rt_data_keep_p(nm, live_lbls))) {
        return xa_obj_a64_shake_rt_data_loop(
          al_tail(xs),
          live_lbls,
          nullptr,
          true,
          nullptr,
          al_cons(it, acc_a)
        );
      } else {
        return xa_obj_a64_shake_rt_data_loop(al_tail(xs), live_lbls, nullptr, nullptr, nullptr, acc);
      }
    } else if (al_truthy(keep)) {
      return xa_obj_a64_shake_rt_data_loop(
        al_tail(xs),
        live_lbls,
        pin,
        true,
        pend_align,
        al_cons(it, acc)
      );
    } else {
      return xa_obj_a64_shake_rt_data_loop(al_tail(xs), live_lbls, pin, nullptr, pend_align, acc);
    }
  }
}

/// Emit 1-instruction x86-64 jump stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
// local
[[nodiscard]] AlVal xa_obj_x64_compact_stubs_live(auto alts, auto rt_fns, auto ref_m, auto seen, auto acc) {
  if (al_is_null(alts)) {
    return al_reverse(acc);
  } else {
    const auto edge = al_head(alts);
    const auto orig = al_head(edge);
    const auto alt = al_tail(edge);
    const auto emit_p = al_and(
      (!(al_truthy(xa_sb_has_p(orig, seen)))),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(orig, ref_m),
          [&]() -> AlVal {
            return al_and(
              xa_obj_a64_has_fn_p(rt_fns, alt),
              [&]() -> AlVal {
                return (!(al_truthy(xa_obj_a64_has_fn_p(rt_fns, orig))));
              }
            );
          }
        );
      }
    );
    const auto next = al_if(al_truthy(emit_p), [&]() { return xa_asm(acc, label(orig), jmp(alt)); }, [&]() { return acc; });
    const auto seen1 = al_if(al_truthy(emit_p), [&]() { return xa_sb_put(orig, true, seen); }, [&]() { return seen; });
    return xa_obj_x64_compact_stubs_live(al_tail(alts), rt_fns, ref_m, seen1, next);
  }
}

/// Emit 1-instruction AArch64 branch stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
// local
[[nodiscard]] AlVal xa_obj_a64_compact_stubs_live(auto alts, auto rt_fns, auto ref_m, auto seen, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    const auto edge = al_head(alts);
    const auto orig = al_head(edge);
    const auto alt = al_tail(edge);
    const auto emit_p = al_and(
      (!(al_truthy(xa_sb_has_p(orig, seen)))),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(orig, ref_m),
          [&]() -> AlVal {
            return al_and(
              xa_obj_a64_has_fn_p(rt_fns, alt),
              [&]() -> AlVal {
                return (!(al_truthy(xa_obj_a64_has_fn_p(rt_fns, orig))));
              }
            );
          }
        );
      }
    );
    const auto next = al_if(al_truthy(emit_p), [&]() { return al_cons(al_list(al_sym("lbl"), orig), al_cons(al_list(al_sym("b"), alt), acc)); }, [&]() { return acc; });
    const auto seen1 = al_if(al_truthy(emit_p), [&]() { return xa_sb_put(orig, true, seen); }, [&]() { return seen; });
    return xa_obj_a64_compact_stubs_live(al_tail(alts), rt_fns, ref_m, seen1, next);
  }
}

/// True when any `(impl ...)` arm in `arms` names `"static"` (differs between static ELF and Linux .o).
// local
[[nodiscard]] AlVal xa_obj_x64_impl_static_arm_p(auto arms) {
  if (al_is_null(arms)) {
    return nullptr;
  } else if (al_is_pair(al_head(arms)) &&
    al_is_sym(al_head(al_head(arms))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(arms)))), "static")) {
    return true;
  } else {
    return xa_obj_x64_impl_static_arm_p(al_tail(arms));
  }
}

/// True when raw routine S-expression stack `stk` contains any `(impl ... (static ...))` arm.
// local
[[nodiscard]] AlVal xa_obj_x64_has_static_impl_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_obj_x64_has_static_impl_p(rem);
    } else if (al_is_sym(al_head(x)) &&
      al_equal(al_string_downcase(al_str(al_head(x))), "impl") &&
      al_truthy(xa_obj_x64_impl_static_arm_p(al_tail(x)))) {
      return true;
    } else {
      return xa_obj_x64_has_static_impl_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    }
  }
}

/// Partition shaken raw routines into template-linkable start offsets (no `(static ...)` impl arm) and live forms.
// local
[[nodiscard]] AlVal xa_obj_x64_split_tmpl_rforms(auto rforms, auto tmpl, auto cmod, auto kept_m, auto tmpl_rev, auto live_rev) {
  if (al_is_null(rforms)) {
    return al_list(kept_m, al_reverse(tmpl_rev), al_reverse(live_rev));
  } else {
    const auto f = al_head(rforms);
    const auto nm = xa_air_rt_routine_name(f);
    const auto km1 = xa_sb_put(nm, true, kept_m);
    const auto st = al_if(al_truthy(xa_obj_x64_has_static_impl_p(al_list(f))), [&]() { return nullptr; }, [&]() { return xa_air_m4b_tmpl_find(tmpl, nm, cmod); });
    if (!al_is_null(st)) {
      return xa_obj_x64_split_tmpl_rforms(
        al_tail(rforms),
        tmpl,
        cmod,
        km1,
        al_cons(st, tmpl_rev),
        live_rev
      );
    } else {
      return xa_obj_x64_split_tmpl_rforms(
        al_tail(rforms),
        tmpl,
        cmod,
        km1,
        tmpl_rev,
        al_cons(f, live_rev)
      );
    }
  }
}

/// Collect all label strings referenced by deferred rel32 entries in a template code accumulator `cacc`.
// local
[[nodiscard]] AlVal xa_obj_x64_cacc_ref_lbls(auto cacc, auto m) {
  if (al_is_null(cacc)) {
    return m;
  } else {
    const auto el = al_head(cacc);
    return xa_obj_x64_cacc_ref_lbls(
      al_tail(cacc),
      al_if(al_is_pair(el), [&]() { return al_put(m, al_head(el), true); }, [&]() { return m; })
    );
  }
}

/// Scan forward template code accumulator `cacc` for undefined external symbol references not in `def-m`.
// local
[[nodiscard]] AlVal xa_obj_x64_cacc_collect_exts(auto cacc, auto def_m, auto seen, auto acc) {
  if (al_is_null(cacc)) {
    return al_reverse(acc);
  } else {
    const auto el = al_head(cacc);
    if (al_is_pair(el) &&
      al_is_str(al_head(el)) &&
      al_is_null(al_get(def_m, al_head(el))) &&
      al_is_null(al_get(seen, al_head(el)))) {
      return xa_obj_x64_cacc_collect_exts(
        al_tail(cacc),
        def_m,
        al_put(seen, al_head(el), true),
        al_cons(al_head(el), acc)
      );
    } else {
      return xa_obj_x64_cacc_collect_exts(al_tail(cacc), def_m, seen, acc);
    }
  }
}

/// Check template-defined labels `sdefs` (`(lbl . off)`) against exported symbol watch set `watch`.
// local
[[nodiscard]] AlVal xa_obj_x64_sdefs_check_dup(auto sdefs, auto watch, auto seen) {
  if (al_is_null(sdefs)) {
    return seen;
  } else {
    const auto lbl = al_head(al_head(sdefs));
    if (al_has(watch, lbl)) {
      if (al_has(seen, lbl)) {
        throw std::runtime_error(al_str(al_cat("FFI error: exported symbol ", al_cat(al_str(lbl), " collides with an internal symbol"))));
      } else {
        return xa_obj_x64_sdefs_check_dup(al_tail(sdefs), watch, al_put(seen, lbl, true));
      }
    } else {
      return xa_obj_x64_sdefs_check_dup(al_tail(sdefs), watch, seen);
    }
  }
}

/// Insert all labels defined in template `sdefs` (`(lbl . off)`) into defined-label map `m`.
// local
[[nodiscard]] AlVal xa_obj_x64_sdefs_add_defs(auto sdefs, auto m) {
  if (al_is_null(sdefs)) {
    return m;
  } else {
    return xa_obj_x64_sdefs_add_defs(al_tail(sdefs), al_put(m, al_head(al_head(sdefs)), true));
  }
}

/// Emit compact forwarding stubs using O(1) kept-name membership map `kept-m`.
// local
[[nodiscard]] AlVal xa_obj_x64_compact_stubs_live_m(auto alts, auto kept_m, auto ref_m, auto seen, auto acc) {
  if (al_is_null(alts)) {
    return al_reverse(acc);
  } else {
    const auto edge = al_head(alts);
    const auto orig = al_head(edge);
    const auto alt = al_tail(edge);
    const auto emit_p = al_and(
      (!(al_truthy(xa_sb_has_p(orig, seen)))),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(orig, ref_m),
          [&]() -> AlVal {
            return al_and(
              xa_sb_has_p(alt, kept_m),
              [&]() -> AlVal {
                return (!(al_truthy(xa_sb_has_p(orig, kept_m))));
              }
            );
          }
        );
      }
    );
    const auto next = al_if(al_truthy(emit_p), [&]() { return al_cons(al_list(int64_t{7}, alt), al_cons(al_list(int64_t{0}, orig), acc)); }, [&]() { return acc; });
    const auto seen1 = al_if(al_truthy(emit_p), [&]() { return xa_sb_put(orig, true, seen); }, [&]() { return seen; });
    return xa_obj_x64_compact_stubs_live_m(al_tail(alts), kept_m, ref_m, seen1, next);
  }
}

/// Shift forward-ordered template definitions `sdefs` by `base`, checking duplicates in `text-m`.
// local
[[nodiscard]] AlVal xa_obj_x64_shift_sdefs(auto sdefs, auto base, auto text_m, auto ord_rev) {
  if (al_is_null(sdefs)) {
    return al_cons(text_m, al_reverse(ord_rev));
  } else {
    const auto p = al_head(sdefs);
    const auto lbl = al_head(p);
    const auto off = al_fx_add(base, al_tail(p));
    if (al_has(text_m, lbl)) {
      throw std::runtime_error(al_str(al_cat("xa-emit-x64-obj-bundle: duplicate label definition: ", al_str(lbl))));
    } else {
      return xa_obj_x64_shift_sdefs(
        al_tail(sdefs),
        base,
        al_put(text_m, lbl, off),
        al_cons(al_cons(lbl, off), ord_rev)
      );
    }
  }
}

/// Append forward-ordered template chunks `cacc` at `base`, patching intra-.text rel32s and recording cross-section relocs.
// local
[[nodiscard]] AlVal xa_obj_x64_emit_tmpl_cacc(auto cacc, auto base, auto text_m, auto data_m, auto bss_m, auto ext_m, auto bytes_acc, auto rels_rev) {
  if (al_is_null(cacc)) {
    return al_cons(bytes_acc, al_reverse(rels_rev));
  } else {
    const auto el = al_head(cacc);
    if (al_is_pair(el)) {
      const auto lbl = al_head(el);
      const auto abs_next = al_fx_add(base, al_tail(el));
      const auto patch_off = al_fx_sub(abs_next, int64_t{4});
      if (al_has(text_m, lbl)) {
        return xa_obj_x64_emit_tmpl_cacc(
          al_tail(cacc),
          base,
          text_m,
          data_m,
          bss_m,
          ext_m,
          al_cons(xa_pk_u32(al_fx_sub(al_get(text_m, lbl), abs_next)), bytes_acc),
          rels_rev
        );
      } else {
        const auto skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
        const auto rk = (al_eq(skind, al_sym("ext")) ? al_sym("x64-plt32") : al_sym("x64-pc32"));
        return xa_obj_x64_emit_tmpl_cacc(
          al_tail(cacc),
          base,
          text_m,
          data_m,
          bss_m,
          ext_m,
          al_cons(xa_pk_u32(int64_t{0}), bytes_acc),
          al_cons(al_list(patch_off, rk, skind, lbl, int64_t{0}, abs_next), rels_rev)
        );
      }
    } else {
      return xa_obj_x64_emit_tmpl_cacc(
        al_tail(cacc),
        base,
        text_m,
        data_m,
        bss_m,
        ext_m,
        al_cons(el, bytes_acc),
        rels_rev
      );
    }
  }
}

/// Assemble a Linux x86-64 ELF64 ObjBundle splicing preassembled runtime template chunks at the end of `.text`.
// local
[[nodiscard]] AlVal xa_obj_x64_emit_bundle_with_tmpl(auto code_insts, auto data_insts, auto bss_size, auto global_defs, auto ext_syms, auto opts, auto rt_pos, auto rt_sdefs, auto rt_cacc) {
  const auto ncode = al_nth(int64_t{2}, xa_relax_code_chunk(xa_norm_insts(code_insts), int64_t{0}, int64_t{0}, nullptr));
  const auto ndata = xa_norm_insts(data_insts);
  const auto cp1 = xa_obj_x64_pass1(ncode, int64_t{0}, AlMap{}, nullptr);
  const auto text_sz0 = al_nth(int64_t{0}, cp1);
  const auto rt_pad = xa_align32_pad(text_sz0);
  const auto rt_base = al_fx_add(text_sz0, rt_pad);
  const auto text_sz = al_fx_add(rt_base, rt_pos);
  const auto shifted = xa_obj_x64_shift_sdefs(al_reverse(rt_sdefs), rt_base, al_nth(int64_t{1}, cp1), nullptr);
  const auto text_m = al_head(shifted);
  const auto text_ord = xa_append_fast(al_nth(int64_t{2}, cp1), al_tail(shifted));
  const auto dp1 = xa_obj_x64_pass1(ndata, int64_t{0}, AlMap{}, nullptr);
  const auto data_sz = al_nth(int64_t{0}, dp1);
  const auto data_m = al_nth(int64_t{1}, dp1);
  const auto data_ord = al_nth(int64_t{2}, dp1);
  const auto bss_pairs0 = xa_obj_x64_opt_get(opts, al_sym("bss-labels"), nullptr);
  const auto bss_pairs = al_if(al_is_null(al_assoc("xa_bss_base", bss_pairs0)), [&]() { return al_cons(al_cons("xa_bss_base", int64_t{0}), bss_pairs0); }, [&]() { return bss_pairs0; });
  const auto bss_r = xa_obj_x64_index_bss(bss_pairs, AlMap{}, nullptr);
  const auto rt_bss_labels = xa_obj_x64_opt_get(opts, al_sym("rt-bss-labels"), nullptr);
  const auto bss_m = xa_rt_bss_bind_labels(rt_bss_labels, int64_t{0}, al_head(bss_r));
  const auto bss_syms = xa_append_fast(
    al_tail(bss_r),
    xa_obj_x64_mk_sec_syms(rt_bss_labels, al_sym("bss"), bss_size, al_sym("obj"), nullptr)
  );
  const auto ext_m = xa_obj_x64_str_set(ext_syms, AlMap{});
  const auto text_syms = xa_obj_x64_mk_sec_syms(text_ord, al_sym("text"), text_sz, al_sym("func"), nullptr);
  const auto data_syms = xa_obj_x64_mk_sec_syms(data_ord, al_sym("data"), data_sz, al_sym("obj"), nullptr);
  const auto local_defs = al_append(text_syms, al_append(data_syms, bss_syms));
  const auto sym_m = xa_obj_x64_sym_map(local_defs, AlMap{});
  const auto gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, nullptr);
  const auto cp2 = xa_obj_x64_pass2_code(ncode, int64_t{0}, text_m, data_m, bss_m, ext_m, nullptr, nullptr);
  const auto tp2 = xa_obj_x64_emit_tmpl_cacc(
    al_reverse(rt_cacc),
    rt_base,
    text_m,
    data_m,
    bss_m,
    ext_m,
    xa_push_nops(rt_pad, al_head(cp2)),
    nullptr
  );
  const auto text_bytes = xa_obj_chunks_str(al_head(tp2));
  [[maybe_unused]] const auto _tchk = [&]() -> AlVal {
    if (al_len(text_bytes) == text_sz) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-obj-x64-emit-bundle-with-tmpl: text size mismatch: ", al_cat(al_str(al_len(text_bytes)), al_cat(" vs ", al_str(text_sz))))));
    }
  }();
  const auto dp2 = xa_obj_x64_pass2_data(ndata, int64_t{0}, text_m, data_m, bss_m, ext_m, nullptr, nullptr);
  const auto data_bytes = xa_obj_chunks_str(al_head(dp2));
  [[maybe_unused]] const auto _dchk = [&]() -> AlVal {
    if (al_len(data_bytes) == data_sz) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("xa-obj-x64-emit-bundle-with-tmpl: data size mismatch: ", al_cat(al_str(al_len(data_bytes)), al_cat(" vs ", al_str(data_sz))))));
    }
  }();
  const auto tmap = xa_obj_map_num_trelocs(
    xa_append_fast(al_tail(cp2), al_tail(tp2)),
    text_m,
    data_m,
    AlMap{},
    nullptr,
    nullptr
  );
  const auto dmap = xa_obj_map_num_drelocs(
    al_tail(dp2),
    text_m,
    data_m,
    al_nth(int64_t{2}, tmap),
    al_nth(int64_t{1}, tmap),
    nullptr
  );
  const auto local_defs_all = xa_append_fast(local_defs, al_reverse(al_nth(int64_t{1}, dmap)));
  const auto lib_p = xa_obj_x64_opt_get(opts, al_sym("lib-p"), nullptr);
  const auto lib_pfx = xa_obj_x64_opt_get(opts, al_sym("lib-pfx"), "");
  return al_list(
    "x86-64",
    "linux",
    "elf64",
    lib_p,
    lib_pfx,
    int64_t{0},
    int64_t{0},
    text_bytes,
    data_bytes,
    bss_size,
    al_nth(int64_t{0}, tmap),
    al_nth(int64_t{0}, dmap),
    local_defs_all,
    gdefs_resolved,
    ext_syms
  );
}

/// Hybrid template + live runtime compiler for Linux x86-64 `.o` builds: links all non-`(static ...)` routines
/// directly from preassembled templates and lowers/compiles only the few target-divergent routines live.
// local
[[nodiscard]] AlVal xa_obj_x64_compile_rt_hybrid(auto tgt_desc, auto u_refs0, auto extra_roots, auto link_mode, auto bclo_refs0, auto bclo_tbl, auto cmod0, auto cmod2, auto ra_tgt) {
  const auto raw = xa_air_rt_shaken_raw_from_refs_opts(tgt_desc, u_refs0, extra_roots, link_mode, nullptr);
  const auto rt_mod_data = al_nth(int64_t{0}, raw);
  const auto kept_rforms = al_nth(int64_t{1}, raw);
  const auto sigs = al_nth(int64_t{2}, raw);
  const auto rt_lbl_map = al_nth(int64_t{3}, raw);
  const auto tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
  const auto sp = xa_obj_x64_split_tmpl_rforms(kept_rforms, tmpl, cmod2, AlMap{}, nullptr, nullptr);
  const auto kept_m = al_nth(int64_t{0}, sp);
  const auto tmpl_starts = al_nth(int64_t{1}, sp);
  const auto live_rforms = al_nth(int64_t{2}, sp);
  const auto tres = xa_comp_rt_tmpl_chunk_loop(
    tmpl_starts,
    xa_cmod_xcmid(cmod2),
    cmod2,
    int64_t{0},
    nullptr,
    nullptr,
    true,
    nullptr,
    tmpl
  );
  const auto cmod2b = al_nth(int64_t{0}, tres);
  const auto tsst = al_nth(int64_t{1}, tres);
  const auto rt_pos = al_nth(int64_t{0}, tsst);
  const auto rt_cacc = al_nth(int64_t{2}, tsst);
  const auto rt_sdefs = al_nth(int64_t{2}, tres);
  const auto rt_bclo_lists = al_nth(int64_t{3}, tres);
  const auto live_fns = al_if(al_is_null(live_rforms), [&]() { return nullptr; }, [&]() { return xa_air_rt_lower_routines(live_rforms, tgt_desc, sigs); });
  const auto rt_dm = al_if(al_is_null(live_fns), [&]() { return AlMap{}; }, [&]() { return xa_air_build_data_map_loop(rt_mod_data, AlMap{}); });
  const auto rr = al_if(al_is_null(live_fns), [&]() { return al_cons(cmod2b, nullptr); }, [&]() { return xa_obj_x64_compile_rt_td(live_fns, rt_lbl_map, rt_dm, cmod2b, ra_tgt, tgt_desc); });
  const auto live_bclos = [&]() -> AlVal {
    if (al_is_null(live_fns)) {
      return nullptr;
    } else {
      return xa_air_rt_collect_bclo_refs(
        xa_air_mk_mod("xa_rt_live", nullptr, live_fns, nullptr),
        nullptr
      );
    }
  }();
  const auto tmpl_bclos = xa_air_rt_bclo_refs_from_fn_lists(rt_bclo_lists, rt_mod_data, cmod0, bclo_tbl);
  const auto bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_m4b_merge_bclos(tmpl_bclos, live_bclos));
  return al_list(
    al_head(rr),
    al_tail(rr),
    bclo_refs1,
    kept_m,
    rt_pos,
    rt_sdefs,
    rt_cacc,
    live_fns
  );
}

/// Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
// local
[[nodiscard]] AlVal xa_obj_add_bclo_flbls(auto bclo_refs, auto bclo_tbl, auto m) {
  if (al_is_null(bclo_refs)) {
    return m;
  } else {
    const auto ent = xa_sb_get_val(al_head(bclo_refs), bclo_tbl);
    return xa_obj_add_bclo_flbls(
      al_tail(bclo_refs),
      bclo_tbl,
      al_if(al_is_pair(ent), [&]() { return xa_sb_put(al_head(ent), true, m); }, [&]() { return m; })
    );
  }
}

/// Build shaken x86-64 object trampolines (omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, sandbox, HW leaves).
// local
[[nodiscard]] AlVal xa_obj_x64_tramps_shaken(auto tc_r15_p, auto android_p, auto win64_p, auto ffi_p, auto uses_jit_p, auto gc_rt_p, auto bmi2_p, auto ref_m, auto pswap_ir) {
  const auto gc_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(gc_rt_p, [&]() -> AlVal { return xa_sb_has_p("rt_gc_entry", ref_m); });
    }
  );
  const auto tguard_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_tail_guard", ref_m),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_tail_guard_chk", ref_m);
        }
      );
    }
  );
  const auto cvec_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_call_clo_vec", ref_m); });
  const auto try_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_b_xa_try", ref_m),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_try_catch", ref_m);
        }
      );
    }
  );
  const auto catch_p = al_or(
    xa_sb_has_p("rt_catch_barrier", ref_m),
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p("rt_unwind_return", ref_m),
        [&]() -> AlVal {
          return xa_sb_has_p("rt_bad_ret", ref_m);
        }
      );
    }
  );
  const auto clone_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_clone_thread", ref_m); });
  const auto sblj_p = al_or(
    uses_jit_p,
    [&]() -> AlVal {
      return al_or(
        try_p,
        [&]() -> AlVal {
          return al_or(
            ffi_p,
            [&]() -> AlVal {
              return al_or(
                xa_sb_has_p("rt_sb_longjmp", ref_m),
                [&]() -> AlVal {
                  return xa_sb_has_p("rt_jit_invoke_tramp", ref_m);
                }
              );
            }
          );
        }
      );
    }
  );
  const auto wr_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_x64_wr_slow", ref_m); });
  const auto t0 = xa_air_m4b_tramp_clo_ir_shaken(nullptr, tc_r15_p, gc_p, tguard_p, cvec_p, wr_p);
  const auto t1 = [&]() -> AlVal {
    if (al_truthy(try_p)) {
      return xa_air_m4b_tramp_try_unwind_ir_td(t0, tc_r15_p, ffi_p);
    } else if (al_truthy(catch_p)) {
      return xa_air_m4b_tramp_catch_only_ir_td(t0, tc_r15_p);
    } else {
      return t0;
    }
  }();
  const auto t2 = xa_air_m4b_tramp_par_sb_ir_shaken(t1, tc_r15_p, android_p, clone_p, sblj_p, uses_jit_p);
  const auto t2b = al_if((al_truthy(uses_jit_p) || al_truthy(xa_sb_has_p("rt_crc32c_hw", ref_m))), [&]() { return xa_rt_crc32c_hw_onto(t2); }, [&]() { return t2; });
  const auto t2c0 = [&]() -> AlVal {
    if (al_truthy(uses_jit_p) ||
      al_truthy(xa_sb_has_p("rt_x64_detect_avx2_fma", ref_m)) ||
      al_truthy(xa_sb_has_p("rt_x64_detect_avx512vl_dq", ref_m))) {
      return xa_rt_x64_detect_avx2_onto(t2b);
    } else {
      return t2b;
    }
  }();
  const auto t2c = [&]() -> AlVal {
    if (al_truthy(uses_jit_p) ||
      al_truthy(xa_sb_has_p("rt_x64_detect_sse41", ref_m)) ||
      al_truthy(xa_sb_has_p("rt_x64_detect_sha_ni", ref_m))) {
      return xa_rt_x64_detect_sse41_onto(t2c0);
    } else {
      return t2c0;
    }
  }();
  const auto t3 = [&]() -> AlVal {
    if (al_truthy(uses_jit_p) ||
      al_truthy(xa_sb_has_p("rt_sha256_blocks_shani", ref_m)) ||
      al_truthy(xa_sb_has_p("rt_sha1_blocks_shani", ref_m))) {
      return xa_air_m4b_tramp_shani_only_ir(t2c);
    } else {
      return t2c;
    }
  }();
  const auto tb0 = xa_append_fast(al_reverse(t3), pswap_ir);
  const auto aead_p = al_and(
    (!al_truthy(win64_p)),
    [&]() -> AlVal {
      return al_or(
        uses_jit_p,
        [&]() -> AlVal {
          return al_or(
            xa_sb_has_p("rt_aead_hw_probe", ref_m),
            [&]() -> AlVal {
              return al_or(
                xa_sb_has_p("rt_sha512_hw_probe", ref_m),
                [&]() -> AlVal {
                  return al_or(
                    xa_sb_has_p("rt_pqc_hw_probe", ref_m),
                    [&]() -> AlVal {
                      return al_or(
                        xa_sb_has_p("rt_aead_aes128_ecb_hw", ref_m),
                        [&]() -> AlVal {
                          return al_or(
                            xa_sb_has_p("rt_aead_aes_ecb_hw", ref_m),
                            [&]() -> AlVal {
                              return al_or(
                                xa_sb_has_p("rt_aead_aes128_cbcmac_hw", ref_m),
                                [&]() -> AlVal {
                                  return al_or(
                                    xa_sb_has_p("rt_aead_aes128_ctr_hw", ref_m),
                                    [&]() -> AlVal {
                                      return al_or(
                                        xa_sb_has_p("rt_aead_aes128_gcm_hw", ref_m),
                                        [&]() -> AlVal {
                                          return al_or(
                                            xa_sb_has_p("rt_aead_aes256_gcm_hw", ref_m),
                                            [&]() -> AlVal {
                                              return al_or(
                                                xa_sb_has_p("rt_aead_chacha20_avx2", ref_m),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    xa_sb_has_p("rt_aead_aes256_gcm_siv_hw", ref_m),
                                                    [&]() -> AlVal {
                                                      return xa_sb_has_p("rt_argon2_fill_block_avx2", ref_m);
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
  const auto tb1 = al_if(al_truthy(aead_p), [&]() { return xa_append_fast(tb0, xa_rt_aead_x64_ir()); }, [&]() { return tb0; });
  const auto tb2 = [&]() -> AlVal {
    if ((!al_truthy(win64_p)) &&
      (al_truthy(uses_jit_p) || al_truthy(xa_sb_has_p("rt_ecc_hw_probe", ref_m)))) {
      return xa_append_fast(tb1, xa_rt_ecc_x64_ir());
    } else {
      return tb1;
    }
  }();
  const auto tb3 = [&]() -> AlVal {
    if ((!al_truthy(win64_p)) &&
      (al_truthy(uses_jit_p) || al_truthy(xa_sb_has_p("rt_modexp_hw_probe", ref_m)))) {
      return xa_append_fast(tb2, xa_rt_modexp_x64_ir());
    } else {
      return tb2;
    }
  }();
  if ((!al_truthy(win64_p)) && al_truthy(bmi2_p)) {
    return xa_append_fast(tb3, xa_rt_ffi_bmi2_x64_ir());
  } else {
    return tb3;
  }
}

/// Emit ELF64 object bytes from `bundle`, enriching with DWARF 4 debug info (locals, params, statement lines,
/// inlined subroutines) when `td` carries a `-g` source description in slot 8.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_emit_elf_with_dbg(auto bundle, auto cmod, auto td) {
  const auto dbg = al_if((al_is_pair(td) && (!al_truthy(xa_tgt_wasm_p(td)))), [&]() { return al_nth(int64_t{8}, td); }, [&]() { return nullptr; });
  if (al_is_null(dbg)) {
    return xa_obj_elf_emit(bundle);
  } else {
    const auto sp = xa_dwo_split_xdbg_bundle(bundle);
    const auto obj = xa_obj_elf_emit(al_head(sp));
    const auto tt = xa_cmod_typtbl(cmod);
    const auto extra = std::vector<AlVal>{
      al_tail(sp),
      xa_cmod_xcmdbg(cmod),
      xa_cmod_xcmfuns(cmod),
      al_if(al_is_pair(tt), [&]() { return al_head(tt); }, [&]() { return nullptr; }),
      xa_obj_b_leaf_unw(al_head(sp)),
    };
    return xa_dwarf_obj_add_ext(obj, dbg, extra);
  }
}

/// True when any runtime symbol name in `refs` belongs to the `ext-bytes` subsystem.
// local
[[nodiscard]] AlVal xa_obj_refs_use_eb_p(auto refs) {
  if (al_is_null(refs)) {
    return nullptr;
  } else {
    const auto s = al_head(refs);
    if (al_is_str(s) &&
      (((al_len(s) >= int64_t{13}) &&
          al_equal(al_sub(s, int64_t{0}, int64_t{13}), "rt_ext_bytes_")) ||
        ((al_len(s) >= int64_t{17}) &&
          al_equal(al_sub(s, int64_t{0}, int64_t{17}), "rt_ffi_ext_bytes_")))) {
      return true;
    } else {
      return xa_obj_refs_use_eb_p(al_tail(refs));
    }
  }
}

/// True when `lmod` was compiled with `-Os` (`"opt-size"` stamped on its functions).
// local
[[nodiscard]] AlVal xa_obj_lmod_opt_size_p(auto lmod) {
  const auto fns = xa_air_mod_funcs(lmod);
  return al_and(
    al_is_pair(fns),
    [&]() -> AlVal {
      return xa_air_v_has_attr_p(xa_air_fn_attrs(al_head(fns)), "opt-size");
    }
  );
}

/// Return `--lib` lifecycle export names: all 18 (core + ext-bytes) when `eb-p`, else the 5 core lifecycle names.
// local
[[nodiscard]] AlVal xa_obj_life_names_opt(auto lib_pfx, auto eb_p) {
  if (al_truthy(eb_p)) {
    return xa_ffi_lifecycle_names(lib_pfx);
  } else {
    return xa_ffi_lifecycle_names_core(lib_pfx);
  }
}

/// Finish a Linux x86-64 ELF64 `.o` using preassembled runtime templates for all non-divergent routines.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_finish_x64_tmpl(auto cmod0, auto top_fn, auto lib_p, auto lib_pfx, auto exps, auto exts, auto tgt_desc, auto ra_tgt, auto bclo_tbl, auto bclo_refs0, auto has_ffi, auto cmod2, auto u_irs, auto exp_ir, auto cb_ir, auto sa_p, auto cb_enter_ir, auto entry_ir, auto extra_roots, auto u_refs0, auto obj_alts, auto link_mode, auto kept_fns, auto kept_flbls, auto eb_p) {
  [[maybe_unused]] const auto _chk_chain = [&]() -> AlVal {
    if (al_equal(xa_air_rt_target_chain("x86-64"), al_cons("static", xa_air_rt_target_chain("x86-64-linux")))) {
      return nullptr;
    } else {
      throw std::runtime_error(al_str("xa-obj-finish-x64-tmpl: x86-64 impl chain diverged"));
    }
  }();
  const auto hyb = xa_obj_x64_compile_rt_hybrid(
    tgt_desc,
    u_refs0,
    extra_roots,
    link_mode,
    bclo_refs0,
    bclo_tbl,
    cmod0,
    cmod2,
    ra_tgt
  );
  const auto cmod3 = al_nth(int64_t{0}, hyb);
  const auto rt_irs = al_nth(int64_t{1}, hyb);
  const auto bclo_refs1 = al_nth(int64_t{2}, hyb);
  const auto kept_m = al_nth(int64_t{3}, hyb);
  const auto rt_pos = al_nth(int64_t{4}, hyb);
  const auto rt_sdefs = al_nth(int64_t{5}, hyb);
  const auto rt_cacc = al_nth(int64_t{6}, hyb);
  const auto ipr = xa_obj_x64_init_program_ir_opts(cmod3, top_fn, nullptr);
  const auto modf = al_head(ipr);
  const auto init_ir = al_tail(ipr);
  const auto bclo_refs = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(nullptr, modf));
  const auto tmpl_refs = xa_obj_x64_cacc_ref_lbls(rt_cacc, AlMap{});
  const auto code_refs = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_obj_x64_collect_ref_lbls(
      xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls),
      tmpl_refs
    );
    [[maybe_unused]] const auto _x_th_2 = xa_obj_x64_collect_ref_lbls(entry_ir, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_x64_collect_ref_lbls(cb_enter_ir, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_x64_collect_ref_lbls(exp_ir, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_obj_x64_collect_ref_lbls(cb_ir, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_obj_x64_collect_ref_lbls(init_ir, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_x64_irs_collect_ref_lbls(rt_irs, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_obj_x64_irs_collect_ref_lbls(u_irs, _x_th_7);
    return xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, _x_th_8);
  }();
  const auto udata0 = xa_build_user_data_shaken_fns(modf, code_refs, kept_fns, kept_flbls);
  const auto udata = al_if(al_truthy(sa_p), [&]() { return xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()); }, [&]() { return udata0; });
  const auto pre_refs = xa_obj_x64_collect_ref_lbls(udata, code_refs);
  const auto tramp_base = xa_obj_x64_tramps_shaken(
    nullptr,
    nullptr,
    nullptr,
    al_or(lib_p, [&]() -> AlVal { return has_ffi; }),
    nullptr,
    xa_sb_has_p("rt_gc_run", kept_m),
    xa_rt_ffi_bmi2_needed_p(kept_m),
    pre_refs,
    nullptr
  );
  const auto pthr_ir = al_if((!(al_truthy(xa_sb_has_p("rt_thr_pthread_start", pre_refs)))), [&]() { return nullptr; }, [&]() { return xa_be_x64_emit_pthread_start_tramp(sa_p); });
  const auto stub_refs = xa_obj_x64_collect_ref_lbls(pthr_ir, xa_obj_x64_collect_ref_lbls(tramp_base, pre_refs));
  const auto cstubs = xa_obj_x64_compact_stubs_live_m(obj_alts, kept_m, stub_refs, AlMap{}, nullptr);
  const auto code_all = xa_obj_flatten_irs_rev(
    al_list(
      entry_ir,
      cb_enter_ir,
      exp_ir,
      cb_ir,
      xa_append_fast(tramp_base, cstubs),
      pthr_ir,
      xa_obj_flatten_irs_rev(rt_irs, nullptr),
      xa_obj_flatten_irs_rev(u_irs, nullptr),
      init_ir
    ),
    nullptr
  );
  const auto ncode = xa_norm_insts(code_all);
  const auto live_lbls = xa_obj_x64_collect_ref_lbls(ncode, xa_obj_x64_collect_ref_lbls(udata, tmpl_refs));
  const auto rt_base = xa_air_m4b_rt_data_shaken(bclo_refs, nullptr, live_lbls);
  const auto rt_pal = xa_obj_x64_shake_pal_data(
    xa_air_m4b_rt_data_pal_for(tgt_desc),
    live_lbls,
    nullptr,
    nullptr,
    nullptr
  );
  const auto rt_split = xa_rt_bss_split(xa_append_fast(rt_base, rt_pal), int64_t{0}, int64_t{49});
  const auto rt_bss_labels = al_tail(al_tail(rt_split));
  const auto ndata = xa_norm_insts(xa_append_fast(al_head(rt_split), udata));
  const auto watch = xa_obj_str_set_loop(
    al_if(al_truthy(lib_p), [&]() { return xa_obj_life_names_opt(lib_pfx, eb_p); }, [&]() { return al_list("main"); }),
    xa_obj_str_set_loop(xa_obj_export_c_syms(exps, nullptr), AlMap{})
  );
  [[maybe_unused]] const auto _dup = xa_obj_x64_sdefs_check_dup(
    rt_sdefs,
    watch,
    xa_obj_x64_check_dup_labels(
      ndata,
      watch,
      xa_obj_x64_check_dup_labels(ncode, watch, AlMap{})
    )
  );
  const auto def_m = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_put(AlMap{}, "xa_bss_base", true);
    [[maybe_unused]] const auto _x_th_2 = xa_rt_bss_bind_labels(rt_bss_labels, int64_t{0}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_x64_collect_defs(ncode, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_x64_collect_defs(ndata, _x_th_3);
    return xa_obj_x64_sdefs_add_defs(rt_sdefs, _x_th_4);
  }();
  [[maybe_unused]] const auto _xcol = xa_obj_check_extern_collisions(exts, def_m);
  const auto ext_syms0 = xa_obj_x64_collect_exts(ncode, def_m, AlMap{}, nullptr);
  const auto ext_syms = xa_append_fast(
    ext_syms0,
    xa_obj_x64_cacc_collect_exts(
      al_reverse(rt_cacc),
      def_m,
      xa_obj_str_set_loop(ext_syms0, AlMap{}),
      nullptr
    )
  );
  [[maybe_unused]] const auto _xchk = xa_obj_check_exts(ext_syms, xa_obj_allowed_exts_td(exts, tgt_desc));
  const auto exp_csyms = xa_obj_export_c_syms(exps, nullptr);
  const auto gdefs = al_if(al_truthy(lib_p), [&]() { return xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms); }, [&]() { return al_cons("main", exp_csyms); });
  const auto bopts = al_list(
    al_cons(al_sym("lib-p"), lib_p),
    al_cons(al_sym("lib-pfx"), al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; })),
    al_cons(al_sym("rt-bss-labels"), rt_bss_labels),
    al_cons(al_sym("target"), tgt_desc)
  );
  const auto bundle = xa_obj_leaf_attach(
    xa_obj_x64_emit_bundle_with_tmpl(
      ncode,
      ndata,
      al_head(al_tail(rt_split)),
      gdefs,
      ext_syms,
      bopts,
      rt_pos,
      rt_sdefs,
      rt_cacc
    ),
    ncode,
    "x86-64",
    al_if(al_truthy(lib_p), [&]() { return exp_csyms; }, [&]() { return nullptr; })
  );
  return xa_obj_emit_elf_with_dbg(bundle, modf, tgt_desc);
}

/// Emit x86-64 `rt_thr_pthread_start` trampoline when needed (tc-r15 clean on Linux `--lib-tc=r15`, else gs:).
// local
[[nodiscard]] AlVal xa_obj_x64_pthr_ir(auto win64_p, auto tc_r15_p, auto uses_jit_p, auto pre_refs, auto sa_p) {
  if (al_truthy(win64_p) ||
    ((!al_truthy(uses_jit_p)) && (!(al_truthy(xa_sb_has_p("rt_thr_pthread_start", pre_refs)))))) {
    return nullptr;
  } else if (al_truthy(tc_r15_p)) {
    return xa_be_x64_emit_pthread_start_tramp_r15(sa_p);
  } else {
    return xa_be_x64_emit_pthread_start_tramp(sa_p);
  }
}

/// Emit x86-64 relocatable ELF64 or PE/COFF .obj bytes from prepared cmod, user lmod, and target options.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_finish_x64(auto cmod0, auto lmod, auto top_fn, auto fn_lbl_map, auto data_map, auto lib_p, auto lib_pfx, auto exps, auto exts, auto tgt_desc, auto nursery_bytes, auto check_p) {
  const auto tc_r15_p = al_and((!al_is_null(tgt_desc)), [&]() -> AlVal { return xa_tgt_tc_r15_p(tgt_desc); });
  const auto win64_p = al_and((!al_is_null(tgt_desc)), [&]() -> AlVal { return xa_tgt_win64_abi_p(tgt_desc); });
  const auto android_p = al_and((!al_is_null(tgt_desc)), [&]() -> AlVal { return xa_tgt_android_p(tgt_desc); });
  const auto ra_tgt = xa_air_ra_target_for_x64_td(tgt_desc);
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto bclo_pre = xa_air_rt_collect_bclo_refs(lmod, cmod0);
  const auto cbs = xa_ffi_collect_callbacks(cmod0);
  const auto has_ffi = ((!al_is_null(exps)) || (!al_is_null(exts)) || (!al_is_null(cbs)));
  const auto uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod, bclo_pre);
  [[maybe_unused]] const auto _jchk = [&]() -> AlVal {
    if (al_truthy(tc_r15_p) &&
      (!al_truthy(win64_p)) &&
      (!al_truthy(android_p)) &&
      al_truthy(uses_jit_p)) {
      throw std::runtime_error(al_str("Target error: --lib-tc=r15 cannot be combined with !jit"));
    } else {
      return true;
    }
  }();
  const auto coff_p = al_and((!al_is_null(tgt_desc)), [&]() -> AlVal { return xa_tgt_coff_p(tgt_desc); });
  const auto shake_p = al_and(
    lib_p,
    [&]() -> AlVal {
      return ((al_is_pair(exps) || al_is_pair(cbs)) &&
        (!al_truthy(uses_jit_p)) &&
        (!al_truthy(coff_p)) &&
        (!al_truthy(xa_cmod_sandbox_p(cmod0))) &&
        al_is_null(xa_cmod_xcmprof(cmod0)));
    }
  );
  const auto shk_pr = al_if(al_truthy(shake_p), [&]() { return xa_obj_shake_user_lmod_pair(lmod, cmod0, top_fn, fn_lbl_map, lib_p, exps, cbs); }, [&]() { return al_list(lmod, nullptr, nullptr); });
  const auto lmod1 = al_nth(int64_t{0}, shk_pr);
  const auto kept_fns = al_nth(int64_t{1}, shk_pr);
  const auto kept_flbls = al_nth(int64_t{2}, shk_pr);
  const auto bclo_refs0 = al_if(al_truthy(shake_p), [&]() { return xa_air_rt_collect_bclo_refs(lmod1, cmod0); }, [&]() { return bclo_pre; });
  const auto bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, nullptr);
  const auto ur = xa_obj_x64_compile_fns_td_ir(
    xa_air_mod_funcs(lmod1),
    fn_lbl_map,
    data_map,
    cmod0,
    ra_tgt,
    tgt_desc,
    check_p,
    nullptr
  );
  const auto cmod2 = al_head(ur);
  const auto u_irs = al_tail(ur);
  if (al_truthy(lib_p) && al_truthy(xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "freestanding"))) {
    return xa_obj_emit_x64_freestanding(
      lmod1,
      cmod0,
      top_fn,
      exps,
      exts,
      cbs,
      lib_pfx,
      tgt_desc,
      fn_lbl_map,
      u_irs
    );
  } else {
    const auto skip_leaf = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "opt-o0");
    const auto exp_ir = xa_be_x64_emit_export_c_tramps_td_data(
      exps,
      lib_pfx,
      tgt_desc,
      fn_lbl_map,
      lib_p,
      al_if(al_truthy(skip_leaf), [&]() { return nullptr; }, [&]() { return xa_air_mod_funcs(lmod1); }),
      al_if(al_truthy(skip_leaf), [&]() { return nullptr; }, [&]() { return u_irs; }),
      al_if(al_truthy(skip_leaf), [&]() { return nullptr; }, [&]() { return xa_air_mod_data(lmod1); })
    );
    const auto cb_ir = xa_be_x64_emit_callback_tramps(
      xa_obj_norm_cbs_for_x64_loop(cbs, nullptr),
      tgt_desc,
      fn_lbl_map
    );
    const auto sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs);
    const auto cb_enter_ir = al_if(al_truthy(sa_p), [&]() { return xa_obj_x64_standalone_cb_enter_ir(al_or(tc_r15_p, [&]() -> AlVal { return win64_p; })); }, [&]() { return nullptr; });
    const auto main_ir0 = al_if(al_truthy(lib_p), [&]() { return nullptr; }, [&]() { return xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(fn_lbl_map), tgt_desc, nursery_bytes); });
    const auto u_refs0 = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod1), nullptr); });
    const auto eb_p = al_and(
      lib_p,
      [&]() -> AlVal {
        return al_and(
          xa_ffi_tgt_has_eb_host_p(tgt_desc),
          [&]() -> AlVal {
            return al_or(
              (!al_truthy(xa_obj_lmod_opt_size_p(lmod1))),
              [&]() -> AlVal {
                return xa_obj_refs_use_eb_p(u_refs0);
              }
            );
          }
        );
      }
    );
    const auto entry_ir = [&]() -> AlVal {
      if (al_truthy(lib_p)) {
        return xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx, tgt_desc, eb_p);
      } else if (al_truthy(sa_p)) {
        return xa_obj_x64_sa_anchor_main(main_ir0, al_or(tc_r15_p, [&]() -> AlVal { return win64_p; }));
      } else {
        return main_ir0;
      }
    }();
    const auto exact_p = (!al_truthy(uses_jit_p));
    const auto ir_refs = [&]() -> AlVal {
      if (al_truthy(uses_jit_p)) {
        return nullptr;
      } else {
        return xa_obj_x64_irs_rt_refs(
          al_cons(entry_ir, al_cons(cb_enter_ir, al_cons(exp_ir, al_cons(cb_ir, u_irs)))),
          AlMap{},
          nullptr
        );
      }
    }();
    const auto eb_roots = al_if(al_truthy(eb_p), [&]() { return xa_ffi_eb_rt_roots(); }, [&]() { return nullptr; });
    const auto qs_p = al_and(coff_p, [&]() -> AlVal { return (!al_truthy(xa_cmod_sandbox_p(cmod2))); });
    const auto extra_roots = xa_append_fast(
      eb_roots,
      xa_obj_rt_roots_for_opts_qs(
        cmod2,
        lib_p,
        has_ffi,
        exact_p,
        nullptr,
        qs_p,
        ir_refs,
        bclo_flbls
      )
    );
    const auto ffi_fl = al_if(al_truthy(uses_jit_p), [&]() { return al_cons(true, true); }, [&]() { return xa_obj_ffi_ty_flags(exps, exts, cbs); });
    const auto obj_alts = [&]() -> AlVal {
      if (al_truthy(uses_jit_p)) {
        return nullptr;
      } else {
        return xa_air_rt_compact_obj_alts_ext(
          u_refs0,
          extra_roots,
          lib_p,
          has_ffi,
          al_head(ffi_fl),
          al_tail(ffi_fl),
          cmod2
        );
      }
    }();
    const auto link_mode = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return al_cons((al_truthy(lib_p) ? al_sym("compact-lib") : al_sym("compact")), obj_alts); });
    if ((!al_truthy(tc_r15_p)) &&
      (!al_truthy(win64_p)) &&
      (!al_truthy(uses_jit_p)) &&
      (al_is_null(tgt_desc) || al_equal(xa_tgt_name(tgt_desc), "x86-64-linux")) &&
      al_truthy(xa_air_m4b_tmpl_have_p())) {
      return xa_obj_finish_x64_tmpl(
        cmod0,
        top_fn,
        lib_p,
        lib_pfx,
        exps,
        exts,
        tgt_desc,
        ra_tgt,
        bclo_tbl,
        bclo_refs0,
        has_ffi,
        cmod2,
        u_irs,
        exp_ir,
        cb_ir,
        sa_p,
        cb_enter_ir,
        entry_ir,
        extra_roots,
        u_refs0,
        obj_alts,
        link_mode,
        kept_fns,
        kept_flbls,
        eb_p
      );
    } else {
      const auto rt_pr = xa_air_rt_shaken_mod_and_lbl_map_mode(tgt_desc, lmod1, extra_roots, nullptr, link_mode);
      const auto rt_mod = al_head(rt_pr);
      const auto rt_lbl_map = al_tail(rt_pr);
      const auto bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod0));
      const auto rt_mod_data = xa_air_mod_data(rt_mod);
      const auto rt_dm = xa_air_build_data_map_loop(rt_mod_data, AlMap{});
      const auto pswap = xa_obj_x64_android_pthread_swap(
        al_and(tc_r15_p, [&]() -> AlVal { return (!al_truthy(win64_p)); }),
        xa_air_mod_funcs(rt_mod)
      );
      const auto rr = xa_obj_x64_compile_rt_td(al_head(pswap), rt_lbl_map, rt_dm, cmod2, ra_tgt, tgt_desc);
      const auto cmod3 = al_head(rr);
      const auto rt_irs = al_tail(rr);
      const auto ipr = [&]() -> AlVal {
        if ((!al_is_null(tgt_desc)) && al_truthy(xa_tgt_coff_p(tgt_desc))) {
          return xa_obj_coff_init_program_ir_qs(cmod3, top_fn, tc_r15_p);
        } else {
          const auto p = xa_obj_x64_init_program_ir_opts(cmod3, top_fn, tc_r15_p);
          return al_list(al_head(p), al_tail(p), nullptr);
        }
      }();
      const auto modf = al_nth(int64_t{0}, ipr);
      const auto init_ir = al_nth(int64_t{1}, ipr);
      const auto qs_data = al_nth(int64_t{2}, ipr);
      const auto bclo_refs = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(nullptr, modf));
      const auto code_refs_nt = [&]() -> AlVal {
        if (al_is_null(qs_data) && (!al_is_null(kept_fns))) {
          [[maybe_unused]] const auto _x_th_1 = xa_obj_x64_collect_ref_lbls(
            xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls),
            AlMap{}
          );
          [[maybe_unused]] const auto _x_th_2 = xa_obj_x64_collect_ref_lbls(entry_ir, _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_obj_x64_collect_ref_lbls(cb_enter_ir, _x_th_2);
          [[maybe_unused]] const auto _x_th_4 = xa_obj_x64_collect_ref_lbls(exp_ir, _x_th_3);
          [[maybe_unused]] const auto _x_th_5 = xa_obj_x64_collect_ref_lbls(cb_ir, _x_th_4);
          [[maybe_unused]] const auto _x_th_6 = xa_obj_x64_collect_ref_lbls(init_ir, _x_th_5);
          [[maybe_unused]] const auto _x_th_7 = xa_obj_x64_irs_collect_ref_lbls(rt_irs, _x_th_6);
          [[maybe_unused]] const auto _x_th_8 = xa_obj_x64_irs_collect_ref_lbls(u_irs, _x_th_7);
          return xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, _x_th_8);
        } else {
          return nullptr;
        }
      }();
      const auto udata0 = al_if((!al_is_null(code_refs_nt)), [&]() { return xa_build_user_data_shaken_fns(modf, code_refs_nt, kept_fns, kept_flbls); }, [&]() { return xa_air_m4b_user_data_qs(modf, qs_data); });
      const auto udata = al_if(al_truthy(sa_p), [&]() { return xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()); }, [&]() { return udata0; });
      const auto pre_refs = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = xa_obj_x64_collect_ref_lbls(udata, AlMap{});
        [[maybe_unused]] const auto _x_th_2 = xa_obj_x64_collect_ref_lbls(entry_ir, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_x64_collect_ref_lbls(cb_enter_ir, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_obj_x64_collect_ref_lbls(exp_ir, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_obj_x64_collect_ref_lbls(cb_ir, _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_obj_x64_collect_ref_lbls(init_ir, _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_obj_x64_irs_collect_ref_lbls(rt_irs, _x_th_6);
        [[maybe_unused]] const auto _x_th_8 = xa_obj_x64_irs_collect_ref_lbls(u_irs, _x_th_7);
        return xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, _x_th_8);
      }();
      const auto rt_fns = xa_air_mod_funcs(rt_mod);
      const auto tramp_base = xa_obj_x64_tramps_shaken(
        tc_r15_p,
        android_p,
        win64_p,
        al_or(lib_p, [&]() -> AlVal { return has_ffi; }),
        uses_jit_p,
        xa_obj_a64_has_fn_p(rt_fns, "rt_gc_run"),
        xa_rt_ffi_bmi2_needed_p_fns(rt_fns),
        pre_refs,
        al_tail(pswap)
      );
      const auto pthr_ir = xa_obj_x64_pthr_ir(win64_p, tc_r15_p, uses_jit_p, pre_refs, sa_p);
      const auto stub_refs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_x64_collect_ref_lbls(pthr_ir, xa_obj_x64_collect_ref_lbls(tramp_base, pre_refs)); });
      const auto cstubs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_x64_compact_stubs_live(obj_alts, rt_fns, stub_refs, AlMap{}, nullptr); });
      const auto code_all = xa_obj_flatten_irs_rev(
        al_list(
          entry_ir,
          cb_enter_ir,
          exp_ir,
          cb_ir,
          xa_append_fast(tramp_base, cstubs),
          pthr_ir,
          xa_obj_flatten_irs_rev(rt_irs, nullptr),
          xa_obj_flatten_irs_rev(u_irs, nullptr),
          init_ir
        ),
        nullptr
      );
      const auto ncode = xa_norm_insts(code_all);
      const auto live_lbls = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_x64_collect_ref_lbls(ncode, xa_obj_x64_collect_ref_lbls(udata, AlMap{})); });
      const auto rt_base = al_if(al_truthy(uses_jit_p), [&]() { return xa_air_m4b_rt_data_opts(bclo_refs, nullptr); }, [&]() { return xa_air_m4b_rt_data_shaken(bclo_refs, nullptr, live_lbls); });
      const auto rt_pal0 = xa_air_m4b_rt_data_pal_for(tgt_desc);
      const auto rt_pal = al_if(al_truthy(uses_jit_p), [&]() { return rt_pal0; }, [&]() { return xa_obj_x64_shake_pal_data(rt_pal0, live_lbls, nullptr, nullptr, nullptr); });
      const auto rt_split = xa_rt_bss_split(
        xa_append_fast(xa_append_fast(rt_base, rt_pal), udata),
        int64_t{0},
        int64_t{49}
      );
      const auto rt_bss_labels = al_tail(al_tail(rt_split));
      const auto ndata = xa_norm_insts(al_head(rt_split));
      const auto watch = xa_obj_str_set_loop(
        al_if(al_truthy(lib_p), [&]() { return xa_obj_life_names_opt(lib_pfx, eb_p); }, [&]() { return al_list("main"); }),
        xa_obj_str_set_loop(xa_obj_export_c_syms(exps, nullptr), AlMap{})
      );
      [[maybe_unused]] const auto _dup = xa_obj_x64_check_dup_labels(
        ndata,
        watch,
        xa_obj_x64_check_dup_labels(ncode, watch, AlMap{})
      );
      const auto def_m = [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_put(AlMap{}, "xa_bss_base", true);
        [[maybe_unused]] const auto _x_th_2 = xa_rt_bss_bind_labels(rt_bss_labels, int64_t{0}, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_x64_collect_defs(ncode, _x_th_2);
        return xa_obj_x64_collect_defs(ndata, _x_th_3);
      }();
      [[maybe_unused]] const auto _xcol = xa_obj_check_extern_collisions(exts, def_m);
      const auto ext_syms = xa_obj_x64_collect_exts(ncode, def_m, AlMap{}, nullptr);
      [[maybe_unused]] const auto _xchk = xa_obj_check_exts(ext_syms, xa_obj_allowed_exts_td(exts, tgt_desc));
      const auto exp_csyms = xa_obj_export_c_syms(exps, nullptr);
      const auto gdefs = al_if(al_truthy(lib_p), [&]() { return xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms); }, [&]() { return al_cons("main", exp_csyms); });
      const auto bopts = al_list(
        al_cons(al_sym("lib-p"), lib_p),
        al_cons(al_sym("lib-pfx"), al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; })),
        al_cons(al_sym("rt-bss-labels"), rt_bss_labels),
        al_cons(al_sym("tc-r15"), tc_r15_p),
        al_cons(al_sym("win64"), win64_p),
        al_cons(al_sym("target"), tgt_desc)
      );
      const auto bundle = xa_obj_leaf_attach(
        xa_emit_x64_obj_bundle_opts(
          ncode,
          ndata,
          al_head(al_tail(rt_split)),
          gdefs,
          ext_syms,
          bopts
        ),
        ncode,
        "x86-64",
        al_if(al_truthy(lib_p), [&]() { return exp_csyms; }, [&]() { return nullptr; })
      );
      if ((!al_is_null(tgt_desc)) && al_truthy(xa_tgt_coff_p(tgt_desc))) {
        const auto dbg = al_if((xa_list_len(tgt_desc) > int64_t{8}), [&]() { return al_nth(int64_t{8}, tgt_desc); }, [&]() { return nullptr; });
        if (al_is_null(dbg)) {
          return xa_obj_coff_emit(bundle);
        } else {
          const auto sp = xa_dwo_split_xdbg_bundle(bundle);
          const auto tt = xa_cmod_typtbl(modf);
          const auto extra = std::vector<AlVal>{
            al_tail(sp),
            xa_cmod_xcmdbg(modf),
            xa_cmod_xcmfuns(modf),
            al_if(al_is_pair(tt), [&]() { return al_head(tt); }, [&]() { return nullptr; }),
          };
          return xa_obj_coff_emit_dbg(al_head(sp), dbg, extra);
        }
      } else {
        return xa_obj_emit_elf_with_dbg(bundle, modf, tgt_desc);
      }
    }
  }
}

/// Shaker roots for a JIT host object: the JIT CLI entry points, every `rt_jit_symtab` candidate and the target of
/// every builtin closure (all `rt_clo_*` are emitted), so JIT-compiled units, which link against the host runtime by
/// name, find the full runtime, matching the `--out-elf` JIT build.
[[nodiscard]] AlVal xa_obj_a64_jit_roots(auto uses_jit_p, auto roots) {
  if (al_truthy(uses_jit_p)) {
    const auto bclo_tbl = xa_air_rt_bclo_table();
    return al_cons("rt_sandbox_worker_main", al_cons("rt_w2s_jit_cli_exec", al_cons("rt_w2s_jit_cli_cleanup", xa_be_a64_collect_bclo_flbls(
      al_map_keys(bclo_tbl),
      bclo_tbl,
      xa_rev_prepend(xa_air_rt_jit_syms(), roots)
    ))));
  } else {
    return roots;
  }
}

/// Add the labels of every IR list in `irs` to a membership map.
[[nodiscard]] AlVal xa_obj_a64_irs_label_set(auto irs, auto m) {
  if (al_is_null(irs)) {
    return m;
  } else {
    return xa_obj_a64_irs_label_set(al_tail(irs), xa_obj_a64_label_set(al_head(irs), m));
  }
}

/// `rt_jit_symtab` entries for a JIT host object: every JIT candidate symbol defined by the runtime trampolines, runtime
/// code, runtime data or .bss (the `--out-elf` rule), or nil for non-JIT objects, which keep the empty `(0, 0)` table.
[[nodiscard]] AlVal xa_obj_a64_jit_syms(auto uses_jit_p, auto rt_lbl_map, auto tramp_ir, auto rt_irs, auto rt_data0) {
  if (al_truthy(uses_jit_p)) {
    const auto def_lbls = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_put(AlMap{}, "xa_bss_base", true);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_a64_label_set(tramp_ir, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_a64_irs_label_set(rt_irs, _x_th_2);
      return xa_obj_a64_label_set(rt_data0, _x_th_3);
    }();
    return xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_lbl_map), def_lbls, nullptr);
  } else {
    return nullptr;
  }
}

/// Drop the fallback `rt_pal_pthread_trampoline` raw routine form when Apple/Android substitutes the machine trampoline.
// local
[[nodiscard]] AlVal xa_obj_a64_drop_rform(auto rforms, auto nm, auto acc) {
  if (al_is_null(rforms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(rforms);
    return xa_obj_a64_drop_rform(
      al_tail(rforms),
      nm,
      al_if(al_equal(xa_air_rt_routine_name(f), nm), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
    );
  }
}

/// Raw-form twin of `xa-obj-a64-apple-pthread-swap`, returning `(rforms . extra-tramp-ir)`.
// local
[[nodiscard]] AlVal xa_obj_a64_apple_pthread_swap_rforms(auto pthread_p, auto rforms, auto names_m) {
  if (al_truthy(pthread_p) && al_truthy(xa_sb_has_p("rt_pal_pthread_trampoline", names_m))) {
    return al_cons(xa_obj_a64_drop_rform(rforms, "rt_pal_pthread_trampoline", nullptr), xa_air_rt_pal_a64_pthread_tramp_ir());
  } else {
    return al_cons(rforms, nullptr);
  }
}

/// Fused parallel worker: lower one raw runtime slice for `tgt-desc` and compile it to AArch64 IR lists.
// local
[[nodiscard]] AlVal xa_obj_a64_par_rt_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto rforms = al_nth(int64_t{1}, task);
  const auto tgt_desc = al_nth(int64_t{2}, task);
  const auto sigs = al_nth(int64_t{3}, task);
  const auto rt_lbl_map = al_nth(int64_t{4}, task);
  const auto rt_dm = al_nth(int64_t{5}, task);
  const auto cmodw = xa_be_a64_cmod_chunk_init(al_nth(int64_t{6}, task), base_id);
  const auto fns = xa_air_rt_lower_routines(rforms, tgt_desc, sigs);
  const auto rr = xa_obj_a64_compile_fns(fns, rt_lbl_map, rt_dm, cmodw, xa_air_ra_target_a64(), nullptr);
  return al_list(al_tail(rr), al_head(rr));
}

/// Build vector of fused AArch64 runtime worker tasks from round-robin buckets `bmap`.
// local
[[nodiscard]] AlVal xa_obj_a64_build_rt_tasks(auto bmap, auto k, auto nworkers, auto id0, auto id_step, auto tgt_desc, auto sigs, auto rt_lbl_map, auto rt_dm, auto cmodw, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto task = al_list(
      (id0 + ((k + int64_t{1}) * id_step)),
      al_reverse(xa_sb_get_val(k, bmap)),
      tgt_desc,
      sigs,
      rt_lbl_map,
      rt_dm,
      cmodw
    );
    return xa_obj_a64_build_rt_tasks(
      bmap,
      al_fx_add(k, int64_t{1}),
      nworkers,
      id0,
      id_step,
      tgt_desc,
      sigs,
      rt_lbl_map,
      rt_dm,
      cmodw,
      al_cons(task, acc)
    );
  }
}

/// Merge parallel AArch64 runtime IR chunks and cmod intern pools in deterministic worker order.
// local
[[nodiscard]] AlVal xa_obj_a64_merge_rt_res(auto res_vec, auto idx, auto n, auto cmod, auto new_id, auto irs_acc, auto syms, auto symord, auto strs, auto strord, auto bigs, auto bigord, auto quos, auto data) {
  if (idx >= n) {
    return al_cons(xa_be_a64_cmod_merge_final(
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
    ), irs_acc);
  } else {
    const auto pl = al_at(res_vec, idx);
    const auto cm = al_nth(int64_t{1}, pl);
    const auto csymord = xa_cmod_xcmsymord(cm);
    const auto cstrord = xa_cmod_xcmstrord(cm);
    const auto cbigord = xa_cmod_xcmbigord(cm);
    return xa_obj_a64_merge_rt_res(
      res_vec,
      al_fx_add(idx, int64_t{1}),
      n,
      cmod,
      new_id,
      xa_append_fast(al_nth(int64_t{0}, pl), irs_acc),
      xa_be_a64_par_merge_intern(csymord, syms),
      xa_append_fast(csymord, symord),
      xa_be_a64_par_merge_intern(cstrord, strs),
      xa_append_fast(cstrord, strord),
      xa_be_a64_par_merge_intern(cbigord, bigs),
      xa_append_fast(cbigord, bigord),
      xa_append_fast(xa_cmod_xcmquos(cm), quos),
      xa_append_fast(xa_cmod_xcmdata(cm), data)
    );
  }
}

/// Lower and compile shaken AArch64 runtime `rforms` in fused parallel waves (4 workers for <120, 8 for >=120).
// local
[[nodiscard]] AlVal xa_obj_a64_compile_rt_rforms(auto rforms, auto tgt_desc, auto sigs, auto rt_lbl_map, auto rt_dm, auto cmod, auto ra_tgt) {
  const auto n = xa_list_len(rforms);
  if ((n >= int64_t{48}) && al_is_null(xa_cmod_sandbox_p(cmod))) {
    const auto nworkers = ((n >= int64_t{120}) ? int64_t{8} : int64_t{4});
    const auto id0 = xa_cmod_xcmid(cmod);
    const auto id_step = int64_t{10000000};
    const auto bmap = xa_air_rr_deal_loop(rforms, int64_t{0}, nworkers, AlMap{});
    const auto tasks = xa_obj_a64_build_rt_tasks(
      bmap,
      int64_t{0},
      nworkers,
      id0,
      id_step,
      tgt_desc,
      sigs,
      rt_lbl_map,
      rt_dm,
      cmod,
      nullptr
    );
    const auto res_vec = al_pmap(xa_obj_a64_par_rt_chunk, tasks);
    const auto new_id = (id0 + ((nworkers + int64_t{1}) * id_step));
    return xa_obj_a64_merge_rt_res(
      res_vec,
      int64_t{0},
      nworkers,
      cmod,
      new_id,
      nullptr,
      xa_cmod_xcmsyms(cmod),
      xa_cmod_xcmsymord(cmod),
      xa_cmod_xcmstrs(cmod),
      xa_cmod_xcmstrord(cmod),
      xa_cmod_xcmbigs(cmod),
      xa_cmod_xcmbigord(cmod),
      xa_cmod_xcmquos(cmod),
      xa_cmod_xcmdata(cmod)
    );
  } else {
    return xa_obj_a64_compile_fns(
      xa_air_rt_lower_routines(rforms, tgt_desc, sigs),
      rt_lbl_map,
      rt_dm,
      cmod,
      ra_tgt,
      nullptr
    );
  }
}

/// Emit AArch64 compact forwarding stubs using O(1) kept-routine map `names-m`.
// local
[[nodiscard]] AlVal xa_obj_a64_compact_stubs_live_m(auto alts, auto names_m, auto ref_m, auto seen, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    const auto edge = al_head(alts);
    const auto orig = al_head(edge);
    const auto alt = al_tail(edge);
    const auto emit_p = al_and(
      (!(al_truthy(xa_sb_has_p(orig, seen)))),
      [&]() -> AlVal {
        return al_and(
          xa_sb_has_p(orig, ref_m),
          [&]() -> AlVal {
            return al_and(
              xa_sb_has_p(alt, names_m),
              [&]() -> AlVal {
                return (!(al_truthy(xa_sb_has_p(orig, names_m))));
              }
            );
          }
        );
      }
    );
    const auto next = al_if(al_truthy(emit_p), [&]() { return al_cons(al_list(al_sym("lbl"), orig), al_cons(al_list(al_sym("b"), alt), acc)); }, [&]() { return acc; });
    const auto seen1 = al_if(al_truthy(emit_p), [&]() { return xa_sb_put(orig, true, seen); }, [&]() { return seen; });
    return xa_obj_a64_compact_stubs_live_m(al_tail(alts), names_m, ref_m, seen1, next);
  }
}

/// Filter label list `ks` to those registered in `bclo-tbl`.
// local
[[nodiscard]] AlVal xa_obj_a64_bclo_filter(auto ks, auto bclo_tbl, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_obj_a64_bclo_filter(
      al_tail(ks),
      bclo_tbl,
      al_if(al_truthy(xa_sb_has_p(al_head(ks), bclo_tbl)), [&]() { return al_cons(al_head(ks), acc); }, [&]() { return acc; })
    );
  }
}

/// Compile AArch64 user/runtime IR and validate label/extern invariants, returning (code data bss-sz gdefs bss-lbls)
/// so `lmod`, `cmod`, `u-irs`, and `rt-irs` become unreachable before object assembly and serialization.
[[nodiscard]] AlVal xa_obj_a64_build_ir(auto cmod0, auto lmod, auto top_fn, auto fn_lbl_map, auto data_map, auto lib_p, auto lib_pfx, auto minos, auto exps, auto exts, auto tgt_desc, auto nursery_bytes, auto check_p) {
  const auto apple_p = xa_tgt_apple_p(tgt_desc);
  const auto bclo_tbl = xa_air_rt_bclo_table();
  const auto bclo_pre = xa_air_rt_collect_bclo_refs(lmod, cmod0);
  const auto cbs = xa_ffi_collect_callbacks(cmod0);
  const auto has_ffi = ((!al_is_null(exps)) || (!al_is_null(exts)) || (!al_is_null(cbs)));
  const auto uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod, bclo_pre);
  const auto shake_p = al_and(
    lib_p,
    [&]() -> AlVal {
      return ((al_is_pair(exps) || al_is_pair(cbs)) &&
        (!al_truthy(uses_jit_p)) &&
        (!al_truthy(xa_cmod_sandbox_p(cmod0))) &&
        al_is_null(xa_cmod_xcmprof(cmod0)));
    }
  );
  const auto shk_pr = al_if(al_truthy(shake_p), [&]() { return xa_obj_shake_user_lmod_pair(lmod, cmod0, top_fn, fn_lbl_map, lib_p, exps, cbs); }, [&]() { return al_list(lmod, nullptr, nullptr); });
  const auto lmod1 = al_nth(int64_t{0}, shk_pr);
  const auto kept_fns = al_nth(int64_t{1}, shk_pr);
  const auto kept_flbls = al_nth(int64_t{2}, shk_pr);
  const auto bclo_refs0 = al_if(al_truthy(shake_p), [&]() { return xa_air_rt_collect_bclo_refs(lmod1, cmod0); }, [&]() { return bclo_pre; });
  const auto bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, nullptr);
  const auto ra_tgt = xa_air_ra_target_a64();
  const auto ur = xa_obj_a64_compile_fns_nhr(
    xa_air_mod_funcs(lmod1),
    fn_lbl_map,
    data_map,
    cmod0,
    ra_tgt,
    xa_be_a64_user_nhr_fns(xa_air_mod_funcs(lmod1), cmod0),
    check_p,
    nullptr
  );
  const auto cmod2 = al_head(ur);
  const auto u_irs = al_tail(ur);
  if (al_truthy(lib_p) && al_truthy(xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "freestanding"))) {
    return xa_obj_build_a64_freestanding_ir(
      lmod1,
      cmod0,
      top_fn,
      exps,
      exts,
      cbs,
      lib_pfx,
      fn_lbl_map,
      u_irs
    );
  } else {
    const auto skip_leaf = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "opt-o0");
    const auto exp_idx0 = al_if((al_truthy(lib_p) && al_is_pair(exps) && (!al_truthy(skip_leaf))), [&]() { return xa_be_a64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, AlMap{}); }, [&]() { return nullptr; });
    const auto exp_md = al_if((al_truthy(exp_idx0) && al_is_pair(xa_air_mod_data(lmod1))), [&]() { return xa_be_leaf_mod_data_pack(xa_air_mod_data(lmod1)); }, [&]() { return nullptr; });
    const auto exp_idx = al_if((al_truthy(exp_idx0) && al_truthy(exp_md)), [&]() { return al_put(exp_idx0, al_sym("xa-leaf-mod-data"), exp_md); }, [&]() { return exp_idx0; });
    const auto exp_ir = xa_obj_a64_emit_tramps_indexed(
      exps,
      lib_pfx,
      tgt_desc,
      fn_lbl_map,
      lib_p,
      exp_idx,
      xa_be_a64_use_lse_p(cmod0),
      nullptr
    );
    const auto cb_ir = xa_be_a64_emit_callback_tramps_lse(
      cbs,
      lib_p,
      tgt_desc,
      fn_lbl_map,
      xa_be_a64_use_lse_p(cmod0)
    );
    const auto sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs);
    const auto main_ir0 = [&]() -> AlVal {
      if (al_truthy(lib_p)) {
        return nullptr;
      } else if (al_truthy(apple_p)) {
        return xa_be_a64_emit_darwin_main_sized(
          xa_obj_pick_entry_lbl(fn_lbl_map),
          tgt_desc,
          nursery_bytes
        );
      } else {
        return xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(fn_lbl_map), nursery_bytes);
      }
    }();
    const auto u_refs0 = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod1), nullptr);
    const auto eb_p = al_and(
      lib_p,
      [&]() -> AlVal {
        return al_and(
          xa_ffi_tgt_has_eb_host_p(tgt_desc),
          [&]() -> AlVal {
            return al_or(
              (!al_truthy(xa_obj_lmod_opt_size_p(lmod1))),
              [&]() -> AlVal {
                return xa_obj_refs_use_eb_p(u_refs0);
              }
            );
          }
        );
      }
    );
    const auto entry_ir = [&]() -> AlVal {
      if (al_truthy(lib_p)) {
        return xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p);
      } else if (al_truthy(sa_p)) {
        return xa_obj_a64_sa_anchor_main(main_ir0);
      } else {
        return main_ir0;
      }
    }();
    const auto exact_p = (!al_truthy(uses_jit_p));
    const auto ir_refs = [&]() -> AlVal {
      if (al_truthy(uses_jit_p)) {
        return nullptr;
      } else {
        return xa_obj_a64_irs_rt_refs(
          al_cons(entry_ir, al_cons(exp_ir, al_cons(cb_ir, u_irs))),
          AlMap{},
          nullptr
        );
      }
    }();
    const auto eb_roots = al_if(al_truthy(eb_p), [&]() { return xa_ffi_eb_rt_roots(); }, [&]() { return nullptr; });
    const auto extra_roots = xa_append_fast(
      eb_roots,
      xa_obj_a64_jit_roots(
        uses_jit_p,
        xa_obj_a64_darwin_main_roots(
          apple_p,
          lib_p,
          xa_obj_rt_roots_for_opts(cmod2, lib_p, has_ffi, exact_p, nullptr, ir_refs, bclo_flbls)
        )
      )
    );
    const auto ffi_fl = al_if(al_truthy(uses_jit_p), [&]() { return al_cons(true, true); }, [&]() { return xa_obj_ffi_ty_flags(exps, exts, cbs); });
    const auto obj_alts = [&]() -> AlVal {
      if (al_truthy(uses_jit_p)) {
        return nullptr;
      } else {
        return xa_air_rt_compact_obj_alts_ext(
          u_refs0,
          extra_roots,
          lib_p,
          has_ffi,
          al_head(ffi_fl),
          al_tail(ffi_fl),
          cmod2
        );
      }
    }();
    const auto link_mode = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return al_cons((al_truthy(lib_p) ? al_sym("compact-lib") : al_sym("compact")), obj_alts); });
    const auto raw = xa_air_rt_shaken_raw_from_refs_opts(tgt_desc, u_refs0, extra_roots, link_mode, nullptr);
    const auto rt_mod_data = al_nth(int64_t{0}, raw);
    const auto rt_rforms0 = al_nth(int64_t{1}, raw);
    const auto rt_sigs = al_nth(int64_t{2}, raw);
    const auto rt_lbl_map = al_nth(int64_t{3}, raw);
    const auto rt_names_m = xa_air_rt_rform_names_map(rt_rforms0, AlMap{});
    const auto rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, AlMap{});
    const auto cmod2p = xa_air_preintern_data_loop(rt_mod_data, cmod2);
    const auto pswap = xa_obj_a64_apple_pthread_swap_rforms(
      al_or(apple_p, [&]() -> AlVal { return xa_tgt_android_p(tgt_desc); }),
      rt_rforms0,
      rt_names_m
    );
    const auto rr = xa_obj_a64_compile_rt_rforms(
      al_head(pswap),
      tgt_desc,
      rt_sigs,
      rt_lbl_map,
      rt_dm,
      cmod2p,
      ra_tgt
    );
    const auto cmod3 = al_head(rr);
    const auto rt_irs = al_tail(rr);
    const auto ipr = xa_be_a64_init_program_ir(cmod3, top_fn, fn_lbl_map);
    const auto modf = al_head(ipr);
    const auto init_ir = al_tail(ipr);
    const auto t_refs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_a64_irs_collect_ref_lbls(rt_irs, xa_obj_a64_irs_collect_ref_lbls(u_irs, AlMap{})); });
    const auto bclo_refs = [&]() -> AlVal {
      if (al_truthy(uses_jit_p)) {
        return al_map_keys(bclo_tbl);
      } else {
        return xa_be_a64_merge_bclos(
          bclo_refs0,
          xa_be_a64_merge_bclos(
            xa_obj_a64_bclo_filter(al_map_keys(t_refs), bclo_tbl, nullptr),
            xa_air_rt_bclo_refs_from_fn_lists(nullptr, rt_mod_data, modf, bclo_tbl)
          )
        );
      }
    }();
    const auto code_refs = [&]() -> AlVal {
      if (al_truthy(uses_jit_p)) {
        return nullptr;
      } else {
        [[maybe_unused]] const auto _x_th_1 = xa_obj_x64_collect_ref_lbls(
          xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls),
          t_refs
        );
        [[maybe_unused]] const auto _x_th_2 = xa_obj_a64_collect_ref_lbls(entry_ir, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_a64_collect_ref_lbls(exp_ir, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_obj_a64_collect_ref_lbls(cb_ir, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_obj_a64_collect_ref_lbls(init_ir, _x_th_4);
        return xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, _x_th_5);
      }
    }();
    const auto udata0 = xa_be_a64_x86data_to_a64_loop(
      xa_build_user_data_shaken_fns(modf, code_refs, kept_fns, kept_flbls),
      nullptr
    );
    const auto udata = al_if(al_truthy(sa_p), [&]() { return xa_append_fast(udata0, xa_obj_a64_sa_anchor_data()); }, [&]() { return udata0; });
    const auto pre_refs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_a64_collect_ref_lbls(udata, code_refs); });
    const auto shani_p = al_or(
      uses_jit_p,
      [&]() -> AlVal {
        return xa_sb_has_p("rt_sha256_blocks_shani", pre_refs);
      }
    );
    const auto crc32c_p = al_or(uses_jit_p, [&]() -> AlVal { return xa_sb_has_p("rt_crc32c_hw", pre_refs); });
    const auto cpu_det_p = al_or(
      uses_jit_p,
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(apple_p)),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(lib_p)),
              [&]() -> AlVal {
                return xa_sb_has_p("a64_detect_cpu_features", pre_refs);
              }
            );
          }
        );
      }
    );
    const auto tramp_base = xa_append_fast(
      xa_obj_a64_rt_tramps_shaken(
        al_or(apple_p, [&]() -> AlVal { return xa_tgt_android_p(tgt_desc); }),
        al_or(lib_p, [&]() -> AlVal { return has_ffi; }),
        uses_jit_p,
        xa_sb_has_p("rt_gc_run", rt_names_m),
        pre_refs,
        shani_p,
        crc32c_p,
        cpu_det_p
      ),
      al_tail(pswap)
    );
    const auto pthr_ir = [&]() -> AlVal {
      if (al_truthy(apple_p) ||
        ((!al_truthy(uses_jit_p)) && (!(al_truthy(xa_sb_has_p("rt_thr_pthread_start", pre_refs)))))) {
        return nullptr;
      } else {
        return xa_be_a64_emit_pthread_start_tramp();
      }
    }();
    const auto stub_refs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_a64_collect_ref_lbls(pthr_ir, xa_obj_a64_collect_ref_lbls(tramp_base, pre_refs)); });
    const auto cstubs = al_if(al_truthy(uses_jit_p), [&]() { return nullptr; }, [&]() { return xa_obj_a64_compact_stubs_live_m(obj_alts, rt_names_m, stub_refs, AlMap{}, nullptr); });
    const auto tramp_ir = xa_append_fast(tramp_base, cstubs);
    const auto code_all = xa_obj_flatten_irs_rev(
      al_list(
        entry_ir,
        exp_ir,
        cb_ir,
        tramp_ir,
        pthr_ir,
        xa_obj_flatten_irs_rev(rt_irs, nullptr),
        xa_obj_flatten_irs_rev(u_irs, nullptr),
        init_ir
      ),
      nullptr
    );
    const auto rt_data_pal = xa_be_a64_rt_data_pal(apple_p);
    const auto jit_syms = xa_obj_a64_jit_syms(
      uses_jit_p,
      rt_lbl_map,
      tramp_ir,
      rt_irs,
      xa_append_fast(
        xa_be_a64_rt_data_for_opts_tgt(bclo_refs, nullptr, tgt_desc, minos),
        rt_data_pal
      )
    );
    const auto rt_raw0 = xa_append_fast(
      xa_be_a64_rt_data_for_opts_tgt(bclo_refs, jit_syms, tgt_desc, minos),
      rt_data_pal
    );
    const auto rt_raw = al_if(al_truthy(uses_jit_p), [&]() { return rt_raw0; }, [&]() { return xa_obj_a64_shake_rt_data_loop(rt_raw0, stub_refs, nullptr, nullptr, nullptr, nullptr); });
    const auto rt_split = xa_rt_bss_split(rt_raw, al_sym("lbl"), al_sym("zeros"));
    const auto data_all = xa_append_fast(al_head(rt_split), udata);
    const auto exp_csyms = xa_obj_export_c_syms(exps, nullptr);
    const auto gdefs = al_if(al_truthy(lib_p), [&]() { return xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms); }, [&]() { return al_cons("main", exp_csyms); });
    const auto watch = xa_obj_str_set_loop(gdefs, AlMap{});
    [[maybe_unused]] const auto _dup = xa_obj_a64_check_dup_labels(
      data_all,
      watch,
      xa_obj_a64_check_dup_labels(code_all, watch, AlMap{})
    );
    [[maybe_unused]] const auto _xcol = xa_obj_check_extern_collisions(
      exts,
      xa_obj_a64_label_set(
        data_all,
        xa_obj_a64_label_set(code_all, xa_obj_pair_key_set(al_tail(al_tail(rt_split)), AlMap{}))
      )
    );
    return al_list(
      code_all,
      data_all,
      al_head(al_tail(rt_split)),
      gdefs,
      al_tail(al_tail(rt_split)),
      xa_cmod_xcmdbg(modf)
    );
  }
}

/// Assemble an AArch64 ObjBundle from lowered IR in its own frame so `code-all`/`data-all` die before serialization.
[[nodiscard]] AlVal xa_obj_a64_build_bundle(auto ir, auto lib_p, auto lib_pfx, auto minos, auto sdk, auto exts, auto tgt_desc) {
  const auto opts = al_list(
    al_cons(al_sym("lib-p"), lib_p),
    al_cons(al_sym("lib-pfx"), al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; })),
    al_cons(al_sym("minos"), xa_obj_parse_ver(minos)),
    al_cons(al_sym("sdk"), xa_obj_parse_ver(sdk)),
    al_cons(al_sym("bss-lbls"), al_nth(int64_t{4}, ir))
  );
  const auto bundle = xa_obj_leaf_attach(
    xa_be_a64_emit_obj_bundle(
      al_nth(int64_t{0}, ir),
      al_nth(int64_t{1}, ir),
      al_nth(int64_t{2}, ir),
      al_nth(int64_t{3}, ir),
      nullptr,
      tgt_desc,
      opts
    ),
    al_nth(int64_t{0}, ir),
    "aarch64",
    xa_be_leaf_gm_exports(al_nth(int64_t{3}, ir), lib_p, lib_pfx)
  );
  [[maybe_unused]] const auto _xchk = xa_obj_check_exts(xa_obj_b_exts(bundle), xa_obj_allowed_exts_td(exts, tgt_desc));
  return bundle;
}

/// Emit AArch64 relocatable ELF64 or Apple Mach-O .o bytes from prepared cmod, user lmod, and target options.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_finish_a64(auto cmod0, auto lmod, auto top_fn, auto fn_lbl_map, auto data_map, auto lib_p, auto lib_pfx, auto minos, auto sdk, auto exps, auto exts, auto tgt_desc, auto nursery_bytes, auto check_p) {
  const auto ir = xa_obj_a64_build_ir(
    cmod0,
    lmod,
    top_fn,
    fn_lbl_map,
    data_map,
    lib_p,
    lib_pfx,
    minos,
    exps,
    exts,
    tgt_desc,
    nursery_bytes,
    check_p
  );
  const auto dctx = al_nth(int64_t{5}, ir);
  const auto bundle = xa_obj_a64_build_bundle(ir, lib_p, lib_pfx, minos, sdk, exts, tgt_desc);
  const auto dbg = al_if((al_is_pair(tgt_desc) && (!al_truthy(xa_tgt_wasm_p(tgt_desc)))), [&]() { return al_nth(int64_t{8}, tgt_desc); }, [&]() { return nullptr; });
  if (al_truthy(xa_tgt_apple_p(tgt_desc))) {
    const auto sp = al_if(al_is_null(dbg), [&]() { return al_cons(bundle, nullptr); }, [&]() { return xa_dwo_split_xdbg_bundle(bundle); });
    const auto pb = xa_obj_prune_bss_bundle(al_head(sp));
    const auto obj = xa_obj_leaf_apple_emit(pb, tgt_desc);
    if (al_is_null(dbg)) {
      return obj;
    } else {
      const auto tt = xa_cmod_typtbl(cmod0);
      const auto extra = std::vector<AlVal>{
        al_tail(sp),
        dctx,
        xa_cmod_xcmfuns(cmod0),
        al_if(al_is_pair(tt), [&]() { return al_head(tt); }, [&]() { return nullptr; }),
        xa_obj_b_leaf_unw(pb),
      };
      return xa_dwarf_obj_macho_add_ext(
        obj,
        dbg,
        al_cons(xa_obj_b_locals(pb), xa_obj_b_globals(pb)),
        extra
      );
    }
  } else if (al_is_null(dbg)) {
    return xa_obj_elf_emit(bundle);
  } else {
    const auto sp = xa_dwo_split_xdbg_bundle(bundle);
    const auto obj = xa_obj_elf_emit(al_head(sp));
    const auto tt = xa_cmod_typtbl(cmod0);
    const auto extra = std::vector<AlVal>{
      al_tail(sp),
      dctx,
      xa_cmod_xcmfuns(cmod0),
      al_if(al_is_pair(tt), [&]() { return al_head(tt); }, [&]() { return nullptr; }),
      xa_obj_b_leaf_unw(al_head(sp)),
    };
    return xa_dwarf_obj_add_ext(obj, dbg, extra);
  }
}

/// Find the last '/' index in path string s, or -1 if none.
[[nodiscard]] AlVal xa_obj_last_slash_loop(auto s, auto i, auto last) {
  if (i >= al_len(s)) {
    return last;
  } else {
    return xa_obj_last_slash_loop(
      s,
      al_fx_add(i, int64_t{1}),
      al_if((al_at(s, i) == int64_t{47}), [&]() { return i; }, [&]() { return last; })
    );
  }
}

/// Return the filename basename component of a POSIX path.
[[nodiscard]] AlVal xa_obj_path_basename(auto p) {
  const auto idx = xa_obj_last_slash_loop(p, int64_t{0}, int64_t{-1});
  if (idx < int64_t{0}) {
    return p;
  } else {
    return al_sub(p, al_fx_add(idx, int64_t{1}), al_len(p));
  }
}

/// Strip trailing underscores from an identifier string for Clang module naming.
[[nodiscard]] AlVal xa_obj_strip_trail_us(auto s) {
  const auto n = al_len(s);
  if ((n > int64_t{0}) && (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{95})) {
    return xa_obj_strip_trail_us(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return s;
  }
}

/// Sanitize a filename stem into a valid Clang/Swift module identifier.
[[nodiscard]] AlVal xa_obj_sanitize_modname_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{46}) {
      return acc;
    } else if (((c >= int64_t{65}) && (c <= int64_t{90})) ||
      ((c >= int64_t{97}) && (c <= int64_t{122})) ||
      ((c >= int64_t{48}) && (c <= int64_t{57})) ||
      (c == int64_t{95})) {
      return xa_obj_sanitize_modname_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_cat(acc, al_sub(s, i, al_fx_add(i, int64_t{1})))
      );
    } else {
      return xa_obj_sanitize_modname_loop(s, al_fx_add(i, int64_t{1}), n, al_cat(acc, "_"));
    }
  }
}

/// Split a POSIX path into its non-empty, non-"." components (acc is the reversed component list so far).
[[nodiscard]] AlVal xa_obj_path_comps_loop(auto p, auto i, auto seg, auto acc) {
  if (i >= al_len(p)) {
    const auto c = al_sub(p, seg, i);
    return al_reverse(al_if(((al_len(c) == int64_t{0}) || al_equal(c, ".")), [&]() { return acc; }, [&]() { return al_cons(c, acc); }));
  } else if (al_at(p, i) == int64_t{47}) {
    const auto c = al_sub(p, seg, i);
    return xa_obj_path_comps_loop(
      p,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      al_if(((al_len(c) == int64_t{0}) || al_equal(c, ".")), [&]() { return acc; }, [&]() { return al_cons(c, acc); })
    );
  } else {
    return xa_obj_path_comps_loop(p, al_fx_add(i, int64_t{1}), seg, acc);
  }
}

/// Drop the common leading components of two component lists, returning (rest-a . rest-b).
[[nodiscard]] AlVal xa_obj_drop_common(auto a, auto b) {
  if (al_is_pair(a) && al_is_pair(b) && al_equal(al_head(a), al_head(b))) {
    return xa_obj_drop_common(al_tail(a), al_tail(b));
  } else {
    return al_cons(a, b);
  }
}

/// Prepend one "../" per remaining modulemap-directory component onto the header suffix.
[[nodiscard]] AlVal xa_obj_dotdot_loop(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_obj_dotdot_loop(al_fx_sub(n, int64_t{1}), al_cat("../", acc));
  }
}

/// Join path components with "/".
[[nodiscard]] AlVal xa_obj_join_comps(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else if (al_len(acc) == int64_t{0}) {
    return xa_obj_join_comps(al_tail(cs), al_head(cs));
  } else {
    return xa_obj_join_comps(al_tail(cs), al_cat(acc, al_cat("/", al_head(cs))));
  }
}

/// Return t when string s starts with "/".
[[nodiscard]] AlVal xa_obj_abs_path_p(auto s) {
  return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{47}));
}

/// Resolve "." and ".." components lexically (".." above the root stays at the root); returns the normalized list.
[[nodiscard]] AlVal xa_obj_norm_dots_loop(auto cs, auto acc) {
  if (al_is_null(cs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(cs), "..")) {
    return xa_obj_norm_dots_loop(
      al_tail(cs),
      al_if(al_is_pair(acc), [&]() { return al_tail(acc); }, [&]() { return acc; })
    );
  } else {
    return xa_obj_norm_dots_loop(al_tail(cs), al_cons(al_head(cs), acc));
  }
}

/// Absolute normalized component list of path p, joining a relative p onto the absolute cwd first.
[[nodiscard]] AlVal xa_obj_abs_comps(auto p, auto cwd) {
  return xa_obj_norm_dots_loop(
    [&]() -> AlVal {
      if (al_truthy(xa_obj_abs_path_p(p))) {
        return xa_obj_path_comps_loop(p, int64_t{0}, int64_t{0}, nullptr);
      } else {
        return xa_append_fast(
          xa_obj_path_comps_loop(cwd, int64_t{0}, int64_t{0}, nullptr),
          xa_obj_path_comps_loop(p, int64_t{0}, int64_t{0}, nullptr)
        );
      }
    }(),
    nullptr
  );
}

/// Path of the header as written inside module.modulemap (clang resolves it against the modulemap's directory):
/// both paths are made absolute against cwd and normalized, then the header is referenced relative to the
/// modulemap directory, or by its absolute path when cwd is unknown for a relative input.
[[nodiscard]] AlVal xa_obj_modmap_hdr_ref(auto modmap_path, auto hdr_path, auto cwd) {
  const auto cwd_ok = al_and(al_is_str(cwd), [&]() -> AlVal { return xa_obj_abs_path_p(cwd); });
  if ((!al_truthy(cwd_ok)) &&
    (!(al_truthy(xa_obj_abs_path_p(modmap_path)) && al_truthy(xa_obj_abs_path_p(hdr_path))))) {
    return hdr_path;
  } else {
    const auto mm = xa_obj_abs_comps(modmap_path, cwd);
    const auto mm_dir = al_if(al_is_pair(mm), [&]() { return al_reverse(al_tail(al_reverse(mm))); }, [&]() { return nullptr; });
    const auto hc = xa_obj_abs_comps(hdr_path, cwd);
    const auto pr = xa_obj_drop_common(mm_dir, hc);
    if (al_is_pair(al_tail(pr))) {
      return xa_obj_dotdot_loop(xa_list_len(al_head(pr)), xa_obj_join_comps(al_tail(pr), ""));
    } else {
      return al_cat("/", xa_obj_join_comps(hc, ""));
    }
  }
}

/// Current working directory for modulemap header references, or nil when getcwd fails (or under the Stage-0 VM).
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_safe_cwd() {
  const auto r = al_try([=]() -> AlVal {
    return sys_getcwd();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r))) {
    return al_at_c<1>(r);
  } else {
    return nullptr;
  }
}

/// Return t when s is a valid Clang/Swift modulemap module identifier (C identifier, non-keyword).
[[nodiscard]] AlVal xa_obj_modname_ok_p(auto s) {
  return xa_ffi_modulemap_name_valid_p(s);
}

/// Derive the modulemap module name from the header file stem (Foo.h -> Foo), else lib-pfx, else AlienModule.
[[nodiscard]] AlVal xa_obj_modmap_name(auto lib_pfx, auto hdr_path) {
  const auto b = xa_obj_path_basename(hdr_path);
  const auto s0 = xa_obj_sanitize_modname_loop(b, int64_t{0}, al_len(b), "");
  const auto p0 = al_if(al_is_str(lib_pfx), [&]() { return xa_obj_strip_trail_us(lib_pfx); }, [&]() { return ""; });
  if (al_truthy(xa_obj_modname_ok_p(s0))) {
    return s0;
  } else if (al_truthy(xa_obj_modname_ok_p(p0))) {
    return p0;
  } else {
    return "AlienModule";
  }
}

/// End-to-end multi-target object compiler with optional C99 header and Clang/Swift modulemap emission.
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj_opts(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto modmap_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto nursery_bytes) {
  return xa_compile_air_obj_opts_stash(
    forms,
    tgt_desc,
    out_obj_path,
    lib_p,
    lib_pfx,
    hdr_path,
    modmap_path,
    minos,
    sdk,
    caps_str,
    shk,
    o2,
    contracts,
    tc_mode,
    nursery_bytes,
    nullptr
  );
}

/// Frontend, AIR-H lowering, and AIR-L optimization stage for object builds; returns only the minimized payload
/// `(cmod0p lmod top-fn fn-lbl-map data-map exps exts)` so `forms` and `hmod` die before target codegen.
// effects: (!io !fs-ro !try !jit)
[[nodiscard]] AlVal xa_obj_prep_lmod(auto forms, auto td, auto lib_p, auto pfx, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto allow_stash) {
  return xa_obj_prep_lmod_fpc(
    forms,
    td,
    lib_p,
    pfx,
    minos,
    sdk,
    caps_str,
    shk,
    o2,
    contracts,
    tc_mode,
    allow_stash,
    nullptr
  );
}

/// Collect `xa-air-par-lower-chunk` results into `(funcs . data)`, propagating the first worker error in LPT bucket order if any.
// local
[[nodiscard]] AlVal xa_obj_collect_lower_res(auto res_vec, int64_t i, int64_t n, auto facc_rev, auto dacc_rev) {
  if (i >= n) {
    return xa_air_ok(al_cons(al_reverse(facc_rev), al_reverse(dacc_rev)));
  } else {
    const auto cr = al_vec_ref(res_vec, i);
    if (al_truthy(xa_air_err_p(cr))) {
      return cr;
    } else {
      const auto pl = al_tail(cr);
      return xa_obj_collect_lower_res(
        res_vec,
        al_fx_add(i, int64_t{1}),
        n,
        xa_rev_prepend(al_head(pl), facc_rev),
        xa_rev_prepend(al_tail(pl), dacc_rev)
      );
    }
  }
}

/// Lower `cmod` to AIR-H using deterministic LPT `pmap-vec` when `>= 64` defs and no FFI callbacks.
// local
[[nodiscard]] AlVal xa_obj_lower_cmod_par(auto cmod, auto top_fn) {
  if (xa_list_len(xa_cmod_xcmfunord(cmod)) < int64_t{64}) {
    return xa_air_l_lower_mod_cmod_opts(cmod, top_fn, al_list("module", true, nullptr));
  } else {
    const auto cb_map = xa_ffi_collect_callback_map(cmod);
    const auto has_cb = ((!al_is_null(cb_map)) && (al_len(cb_map) > int64_t{0}));
    if (al_truthy(has_cb)) {
      return xa_air_l_lower_mod_cmod_opts(cmod, top_fn, al_list("module", true, nullptr));
    } else {
      const auto tfn = [&]() -> AlVal {
        if (al_is_null(top_fn)) {
          return "xa_main";
        } else if (al_is_str(top_fn) && (al_len(top_fn) > int64_t{0})) {
          return top_fn;
        } else {
          const auto ts = xa_air_ident_str(top_fn);
          if (al_is_str(ts)) {
            return ts;
          } else {
            return "xa_main";
          }
        }
      }();
      const auto sr = xa_air_l_scan_cmod(cmod, tfn, nullptr);
      if (al_truthy(xa_air_err_p(sr))) {
        return sr;
      } else {
        const auto sigs = al_nth(int64_t{0}, al_tail(sr));
        const auto defs = al_nth(int64_t{1}, al_tail(sr));
        const auto n = xa_list_len(defs);
        const auto pure_clo = xa_air_l_cmod_pure_clo_p(cmod, true);
        const auto has_ext = xa_air_l_has_extern_c_sigs_p(sigs);
        const auto mr = [&]() -> AlVal {
          if (n < int64_t{64}) {
            return xa_air_par_lower_chunk(al_list(int64_t{0}, defs, sigs, tfn, pure_clo));
          } else {
            const auto chunks = xa_air_lpt_partition(
              xa_air_weight_defs_loop(defs, nullptr),
              xa_air_choose_nchunks(n, nullptr)
            );
            const auto tasks = xa_air_mk_lower_tasks(chunks, int64_t{0}, sigs, tfn, pure_clo, nullptr);
            return xa_obj_collect_lower_res(
              al_pmap(xa_air_par_lower_chunk, tasks),
              int64_t{0},
              al_len(tasks),
              nullptr,
              nullptr
            );
          }
        }();
        if (al_truthy(xa_air_err_p(mr))) {
          return mr;
        } else {
          const auto fns0 = al_head(al_tail(mr));
          const auto fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(fns0, nullptr), cmod, tfn, cb_map);
          const auto mattrs = al_list("target-independent");
          return xa_air_ok(xa_air_mk_mod("module", al_tail(al_tail(mr)), fns, mattrs));
        }
      }
    }
  }
}

/// `xa-obj-prep-lmod` with explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for `--` CLI fallback).
// effects: (!io !fs-ro !try !jit)
[[nodiscard]] AlVal xa_obj_prep_lmod_fpc(auto forms, auto td, auto lib_p, auto pfx, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto allow_stash, auto fp_contract) {
  const auto fs_p = (al_is_pair(o2) && al_eq(al_head(o2), al_sym("fs")));
  const auto o2_real = al_if(al_truthy(fs_p), [&]() { return al_tail(o2); }, [&]() { return o2; });
  const auto o0_p = al_eq(o2_real, al_sym("o0"));
  const auto mt_opts = xa_mt_opts_mk_cli(td, true, lib_p, pfx, minos, sdk, xa_be_a64_cli_lse_p());
  const auto cmod0a = xa_xao_cmod_fp_contract_mode(
    xa_air_prep_cmod_mt_stash(
      forms,
      caps_str,
      shk,
      al_if(al_truthy(o0_p), [&]() { return nullptr; }, [&]() { return o2_real; }),
      contracts,
      tc_mode,
      mt_opts,
      allow_stash
    ),
    fp_contract
  );
  const auto wdbg = al_if((al_truthy(xa_tgt_wasm_p(td)) && (!(al_is_null(al_nth(int64_t{8}, td))))), [&]() { return al_get(al_nth(int64_t{8}, td), "dbg"); }, [&]() { return nullptr; });
  const auto odbg = al_if((al_is_pair(td) && (!al_truthy(xa_tgt_wasm_p(td)))), [&]() { return al_nth(int64_t{8}, td); }, [&]() { return nullptr; });
  const auto dctx = [&]() -> AlVal {
    if (!al_is_null(wdbg)) {
      return xa_dws_ctx(al_nth(int64_t{1}, wdbg));
    } else if (al_is_pair(odbg) && (xa_list_len(odbg) > int64_t{5})) {
      return al_nth(int64_t{5}, odbg);
    } else {
      return nullptr;
    }
  }();
  const auto cmod0 = al_if(al_is_null(dctx), [&]() { return cmod0a; }, [&]() { return xa_cmod_upd(cmod0a, al_sym(":dbg"), dctx); });
  const auto ffi = xa_cmod_ffi(cmod0);
  const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
  const auto exps = al_if(al_is_pair(ffi), [&]() { return al_tail(ffi); }, [&]() { return nullptr; });
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto lr = xa_obj_lower_cmod_par(cmod0, top_fn);
  const auto hmod0 = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto hmod1 = al_if(al_truthy(xa_obj_wasm_no_simd_p(td)), [&]() { return xa_obj_no_loop_vec_mod(hmod0); }, [&]() { return hmod0; });
  const auto hmod2 = al_if(al_truthy(xa_obj_wasm_compact_p(td)), [&]() { return xa_obj_add_fn_attr_mod(hmod1, "wasm-compact"); }, [&]() { return hmod1; });
  const auto hmod2b = [&]() -> AlVal {
    if (al_truthy(xa_tgt_wasm_p(td))) {
      return xa_obj_add_fn_attr_mod(hmod2, "tgt-wasm");
    } else if (al_truthy(xa_tgt_a64_p(td))) {
      return xa_obj_add_fn_attr_mod(hmod2, "tgt-a64");
    } else {
      return hmod2;
    }
  }();
  const auto hmod3 = al_if(al_eq(o2_real, al_sym("size")), [&]() { return xa_obj_add_fn_attr_mod(hmod2b, "opt-size"); }, [&]() { return hmod2b; });
  const auto hmod4 = [&]() -> AlVal {
    if (al_truthy(o0_p)) {
      return xa_air_mk_mod(
        xa_air_mod_name(hmod3),
        xa_air_mod_data(hmod3),
        xa_air_mod_funcs(hmod3),
        al_cons("opt-o0", xa_air_mod_attrs(hmod3))
      );
    } else {
      return hmod3;
    }
  }();
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(fs_p)) {
      return xa_air_mk_mod(
        xa_air_mod_name(hmod4),
        xa_air_mod_data(hmod4),
        xa_air_mod_funcs(hmod4),
        al_cons("freestanding", xa_air_mod_attrs(hmod4))
      );
    } else {
      return hmod4;
    }
  }();
  const auto mod_data = xa_air_mod_data(hmod);
  const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
  const auto lmod0 = xa_air_opt_compile_hmod(o0_p, hmod);
  const auto lmod = al_if(al_truthy(xa_tgt_wasm_p(td)), [&]() { return xa_obj_wasm_unspec_print_mod(lmod0); }, [&]() { return lmod0; });
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
  const auto lam_dacc = xa_air_emit_lam_clos_loop(
    lfuncs,
    fn_lbl_map,
    top_fn,
    xa_cmod_xcmfuns(cmod0),
    xa_cmod_xcmdata(cmod0)
  );
  const auto cmod0b = xa_cmod_upd(cmod0, al_sym(":data"), lam_dacc);
  const auto cmod0p = xa_air_preintern_data_loop(mod_data, cmod0b);
  return al_list(cmod0p, lmod, top_fn, fn_lbl_map, data_map, exps, exts);
}

/// Rewrite `rt_b_print_str` / `rt_b_print_err_str` calls back to `rt_b_print` / `rt_b_print_err` for wasm32
/// so `xa-be-wasm-spec-print-mod` applies its inline Wasm string-print specialization.
// local
[[nodiscard]] AlVal xa_obj_wasm_unspec_name(auto nm) {
  if (al_equal(nm, "rt_b_print_str")) {
    return "rt_b_print";
  } else if (al_equal(nm, "rt_b_print_err_str")) {
    return "rt_b_print_err";
  } else {
    return nullptr;
  }
}

/// Rewrite `call.rt` instructions `i..n-1` in block instruction vector `insts` for `xa-obj-wasm-unspec-print-mod`.
// local
[[nodiscard]] AlVal xa_obj_wasm_unspec_insts(auto insts, auto i, auto n, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto args = xa_air_inst_args(ins);
    const auto rep = [&]() -> AlVal {
      if (al_equal(op, "call.rt") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym"))) {
        return xa_obj_wasm_unspec_name(al_str(xa_air_v_op_arg1(al_head(args))));
      } else {
        return nullptr;
      }
    }();
    return xa_obj_wasm_unspec_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons([&]() -> AlVal {
        if (al_is_null(rep)) {
          return ins;
        } else {
          return xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            op,
            al_cons(al_list(al_sym("imm-sym"), rep), al_tail(args)),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
          );
        }
      }(), acc)
    );
  }
}

/// Rewrite `tailcall.rt` terminators and block instructions `bi..nb-1` in `blks` for `xa-obj-wasm-unspec-print-mod`.
// local
[[nodiscard]] AlVal xa_obj_wasm_unspec_blks(auto blks, auto bi, auto nb, auto acc) {
  if (bi >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto b = xa_air_v_blk_at(blks, bi);
    const auto insts = xa_air_blk_insts(b);
    const auto t0 = xa_air_blk_term(b);
    const auto top = al_if(al_is_null(t0), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(t0)); });
    const auto targs = al_if(al_is_null(t0), [&]() { return nullptr; }, [&]() { return xa_air_term_args(t0); });
    const auto trep = [&]() -> AlVal {
      if (al_equal(top, "tailcall.rt") &&
        al_is_pair(targs) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("imm-sym"))) {
        return xa_obj_wasm_unspec_name(al_str(xa_air_v_op_arg1(al_head(targs))));
      } else {
        return nullptr;
      }
    }();
    const auto t1 = [&]() -> AlVal {
      if (al_is_null(trep)) {
        return t0;
      } else {
        return xa_air_mk_term(
          top,
          al_cons(al_list(al_sym("imm-sym"), trep), al_tail(targs)),
          xa_air_term_src(t0),
          xa_air_term_attrs(t0)
        );
      }
    }();
    return xa_obj_wasm_unspec_blks(
      blks,
      al_fx_add(bi, int64_t{1}),
      nb,
      al_cons(xa_air_mk_blk(
        xa_air_blk_id(b),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_obj_wasm_unspec_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), nullptr),
        t1,
        xa_air_blk_attrs(b)
      ), acc)
    );
  }
}

/// Apply `xa-obj-wasm-unspec-blks` across all functions in `fns`.
// local
[[nodiscard]] AlVal xa_obj_wasm_unspec_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fns);
    const auto blks = xa_air_fn_blocks(f);
    return xa_obj_wasm_unspec_fns(
      al_tail(fns),
      al_cons(xa_air_mk_fn(
        xa_air_fn_name(f),
        xa_air_fn_params(f),
        xa_air_fn_rets(f),
        xa_air_fn_effects(f),
        xa_air_fn_caps(f),
        xa_obj_wasm_unspec_blks(blks, int64_t{0}, xa_air_v_nblks(blks), nullptr),
        xa_air_fn_valtbl(f),
        xa_air_fn_valord(f),
        xa_air_fn_blkidx(f),
        xa_air_fn_attrs(f)
      ), acc)
    );
  }
}

/// Restore `rt_b_print`/`rt_b_print_err` names in lowered `lmod` for wasm32 so Wasm diet specializes them inline.
// local
[[nodiscard]] AlVal xa_obj_wasm_unspec_print_mod(auto lmod) {
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    xa_obj_wasm_unspec_fns(xa_air_mod_funcs(lmod), nullptr),
    xa_air_mod_attrs(lmod)
  );
}

/// True when a wasm32 descriptor carries --wasm-no-simd (or the --wasm-embedded preset) in its slot-8 option map.
[[nodiscard]] AlVal xa_obj_wasm_no_simd_p(auto td) {
  const auto wo = al_nth(int64_t{8}, td);
  return al_and(
    (!al_is_null(wo)),
    [&]() -> AlVal {
      return al_and(xa_tgt_wasm_p(td), [&]() -> AlVal { return (!(al_is_null(al_get(wo, "no-simd")))); });
    }
  );
}

/// True when a wasm32 descriptor carries --wasm-compact in its slot-8 option map.
[[nodiscard]] AlVal xa_obj_wasm_compact_p(auto td) {
  const auto wo = al_nth(int64_t{8}, td);
  return al_and(
    (!al_is_null(wo)),
    [&]() -> AlVal {
      return al_and(xa_tgt_wasm_p(td), [&]() -> AlVal { return (!(al_is_null(al_get(wo, "compact")))); });
    }
  );
}

/// Prepend function attribute `attr` onto every user function of `hmod` (preserving order).
[[nodiscard]] AlVal xa_obj_add_fn_attr_mod(auto hmod, auto attr) {
  return xa_air_mk_mod(
    xa_air_mod_name(hmod),
    xa_air_mod_data(hmod),
    xa_obj_add_fn_attr_fns(xa_air_mod_funcs(hmod), attr, nullptr),
    xa_air_mod_attrs(hmod)
  );
}

/// `xa-obj-add-fn-attr-mod` over a function list, preserving order.
[[nodiscard]] AlVal xa_obj_add_fn_attr_fns(auto fns, auto attr, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fns);
    return xa_obj_add_fn_attr_fns(
      al_tail(fns),
      attr,
      al_cons(xa_air_mk_fn(
        xa_air_fn_name(f),
        xa_air_fn_params(f),
        xa_air_fn_rets(f),
        xa_air_fn_effects(f),
        xa_air_fn_caps(f),
        xa_air_fn_blocks(f),
        xa_air_fn_valtbl(f),
        xa_air_fn_valord(f),
        xa_air_fn_blkidx(f),
        al_cons(attr, xa_air_fn_attrs(f))
      ), acc)
    );
  }
}

/// Mark every user function `no-loop-vec` (the attribute of a `'no-vec` definition), so the AIR-L loop vectorizer
/// keeps --wasm-no-simd loops scalar instead of emitting v.* ops the backend would reject.
[[nodiscard]] AlVal xa_obj_no_loop_vec_mod(auto hmod) {
  return xa_air_mk_mod(
    xa_air_mod_name(hmod),
    xa_air_mod_data(hmod),
    xa_obj_no_loop_vec_fns(xa_air_mod_funcs(hmod), nullptr),
    xa_air_mod_attrs(hmod)
  );
}

/// xa-obj-no-loop-vec-mod over a function list, preserving order.
[[nodiscard]] AlVal xa_obj_no_loop_vec_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fns);
    return xa_obj_no_loop_vec_fns(
      al_tail(fns),
      al_cons(xa_air_mk_fn(
        xa_air_fn_name(f),
        xa_air_fn_params(f),
        xa_air_fn_rets(f),
        xa_air_fn_effects(f),
        xa_air_fn_caps(f),
        xa_air_fn_blocks(f),
        xa_air_fn_valtbl(f),
        xa_air_fn_valord(f),
        xa_air_fn_blkidx(f),
        al_cons("no-loop-vec", xa_air_fn_attrs(f))
      ), acc)
    );
  }
}

/// Test hook (`--call xa-obj-wasm-nosimd-check-cli -- IN.air`): compile every function of the AIR-L module in IN.air
/// with the wasm32 backend under --wasm-no-simd, so an explicit SIMD op or a v128 value must fail closed.
// effects: (!io !fs-ro)
[[nodiscard]] AlVal xa_obj_wasm_nosimd_check_cli() {
  const auto pr = xa_air_parse_mod(al_head(xa_std_parse_lisp(al_read_file(al_head(xa_obj_cli_after_dd(al_sys_argv()))))));
  const auto m = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(pr))) {
      throw std::runtime_error(al_str(al_tail(pr)));
    } else {
      return al_tail(pr);
    }
  }();
  const auto mc = al_put(al_put(al_put(AlMap{}, "nogc", AlMap{}), "fns", AlMap{}), "wo", al_put(AlMap{}, "no-simd", true));
  (void)(xa_be_wasm_compile_fns(xa_air_mod_funcs(m), nullptr, nullptr, true, mc, nullptr));
  (void)(al_print("wasm32 --wasm-no-simd: compiled without SIMD"));
  return int64_t{0};
}

/// Dispatch object backend emission by ISA in tail position so `prep` drops before serialization completes.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xa_obj_finish_isa(auto prep, auto td, auto lib_p, auto pfx, auto minos, auto sdk, auto nursery_bytes, auto check_p, auto shk) {
  const auto isa = xa_tgt_isa(td);
  if (al_equal(isa, "x86-64")) {
    return xa_obj_finish_x64(
      al_nth(int64_t{0}, prep),
      al_nth(int64_t{1}, prep),
      al_nth(int64_t{2}, prep),
      al_nth(int64_t{3}, prep),
      al_nth(int64_t{4}, prep),
      lib_p,
      pfx,
      al_nth(int64_t{5}, prep),
      al_nth(int64_t{6}, prep),
      td,
      nursery_bytes,
      check_p
    );
  } else if (al_equal(isa, "aarch64")) {
    return xa_obj_finish_a64(
      al_nth(int64_t{0}, prep),
      al_nth(int64_t{1}, prep),
      al_nth(int64_t{2}, prep),
      al_nth(int64_t{3}, prep),
      al_nth(int64_t{4}, prep),
      lib_p,
      pfx,
      minos,
      sdk,
      al_nth(int64_t{5}, prep),
      al_nth(int64_t{6}, prep),
      td,
      nursery_bytes,
      check_p
    );
  } else if (al_equal(isa, "wasm32")) {
    return xa_be_wasm_compile_mod_opts_v(
      al_nth(int64_t{0}, prep),
      al_nth(int64_t{1}, prep),
      al_nth(int64_t{2}, prep),
      al_nth(int64_t{3}, prep),
      al_nth(int64_t{4}, prep),
      lib_p,
      pfx,
      al_nth(int64_t{5}, prep),
      al_nth(int64_t{6}, prep),
      td,
      nursery_bytes,
      shk,
      check_p
    );
  } else {
    throw std::runtime_error(al_str(al_cat("xa-compile-air-obj: unsupported target ISA: ", al_str(isa))));
  }
}

/// `xa-compile-air-obj-opts` with `allow-stash` (`--eval-host`): admits the host actor stash ops for the trusted
/// evaluator, the object-build twin of `xa-compile-air-m4b-elf-eval` (native macOS `build/alien-eval`).
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj_opts_stash(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto modmap_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto nursery_bytes, auto allow_stash) {
  return xa_compile_air_obj_opts_ir(
    forms,
    tgt_desc,
    out_obj_path,
    lib_p,
    lib_pfx,
    hdr_path,
    modmap_path,
    minos,
    sdk,
    caps_str,
    shk,
    o2,
    contracts,
    tc_mode,
    nursery_bytes,
    allow_stash,
    nullptr
  );
}

/// Materialize and verify user AIR before dispatching to the checked native object backend.
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj_opts_ir(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto modmap_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto nursery_bytes, auto allow_stash, auto check_p) {
  return xa_compile_air_obj_opts_ir_fpc(
    forms,
    tgt_desc,
    out_obj_path,
    lib_p,
    lib_pfx,
    hdr_path,
    modmap_path,
    minos,
    sdk,
    caps_str,
    shk,
    o2,
    contracts,
    tc_mode,
    nursery_bytes,
    allow_stash,
    check_p,
    nullptr
  );
}

/// Fail closed when an object, header, or modulemap output path already exists as a symlink, FIFO, directory, or device.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_obj_check_out_path_safe(auto path, auto label) {
  const auto r = al_try([=]() -> AlVal {
    return sys_lstat(path);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
    al_is_pair(al_at_c<1>(r)) &&
    (!((al_nth(int64_t{2}, al_at_c<1>(r)) & int64_t{61440}) == int64_t{32768}))) {
    throw std::runtime_error(al_str(al_cat("Security error: refusing symlink or non-regular ", al_cat(label, al_cat(" path: ", path)))));
  } else {
    return true;
  }
}

/// `xa-compile-air-obj-opts-ir` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil`).
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj_opts_ir_fpc(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto modmap_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode, auto nursery_bytes, auto allow_stash, auto check_p, auto fp_contract) {
  const auto td = al_if(al_is_str(tgt_desc), [&]() { return xa_tgt_lookup(tgt_desc); }, [&]() { return tgt_desc; });
  [[maybe_unused]] const auto _tchk = [&]() -> AlVal {
    if (al_is_null(td)) {
      throw std::runtime_error(al_str(al_cat("Target error: unknown target: ", al_str(tgt_desc))));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _ichk = [&]() -> AlVal {
    if (al_truthy(xa_tgt_ios_p(td)) && (!al_truthy(lib_p))) {
      throw std::runtime_error(al_str(al_cat("Target error: ", al_cat(xa_tgt_name(td), " requires --lib (iOS targets are library-only)"))));
    } else {
      return true;
    }
  }();
  const auto has_hdr = (al_is_str(hdr_path) && (al_len(hdr_path) > int64_t{0}));
  const auto has_mm = (al_is_str(modmap_path) && (al_len(modmap_path) > int64_t{0}));
  [[maybe_unused]] const auto _mchk = [&]() -> AlVal {
    if (al_truthy(has_mm) && (!al_truthy(has_hdr))) {
      throw std::runtime_error(al_str("Target error: --emit-modulemap requires --emit-header <path>"));
    } else {
      return true;
    }
  }();
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  const auto prep = xa_obj_prep_lmod_fpc(
    forms,
    td,
    lib_p,
    pfx,
    minos,
    sdk,
    caps_str,
    shk,
    o2,
    contracts,
    tc_mode,
    allow_stash,
    fp_contract
  );
  const auto ffi = al_if(al_truthy(has_hdr), [&]() { return al_cons(al_nth(int64_t{5}, prep), al_nth(int64_t{6}, prep)); }, [&]() { return nullptr; });
  const auto fs_p = xa_air_v_has_attr_p(xa_air_mod_attrs(al_nth(int64_t{1}, prep)), "freestanding");
  const auto has_eb = al_and(xa_ffi_tgt_has_eb_host_p(td), [&]() -> AlVal { return (!al_truthy(fs_p)); });
  [[maybe_unused]] const auto _verify = al_if(al_truthy(check_p), [&]() { return xa_air_m4b_verify_user(al_nth(int64_t{1}, prep)); }, [&]() { return true; });
  const auto obj_bytes = xa_obj_finish_isa(prep, td, lib_p, pfx, minos, sdk, nursery_bytes, check_p, shk);
  const auto hdr_text = al_if(al_truthy(has_hdr), [&]() { return xa_ffi_emit_header_for_tgt_opts(al_head(ffi), al_tail(ffi), pfx, td, has_eb); }, [&]() { return nullptr; });
  const auto mm_text = [&]() -> AlVal {
    if (al_truthy(has_mm)) {
      return xa_ffi_emit_modulemap(
        xa_obj_modmap_name(pfx, hdr_path),
        xa_obj_modmap_hdr_ref(modmap_path, hdr_path, xa_obj_safe_cwd())
      );
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(has_hdr)) {
    (void)(xa_obj_check_out_path_safe(hdr_path, "--emit-header"));
  } else {
    (void)(true);
  }
  if (al_truthy(has_mm)) {
    (void)(xa_obj_check_out_path_safe(modmap_path, "--emit-modulemap"));
  } else {
    (void)(true);
  }
  (void)(xa_obj_check_out_path_safe(out_obj_path, "--out-obj"));
  if (al_truthy(has_hdr)) {
    (void)(al_write_file(hdr_path, hdr_text));
  }
  if (al_truthy(has_mm)) {
    (void)(al_write_file(modmap_path, mm_text));
  }
  (void)(xa_obj_write_file(out_obj_path, obj_bytes));
  return out_obj_path;
}

/// End-to-end multi-target object compiler: frontend -> FFI validation -> optional C99 header -> AIR-L -> live RT -> .o/.obj/.wasm.
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj(auto forms, auto tgt_desc, auto out_obj_path, auto lib_p, auto lib_pfx, auto hdr_path, auto minos, auto sdk, auto caps_str, auto shk, auto o2, auto contracts, auto tc_mode) {
  return xa_compile_air_obj_opts(
    forms,
    tgt_desc,
    out_obj_path,
    lib_p,
    lib_pfx,
    hdr_path,
    nullptr,
    minos,
    sdk,
    caps_str,
    shk,
    o2,
    contracts,
    tc_mode,
    int64_t{4194304}
  );
}

/// Skip argv tokens up to and including the first "--" delimiter.
[[nodiscard]] AlVal xa_obj_cli_after_dd(auto av) {
  if (al_is_null(av)) {
    return nullptr;
  } else if (al_equal(al_head(av), "--")) {
    return al_tail(av);
  } else {
    return xa_obj_cli_after_dd(al_tail(av));
  }
}

/// Match the ELF/XAO verification flag only in the first slot after the real option delimiter.
// local
[[nodiscard]] AlVal xa_cli_verify_ir_loop(auto av) {
  if (al_is_null(av)) {
    return nullptr;
  } else {
    const auto a = al_head(av);
    const auto rest = al_tail(av);
    if (al_equal(a, "--")) {
      return (al_is_pair(rest) && al_equal(al_head(rest), "--verify-ir"));
    } else if (al_truthy(xa_cli_val_flag_p(a))) {
      if (al_is_pair(rest)) {
        return xa_cli_verify_ir_loop(al_tail(rest));
      } else {
        return nullptr;
      }
    } else {
      return xa_cli_verify_ir_loop(rest);
    }
  }
}

/// Read the opt-in driver flag, returning nil in Stage-0 where sys-argv is unavailable.
/// Also serves as the CLI capability probe, so older compilers cannot silently skip verification.
// effects: (!io !try)
[[nodiscard]] AlVal xa_cli_verify_ir_p() {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_argv();
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))) {
    return xa_cli_verify_ir_loop(al_tail(al_at_c<1>(r)));
  } else {
    return nullptr;
  }
}

/// Split a newline-delimited manifest string into trimmed non-empty file path lines.
[[nodiscard]] AlVal xa_obj_split_lines_loop(auto s, auto i, auto n, auto cur, auto acc) {
  if (i >= n) {
    return al_reverse(al_if((al_len(cur) > int64_t{0}), [&]() { return al_cons(cur, acc); }, [&]() { return acc; }));
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{10}) || (c == int64_t{13})) {
      return xa_obj_split_lines_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        "",
        al_if((al_len(cur) > int64_t{0}), [&]() { return al_cons(cur, acc); }, [&]() { return acc; })
      );
    } else {
      return xa_obj_split_lines_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_cat(cur, al_sub(s, i, al_fx_add(i, int64_t{1}))),
        acc
      );
    }
  }
}

/// Parse all .aln source files listed in paths and concatenate their S-expression forms in order.
// effects: !fs-ro
[[nodiscard]] AlVal xa_obj_read_forms_loop(auto paths, auto acc) {
  if (al_is_null(paths)) {
    return al_reverse(acc);
  } else {
    const auto src = al_read_file(al_head(paths));
    const auto fs = xa_std_parse_lisp(src);
    return xa_obj_read_forms_loop(al_tail(paths), xa_rev_prepend(fs, acc));
  }
}

/// Parse --call xa-compile-air-obj-cli -- ... argv into an options map (accepts nil opts as an empty map).
[[nodiscard]] AlVal xa_obj_cli_parse(auto av, auto opts) {
  const auto opts_2 = al_if(al_is_null(opts), [&]() { return AlMap{}; }, [&]() { return opts; });
  if (al_is_null(av)) {
    return opts_2;
  } else {
    const auto a = al_head(av);
    const auto rest = al_tail(av);
    if (al_equal(a, "--target")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "target", al_head(rest)));
    } else if (al_equal(a, "--out-obj")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "out-obj", al_head(rest)));
    } else if (al_equal(a, "--gc-size")) {
      if (al_is_null(rest)) {
        throw std::runtime_error(al_str("xa-compile-air-obj-cli: missing --gc-size value"));
      } else {
        return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "gc-size", al_head(rest)));
      }
    } else if (al_equal(a, "--lib")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "lib", true));
    } else if (al_equal(a, "--freestanding")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "freestanding", true));
    } else if (al_equal(a, "--lib-prefix")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "lib-prefix", al_head(rest)));
    } else if (al_equal(a, "--lib-tc")) {
      const auto v = al_if(al_is_null(rest), [&]() { return ""; }, [&]() { return al_head(rest); });
      if (al_equal(v, "gs") || al_equal(v, "r15")) {
        return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "lib-tc", v));
      } else {
        throw std::runtime_error(al_str(al_cat("xa-compile-air-obj-cli: invalid --lib-tc value: ", v, " (expected gs or r15)")));
      }
    } else if ((al_len(a) > int64_t{9}) && al_equal(al_sub(a, int64_t{0}, int64_t{9}), "--lib-tc=")) {
      const auto v = al_sub(a, int64_t{9}, al_len(a));
      if (al_equal(v, "gs") || al_equal(v, "r15")) {
        return xa_obj_cli_parse(rest, al_put(opts_2, "lib-tc", v));
      } else {
        throw std::runtime_error(al_str(al_cat("xa-compile-air-obj-cli: invalid --lib-tc value: ", v, " (expected gs or r15)")));
      }
    } else if (al_equal(a, "--emit-header")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "emit-header", al_head(rest)));
    } else if (al_equal(a, "--emit-modulemap")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "emit-modulemap", al_head(rest)));
    } else if (al_equal(a, "--minos")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "minos", al_head(rest)));
    } else if (al_equal(a, "--sdk-version")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "sdk-version", al_head(rest)));
    } else if (al_equal(a, "-O0")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "o2", al_sym("o0")));
    } else if (al_equal(a, "-O1")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "o2", nullptr));
    } else if (al_equal(a, "-O2")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "o2", true));
    } else if (al_equal(a, "-Os")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "o2", al_sym("size")));
    } else if (al_equal(a, "--caps")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "caps", al_head(rest)));
    } else if (al_equal(a, "--no-typecheck")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "tc", true));
    } else if (al_equal(a, "--strict-types")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "tc", al_sym("strict")));
    } else if (al_equal(a, "--strict-c-abi")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "strict-c-abi", true));
    } else if (al_equal(a, "--win64-leaf-tier2")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "win64-leaf-tier2", true));
    } else if (al_equal(a, "--shake")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "shake", true));
    } else if (al_equal(a, "--no-shake")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "shake", nullptr));
    } else if (al_equal(a, "--check-contracts")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "contracts", true));
    } else if (al_equal(a, "--verify-ir")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "verify-ir", true));
    } else if (al_equal(a, "--fp-contract=fast") || al_equal(a, "--fp-contract=off")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "fp-contract", al_sub(a, int64_t{14}, al_len(a))));
    } else if (al_equal(a, "--eval-host")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "eval-host", true));
    } else if (al_equal(a, "--a64-lse") || al_equal(a, "--no-a64-lse")) {
      return xa_obj_cli_parse(rest, al_put(opts_2, "a64-lse", al_equal(a, "--a64-lse")));
    } else if (al_equal(a, "--a64-dotprod") || al_equal(a, "--no-a64-dotprod")) {
      return xa_obj_cli_parse(rest, opts_2);
    } else if (al_equal(a, "--file")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "file", al_head(rest)));
    } else if (al_equal(a, "--aln-manifest")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "manifest", al_head(rest)));
    } else if (al_equal(a, "--mod-cache")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "mod-cache", al_head(rest)));
    } else if (al_equal(a, "--mod-cache-comp-fp")) {
      return xa_obj_cli_parse(al_tail(rest), al_put(opts_2, "mod-cache-comp-fp", al_head(rest)));
    } else if ((al_len(a) > int64_t{7}) && al_equal(al_sub(a, int64_t{0}, int64_t{7}), "--wasm-")) {
      return xa_obj_cli_wasm_opt(a, rest, opts_2);
    } else {
      return xa_dwarf_obj_cli_opt(a, rest, opts_2);
    }
  }
}

/// Return the value of option `k` parsed by `xa-obj-cli-parse` over argv list `av`.
[[nodiscard]] AlVal xa_obj_cli_parse_get(auto av, auto k) {
  return al_get(xa_obj_cli_parse(av, nullptr), k);
}

/// Parse a plain decimal wasm32 page count in 1..65536, failing closed on any non-digit or out-of-range value.
[[nodiscard]] AlVal xa_obj_cli_wasm_pages(auto raw, auto flag) {
  const auto n = [&]() -> AlVal {
    if ((al_len(raw) == int64_t{0}) ||
      (al_len(raw) > int64_t{5}) ||
      (!(al_equal(al_string_find(raw, ":", int64_t{0}), int64_t{-1})))) {
      return nullptr;
    } else {
      return xa_parse_uint_until(
        al_cat(raw, ":"),
        int64_t{0},
        al_fx_add(al_len(raw), int64_t{1}),
        int64_t{58},
        int64_t{0},
        nullptr
      );
    }
  }();
  if (al_is_null(n) || (n < int64_t{1}) || (n > int64_t{65536})) {
    throw std::runtime_error(al_str(al_cat(flag, " expects a page count from 1 to 65536, got: ", raw)));
  } else {
    return n;
  }
}

/// Parse a decimal KiB stack size in 128..16384 for `--wasm-stack-size`.
[[nodiscard]] AlVal xa_obj_cli_wasm_stack_kib(auto raw, auto flag) {
  const auto n = [&]() -> AlVal {
    if ((al_len(raw) == int64_t{0}) ||
      (al_len(raw) > int64_t{10}) ||
      (!(al_equal(al_string_find(raw, ":", int64_t{0}), int64_t{-1})))) {
      return nullptr;
    } else {
      return xa_parse_uint_until(
        al_cat(raw, ":"),
        int64_t{0},
        al_fx_add(al_len(raw), int64_t{1}),
        int64_t{58},
        int64_t{0},
        nullptr
      );
    }
  }();
  if (al_is_null(n) || (n < int64_t{128}) || (n > int64_t{16384})) {
    throw std::runtime_error(al_str(al_cat(flag, " expects a KiB stack size from 128 to 16384, got: ", raw)));
  } else {
    return n;
  }
}

/// Parse one opt-in wasm32 flag into the "wasm" option map: --wasm-no-eh, --wasm-no-simd, --wasm-no-tail-call,
/// --wasm-compact, --wasm-strip, --wasm-import-memory, --wasm-min-pages <1..65536>, --wasm-max-pages <1..65536>,
/// --wasm-stack-size <128..16384>, and the --wasm-embedded preset (all five embedded flags, minimal pages unless set).
[[nodiscard]] AlVal xa_obj_cli_wasm_opt(auto a, auto rest, auto opts) {
  const auto wo = [&]() -> AlVal {
    const auto m = al_get(opts, "wasm");
    if (al_is_null(m)) {
      return AlMap{};
    } else {
      return m;
    }
  }();
  const auto k = al_sub(a, int64_t{7}, al_len(a));
  if (al_equal(k, "min-pages") || al_equal(k, "max-pages")) {
    const auto raw = al_if(al_is_null(rest), [&]() { return ""; }, [&]() { return al_head(rest); });
    const auto n = xa_obj_cli_wasm_pages(raw, a);
    return xa_obj_cli_parse(al_tail(rest), al_put(opts, "wasm", al_put(wo, k, n)));
  } else if (al_equal(k, "stack-size")) {
    const auto raw = al_if(al_is_null(rest), [&]() { return ""; }, [&]() { return al_head(rest); });
    const auto n = xa_obj_cli_wasm_stack_kib(raw, a);
    return xa_obj_cli_parse(al_tail(rest), al_put(opts, "wasm", al_put(wo, "stack-kib", n)));
  } else if (al_equal(k, "embedded")) {
    return xa_obj_cli_parse(
      rest,
      al_put(opts, "wasm", al_put(al_put(al_put(al_put(al_put(al_put(wo, "min-pages", [&]() -> AlVal {
        const auto n = al_get(wo, "min-pages");
        if (al_is_null(n)) {
          return int64_t{1};
        } else {
          return n;
        }
      }()), "no-eh", true), "no-simd", true), "no-tail-call", true), "compact", true), "strip", true))
    );
  } else if (al_equal(k, "no-eh") ||
    al_equal(k, "no-simd") ||
    al_equal(k, "no-tail-call") ||
    al_equal(k, "compact") ||
    al_equal(k, "strip") ||
    al_equal(k, "import-memory")) {
    return xa_obj_cli_parse(rest, al_put(opts, "wasm", al_put(wo, k, true)));
  } else {
    throw std::runtime_error(al_str(al_cat("xa-compile-air-obj-cli: unknown option: ", a)));
  }
}

/// Validate the decimal size and apply the native startup minimum and page rounding.
[[nodiscard]] AlVal xa_obj_main_nursery_bytes(auto raw) {
  if (al_is_null(raw)) {
    return int64_t{4194304};
  } else {
    const auto n = al_len(raw);
    const auto s = al_if((n <= int64_t{18}), [&]() { return al_cat(raw, ":"); }, [&]() { return ":"; });
    const auto v = xa_parse_uint_until(s, int64_t{0}, al_len(s), int64_t{58}, int64_t{0}, nullptr);
    if (al_is_null(v) ||
      (v > int64_t{4294967296LL}) ||
      (!(al_equal(al_string_find(raw, ":", int64_t{0}), int64_t{-1})))) {
      throw std::runtime_error(al_str("--gc-size expects a decimal integer from 0 to 4294967296"));
    } else {
      const auto bounded = [&]() -> AlVal {
        if (v < int64_t{65536}) {
          return int64_t{65536};
        } else if (v > int64_t{1073741824}) {
          return int64_t{1073741824};
        } else {
          return v;
        }
      }();
      return (al_fx_add(bounded, int64_t{4095}) & int64_t{-4096});
    }
  }
}

/// Target-aware --gc-size nursery for an object's process entry point: xa-obj-main-nursery-bytes, rounded up to the
/// 16 KiB page of Apple Silicon (Darwin / iOS arm64) so the nursery ends on a page boundary there (the 1 GiB cap and
/// the 4 MiB default are already 16 KiB multiples).
[[nodiscard]] AlVal xa_obj_main_nursery_bytes_td(auto raw, auto td) {
  const auto nb = xa_obj_main_nursery_bytes(raw);
  if (al_is_pair(td) && al_truthy(xa_tgt_apple_p(td))) {
    return (al_fx_add(nb, int64_t{16383}) & int64_t{-16384});
  } else {
    return nb;
  }
}

/// 0-arg CLI entrypoint invoked via `alien-compiler --call xa-compile-air-obj-cli -- ...`.
/// Routes freestanding `*-none` targets directly to `xa-fs-compile-cli` before hosted `--out-obj` checks.
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  if (al_truthy(xa_fs_argv_freestanding_p(av))) {
    return xa_fs_compile_cli(av);
  } else {
    return xa_compile_air_obj_cli_hosted(av);
  }
}

/// Return target descriptor td with decoupled tc-r15 enabled (denies !jit via bitwise OR `fxor`; preserves OS name and trailing slots).
[[nodiscard]] AlVal xa_tgt_with_tc_r15(auto td) {
  if (al_is_null(td) || al_truthy(xa_tgt_tc_r15_p(td))) {
    return td;
  } else {
    return xa_append_fast(
      al_list(
        al_nth(int64_t{0}, td),
        al_nth(int64_t{1}, td),
        al_nth(int64_t{2}, td),
        al_nth(int64_t{3}, td),
        al_nth(int64_t{4}, td),
        al_nth(int64_t{5}, td),
        (al_nth(int64_t{6}, td) | xa_air_cap_bit("jit")),
        al_cons("tc-r15", al_nth(int64_t{7}, td))
      ),
      al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(td))))))))
    );
  }
}

/// Return target descriptor td with the Win64 Tier-2 leaf opt-in tag on its implementation chain (slot 7), keeping
/// every other slot (Section 7.7 of docs/ALIEN-LEAF-CABI-DESIGN.md).
[[nodiscard]] AlVal xa_tgt_with_win64_leaf_tier2(auto td) {
  if (al_is_null(td) || al_truthy(xa_tgt_impl_has_p(al_nth(int64_t{7}, td), "win64-leaf-tier2"))) {
    return td;
  } else {
    return xa_append_fast(
      al_list(
        al_nth(int64_t{0}, td),
        al_nth(int64_t{1}, td),
        al_nth(int64_t{2}, td),
        al_nth(int64_t{3}, td),
        al_nth(int64_t{4}, td),
        al_nth(int64_t{5}, td),
        al_nth(int64_t{6}, td),
        al_cons("win64-leaf-tier2", al_nth(int64_t{7}, td))
      ),
      al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(td))))))))
    );
  }
}

/// Hosted `xa-compile-air-obj-cli` driver body for non-freestanding targets.
// local
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj_cli_hosted(auto av) {
  return xa_compile_air_obj_cli_opts(xa_obj_cli_parse(av, xa_obj_cli_hosted_defaults()));
}

[[nodiscard]] AlVal xa_obj_cli_hosted_defaults() {
  return al_put(al_put(al_put(al_put(AlMap{}, "target", "x86-64-linux"), "caps", "all"), "shake", true), "lib-prefix", "");
}

/// Hosted object CLI over a parsed options map (also run by the harness-only Test #12 Apple negative control).
// effects: (!io !fs !exec !try !jit)
[[nodiscard]] AlVal xa_compile_air_obj_cli_opts(auto opts) {
  const auto out_obj = al_get(opts, "out-obj");
  [[maybe_unused]] const auto _ochk = [&]() -> AlVal {
    if (al_is_str(out_obj) && (al_len(out_obj) > int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str("xa-compile-air-obj-cli: missing --out-obj <path.o>"));
    }
  }();
  const auto man = al_get(opts, "manifest");
  const auto fpath = al_get(opts, "file");
  const auto paths = [&]() -> AlVal {
    if (al_is_str(man) && (al_len(man) > int64_t{0})) {
      return xa_obj_split_lines_loop(
        al_read_file(man),
        int64_t{0},
        al_len(al_read_file(man)),
        "",
        nullptr
      );
    } else if (al_is_str(fpath) && (al_len(fpath) > int64_t{0})) {
      return al_list(fpath);
    } else {
      throw std::runtime_error(al_str("xa-compile-air-obj-cli: missing --file or --aln-manifest"));
    }
  }();
  const auto td0 = xa_tgt_lookup(al_get(opts, "target"));
  const auto wo = al_get(opts, "wasm");
  [[maybe_unused]] const auto _wchk = [&]() -> AlVal {
    if (al_is_null(wo) || (al_is_pair(td0) && al_truthy(xa_tgt_wasm_p(td0)))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Target error: --wasm-* flags require a wasm32 target, got ", al_str(al_get(opts, "target")))));
    }
  }();
  [[maybe_unused]] const auto _ichk = [&]() -> AlVal {
    if ((!al_is_null(wo)) &&
      al_truthy(al_get(wo, "import-memory")) &&
      al_truthy(xa_tgt_wasi_p(td0))) {
      throw std::runtime_error(al_str("Target error: --wasm-import-memory requires wasm32-web (wasm32-unknown-unknown), not wasm32-wasi"));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _mchk = [&]() -> AlVal {
    if ((!al_is_null(wo)) && al_is_int(al_get(wo, "min-pages"))) {
      const auto mn = al_get(wo, "min-pages");
      const auto mx = [&]() -> AlVal {
        const auto m = al_get(wo, "max-pages");
        if (al_is_int(m)) {
          return m;
        } else {
          return xa_be_wasm_max_pages();
        }
      }();
      if (mn > mx) {
        throw std::runtime_error(al_str(al_cat("--wasm-min-pages (", al_str(mn), ") exceeds --wasm-max-pages (", al_str(mx), ")")));
      } else {
        return true;
      }
    } else {
      return true;
    }
  }();
  const auto tname = xa_tgt_name(td0);
  const auto lib_p = (!(al_is_null(al_get(opts, "lib"))));
  const auto fs_p = (!(al_is_null(al_get(opts, "freestanding"))));
  const auto lib_tc = al_get(opts, "lib-tc");
  [[maybe_unused]] const auto _ltchk = [&]() -> AlVal {
    if (al_is_null(lib_tc)) {
      return true;
    } else if (!al_truthy(lib_p)) {
      throw std::runtime_error(al_str("Target error: --lib-tc requires --lib"));
    } else if (!(al_equal(tname, "x86-64-linux"))) {
      throw std::runtime_error(al_str(al_cat("Target error: --lib-tc is only supported on x86-64-linux --lib, got ", al_str(tname))));
    } else if (al_truthy(fs_p)) {
      throw std::runtime_error(al_str("Target error: --lib-tc cannot be combined with --freestanding"));
    } else {
      return true;
    }
  }();
  const auto w64t2 = al_get(opts, "win64-leaf-tier2");
  [[maybe_unused]] const auto _w64chk = [&]() -> AlVal {
    if (al_truthy(w64t2) && (!(al_truthy(lib_p) && al_equal(tname, "x86-64-pc-windows-msvc")))) {
      throw std::runtime_error(al_str("Target error: --win64-leaf-tier2 requires --lib on x86-64-pc-windows-msvc"));
    } else {
      return true;
    }
  }();
  const auto td0b = [&]() -> AlVal {
    if (al_equal(lib_tc, "r15")) {
      return xa_tgt_with_tc_r15(td0);
    } else if (al_truthy(w64t2)) {
      return xa_tgt_with_win64_leaf_tier2(td0);
    } else {
      return td0;
    }
  }();
  const auto adbg = [&]() -> AlVal {
    if (al_is_null(al_get(opts, "debug-comp-dir"))) {
      return nullptr;
    } else if (al_truthy(xa_tgt_apple_p(td0b)) ||
      al_truthy(xa_tgt_android_p(td0b)) ||
      al_truthy(xa_tgt_coff_p(td0b)) ||
      al_equal(tname, "x86-64-linux") ||
      al_equal(tname, "aarch64-linux")) {
      const auto d0 = xa_dwarf_obj_cli_dbg(opts);
      return al_append(d0, al_list(xa_dws_ctx(al_nth(int64_t{1}, d0))));
    } else {
      return nullptr;
    }
  }();
  const auto wdbg = al_if((al_truthy(xa_tgt_wasm_p(td0b)) && (!(al_is_null(al_get(opts, "debug-comp-dir"))))), [&]() { return xa_dwarf_obj_cli_dbg(opts); }, [&]() { return nullptr; });
  const auto wo1 = al_if(al_is_null(wdbg), [&]() { return wo; }, [&]() { return al_put(al_if(al_is_null(wo), [&]() { return AlMap{}; }, [&]() { return wo; }), "dbg", wdbg); });
  const auto td = [&]() -> AlVal {
    if (!al_is_null(wo1)) {
      return xa_append_fast(td0b, al_list(wo1));
    } else if (!al_is_null(adbg)) {
      return xa_obj_leaf_twin_td(xa_append_fast(td0b, al_list(adbg)), opts);
    } else {
      return xa_obj_leaf_twin_td(td0b, opts);
    }
  }();
  [[maybe_unused]] const auto _fchk = [&]() -> AlVal {
    if ((!al_truthy(fs_p)) ||
      (al_truthy(lib_p) &&
        al_is_null(wo) &&
        (al_equal(tname, "x86-64-linux") || al_equal(tname, "aarch64-linux")))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Target error: --freestanding requires --lib on x86-64-linux or aarch64-linux, got ", al_str(tname))));
    }
  }();
  const auto lib_pfx = al_get(opts, "lib-prefix");
  const auto hdr = al_get(opts, "emit-header");
  const auto modmap = al_get(opts, "emit-modulemap");
  const auto minos = al_get(opts, "minos");
  const auto sdk = al_get(opts, "sdk-version");
  const auto caps = al_get(opts, "caps");
  const auto shk = (!(al_is_null(al_get(opts, "shake"))));
  const auto o2 = al_if(al_truthy(fs_p), [&]() { return al_cons(al_sym("fs"), al_get(opts, "o2")); }, [&]() { return al_get(opts, "o2"); });
  const auto contracts = (!(al_is_null(al_get(opts, "contracts"))));
  const auto tc_mode = al_get(opts, "tc");
  const auto gcsz = [&]() -> AlVal {
    if (al_is_null(al_get(opts, "gc-size")) &&
      (!al_is_null(wo)) &&
      al_truthy(al_get(wo, "compact"))) {
      return "65536";
    } else {
      return al_get(opts, "gc-size");
    }
  }();
  const auto nursery_bytes = xa_obj_main_nursery_bytes_td(gcsz, td);
  const auto mc_dir = al_get(opts, "mod-cache");
  const auto mc_fp = al_get(opts, "mod-cache-comp-fp");
  const auto forms = [&]() -> AlVal {
    if (al_is_str(mc_dir) &&
      (al_len(mc_dir) > int64_t{0}) &&
      al_truthy(xa_mc_valid_fp_p(mc_fp)) &&
      al_truthy(xa_mc_dir_safe_p(mc_dir))) {
      return xa_modcache_read_forms_loop(mc_dir, mc_fp, paths, nullptr);
    } else {
      return xa_obj_read_forms_loop(paths, nullptr);
    }
  }();
  (void)(xa_compile_air_obj_opts_ir_fpc(
    forms,
    td,
    out_obj,
    lib_p,
    lib_pfx,
    hdr,
    modmap,
    minos,
    sdk,
    caps,
    shk,
    o2,
    contracts,
    tc_mode,
    nursery_bytes,
    al_get(opts, "eval-host"),
    al_get(opts, "verify-ir"),
    al_get(opts, "fp-contract")
  ));
  if (al_truthy(xa_tgt_coff_p(td0)) || al_truthy(xa_tgt_wasm_p(td0))) {
    return int64_t{0};
  } else {
    return xa_dwarf_obj_cli_post(opts, out_obj);
  }
}

/// Lowercase names of the functions an embedded-stdlib form list defines (the `(__xa_std_begin)` region that
/// `xa-prep-std-forms` prepends), so the macro scratch shake can tell stdlib definitions from user roots.
[[nodiscard]] AlVal xa_umac_std_def_names(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_is_pair(al_tail(f)) &&
        al_truthy([&]() -> AlVal {
          const auto hn = al_string_downcase(al_str(al_head(f)));
          return (al_equal(hn, "def") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun-local"));
        }())) {
        return xa_def_hdr_name(al_nth(int64_t{1}, f));
      } else {
        return nullptr;
      }
    }();
    return xa_umac_std_def_names(
      al_tail(forms),
      al_if(((!al_is_null(nm)) && al_is_sym(nm)), [&]() { return xa_sb_put(al_str(nm), true, acc); }, [&]() { return acc; })
    );
  }
}

/// Reachability roots of a macro scratch module: every function not defined by the embedded stdlib, in order.
[[nodiscard]] AlVal xa_umac_scratch_roots(auto names, auto stdset, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xa_umac_scratch_roots(
      al_tail(names),
      stdset,
      al_if(al_truthy(xa_sb_has_p(al_head(names), stdset)), [&]() { return acc; }, [&]() { return al_cons(al_head(names), acc); })
    );
  }
}

/// The defmacro expander's one-shot scratch sandbox (`xa-macro-scratch-caps`) compiles only what the walker and the
/// user macros reach: every non-stdlib function stays a root, plus the variadic `apply` guard and the AIR hook-mask
/// roots. The host runtime serves the runtime-to-stdlib hooks (`format-sexp`, `parse-lisp`, ...) from its own copies,
/// so unreferenced embedded-stdlib functions skip lowering, verification and codegen.
[[nodiscard]] AlVal xa_umac_scratch_shake(auto mod, auto uforms, auto stdforms) {
  const auto stdset = xa_umac_std_def_names(stdforms, nullptr);
  const auto hooks = al_cons("xa-std-proper-list-p", xa_air_std_roots(
    true,
    xa_air_needed_hook_mask(uforms, nullptr, nullptr),
    xa_cmod_trace_fn(mod)
  ));
  const auto r0 = xa_shake_seed_names(hooks, xa_cmod_xcmfuns(mod), nullptr, nullptr);
  return xa_shake_mod_finish(
    mod,
    xa_umac_scratch_roots(xa_cmod_xcmfunord(mod), stdset, nullptr),
    r0
  );
}

/// Fail-closed rejection for `xa-expand-module-private-macros-source`: callers treat any error (a non-zero exit) as
/// "fall back to whole-bundle expansion", so every unsupported or unprovable shape raises this one prefixed error.
[[nodiscard]] AlVal xa_mpm_reject(auto why) {
  throw std::runtime_error(al_str(al_cat("NOT_PRIVATE_MODULE: ", why)));
}

/// Lowercase head name of a list form, or "" for anything that is not a pair headed by a non-nil symbol.
[[nodiscard]] AlVal xa_mpm_head(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
    return al_string_downcase(al_str(al_head(f)));
  } else {
    return "";
  }
}

/// Split a module body into `(headers . rest)`: `(import ...)` / `(export ...)` clauses and every other form, both in
/// source order; a nested `(module ...)` is rejected.
[[nodiscard]] AlVal xa_mpm_split_body(auto body, auto hdrs, auto rest) {
  if (al_is_null(body)) {
    return al_cons(al_reverse(hdrs), al_reverse(rest));
  } else if (al_is_null(al_is_pair(body))) {
    return xa_mpm_reject("module body is not a proper list");
  } else {
    const auto f = al_head(body);
    const auto hn = xa_mpm_head(f);
    if (al_equal(hn, "module")) {
      return xa_mpm_reject("nested (module ...) form");
    } else if (al_equal(hn, "import") || al_equal(hn, "export")) {
      return xa_mpm_split_body(al_tail(body), al_cons(f, hdrs), rest);
    } else {
      return xa_mpm_split_body(al_tail(body), hdrs, al_cons(f, rest));
    }
  }
}

/// AVL set of the lowercase names of the top-level `(defmacro name ...)` forms of a module body.
[[nodiscard]] AlVal xa_mpm_macro_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_equal(xa_mpm_head(f), "defmacro") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      (!(al_is_null(al_nth(int64_t{1}, f))))) {
      return xa_mpm_macro_names(
        al_tail(forms),
        xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, f))), true, acc)
      );
    } else {
      return xa_mpm_macro_names(al_tail(forms), acc);
    }
  }
}

/// Check the symbols of one `(export ...)` clause: `*` or a defined macro name would export a macro (rejected).
[[nodiscard]] AlVal xa_mpm_chk_export_syms(auto syms, auto mset) {
  if (al_is_null(syms)) {
    return true;
  } else if (al_is_null(al_is_pair(syms))) {
    return xa_mpm_reject("malformed (export ...) clause");
  } else {
    const auto s = al_head(syms);
    if (al_is_sym(s) && (!al_is_null(s)) && al_equal(al_str(s), "*")) {
      return xa_mpm_reject("(export *) may export a macro");
    } else if (al_is_sym(s) &&
      (!al_is_null(s)) &&
      (!(al_is_null(xa_avl_get(al_string_downcase(al_str(s)), mset))))) {
      return xa_mpm_reject(al_cat("exported defmacro ", al_string_downcase(al_str(s))));
    } else {
      return xa_mpm_chk_export_syms(al_tail(syms), mset);
    }
  }
}

/// Validate the header clauses: no export may name a macro and every clause is a proper list naming its target;
/// imports are resolved (non-partially) against the supplied macro-free dependency modules.
[[nodiscard]] AlVal xa_mpm_chk_headers(auto hdrs, auto mset) {
  if (al_is_null(hdrs)) {
    return true;
  } else {
    const auto f = al_head(hdrs);
    const auto hn = xa_mpm_head(f);
    if (al_is_null(xa_proper_list_p(f))) {
      return xa_mpm_reject(al_cat("malformed (", al_cat(hn, " ...) clause")));
    } else if (al_equal(hn, "export")) {
      [[maybe_unused]] const auto _c = xa_mpm_chk_export_syms(al_tail(f), mset);
      return xa_mpm_chk_headers(al_tail(hdrs), mset);
    } else if (al_is_null(al_is_pair(al_tail(f)))) {
      return xa_mpm_reject("malformed (import ...) clause");
    } else {
      return xa_mpm_chk_headers(al_tail(hdrs), mset);
    }
  }
}

/// Exported names of the header `(export ...)` clauses, as an AVL set of lowercase strings.
[[nodiscard]] AlVal xa_mpm_export_set(auto hdrs, auto acc) {
  if (al_is_null(hdrs)) {
    return acc;
  } else {
    const auto f = al_head(hdrs);
    if (al_equal(xa_mpm_head(f), "export")) {
      return xa_mpm_export_set(al_tail(hdrs), xa_mpm_put_syms(al_tail(f), acc));
    } else {
      return xa_mpm_export_set(al_tail(hdrs), acc);
    }
  }
}

/// Add every non-nil symbol of a proper list to an AVL set of lowercase names.
[[nodiscard]] AlVal xa_mpm_put_syms(auto syms, auto acc) {
  if (al_is_null(al_is_pair(syms))) {
    return acc;
  } else {
    return xa_mpm_put_syms(
      al_tail(syms),
      al_if((al_is_sym(al_head(syms)) && (!al_is_null(al_head(syms)))), [&]() { return xa_avl_put(al_string_downcase(al_str(al_head(syms))), true, acc); }, [&]() { return acc; })
    );
  }
}

/// AVL set of the lowercase names every top-level def form of `forms` defines.
[[nodiscard]] AlVal xa_mpm_def_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto nm = xa_umac_any_def_name(al_head(forms));
    return xa_mpm_def_names(
      al_tail(forms),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return xa_avl_put(nm, true, acc); })
    );
  }
}

/// Exported names defined before expansion that are missing afterwards (an exported helper must never be pruned).
[[nodiscard]] AlVal xa_mpm_chk_exports_kept(auto names, auto before, auto after) {
  if (al_is_null(names)) {
    return true;
  } else if ((!(al_is_null(xa_avl_get(al_head(names), before)))) &&
    al_is_null(xa_avl_get(al_head(names), after))) {
    return xa_mpm_reject(al_cat("expansion dropped exported definition ", al_head(names)));
  } else {
    return xa_mpm_chk_exports_kept(al_tail(names), before, after);
  }
}

/// Reject any `(module ...)`, `(import ...)` or `(export ...)` form a macro expansion spliced into the module body.
[[nodiscard]] AlVal xa_mpm_chk_no_decls(auto forms) {
  if (al_is_null(forms)) {
    return true;
  } else {
    const auto hn = xa_mpm_head(al_head(forms));
    if (al_equal(hn, "module") || al_equal(hn, "import") || al_equal(hn, "export")) {
      return xa_mpm_reject(al_cat("macro expansion emitted (", al_cat(hn, " ...)")));
    } else {
      return xa_mpm_chk_no_decls(al_tail(forms));
    }
  }
}

/// Pre-expansion checks of an unflattened module body (the `xa-umac-prep-opts` checks minus flattening); returns
/// the first free gensym id.
[[nodiscard]] AlVal xa_mpm_body_prep(auto body) {
  [[maybe_unused]] const auto _chk = xa_check_no_internal_syms_only_opts(body, nullptr);
  [[maybe_unused]] const auto _chkx = xa_umac_chk_no_xam_defs(body);
  [[maybe_unused]] const auto _clash = xa_umac_chk_fn_macro_clash(body, xa_umac_top_macro_names(body, nullptr));
  [[maybe_unused]] const auto _tmc = xa_tr_chk_macro_collide(body, nullptr);
  return (xa_umac_max_mg_loop(al_list(body), int64_t{0}) + int64_t{1});
}

/// Post-expansion checks of the expanded module body (no spliced declarations, no internal ops), then dead private
/// macro-helper pruning.
[[nodiscard]] AlVal xa_mpm_body_post(auto out0, auto hset) {
  [[maybe_unused]] const auto _dchk = xa_mpm_chk_no_decls(out0);
  [[maybe_unused]] const auto _ichk = xa_check_no_internal_ops_opts(out0, nullptr);
  return xa_umac_prune_dead_helpers(out0, hset);
}

/// Reference prep: the standard frontend's checks and full (non-partial) module flattening, so every import must
/// resolve to a supplied module; returns `(start-id . flattened-forms)`.
[[nodiscard]] AlVal xa_mpm_flat_prep(auto forms) {
  [[maybe_unused]] const auto _chk = xa_check_no_internal_syms_only_opts(forms, nullptr);
  [[maybe_unused]] const auto _chkx = xa_umac_chk_no_xam_defs(forms);
  [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(forms);
  const auto mforms = xa_expand_modules_if_opt(forms, nullptr, nullptr);
  [[maybe_unused]] const auto _pchk = xa_mod_enforce_privs(mforms);
  [[maybe_unused]] const auto _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, nullptr));
  [[maybe_unused]] const auto _tmc = xa_tr_chk_macro_collide(mforms, nullptr);
  return al_cons((xa_umac_max_mg_loop(al_list(mforms), int64_t{0}) + int64_t{1}), mforms);
}

/// Reference post: strip macro-time helper copies, enforce module privacy, check internal ops, prune dead helpers.
[[nodiscard]] AlVal xa_mpm_flat_post(auto out0, auto hset) {
  const auto out1 = xa_mod_enforce_privs(xa_mh_strip(out0));
  [[maybe_unused]] const auto _ichk = xa_check_no_internal_ops_opts(out1, nullptr);
  return xa_umac_prune_dead_helpers(out1, hset);
}

/// Collect every lowercased symbol name appearing anywhere in `stk` into an AVL set.
[[nodiscard]] AlVal xa_mpm_sym_set_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      return xa_mpm_sym_set_loop(rem, xa_avl_put(al_string_downcase(al_str(x)), true, acc));
    } else if (al_is_pair(x)) {
      return xa_mpm_sym_set_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else if (al_is_vec(x)) {
      return xa_mpm_sym_set_loop(xa_umac_push_vec(x, int64_t{0}, al_len(x), rem), acc);
    } else {
      return xa_mpm_sym_set_loop(rem, acc);
    }
  }
}

/// Verify every symbol in a Wave >= 1 form list already appeared in `allowed`, is a gensym, is module-qualified, or
/// names an unshadowable syntax keyword; reject dynamically synthesized unqualified symbols before Wave >= 1 runs.
[[nodiscard]] AlVal xa_mpm_chk_wave_syms_loop(auto stk, auto allowed) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto low = al_string_downcase(al_str(x));
      if ((!(al_is_null(xa_avl_get(low, allowed)))) ||
        (!al_is_null(xa_mpm_mg_span(low))) ||
        (al_string_find(low, "/", int64_t{0}) >= int64_t{0}) ||
        al_equal(low, "__xa_vec_lit") ||
        al_equal(low, "__xa_mod_top") ||
        al_equal(low, "progn") ||
        al_equal(low, "quote") ||
        al_equal(low, "quasiquote") ||
        al_equal(low, "unquote") ||
        al_equal(low, "unquote-splicing")) {
        return xa_mpm_chk_wave_syms_loop(rem, allowed);
      } else {
        throw std::runtime_error(al_str(al_cat("multi-wave macro synthesized new symbol ", low)));
      }
    } else if (al_is_pair(x)) {
      return xa_mpm_chk_wave_syms_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), allowed);
    } else if (al_is_vec(x)) {
      return xa_mpm_chk_wave_syms_loop(xa_umac_push_vec(x, int64_t{0}, al_len(x), rem), allowed);
    } else {
      return xa_mpm_chk_wave_syms_loop(rem, allowed);
    }
  }
}

/// Run the sandboxed macro waves over `forms` (sandbox batches cannot nest in `xa-try`, so the daemon-safe
/// `xa-umac-run-pass-try-mpm` guards only the host-side steps and rejects multi-wave dynamic symbol synthesis);
/// returns `(forms . hset)` or rejects.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_mpm_run_waves(auto what, auto forms, auto start_id) {
  const auto allowed = xa_mpm_sym_set_loop(al_list(forms), nullptr);
  const auto res = xa_umac_run_pass_try_mpm(
    forms,
    start_id,
    int64_t{0},
    nullptr,
    xa_umac_total_fuel(),
    nullptr,
    nullptr,
    allowed
  );
  if (al_truthy(al_head(res))) {
    return al_tail(res);
  } else {
    return xa_mpm_reject(al_cat(what, al_cat(": ", al_if(al_is_str(al_tail(res)), [&]() { return al_tail(res); }, [&]() { return al_format_sexp(al_tail(res)); }))));
  }
}

/// Flatten an already macro-free program exactly as a downstream build would (full non-partial flattening).
[[nodiscard]] AlVal xa_mpm_flatten(auto forms) {
  [[maybe_unused]] const auto _chk = xa_check_no_internal_ops(forms);
  [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(forms);
  return xa_mod_enforce_privs(xa_expand_modules_if_opt(forms, nullptr, nullptr));
}

/// Gensym id span of a (lowercased) symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits),
/// or nil when the name carries no gensym.
[[nodiscard]] AlVal xa_mpm_mg_span(auto s) {
  const auto i = al_string_find(s, "__mg_", int64_t{0});
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto j = xa_mpm_digits_end(s, (i + int64_t{5}), al_len(s));
    if ((j > (i + int64_t{5})) && (j < al_len(s)) && al_equal(al_at(s, j), int64_t{95})) {
      return al_cons(i, j);
    } else {
      return nullptr;
    }
  }
}

/// Index of the first non-digit byte of `s` at or after `i`.
[[nodiscard]] AlVal xa_mpm_digits_end(auto s, auto i, auto n) {
  if ((i < n) && (al_at(s, i) >= int64_t{48}) && (al_at(s, i) <= int64_t{57})) {
    return xa_mpm_digits_end(s, (i + int64_t{1}), n);
  } else {
    return i;
  }
}

/// Flatten an S-expression into canonical tokens (reversed), renumbering gensym ids by first occurrence so two
/// expansions that differ only in gensym numbering compare equal; `nid` counts the ids seen so far. Plain symbols
/// keep their exact case (tag "s") and renumbered gensyms use their own tag "g" so they never alias a literal name.
[[nodiscard]] AlVal xa_mpm_canon_loop(auto stk, auto acc, auto idmap, auto nid) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_mpm_canon_loop(rem, al_cons(al_cons("n", nullptr), acc), idmap, nid);
    } else if (al_is_sym(x)) {
      const auto s = al_str(x);
      const auto sp = xa_mpm_mg_span(al_string_downcase(s));
      if (al_is_null(sp)) {
        return xa_mpm_canon_loop(rem, al_cons(al_cons("s", s), acc), idmap, nid);
      } else {
        const auto id = al_sub(s, (al_head(sp) + int64_t{5}), al_tail(sp));
        const auto hit = xa_avl_get(id, idmap);
        const auto k = al_if(al_is_null(hit), [&]() { return nid; }, [&]() { return al_tail(hit); });
        const auto cs = al_cat(al_sub(s, int64_t{0}, al_head(sp)), al_cat("__mg_c", al_cat(al_str(k), al_sub(s, al_tail(sp), al_len(s)))));
        return xa_mpm_canon_loop(
          rem,
          al_cons(al_cons("g", cs), acc),
          al_if(al_is_null(hit), [&]() { return xa_avl_put(id, k, idmap); }, [&]() { return idmap; }),
          al_if(al_is_null(hit), [&]() { return (nid + int64_t{1}); }, [&]() { return nid; })
        );
      }
    } else if (al_is_pair(x)) {
      return xa_mpm_canon_loop(
        al_cons(al_head(x), al_cons(al_tail(x), rem)),
        al_cons(al_cons("p", nullptr), acc),
        idmap,
        nid
      );
    } else if (al_is_vec(x)) {
      return xa_mpm_canon_loop(
        xa_umac_push_vec(x, int64_t{0}, al_len(x), rem),
        al_cons(al_cons("v", al_len(x)), acc),
        idmap,
        nid
      );
    } else {
      return xa_mpm_canon_loop(rem, al_cons(al_cons("a", x), acc), idmap, nid);
    }
  }
}

/// Compare two canonical token lists element by element (tag and payload `equal`).
[[nodiscard]] AlVal xa_mpm_tokens_eq(auto as, auto bs) {
  if (al_is_null(as) && al_is_null(bs)) {
    return true;
  } else if (al_is_null(as) || al_is_null(bs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(as)), al_head(al_head(bs))) &&
    al_equal(al_tail(al_head(as)), al_tail(al_head(bs)))) {
    return xa_mpm_tokens_eq(al_tail(as), al_tail(bs));
  } else {
    return nullptr;
  }
}

/// True when two form lists are identical up to a consistent renumbering of gensym ids.
[[nodiscard]] AlVal xa_mpm_alpha_eq(auto a, auto b) {
  return xa_mpm_tokens_eq(
    xa_mpm_canon_loop(al_list(a), nullptr, nullptr, int64_t{0}),
    xa_mpm_canon_loop(al_list(b), nullptr, nullptr, int64_t{0})
  );
}

/// Unwrap an `xa-try` result vector, turning any failure into a fail-closed `NOT_PRIVATE_MODULE:` rejection.
[[nodiscard]] AlVal xa_mpm_unwrap(auto what, auto r) {
  if (al_equal(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return xa_mpm_reject(al_cat(what, al_cat(": ", al_if(al_is_str(al_at_c<1>(r)), [&]() { return al_at_c<1>(r); }, [&]() { return al_format_sexp(al_at_c<1>(r)); }))));
  }
}

/// Validate one module form's shape (proper list, valid module name); `what` names it in the rejection.
[[nodiscard]] AlVal xa_mpm_chk_mod_shape(auto f, auto what) {
  if ((!(al_equal(xa_mpm_head(f), "module"))) || al_is_null(xa_proper_list_p(f))) {
    return xa_mpm_reject(al_cat(what, " must be a (module ...) form"));
  } else if (al_is_null(al_is_pair(al_tail(f))) ||
    al_is_null(al_is_sym(al_nth(int64_t{1}, f))) ||
    al_is_null(al_nth(int64_t{1}, f)) ||
    al_is_null(xa_mod_valid_name_p(al_string_downcase(al_str(al_nth(int64_t{1}, f)))))) {
    return xa_mpm_reject(al_cat("invalid module name in ", what));
  } else {
    return true;
  }
}

/// Validate the dependency modules preceding the target: each is a well-formed `(module ...)` with no `defmacro`
/// and no nested module, so it expands identically in the reference and the module-preserving pipelines.
[[nodiscard]] AlVal xa_mpm_chk_deps(auto deps) {
  if (al_is_null(al_tail(deps))) {
    return true;
  } else {
    const auto d = al_head(deps);
    [[maybe_unused]] const auto _s = xa_mpm_chk_mod_shape(d, "dependency");
    [[maybe_unused]] const auto _m = al_if(al_truthy(xa_umac_has_defmacro_p(al_list(d))), [&]() { return xa_mpm_reject(al_cat("dependency module ", al_cat(al_string_downcase(al_str(al_nth(int64_t{1}, d))), " defines a defmacro"))); }, [&]() { return true; });
    [[maybe_unused]] const auto _n = xa_mpm_split_body(al_tail(al_tail(d)), nullptr, nullptr);
    return xa_mpm_chk_deps(al_tail(deps));
  }
}

/// All but the last element of a non-empty proper list, in order.
[[nodiscard]] AlVal xa_mpm_butlast(auto xs, auto acc) {
  if (al_is_null(al_tail(xs))) {
    return al_reverse(acc);
  } else {
    return xa_mpm_butlast(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Last element of a non-empty proper list.
[[nodiscard]] AlVal xa_mpm_last(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_mpm_last(al_tail(xs));
  }
}

/// Expand only the private `defmacro`s of the last module of `(dep_1 ... dep_k target)` while keeping its
/// `(module M (import ...) (export ...) ...)` wrapper, so a library module can be pre-expanded and cached
/// independently of its importers. The `dep_i` are macro-free modules the target may import; every import must
/// resolve against them (full non-partial flattening). Fails closed with `NOT_PRIVATE_MODULE: <reason>` unless the
/// target exports no macro and the printed target, read back, prefixed with the deps and flattened, matches the
/// standard flatten-then-expand frontend over the whole program up to gensym numbering. Returns only the target text.
// effects: (!try !jit)
[[nodiscard]] AlVal xa_expand_module_private_macros_source(auto forms0) {
  if (al_is_null(al_is_pair(forms0)) || al_is_null(xa_proper_list_p(forms0))) {
    return xa_mpm_reject("input must be a non-empty list of (module ...) forms ending in exactly one target module");
  } else {
    [[maybe_unused]] const auto _d = xa_mpm_chk_deps(forms0);
    [[maybe_unused]] const auto _t = xa_mpm_chk_mod_shape(xa_mpm_last(forms0), "target");
    const auto forms = xa_mpm_unwrap(
      "reader",
      al_try([=]() -> AlVal {
        return xa_norm_vec_lits(forms0);
      })
    );
    const auto deps = xa_mpm_butlast(forms, nullptr);
    const auto mf = xa_mpm_last(forms);
    const auto mname = al_nth(int64_t{1}, mf);
    const auto sp = xa_mpm_split_body(al_tail(al_tail(mf)), nullptr, nullptr);
    const auto hdrs = al_head(sp);
    const auto body = al_tail(sp);
    const auto mset = xa_mpm_macro_names(body, nullptr);
    if (al_is_null(mset)) {
      return xa_mpm_reject("module defines no defmacro");
    } else {
      [[maybe_unused]] const auto _h = xa_mpm_chk_headers(hdrs, mset);
      const auto rprep = xa_mpm_unwrap(
        "reference expansion",
        al_try([=]() -> AlVal {
          return xa_mpm_flat_prep(forms);
        })
      );
      const auto rres = xa_mpm_run_waves("reference expansion", al_tail(rprep), al_head(rprep));
      const auto ref = xa_mpm_unwrap(
        "reference expansion",
        al_try([=]() -> AlVal {
          return xa_mpm_flat_post(al_head(rres), al_tail(rres));
        })
      );
      const auto bstart = xa_mpm_unwrap(
        "private expansion",
        al_try([=]() -> AlVal {
          return xa_mpm_body_prep(body);
        })
      );
      const auto bres = xa_mpm_run_waves("private expansion", body, bstart);
      const auto ebody = xa_mpm_unwrap(
        "private expansion",
        al_try([=]() -> AlVal {
          return xa_mpm_body_post(al_head(bres), al_tail(bres));
        })
      );
      const auto exps = xa_mpm_export_set(hdrs, nullptr);
      [[maybe_unused]] const auto _k = xa_mpm_chk_exports_kept(
        xa_avl_keys_stk(al_list(exps), nullptr),
        xa_mpm_def_names(body, nullptr),
        xa_mpm_def_names(ebody, nullptr)
      );
      [[maybe_unused]] const auto _sv = al_if((al_truthy(xa_esq_loop(ebody, AlMap{})) || al_truthy(xa_esq_loop(ref, AlMap{}))), [&]() { return xa_mpm_reject("macro expansion shares a vector literal"); }, [&]() { return true; });
      const auto out = al_cons(al_sym("module"), al_cons(mname, xa_append_fast(hdrs, ebody)));
      const auto txt = xa_mpm_unwrap(
        "format",
        al_try([=]() -> AlVal {
          return xa_fmt_src_prog_loop(al_list(out), nullptr, xa_std_lparen(), xa_std_rparen());
        })
      );
      const auto back = xa_mpm_unwrap(
        "re-read",
        al_try([=]() -> AlVal {
          return xa_norm_vec_lits(xa_std_parse_lisp(txt));
        })
      );
      [[maybe_unused]] const auto _one = al_if((al_is_pair(back) && al_is_null(al_tail(back))), [&]() { return true; }, [&]() { return xa_mpm_reject("re-read yielded more than one form"); });
      const auto chk = xa_mpm_unwrap(
        "re-flatten",
        al_try([=]() -> AlVal {
          return xa_mpm_flatten(xa_append_fast(deps, back));
        })
      );
      if (al_truthy(xa_mpm_alpha_eq(xa_norm_vec_lits(ref), xa_norm_vec_lits(chk)))) {
        return txt;
      } else {
        return xa_mpm_reject("module-preserving expansion differs from the flattened reference expansion");
      }
    }
  }
}

