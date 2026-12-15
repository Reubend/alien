// [Alien pure view (cpp) | 213 fns, 0 structs | 0 effectful]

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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_be_leaf_ub_shared_cold_acc(auto ref, auto ns, auto pc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_blks_by_top_acc(auto ref, auto ns, auto top, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_has_u64_big_ks(auto bm, auto ks);
[[nodiscard]] AlVal xa_be_leaf_ub_defer_is_p(auto ref, auto is, auto has_bigs);
[[nodiscard]] AlVal xa_be_leaf_ub_bail_cands_raw(auto ref, auto ns, auto tch, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_bail_fix(auto s, auto r, auto fuel, auto did_nondef);
[[nodiscard]] AlVal xa_be_leaf_ub_is_rtsym_p(auto is, auto syms);
[[nodiscard]] AlVal xa_be_leaf_ub_r3_cands_acc(auto ref, auto ns, auto pc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_r3w_cands_acc(auto ref, auto ns, auto pc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_r5u_is(auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_has_bconst_ns(auto ref, auto ns);
[[nodiscard]] AlVal xa_be_leaf_ub_has_bconst_is(auto is);
[[nodiscard]] AlVal xa_be_leaf_ub_has_fbox_ns(auto ref, auto ns);
[[nodiscard]] AlVal xa_be_leaf_ub_has_fbox_is(auto is);
[[nodiscard]] AlVal xa_be_leaf_ub_iw(auto is, auto ops, auto ty, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_dead_params_uc(auto ref, auto ns, auto uc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_dp(auto uc, auto bn, auto ps, auto j, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_dd_blks(auto ref, auto ns, auto uc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_dd_is(auto is, auto uc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_dd_all_zero_p(auto ds, auto uc);
[[nodiscard]] AlVal xa_be_leaf_ub_carriers(auto s, auto ps);
[[nodiscard]] AlVal xa_be_leaf_ub_kw2_blks(auto ref, auto an, auto wm, auto ns, auto km);
[[nodiscard]] AlVal xa_be_leaf_ub_kw2_is(auto ref, auto an, auto wm, auto dbn, auto is, auto km);
[[nodiscard]] AlVal xa_be_leaf_ub_kw2_arm_ok_p(auto ref, auto bn);
[[nodiscard]] AlVal xa_be_leaf_ub_sp_loop(auto ref, auto ns, auto pc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_mc_loop(auto ref, auto ns, auto pc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_count_bails(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_ic_loop(auto ref, auto ns, auto entry, auto pc, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_finish_loopraw(auto s2, auto f, auto used_nc);
[[nodiscard]] AlVal xa_be_leaf_ub_untag_idle_p(auto s2, auto s1p);
[[nodiscard]] AlVal xa_be_leaf_ub_back_edge_p(auto ref);
[[nodiscard]] AlVal xa_be_leaf_ub_pos_map(auto ns, auto k, auto m);
[[nodiscard]] AlVal xa_be_leaf_ub_back_edge_ns(auto ref, auto ns, auto pos);
[[nodiscard]] AlVal xa_be_leaf_ub_back_rs(auto rs, auto k, auto pos);
[[nodiscard]] AlVal xa_be_leaf_ub_finish_variants(auto s2, auto s1p, auto f, auto used_nc);
[[nodiscard]] AlVal xa_be_leaf_ub_cost(auto ref);
[[nodiscard]] AlVal xa_be_leaf_ub_cost_ns(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_live_cost(auto ref);
[[nodiscard]] AlVal xa_be_leaf_ub_live_cost_ns(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_live_insts(auto ref, auto is, auto n);
[[nodiscard]] AlVal xa_be_leaf_ub_real_insts(auto is, auto n);
[[nodiscard]] AlVal xa_be_leaf_ub_cyclic_p(auto ref, auto bn);
[[nodiscard]] AlVal xa_be_leaf_ub_reach_p(auto ref, auto target, auto work, auto seen);
[[nodiscard]] AlVal xa_be_leaf_ub_succs(auto ref, auto bn);
[[nodiscard]] AlVal xa_be_leaf_ub_succ_names(auto rs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_finish_pick(auto s2, auto s2u, auto f, auto used_nc);
[[nodiscard]] AlVal xa_be_leaf_ub_r9g_bail_p(auto r);
[[nodiscard]] AlVal xa_be_leaf_ub_finish_better(auto s2, auto r, auto f, auto used_nc);
[[nodiscard]] AlVal xa_be_leaf_ub_finish_tail(auto s2, auto f);
[[nodiscard]] AlVal xa_be_leaf_ub_finish_ok_p(auto s, auto used_nc);
[[nodiscard]] AlVal xa_be_leaf_ub_untag(auto s, auto f, auto g);
[[nodiscard]] AlVal xa_be_leaf_ub_untag_r11p(auto s, auto f);
[[nodiscard]] AlVal xa_be_leaf_ub_untag_rest(auto s1p, auto s, auto f, auto g);
[[nodiscard]] AlVal xa_be_leaf_ub_try_each_w(auto s, auto rnd, auto rule, auto xs);
[[nodiscard]] AlVal xa_be_leaf_ub_r14_cands(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_r14_ps(auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_ptr_params(auto ref, auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_iv8_cands(auto ref, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_iv8_ps(auto ref, auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_sar3_site_p(auto ss, auto n);
[[nodiscard]] AlVal xa_be_leaf_ub_r12_fix(auto s, auto rnd, auto fuel, auto g);
[[nodiscard]] AlVal xa_be_leaf_ub_r12w_pending_p(auto sc);
[[nodiscard]] AlVal xa_be_leaf_ub_r12w_close(auto s, auto rnd);
[[nodiscard]] AlVal xa_be_leaf_ub_r12_cands(auto ref, auto ns, auto acc, auto g);
[[nodiscard]] AlVal xa_be_leaf_ub_r12_is(auto ref, auto is, auto acc, auto g);
[[nodiscard]] AlVal xa_be_leaf_ub_r12_reads_p(auto ref, auto os);
[[nodiscard]] AlVal xa_be_leaf_ub_is_ok_p(auto ref, auto is);
[[nodiscard]] AlVal xa_be_leaf_ub_blk_vals_fx_p(auto ref, auto an, auto bn);
[[nodiscard]] AlVal xa_be_leaf_ub_val_names(auto ps, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_val_dsts(auto is, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_names_fx_p(auto an, auto bn, auto ns);
[[nodiscard]] AlVal xa_be_leaf_ub_final_ok_p(auto ref);
[[nodiscard]] AlVal xa_be_leaf_ub_retreat_p(auto cfg, auto rpo, auto pos);
[[nodiscard]] AlVal xa_be_leaf_ub_retreat_rs(auto rs, auto b, auto pos);
[[nodiscard]] AlVal xa_be_leaf_ub_mk_unpriv(auto ref);
[[nodiscard]] AlVal xa_be_leaf_ub_effects_chk(auto em, auto r8, auto lb, auto i, auto n);
[[nodiscard]] AlVal xa_be_leaf_ub_eff_split(auto es, auto dn, auto pre);
[[nodiscard]] AlVal xa_be_leaf_ub_owner_walk(auto mm, auto memo, auto cur, auto trail, auto fuel);
[[nodiscard]] AlVal xa_be_leaf_ub_memo_fill(auto memo, auto trail, auto root);
[[nodiscard]] AlVal xa_be_leaf_ub_exits_blks(auto bs, auto i, auto lm, auto mm, auto rm, auto r0s, auto r8m, auto memo);
[[nodiscard]] AlVal xa_be_leaf_mod_bigs(auto ds, auto m);
[[nodiscard]] AlVal xa_be_leaf_ub_verify_fn_ref_from(auto fn_pre, auto lfn_unpriv, auto cps, auto cret, auto script, auto mdata, auto pre);
[[nodiscard]] AlVal xa_be_leaf_ub_wits_b(auto bs, auto i, auto nz, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_wits_is(auto is, auto k, auto nz, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_max_blks();
[[nodiscard]] AlVal xa_be_leaf_ub_pre_size_ok_p(auto f);
[[nodiscard]] AlVal xa_be_leaf_ub_size_ok_p(auto f);
[[nodiscard]] AlVal xa_be_leaf_ub_cps_ok_p(auto cps);
[[nodiscard]] AlVal xa_be_leaf_ub_dom_any_tch_p(auto ref, auto an, auto idom, auto bi, auto tch, auto ibs);
[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_nondef(auto ref, auto bs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_scan(auto ref, auto ns, auto tch, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_irred_bidxs(auto ref, auto an, auto ns, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_dom_scan(auto ref, auto an, auto ns, auto tch, auto ibs, auto acc);
[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_profitable_p(auto ref);
[[nodiscard]] AlVal xa_be_leaf_ub_has_mem_op_p(auto ref, auto ns);
[[nodiscard]] AlVal xa_be_leaf_ub_is_mem_p(auto is);
[[nodiscard]] AlVal xa_be_leaf_ub_has_good_ret_p(auto ref, auto an, auto ns, auto seen_nonneg);
[[nodiscard]] AlVal xa_be_leaf_ub_search_data_opt(auto fn_pre, auto cps, auto cret, auto mdata, auto untag_p);
[[nodiscard]] AlVal xa_be_leaf_ub_search_out(auto s1, auto used_nc);
[[nodiscard]] AlVal xa_be_leaf_unify_data_opt(auto fn, auto cps, auto cret, auto mdata, auto untag_p);
[[nodiscard]] AlVal xa_be_leaf_ub_shared_pre(auto fn, auto cps, auto cret, auto mdata, auto a, auto b);
[[nodiscard]] AlVal xa_be_leaf_ub_common_len(auto a, auto b, auto k);
[[nodiscard]] AlVal xa_be_leaf_ub_replay_n(auto ref, auto steps, auto n);
[[nodiscard]] AlVal xa_be_leaf_ub_drop(auto steps, auto n);
[[nodiscard]] AlVal xa_be_leaf_unify_check(auto fn, auto sr, auto cps, auto cret, auto mdata, auto pre);
[[nodiscard]] AlVal xa_be_leaf_ub_attrs_delta_p(auto lfn, auto u);
[[nodiscard]] AlVal xa_be_leaf_fn_bail_blks(auto bs, auto i);
[[nodiscard]] AlVal xa_be_leaf_ub_tag_list_acc(auto fps, auto m, auto acc);
[[nodiscard]] AlVal xa_be_leaf_unify_mod_data_opt(auto fn, auto fn_map, auto cps, auto cret, auto mdata, auto untag_p);
[[nodiscard]] AlVal xa_be_leaf_unbox_air_wits_mod_data_opt(auto fn, auto fn_map, auto params, auto ret_ty, auto mdata, auto untag_p);
[[nodiscard]] AlVal xa_be_leaf_unbox_wits_of(auto fn, auto r);
[[nodiscard]] AlVal xa_be_leaf_unbox_wits_1(auto fn, auto r);
[[nodiscard]] AlVal xa_be_leaf_pick_loopraw(auto a, auto b);
[[nodiscard]] AlVal xa_be_leaf_mc_cost(auto is);
[[nodiscard]] AlVal xa_be_leaf_mc_loops(auto v, auto i, auto n, auto seen, auto acc);
[[nodiscard]] AlVal xa_be_leaf_mc_last(auto x);
[[nodiscard]] AlVal xa_be_leaf_mc_cost_at(auto v, auto i, auto n, auto spans, auto acc);
[[nodiscard]] AlVal xa_be_leaf_mc_in_span_p(auto i, auto spans);
[[nodiscard]] AlVal xa_be_leaf_ub_rule_in_p(auto sc, auto rule);
[[nodiscard]] AlVal xa_be_leaf_ub_untag_script_p(auto sc);
[[nodiscard]] AlVal xa_be_leaf_entry_params_acc(auto params, auto tags, auto acc);

/// Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
/// of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
[[nodiscard]] AlVal xa_be_leaf_ub_step(auto ref, auto step) {
  const auto rnd = al_nth(int64_t{0}, step);
  const auto rule = al_nth(int64_t{1}, step);
  const auto a = al_nth(int64_t{2}, step);
  const auto b = al_nth(int64_t{3}, step);
  const auto ref0 = [&]() -> AlVal {
    const auto r0 = al_if((rnd > al_get(ref, "round")), [&]() { return xa_be_leaf_rw_dirty(al_put(ref, "round", rnd)); }, [&]() { return ref; });
    if (al_eq(rule, al_sym("r6")) || al_is_null(al_get(r0, "r6-an"))) {
      return r0;
    } else {
      return al_put(al_put(r0, "r6-an", nullptr), "r6-tch", nullptr);
    }
  }();
  if (rnd < al_get(ref, "round")) {
    return al_sym("fail");
  } else if (al_eq(rule, al_sym("r0"))) {
    return xa_be_leaf_rw_r0(ref0, a);
  } else if (al_eq(rule, al_sym("r1"))) {
    return xa_be_leaf_rw_r1(ref0, a);
  } else if (al_eq(rule, al_sym("r1b"))) {
    return xa_be_leaf_rw_r1b(ref0, a);
  } else if (al_eq(rule, al_sym("r1bt"))) {
    return xa_be_leaf_rw_r1bt(ref0, a);
  } else if (al_eq(rule, al_sym("r2"))) {
    return xa_be_leaf_rw_r2(ref0, a);
  } else if (al_eq(rule, al_sym("r2z"))) {
    return xa_be_leaf_rw_r2z(ref0, a);
  } else if (al_eq(rule, al_sym("r3"))) {
    return xa_be_leaf_rw_r3(ref0, a);
  } else if (al_eq(rule, al_sym("r3w"))) {
    return xa_be_leaf_rw_r3w(ref0, a);
  } else if (al_eq(rule, al_sym("r5"))) {
    return xa_be_leaf_rw_r5(ref0, a);
  } else if (al_eq(rule, al_sym("r5u"))) {
    return xa_be_leaf_rw_r5u(ref0, a);
  } else if (al_eq(rule, al_sym("r5u64"))) {
    return xa_be_leaf_rw_r5u64(ref0);
  } else if (al_eq(rule, al_sym("r5u64a"))) {
    return xa_be_leaf_rw_r5u64a(ref0);
  } else if (al_eq(rule, al_sym("r5f"))) {
    return xa_be_leaf_rw_r5f(ref0);
  } else if (al_eq(rule, al_sym("r5s"))) {
    return xa_be_leaf_rw_r5s(ref0, a);
  } else if (al_eq(rule, al_sym("r6"))) {
    return xa_be_leaf_rw_r6(ref0, a);
  } else if (al_eq(rule, al_sym("r6final"))) {
    return xa_be_leaf_rw_r6_final(ref0);
  } else if (al_eq(rule, al_sym("r7"))) {
    return xa_be_leaf_rw_r7(ref0, a);
  } else if (al_eq(rule, al_sym("r7b"))) {
    return xa_be_leaf_rw_r7b(ref0);
  } else if (al_eq(rule, al_sym("r8"))) {
    return xa_be_leaf_rw_r8(ref0, a);
  } else if (al_eq(rule, al_sym("r8nc"))) {
    return xa_be_leaf_rw_r8nc(ref0, a);
  } else if (al_eq(rule, al_sym("r9g"))) {
    return xa_be_leaf_rw_r9g(ref0, a);
  } else if (al_eq(rule, al_sym("r9"))) {
    return xa_be_leaf_rw_r9(ref0, a);
  } else if (al_eq(rule, al_sym("r10"))) {
    return xa_be_leaf_rw_r10(ref0, a);
  } else if (al_eq(rule, al_sym("r10p"))) {
    return xa_be_leaf_rw_r10p(ref0, a, b);
  } else if (al_eq(rule, al_sym("r10s"))) {
    return xa_be_leaf_rw_r10s(ref0, a);
  } else if (al_eq(rule, al_sym("r10m"))) {
    return xa_be_leaf_rw_r10m(ref0, a);
  } else if (al_eq(rule, al_sym("r11u"))) {
    return xa_be_leaf_rw_r11_u64(ref0, a);
  } else if (al_eq(rule, al_sym("r11b"))) {
    return xa_be_leaf_rw_r11_bool(ref0, a);
  } else if (al_eq(rule, al_sym("r11bj"))) {
    return xa_be_leaf_rw_r11_bool_joint(ref0);
  } else if (al_eq(rule, al_sym("r11f"))) {
    return xa_be_leaf_rw_r11_f64(ref0);
  } else if (al_eq(rule, al_sym("r11p"))) {
    return xa_be_leaf_rw_r11_ptr(ref0, a);
  } else if (al_eq(rule, al_sym("r12"))) {
    return xa_be_leaf_rw_r12_opt(ref0, a, nullptr);
  } else if (al_eq(rule, al_sym("r12g"))) {
    return xa_be_leaf_rw_r12_opt(ref0, a, true);
  } else if (al_eq(rule, al_sym("r12w"))) {
    return xa_be_leaf_rw_dirty(ref0);
  } else if (al_eq(rule, al_sym("r13"))) {
    return xa_be_leaf_rw_r13(ref0, a);
  } else if (al_eq(rule, al_sym("r14"))) {
    return xa_be_leaf_rw_r14(ref0, a);
  } else {
    return al_sym("fail");
  }
}

/// Search state `(ref script-rev applied-p budget)`: try step while budget > 0; on success record it.
[[nodiscard]] AlVal xa_be_leaf_ub_try(auto s, auto step) {
  const auto rem = al_nth(int64_t{3}, s);
  if (rem <= int64_t{0}) {
    return s;
  } else {
    const auto r = xa_be_leaf_ub_step(al_nth(int64_t{0}, s), step);
    if (al_eq(r, al_sym("fail"))) {
      return al_list(
        al_nth(int64_t{0}, s),
        al_nth(int64_t{1}, s),
        al_nth(int64_t{2}, s),
        al_fx_sub(rem, int64_t{1})
      );
    } else {
      return al_list(r, al_cons(step, al_nth(int64_t{1}, s)), true, al_fx_sub(rem, int64_t{1}));
    }
  }
}

/// Try `(rnd rule x)` for every x of xs, stopping early if the global work budget is exhausted.
[[nodiscard]] AlVal xa_be_leaf_ub_try_each(auto s, auto rnd, auto rule, auto xs) {
  if (al_is_null(xs) || (al_nth(int64_t{3}, s) <= int64_t{0})) {
    return s;
  } else {
    return xa_be_leaf_ub_try_each(
      xa_be_leaf_ub_try(s, al_list(rnd, rule, al_head(xs))),
      rnd,
      rule,
      al_tail(xs)
    );
  }
}

/// xa-be-leaf-ub-try-each that also stops once the clone exceeds the post-unbox block cap: each checked R6 return adds
/// blocks and no later finish pass removes any, so such a clone can only decline and further analysis is wasted.
[[nodiscard]] AlVal xa_be_leaf_ub_try_each_capped(auto s, auto rnd, auto rule, auto xs) {
  if (al_is_null(xs) ||
    (al_nth(int64_t{3}, s) <= int64_t{0}) ||
    (xa_list_len(al_get(al_nth(int64_t{0}, s), "order")) > xa_be_leaf_ub_max_blks())) {
    return s;
  } else {
    return xa_be_leaf_ub_try_each_capped(
      xa_be_leaf_ub_try(s, al_list(rnd, rule, al_head(xs))),
      rnd,
      rule,
      al_tail(xs)
    );
  }
}

/// Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates; O(N) via `pc`).
[[nodiscard]] AlVal xa_be_leaf_ub_shared_cold(auto ref, auto ns) {
  return xa_be_leaf_ub_shared_cold_acc(ref, ns, xa_be_leaf_rw_pred_counts(ref), nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_shared_cold_acc(auto ref, auto ns, auto pc, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_has(pc, al_head(ns)) &&
    (al_get(pc, al_head(ns)) >= int64_t{2}) &&
    al_truthy(xa_be_leaf_rw_cold_p(xa_be_leaf_rw_blk(ref, al_head(ns))))) {
    return xa_be_leaf_ub_shared_cold_acc(ref, al_tail(ns), pc, al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_shared_cold_acc(ref, al_tail(ns), pc, acc);
  }
}

/// Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
[[nodiscard]] AlVal xa_be_leaf_ub_blks_by_top(auto ref, auto ns, auto top) {
  return xa_be_leaf_ub_blks_by_top_acc(ref, ns, top, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_blks_by_top_acc(auto ref, auto ns, auto top, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, al_head(ns))), top)) {
    return xa_be_leaf_ub_blks_by_top_acc(ref, al_tail(ns), top, al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_blks_by_top_acc(ref, al_tail(ns), top, acc);
  }
}

/// True when `ref` has at least one static 64-bit BigInt constant in `[-2^63, 2^64 - 1]` (candidate for `R5u64a`).
[[nodiscard]] AlVal xa_be_leaf_ub_has_u64_big_p(auto ref) {
  return xa_be_leaf_ub_has_u64_big_ks(al_get(ref, "bigs"), al_map_keys(al_get(ref, "bigs")));
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_u64_big_ks(auto bm, auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto bv = al_get(bm, al_head(ks));
    return (al_is_int(bv) &&
      (bv >= int64_t{-9223372036854775807LL-1}) &&
      (bv <= al_big_int("18446744073709551615")));
  }())) {
    return true;
  } else {
    return xa_be_leaf_ub_has_u64_big_ks(bm, al_tail(ks));
  }
}

/// True when block `b` contains a fresh `l.alloc`, static 64-bit BigInt constant, or 64-bit arithmetic fallback on a
/// BigInt/u64 carrier that `R5s`/`R5u64a` may lower once ordinary cold fallbacks and error arms are pruned first.
[[nodiscard]] AlVal xa_be_leaf_ub_defer_r8_u64_p(auto ref, auto b) {
  return xa_be_leaf_ub_defer_is_p(ref, xa_be_leaf_rb_insts(b), xa_be_leaf_ub_has_u64_big_p(ref));
}

[[nodiscard]] AlVal xa_be_leaf_ub_defer_is_p(auto ref, auto is, auto has_bigs) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    const auto rs = xa_be_leaf_rw_rt_sym(i);
    const auto a0 = al_if(al_equal(op, "h.const"), [&]() { return xa_be_leaf_rw_arg(i, int64_t{0}); }, [&]() { return nullptr; });
    return al_or(
      al_equal(op, "l.alloc"),
      [&]() -> AlVal {
        return al_and(
          has_bigs,
          [&]() -> AlVal {
            return al_or(
              al_and(
                al_is_pair(a0),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(al_head(a0), al_sym("imm-data")),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto bv = al_get(al_get(ref, "bigs"), al_str(al_nth(int64_t{1}, a0)));
                        return (al_is_int(bv) &&
                          (bv >= int64_t{-9223372036854775807LL-1}) &&
                          (bv <= al_big_int("18446744073709551615")));
                      }();
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  xa_be_x64_leaf_in_p(rs, sexp("rt_div2", "rt_sub2", "rt_mul2", "rt_add2")),
                  [&]() -> AlVal {
                    return al_and(
                      (xa_list_len(xa_air_inst_args(i)) == int64_t{3}),
                      [&]() -> AlVal {
                        return al_or(
                          xa_be_leaf_rw_r5u64a_big(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{1}))),
                          [&]() -> AlVal {
                            return xa_be_leaf_rw_r5u64a_big(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{2})));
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
    return xa_be_leaf_ub_defer_is_p(ref, al_tail(is), has_bigs);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_bail_cands_tch(auto ref, auto ns, auto tch, [[maybe_unused]] auto acc) {
  const auto all = xa_be_leaf_ub_bail_cands_raw(ref, ns, tch, nullptr);
  const auto non_def = xa_be_leaf_ub_r8nc_nondef(ref, all, nullptr);
  if (al_is_pair(non_def)) {
    return al_cons(true, non_def);
  } else {
    return al_cons(nullptr, nullptr);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_bail_cands_raw(auto ref, auto ns, auto tch, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_truthy([&]() -> AlVal {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    return al_and(
      (!(al_has(tch, al_head(ns)))),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))),
          [&]() -> AlVal {
            return al_and(
              al_or(
                xa_be_leaf_rw_cold_p(b),
                [&]() -> AlVal {
                  return al_equal(xa_be_leaf_rw_top(b), "trap");
                }
              ),
              [&]() -> AlVal {
                return xa_be_leaf_rw_r8_body_ok_p(ref, b);
              }
            );
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_ub_bail_cands_raw(ref, al_tail(ns), tch, al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_bail_cands_raw(ref, al_tail(ns), tch, acc);
  }
}

/// Iterate R8 bailouts within the current round, refreshing conservative `tch` (reusing cached `an`, zero extra
/// `iv-analyze` calls) whenever bailing cold blocks remove outgoing edges that un-touch downstream cold blocks;
/// yields back to the next round once non-deferred cold blocks finish and only deferred BigInt/alloc blocks remain.
[[nodiscard]] AlVal xa_be_leaf_ub_bail_step(auto s, auto r) {
  return xa_be_leaf_ub_bail_fix(s, r, int64_t{64}, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_bail_fix(auto s, auto r, auto fuel, auto did_nondef) {
  if ((fuel <= int64_t{0}) || (al_nth(int64_t{3}, s) <= int64_t{0})) {
    return s;
  } else {
    const auto ref0 = al_if(al_truthy(al_get(al_nth(int64_t{0}, s), "tch-stale")), [&]() { return al_put(al_put(al_nth(int64_t{0}, s), "tch", nullptr), "tch-stale", nullptr); }, [&]() { return al_nth(int64_t{0}, s); });
    const auto rt = xa_be_leaf_rw_touched_res(ref0);
    const auto ref1 = al_head(rt);
    const auto tch = al_tail(rt);
    const auto cr = xa_be_leaf_ub_bail_cands_tch(ref1, al_get(ref1, "order"), tch, nullptr);
    const auto nd_p = al_head(cr);
    const auto cs = al_tail(cr);
    if (al_is_null(cs) || (al_truthy(did_nondef) && (!al_truthy(nd_p)))) {
      return al_list(ref1, al_nth(int64_t{1}, s), al_nth(int64_t{2}, s), al_nth(int64_t{3}, s));
    } else {
      const auto s1 = xa_be_leaf_ub_try_each(
        al_list(ref1, al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s)),
        r,
        al_sym("r8"),
        cs
      );
      const auto s2 = al_list(
        al_nth(int64_t{0}, s1),
        al_nth(int64_t{1}, s1),
        al_or(al_nth(int64_t{2}, s), [&]() -> AlVal { return al_nth(int64_t{2}, s1); }),
        al_nth(int64_t{3}, s1)
      );
      const auto over = (xa_be_leaf_ub_count_bails(
        al_nth(int64_t{0}, s2),
        al_get(al_nth(int64_t{0}, s2), "order"),
        int64_t{0}
      ) >= int64_t{96});
      if ((!(al_truthy(al_nth(int64_t{2}, s1)))) ||
        al_truthy(over) ||
        (!(al_truthy(al_get(al_nth(int64_t{0}, s2), "tch-stale"))))) {
        return s2;
      } else {
        return xa_be_leaf_ub_bail_fix(
          s2,
          r,
          al_fx_sub(fuel, int64_t{1}),
          al_or(did_nondef, [&]() -> AlVal { return nd_p; })
        );
      }
    }
  }
}

/// O(N) candidate pre-filters for R3, R3w, R5u, R7b, R5f (avoiding full-graph failed applier scans per round).
[[nodiscard]] AlVal xa_be_leaf_ub_has_rtsym_p(auto ref, auto ns, auto syms) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_is_rtsym_p(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))), syms))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_rtsym_p(ref, al_tail(ns), syms);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_is_rtsym_p(auto is, auto syms) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_rt_sym(al_head(is)), syms))) {
    return true;
  } else {
    return xa_be_leaf_ub_is_rtsym_p(al_tail(is), syms);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r3_cands(auto ref) {
  if (!(al_truthy(xa_be_leaf_ub_has_rtsym_p(
    ref,
    al_get(ref, "order"),
    sexp("rt_ffi_read_i64", "rt_ffi_read_u64_be")
  )))) {
    return nullptr;
  } else {
    return xa_be_leaf_ub_r3_cands_acc(
      ref,
      al_get(ref, "order"),
      xa_be_leaf_rw_pred_counts(ref),
      nullptr
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r3_cands_acc(auto ref, auto ns, auto pc, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_has(pc, al_head(ns)) &&
    (al_get(pc, al_head(ns)) == int64_t{2}) &&
    (xa_list_len(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(ns)))) == int64_t{1})) {
    return xa_be_leaf_ub_r3_cands_acc(ref, al_tail(ns), pc, al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_r3_cands_acc(ref, al_tail(ns), pc, acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r3w_cands(auto ref) {
  if (!(al_truthy(xa_be_leaf_ub_has_rtsym_p(
    ref,
    al_get(ref, "order"),
    sexp("rt_ffi_write_i64", "rt_ffi_write_u64_be")
  )))) {
    return nullptr;
  } else {
    return xa_be_leaf_ub_r3w_cands_acc(
      ref,
      al_get(ref, "order"),
      xa_be_leaf_rw_pred_counts(ref),
      nullptr
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r3w_cands_acc(auto ref, auto ns, auto pc, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else if (al_has(pc, al_head(ns)) &&
    ((al_get(pc, al_head(ns)) == int64_t{2}) || (al_get(pc, al_head(ns)) == int64_t{3})) &&
    (xa_list_len(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(ns)))) <= int64_t{1})) {
    return xa_be_leaf_ub_r3w_cands_acc(ref, al_tail(ns), pc, al_cons(al_head(ns), acc));
  } else {
    return xa_be_leaf_ub_r3w_cands_acc(ref, al_tail(ns), pc, acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r5u_cands(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_r5u_cands(
      ref,
      al_tail(ns),
      xa_be_leaf_ub_r5u_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r5u_is(auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else if (al_truthy(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(al_head(is)))) &&
    al_equal(xa_be_leaf_rw_dty(al_head(is)), "val")) {
    return xa_be_leaf_ub_r5u_is(al_tail(is), al_cons(xa_be_leaf_rw_d0(al_head(is)), acc));
  } else {
    return xa_be_leaf_ub_r5u_is(al_tail(is), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_bool_seed_p(auto ref) {
  return al_or(
    (al_is_map(al_get(ref, "vb")) && (al_len(al_get(ref, "vb")) > int64_t{0})),
    [&]() -> AlVal {
      return xa_be_leaf_ub_has_bconst_ns(ref, al_get(ref, "order"));
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_bconst_ns(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_has_bconst_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_bconst_ns(ref, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_bconst_is(auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_op(al_head(is)), "h.const") &&
    (al_equal(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), sexp(al_sym("imm-t"))) ||
      al_equal(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), sexp(al_sym("imm-nil"))))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_bconst_is(al_tail(is));
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_f64_box_p(auto ref) {
  return xa_be_leaf_ub_has_fbox_ns(ref, al_get(ref, "order"));
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_fbox_ns(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_has_fbox_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_fbox_ns(ref, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_fbox_is(auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_equal(xa_be_leaf_rw_rt_sym(al_head(is)), "rt_f64_box") ||
    (al_equal(xa_be_leaf_rw_op(al_head(is)), "l.alloc") &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(is), int64_t{0}), int64_t{16})) &&
      al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_head(is), int64_t{1}), int64_t{4312})))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_fbox_is(al_tail(is));
  }
}

/// Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
[[nodiscard]] AlVal xa_be_leaf_ub_insts_where(auto ref, auto ns, auto ops, auto ty, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_insts_where(
      ref,
      al_tail(ns),
      ops,
      ty,
      xa_be_leaf_ub_iw(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))), ops, ty, acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_iw(auto is, auto ops, auto ty, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else if (al_truthy(al_member(xa_be_leaf_rw_op(al_head(is)), ops)) &&
    (al_is_null(ty) || al_equal(xa_be_leaf_rw_dty(al_head(is)), ty))) {
    return xa_be_leaf_ub_iw(al_tail(is), ops, ty, al_cons(xa_be_leaf_rw_d0(al_head(is)), acc));
  } else {
    return xa_be_leaf_ub_iw(al_tail(is), ops, ty, acc);
  }
}

/// Unused parameters `(blk . j)` of non-entry blocks (R10p all-edge prune candidates), highest index first, via O(1) `uc`.
[[nodiscard]] AlVal xa_be_leaf_ub_dead_params(auto ref, auto ns, auto acc) {
  return xa_be_leaf_ub_dead_params_uc(ref, ns, xa_be_leaf_rw_use_counts(ref), acc);
}

[[nodiscard]] AlVal xa_be_leaf_ub_dead_params_uc(auto ref, auto ns, auto uc, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_be_leaf_ub_dead_params_uc(
      ref,
      al_tail(ns),
      uc,
      xa_be_leaf_ub_dp(
        uc,
        al_head(ns),
        xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(ns))),
        int64_t{0},
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_dp(auto uc, auto bn, auto ps, auto j, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (!(al_has(uc, al_head(al_head(ps))))) {
    return xa_be_leaf_ub_dp(
      uc,
      bn,
      al_tail(ps),
      al_fx_add(j, int64_t{1}),
      al_cons(al_cons(bn, j), acc)
    );
  } else {
    return xa_be_leaf_ub_dp(uc, bn, al_tail(ps), al_fx_add(j, int64_t{1}), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_try_dps(auto s, auto rnd, auto dps) {
  if (al_is_null(dps) || (al_nth(int64_t{3}, s) <= int64_t{0})) {
    return s;
  } else {
    return xa_be_leaf_ub_try_dps(
      xa_be_leaf_ub_try(
        s,
        al_list(rnd, al_sym("r10p"), al_head(al_head(dps)), al_tail(al_head(dps)))
      ),
      rnd,
      al_tail(dps)
    );
  }
}

/// Collect dead pure instruction destination names in reverse order using the incremental `uc` map.
[[nodiscard]] AlVal xa_be_leaf_ub_dead_dsts(auto ref) {
  return xa_be_leaf_ub_dd_blks(ref, al_get(ref, "order"), xa_be_leaf_rw_use_counts(ref), nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_dd_blks(auto ref, auto ns, auto uc, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xa_be_leaf_ub_dd_blks(
      ref,
      al_tail(ns),
      uc,
      xa_be_leaf_ub_dd_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))), uc, acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_dd_is(auto is, auto uc, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else if (al_truthy(xa_be_leaf_rw_pure_p(al_head(is))) &&
    al_truthy(xa_be_leaf_ub_dd_all_zero_p(xa_air_inst_dsts(al_head(is)), uc)) &&
    al_truthy(xa_be_leaf_rw_d0(al_head(is)))) {
    return xa_be_leaf_ub_dd_is(al_tail(is), uc, al_cons(xa_be_leaf_rw_d0(al_head(is)), acc));
  } else {
    return xa_be_leaf_ub_dd_is(al_tail(is), uc, acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_dd_all_zero_p(auto ds, auto uc) {
  if (al_is_null(ds)) {
    return true;
  } else if (al_has(uc, xa_air_v_dst_name(al_head(ds)))) {
    return nullptr;
  } else {
    return xa_be_leaf_ub_dd_all_zero_p(al_tail(ds), uc);
  }
}

/// R10 to a fixpoint over every dead pure instruction: index lookups (`defm`/`uc`/`useb`) are O(1), while
/// `xa-be-leaf-rw-del-def` / `xa-be-leaf-rw-rm-inst` scans and rebuilds the block's instruction-list prefix
/// (O(I) per deletion, so up to O(I^2) for I dead defs in one block).
[[nodiscard]] AlVal xa_be_leaf_ub_dce(auto s, auto rnd, auto fuel) {
  const auto ds = al_if((al_nth(int64_t{3}, s) <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_leaf_ub_dead_dsts(al_nth(int64_t{0}, s)); });
  const auto s1 = [&]() -> AlVal {
    if (al_is_null(ds)) {
      return al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s));
    } else {
      return xa_be_leaf_ub_try_each(
        al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s)),
        rnd,
        al_sym("r10"),
        ds
      );
    }
  }();
  if ((!(al_truthy(al_nth(int64_t{2}, s1)))) ||
    (fuel <= int64_t{0}) ||
    (al_nth(int64_t{3}, s1) <= int64_t{0})) {
    return al_list(
      al_nth(int64_t{0}, s1),
      al_nth(int64_t{1}, s1),
      al_or(al_nth(int64_t{2}, s), [&]() -> AlVal { return al_nth(int64_t{2}, s1); }),
      al_nth(int64_t{3}, s1)
    );
  } else {
    return xa_be_leaf_ub_dce(
      al_list(al_nth(int64_t{0}, s1), al_nth(int64_t{1}, s1), true, al_nth(int64_t{3}, s1)),
      rnd,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
/// and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
[[nodiscard]] AlVal xa_be_leaf_ub_phase0(auto s) {
  const auto ref = al_nth(int64_t{0}, s);
  const auto s1 = xa_be_leaf_ub_try_each(
    s,
    int64_t{0},
    al_sym("r0"),
    xa_be_leaf_ub_shared_cold(ref, al_get(ref, "order"))
  );
  const auto s2 = xa_be_leaf_ub_carriers(s1, al_get(al_nth(int64_t{0}, s1), "params"));
  const auto s2b = [&]() -> AlVal {
    if (al_is_pair(xa_be_leaf_rw_pending_bool(
      al_nth(int64_t{0}, s2),
      al_get(al_nth(int64_t{0}, s2), "params")
    ))) {
      return xa_be_leaf_ub_try(s2, al_list(int64_t{0}, al_sym("r11bj")));
    } else {
      return s2;
    }
  }();
  const auto s3 = [&]() -> AlVal {
    if (al_is_pair(xa_be_leaf_rw_pending_f64(
      al_nth(int64_t{0}, s2b),
      al_get(al_nth(int64_t{0}, s2b), "params")
    ))) {
      return xa_be_leaf_ub_try(s2b, al_list(int64_t{0}, al_sym("r11f")));
    } else {
      return s2b;
    }
  }();
  const auto s4 = xa_be_leaf_ub_try_each(
    s3,
    int64_t{0},
    al_sym("r2"),
    xa_be_leaf_ub_blks_by_top(
      al_nth(int64_t{0}, s3),
      al_get(al_nth(int64_t{0}, s3), "order"),
      "br"
    )
  );
  const auto s4z = xa_be_leaf_ub_try_each(
    s4,
    int64_t{0},
    al_sym("r2z"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s4),
      al_get(al_nth(int64_t{0}, s4), "order"),
      sexp("l.zext"),
      "i64",
      nullptr
    )
  );
  if (al_truthy(xa_be_leaf_ub_has_f64_box_p(al_nth(int64_t{0}, s4z)))) {
    return xa_be_leaf_ub_try(s4z, al_list(int64_t{0}, al_sym("r5f")));
  } else {
    return s4z;
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_carriers(auto s, auto ps) {
  if (al_is_null(ps) || (al_nth(int64_t{3}, s) <= int64_t{0})) {
    return s;
  } else {
    const auto pn = al_head(al_head(ps));
    const auto tg = al_get(al_get(al_nth(int64_t{0}, s), "tags"), pn);
    return xa_be_leaf_ub_carriers(
      [&]() -> AlVal {
        if (al_equal(tg, "val-bool-pending")) {
          return xa_be_leaf_ub_try(s, al_list(int64_t{0}, al_sym("r11b"), pn));
        } else if (al_equal(tg, "tagged-60-unsigned") || al_equal(tg, "tagged-61-signed")) {
          return xa_be_leaf_ub_try(s, al_list(int64_t{0}, al_sym("r11u"), pn));
        } else {
          return s;
        }
      }(),
      al_tail(ps)
    );
  }
}

/// Warm the cached analysis of search state s once (so failed `try` steps never discard `an` and re-run `iv-analyze`).
[[nodiscard]] AlVal xa_be_leaf_ub_warm(auto s) {
  return al_list(
    al_head(xa_be_leaf_rw_an(al_nth(int64_t{0}, s))),
    al_nth(int64_t{1}, s),
    al_nth(int64_t{2}, s),
    al_nth(int64_t{3}, s)
  );
}

/// Precompute once per round the set of `br` blocks `tn` that are the SOLE surviving W2 nonzero witness for some
/// reachable integer division in `ref` AND whose failing edge targets a cold block eligible for R8 bailout: R1 skips
/// folding `tn` in the search so the 1-cycle zero-test survives for R9 and both MIR verifiers. Cost separates into
/// `iv-analyze`, W2 index construction (`single-entry-p`/`refs-to` scans `order` on multi-pred joins), and per-division
/// classification (`alias-src`, `idom` walks in `xa-be-leaf-iv-dom-p`, and cold-arm body checks).
[[nodiscard]] AlVal xa_be_leaf_ub_keep_w2_map(auto ref) {
  if (!al_truthy(xa_be_leaf_rw_has_div_p(ref))) {
    return AlMap{};
  } else {
    const auto ra = xa_be_leaf_rw_an(ref);
    const auto ref1 = al_head(ra);
    const auto an = al_tail(ra);
    if (al_eq(an, al_sym("fail"))) {
      return AlMap{};
    } else {
      return xa_be_leaf_ub_kw2_blks(
        ref1,
        an,
        xa_be_leaf_rw_w2_index(ref1, an),
        al_get(ref1, "order"),
        AlMap{}
      );
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_kw2_blks(auto ref, auto an, auto wm, auto ns, auto km) {
  if (al_is_null(ns)) {
    return km;
  } else {
    return xa_be_leaf_ub_kw2_blks(
      ref,
      an,
      wm,
      al_tail(ns),
      xa_be_leaf_ub_kw2_is(
        ref,
        an,
        wm,
        al_head(ns),
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
        km
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_kw2_is(auto ref, auto an, auto wm, auto dbn, auto is, auto km) {
  if (al_is_null(is)) {
    return km;
  } else {
    const auto i = al_head(is);
    const auto op = xa_be_leaf_rw_op(i);
    const auto dv = [&]() -> AlVal {
      if (al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"))) &&
        al_equal(xa_be_leaf_rw_dty(i), "i64")) {
        return xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, int64_t{1}));
      } else {
        return nullptr;
      }
    }();
    const auto dv0 = al_if(al_truthy(dv), [&]() { return xa_be_leaf_rw_alias_src(ref, dv, int64_t{8}); }, [&]() { return nullptr; });
    const auto sole = al_if(al_truthy(dv0), [&]() { return xa_be_leaf_rw_w2_sole_wm(ref, an, wm, dbn, dv0); }, [&]() { return nullptr; });
    const auto km1 = [&]() -> AlVal {
      if (al_truthy(sole) &&
        (!(al_has(km, sole))) &&
        al_truthy(xa_be_leaf_ub_kw2_arm_ok_p(ref, sole))) {
        return al_put(km, sole, true);
      } else {
        return km;
      }
    }();
    return xa_be_leaf_ub_kw2_is(ref, an, wm, dbn, al_tail(is), km1);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_kw2_arm_ok_p(auto ref, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  const auto ta = al_if((al_truthy(b) && al_equal(xa_be_leaf_rw_top(b), "br")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
  const auto ci = al_if(al_truthy(ta), [&]() { return xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(al_head(ta))); }, [&]() { return nullptr; });
  const auto cm = xa_be_leaf_rw_w2_cmp(ci);
  const auto fsl = [&]() -> AlVal {
    if (al_truthy(cm)) {
      if (al_tail(cm) == int64_t{1}) {
        return int64_t{2};
      } else {
        return int64_t{1};
      }
    } else {
      return nullptr;
    }
  }();
  const auto fb = al_if(al_truthy(fsl), [&]() { return xa_be_leaf_rw_blk(ref, al_nth(int64_t{1}, al_nth(fsl, ta))); }, [&]() { return nullptr; });
  return al_and(
    fb,
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_rw_cold_p(fb),
        [&]() -> AlVal {
          return al_or(
            xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(fb)),
            [&]() -> AlVal {
              return xa_be_leaf_rw_r8_body_ok_p(ref, fb);
            }
          );
        }
      );
    }
  );
}

/// Non-entry blocks with non-empty params and pred-count == 1 (R10s single-predecessor param elimination candidates).
[[nodiscard]] AlVal xa_be_leaf_ub_sp_blks(auto ref) {
  return xa_be_leaf_ub_sp_loop(
    ref,
    al_tail(al_get(ref, "order")),
    xa_be_leaf_rw_pred_counts(ref),
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_sp_loop(auto ref, auto ns, auto pc, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto hit = (al_is_pair(xa_be_leaf_rb_params(b)) && al_has(pc, bn) && (al_get(pc, bn) == int64_t{1}));
    return xa_be_leaf_ub_sp_loop(
      ref,
      al_tail(ns),
      pc,
      al_if(al_truthy(hit), [&]() { return al_cons(bn, acc); }, [&]() { return acc; })
    );
  }
}

/// One Step 3e round r: fold proven-constant branches (prune), fold constant-BigInt comparisons (R1b), collapse wide
/// reads and wide writes, return boxes and fixnum-range u64/i64 boxes, booleans (single select and closed networks),
/// fresh f64 boxes, fresh non-escaping pair/struct SRA (R5s), single-pred param elim (R10s), delete dead code, then
/// rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
[[nodiscard]] AlVal xa_be_leaf_ub_round(auto s, auto r) {
  const auto s0 = xa_be_leaf_ub_warm(
    al_list(
      xa_be_leaf_rw_dirty(al_put(al_nth(int64_t{0}, s), "round", r)),
      al_nth(int64_t{1}, s),
      nullptr,
      al_nth(int64_t{3}, s)
    )
  );
  const auto km = xa_be_leaf_ub_keep_w2_map(al_nth(int64_t{0}, s0));
  const auto s1 = xa_be_leaf_ub_try_each(
    s0,
    r,
    al_sym("r1"),
    xa_be_leaf_rw_unseen(
      xa_be_leaf_ub_blks_by_top(
        al_nth(int64_t{0}, s0),
        al_get(al_nth(int64_t{0}, s0), "order"),
        "br"
      ),
      km,
      nullptr
    )
  );
  const auto has_sa = ((al_len(al_get(al_nth(int64_t{0}, s1), "bigs")) > int64_t{0}) ||
    al_is_pair(xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s1),
      al_get(al_nth(int64_t{0}, s1), "order"),
      sexp("l.alloc"),
      "ptr",
      nullptr
    )));
  const auto s1s = [&]() -> AlVal {
    if (al_truthy(has_sa)) {
      return xa_be_leaf_ub_try_each(
        s1,
        r,
        al_sym("r10s"),
        xa_be_leaf_ub_sp_blks(al_nth(int64_t{0}, s1))
      );
    } else {
      return s1;
    }
  }();
  const auto s1a = xa_be_leaf_ub_try_each(
    s1s,
    r,
    al_sym("r5s"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s1s),
      al_get(al_nth(int64_t{0}, s1s), "order"),
      sexp("l.alloc"),
      "ptr",
      nullptr
    )
  );
  const auto s1u = al_if((al_len(al_get(al_nth(int64_t{0}, s1a), "bigs")) > int64_t{0}), [&]() { return xa_be_leaf_ub_try(s1a, al_list(r, al_sym("r5u64a"))); }, [&]() { return s1a; });
  const auto s1b = [&]() -> AlVal {
    if (al_len(al_get(al_nth(int64_t{0}, s1u), "bigs")) > int64_t{0}) {
      return xa_be_leaf_ub_try_each(
        s1u,
        r,
        al_sym("r1b"),
        xa_be_leaf_ub_blks_by_top(
          al_nth(int64_t{0}, s1u),
          al_get(al_nth(int64_t{0}, s1u), "order"),
          "br"
        )
      );
    } else {
      return s1u;
    }
  }();
  const auto s1bt = [&]() -> AlVal {
    if ((!(al_truthy(al_nth(int64_t{2}, s1u)))) &&
      (al_len(al_get(al_nth(int64_t{0}, s1b), "bigs")) > int64_t{0})) {
      return xa_be_leaf_ub_try_each(
        s1b,
        r,
        al_sym("r1bt"),
        xa_be_leaf_ub_blks_by_top(
          al_nth(int64_t{0}, s1b),
          al_get(al_nth(int64_t{0}, s1b), "order"),
          "br"
        )
      );
    } else {
      return s1b;
    }
  }();
  const auto s2 = xa_be_leaf_ub_try_each(
    s1bt,
    r,
    al_sym("r3"),
    xa_be_leaf_ub_r3_cands(al_nth(int64_t{0}, s1bt))
  );
  const auto s2w = xa_be_leaf_ub_try_each(
    s2,
    r,
    al_sym("r3w"),
    xa_be_leaf_ub_r3w_cands(al_nth(int64_t{0}, s2))
  );
  const auto s3 = [&]() -> AlVal {
    if (al_equal(al_get(al_nth(int64_t{0}, s2w), "cret"), "u64")) {
      return xa_be_leaf_ub_try_each(
        s2w,
        r,
        al_sym("r5"),
        xa_be_leaf_ub_blks_by_top(
          al_nth(int64_t{0}, s2w),
          al_get(al_nth(int64_t{0}, s2w), "order"),
          "ret"
        )
      );
    } else {
      return s2w;
    }
  }();
  const auto s3u = xa_be_leaf_ub_try_each(
    s3,
    r,
    al_sym("r5u"),
    xa_be_leaf_ub_r5u_cands(
      al_nth(int64_t{0}, s3),
      al_get(al_nth(int64_t{0}, s3), "order"),
      nullptr
    )
  );
  const auto s3u64 = [&]() -> AlVal {
    if (al_is_pair(xa_be_leaf_ub_r5u_cands(
      al_nth(int64_t{0}, s3u),
      al_get(al_nth(int64_t{0}, s3u), "order"),
      nullptr
    ))) {
      return xa_be_leaf_ub_try(s3u, al_list(r, al_sym("r5u64")));
    } else {
      return s3u;
    }
  }();
  const auto s4 = xa_be_leaf_ub_try_each(
    s3u64,
    r,
    al_sym("r7"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s3u64),
      al_get(al_nth(int64_t{0}, s3u64), "order"),
      sexp("l.select"),
      "val",
      nullptr
    )
  );
  const auto s4b = al_if(al_truthy(xa_be_leaf_ub_has_bool_seed_p(al_nth(int64_t{0}, s4))), [&]() { return xa_be_leaf_ub_try(s4, al_list(r, al_sym("r7b"))); }, [&]() { return s4; });
  const auto s5 = al_if(al_truthy(xa_be_leaf_ub_has_f64_box_p(al_nth(int64_t{0}, s4b))), [&]() { return xa_be_leaf_ub_try(s4b, al_list(r, al_sym("r5f"))); }, [&]() { return s4b; });
  const auto s6 = xa_be_leaf_ub_dce(s5, r, int64_t{128});
  const auto s7 = xa_be_leaf_ub_try_dps(
    s6,
    r,
    xa_be_leaf_ub_dead_params(
      al_nth(int64_t{0}, s6),
      al_tail(al_get(al_nth(int64_t{0}, s6), "order")),
      nullptr
    )
  );
  const auto s8 = al_if((al_truthy(has_sa) && al_truthy(al_nth(int64_t{2}, s7))), [&]() { return s7; }, [&]() { return xa_be_leaf_ub_bail_step(s7, r); });
  return s8;
}

/// Candidate jump blocks whose target has incoming pred-count == 1 (bottom-up over block order).
[[nodiscard]] AlVal xa_be_leaf_ub_merge_cands(auto ref) {
  return xa_be_leaf_ub_mc_loop(
    ref,
    al_get(ref, "order"),
    xa_be_leaf_rw_pred_counts(ref),
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_mc_loop(auto ref, auto ns, auto pc, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto ta = al_if(((!al_truthy(xa_be_leaf_rw_cold_p(b))) && al_equal(xa_be_leaf_rw_top(b), "jump")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto tgt = [&]() -> AlVal {
      if (al_is_pair(ta) &&
        al_is_pair(al_head(ta)) &&
        al_eq(al_head(al_head(ta)), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, al_head(ta));
      } else {
        return nullptr;
      }
    }();
    const auto hit = al_and(
      tgt,
      [&]() -> AlVal {
        return ((!(al_equal(tgt, bn))) &&
          (!(al_equal(tgt, al_head(al_get(ref, "order"))))) &&
          al_has(pc, tgt) &&
          (al_get(pc, tgt) == int64_t{1}));
      }
    );
    return xa_be_leaf_ub_mc_loop(
      ref,
      al_tail(ns),
      pc,
      al_if(al_truthy(hit), [&]() { return al_cons(bn, acc); }, [&]() { return acc; })
    );
  }
}

/// Collapse single-predecessor straight-line jump chains to a fixpoint (only runs when block count > 96).
[[nodiscard]] AlVal xa_be_leaf_ub_merge(auto s, auto rnd, auto fuel) {
  const auto cs = al_if((al_nth(int64_t{3}, s) <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_be_leaf_ub_merge_cands(al_nth(int64_t{0}, s)); });
  const auto s1 = [&]() -> AlVal {
    if (al_is_null(cs)) {
      return al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s));
    } else {
      return xa_be_leaf_ub_try_each(
        al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s)),
        rnd,
        al_sym("r10m"),
        cs
      );
    }
  }();
  if ((!(al_truthy(al_nth(int64_t{2}, s1)))) ||
    (fuel <= int64_t{1}) ||
    (al_nth(int64_t{3}, s1) <= int64_t{0})) {
    return al_list(
      al_nth(int64_t{0}, s1),
      al_nth(int64_t{1}, s1),
      al_or(al_nth(int64_t{2}, s), [&]() -> AlVal { return al_nth(int64_t{2}, s1); }),
      al_nth(int64_t{3}, s1)
    );
  } else {
    return xa_be_leaf_ub_merge(
      al_list(al_nth(int64_t{0}, s1), al_nth(int64_t{1}, s1), true, al_nth(int64_t{3}, s1)),
      rnd,
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

/// Count `(trap "leaf_bail")` blocks in ref (used for the >= 96 batch-end cutoff heuristic).
[[nodiscard]] AlVal xa_be_leaf_ub_count_bails(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else if (al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return xa_be_leaf_ub_count_bails(ref, al_tail(ns), al_fx_add(acc, int64_t{1}));
  } else {
    return xa_be_leaf_ub_count_bails(ref, al_tail(ns), acc);
  }
}

/// O(N) estimate of post-R10m block count: total blocks minus non-cold non-entry non-trap single-pred jump targets.
[[nodiscard]] AlVal xa_be_leaf_ub_irred_count(auto ref) {
  const auto ns = al_get(ref, "order");
  return xa_be_leaf_ub_ic_loop(
    ref,
    ns,
    al_head(ns),
    xa_be_leaf_rw_pred_counts(ref),
    xa_list_len(ns)
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_ic_loop(auto ref, auto ns, auto entry, auto pc, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto ta = al_if(((!al_truthy(xa_be_leaf_rw_cold_p(b))) && al_equal(xa_be_leaf_rw_top(b), "jump")), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto tgt = [&]() -> AlVal {
      if (al_is_pair(ta) &&
        al_is_pair(al_head(ta)) &&
        al_eq(al_head(al_head(ta)), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, al_head(ta));
      } else {
        return nullptr;
      }
    }();
    const auto tb = [&]() -> AlVal {
      if (al_truthy(tgt) &&
        (!(al_equal(tgt, bn))) &&
        (!(al_equal(tgt, entry))) &&
        al_has(pc, tgt) &&
        (al_get(pc, tgt) == int64_t{1})) {
        return xa_be_leaf_rw_blk(ref, tgt);
      } else {
        return nullptr;
      }
    }();
    const auto m_ok = al_and(
      tb,
      [&]() -> AlVal {
        return ((!al_truthy(xa_be_leaf_rw_cold_p(tb))) && (!(al_equal(xa_be_leaf_rw_top(tb), "trap"))));
      }
    );
    return xa_be_leaf_ub_ic_loop(
      ref,
      al_tail(ns),
      entry,
      pc,
      al_if(al_truthy(m_ok), [&]() { return al_fx_sub(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Iterate Step 3e rounds until fixpoint, round cap `cap`, applier-attempt budget exhaustion, >= 96 `leaf_bail`
/// batch-end cutoff heuristic (not a proof of permanence since later CFG pruning can remove a bailout), or
/// non-convergence (`r >= 3`, post-merge estimate > `max-blks`, and < 25% reduction of excess above `max-blks`).
/// Collapses straight-line jump chains via R10m after round 1 when block count > 96. The `1024 + 12 * (blks + insts)`
/// cap bounds applier attempts, not total work per attempt (R1 and R8 still prune via a CFG walk per successful step).
[[nodiscard]] AlVal xa_be_leaf_ub_rounds(auto s, auto r, auto cap, auto prev_ir) {
  const auto s1 = xa_be_leaf_ub_round(s, r);
  const auto s2 = [&]() -> AlVal {
    if ((r <= int64_t{8}) &&
      al_truthy(al_nth(int64_t{2}, s1)) &&
      (al_nth(int64_t{3}, s1) > int64_t{0}) &&
      (xa_list_len(al_get(al_nth(int64_t{0}, s1), "order")) > int64_t{96})) {
      return xa_be_leaf_ub_merge(s1, r, int64_t{16});
    } else {
      return s1;
    }
  }();
  const auto ref2 = al_nth(int64_t{0}, s2);
  const auto cur_ir = xa_be_leaf_ub_irred_count(ref2);
  const auto maxb = xa_be_leaf_ub_max_blks();
  const auto over_bail = (xa_be_leaf_ub_count_bails(ref2, al_get(ref2, "order"), int64_t{0}) >= int64_t{96});
  const auto stalled = ((r >= int64_t{3}) &&
    (cur_ir > maxb) &&
    (al_fx_mul(int64_t{4}, al_fx_sub(prev_ir, cur_ir)) < al_fx_sub(prev_ir, maxb)));
  if (al_truthy(over_bail) || al_truthy(stalled)) {
    return al_cons(al_list(ref2, al_nth(int64_t{1}, s2), al_nth(int64_t{2}, s2), int64_t{0}), r);
  } else if ((!(al_truthy(al_nth(int64_t{2}, s2)))) ||
    (r >= cap) ||
    (al_nth(int64_t{3}, s2) <= int64_t{0})) {
    return al_cons(s2, r);
  } else {
    return xa_be_leaf_ub_rounds(s2, al_fx_add(r, int64_t{1}), cap, cur_ir);
  }
}

/// Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type, the
/// untagging passes (R11p, R12, R13), guarded W2 injection (`R9g`) for un-witnessed divisions at `touched == false`,
/// `u32` stripping / witnessed `nz`, and dead-code removal.
[[nodiscard]] AlVal xa_be_leaf_ub_finish(auto s, auto f, auto used_nc) {
  const auto sm = [&]() -> AlVal {
    if ((al_nth(int64_t{3}, s) > int64_t{0}) &&
      (xa_list_len(al_get(al_nth(int64_t{0}, s), "order")) > xa_be_leaf_ub_max_blks())) {
      return xa_be_leaf_ub_merge(s, f, int64_t{16});
    } else {
      return s;
    }
  }();
  const auto s0 = xa_be_leaf_ub_warm(
    al_list(
      xa_be_leaf_rw_dirty(al_put(al_nth(int64_t{0}, sm), "round", f)),
      al_nth(int64_t{1}, sm),
      nullptr,
      al_nth(int64_t{3}, sm)
    )
  );
  const auto s0r = al_list(
    xa_be_leaf_rw_r6_seed(al_nth(int64_t{0}, s0)),
    al_nth(int64_t{1}, s0),
    al_nth(int64_t{2}, s0),
    al_nth(int64_t{3}, s0)
  );
  const auto s1 = xa_be_leaf_ub_try_each_capped(
    s0r,
    f,
    al_sym("r6"),
    xa_be_leaf_ub_blks_by_top(
      al_nth(int64_t{0}, s0r),
      al_get(al_nth(int64_t{0}, s0r), "order"),
      "ret"
    )
  );
  const auto s2 = xa_be_leaf_ub_try(s1, al_list(f, al_sym("r6final")));
  if (al_truthy(al_get(al_nth(int64_t{0}, s2), "no-untag"))) {
    return xa_be_leaf_ub_finish_tail(s2, f);
  } else if (al_truthy(al_get(al_nth(int64_t{0}, s2), "no-loopraw"))) {
    return xa_be_leaf_ub_finish_pick(s2, xa_be_leaf_ub_untag(s2, f, nullptr), f, used_nc);
  } else {
    return xa_be_leaf_ub_finish_loopraw(s2, f, used_nc);
  }
}

/// Final-round completion with the two untagging variants: the base variant (R11p, R12, R13) completed through
/// `xa-be-leaf-ub-finish-pick`, and the loop-raw variant (R11p, R14 raw loop carriers, R12g generalized distribution,
/// R13), carried past R14 only when R14 applied and completed only when its live cost could still win. The loop-raw
/// completion is kept only when it passes every completion check with no more bailout blocks and a loop-weighted
/// instruction cost (`xa-be-leaf-ub-cost`) lower by at least one loop instruction (16); otherwise the base result
/// stands, so code the new rules cannot clearly improve is unchanged. A kept loop-raw state carries the base state rb as
/// a fifth element, the base-variant result the drivers compare it against at machine level.
[[nodiscard]] AlVal xa_be_leaf_ub_finish_loopraw(auto s2, auto f, auto used_nc) {
  const auto s1p = xa_be_leaf_ub_untag_r11p(s2, f);
  if (al_truthy(xa_be_leaf_ub_untag_idle_p(s2, s1p))) {
    return xa_be_leaf_ub_finish_tail(s2, f);
  } else {
    return xa_be_leaf_ub_finish_variants(s2, s1p, f, used_nc);
  }
}

/// True when no untagging pass can fire on s2 (R11p applied nothing in s1p, and there are no R12, R13 or R14
/// candidates), so both variants would complete exactly as the tail on s2 (a search-side shortcut; the replay replays
/// the recorded steps).
[[nodiscard]] AlVal xa_be_leaf_ub_untag_idle_p(auto s2, auto s1p) {
  const auto ref = al_nth(int64_t{0}, s1p);
  return (al_eq(al_nth(int64_t{1}, s1p), al_nth(int64_t{1}, s2)) &&
    al_is_null(xa_be_leaf_ub_r12_cands(ref, al_get(ref, "order"), nullptr, nullptr)) &&
    al_is_null(xa_be_leaf_ub_iv8_cands(ref, al_tail(al_get(ref, "order")), nullptr)) &&
    ((!al_truthy(xa_be_leaf_ub_back_edge_p(ref))) ||
      al_is_null(xa_be_leaf_ub_r14_cands(ref, al_tail(al_get(ref, "order")), nullptr))));
}

/// True when some block reference targets a block at or before its source in block order (every CFG cycle has one).
[[nodiscard]] AlVal xa_be_leaf_ub_back_edge_p(auto ref) {
  return xa_be_leaf_ub_back_edge_ns(
    ref,
    al_get(ref, "order"),
    xa_be_leaf_ub_pos_map(al_get(ref, "order"), int64_t{0}, AlMap{})
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_pos_map(auto ns, auto k, auto m) {
  if (al_is_null(ns)) {
    return m;
  } else {
    return xa_be_leaf_ub_pos_map(al_tail(ns), al_fx_add(k, int64_t{1}), al_put(m, al_head(ns), k));
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_back_edge_ns(auto ref, auto ns, auto pos) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_back_rs(
    xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(ns)))),
    al_get(pos, al_head(ns)),
    pos
  ))) {
    return true;
  } else {
    return xa_be_leaf_ub_back_edge_ns(ref, al_tail(ns), pos);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_back_rs(auto rs, auto k, auto pos) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_has(pos, al_nth(int64_t{1}, al_head(rs))) &&
    (al_get(pos, al_nth(int64_t{1}, al_head(rs))) <= k)) {
    return true;
  } else {
    return xa_be_leaf_ub_back_rs(al_tail(rs), k, pos);
  }
}

/// Both untagging variants after the shared R11p state s1p (see `xa-be-leaf-ub-finish-loopraw`).
[[nodiscard]] AlVal xa_be_leaf_ub_finish_variants(auto s2, auto s1p, auto f, auto used_nc) {
  const auto rb = xa_be_leaf_ub_finish_pick(s2, xa_be_leaf_ub_untag_rest(s1p, s2, f, nullptr), f, used_nc);
  const auto sa = xa_be_leaf_ub_untag_rest(s1p, s2, f, true);
  if ((!(al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(int64_t{1}, sa), al_sym("r14"))))) ||
    (al_fx_add(xa_be_leaf_ub_live_cost(al_nth(int64_t{0}, sa)), int64_t{16}) > xa_be_leaf_ub_cost(al_nth(int64_t{0}, rb)))) {
    return rb;
  } else {
    const auto ra = xa_be_leaf_ub_finish_tail(sa, f);
    if (al_truthy(xa_be_leaf_ub_finish_ok_p(ra, used_nc)) &&
      (xa_be_leaf_ub_count_bails(
        al_nth(int64_t{0}, ra),
        al_get(al_nth(int64_t{0}, ra), "order"),
        int64_t{0}
      ) <= xa_be_leaf_ub_count_bails(
        al_nth(int64_t{0}, rb),
        al_get(al_nth(int64_t{0}, rb), "order"),
        int64_t{0}
      )) &&
      (al_fx_add(xa_be_leaf_ub_cost(al_nth(int64_t{0}, ra)), int64_t{16}) <= xa_be_leaf_ub_cost(al_nth(int64_t{0}, rb)))) {
      return al_list(
        al_nth(int64_t{0}, ra),
        al_nth(int64_t{1}, ra),
        al_nth(int64_t{2}, ra),
        al_nth(int64_t{3}, ra),
        rb
      );
    } else {
      return rb;
    }
  }
}

/// Loop-weighted static instruction cost of ref: every code-emitting instruction counts 1, or 16 inside a block on a
/// CFG cycle (the dynamic count a loop-carried rewrite saves dominates the entry and exit code it adds).
[[nodiscard]] AlVal xa_be_leaf_ub_cost(auto ref) {
  return xa_be_leaf_ub_cost_ns(ref, al_get(ref, "order"), int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_ub_cost_ns(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    const auto k = xa_be_leaf_ub_real_insts(
      xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
      int64_t{0}
    );
    return xa_be_leaf_ub_cost_ns(
      ref,
      al_tail(ns),
      al_fx_add(acc, al_if(al_truthy(xa_be_leaf_ub_cyclic_p(ref, al_head(ns))), [&]() { return al_fx_mul(int64_t{16}, k); }, [&]() { return k; }))
    );
  }
}

/// Loop-weighted cost of the instructions of ref whose results are read (or that have no result), an estimate of the
/// cost after dead-code removal used to skip completing a loop-raw variant that cannot win.
[[nodiscard]] AlVal xa_be_leaf_ub_live_cost(auto ref) {
  return xa_be_leaf_ub_live_cost_ns(ref, al_get(ref, "order"), int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_ub_live_cost_ns(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    const auto k = xa_be_leaf_ub_live_insts(
      ref,
      xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
      int64_t{0}
    );
    return xa_be_leaf_ub_live_cost_ns(
      ref,
      al_tail(ns),
      al_fx_add(acc, al_if(al_truthy(xa_be_leaf_ub_cyclic_p(ref, al_head(ns))), [&]() { return al_fx_mul(int64_t{16}, k); }, [&]() { return k; }))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_live_insts(auto ref, auto is, auto n) {
  if (al_is_null(is)) {
    return n;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
      xa_be_leaf_rw_op(al_head(is)),
      sexp("l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const")
    )) ||
    (al_truthy(xa_be_leaf_rw_d0(al_head(is))) &&
      al_truthy(xa_be_leaf_rw_pure_p(al_head(is))) &&
      (xa_be_leaf_rw_nuses(ref, xa_be_leaf_rw_d0(al_head(is))) == int64_t{0}))) {
    return xa_be_leaf_ub_live_insts(ref, al_tail(is), n);
  } else {
    return xa_be_leaf_ub_live_insts(ref, al_tail(is), al_fx_add(n, int64_t{1}));
  }
}

/// Number of instructions of is that emit machine code (`l.val.bits`, `l.fix.word`, `l.i64.to.ptr` and `h.const` are
/// representation views or folded immediates and cost nothing).
[[nodiscard]] AlVal xa_be_leaf_ub_real_insts(auto is, auto n) {
  if (al_is_null(is)) {
    return n;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    xa_be_leaf_rw_op(al_head(is)),
    sexp("l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const")
  ))) {
    return xa_be_leaf_ub_real_insts(al_tail(is), n);
  } else {
    return xa_be_leaf_ub_real_insts(al_tail(is), al_fx_add(n, int64_t{1}));
  }
}

/// True when block bn reaches itself through CFG successors (a visited-set walk).
[[nodiscard]] AlVal xa_be_leaf_ub_cyclic_p(auto ref, auto bn) {
  return xa_be_leaf_ub_reach_p(ref, bn, xa_be_leaf_ub_succs(ref, bn), AlMap{});
}

[[nodiscard]] AlVal xa_be_leaf_ub_reach_p(auto ref, auto target, auto work, auto seen) {
  if (al_is_null(work)) {
    return nullptr;
  } else if (al_equal(al_head(work), target)) {
    return true;
  } else if (al_has(seen, al_head(work))) {
    return xa_be_leaf_ub_reach_p(ref, target, al_tail(work), seen);
  } else {
    return xa_be_leaf_ub_reach_p(
      ref,
      target,
      xa_append_fast(xa_be_leaf_ub_succs(ref, al_head(work)), al_tail(work)),
      al_put(seen, al_head(work), true)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_succs(auto ref, auto bn) {
  return xa_be_leaf_ub_succ_names(
    xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn))),
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_succ_names(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_be_leaf_ub_succ_names(al_tail(rs), al_cons(al_nth(int64_t{1}, al_head(rs)), acc));
  }
}

/// Completion of the final round from the pre-untag state s2 and its untagged successor s2u: the tail on s2u when no
/// untagging step applied or its result passes every completion check, else the tail on s2 (the result without
/// untagging, so untagging never turns a qualifying clone into a decline). When the untagged result is Tier 2 through
/// an R9g bailout, the result without untagging wins if it has no bailout at all (a strictly better tier).
[[nodiscard]] AlVal xa_be_leaf_ub_finish_pick(auto s2, auto s2u, auto f, auto used_nc) {
  const auto r = xa_be_leaf_ub_finish_tail(s2u, f);
  if (al_eq(al_nth(int64_t{1}, s2u), al_nth(int64_t{1}, s2))) {
    return r;
  } else if (!(al_truthy(xa_be_leaf_ub_finish_ok_p(r, used_nc)))) {
    return xa_be_leaf_ub_finish_tail(s2, f);
  } else if (al_truthy(xa_be_leaf_ub_r9g_bail_p(r))) {
    return xa_be_leaf_ub_finish_better(s2, r, f, used_nc);
  } else {
    return r;
  }
}

/// True when finished state r holds a `(trap "leaf_bail")` block and its script an R9g step (untagging may have cost a
/// division witness, so the clone without untagging can be Tier 1 where r is Tier 2).
[[nodiscard]] AlVal xa_be_leaf_ub_r9g_bail_p(auto r) {
  return al_and(
    xa_be_leaf_ub_rule_in_p(al_nth(int64_t{1}, r), al_sym("r9g")),
    [&]() -> AlVal {
      return (xa_be_leaf_ub_count_bails(
        al_nth(int64_t{0}, r),
        al_get(al_nth(int64_t{0}, r), "order"),
        int64_t{0}
      ) > int64_t{0});
    }
  );
}

/// The completion without untagging when it passes every check with no bailout block (a strictly better tier than the
/// untagged r), else r.
[[nodiscard]] AlVal xa_be_leaf_ub_finish_better(auto s2, auto r, auto f, auto used_nc) {
  const auto r0 = xa_be_leaf_ub_finish_tail(s2, f);
  if (al_truthy(xa_be_leaf_ub_finish_ok_p(r0, used_nc)) &&
    (xa_be_leaf_ub_count_bails(
      al_nth(int64_t{0}, r0),
      al_get(al_nth(int64_t{0}, r0), "order"),
      int64_t{0}
    ) == int64_t{0})) {
    return r0;
  } else {
    return r;
  }
}

/// Final-round tail after the untagging passes: guarded W2 injection (`R9g`) and witnessed `nz` / `u32` stripping
/// (`R9`) on the final untagged IR, then dead-code and dead-parameter removal.
[[nodiscard]] AlVal xa_be_leaf_ub_finish_tail(auto s2, auto f) {
  const auto s2g = xa_be_leaf_ub_try_each(
    xa_be_leaf_ub_warm(s2),
    f,
    al_sym("r9g"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s2),
      al_get(al_nth(int64_t{0}, s2), "order"),
      sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"),
      nullptr,
      nullptr
    )
  );
  const auto s2w = xa_be_leaf_ub_warm(s2g);
  const auto s3 = xa_be_leaf_ub_try_each(
    s2w,
    f,
    al_sym("r9"),
    xa_be_leaf_ub_insts_where(
      al_nth(int64_t{0}, s2w),
      al_get(al_nth(int64_t{0}, s2w), "order"),
      sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"),
      nullptr,
      nullptr
    )
  );
  const auto s4 = xa_be_leaf_ub_dce(s3, f, int64_t{128});
  return xa_be_leaf_ub_try_dps(
    s4,
    f,
    xa_be_leaf_ub_dead_params(
      al_nth(int64_t{0}, s4),
      al_tail(al_get(al_nth(int64_t{0}, s4), "order")),
      nullptr
    )
  );
}

/// True when finished search state s passes the completion checks of `xa-be-leaf-ub-search-data` (budget left, block
/// cap, R8nc profitability when used-nc, re-derived final obligations, clone size cap).
[[nodiscard]] AlVal xa_be_leaf_ub_finish_ok_p(auto s, auto used_nc) {
  const auto ref = al_nth(int64_t{0}, s);
  return al_and(
    (al_nth(int64_t{3}, s) > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(al_get(ref, "order")) <= xa_be_leaf_ub_max_blks()),
        [&]() -> AlVal {
          return al_and(
            al_or(
              (!al_truthy(used_nc)),
              [&]() -> AlVal {
                return xa_be_leaf_ub_r8nc_profitable_p(ref);
              }
            ),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_ub_final_ok_p(ref),
                [&]() -> AlVal {
                  return xa_be_leaf_ub_size_ok_p(xa_be_leaf_ub_mk_unpriv(ref));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Untagging passes of the final round f, after R6final and before R9g/R9 so division witnesses are computed on the
/// untagged IR: R11p raw `c-ptr` carriers, R12 shift-pair cancellation to a fixpoint, R13 scaled induction-variable
/// descale. They draw on their own attempt counter (the global budget is restored afterwards), and
/// `xa-be-leaf-ub-finish` falls back to the tail without them when the untagged completion fails any check, so they
/// never turn a qualifying clone into a decline.
[[nodiscard]] AlVal xa_be_leaf_ub_untag(auto s, auto f, auto g) {
  return xa_be_leaf_ub_untag_rest(xa_be_leaf_ub_untag_r11p(s, f), s, f, g);
}

/// The R11p transactions of the untagging passes (shared by both variants of `xa-be-leaf-ub-finish-loopraw`).
[[nodiscard]] AlVal xa_be_leaf_ub_untag_r11p(auto s, auto f) {
  return xa_be_leaf_ub_try_each(
    s,
    f,
    al_sym("r11p"),
    xa_be_leaf_ub_ptr_params(
      al_nth(int64_t{0}, s),
      al_get(al_nth(int64_t{0}, s), "params"),
      nullptr
    )
  );
}

/// The untagging passes after R11p (state s1p) on the pre-untag state s. The loop-raw variant (g) stops right after
/// R14 when R14 applied nothing: its caller then discards it.
[[nodiscard]] AlVal xa_be_leaf_ub_untag_rest(auto s1p, auto s, auto f, auto g) {
  const auto c14 = [&]() -> AlVal {
    if (al_truthy(g) && al_truthy(xa_be_leaf_ub_back_edge_p(al_nth(int64_t{0}, s1p)))) {
      return xa_be_leaf_ub_r14_cands(
        al_nth(int64_t{0}, s1p),
        al_tail(al_get(al_nth(int64_t{0}, s1p), "order")),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto s1 = al_if(al_is_null(c14), [&]() { return s1p; }, [&]() { return xa_be_leaf_ub_try_each(s1p, f, al_sym("r14"), c14); });
  if (al_truthy(g) &&
    (!(al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(int64_t{1}, s1), al_sym("r14")))))) {
    return al_list(
      al_nth(int64_t{0}, s1),
      al_nth(int64_t{1}, s1),
      al_nth(int64_t{2}, s1),
      al_nth(int64_t{3}, s)
    );
  } else {
    const auto s2 = xa_be_leaf_ub_r12_fix(s1, f, (al_truthy(g) ? int64_t{8} : int64_t{4}), g);
    const auto c13 = xa_be_leaf_ub_iv8_cands(
      al_nth(int64_t{0}, s2),
      al_tail(al_get(al_nth(int64_t{0}, s2), "order")),
      nullptr
    );
    const auto s3 = al_if(al_is_null(c13), [&]() { return s2; }, [&]() { return xa_be_leaf_ub_try_each_w(s2, f, al_sym("r13"), c13); });
    return al_list(
      al_nth(int64_t{0}, s3),
      al_nth(int64_t{1}, s3),
      al_nth(int64_t{2}, s3),
      al_nth(int64_t{3}, s)
    );
  }
}

/// `xa-be-leaf-ub-try-each` that warms the cached analysis before every attempt (a no-op unless the previous success
/// dirtied it), so a failed attempt never discards a freshly computed analysis and the next one recomputes it. The
/// analysis is computed on the same program state the validator's replay computes it on (failed attempts change
/// nothing), so search and replay decide identically.
[[nodiscard]] AlVal xa_be_leaf_ub_try_each_w(auto s, auto rnd, auto rule, auto xs) {
  if (al_is_null(xs) || (al_nth(int64_t{3}, s) <= int64_t{0})) {
    return s;
  } else {
    return xa_be_leaf_ub_try_each_w(
      xa_be_leaf_ub_try(xa_be_leaf_ub_warm(s), al_list(rnd, rule, al_head(xs))),
      rnd,
      rule,
      al_tail(xs)
    );
  }
}

/// `val` parameters of non-entry blocks (R14 seeds), block order.
[[nodiscard]] AlVal xa_be_leaf_ub_r14_cands(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_r14_cands(
      ref,
      al_tail(ns),
      xa_be_leaf_ub_r14_ps(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(ns))), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r14_ps(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val")) {
    return xa_be_leaf_ub_r14_ps(al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_ub_r14_ps(al_tail(ps), acc);
  }
}

/// Function parameters still carrying `tagged-56-ptr` (R11p candidates), in parameter order.
[[nodiscard]] AlVal xa_be_leaf_ub_ptr_params(auto ref, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_get(al_get(ref, "tags"), al_head(al_head(ps))), "tagged-56-ptr")) {
    return xa_be_leaf_ub_ptr_params(ref, al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_ub_ptr_params(ref, al_tail(ps), acc);
  }
}

/// `i64` parameters of non-entry blocks read by some `(l.sar p (i 3))` (R13 seeds), block order.
[[nodiscard]] AlVal xa_be_leaf_ub_iv8_cands(auto ref, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_iv8_cands(
      ref,
      al_tail(ns),
      xa_be_leaf_ub_iv8_ps(
        ref,
        xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, al_head(ns))),
        acc
      )
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_iv8_ps(auto ref, auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_equal(al_str(xa_air_v_param_type(al_head(ps))), "i64") &&
    al_truthy(xa_be_leaf_ub_sar3_site_p(
      xa_be_leaf_rw_sites(ref, al_head(al_head(ps))),
      al_head(al_head(ps))
    ))) {
    return xa_be_leaf_ub_iv8_ps(ref, al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_ub_iv8_ps(ref, al_tail(ps), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_sar3_site_p(auto ss, auto n) {
  if (al_is_null(ss)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{1}, al_head(ss)), al_sym("inst")) &&
    al_equal(xa_be_leaf_rw_op(al_nth(int64_t{2}, al_head(ss))), "l.sar") &&
    al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_nth(int64_t{2}, al_head(ss)), int64_t{0}), n)) &&
    al_truthy(xa_be_leaf_rw_imm_p(
      xa_be_leaf_rw_arg(al_nth(int64_t{2}, al_head(ss)), int64_t{1}),
      int64_t{3}
    ))) {
    return true;
  } else {
    return xa_be_leaf_ub_sar3_site_p(al_tail(ss), n);
  }
}

/// True when some operand of os is an `l.sar` or `l.shr` result (an R12 mask-arm candidate).
[[nodiscard]] AlVal xa_be_leaf_ub_r12_shr_read_p(auto ref, auto os) {
  if (al_is_null(os)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto y = xa_be_leaf_rw_vname(al_head(os));
    return al_and(
      y,
      [&]() -> AlVal {
        return al_or(
          xa_be_leaf_rw_dop(ref, y, "l.sar"),
          [&]() -> AlVal {
            return xa_be_leaf_rw_dop(ref, y, "l.shr");
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xa_be_leaf_ub_r12_shr_read_p(ref, al_tail(os));
  }
}

/// R12 passes to a fixpoint (at most fuel passes), each over the candidates of the current ref; an R12g pass starts with
/// an explicit `R12w` analysis refresh (a script step, so the replay refreshes at the same point), because R12g's
/// distributions keep the cached analysis within a pass, and a g fixpoint that ends with an R12g step after its last
/// `R12w` (stopped by fuel or budget, or by a pass with no candidates) closes with one more `R12w`, budget or not, so the
/// later rules never read an analysis older than the last R12g step.
[[nodiscard]] AlVal xa_be_leaf_ub_r12_fix(auto s, auto rnd, auto fuel, auto g) {
  const auto cs = [&]() -> AlVal {
    if (al_nth(int64_t{3}, s) <= int64_t{0}) {
      return nullptr;
    } else {
      return xa_be_leaf_ub_r12_cands(
        al_nth(int64_t{0}, s),
        al_get(al_nth(int64_t{0}, s), "order"),
        nullptr,
        g
      );
    }
  }();
  const auto s0 = [&]() -> AlVal {
    if (al_truthy(g) && al_truthy(cs)) {
      return xa_be_leaf_ub_try(
        al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s)),
        al_list(rnd, al_sym("r12w"))
      );
    } else {
      return al_list(al_nth(int64_t{0}, s), al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s));
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_is_null(cs)) {
      return s0;
    } else {
      return xa_be_leaf_ub_try_each_w(
        al_list(al_nth(int64_t{0}, s0), al_nth(int64_t{1}, s0), nullptr, al_nth(int64_t{3}, s0)),
        rnd,
        (al_truthy(g) ? al_sym("r12g") : al_sym("r12")),
        cs
      );
    }
  }();
  if ((!(al_truthy(al_nth(int64_t{2}, s1)))) ||
    (fuel <= int64_t{1}) ||
    (al_nth(int64_t{3}, s1) <= int64_t{0})) {
    const auto s2 = al_if((al_truthy(g) && al_truthy(xa_be_leaf_ub_r12w_pending_p(al_nth(int64_t{1}, s1)))), [&]() { return xa_be_leaf_ub_r12w_close(s1, rnd); }, [&]() { return s1; });
    return al_list(
      al_nth(int64_t{0}, s2),
      al_nth(int64_t{1}, s2),
      al_or(al_nth(int64_t{2}, s), [&]() -> AlVal { return al_nth(int64_t{2}, s1); }),
      al_nth(int64_t{3}, s2)
    );
  } else {
    return xa_be_leaf_ub_r12_fix(
      al_list(al_nth(int64_t{0}, s1), al_nth(int64_t{1}, s1), true, al_nth(int64_t{3}, s1)),
      rnd,
      al_fx_sub(fuel, int64_t{1}),
      g
    );
  }
}

/// True when script sc (newest step first) has an R12g step after its last R12w step: the cached analysis predates it.
[[nodiscard]] AlVal xa_be_leaf_ub_r12w_pending_p(auto sc) {
  if (al_is_null(sc)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{1}, al_head(sc)), al_sym("r12w"))) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{1}, al_head(sc)), al_sym("r12g"))) {
    return true;
  } else {
    return xa_be_leaf_ub_r12w_pending_p(al_tail(sc));
  }
}

/// Close an R12g fixpoint with an `R12w` refresh step regardless of the remaining budget, through the shared step
/// dispatcher (R12w only marks the analysis dirty and cannot fail; the replay applies it at the same point).
[[nodiscard]] AlVal xa_be_leaf_ub_r12w_close(auto s, auto rnd) {
  const auto step = al_list(rnd, al_sym("r12w"));
  return al_list(
    xa_be_leaf_ub_step(al_nth(int64_t{0}, s), step),
    al_cons(step, al_nth(int64_t{1}, s)),
    al_nth(int64_t{2}, s),
    al_nth(int64_t{3}, s)
  );
}

/// Destinations of `l.sar`/`l.shr`/`l.add`/`l.sub`/compare instructions reading a `(l.shl x (i a))` word and of `l.shl` instructions
/// reading a `(l.sar x (i a))` word, `a <= 3` (R12 candidates), block order.
[[nodiscard]] AlVal xa_be_leaf_ub_r12_cands(auto ref, auto ns, auto acc, auto g) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_r12_cands(
      ref,
      al_tail(ns),
      xa_be_leaf_ub_r12_is(
        ref,
        xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns))),
        acc,
        g
      ),
      g
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r12_is(auto ref, auto is, auto acc, auto g) {
  if (al_is_null(is)) {
    return acc;
  } else if (al_truthy([&]() -> AlVal {
    const auto op = xa_be_leaf_rw_op(al_head(is));
    return al_and(
      xa_be_leaf_rw_d0(al_head(is)),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_or(
              al_equal(op, "l.sar"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(op, "l.shr"),
                  [&]() -> AlVal {
                    return al_or(
                      al_equal(op, "l.add"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(op, "l.sub"),
                          [&]() -> AlVal {
                            return al_or(
                              xa_be_leaf_iv_cmp_op_p(op),
                              [&]() -> AlVal {
                                return al_and(
                                  g,
                                  [&]() -> AlVal {
                                    return xa_be_x64_leaf_in_p(op, sexp("l.and", "l.or", "l.xor"));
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
            ),
            [&]() -> AlVal {
              return xa_be_leaf_ub_r12_reads_p(ref, xa_air_inst_args(al_head(is)));
            }
          ),
          [&]() -> AlVal {
            return al_or(
              al_and(
                g,
                [&]() -> AlVal {
                  return al_and(
                    al_equal(op, "l.and"),
                    [&]() -> AlVal {
                      return xa_be_leaf_ub_r12_shr_read_p(ref, xa_air_inst_args(al_head(is)));
                    }
                  );
                }
              ),
              [&]() -> AlVal {
                return al_and(
                  al_equal(op, "l.shl"),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_sar_src(
                      ref,
                      xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_head(is), int64_t{0}))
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
    return xa_be_leaf_ub_r12_is(ref, al_tail(is), al_cons(xa_be_leaf_rw_d0(al_head(is)), acc), g);
  } else {
    return xa_be_leaf_ub_r12_is(ref, al_tail(is), acc, g);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r12_reads_p(auto ref, auto os) {
  if (al_is_null(os)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(al_head(os))))) {
    return true;
  } else {
    return xa_be_leaf_ub_r12_reads_p(ref, al_tail(os));
  }
}

/// Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
/// memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
[[nodiscard]] AlVal xa_be_leaf_ub_op_ok_p(auto op) {
  return al_or(
    xa_be_x64_leaf_air_op_ok_p(op),
    [&]() -> AlVal {
      return xa_be_x64_leaf_in_p(
        op,
        sexp(
          "l.fadd",
          "l.fsub",
          "l.fmul",
          "l.fdiv",
          "l.fsqrt",
          "l.ffloor",
          "l.fceil",
          "l.ftrunc",
          "l.fmin",
          "l.fmax",
          "l.fcmp",
          "l.cvt.f64.i64",
          "l.bitcast",
          "l.i64.to.ptr",
          "l.load",
          "l.loadx",
          "l.store",
          "l.storex",
          "l.memcpy",
          "l.cvt.f64.f32",
          "l.cvt.f32.f64",
          "l.umulh",
          "l.mulh",
          "l.add.c",
          "l.sub.c",
          "l.add.ovf",
          "l.sub.ovf",
          "l.mul.ovf",
          "l.sdiv",
          "l.srem",
          "l.udiv",
          "l.urem"
        )
      );
    }
  );
}

/// True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
[[nodiscard]] AlVal xa_be_leaf_ub_ptr_p(auto ref, auto o) {
  return (!(al_is_null(xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o), "l.i64.to.ptr"))));
}

/// Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
/// bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
/// `"u32"` on a division; overflow/division destinations `i64`.
[[nodiscard]] AlVal xa_be_leaf_ub_inst_ok_p(auto ref, auto i) {
  const auto op = xa_be_leaf_rw_op(i);
  const auto a0 = xa_be_leaf_rw_arg(i, int64_t{0});
  const auto as = xa_air_inst_args(i);
  return al_and(
    xa_be_leaf_ub_op_ok_p(op),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_equal(op, "h.const")) {
          return al_and(
            al_equal(xa_be_leaf_rw_dty(i), "val"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(a0),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(al_head(a0), al_sym("imm-i")),
                    [&]() -> AlVal {
                      return xa_be_leaf_iv_fix_p(al_nth(int64_t{1}, a0));
                    }
                  );
                }
              );
            }
          );
        } else if (al_equal(op, "l.load") ||
          al_equal(op, "l.loadx") ||
          al_equal(op, "l.store") ||
          al_equal(op, "l.storex")) {
          return al_and(
            al_is_pair(a0),
            [&]() -> AlVal {
              return al_and(
                al_eq(al_head(a0), al_sym("imm-type")),
                [&]() -> AlVal {
                  return al_and(
                    al_member(al_str(al_nth(int64_t{1}, a0)), sexp("i8", "i16", "i32", "i64", "f32", "f64")),
                    [&]() -> AlVal {
                      return xa_be_leaf_ub_ptr_p(ref, xa_be_leaf_rw_arg(i, int64_t{1}));
                    }
                  );
                }
              );
            }
          );
        } else if (al_equal(op, "l.memcpy")) {
          return al_and(
            (xa_list_len(as) == int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_ub_ptr_p(ref, al_nth(int64_t{0}, as)),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_ub_ptr_p(ref, al_nth(int64_t{1}, as)),
                    [&]() -> AlVal {
                      return (al_is_pair(al_nth(int64_t{2}, as)) &&
                        al_eq(al_head(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
                        (al_nth(int64_t{1}, al_nth(int64_t{2}, as)) >= int64_t{0}) &&
                        (al_nth(int64_t{1}, al_nth(int64_t{2}, as)) <= int64_t{64}));
                    }
                  );
                }
              );
            }
          );
        } else if (al_equal(op, "l.i64.to.ptr")) {
          const auto c = xa_air_v_get_attr(xa_air_inst_attrs(i), "cap");
          return al_and(c, [&]() -> AlVal { return al_equal(al_str(al_tail(c)), "ffi"); });
        } else if (al_truthy(xa_be_x64_leaf_in_p(op, sexp("l.sdiv", "l.srem", "l.udiv", "l.urem")))) {
          return (al_equal(xa_be_leaf_rw_dty(i), "i64") &&
            al_is_null(xa_air_v_get_attr(xa_air_inst_attrs(i), "u32")));
        } else {
          return true;
        }
      }();
    }
  );
}

/// Every instruction of every block satisfies its obligation.
[[nodiscard]] AlVal xa_be_leaf_ub_insts_ok_p(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_ub_is_ok_p(ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return xa_be_leaf_ub_insts_ok_p(ref, al_tail(ns));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_is_ok_p(auto ref, auto is) {
  if (al_is_null(is)) {
    return true;
  } else if (al_truthy(xa_be_leaf_ub_inst_ok_p(ref, al_head(is)))) {
    return xa_be_leaf_ub_is_ok_p(ref, al_tail(is));
  } else {
    return nullptr;
  }
}

/// Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
/// `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
[[nodiscard]] AlVal xa_be_leaf_ub_terms_ok_p(auto ref, auto ns, auto tch) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(ns));
    const auto op = xa_be_leaf_rw_top(b);
    return al_or(
      al_member(op, sexp("jump", "br", "switch", "ret")),
      [&]() -> AlVal {
        return al_and(
          xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)),
          [&]() -> AlVal {
            return (!(al_has(tch, al_head(ns))));
          }
        );
      }
    );
  }())) {
    return xa_be_leaf_ub_terms_ok_p(ref, al_tail(ns), tch);
  } else {
    return nullptr;
  }
}

/// Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
/// `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
[[nodiscard]] AlVal xa_be_leaf_ub_vals_fx_p(auto ref, auto an, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_ub_blk_vals_fx_p(ref, an, al_head(ns)))) {
    return xa_be_leaf_ub_vals_fx_p(ref, an, al_tail(ns));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_blk_vals_fx_p(auto ref, auto an, auto bn) {
  const auto b = xa_be_leaf_rw_blk(ref, bn);
  return al_and(
    xa_be_leaf_ub_names_fx_p(
      an,
      bn,
      xa_be_leaf_ub_val_names(xa_be_leaf_rb_params(b), nullptr)
    ),
    [&]() -> AlVal {
      return xa_be_leaf_ub_names_fx_p(
        an,
        bn,
        xa_be_leaf_ub_val_dsts(xa_be_leaf_rb_insts(b), nullptr)
      );
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_val_names(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_equal(al_str(xa_air_v_param_type(al_head(ps))), "val")) {
    return xa_be_leaf_ub_val_names(al_tail(ps), al_cons(al_head(al_head(ps)), acc));
  } else {
    return xa_be_leaf_ub_val_names(al_tail(ps), acc);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_val_dsts(auto is, auto acc) {
  if (al_is_null(is)) {
    return acc;
  } else {
    return xa_be_leaf_ub_val_dsts(
      al_tail(is),
      xa_be_leaf_ub_val_names(xa_air_inst_dsts(al_head(is)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_names_fx_p(auto an, auto bn, auto ns) {
  if (al_is_null(ns)) {
    return true;
  } else if (al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, bn, al_list(al_sym("var"), al_head(ns)))))) {
    return xa_be_leaf_ub_names_fx_p(an, bn, al_tail(ns));
  } else {
    return nullptr;
  }
}

/// Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
/// `i64` for `raw-u64-mod`/`raw-bool`/`raw-ptr56`, `f64` for `raw-f64`.
[[nodiscard]] AlVal xa_be_leaf_ub_tags_ok_p(auto ref, auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto tg = al_get(al_get(ref, "tags"), al_head(al_head(ps)));
    const auto ty = al_str(xa_air_v_param_type(al_head(ps)));
    if (al_truthy(al_member(tg, sexp("tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32")))) {
      return al_equal(ty, "val");
    } else if (al_truthy(al_member(tg, sexp("raw-u64-mod", "raw-bool", "raw-ptr56")))) {
      return al_equal(ty, "i64");
    } else if (al_equal(tg, "raw-f64")) {
      return al_equal(ty, "f64");
    } else {
      return nullptr;
    }
  }())) {
    return xa_be_leaf_ub_tags_ok_p(ref, al_tail(ps));
  } else {
    return nullptr;
  }
}

/// True when ref contains a `(trap "leaf_bail")`.
[[nodiscard]] AlVal xa_be_leaf_ub_has_bail_p(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_bail_p(ref, al_tail(ns));
  }
}

/// True when some instruction of ref is `l.i64.to.ptr`.
[[nodiscard]] AlVal xa_be_leaf_ub_has_i2p_p(auto ref) {
  return al_is_pair(xa_be_leaf_ub_insts_where(
    ref,
    al_get(ref, "order"),
    sexp("l.i64.to.ptr"),
    nullptr,
    nullptr
  ));
}

/// Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
/// tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
/// return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
[[nodiscard]] AlVal xa_be_leaf_ub_final_ok_p(auto ref) {
  const auto ra = xa_be_leaf_rw_an(ref);
  const auto ref1 = al_head(ra);
  const auto an = al_tail(ra);
  const auto ns = al_get(ref1, "order");
  return al_and(
    (!(al_eq(an, al_sym("fail")))),
    [&]() -> AlVal {
      return al_and(
        xa_be_leaf_ub_tags_ok_p(ref1, al_get(ref1, "params")),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_get(ref1, "rets"), al_list(xa_be_leaf_rw_uniform_ret(al_get(ref1, "cret")))),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_ub_insts_ok_p(ref1, ns),
                [&]() -> AlVal {
                  return al_and(
                    xa_be_leaf_ub_terms_ok_p(ref1, ns, xa_be_leaf_rw_touched(ref1)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_be_leaf_ub_vals_fx_p(ref1, an, ns),
                        [&]() -> AlVal {
                          return al_or(
                            (!al_truthy(xa_be_leaf_ub_has_i2p_p(ref1))),
                            [&]() -> AlVal {
                              return xa_air_cap_allowed_p(
                                xa_air_cap_bit("ffi"),
                                [&]() -> AlVal {
                                  const auto c = al_get(ref1, "caps");
                                  if (al_is_null(c)) {
                                    return int64_t{0};
                                  } else {
                                    return c;
                                  }
                                }()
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

/// Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
[[nodiscard]] AlVal xa_be_leaf_ub_used_eff(auto f) {
  const auto blks = xa_air_fn_blocks(f);
  const auto res = xa_air_v_caps_eff_blks(
    blks,
    int64_t{0},
    xa_air_v_nblks(blks),
    nullptr,
    xa_air_fn_caps(f),
    AlMap{},
    xa_air_fn_name(f),
    int64_t{0},
    nullptr
  );
  const auto cfg = xa_be_leaf_iv_cfg(f);
  const auto rpo = al_if(al_eq(cfg, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_iv_rpo(cfg); });
  const auto pos = xa_be_leaf_iv_rpo_pos(rpo, int64_t{0}, AlMap{});
  const auto loop_p = al_and(
    (!(al_eq(cfg, al_sym("fail")))),
    [&]() -> AlVal {
      return xa_be_leaf_ub_retreat_p(cfg, rpo, pos);
    }
  );
  return (al_head(res) | ((al_truthy(loop_p) && al_is_null(xa_air_v_has_attr_p(xa_air_fn_attrs(f), "total"))) ? int64_t{64} : int64_t{0}));
}

[[nodiscard]] AlVal xa_be_leaf_ub_retreat_p(auto cfg, auto rpo, auto pos) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_retreat_rs(xa_be_leaf_iv_succs(cfg, al_head(rpo)), al_head(rpo), pos))) {
    return true;
  } else {
    return xa_be_leaf_ub_retreat_p(cfg, al_tail(rpo), pos);
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_retreat_rs(auto rs, auto b, auto pos) {
  if (al_is_null(rs)) {
    return nullptr;
  } else if (al_get(pos, al_nth(int64_t{1}, al_head(rs))) <= al_get(pos, b)) {
    return true;
  } else {
    return xa_be_leaf_ub_retreat_rs(al_tail(rs), b, pos);
  }
}

/// Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
/// `"no-tc"` / `"noguard"`.
[[nodiscard]] AlVal xa_be_leaf_ub_mk_unpriv(auto ref) {
  const auto f0 = xa_be_leaf_rw_to_fn(ref);
  const auto ue = xa_be_leaf_ub_used_eff(f0);
  return xa_air_mk_fn(
    xa_air_fn_name(f0),
    xa_air_fn_params(f0),
    xa_air_fn_rets(f0),
    ue,
    xa_air_fn_caps(f0),
    xa_air_fn_blocks(f0),
    xa_air_fn_valtbl(f0),
    xa_air_fn_valord(f0),
    xa_air_fn_blkidx(f0),
    xa_air_fn_attrs(f0)
  );
}

/// Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
[[nodiscard]] AlVal xa_be_leaf_ub_inst_key(auto i) {
  return al_list(
    xa_air_inst_dsts(i),
    al_str(xa_air_inst_op(i)),
    xa_air_inst_args(i),
    xa_air_inst_attrs(i)
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_term_key(auto tm) {
  return al_list(al_str(xa_air_term_op(tm)), xa_air_term_args(tm));
}

[[nodiscard]] AlVal xa_be_leaf_ub_insts_key(auto is, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_insts_key(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(is, i)), acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_blk_key(auto b) {
  return al_list(
    xa_air_blk_name(b),
    xa_air_blk_params(b),
    xa_be_leaf_ub_insts_key(
      xa_air_blk_insts(b),
      int64_t{0},
      xa_air_v_ninsts(xa_air_blk_insts(b)),
      nullptr
    ),
    xa_be_leaf_ub_term_key(xa_air_blk_term(b)),
    xa_air_blk_attrs(b)
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_blks_key(auto bs, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_blks_key(
      bs,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_be_leaf_ub_blk_key(xa_air_v_blk_at(bs, i)), acc)
    );
  }
}

/// Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
/// every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
[[nodiscard]] AlVal xa_be_leaf_ub_fn_equal_p(auto a, auto b) {
  return al_and(
    al_equal(al_str(xa_air_fn_name(a)), al_str(xa_air_fn_name(b))),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_fn_params(a), xa_air_fn_params(b)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_fn_rets(a), xa_air_fn_rets(b)),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_fn_attrs(a), xa_air_fn_attrs(b)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_fn_effects(a), xa_air_fn_effects(b)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_fn_caps(a), xa_air_fn_caps(b)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto ba = xa_air_fn_blocks(a);
                            const auto bb = xa_air_fn_blocks(b);
                            return ((xa_air_v_nblks(ba) == xa_air_v_nblks(bb)) &&
                              al_equal(xa_be_leaf_ub_blks_key(ba, int64_t{0}, xa_air_v_nblks(ba), nullptr), xa_be_leaf_ub_blks_key(bb, int64_t{0}, xa_air_v_nblks(bb), nullptr)));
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

/// Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
[[nodiscard]] AlVal xa_be_leaf_ub_effects(auto is, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto ins = xa_air_v_inst_at(is, i);
    return xa_be_leaf_ub_effects(
      is,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(xa_be_leaf_rw_effect_op_p(xa_be_leaf_rw_op(ins))), [&]() { return al_cons(al_cons(xa_be_leaf_rw_op(ins), xa_be_leaf_rw_d0(ins)), acc); }, [&]() { return acc; })
    );
  }
}

/// Suffix non-nil destination names of effect list es with sfx (preserving destination-less stores verbatim).
[[nodiscard]] AlVal xa_be_leaf_ub_eff_sfx(auto es, auto sfx, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_eff_sfx(
      al_tail(es),
      sfx,
      al_cons(al_cons(al_head(al_head(es)), al_if(al_truthy(al_tail(al_head(es))), [&]() { return al_cat(al_tail(al_head(es)), sfx); }, [&]() { return nullptr; })), acc)
    );
  }
}

/// Seed expected effect map `bn -> effects(bn)` from fn-pre blocks.
[[nodiscard]] AlVal xa_be_leaf_ub_eff_init(auto bs, auto i, auto n, auto em) {
  if (i >= n) {
    return em;
  } else {
    const auto b = xa_air_v_blk_at(bs, i);
    return xa_be_leaf_ub_eff_init(
      bs,
      al_fx_add(i, int64_t{1}),
      n,
      al_put(em, xa_air_blk_name(b), xa_be_leaf_ub_effects(
        xa_air_blk_insts(b),
        int64_t{0},
        xa_air_v_ninsts(xa_air_blk_insts(b)),
        nullptr
      ))
    );
  }
}

/// Duplicate origin effect trace into each R0 split copy with its suffix.
[[nodiscard]] AlVal xa_be_leaf_ub_eff_r0(auto orig, auto copies, auto base, auto em) {
  if (al_is_null(copies)) {
    return em;
  } else {
    const auto c = al_head(copies);
    const auto sfx = al_sub(c, al_len(orig), al_len(c));
    return xa_be_leaf_ub_eff_r0(
      orig,
      al_tail(copies),
      base,
      al_put(em, c, xa_be_leaf_ub_eff_sfx(base, sfx, nullptr))
    );
  }
}

/// Replay chronological (oldest-first) log entries onto `(em . r8)` in O((|log| + total_split_copies) * max_blk_eff)
/// (plus constant work per entry/copy when traces are empty; each `R0` entry fans out across all split copies in that
/// entry, and the 4096-inst pre-unbox cap bounds input instructions rather than total copied trace volume): tracks exact
/// ordered effects per block across R0 splits, R8 bailouts, R10m merges, fresh R6 blocks, and 4-tuple deletions;
/// returns 'fail if any merge or deletion misses a block/effect.
[[nodiscard]] AlVal xa_be_leaf_ub_eff_replay(auto es, auto em, auto r8) {
  if (al_is_null(es)) {
    return al_cons(em, r8);
  } else {
    const auto e = al_head(es);
    const auto tag = al_if(al_is_pair(e), [&]() { return al_nth(int64_t{0}, e); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("r0")) && al_is_pair(al_nth(int64_t{2}, e))) {
      if (!(al_has(em, al_nth(int64_t{1}, e)))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_ub_eff_replay(
          al_tail(es),
          al_del(xa_be_leaf_ub_eff_r0(
            al_nth(int64_t{1}, e),
            al_nth(int64_t{2}, e),
            al_get(em, al_nth(int64_t{1}, e)),
            em
          ), al_nth(int64_t{1}, e)),
          r8
        );
      }
    } else if ((al_eq(tag, al_sym("r0")) && al_eq(al_nth(int64_t{2}, e), al_sym("bail"))) ||
      al_eq(tag, al_sym("r6ok"))) {
      return xa_be_leaf_ub_eff_replay(al_tail(es), al_put(em, al_nth(int64_t{1}, e), nullptr), r8);
    } else if (al_eq(tag, al_sym("r8"))) {
      return xa_be_leaf_ub_eff_replay(
        al_tail(es),
        al_put(em, al_nth(int64_t{1}, e), nullptr),
        al_put(r8, al_nth(int64_t{1}, e), true)
      );
    } else if (al_eq(tag, al_sym("r10m"))) {
      if ((!(al_has(em, al_nth(int64_t{1}, e)))) || (!(al_has(em, al_nth(int64_t{2}, e))))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_ub_eff_replay(
          al_tail(es),
          al_del(al_put(em, al_nth(int64_t{1}, e), xa_append_fast(al_get(em, al_nth(int64_t{1}, e)), al_get(em, al_nth(int64_t{2}, e)))), al_nth(int64_t{2}, e)),
          r8
        );
      }
    } else if (al_eq(tag, al_sym("r5u64add"))) {
      const auto bn = al_if(al_is_pair(al_tail(e)), [&]() { return al_nth(int64_t{1}, e); }, [&]() { return nullptr; });
      if (!((xa_list_len(e) == int64_t{5}) &&
        (al_equal(al_nth(int64_t{3}, e), "l.urem") || al_equal(al_nth(int64_t{3}, e), "l.udiv")) &&
        al_eq(al_nth(int64_t{4}, e), al_sym("add")) &&
        al_has(em, bn))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_ub_eff_replay(
          al_tail(es),
          al_put(em, bn, xa_append_fast(
            al_get(em, bn),
            al_list(al_cons(al_nth(int64_t{3}, e), al_nth(int64_t{2}, e)))
          )),
          r8
        );
      }
    } else if (al_eq(tag, al_sym("r9g"))) {
      const auto dbn = al_nth(int64_t{1}, e);
      const auto okn = al_nth(int64_t{2}, e);
      const auto bln = al_nth(int64_t{3}, e);
      const auto dn = al_nth(int64_t{4}, e);
      const auto sp = al_if((al_has(em, dbn) && (!(al_has(em, okn))) && (!(al_has(em, bln)))), [&]() { return xa_be_leaf_ub_eff_split(al_get(em, dbn), dn, nullptr); }, [&]() { return nullptr; });
      if (al_is_null(sp)) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_ub_eff_replay(
          al_tail(es),
          al_put(al_put(al_put(em, dbn, al_head(sp)), okn, al_tail(sp)), bln, nullptr),
          al_put(r8, bln, true)
        );
      }
    } else if (al_is_pair(e) &&
      (xa_list_len(e) == int64_t{4}) &&
      al_truthy(xa_be_leaf_rw_effect_op_p(al_nth(int64_t{3}, e)))) {
      const auto bn = al_nth(int64_t{1}, e);
      const auto it = al_cons(al_nth(int64_t{3}, e), al_nth(int64_t{2}, e));
      if ((!(al_has(em, bn))) || (!(al_truthy(al_member(it, al_get(em, bn)))))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_ub_eff_replay(
          al_tail(es),
          al_put(em, bn, xa_be_leaf_rw_list_rm(al_get(em, bn), it)),
          r8
        );
      }
    } else {
      return xa_be_leaf_ub_eff_replay(al_tail(es), em, r8);
    }
  }
}

/// Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: replays the log
/// chronologically over `fn-pre`'s per-block effect traces (handling R0 splits, R8 bailouts, R10m merges, and every
/// logged footprint deletion) and requires every surviving clone block to match its exact ordered effect list.
[[nodiscard]] AlVal xa_be_leaf_ub_effects_ok_p(auto fn_pre, auto lfn, auto log) {
  const auto pb = xa_air_fn_blocks(fn_pre);
  const auto em0 = xa_be_leaf_ub_eff_init(pb, int64_t{0}, xa_air_v_nblks(pb), AlMap{});
  const auto rep = xa_be_leaf_ub_eff_replay(al_reverse(log), em0, AlMap{});
  const auto lb = xa_air_fn_blocks(lfn);
  if (al_eq(rep, al_sym("fail"))) {
    return nullptr;
  } else {
    return xa_be_leaf_ub_effects_chk(
      al_head(rep),
      al_tail(rep),
      lb,
      int64_t{0},
      xa_air_v_nblks(lb)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_blk_index(auto bs, auto i, auto m) {
  if (i >= xa_air_v_nblks(bs)) {
    return m;
  } else {
    return xa_be_leaf_ub_blk_index(
      bs,
      al_fx_add(i, int64_t{1}),
      al_put(m, xa_air_blk_name(xa_air_v_blk_at(bs, i)), xa_air_v_blk_at(bs, i))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_effects_chk(auto em, auto r8, auto lb, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(lb, i);
    const auto bn = xa_air_blk_name(b);
    const auto le = xa_be_leaf_ub_effects(
      xa_air_blk_insts(b),
      int64_t{0},
      xa_air_v_ninsts(xa_air_blk_insts(b)),
      nullptr
    );
    return al_and(
      al_has(em, bn),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_get(em, bn), le),
          [&]() -> AlVal {
            return al_and(
              al_or(
                (!(al_has(r8, bn))),
                [&]() -> AlVal {
                  return xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b));
                }
              ),
              [&]() -> AlVal {
                return xa_be_leaf_ub_effects_chk(em, r8, lb, al_fx_add(i, int64_t{1}), n);
              }
            );
          }
        );
      }
    );
  }
}

/// Split effect list `es` at the first `(op . dn)` entry: returns `(pre . post)` or nil.
[[nodiscard]] AlVal xa_be_leaf_ub_eff_split(auto es, auto dn, auto pre) {
  if (al_is_null(es)) {
    return nullptr;
  } else if (al_equal(al_tail(al_head(es)), dn)) {
    return al_cons(al_reverse(pre), es);
  } else {
    return xa_be_leaf_ub_eff_split(al_tail(es), dn, al_cons(al_head(es), pre));
  }
}

/// Single O(|log|) pass building `(mm rm r0s r8m)` maps for O(N + |log|) exit accounting.
[[nodiscard]] AlVal xa_be_leaf_ub_exit_maps(auto es, auto mm, auto rm, auto r0s, auto r8m) {
  if (al_is_null(es)) {
    return al_list(mm, rm, r0s, r8m);
  } else {
    const auto e = al_head(es);
    const auto tag = al_if(al_is_pair(e), [&]() { return al_nth(int64_t{0}, e); }, [&]() { return nullptr; });
    if (al_eq(tag, al_sym("r10m"))) {
      return xa_be_leaf_ub_exit_maps(
        al_tail(es),
        al_put(mm, al_nth(int64_t{2}, e), al_nth(int64_t{1}, e)),
        rm,
        r0s,
        r8m
      );
    } else if (al_eq(tag, al_sym("r9g"))) {
      return xa_be_leaf_ub_exit_maps(
        al_tail(es),
        al_put(mm, al_nth(int64_t{1}, e), al_nth(int64_t{2}, e)),
        rm,
        r0s,
        al_put(r8m, al_nth(int64_t{3}, e), true)
      );
    } else if (al_eq(tag, al_sym("prune"))) {
      return xa_be_leaf_ub_exit_maps(
        al_tail(es),
        mm,
        al_put(rm, al_nth(int64_t{1}, e), true),
        r0s,
        r8m
      );
    } else if (al_eq(tag, al_sym("r0")) && al_is_pair(al_nth(int64_t{2}, e))) {
      return xa_be_leaf_ub_exit_maps(
        al_tail(es),
        mm,
        al_put(rm, al_nth(int64_t{1}, e), true),
        al_put(r0s, al_nth(int64_t{1}, e), true),
        r8m
      );
    } else if (al_eq(tag, al_sym("r8"))) {
      return xa_be_leaf_ub_exit_maps(
        al_tail(es),
        mm,
        rm,
        r0s,
        al_put(r8m, al_nth(int64_t{1}, e), true)
      );
    } else {
      return xa_be_leaf_ub_exit_maps(al_tail(es), mm, rm, r0s, r8m);
    }
  }
}

/// Follow R10m owner chain with path-compression memoization (`(owner . memo1)`), bounded at 1024 hops.
[[nodiscard]] AlVal xa_be_leaf_ub_owner_memo(auto mm, auto memo, auto bn) {
  if (al_has(memo, bn)) {
    return al_cons(al_get(memo, bn), memo);
  } else {
    return xa_be_leaf_ub_owner_walk(mm, memo, bn, nullptr, int64_t{1024});
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_owner_walk(auto mm, auto memo, auto cur, auto trail, auto fuel) {
  if (al_has(memo, cur)) {
    return al_cons(al_get(memo, cur), xa_be_leaf_ub_memo_fill(memo, trail, al_get(memo, cur)));
  } else if (fuel <= int64_t{0}) {
    return al_cons(cur, memo);
  } else if (!(al_has(mm, cur))) {
    return al_cons(cur, xa_be_leaf_ub_memo_fill(memo, al_cons(cur, trail), cur));
  } else {
    return xa_be_leaf_ub_owner_walk(
      mm,
      memo,
      al_get(mm, cur),
      al_cons(cur, trail),
      al_fx_sub(fuel, int64_t{1})
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_memo_fill(auto memo, auto trail, auto root) {
  if (al_is_null(trail)) {
    return memo;
  } else {
    return xa_be_leaf_ub_memo_fill(al_put(memo, al_head(trail), root), al_tail(trail), root);
  }
}

/// Exit accounting (Section 3.4 (b)), O(N + |log|): every `ret` / `trap` exit block of fn-pre appears in the clone
/// in the same (or R10m-merged owning) block (`ret` stays `ret` or becomes R6 `br`; `trap` becomes R8
/// `(trap "leaf_bail")`), or the log proves its block removed; non-exit blocks skip owner walks.
[[nodiscard]] AlVal xa_be_leaf_ub_exits_ok_p(auto fn_pre, auto lfn, auto log) {
  const auto ems = xa_be_leaf_ub_exit_maps(al_reverse(log), AlMap{}, AlMap{}, AlMap{}, AlMap{});
  return xa_be_leaf_ub_exits_blks(
    xa_air_fn_blocks(fn_pre),
    int64_t{0},
    xa_be_leaf_ub_blk_index(xa_air_fn_blocks(lfn), int64_t{0}, AlMap{}),
    al_nth(int64_t{0}, ems),
    al_nth(int64_t{1}, ems),
    al_nth(int64_t{2}, ems),
    al_nth(int64_t{3}, ems),
    AlMap{}
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_exits_blks(auto bs, auto i, auto lm, auto mm, auto rm, auto r0s, auto r8m, auto memo) {
  if (i >= xa_air_v_nblks(bs)) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(bs, i);
    const auto op = al_str(xa_air_term_op(xa_air_blk_term(b)));
    if (!(al_equal(op, "ret") || al_equal(op, "trap"))) {
      return xa_be_leaf_ub_exits_blks(bs, al_fx_add(i, int64_t{1}), lm, mm, rm, r0s, r8m, memo);
    } else {
      const auto bn = xa_air_blk_name(b);
      const auto om = xa_be_leaf_ub_owner_memo(mm, memo, bn);
      const auto ow = al_head(om);
      const auto memo1 = al_tail(om);
      const auto c = al_if(al_has(lm, ow), [&]() { return al_get(lm, ow); }, [&]() { return nullptr; });
      const auto cop = al_if(al_truthy(c), [&]() { return al_str(xa_air_term_op(xa_air_blk_term(c))); }, [&]() { return ""; });
      return al_and(
        [&]() -> AlVal {
          if (al_is_null(c)) {
            return (al_has(rm, bn) || al_has(rm, ow) || al_has(r0s, bn));
          } else if (al_equal(op, "ret")) {
            return al_or(
              al_equal(cop, "ret"),
              [&]() -> AlVal {
                return al_or(
                  al_equal(cop, "br"),
                  [&]() -> AlVal {
                    return al_and(
                      xa_be_leaf_rw_bail_term_p(xa_air_blk_term(c)),
                      [&]() -> AlVal {
                        return al_has(r8m, ow);
                      }
                    );
                  }
                );
              }
            );
          } else {
            return al_and(
              xa_be_leaf_rw_bail_term_p(xa_air_blk_term(c)),
              [&]() -> AlVal {
                return al_or(
                  al_has(r8m, ow),
                  [&]() -> AlVal {
                    return xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b));
                  }
                );
              }
            );
          }
        }(),
        [&]() -> AlVal {
          return xa_be_leaf_ub_exits_blks(bs, al_fx_add(i, int64_t{1}), lm, mm, rm, r0s, r8m, memo1);
        }
      );
    }
  }
}

/// Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
[[nodiscard]] AlVal xa_be_leaf_ub_replay(auto ref, auto steps) {
  if (al_is_null(steps)) {
    return ref;
  } else {
    const auto r = xa_be_leaf_ub_step(ref, al_head(steps));
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_ub_replay(r, al_tail(steps));
    }
  }
}

/// Build packed module static-data descriptor `#(leaf-mod-data v-data-map bigs-map)` from `(xa-air-mod-data lmod)`
/// for pre-unbox AIR verification and R1b constant-BigInt folding (unprivileged only; malformed data returns nil).
[[nodiscard]] AlVal xa_be_leaf_mod_data_pack(auto mod_data) {
  if (al_is_null(mod_data)) {
    return nullptr;
  } else {
    const auto vr = xa_air_v_build_data_map_opts(mod_data, AlMap{}, nullptr, nullptr);
    if (!al_is_null(al_tail(vr))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_sym("leaf-mod-data"),
        al_head(vr),
        xa_be_leaf_mod_bigs(mod_data, AlMap{}),
      };
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_mod_bigs(auto ds, auto m) {
  if (al_is_null(ds)) {
    return m;
  } else {
    const auto d = al_head(ds);
    const auto lbl = al_str(al_nth(int64_t{0}, d));
    const auto kind = al_str(al_nth(int64_t{1}, d));
    const auto pl = al_if((al_is_pair(al_tail(d)) && al_is_pair(al_tail(al_tail(d)))), [&]() { return al_nth(int64_t{2}, d); }, [&]() { return nullptr; });
    return xa_be_leaf_mod_bigs(
      al_tail(ds),
      [&]() -> AlVal {
        if (al_equal(kind, "bigint") &&
          al_is_int(pl) &&
          (!al_is_f64(pl)) &&
          (!al_truthy(xa_be_leaf_iv_fix_p(pl)))) {
          return al_put(m, lbl, pl);
        } else {
          return m;
        }
      }()
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_vdm(auto md) {
  if (al_is_vec(md) &&
    (al_len(md) == int64_t{3}) &&
    al_eq(al_at_c<0>(md), al_sym("leaf-mod-data"))) {
    return al_at_c<1>(md);
  } else {
    return AlMap{};
  }
}

[[nodiscard]] AlVal xa_be_leaf_md_bigs(auto md) {
  if (al_is_vec(md) &&
    (al_len(md) == int64_t{3}) &&
    al_eq(al_at_c<0>(md), al_sym("leaf-mod-data"))) {
    return al_at_c<2>(md);
  } else {
    return AlMap{};
  }
}

/// Extract packed module data from leaf index `idx` (under symbol key `'xa-leaf-mod-data`), or nil.
[[nodiscard]] AlVal xa_be_leaf_idx_mod_data(auto idx) {
  if (al_is_map(idx) && al_has(idx, al_sym("xa-leaf-mod-data"))) {
    return al_get(idx, al_sym("xa-leaf-mod-data"));
  } else {
    return nullptr;
  }
}

/// Translation validator with optional packed module data `mdata`, returning final replay state `ref` or nil.
[[nodiscard]] AlVal xa_be_leaf_ub_verify_fn_ref_data(auto fn_pre, auto lfn_unpriv, auto cps, auto cret, auto script, auto mdata) {
  return xa_be_leaf_ub_verify_fn_ref_from(fn_pre, lfn_unpriv, cps, cret, script, mdata, nullptr);
}

/// The same, with pre `(k . ref-k)` (or nil) the replay of script's first k steps from fn-pre, computed once and shared by
/// two scripts with that common prefix (replay is a pure function of the steps, so replaying the rest from ref-k is
/// the replay of the whole script).
[[nodiscard]] AlVal xa_be_leaf_ub_verify_fn_ref_from(auto fn_pre, auto lfn_unpriv, auto cps, auto cret, auto script, auto mdata, auto pre) {
  const auto ref = [&]() -> AlVal {
    if (!(al_truthy(xa_be_leaf_ub_pre_size_ok_p(fn_pre)) &&
      al_truthy(xa_be_leaf_ub_size_ok_p(lfn_unpriv)))) {
      return al_sym("fail");
    } else if (al_is_pair(pre)) {
      if (al_eq(al_tail(pre), al_sym("fail"))) {
        return al_sym("fail");
      } else {
        return xa_be_leaf_ub_replay(al_tail(pre), xa_be_leaf_ub_drop(script, al_head(pre)));
      }
    } else {
      return xa_be_leaf_ub_replay(
        xa_be_leaf_rw_of_fn_ex(fn_pre, cps, cret, xa_be_leaf_md_bigs(mdata)),
        script
      );
    }
  }();
  if ((!(al_eq(ref, al_sym("fail")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "no-tc")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "noguard")))) &&
    al_truthy(xa_be_leaf_ub_final_ok_p(ref)) &&
    al_truthy([&]() -> AlVal {
      const auto rf = xa_be_leaf_ub_mk_unpriv(ref);
      const auto de = [&]() -> AlVal {
        const auto e = xa_air_fn_effects(fn_pre);
        if (al_is_null(e)) {
          return int64_t{0};
        } else {
          return e;
        }
      }();
      const auto allow = (de | (al_truthy(xa_be_leaf_ub_has_bail_p(ref, al_get(ref, "order"))) ? int64_t{288} : int64_t{0}));
      const auto ue = xa_air_fn_effects(rf);
      return al_and(
        ((ue & allow) == ue),
        [&]() -> AlVal {
          return al_and(
            xa_be_leaf_ub_fn_equal_p(rf, lfn_unpriv),
            [&]() -> AlVal {
              return al_and(
                xa_be_leaf_ub_effects_ok_p(fn_pre, lfn_unpriv, al_get(ref, "log")),
                [&]() -> AlVal {
                  return xa_be_leaf_ub_exits_ok_p(fn_pre, lfn_unpriv, al_get(ref, "log"));
                }
              );
            }
          );
        }
      );
    }())) {
    return ref;
  } else {
    return nullptr;
  }
}

/// Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
/// division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
/// with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
/// division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
/// expected copy-chain shape).
[[nodiscard]] AlVal xa_be_leaf_ub_wits(auto f, auto nz) {
  return xa_be_leaf_ub_wits_b(
    xa_air_fn_blocks(f),
    int64_t{0},
    al_if(al_is_null(nz), [&]() { return AlMap{}; }, [&]() { return nz; }),
    nullptr
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_wits_b(auto bs, auto i, auto nz, auto acc) {
  if (i >= xa_air_v_nblks(bs)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_wits_b(
      bs,
      al_fx_add(i, int64_t{1}),
      nz,
      xa_be_leaf_ub_wits_is(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), int64_t{0}, nz, acc)
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_wits_is(auto is, auto k, auto nz, auto acc) {
  if (k >= xa_air_v_ninsts(is)) {
    return acc;
  } else {
    const auto ins = xa_air_v_inst_at(is, k);
    const auto d = xa_be_leaf_rw_d0(ins);
    return xa_be_leaf_ub_wits_is(
      is,
      al_fx_add(k, int64_t{1}),
      nz,
      al_if(al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(ins), sexp("l.sdiv", "l.srem", "l.udiv", "l.urem"))), [&]() { return al_cons(al_cons(d, al_if((al_truthy(d) && al_has(nz, d) && al_is_pair(al_get(nz, d))), [&]() { return al_get(nz, d); }, [&]() { return al_cons(al_sym("none"), nullptr); })), acc); }, [&]() { return acc; })
    );
  }
}

/// Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with data-map `dm` and `allow-leaf-bail-p`.
[[nodiscard]] AlVal xa_be_leaf_ub_verify_air_dm_p(auto f, auto dm, auto allow_leaf_bail_p) {
  return al_head(xa_air_v_verify_fn_opts2(
    f,
    nullptr,
    al_put(AlMap{}, xa_air_fn_name(f), f),
    al_if(al_is_map(dm), [&]() { return dm; }, [&]() { return AlMap{}; }),
    nullptr,
    allow_leaf_bail_p
  ));
}

/// Verify an AIR function unprivileged against empty data-map (soundness backstop guaranteeing zero `imm-data` survives
/// in `lfn-unpriv`; cold/dead static data in `fn-pre` pruned by R1/R8 or deleted by R10 is permitted before search).
[[nodiscard]] AlVal xa_be_leaf_ub_verify_air_p(auto f, auto allow_leaf_bail_p) {
  return xa_be_leaf_ub_verify_air_dm_p(f, AlMap{}, allow_leaf_bail_p);
}

/// Pre-unbox admission caps (paired with O(1) incremental def/use/pred index lookups, O(V + E) worklist touched
/// propagation after NON_PRE seed classification, indexed W2 witness lookup, and a `1024 + 12 * (blks + insts)`
/// applier-attempt cap; the cap bounds attempts, not per-attempt work such as R1/R8 CFG pruning) and tight post-unbox
/// emitted-clone caps (Section 6.3, enforced on `lfn-unpriv` after dead cold-block pruning, DCE, and R10m merging).
[[nodiscard]] AlVal xa_be_leaf_ub_pre_max_blks() {
  return int64_t{768};
}

[[nodiscard]] AlVal xa_be_leaf_ub_pre_max_insts() {
  return int64_t{4096};
}

[[nodiscard]] AlVal xa_be_leaf_ub_max_blks() {
  return int64_t{384};
}

[[nodiscard]] AlVal xa_be_leaf_ub_max_insts() {
  return int64_t{3072};
}

[[nodiscard]] AlVal xa_be_leaf_ub_ninsts(auto bs, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_leaf_ub_ninsts(
      bs,
      al_fx_add(i, int64_t{1}),
      n,
      al_fx_add(acc, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(bs, i))))
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_pre_size_ok_p(auto f) {
  const auto bs = xa_air_fn_blocks(f);
  const auto nb = xa_air_v_nblks(bs);
  return ((nb <= xa_be_leaf_ub_pre_max_blks()) &&
    (xa_be_leaf_ub_ninsts(bs, int64_t{0}, nb, int64_t{0}) <= xa_be_leaf_ub_pre_max_insts()));
}

[[nodiscard]] AlVal xa_be_leaf_ub_size_ok_p(auto f) {
  const auto bs = xa_air_fn_blocks(f);
  const auto nb = xa_air_v_nblks(bs);
  return ((nb <= xa_be_leaf_ub_max_blks()) &&
    (xa_be_leaf_ub_ninsts(bs, int64_t{0}, nb, int64_t{0}) <= xa_be_leaf_ub_max_insts()));
}

/// True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
[[nodiscard]] AlVal xa_be_leaf_ub_sig_p(auto cps, auto cret) {
  return al_and(
    xa_be_x64_leaf_in_p(
      cret,
      sexp("i64", "int", "u64", "i32", "u32", "bool", "void", "f64")
    ),
    [&]() -> AlVal {
      return xa_be_leaf_ub_cps_ok_p(cps);
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_cps_ok_p(auto cps) {
  if (al_is_null(cps)) {
    return true;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    xa_be_x64_param_fty(al_head(cps)),
    sexp("i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64")
  ))) {
    return xa_be_leaf_ub_cps_ok_p(al_tail(cps));
  } else {
    return nullptr;
  }
}

/// Collect non-entry `touched == false` blocks still holding an irreducible instruction, non-bail trap, or a NON_PRE
/// instruction (such as an un-witnessed slow-path division) that strictly dominates a remaining irreducible block.
/// Deepest non-entry `touched == false` strict dominator of any `touched == true` irreducible block in `ibs` (avoids
/// bailing a live fast-path `l.alloc` when a sibling slow arm holds `touched == true` irreducible code).
[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_idom_scan(auto ref, auto an, auto ns, auto tch, auto ibs, auto best) {
  if (al_is_null(ns)) {
    if (al_truthy(best)) {
      return al_list(best);
    } else {
      return nullptr;
    }
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto bi = xa_be_leaf_iv_bidx(an, bn);
    const auto hit = al_and(
      bi,
      [&]() -> AlVal {
        return al_and(
          (!(al_has(tch, bn))),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))),
              [&]() -> AlVal {
                return xa_be_leaf_ub_dom_any_tch_p(ref, an, al_get(an, "idom"), bi, tch, ibs);
              }
            );
          }
        );
      }
    );
    return xa_be_leaf_ub_r8nc_idom_scan(
      ref,
      an,
      al_tail(ns),
      tch,
      ibs,
      al_if(al_truthy(hit), [&]() { return bn; }, [&]() { return best; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_dom_any_tch_p(auto ref, auto an, auto idom, auto bi, auto tch, auto ibs) {
  if (al_is_null(ibs)) {
    return nullptr;
  } else {
    const auto ti = al_head(ibs);
    const auto tn = xa_air_blk_name(xa_air_v_blk_at(al_get(al_get(an, "cfg"), "blks"), ti));
    if (al_has(tch, tn) && (!(bi == ti)) && al_truthy(xa_be_leaf_iv_dom_p(idom, bi, ti))) {
      return true;
    } else {
      return xa_be_leaf_ub_dom_any_tch_p(ref, an, idom, bi, tch, al_tail(ibs));
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_cands(auto ref) {
  const auto rt = xa_be_leaf_rw_touched_res(ref);
  const auto ref1 = al_head(rt);
  const auto tch = al_tail(rt);
  const auto ord = al_get(ref1, "order");
  const auto direct0 = al_if(al_is_pair(ord), [&]() { return xa_be_leaf_ub_r8nc_scan(ref1, al_tail(ord), tch, nullptr); }, [&]() { return nullptr; });
  const auto non_def = xa_be_leaf_ub_r8nc_nondef(ref1, direct0, nullptr);
  if (al_is_pair(non_def)) {
    return al_cons(ref1, non_def);
  } else {
    const auto ra = xa_be_leaf_rw_an(ref1);
    const auto ref2 = al_head(ra);
    const auto an = al_tail(ra);
    const auto ibs = al_if(al_eq(an, al_sym("fail")), [&]() { return nullptr; }, [&]() { return xa_be_leaf_ub_irred_bidxs(ref2, an, al_tail(ord), nullptr); });
    const auto doms = al_if(al_is_null(ibs), [&]() { return nullptr; }, [&]() { return xa_be_leaf_ub_r8nc_dom_scan(ref2, an, al_tail(ord), tch, ibs, nullptr); });
    const auto idoms = al_if((al_is_pair(doms) || al_is_null(ibs)), [&]() { return nullptr; }, [&]() { return xa_be_leaf_ub_r8nc_idom_scan(ref2, an, al_tail(ord), tch, ibs, nullptr); });
    if (al_is_pair(doms)) {
      return al_cons(ref2, doms);
    } else if (al_is_pair(idoms)) {
      return al_cons(ref2, idoms);
    } else if (al_is_pair(direct0)) {
      return al_cons(ref2, al_list(al_head(al_reverse(direct0))));
    } else {
      return al_cons(ref2, nullptr);
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_nondef(auto ref, auto bs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = xa_be_leaf_rw_blk(ref, al_head(bs));
    return xa_be_leaf_ub_r8nc_nondef(
      ref,
      al_tail(bs),
      al_if((al_truthy(b) && al_truthy(xa_be_leaf_ub_defer_r8_u64_p(ref, b))), [&]() { return acc; }, [&]() { return al_cons(al_head(bs), acc); })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_scan(auto ref, auto ns, auto tch, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto hit = al_and(
      (!(al_has(tch, bn))),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))),
          [&]() -> AlVal {
            return xa_be_leaf_rw_has_irred_p(ref, b);
          }
        );
      }
    );
    return xa_be_leaf_ub_r8nc_scan(
      ref,
      al_tail(ns),
      tch,
      al_if(al_truthy(hit), [&]() { return al_cons(bn, acc); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_irred_bidxs(auto ref, auto an, auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto bi = xa_be_leaf_iv_bidx(an, bn);
    return xa_be_leaf_ub_irred_bidxs(
      ref,
      an,
      al_tail(ns),
      al_if((al_truthy(bi) && al_truthy(xa_be_leaf_rw_has_irred_p(ref, b))), [&]() { return al_cons(bi, acc); }, [&]() { return acc; })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_dom_any_p(auto idom, auto bi, auto ibs) {
  if (al_is_null(ibs)) {
    return nullptr;
  } else if ((!(bi == al_head(ibs))) && al_truthy(xa_be_leaf_iv_dom_p(idom, bi, al_head(ibs)))) {
    return true;
  } else {
    return xa_be_leaf_ub_dom_any_p(idom, bi, al_tail(ibs));
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_dom_scan(auto ref, auto an, auto ns, auto tch, auto ibs, auto acc) {
  if (al_is_null(ns)) {
    return al_reverse(acc);
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto bi = xa_be_leaf_iv_bidx(an, bn);
    const auto hit = al_and(
      bi,
      [&]() -> AlVal {
        return al_and(
          (!(al_has(tch, bn))),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))),
              [&]() -> AlVal {
                return al_and(
                  xa_be_leaf_rw_nonpre_blk_at_p(ref, an, bn, b),
                  [&]() -> AlVal {
                    return xa_be_leaf_ub_dom_any_p(al_get(an, "idom"), bi, ibs);
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_be_leaf_ub_r8nc_dom_scan(
      ref,
      an,
      al_tail(ns),
      tch,
      ibs,
      al_if(al_truthy(hit), [&]() { return al_cons(bn, acc); }, [&]() { return acc; })
    );
  }
}

/// Late `R8nc` phase (up to `fuel` iterations): only runs after standard rounds stall with irreducible ops remaining;
/// bails irreducible `touched == false` slow arms and re-runs standard rounds to simplify newly single-pred joins.
[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_phase(auto s, auto r, auto cap, auto fuel, auto used_p) {
  const auto ref = al_nth(int64_t{0}, s);
  if ((fuel <= int64_t{0}) ||
    (al_nth(int64_t{3}, s) <= int64_t{0}) ||
    (xa_list_len(al_get(ref, "order")) > int64_t{320}) ||
    al_truthy(xa_be_leaf_ub_insts_ok_p(ref, al_get(ref, "order")))) {
    return al_list(s, r, used_p);
  } else {
    const auto rc = xa_be_leaf_ub_r8nc_cands(ref);
    const auto s0 = al_list(al_head(rc), al_nth(int64_t{1}, s), nullptr, al_nth(int64_t{3}, s));
    const auto cs = al_tail(rc);
    if (al_is_null(cs)) {
      return al_list(s0, r, used_p);
    } else {
      const auto r1 = al_fx_add(r, int64_t{1});
      const auto s1 = xa_be_leaf_ub_try_each(s0, r1, al_sym("r8nc"), cs);
      if (!(al_truthy(al_nth(int64_t{2}, s1)))) {
        return al_list(s1, r1, used_p);
      } else {
        const auto rr = xa_be_leaf_ub_rounds(
          s1,
          al_fx_add(r1, int64_t{1}),
          al_fx_add(r1, int64_t{16}),
          xa_be_leaf_ub_irred_count(al_nth(int64_t{0}, s1))
        );
        return xa_be_leaf_ub_r8nc_phase(
          al_head(rr),
          al_tail(rr),
          cap,
          al_fx_sub(fuel, int64_t{1}),
          true
        );
      }
    }
  }
}

/// Search-only profitability gate for `R8nc`-assisted clones: rejects degenerate error-only stubs that ONLY return
/// negative error constants/phis with zero foreign memory ops and zero non-negative fast-path returns.
[[nodiscard]] AlVal xa_be_leaf_ub_r8nc_profitable_p(auto ref) {
  return al_or(
    xa_be_leaf_ub_has_mem_op_p(ref, al_get(ref, "order")),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto ra = xa_be_leaf_rw_an(ref);
        const auto an = al_tail(ra);
        return al_and(
          (!(al_eq(an, al_sym("fail")))),
          [&]() -> AlVal {
            return xa_be_leaf_ub_has_good_ret_p(al_head(ra), an, al_get(ref, "order"), nullptr);
          }
        );
      }();
    }
  );
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_mem_op_p(auto ref, auto ns) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_ub_is_mem_p(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, al_head(ns)))))) {
    return true;
  } else {
    return xa_be_leaf_ub_has_mem_op_p(ref, al_tail(ns));
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_is_mem_p(auto is) {
  if (al_is_null(is)) {
    return nullptr;
  } else if (al_truthy(xa_be_x64_leaf_in_p(
    xa_be_leaf_rw_op(al_head(is)),
    sexp("l.load", "l.loadx", "l.store", "l.storex", "l.memcpy")
  ))) {
    return true;
  } else {
    return xa_be_leaf_ub_is_mem_p(al_tail(is));
  }
}

[[nodiscard]] AlVal xa_be_leaf_ub_has_good_ret_p(auto ref, auto an, auto ns, auto seen_nonneg) {
  if (al_is_null(ns)) {
    return (xa_list_len(seen_nonneg) >= int64_t{2});
  } else {
    const auto bn = al_head(ns);
    const auto b = xa_be_leaf_rw_blk(ref, bn);
    const auto ta = al_if(al_equal(xa_be_leaf_rw_top(b), "ret"), [&]() { return xa_air_term_args(xa_be_leaf_rb_term(b)); }, [&]() { return nullptr; });
    const auto o = al_if(al_is_pair(ta), [&]() { return al_head(ta); }, [&]() { return nullptr; });
    if (al_is_null(o)) {
      return xa_be_leaf_ub_has_good_ret_p(ref, an, al_tail(ns), seen_nonneg);
    } else if (al_is_pair(o) && al_eq(al_head(o), al_sym("var"))) {
      if (xa_be_leaf_iv_hi(xa_be_leaf_rw_av(an, bn, o)) >= int64_t{0}) {
        return true;
      } else {
        return xa_be_leaf_ub_has_good_ret_p(ref, an, al_tail(ns), seen_nonneg);
      }
    } else if (al_is_pair(o) &&
      al_eq(al_head(o), al_sym("imm-i")) &&
      al_is_int(al_nth(int64_t{1}, o)) &&
      (al_nth(int64_t{1}, o) >= int64_t{0})) {
      return xa_be_leaf_ub_has_good_ret_p(
        ref,
        an,
        al_tail(ns),
        al_if(al_truthy(al_member(al_nth(int64_t{1}, o), seen_nonneg)), [&]() { return seen_nonneg; }, [&]() { return al_cons(al_nth(int64_t{1}, o), seen_nonneg); })
      );
    } else {
      return xa_be_leaf_ub_has_good_ret_p(ref, an, al_tail(ns), seen_nonneg);
    }
  }
}

/// Run the unboxer search on fn-pre with optional packed module data `mdata`: `(lfn-unpriv script ref)` or nil.
[[nodiscard]] AlVal xa_be_leaf_ub_search_data(auto fn_pre, auto cps, auto cret, auto mdata) {
  return xa_be_leaf_ub_search_data_opt(fn_pre, cps, cret, mdata, true);
}

/// The unboxer search with the untagging passes enabled only when untag-p: t tries both untagging variants, 'base
/// only the base variant (R11p, R12, R13, no loop-raw R14 / R12g), nil none.
[[nodiscard]] AlVal xa_be_leaf_ub_search_data_opt(auto fn_pre, auto cps, auto cret, auto mdata, auto untag_p) {
  const auto bs = xa_air_fn_blocks(fn_pre);
  const auto nb0 = xa_air_v_nblks(bs);
  const auto ni0 = xa_be_leaf_ub_ninsts(bs, int64_t{0}, nb0, int64_t{0});
  const auto budget = al_fx_add(int64_t{1024}, al_fx_mul(int64_t{12}, al_fx_add(nb0, ni0)));
  const auto ref0 = al_put(al_put(xa_be_leaf_rw_of_fn_ex(fn_pre, cps, cret, xa_be_leaf_md_bigs(mdata)), "no-untag", (!al_truthy(untag_p))), "no-loopraw", al_eq(untag_p, al_sym("base")));
  const auto s0 = xa_be_leaf_ub_phase0(al_list(ref0, nullptr, nullptr, budget));
  const auto cap = xa_be_leaf_iv_min(
    int64_t{64},
    al_fx_add(xa_list_len(al_get(al_nth(int64_t{0}, s0), "order")), int64_t{8})
  );
  const auto rr0 = xa_be_leaf_ub_rounds(
    s0,
    int64_t{1},
    cap,
    xa_be_leaf_ub_irred_count(al_nth(int64_t{0}, s0))
  );
  const auto nc = [&]() -> AlVal {
    if ((al_nth(int64_t{3}, al_head(rr0)) > int64_t{0}) &&
      (!(al_truthy(xa_be_leaf_ub_insts_ok_p(
        al_nth(int64_t{0}, al_head(rr0)),
        al_get(al_nth(int64_t{0}, al_head(rr0)), "order")
      ))))) {
      return xa_be_leaf_ub_r8nc_phase(al_head(rr0), al_tail(rr0), cap, int64_t{8}, nullptr);
    } else {
      return al_list(al_head(rr0), al_tail(rr0), nullptr);
    }
  }();
  const auto s_nc = al_nth(int64_t{0}, nc);
  const auto r_nc = al_nth(int64_t{1}, nc);
  const auto used_nc = al_nth(int64_t{2}, nc);
  const auto sm = [&]() -> AlVal {
    if ((al_nth(int64_t{3}, s_nc) > int64_t{0}) &&
      (xa_list_len(al_get(al_nth(int64_t{0}, s_nc), "order")) > xa_be_leaf_ub_max_blks())) {
      return xa_be_leaf_ub_merge(s_nc, al_fx_add(r_nc, int64_t{1}), int64_t{16});
    } else {
      return s_nc;
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if ((al_nth(int64_t{3}, sm) <= int64_t{0}) ||
      (xa_list_len(al_get(al_nth(int64_t{0}, sm), "order")) > xa_be_leaf_ub_max_blks())) {
      return sm;
    } else {
      return xa_be_leaf_ub_finish(sm, al_fx_add(r_nc, int64_t{2}), used_nc);
    }
  }();
  const auto out = xa_be_leaf_ub_search_out(s1, used_nc);
  if (al_truthy(out) &&
    al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(int64_t{1}, out), al_sym("r14"))) &&
    (xa_list_len(s1) > int64_t{4})) {
    return al_list(
      al_nth(int64_t{0}, out),
      al_nth(int64_t{1}, out),
      al_nth(int64_t{2}, out),
      xa_be_leaf_ub_search_out(al_nth(int64_t{4}, s1), used_nc)
    );
  } else {
    return out;
  }
}

/// Final checks of a finished search state: `(u script ref)` or nil.
[[nodiscard]] AlVal xa_be_leaf_ub_search_out(auto s1, auto used_nc) {
  const auto ref = al_nth(int64_t{0}, s1);
  if ((al_nth(int64_t{3}, s1) > int64_t{0}) &&
    (xa_list_len(al_get(ref, "order")) <= xa_be_leaf_ub_max_blks()) &&
    ((!al_truthy(used_nc)) || al_truthy(xa_be_leaf_ub_r8nc_profitable_p(ref))) &&
    al_truthy(xa_be_leaf_ub_final_ok_p(ref))) {
    const auto u = xa_be_leaf_ub_mk_unpriv(ref);
    if (al_truthy(xa_be_leaf_ub_size_ok_p(u))) {
      return al_list(u, al_reverse(al_nth(int64_t{1}, s1)), ref);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) with optional packed module data `mdata`:
/// returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
/// witnesses re-derived by the validator's replay, or nil to decline cleanly.
[[nodiscard]] AlVal xa_be_leaf_unify_data(auto fn, auto cps, auto cret, auto mdata) {
  return xa_be_leaf_unify_data_opt(fn, cps, cret, mdata, true);
}

/// The unified pipeline with the untagging passes enabled only when untag-p (t, 'base or nil, as in
/// `xa-be-leaf-ub-search-data-opt`). A search whose clone the unprivileged verifier or the replay rejects is redone
/// with the base variant when it carried a loop-raw R14 step, and otherwise without untagging (the drivers likewise
/// retry when an untagged clone declines in the backend), so untagging never costs an export its leaf.
[[nodiscard]] AlVal xa_be_leaf_unify_data_opt(auto fn, auto cps, auto cret, auto mdata, auto untag_p) {
  if ((!(al_truthy(xa_be_leaf_ub_sig_p(cps, cret)))) ||
    (!(xa_list_len(xa_air_fn_params(fn)) == xa_list_len(cps))) ||
    (!al_truthy(xa_be_leaf_ub_pre_size_ok_p(fn))) ||
    (!(al_truthy(xa_be_leaf_ub_verify_air_dm_p(fn, xa_be_leaf_md_vdm(mdata), nullptr))))) {
    return nullptr;
  } else {
    const auto sr = xa_be_leaf_ub_search_data_opt(fn, cps, cret, mdata, untag_p);
    const auto pre = [&]() -> AlVal {
      if (al_truthy(sr) && al_is_pair(al_nth(int64_t{3}, sr))) {
        return xa_be_leaf_ub_shared_pre(
          fn,
          cps,
          cret,
          mdata,
          al_nth(int64_t{1}, sr),
          al_nth(int64_t{1}, al_nth(int64_t{3}, sr))
        );
      } else {
        return nullptr;
      }
    }();
    const auto r = al_if(al_truthy(sr), [&]() { return xa_be_leaf_unify_check(fn, sr, cps, cret, mdata, pre); }, [&]() { return nullptr; });
    if (al_is_pair(r)) {
      if (al_truthy(al_nth(int64_t{3}, sr))) {
        return xa_append_fast(
          r,
          al_list(xa_be_leaf_unify_check(fn, al_nth(int64_t{3}, sr), cps, cret, mdata, pre))
        );
      } else {
        return r;
      }
    } else if (al_eq(r, al_sym("bad"))) {
      return nullptr;
    } else if (al_truthy(sr) &&
      al_eq(untag_p, true) &&
      al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(int64_t{1}, sr), al_sym("r14")))) {
      return xa_be_leaf_unify_data_opt(fn, cps, cret, mdata, al_sym("base"));
    } else if (al_truthy(sr) &&
      al_truthy(untag_p) &&
      al_truthy(xa_be_leaf_ub_untag_script_p(al_nth(int64_t{1}, sr)))) {
      return xa_be_leaf_unify_data_opt(fn, cps, cret, mdata, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Shared prefix replay `(k . ref-k)` of scripts a and b: k their common prefix length and ref-k the replay of those
/// steps from fn ('fail when the prefix fails), so the loop-raw and base results each replay only their own suffix.
[[nodiscard]] AlVal xa_be_leaf_ub_shared_pre(auto fn, auto cps, auto cret, auto mdata, auto a, auto b) {
  const auto k = xa_be_leaf_ub_common_len(a, b, int64_t{0});
  return al_cons(k, xa_be_leaf_ub_replay_n(
    xa_be_leaf_rw_of_fn_ex(fn, cps, cret, xa_be_leaf_md_bigs(mdata)),
    a,
    k
  ));
}

/// Length of the common prefix of step lists a and b.
[[nodiscard]] AlVal xa_be_leaf_ub_common_len(auto a, auto b, auto k) {
  if (al_is_pair(a) && al_is_pair(b) && al_equal(al_head(a), al_head(b))) {
    return xa_be_leaf_ub_common_len(al_tail(a), al_tail(b), al_fx_add(k, int64_t{1}));
  } else {
    return k;
  }
}

/// Replay the first n steps of steps on ref: the resulting ref, or 'fail.
[[nodiscard]] AlVal xa_be_leaf_ub_replay_n(auto ref, auto steps, auto n) {
  if ((n <= int64_t{0}) || al_is_null(steps)) {
    return ref;
  } else {
    const auto r = xa_be_leaf_ub_step(ref, al_head(steps));
    if (al_eq(r, al_sym("fail"))) {
      return al_sym("fail");
    } else {
      return xa_be_leaf_ub_replay_n(r, al_tail(steps), al_fx_sub(n, int64_t{1}));
    }
  }
}

/// steps without its first n elements.
[[nodiscard]] AlVal xa_be_leaf_ub_drop(auto steps, auto n) {
  if ((n <= int64_t{0}) || al_is_null(steps)) {
    return steps;
  } else {
    return xa_be_leaf_ub_drop(al_tail(steps), al_fx_sub(n, int64_t{1}));
  }
}

/// Verify and replay one search result sr `(u script ref ...)`: `(lfn u script tags wits)`, nil when the unprivileged
/// verifier or the replay rejects it, or 'bad when only the final attribute check fails. pre is the shared prefix
/// replay of `xa-be-leaf-ub-verify-fn-ref-from` (or nil).
[[nodiscard]] AlVal xa_be_leaf_unify_check(auto fn, auto sr, auto cps, auto cret, auto mdata, auto pre) {
  const auto vref = [&]() -> AlVal {
    if (al_truthy(sr) && al_truthy(xa_be_leaf_ub_verify_air_p(al_nth(int64_t{0}, sr), true))) {
      return xa_be_leaf_ub_verify_fn_ref_from(
        fn,
        al_nth(int64_t{0}, sr),
        cps,
        cret,
        al_nth(int64_t{1}, sr),
        mdata,
        pre
      );
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(vref)) {
    return nullptr;
  } else {
    const auto u = al_nth(int64_t{0}, sr);
    const auto lfn = xa_air_mk_fn(
      xa_air_fn_name(u),
      xa_air_fn_params(u),
      xa_air_fn_rets(u),
      xa_air_fn_effects(u),
      xa_air_fn_caps(u),
      xa_air_fn_blocks(u),
      xa_air_fn_valtbl(u),
      xa_air_fn_valord(u),
      xa_air_fn_blkidx(u),
      xa_append_fast(xa_air_fn_attrs(u), al_list("no-tc", "noguard"))
    );
    if (al_truthy(xa_be_leaf_ub_attrs_delta_p(lfn, u))) {
      return al_list(
        lfn,
        u,
        al_nth(int64_t{1}, sr),
        al_get(vref, "tags"),
        xa_be_leaf_ub_wits(u, al_get(vref, "nz"))
      );
    } else {
      return al_sym("bad");
    }
  }
}

[[nodiscard]] AlVal xa_be_leaf_unify(auto fn, auto cps, auto cret) {
  return xa_be_leaf_unify_data(fn, cps, cret, nullptr);
}

/// `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
[[nodiscard]] AlVal xa_be_leaf_ub_attrs_delta_p(auto lfn, auto u) {
  return (al_equal(xa_air_fn_attrs(lfn), xa_append_fast(xa_air_fn_attrs(u), al_list("no-tc", "noguard"))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "no-tc")))) &&
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "noguard")))) &&
    al_equal(xa_air_fn_params(lfn), xa_air_fn_params(u)) &&
    al_equal(xa_air_fn_rets(lfn), xa_air_fn_rets(u)) &&
    al_eq(xa_air_fn_blocks(lfn), xa_air_fn_blocks(u)) &&
    al_equal(xa_air_fn_effects(lfn), xa_air_fn_effects(u)) &&
    al_equal(xa_air_fn_caps(lfn), xa_air_fn_caps(u)));
}

/// True when AIR function f contains a `(trap "leaf_bail")` terminator.
[[nodiscard]] AlVal xa_be_leaf_fn_has_bail_p(auto f) {
  return xa_be_leaf_fn_bail_blks(xa_air_fn_blocks(f), int64_t{0});
}

[[nodiscard]] AlVal xa_be_leaf_fn_bail_blks(auto bs, auto i) {
  if (i >= xa_air_v_nblks(bs)) {
    return nullptr;
  } else if (al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(bs, i))))) {
    return true;
  } else {
    return xa_be_leaf_fn_bail_blks(bs, al_fx_add(i, int64_t{1}));
  }
}

/// Representation tags of the C parameters in order, from the unified result's tag map.
[[nodiscard]] AlVal xa_be_leaf_ub_tag_list(auto fps, auto m) {
  return xa_be_leaf_ub_tag_list_acc(fps, m, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_ub_tag_list_acc(auto fps, auto m, auto acc) {
  if (al_is_null(fps)) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_ub_tag_list_acc(
      al_tail(fps),
      m,
      al_cons(al_get(m, xa_air_v_param_name(al_head(fps))), acc)
    );
  }
}

/// Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil. These f64 entries
/// compile one clone with no machine-level variant choice, so they use the base untagging variant.
[[nodiscard]] AlVal xa_be_leaf_unbox_air_tags(auto fn, auto params, auto ret_ty) {
  const auto r = xa_be_leaf_unify_data_opt(fn, params, ret_ty, nullptr, al_sym("base"));
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return al_cons(al_nth(int64_t{0}, r), xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), al_nth(int64_t{3}, r)));
  }
}

/// Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2) and module static data:
/// when fn contains direct module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre`
/// first, then runs Step 3-4.
[[nodiscard]] AlVal xa_be_leaf_unify_mod_data(auto fn, auto fn_map, auto cps, auto cret, auto mdata) {
  return xa_be_leaf_unify_mod_data_opt(fn, fn_map, cps, cret, mdata, true);
}

/// The same with the untagging passes enabled only when untag-p.
[[nodiscard]] AlVal xa_be_leaf_unify_mod_data_opt(auto fn, auto fn_map, auto cps, auto cret, auto mdata, auto untag_p) {
  const auto fn_pre = xa_be_leaf_splice_helpers(fn, fn_map);
  if (al_is_null(fn_pre)) {
    return nullptr;
  } else {
    return xa_be_leaf_unify_data_opt(fn_pre, cps, cret, mdata, untag_p);
  }
}

/// Backend entry of the unified clone drivers with optional helper splicing and module static data: `(lfn tags wits)` or nil.
[[nodiscard]] AlVal xa_be_leaf_unbox_air_wits_mod_data(auto fn, auto fn_map, auto params, auto ret_ty, auto mdata) {
  return xa_be_leaf_unbox_air_wits_mod_data_opt(fn, fn_map, params, ret_ty, mdata, true);
}

/// The same with the untagging passes enabled only when untag-p: `(lfn tags wits retry)`, retry non-nil when the
/// replayed script applied an untagging step (R11p, R12, R13), so a backend decline of this clone is retried without
/// them (a clone that qualifies is never compiled twice); retry is 'r9g when the script also has a guarded W2 injection
/// (R9g), the one way untagging can add a bailout and so turn a Tier-1 clone into a Tier-2 one, and 'loopraw when it
/// has a loop-raw R14 step, so the driver also compiles the base variant and keeps the better machine code.
[[nodiscard]] AlVal xa_be_leaf_unbox_air_wits_mod_data_opt(auto fn, auto fn_map, auto params, auto ret_ty, auto mdata, auto untag_p) {
  const auto r = xa_be_leaf_unify_mod_data_opt(fn, fn_map, params, ret_ty, mdata, untag_p);
  return xa_be_leaf_unbox_wits_of(fn, r);
}

/// Driver view `(lfn tags wits retry [base])` of a unified result r (nil passes through); base is the driver view of the
/// base-variant result r carries as its sixth element, when present.
[[nodiscard]] AlVal xa_be_leaf_unbox_wits_of(auto fn, auto r) {
  if (al_is_null(r)) {
    return nullptr;
  } else {
    return xa_append_fast(
      xa_be_leaf_unbox_wits_1(fn, r),
      al_if(al_is_pair(al_nth(int64_t{5}, r)), [&]() { return al_list(xa_be_leaf_unbox_wits_1(fn, al_nth(int64_t{5}, r))); }, [&]() { return nullptr; })
    );
  }
}

/// Driver view `(lfn tags wits retry)` of one unified result r.
[[nodiscard]] AlVal xa_be_leaf_unbox_wits_1(auto fn, auto r) {
  return al_list(
    al_nth(int64_t{0}, r),
    xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), al_nth(int64_t{3}, r)),
    al_nth(int64_t{4}, r),
    [&]() -> AlVal {
      if (!(al_truthy(xa_be_leaf_ub_untag_script_p(al_nth(int64_t{2}, r))))) {
        return nullptr;
      } else if (al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(int64_t{2}, r), al_sym("r14")))) {
        return al_sym("loopraw");
      } else if (al_truthy(xa_be_leaf_ub_rule_in_p(al_nth(int64_t{2}, r), al_sym("r9g")))) {
        return al_sym("r9g");
      } else {
        return true;
      }
    }()
  );
}

/// Retry marker of a driver attempt on driver view u: `('loopraw . base-view)` for a loop-raw clone (base-view the
/// precomputed base-variant view, or nil to recompute it), else u's retry (nil, t or 'r9g).
[[nodiscard]] AlVal xa_be_leaf_u_retry(auto u) {
  if (!al_is_pair(u)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{3}, u), al_sym("loopraw"))) {
    return al_cons(al_sym("loopraw"), al_nth(int64_t{4}, u));
  } else {
    return al_nth(int64_t{3}, u);
  }
}

/// True when retry marker m names a loop-raw clone.
[[nodiscard]] AlVal xa_be_leaf_loopraw_retry_p(auto m) {
  return (al_is_pair(m) && al_eq(al_head(m), al_sym("loopraw")));
}

/// Machine-level choice between a loop-raw clone a and the base-variant clone b (each `#(leaf-clone fast desc tier
/// ...)`, or a non-vector for a decline): a only when it is a clone of no higher tier whose fast body has a strictly
/// lower loop-weighted machine cost (`xa-be-leaf-mc-cost`), so the loop-raw variant never makes an export worse.
/// Target td with the test-only `"leaf-force-loopraw"` tag keeps any loop-raw clone a (live tests of rejected clones).
[[nodiscard]] AlVal xa_be_leaf_pick_loopraw_td(auto a, auto b, auto td) {
  if (al_is_vec(a) &&
    al_is_pair(td) &&
    al_truthy(xa_tgt_impl_has_p(al_nth(int64_t{7}, td), "leaf-force-loopraw"))) {
    return a;
  } else {
    return xa_be_leaf_pick_loopraw(a, b);
  }
}

[[nodiscard]] AlVal xa_be_leaf_pick_loopraw(auto a, auto b) {
  if (!al_is_vec(a)) {
    return b;
  } else if (!al_is_vec(b)) {
    return a;
  } else if ((al_at_c<3>(a) <= al_at_c<3>(b)) &&
    (xa_be_leaf_mc_cost(al_at_c<1>(a)) < xa_be_leaf_mc_cost(al_at_c<1>(b)))) {
    return a;
  } else {
    return b;
  }
}

/// Loop-weighted machine cost of a fast body (x86-64 or AArch64 instruction list): every instruction counts 1 and 16
/// inside a loop, a span from a label to a later branch back to it (labels are `(0 name)` or `(lbl name)` items).
[[nodiscard]] AlVal xa_be_leaf_mc_cost(auto is) {
  const auto v = xa_air_list_to_vec(is);
  return xa_be_leaf_mc_cost_at(
    v,
    int64_t{0},
    al_len(v),
    xa_be_leaf_mc_loops(v, int64_t{0}, al_len(v), AlMap{}, nullptr),
    int64_t{0}
  );
}

/// True when instruction x is a label item.
[[nodiscard]] AlVal xa_be_leaf_mc_lbl_p(auto x) {
  return (al_is_pair(x) &&
    (al_equal(al_head(x), int64_t{0}) || al_eq(al_head(x), al_sym("lbl"))) &&
    al_is_pair(al_tail(x)) &&
    al_is_str(al_nth(int64_t{1}, x)));
}

/// Loop spans `(start . end)` of v: a non-label item at i whose last operand names a label already seen at j < i.
[[nodiscard]] AlVal xa_be_leaf_mc_loops(auto v, auto i, auto n, auto seen, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto x = al_vec_ref(v, i);
    const auto lp = xa_be_leaf_mc_lbl_p(x);
    const auto tl = al_if((al_is_pair(x) && (!al_truthy(lp))), [&]() { return xa_be_leaf_mc_last(x); }, [&]() { return nullptr; });
    const auto j = al_if(al_is_str(tl), [&]() { return al_get(seen, tl); }, [&]() { return nullptr; });
    return xa_be_leaf_mc_loops(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      al_if(al_truthy(lp), [&]() { return al_put(seen, al_nth(int64_t{1}, x), i); }, [&]() { return seen; }),
      al_if(al_is_null(j), [&]() { return acc; }, [&]() { return al_cons(al_cons(j, i), acc); })
    );
  }
}

/// Last element of list x.
[[nodiscard]] AlVal xa_be_leaf_mc_last(auto x) {
  if (al_is_null(al_tail(x))) {
    return al_head(x);
  } else {
    return xa_be_leaf_mc_last(al_tail(x));
  }
}

/// Sum of item costs of v from i: labels 0, items inside a loop span 16, others 1.
[[nodiscard]] AlVal xa_be_leaf_mc_cost_at(auto v, auto i, auto n, auto spans, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xa_be_leaf_mc_cost_at(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      spans,
      al_fx_add(acc, [&]() -> AlVal {
        if (al_truthy(xa_be_leaf_mc_lbl_p(al_vec_ref(v, i)))) {
          return int64_t{0};
        } else if (al_truthy(xa_be_leaf_mc_in_span_p(i, spans))) {
          return int64_t{16};
        } else {
          return int64_t{1};
        }
      }())
    );
  }
}

/// True when position i lies in one of spans.
[[nodiscard]] AlVal xa_be_leaf_mc_in_span_p(auto i, auto spans) {
  if (al_is_null(spans)) {
    return nullptr;
  } else if ((i >= al_head(al_head(spans))) && (i <= al_tail(al_head(spans)))) {
    return true;
  } else {
    return xa_be_leaf_mc_in_span_p(i, al_tail(spans));
  }
}

/// True when script sc holds a step of rule.
[[nodiscard]] AlVal xa_be_leaf_ub_rule_in_p(auto sc, auto rule) {
  if (al_is_null(sc)) {
    return nullptr;
  } else if (al_eq(al_nth(int64_t{1}, al_head(sc)), rule)) {
    return true;
  } else {
    return xa_be_leaf_ub_rule_in_p(al_tail(sc), rule);
  }
}

/// True when script sc holds an R11p, R12 or R13 step.
[[nodiscard]] AlVal xa_be_leaf_ub_untag_script_p(auto sc) {
  if (al_is_null(sc)) {
    return nullptr;
  } else if (al_truthy(al_member(al_nth(int64_t{1}, al_head(sc)), sexp(al_sym("r11p"), al_sym("r12"), al_sym("r12g"), al_sym("r13"), al_sym("r14"))))) {
    return true;
  } else {
    return xa_be_leaf_ub_untag_script_p(al_tail(sc));
  }
}

/// True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
[[nodiscard]] AlVal xa_be_leaf_legacy_tags_p(auto tags) {
  if (al_is_null(tags)) {
    return true;
  } else if (al_truthy(al_member(al_head(tags), sexp("tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64")))) {
    return xa_be_leaf_legacy_tags_p(al_tail(tags));
  } else {
    return nullptr;
  }
}

/// Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
/// register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`),
/// `raw-ptr56` -> "leaf-rawptr56" (`x >> 56 == 0`, raw register); every other parameter keeps its C type.
[[nodiscard]] AlVal xa_be_leaf_entry_params(auto params, auto tags) {
  return xa_be_leaf_entry_params_acc(params, tags, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_entry_params_acc(auto params, auto tags, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto tg = al_if(al_is_pair(tags), [&]() { return al_head(tags); }, [&]() { return nullptr; });
    const auto nm = al_if(al_is_pair(al_head(params)), [&]() { return al_head(al_head(params)); }, [&]() { return "p"; });
    return xa_be_leaf_entry_params_acc(
      al_tail(params),
      al_if(al_is_pair(tags), [&]() { return al_tail(tags); }, [&]() { return nullptr; }),
      al_cons([&]() -> AlVal {
        if (al_equal(tg, "raw-u64-mod")) {
          return al_cons(nm, "leaf-raw64");
        } else if (al_equal(tg, "raw-bool")) {
          return al_cons(nm, "leaf-rawbool");
        } else if (al_equal(tg, "tagged-56-ptr")) {
          return al_cons(nm, "leaf-ptr56");
        } else if (al_equal(tg, "raw-ptr56")) {
          return al_cons(nm, "leaf-rawptr56");
        } else {
          return al_head(params);
        }
      }(), acc)
    );
  }
}

/// True when entry-packed parameter type fty holds a tagged fixnum after packing.
[[nodiscard]] AlVal xa_be_leaf_tagged_fty_p(auto fty) {
  return al_or(xa_be_x64_leaf_int_fty_p(fty), [&]() -> AlVal { return al_equal(fty, "leaf-ptr56"); });
}

/// MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
[[nodiscard]] AlVal xa_be_leaf_clone_ret_ty(auto lfn) {
  if (al_equal(xa_air_fn_rets(lfn), al_list("f64"))) {
    return "f64";
  } else {
    return "raw";
  }
}

