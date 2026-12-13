// [Alien pure view (cpp) | 220 fns, 0 structs | 39 effectful]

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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_xao_arw_qq(auto form, auto depth, auto rmap, auto lex, auto kstk);
[[nodiscard]] AlVal xa_xao_arw_ev(auto expr, auto rmap, auto lex, auto kstk);
[[nodiscard]] AlVal xa_xao_arw_co(auto val, auto kstk);
[[nodiscard]] AlVal xa_xao_append_dotted(auto xs, auto tl);
[[nodiscard]] AlVal xa_xao_rev_dotted(auto rxs, auto acc);
[[nodiscard]] AlVal xa_xao_unit_defines_mod_p(auto forms, auto mnm);
[[nodiscard]] AlVal xa_xao_arw_mac_list(auto ms, auto uid, auto rmap, auto acc);
[[nodiscard]] AlVal xa_xao_unit_has_unqual_import_stk(auto stk);
[[nodiscard]] AlVal xa_xao_imp_has_as_p(auto opts);
[[nodiscard]] AlVal xa_xao_index_mac_map(auto tmacs, auto acc);
[[nodiscard]] AlVal xa_xao_seed_mac_syms(auto tmacs, auto hmap, auto tmap, auto acc);
[[nodiscard]] AlVal xa_xao_reach_all_ext(auto todo, auto hmap, auto tmap, auto mmap, auto vseen, auto tseen, auto mseen, auto facc, auto ext, auto rmap);
[[nodiscard]] AlVal xa_xao_reach_all(auto todo, auto hmap, auto tmap, auto mmap, auto vseen, auto tseen, auto mseen, auto facc);
[[nodiscard]] AlVal xa_xao_macgen_set(auto tmacs, auto acc);
[[nodiscard]] AlVal xa_xao_strip_tags(auto tforms, auto acc);
[[nodiscard]] AlVal xa_xao_collect_pub_aliases(auto helpers, auto pub_raw, auto seen, auto acc);
[[nodiscard]] AlVal xa_xao_macro_prelude_with_types(auto units, auto outer_types, auto outer_mods);
[[nodiscard]] AlVal xa_xao_parse_unit_srcs_seq(auto srcs, auto acc);
[[nodiscard]] AlVal xa_xao_alias_names_set(auto aliases, auto acc);
[[nodiscard]] AlVal xa_xao_after_sep(auto forms);
[[nodiscard]] AlVal xa_xao_is_mangled_helper_p(auto f);
[[nodiscard]] AlVal xa_xao_alias_hit_p(auto hit);
[[nodiscard]] AlVal xa_xao_collect_mac_type_ext_refs(auto tmacs, auto hmap, auto tmap, auto acc);
[[nodiscard]] AlVal xa_air_add_def_lbls_loop(auto defs, auto sigs, auto m);
[[nodiscard]] AlVal xa_air_prep_cmod_tc(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto no_std_hooks_p, auto tc_mode, auto pre_p);
[[nodiscard]] AlVal xa_air_prep_cmod_core(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto no_std_hooks_p, auto tc_mode, auto pre_p, auto allow_stash, auto mt_opts);
[[nodiscard]] AlVal xa_air_prep_cmod_canon_tail(auto mod1c, auto mres0, auto o2);
[[nodiscard]] AlVal xa_air_prep_cmod_head(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto no_std_hooks_p, auto tc_mode, auto pre_p, auto allow_stash, auto mt_opts);
[[nodiscard]] AlVal xa_air_mt_std_roots(auto mt_opts, auto mod, auto std_roots);
[[nodiscard]] AlVal xa_air_prep_cmod_tail(auto mod1c, auto mres0, auto o2, auto pre_done, auto defer_gtyp);
[[nodiscard]] AlVal xa_air_lam_owner(auto fname);
[[nodiscard]] AlVal xa_air_lam_pair_p(auto e);
[[nodiscard]] AlVal xa_dump_air_a64_write(auto out_path, auto chunks);
[[nodiscard]] AlVal xa_dump_air_a64_append(auto out_path, auto chunks);
[[nodiscard]] AlVal xa_w13_st_fn_attrs(auto variant);
[[nodiscard]] AlVal xa_w13_st_ret_line(auto variant);
[[nodiscard]] AlVal xa_w13_st_ops_ok_p(auto ops);
[[nodiscard]] AlVal xa_w13_st_all_p(auto fs, auto want);
[[nodiscard]] bool xa_w13_st_has_p(std::string s, std::string needle);
[[nodiscard]] AlVal xa_w13_st_layout_checks(auto bad);
[[nodiscard]] AlVal xa_w13_st_hook_checks(auto bad);
[[nodiscard]] AlVal xa_w13_st_cflags_checks(auto bad);
[[nodiscard]] AlVal xa_w13_st_nils(auto n, auto acc);
[[nodiscard]] AlVal xa_air_shake_seed2_u(auto names1, auto names2, auto tops, auto funs, AlMap vis, auto work, int64_t stop_at);
[[nodiscard]] AlVal xa_air_shake_bfs_u(auto work, auto funs, AlMap vis, AlMap seen, int64_t stop_at);
[[nodiscard]] AlVal xa_air_shake_finish_u(auto mod, auto roots, auto std_roots);

/// Record `<mod>/<sym>` entries from a module `(export ...)` clause into the unit's exported-symbol AVL set.
[[nodiscard]] AlVal xa_xao_add_mod_exps(auto mname, auto syms, auto acc) {
  if (al_is_null(al_is_pair(syms))) {
    return acc;
  } else {
    const auto s = al_head(syms);
    if (al_is_sym(s)) {
      return xa_xao_add_mod_exps(
        mname,
        al_tail(syms),
        xa_avl_put(al_cat(mname, al_cat("/", al_string_downcase(al_str(s)))), true, acc)
      );
    } else {
      return xa_xao_add_mod_exps(mname, al_tail(syms), acc);
    }
  }
}

/// Scan a `(module <name> ...)` body for `(export ...)` clauses to determine which macros are exported.
[[nodiscard]] AlVal xa_xao_scan_mod_exps(auto mname, auto body, auto acc) {
  if (al_is_null(al_is_pair(body))) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "export")) {
      return xa_xao_scan_mod_exps(mname, al_tail(body), xa_xao_add_mod_exps(mname, al_tail(f), acc));
    } else {
      return xa_xao_scan_mod_exps(mname, al_tail(body), acc);
    }
  }
}

/// Collect all exported `<mod>/<sym>` names across every `(module ...)` block in a compilation unit.
[[nodiscard]] AlVal xa_xao_unit_mod_exports(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      return xa_xao_unit_mod_exports(
        al_tail(forms),
        xa_xao_scan_mod_exps(
          al_string_downcase(al_str(al_nth(int64_t{1}, f))),
          al_tail(al_tail(f)),
          acc
        )
      );
    } else {
      return xa_xao_unit_mod_exports(al_tail(forms), acc);
    }
  }
}

/// Build the per-unit mangling map (`name -> __xam_p<uid>_<name>`) for pure private helpers (`def-`/`defun-local`).
[[nodiscard]] AlVal xa_xao_collect_priv_rmap(auto forms, auto uid, auto rmap) {
  if (al_is_null(al_is_pair(forms))) {
    return rmap;
  } else {
    const auto f = al_head(forms);
    const auto fn = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_truthy(xa_proper_list_p(f)) &&
        al_is_sym(al_head(f)) &&
        (xa_list_len(f) >= int64_t{4})) {
        return xa_def_hdr_name(al_nth(int64_t{1}, f));
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(fn)) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "def-") || al_equal(hn, "defun-local")) {
        const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
        const auto nm = al_string_downcase(al_str(fn));
        if (al_truthy(al_nth(int64_t{2}, sig))) {
          return xa_xao_collect_priv_rmap(al_tail(forms), uid, rmap);
        } else {
          const auto mangled = al_sym(al_cat("__xam_p", al_cat(al_str(uid), al_cat("_", nm))));
          return xa_xao_collect_priv_rmap(al_tail(forms), uid, xa_avl_put(nm, mangled, rmap));
        }
      } else {
        return xa_xao_collect_priv_rmap(al_tail(forms), uid, rmap);
      }
    } else {
      return xa_xao_collect_priv_rmap(al_tail(forms), uid, rmap);
    }
  }
}

/// CPS helper alpha-renaming elements of a proper or dotted list during cross-unit XAO macro prelude mangling.
[[nodiscard]] AlVal xa_xao_arw_list(auto xs, auto rmap, auto lex, auto kstk) {
  if (al_is_null(xs)) {
    return xa_xao_arw_co(nullptr, kstk);
  } else if (al_is_pair(xs)) {
    return xa_xao_arw_ev(
      al_head(xs),
      rmap,
      lex,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), rmap, lex), kstk)
    );
  } else {
    return xa_xao_arw_ev(xs, rmap, lex, kstk);
  }
}

/// Element-by-element XAO alpha-renamer for `__xa_vec_lit` inside quasiquote templates.
[[nodiscard]] AlVal xa_xao_arw_qq_vec(auto xs, auto depth, auto rmap, auto lex, auto kstk) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_xao_arw_co(xs, kstk);
  } else {
    return xa_xao_arw_qq(
      al_head(xs),
      depth,
      rmap,
      lex,
      al_cons(al_list(int64_t{14}, al_tail(xs), depth, rmap, lex), kstk)
    );
  }
}

/// CPS helper alpha-renaming only unquoted expressions inside `quasiquote` templates for XAO macro preludes.
[[nodiscard]] AlVal xa_xao_arw_qq(auto form, auto depth, auto rmap, auto lex, auto kstk) {
  if (al_is_null(al_is_pair(form))) {
    return xa_xao_arw_co(form, kstk);
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
      return xa_xao_arw_qq_vec(tl, depth, rmap, lex, al_cons(al_list(int64_t{4}, hd), kstk));
    } else if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
        al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      if (al_equal(depth, int64_t{0})) {
        return xa_xao_arw_ev(al_head(tl), rmap, lex, al_cons(al_list(int64_t{5}, hd), kstk));
      } else {
        return xa_xao_arw_qq(
          al_head(tl),
          (depth - int64_t{1}),
          rmap,
          lex,
          al_cons(al_list(int64_t{5}, hd), kstk)
        );
      }
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
      al_is_pair(tl) &&
      al_is_null(al_tail(tl))) {
      return xa_xao_arw_qq(
        al_head(tl),
        (depth + int64_t{1}),
        rmap,
        lex,
        al_cons(al_list(int64_t{5}, hd), kstk)
      );
    } else {
      return xa_xao_arw_qq(
        hd,
        depth,
        rmap,
        lex,
        al_cons(al_list(int64_t{3}, tl, depth, rmap, lex), kstk)
      );
    }
  }
}

/// CPS helper alpha-renaming `let`/`let*`/`par-let` binding RHSs and bodies while respecting lexical shadowing.
[[nodiscard]] AlVal xa_xao_arw_let_step(auto hd, auto nd, auto td, auto body, auto blex, auto is_st, auto olex, auto rmap, auto kstk) {
  if (al_is_null(td)) {
    return xa_xao_arw_list(
      body,
      rmap,
      blex,
      al_cons(al_list(int64_t{1}, al_list(hd, al_reverse(nd))), kstk)
    );
  } else {
    const auto b0 = al_head(td);
    const auto nlex = al_if(al_truthy(is_st), [&]() { return blex; }, [&]() { return olex; });
    if (al_is_pair(b0) && al_is_pair(al_tail(b0)) && al_is_null(al_tail(al_tail(b0)))) {
      return xa_xao_arw_ev(
        al_nth(int64_t{1}, b0),
        rmap,
        nlex,
        al_cons(al_list(
          int64_t{2},
          hd,
          nd,
          al_tail(td),
          body,
          al_head(b0),
          xa_umac_bind_one_avl(al_head(b0), blex),
          is_st,
          olex,
          rmap
        ), kstk)
      );
    } else if (al_is_pair(b0) && al_is_null(al_tail(b0))) {
      return xa_xao_arw_let_step(
        hd,
        al_cons(b0, nd),
        al_tail(td),
        body,
        xa_umac_bind_one_avl(al_head(b0), blex),
        is_st,
        olex,
        rmap,
        kstk
      );
    } else if (al_is_sym(b0)) {
      return xa_xao_arw_let_step(
        hd,
        al_cons(b0, nd),
        al_tail(td),
        body,
        xa_umac_bind_one_avl(b0, blex),
        is_st,
        olex,
        rmap,
        kstk
      );
    } else {
      return xa_xao_arw_list(
        body,
        rmap,
        blex,
        al_cons(al_list(int64_t{1}, al_list(hd, xa_append_fast(al_reverse(nd), td))), kstk)
      );
    }
  }
}

/// CPS helper alpha-renaming `case` clause bodies while leaving datum heads untouched.
[[nodiscard]] AlVal xa_xao_arw_case(auto cls, auto rmap, auto lex, auto kstk) {
  if (al_is_null(al_is_pair(cls))) {
    return xa_xao_arw_co(cls, kstk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xa_xao_arw_list(
        al_tail(cl),
        rmap,
        lex,
        al_cons(al_list(int64_t{6}, nullptr, al_tail(cls), al_head(cl), rmap, lex), kstk)
      );
    } else {
      return xa_xao_arw_co(cls, kstk);
    }
  }
}

/// CPS helper alpha-renaming `match`/`recv-match` clauses while shadowing pattern-bound variables.
[[nodiscard]] AlVal xa_xao_arw_match_cl(auto cl, auto done, auto rest, auto isrecv, auto rmap, auto lex, auto kstk) {
  if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
    return xa_xao_arw_co(cl, al_cons(al_list(int64_t{8}, done, rest, isrecv, rmap, lex), kstk));
  } else {
    const auto pat = al_head(cl);
    const auto crem = al_tail(cl);
    if (al_truthy(isrecv) &&
      al_is_pair(pat) &&
      al_is_sym(al_head(pat)) &&
      al_equal(al_string_downcase(al_str(al_head(pat))), ":after") &&
      al_is_pair(al_tail(pat))) {
      return xa_xao_arw_ev(
        al_nth(int64_t{1}, pat),
        rmap,
        lex,
        al_cons(al_list(int64_t{9}, done, rest, al_head(pat), crem, isrecv, rmap, lex), kstk)
      );
    } else {
      const auto nlex = xa_umac_clause_pat_lex_avl(pat, lex);
      return xa_xao_arw_list(
        crem,
        rmap,
        nlex,
        al_cons(al_list(int64_t{7}, done, rest, pat, isrecv, rmap, lex), kstk)
      );
    }
  }
}

/// CPS-style AST alpha-renamer substituting unit-mangled `__xam_p<uid>_<name>` helper names across macro/helper bodies.
[[nodiscard]] AlVal xa_xao_arw_ev(auto expr, auto rmap, auto lex, auto kstk) {
  if (al_is_sym(expr)) {
    const auto sn = al_string_downcase(al_str(expr));
    if (al_is_null(xa_avl_get(sn, lex))) {
      const auto hit = xa_avl_get(sn, rmap);
      return xa_xao_arw_co(
        al_if(al_is_null(hit), [&]() { return expr; }, [&]() { return al_tail(hit); }),
        kstk
      );
    } else {
      return xa_xao_arw_co(expr, kstk);
    }
  } else if (al_is_null(al_is_pair(expr))) {
    return xa_xao_arw_co(expr, kstk);
  } else if (al_is_null(al_is_sym(al_head(expr)))) {
    return xa_xao_arw_list(expr, rmap, lex, kstk);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto hn = al_string_downcase(al_str(al_head(expr)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xa_xao_arw_co(expr, kstk);
    } else if (al_equal(hn, "quasiquote") && al_is_pair(args) && al_is_null(al_tail(args))) {
      return xa_xao_arw_qq(
        al_head(args),
        int64_t{0},
        rmap,
        lex,
        al_cons(al_list(int64_t{5}, hd), kstk)
      );
    } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) &&
      al_is_pair(args)) {
      if (al_is_pair(al_head(args))) {
        return xa_xao_arw_let_step(
          hd,
          nullptr,
          al_head(args),
          al_tail(args),
          lex,
          al_equal(hn, "let*"),
          lex,
          rmap,
          kstk
        );
      } else {
        return xa_xao_arw_list(
          al_tail(args),
          rmap,
          lex,
          al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk)
        );
      }
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto nlex = xa_umac_bind_ps_avl(al_head(args), lex);
      return xa_xao_arw_ev(
        al_nth(int64_t{1}, args),
        rmap,
        lex,
        al_cons(al_list(int64_t{10}, hd, al_head(args), al_tail(al_tail(args)), rmap, nlex), kstk)
      );
    } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
      const auto nlex = xa_umac_bind_ps_avl(al_head(args), lex);
      return xa_xao_arw_list(
        al_tail(args),
        rmap,
        nlex,
        al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk)
      );
    } else if (al_equal(hn, "case") && al_is_pair(args)) {
      return xa_xao_arw_ev(
        al_head(args),
        rmap,
        lex,
        al_cons(al_list(int64_t{11}, hd, al_tail(args), rmap, lex), kstk)
      );
    } else if (al_equal(hn, "match") && al_is_pair(args)) {
      return xa_xao_arw_ev(
        al_head(args),
        rmap,
        lex,
        al_cons(al_list(int64_t{12}, hd, al_tail(args), rmap, lex), kstk)
      );
    } else if (al_equal(hn, "recv-match")) {
      if (al_is_pair(args)) {
        return xa_xao_arw_match_cl(
          al_head(args),
          nullptr,
          al_tail(args),
          true,
          rmap,
          lex,
          al_cons(al_list(int64_t{1}, al_list(hd)), kstk)
        );
      } else {
        return xa_xao_arw_co(expr, kstk);
      }
    } else {
      const auto hit = al_if(al_is_null(xa_avl_get(hn, lex)), [&]() { return xa_avl_get(hn, rmap); }, [&]() { return nullptr; });
      const auto nhd = al_if(al_is_null(hit), [&]() { return hd; }, [&]() { return al_tail(hit); });
      return xa_xao_arw_list(args, rmap, lex, al_cons(al_list(int64_t{1}, al_list(nhd)), kstk));
    }
  }
}

/// Continuation dispatcher for the CPS XAO macro-prelude alpha-renamer.
[[nodiscard]] AlVal xa_xao_arw_co(auto val, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (al_equal(k, int64_t{0})) {
      const auto nd = al_cons(val, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_xao_arw_co(al_reverse(nd), rem);
      } else if (al_is_pair(td)) {
        return xa_xao_arw_ev(
          al_head(td),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_cons(al_list(int64_t{0}, nd, al_tail(td), al_nth(int64_t{3}, fr), al_nth(int64_t{4}, fr)), rem)
        );
      } else {
        return xa_xao_arw_ev(
          td,
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_cons(al_list(int64_t{13}, al_reverse(nd)), rem)
        );
      }
    } else if (al_equal(k, int64_t{1})) {
      return xa_xao_arw_co(xa_append_fast(al_nth(int64_t{1}, fr), val), rem);
    } else if (al_equal(k, int64_t{2})) {
      return xa_xao_arw_let_step(
        al_nth(int64_t{1}, fr),
        al_cons(al_list(al_nth(int64_t{5}, fr), val), al_nth(int64_t{2}, fr)),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{6}, fr),
        al_nth(int64_t{7}, fr),
        al_nth(int64_t{8}, fr),
        al_nth(int64_t{9}, fr),
        rem
      );
    } else if (al_equal(k, int64_t{3})) {
      return xa_xao_arw_qq(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_cons(al_list(int64_t{4}, val), rem)
      );
    } else if (al_equal(k, int64_t{4})) {
      return xa_xao_arw_co(al_cons(al_nth(int64_t{1}, fr), val), rem);
    } else if (al_equal(k, int64_t{5})) {
      return xa_xao_arw_co(al_list(al_nth(int64_t{1}, fr), val), rem);
    } else if (al_equal(k, int64_t{6})) {
      const auto nd = al_cons(al_cons(al_nth(int64_t{3}, fr), val), al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(al_is_pair(td))) {
        return xa_xao_arw_co(al_reverse(nd), rem);
      } else {
        const auto cl = al_head(td);
        if (al_is_pair(cl)) {
          return xa_xao_arw_list(
            al_tail(cl),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr),
            al_cons(al_list(
              int64_t{6},
              nd,
              al_tail(td),
              al_head(cl),
              al_nth(int64_t{4}, fr),
              al_nth(int64_t{5}, fr)
            ), rem)
          );
        } else {
          return xa_xao_arw_co(xa_append_fast(al_reverse(nd), td), rem);
        }
      }
    } else if (al_equal(k, int64_t{7})) {
      const auto nd = al_cons(al_cons(al_nth(int64_t{3}, fr), val), al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(al_is_pair(td))) {
        return xa_xao_arw_co(al_reverse(nd), rem);
      } else {
        return xa_xao_arw_match_cl(
          al_head(td),
          nd,
          al_tail(td),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          rem
        );
      }
    } else if (al_equal(k, int64_t{8})) {
      const auto nd = al_cons(val, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(al_is_pair(td))) {
        return xa_xao_arw_co(al_reverse(nd), rem);
      } else {
        return xa_xao_arw_match_cl(
          al_head(td),
          nd,
          al_tail(td),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          rem
        );
      }
    } else if (al_equal(k, int64_t{9})) {
      return xa_xao_arw_list(
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{6}, fr),
        al_nth(int64_t{7}, fr),
        al_cons(al_list(
          int64_t{7},
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{2}, fr),
          al_list(al_nth(int64_t{3}, fr), val),
          al_nth(int64_t{5}, fr),
          al_nth(int64_t{6}, fr),
          al_nth(int64_t{7}, fr)
        ), rem)
      );
    } else if (al_equal(k, int64_t{10})) {
      return xa_xao_arw_list(
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_nth(int64_t{5}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val)), rem)
      );
    } else if (al_equal(k, int64_t{11})) {
      return xa_xao_arw_case(
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem)
      );
    } else if (al_equal(k, int64_t{12})) {
      const auto cls = al_nth(int64_t{2}, fr);
      if (al_is_pair(cls)) {
        return xa_xao_arw_match_cl(
          al_head(cls),
          nullptr,
          al_tail(cls),
          nullptr,
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr),
          al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem)
        );
      } else {
        return xa_xao_arw_co(al_list(al_nth(int64_t{1}, fr), val), rem);
      }
    } else if (al_equal(k, int64_t{14})) {
      return xa_xao_arw_qq_vec(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        al_cons(al_list(int64_t{4}, val), rem)
      );
    } else {
      return xa_xao_arw_co(xa_xao_append_dotted(al_nth(int64_t{1}, fr), val), rem);
    }
  }
}

/// Prepend a proper list prefix onto an arbitrary (possibly dotted) tail.
[[nodiscard]] AlVal xa_xao_append_dotted(auto xs, auto tl) {
  return xa_xao_rev_dotted(al_reverse(xs), tl);
}

/// Tail-recursive helper reversing a prefix onto a possibly improper tail.
[[nodiscard]] AlVal xa_xao_rev_dotted(auto rxs, auto acc) {
  if (al_is_null(rxs)) {
    return acc;
  } else {
    return xa_xao_rev_dotted(al_tail(rxs), al_cons(al_head(rxs), acc));
  }
}

/// Alpha-rename a sequence of expressions under a unit's mangling map and lexical scope.
[[nodiscard]] AlVal xa_xao_arw_exprs(auto exprs, auto rmap, auto lex, auto acc) {
  if (al_is_null(exprs)) {
    return al_reverse(acc);
  } else {
    return xa_xao_arw_exprs(
      al_tail(exprs),
      rmap,
      lex,
      al_cons(xa_xao_arw_ev(al_head(exprs), rmap, lex, nullptr), acc)
    );
  }
}

/// Alpha-rename refinement-predicate expressions inside a parameter list while preserving dotted tails.
[[nodiscard]] AlVal xa_xao_arw_params_loop(auto ps, auto rmap, auto lex, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    if (al_is_null(ps)) {
      return al_reverse(acc);
    } else {
      return xa_xao_append_dotted(al_reverse(acc), ps);
    }
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
      const auto np = al_list(
        al_head(p),
        al_nth(int64_t{1}, p),
        xa_xao_arw_ev(al_nth(int64_t{2}, p), rmap, lex, nullptr)
      );
      return xa_xao_arw_params_loop(al_tail(ps), rmap, lex, al_cons(np, acc));
    } else {
      return xa_xao_arw_params_loop(al_tail(ps), rmap, lex, al_cons(p, acc));
    }
  }
}

/// Alpha-rename a return-type refinement predicate (with `result` shadowed).
[[nodiscard]] AlVal xa_xao_arw_ret(auto rt, auto rmap, auto lex) {
  if (al_truthy(xa_umac_ret_ref_p(rt))) {
    return al_list(
      al_head(rt),
      xa_xao_arw_ev(al_nth(int64_t{1}, rt), rmap, xa_avl_put("result", true, lex), nullptr)
    );
  } else {
    return rt;
  }
}

/// Rewrite a unit helper function definition to its mangled `__xam_p<uid>_<name>` symbol and alpha-rename its body.
[[nodiscard]] AlVal xa_xao_arw_def_form(auto f, auto rmap) {
  if (al_is_null(rmap)) {
    return f;
  } else {
    const auto hdr = al_nth(int64_t{1}, f);
    const auto fn = xa_def_hdr_name(hdr);
    const auto nm = al_string_downcase(al_str(fn));
    const auto hit = xa_avl_get(nm, rmap);
    const auto out_hd = al_if(al_is_null(hit), [&]() { return al_head(f); }, [&]() { return al_sym("def"); });
    const auto out_hdr = [&]() -> AlVal {
      if (al_is_null(hit)) {
        return hdr;
      } else if (al_is_pair(hdr)) {
        return al_cons(al_tail(hit), al_tail(hdr));
      } else {
        return al_tail(hit);
      }
    }();
    const auto ps = al_nth(int64_t{2}, f);
    const auto lex = xa_umac_bind_ps_avl(ps, nullptr);
    const auto nps = xa_xao_arw_params_loop(ps, rmap, lex, nullptr);
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
    const auto nret = al_if(al_truthy(al_head(sig)), [&]() { return xa_xao_arw_ret(al_nth(int64_t{1}, sig), rmap, lex); }, [&]() { return nullptr; });
    const auto nbody = xa_xao_arw_exprs(al_nth(int64_t{4}, sig), rmap, lex, nullptr);
    const auto withcap = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(al_nth(int64_t{3}, sig), nbody); }, [&]() { return nbody; });
    const auto nrest = al_if(al_truthy(al_head(sig)), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
    return al_cons(out_hd, al_cons(out_hdr, al_cons(nps, nrest)));
  }
}

/// Alpha-rename a `defmacro` body so references to unit helpers target their mangled prelude copies.
[[nodiscard]] AlVal xa_xao_arw_mac_form(auto mf, auto rmap) {
  if (al_is_null(rmap)) {
    return mf;
  } else {
    const auto ps = al_nth(int64_t{2}, mf);
    const auto lex = xa_umac_bind_ps_avl(ps, nullptr);
    const auto nbody = xa_xao_arw_exprs(al_tail(al_tail(al_tail(mf))), rmap, lex, nullptr);
    return al_cons(al_sym("defmacro"), al_cons(al_nth(int64_t{1}, mf), al_cons(ps, nbody)));
  }
}

/// Check whether a `defmacro` is globally visible (top-level or explicitly exported from its `module`).
[[nodiscard]] AlVal xa_xao_mac_exported_p(auto mf, auto mod_exps) {
  const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
  const auto sl = al_string_find(mnm, "/", int64_t{0});
  if (sl < int64_t{0}) {
    return true;
  } else {
    return (!(al_is_null(xa_avl_get(mnm, mod_exps))));
  }
}

/// Build the mangling map (`name -> __xam_p<uid>_<name>`) for pure public functions across XAO units.
[[nodiscard]] AlVal xa_xao_collect_pub_rmap(auto forms, auto uid, auto rmap) {
  if (al_is_null(al_is_pair(forms))) {
    return rmap;
  } else {
    const auto f = al_head(forms);
    const auto fn = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_truthy(xa_proper_list_p(f)) &&
        al_is_sym(al_head(f)) &&
        (xa_list_len(f) >= int64_t{4})) {
        return xa_def_hdr_name(al_nth(int64_t{1}, f));
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(fn)) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "def") || al_equal(hn, "defun")) {
        const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
        const auto nm = al_string_downcase(al_str(fn));
        if (al_truthy(al_nth(int64_t{2}, sig))) {
          return xa_xao_collect_pub_rmap(al_tail(forms), uid, rmap);
        } else {
          const auto mangled = al_sym(al_cat("__xam_p", al_cat(al_str(uid), al_cat("_", nm))));
          return xa_xao_collect_pub_rmap(al_tail(forms), uid, xa_avl_put(nm, mangled, rmap));
        }
      } else {
        return xa_xao_collect_pub_rmap(al_tail(forms), uid, rmap);
      }
    } else {
      return xa_xao_collect_pub_rmap(al_tail(forms), uid, rmap);
    }
  }
}

/// Copy entries for `ks` from one AVL map into another.
[[nodiscard]] AlVal xa_xao_merge_avl_keys(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    const auto hit = xa_avl_get(k, src);
    return xa_xao_merge_avl_keys(
      al_tail(ks),
      src,
      al_if(al_is_null(hit), [&]() { return dst; }, [&]() { return xa_avl_put(k, al_tail(hit), dst); })
    );
  }
}

/// Overlay a unit's private mangling map on top of the shared public mangling map.
[[nodiscard]] AlVal xa_xao_merge_avl(auto over, auto base) {
  if (al_is_null(over)) {
    return base;
  } else {
    return xa_xao_merge_avl_keys(xa_avl_keys_stk(al_list(over), nullptr), over, base);
  }
}

/// Partition a unit's forms into module-private macros, exported macros, and non-macro forms.
[[nodiscard]] AlVal xa_xao_split_unit_macs(auto forms, auto mod_exps, auto priv_macs, auto exp_macs, auto other_forms) {
  if (al_is_null(forms)) {
    return al_list(al_reverse(priv_macs), al_reverse(exp_macs), al_reverse(other_forms));
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f)) &&
      al_truthy(xa_proper_list_p(f)) &&
      (xa_list_len(f) >= int64_t{4}) &&
      al_is_sym(al_nth(int64_t{1}, f))) {
      if (al_truthy(xa_xao_mac_exported_p(f, mod_exps))) {
        return xa_xao_split_unit_macs(
          al_tail(forms),
          mod_exps,
          priv_macs,
          al_cons(f, exp_macs),
          other_forms
        );
      } else {
        return xa_xao_split_unit_macs(
          al_tail(forms),
          mod_exps,
          al_cons(f, priv_macs),
          exp_macs,
          other_forms
        );
      }
    } else {
      return xa_xao_split_unit_macs(
        al_tail(forms),
        mod_exps,
        priv_macs,
        exp_macs,
        al_cons(f, other_forms)
      );
    }
  }
}

/// Filter a form list down to `defmacro` forms whose names appear in `mset`.
[[nodiscard]] AlVal xa_xao_pick_mset_macs(auto forms, auto mset, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f)) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      (!(al_is_null(xa_avl_get(al_string_downcase(al_str(al_nth(int64_t{1}, f))), mset))))) {
      return xa_xao_pick_mset_macs(al_tail(forms), mset, al_cons(f, acc));
    } else {
      return xa_xao_pick_mset_macs(al_tail(forms), mset, acc);
    }
  }
}

/// Iteratively expand a fixed subset (`base-mset`) of macros in sandbox waves until none of them remain active.
// effects: !jit
[[nodiscard]] AlVal xa_xao_run_base_waves(auto forms, auto base_mset, auto start_id, auto pass_num, auto allow_pre, auto left) {
  const auto act_macs = xa_xao_pick_mset_macs(forms, base_mset, nullptr);
  if (al_is_null(act_macs)) {
    return al_cons(true, forms);
  } else if (pass_num >= int64_t{16}) {
    return al_cons(nullptr, "Macro expansion meta-pass limit exceeded (max 16)");
  } else {
    const auto col = xa_umac_collect_macros(act_macs, nullptr, nullptr);
    const auto all_mset = al_head(col);
    const auto macs = al_tail(col);
    const auto hm = xa_umac_index_helpers_in(forms, nullptr, nullptr, allow_pre);
    const auto sp = xa_umac_split_ready(
      macs,
      all_mset,
      al_head(hm),
      al_tail(hm),
      nullptr,
      nullptr,
      al_cons(nullptr, nullptr),
      nullptr
    );
    const auto ready = al_nth(int64_t{0}, sp);
    const auto helpers = al_nth(int64_t{2}, sp);
    if (al_is_null(ready)) {
      return al_cons(nullptr, "Macro dependency cycle: no defmacro can compile without expanding another active defmacro");
    } else {
      [[maybe_unused]] const auto _xchk1 = xa_umac_chk_no_xam_in(ready, allow_pre);
      [[maybe_unused]] const auto _xchk2 = xa_umac_chk_no_xam_in(helpers, allow_pre);
      const auto pm_info = xa_mod_find_privmeta(forms, nullptr, nullptr, nullptr, nullptr);
      const auto privmap = al_nth(int64_t{1}, pm_info);
      const auto hasauth = al_nth(int64_t{2}, pm_info);
      const auto authcounts = al_if(al_truthy(hasauth), [&]() { return al_nth(int64_t{3}, pm_info); }, [&]() { return nullptr; });
      const auto pre_mset = al_if(al_truthy(allow_pre), [&]() { return xa_xao_before_sep_macs(forms, nullptr); }, [&]() { return nullptr; });
      const auto cr_macs = xa_umac_compile_ready(
        ready,
        int64_t{0},
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        privmap,
        hasauth,
        authcounts,
        pre_mset,
        nullptr,
        xa_umac_mres_table(forms, ready, pre_mset)
      );
      const auto mac_fns = al_head(cr_macs);
      const auto forms2 = al_if(al_truthy(hasauth), [&]() { return xa_mod_update_privmeta(forms, al_tail(cr_macs), nullptr); }, [&]() { return forms; });
      const auto walker = xa_std_parse_lisp(xa_umac_walker_src());
      const auto bundle = xa_append_fast(helpers, xa_append_fast(mac_fns, walker));
      const auto rset = xa_umac_ready_set(ready, nullptr);
      const auto part = xa_umac_partition(forms2, rset, int64_t{0}, nullptr, nullptr);
      const auto smgs = xa_umac_mg_uniq_loop(al_list(forms), nullptr, nullptr);
      const auto bres = xa_umac_exec_batches(
        bundle,
        al_tail(part),
        start_id,
        int64_t{0},
        nullptr,
        true,
        int64_t{512},
        left,
        rset,
        smgs
      );
      if (al_is_null(al_head(bres))) {
        return bres;
      } else {
        const auto bo = al_tail(bres);
        const auto nforms = xa_umac_splice_skel(al_head(part), al_nth(int64_t{0}, bo), nullptr);
        const auto nid = al_nth(int64_t{1}, bo);
        return xa_xao_run_base_waves(
          nforms,
          base_mset,
          nid,
          (pass_num + int64_t{1}),
          allow_pre,
          al_nth(int64_t{3}, bo)
        );
      }
    }
  }
}

/// Expand module-private macros inside their defining XAO unit with optional sibling pure helpers (`sib-forms`) bound.
// effects: !jit
[[nodiscard]] AlVal xa_xao_expand_priv_mod_macs_with(auto um, auto mod_exps, auto sib_forms) {
  const auto sp = xa_xao_split_unit_macs(um, mod_exps, nullptr, nullptr, nullptr);
  const auto pmacs = al_nth(int64_t{0}, sp);
  const auto emacs = al_nth(int64_t{1}, sp);
  const auto others = al_nth(int64_t{2}, sp);
  if (al_is_null(pmacs)) {
    return um;
  } else {
    const auto pmset = al_head(xa_umac_collect_macros(pmacs, nullptr, nullptr));
    if (al_is_null(al_or(
      xa_umac_mentions_any(emacs, pmset),
      [&]() -> AlVal {
        return xa_umac_mentions_any(others, pmset);
      }
    ))) {
      return um;
    } else {
      const auto start_id = (xa_umac_max_mg_loop(al_list(sib_forms, um), int64_t{0}) + int64_t{1});
      const auto pre = al_if(al_is_null(sib_forms), [&]() { return pmacs; }, [&]() { return xa_append_fast(sib_forms, pmacs); });
      const auto comb = xa_append_fast(
        pre,
        al_cons(al_list(al_sym("__xa_xao_unit_sep__")), xa_append_fast(others, emacs))
      );
      const auto res = xa_xao_run_base_waves(
        comb,
        pmset,
        start_id,
        int64_t{0},
        (!al_is_null(sib_forms)),
        xa_umac_total_fuel()
      );
      if (al_is_null(al_head(res))) {
        throw std::runtime_error(al_str(al_cat("Macro expansion error: ", al_tail(res))));
      } else {
        const auto new_after = xa_xao_after_sep(al_tail(res));
        return xa_append_fast(pmacs, new_after);
      }
    }
  }
}

/// Expand module-private macros inside their defining XAO unit before exporting the unit's macros to sibling units.
// effects: !jit
[[nodiscard]] AlVal xa_xao_expand_priv_mod_macs(auto um, auto mod_exps) {
  return xa_xao_expand_priv_mod_macs_with(um, mod_exps, nullptr);
}

/// Index one XAO unit's mangled `def`/`struct`/`data` helpers and raw alias metadata for cross-unit macro prelude construction.
[[nodiscard]] AlVal xa_xao_index_unit_helpers(auto forms, auto uid, auto rmap, auto hmap, auto tmap, auto priv_raw, auto pub_raw) {
  if (al_is_null(forms)) {
    return al_list(hmap, tmap, al_cons(priv_raw, pub_raw));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xa_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (xa_list_len(f) >= int64_t{4}) &&
        (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, f)))))) {
        const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
        if (al_truthy(al_nth(int64_t{2}, sig))) {
          return xa_xao_index_unit_helpers(al_tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw);
        } else {
          const auto orig_nm = al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f))));
          const auto is_pub = (al_equal(hn, "def") || al_equal(hn, "defun"));
          const auto is_mod_priv = (al_is_null(is_pub) && (al_string_find(orig_nm, "/", int64_t{0}) >= int64_t{0}));
          const auto nf = xa_xao_arw_def_form(f, rmap);
          const auto nfn = xa_def_hdr_name(al_nth(int64_t{1}, nf));
          const auto nm = al_string_downcase(al_str(nfn));
          const auto entry = al_list(uid, orig_nm, al_nth(int64_t{2}, f), nfn);
          const auto pr1 = al_if((al_truthy(is_pub) || al_truthy(is_mod_priv)), [&]() { return priv_raw; }, [&]() { return xa_avl_put(al_cat(al_str(uid), al_cat(":", orig_nm)), entry, priv_raw); });
          const auto pu1 = al_if(al_truthy(is_pub), [&]() { return xa_avl_put(orig_nm, entry, pub_raw); }, [&]() { return pub_raw; });
          return xa_xao_index_unit_helpers(
            al_tail(forms),
            uid,
            rmap,
            xa_avl_put(nm, al_cons(uid, nf), hmap),
            tmap,
            pr1,
            pu1
          );
        }
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto sn = al_nth(int64_t{0}, hinfo);
        const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
        const auto fields = xa_mac_struct_fields_in_with(f, nullptr, tpset);
        const auto tagf = al_cons(uid, f);
        const auto h1 = xa_avl_put(al_cat("make-", sn), tagf, xa_avl_put(al_cat(sn, "-p"), tagf, hmap));
        const auto h2 = xa_umac_add_struct_ops(sn, fields, tagf, h1);
        const auto t1 = xa_avl_put(sn, tagf, tmap);
        return xa_xao_index_unit_helpers(al_tail(forms), uid, rmap, h2, t1, priv_raw, pub_raw);
      } else if (al_equal(hn, "data") &&
        (xa_list_len(f) >= int64_t{3}) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
        const auto tn = al_nth(int64_t{0}, hinfo);
        const auto tagf = al_cons(uid, f);
        const auto h1 = xa_avl_put(al_cat(tn, "-p"), tagf, hmap);
        const auto h2 = xa_umac_add_data_ops(al_tail(al_tail(f)), tagf, h1);
        const auto t1 = xa_avl_put(tn, tagf, tmap);
        return xa_xao_index_unit_helpers(al_tail(forms), uid, rmap, h2, t1, priv_raw, pub_raw);
      } else if (al_equal(hn, "type") &&
        al_equal(xa_list_len(f), int64_t{3}) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
        const auto tn = al_nth(int64_t{0}, hinfo);
        const auto tagf = al_cons(uid, f);
        const auto t1 = xa_avl_put(tn, tagf, tmap);
        return xa_xao_index_unit_helpers(al_tail(forms), uid, rmap, hmap, t1, priv_raw, pub_raw);
      } else {
        return xa_xao_index_unit_helpers(al_tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw);
      }
    } else {
      return xa_xao_index_unit_helpers(al_tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw);
    }
  }
}

/// Validate and collect exported `defmacro` definitions from one XAO unit with their bodies alpha-renamed.
[[nodiscard]] AlVal xa_xao_collect_unit_macs(auto forms, auto uid, auto mod_exps, auto rmap, auto mset, auto macs_acc) {
  if (al_is_null(forms)) {
    return al_cons(mset, macs_acc);
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f))) {
      if (al_is_null(xa_proper_list_p(f)) ||
        (xa_list_len(f) < int64_t{4}) ||
        al_is_null(al_is_sym(al_nth(int64_t{1}, f)))) {
        throw std::runtime_error(al_str("Malformed defmacro: expected (defmacro name (params...) body...)"));
      } else {
        const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
        const auto body = al_tail(al_tail(al_tail(f)));
        if (al_truthy(xa_umac_reserved_p(mnm))) {
          throw std::runtime_error(al_str(al_cat("Cannot define defmacro with reserved name: ", mnm)));
        } else if (!(al_is_null(xa_avl_get(mnm, mset)))) {
          throw std::runtime_error(al_str(al_cat("Duplicate defmacro: ", mnm)));
        } else if (al_is_pair(al_tail(body)) && al_truthy(xa_umac_cap_spec_p(al_head(body)))) {
          throw std::runtime_error(al_str(al_cat("defmacro must be pure; capability annotations are not allowed on ", mnm)));
        } else {
          [[maybe_unused]] const auto _pchk = xa_umac_parse_params_loop(al_nth(int64_t{2}, f), nullptr, nullptr, mnm);
          if (al_truthy(xa_xao_mac_exported_p(f, mod_exps))) {
            const auto nf = xa_xao_arw_mac_form(f, rmap);
            return xa_xao_collect_unit_macs(
              al_tail(forms),
              uid,
              mod_exps,
              rmap,
              xa_avl_put(mnm, true, mset),
              al_cons(al_cons(uid, nf), macs_acc)
            );
          } else {
            return xa_xao_collect_unit_macs(al_tail(forms), uid, mod_exps, rmap, mset, macs_acc);
          }
        }
      }
    } else {
      return xa_xao_collect_unit_macs(al_tail(forms), uid, mod_exps, rmap, mset, macs_acc);
    }
  }
}

/// Collect global type headers before the macro pass flattens any unit's modules.
[[nodiscard]] AlVal xa_xao_prescan_types(auto units, auto acc) {
  if (al_is_null(units)) {
    return acc;
  } else {
    return xa_xao_prescan_types(al_tail(units), xa_mod_prescan_types(al_head(units), acc));
  }
}

/// Convert a list of `(__xa_mod_meta mname exps typs nullaries macs)` records into prelude-safe tuples without internal symbols.
[[nodiscard]] AlVal xa_xao_mod_metas_to_entries(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    return xa_xao_mod_metas_to_entries(al_tail(ms), al_cons(al_tail(m), acc));
  }
}

/// Merge one unit's extracted module interfaces into the manifest-wide `seed-mods` AVL map, rejecting duplicate module names.
[[nodiscard]] AlVal xa_xao_merge_unit_mods(auto ms, auto seen, auto acc) {
  if (al_is_null(ms)) {
    return al_cons(seen, acc);
  } else {
    const auto m = al_head(ms);
    const auto mnm = al_string_downcase(al_nth(int64_t{1}, m));
    if (!(al_is_null(xa_sb_has_p(mnm, seen)))) {
      throw std::runtime_error(al_str(al_cat("Module error: duplicate module ", mnm)));
    } else {
      return xa_xao_merge_unit_mods(al_tail(ms), xa_avl_put(mnm, true, seen), al_cons(m, acc));
    }
  }
}

/// Prescan every unit in a macro-prelude manifest to collect all `(module ...)` interfaces for cross-unit `(import ...)`.
[[nodiscard]] AlVal xa_xao_prescan_mods(auto units, auto seen, auto acc) {
  if (al_is_null(units)) {
    return al_reverse(acc);
  } else {
    const auto u = al_head(units);
    if (al_truthy(xa_mod_has_forms_p(u))) {
      const auto uif = xa_mod_unit_iface(u, nullptr);
      const auto mr = xa_xao_merge_unit_mods(al_head(uif), seen, acc);
      return xa_xao_prescan_mods(al_tail(units), al_head(mr), al_tail(mr));
    } else {
      return xa_xao_prescan_mods(al_tail(units), seen, acc);
    }
  }
}

/// Filter `all-mods` to sibling `__xa_mod_meta` records not declared directly in `forms`.
[[nodiscard]] AlVal xa_xao_other_mod_metas(auto forms, auto all_mods, auto acc) {
  if (al_is_null(all_mods)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(all_mods);
    const auto mnm = al_string_downcase(al_nth(int64_t{1}, m));
    if (al_truthy(xa_xao_unit_defines_mod_p(forms, mnm))) {
      return xa_xao_other_mod_metas(forms, al_tail(all_mods), acc);
    } else {
      return xa_xao_other_mod_metas(forms, al_tail(all_mods), al_cons(m, acc));
    }
  }
}

/// Build a `seed-mods` AVL map containing every sibling module interface except those defined locally in `forms`.
[[nodiscard]] AlVal xa_xao_other_mods_for_unit(auto forms, auto all_mods, auto acc) {
  return xa_mod_ifm_mods(xa_xao_other_mod_metas(forms, all_mods, acc), nullptr);
}

/// Check whether `forms` directly declares a top-level `(module <mnm> ...)`.
[[nodiscard]] AlVal xa_xao_unit_defines_mod_p(auto forms, auto mnm) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, f))), mnm)) {
      return true;
    } else {
      return xa_xao_unit_defines_mod_p(al_tail(forms), mnm);
    }
  }
}

/// Collect alpha-renamed module-private `defmacro` definitions from one XAO unit as `(uid . form)` pairs.
[[nodiscard]] AlVal xa_xao_collect_unit_priv_macs(auto forms, auto uid, auto mod_exps, auto rmap, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f)) &&
      al_truthy(xa_proper_list_p(f)) &&
      (xa_list_len(f) >= int64_t{4}) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      al_is_null(xa_xao_mac_exported_p(f, mod_exps))) {
      return xa_xao_collect_unit_priv_macs(
        al_tail(forms),
        uid,
        mod_exps,
        rmap,
        al_cons(al_cons(uid, xa_xao_arw_mac_form(f, rmap)), acc)
      );
    } else {
      return xa_xao_collect_unit_priv_macs(al_tail(forms), uid, mod_exps, rmap, acc);
    }
  }
}

/// Keep only tagged `(uid . form)` helpers owned by a unit other than `self-uid`.
[[nodiscard]] AlVal xa_xao_filter_other_uid(auto tforms, auto self_uid, auto acc) {
  if (al_is_null(tforms)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(tforms);
    return xa_xao_filter_other_uid(
      al_tail(tforms),
      self_uid,
      al_if(al_equal(al_head(it), self_uid), [&]() { return acc; }, [&]() { return al_cons(it, acc); })
    );
  }
}

/// Extract the raw `def` form from each `(xao-pre-alias uid name form)` record.
[[nodiscard]] AlVal xa_xao_strip_alias_defs(auto aliases, auto acc) {
  if (al_is_null(aliases)) {
    return al_reverse(acc);
  } else {
    return xa_xao_strip_alias_defs(
      al_tail(aliases),
      al_cons(al_nth(int64_t{3}, al_head(aliases)), acc)
    );
  }
}

/// Deduplicate `(uid . form)` helper entries by `(kind:uid:name)` (separating type and value namespaces) in order.
[[nodiscard]] AlVal xa_xao_dedup_tagged_helpers(auto tforms, auto seen, auto acc) {
  if (al_is_null(tforms)) {
    return al_cons(seen, al_reverse(acc));
  } else {
    const auto it = al_head(tforms);
    const auto uid = al_head(it);
    const auto hf = al_tail(it);
    const auto hhd = al_if((al_is_pair(hf) && al_is_sym(al_head(hf))), [&]() { return al_string_downcase(al_str(al_head(hf))); }, [&]() { return ""; });
    const auto kind = [&]() -> AlVal {
      if (al_equal(hhd, "struct") ||
        al_equal(hhd, "defstruct") ||
        al_equal(hhd, "data") ||
        al_equal(hhd, "type")) {
        return "T:";
      } else {
        return "V:";
      }
    }();
    const auto hnm0 = [&]() -> AlVal {
      if (al_is_pair(hf) && al_is_pair(al_tail(hf))) {
        const auto h1 = al_nth(int64_t{1}, hf);
        return al_string_downcase(al_str(al_if(al_is_pair(h1), [&]() { return al_head(h1); }, [&]() { return h1; })));
      } else {
        return "";
      }
    }();
    const auto k = al_cat(kind, al_cat(al_str(uid), al_cat(":", hnm0)));
    if (!(al_is_null(xa_avl_get(k, seen)))) {
      return xa_xao_dedup_tagged_helpers(al_tail(tforms), seen, acc);
    } else {
      return xa_xao_dedup_tagged_helpers(
        al_tail(tforms),
        xa_avl_put(k, true, seen),
        al_cons(it, acc)
      );
    }
  }
}

/// Compute raw sibling pure helper defs + forwarding aliases needed by unit `uid`'s private macros `pmacs`.
[[nodiscard]] AlVal xa_xao_sib_forms_for_unit(auto uid, auto pmacs, auto hmap, auto tmap, auto pub_raw) {
  if (al_is_null(pmacs)) {
    return nullptr;
  } else {
    const auto mmap = xa_xao_index_mac_map(pmacs, nullptr);
    const auto todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, nullptr);
    const auto h0 = xa_xao_reach_all(
      todo,
      hmap,
      tmap,
      mmap,
      al_cons(nullptr, nullptr),
      al_cons(nullptr, nullptr),
      nullptr,
      nullptr
    );
    const auto sib_h = xa_xao_filter_other_uid(h0, uid, nullptr);
    if (al_is_null(sib_h)) {
      return nullptr;
    } else {
      const auto pal = al_tail(xa_xao_collect_pub_aliases(sib_h, pub_raw, nullptr, nullptr));
      return xa_append_fast(xa_xao_strip_tags(sib_h, nullptr), xa_xao_strip_alias_defs(pal, nullptr));
    }
  }
}

/// Pass 1a of XAO macro-prelude extraction: normalize, module-flatten, and collect initial mangling maps without
/// expanding private module macros yet (so sibling pure helpers from all units can be indexed first).
[[nodiscard]] AlVal xa_xao_pass1a_units(auto units, auto uid, auto pub_rmap, auto uinfo_acc, auto outer_types, auto outer_mods) {
  if (al_is_null(units)) {
    return al_cons(pub_rmap, al_reverse(uinfo_acc));
  } else {
    const auto u0 = xa_norm_vec_lits(al_head(units));
    [[maybe_unused]] const auto _chk1 = xa_check_no_internal_syms_only(u0);
    [[maybe_unused]] const auto _chk2 = xa_mod_chk_nested_modimp(u0);
    [[maybe_unused]] const auto _chk3 = xa_umac_chk_no_xam_pre_only(u0);
    const auto hasm = xa_mod_has_forms_p(u0);
    const auto mod_exps = al_if(al_truthy(hasm), [&]() { return xa_xao_unit_mod_exports(u0, nullptr); }, [&]() { return nullptr; });
    const auto seed_mods = al_if((al_truthy(hasm) && (!al_is_null(outer_mods))), [&]() { return xa_xao_other_mods_for_unit(u0, outer_mods, nullptr); }, [&]() { return nullptr; });
    const auto um0 = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(xa_expand_modules_with_mods_opt(u0, outer_types, seed_mods, nullptr)); }, [&]() { return u0; });
    const auto priv_rmap = xa_xao_collect_priv_rmap(um0, uid, nullptr);
    const auto pub_rmap1 = xa_xao_collect_pub_rmap(um0, uid, pub_rmap);
    return xa_xao_pass1a_units(
      al_tail(units),
      (uid + int64_t{1}),
      pub_rmap1,
      al_cons(al_list(uid, mod_exps, um0, priv_rmap, hasm), uinfo_acc),
      outer_types,
      outer_mods
    );
  }
}

/// Index pure helpers across all Pass-1a flattened units so private macros can call imported sibling pure helpers.
[[nodiscard]] AlVal xa_xao_index_pass1a(auto uinfos, auto pub_rmap, auto hmap, auto tmap, auto pub_raw) {
  if (al_is_null(uinfos)) {
    return al_list(hmap, tmap, pub_raw);
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto um0 = al_nth(int64_t{2}, ui);
    const auto rmap = xa_xao_merge_avl(al_nth(int64_t{3}, ui), pub_rmap);
    const auto hr = xa_xao_index_unit_helpers(um0, uid, rmap, hmap, tmap, nullptr, pub_raw);
    return xa_xao_index_pass1a(
      al_tail(uinfos),
      pub_rmap,
      al_nth(int64_t{0}, hr),
      al_nth(int64_t{1}, hr),
      al_tail(al_nth(int64_t{2}, hr))
    );
  }
}

/// Collect unit ids whose pure helpers are reached by any other unit's macros (exported or private).
[[nodiscard]] AlVal xa_xao_mark_uids(auto tforms, auto self_uid, auto acc) {
  if (al_is_null(tforms)) {
    return acc;
  } else {
    const auto u = al_head(al_head(tforms));
    return xa_xao_mark_uids(
      al_tail(tforms),
      self_uid,
      al_if(al_equal(u, self_uid), [&]() { return acc; }, [&]() { return xa_avl_put(al_str(u), true, acc); })
    );
  }
}

/// Collect every unit id that either exports a macro or supplies a pure helper reached by another unit's macro.
[[nodiscard]] AlVal xa_xao_pass1b_needed_uids(auto uinfos, auto pub_rmap0, auto hmap, auto tmap, auto acc) {
  if (al_is_null(uinfos)) {
    return acc;
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto mod_exps = al_nth(int64_t{1}, ui);
    const auto um0 = al_nth(int64_t{2}, ui);
    const auto rmap = xa_xao_merge_avl(al_nth(int64_t{3}, ui), pub_rmap0);
    const auto sp = xa_xao_split_unit_macs(um0, mod_exps, nullptr, nullptr, nullptr);
    const auto emacs_raw = al_nth(int64_t{1}, sp);
    const auto acc1 = al_if(al_is_null(emacs_raw), [&]() { return acc; }, [&]() { return xa_avl_put(al_str(uid), true, acc); });
    const auto pmacs = xa_xao_collect_unit_priv_macs(um0, uid, mod_exps, rmap, nullptr);
    const auto emacs = xa_xao_arw_mac_list(emacs_raw, uid, rmap, nullptr);
    const auto allm = xa_append_fast(pmacs, emacs);
    if (al_is_null(allm)) {
      return xa_xao_pass1b_needed_uids(al_tail(uinfos), pub_rmap0, hmap, tmap, acc1);
    } else {
      const auto mmap = xa_xao_index_mac_map(allm, nullptr);
      const auto todo = xa_xao_seed_mac_syms(allm, hmap, tmap, nullptr);
      const auto h0 = xa_xao_reach_all(
        todo,
        hmap,
        tmap,
        mmap,
        al_cons(nullptr, nullptr),
        al_cons(nullptr, nullptr),
        nullptr,
        nullptr
      );
      return xa_xao_pass1b_needed_uids(
        al_tail(uinfos),
        pub_rmap0,
        hmap,
        tmap,
        xa_xao_mark_uids(h0, uid, acc1)
      );
    }
  }
}

/// Alpha-rename a list of `defmacro` forms under `rmap` and tag each with `uid`.
[[nodiscard]] AlVal xa_xao_arw_mac_list(auto ms, auto uid, auto rmap, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_xao_arw_mac_list(
      al_tail(ms),
      uid,
      rmap,
      al_cons(al_cons(uid, xa_xao_arw_mac_form(al_head(ms), rmap)), acc)
    );
  }
}

/// True if any tagged helper in `tforms` is owned by a unit still pending expansion in `pending` (other than `self-uid`).
[[nodiscard]] AlVal xa_xao_has_pending_sib_p(auto tforms, auto self_uid, auto pending) {
  if (al_is_null(tforms)) {
    return nullptr;
  } else if ((!(al_equal(al_head(al_head(tforms)), self_uid))) &&
    (!(al_is_null(xa_avl_get(al_str(al_head(al_head(tforms))), pending))))) {
    return true;
  } else {
    return xa_xao_has_pending_sib_p(al_tail(tforms), self_uid, pending);
  }
}

/// Return the subset of `need-uids` whose units actually have module-private macros requiring Pass-1b expansion.
[[nodiscard]] AlVal xa_xao_pass1b_pending_init(auto uinfos, auto need_uids, auto acc) {
  if (al_is_null(uinfos)) {
    return acc;
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto mod_exps = al_nth(int64_t{1}, ui);
    const auto um0 = al_nth(int64_t{2}, ui);
    const auto hasm = al_nth(int64_t{4}, ui);
    const auto has_pm = al_and(
      hasm,
      [&]() -> AlVal {
        return ((!(al_is_null(xa_avl_get(al_str(uid), need_uids)))) &&
          (!(al_is_null(al_nth(int64_t{0}, xa_xao_split_unit_macs(um0, mod_exps, nullptr, nullptr, nullptr))))));
      }
    );
    return xa_xao_pass1b_pending_init(
      al_tail(uinfos),
      need_uids,
      al_if(al_truthy(has_pm), [&]() { return xa_avl_put(al_str(uid), true, acc); }, [&]() { return acc; })
    );
  }
}

/// One wave of Pass 1b: expand every pending unit whose sibling helpers are already expanded (or all remaining if `force`).
/// Returns `(list uinfos2 new-pending changed-p)`.
// effects: !jit
[[nodiscard]] AlVal xa_xao_pass1b_wave(auto uinfos, auto pub_rmap0, auto hmap, auto tmap, auto pub_raw, auto pending, auto force, auto pend_acc, auto chg, auto acc) {
  if (al_is_null(uinfos)) {
    return al_list(al_reverse(acc), pend_acc, chg);
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto mod_exps = al_nth(int64_t{1}, ui);
    const auto um0 = al_nth(int64_t{2}, ui);
    const auto priv_rmap0 = al_nth(int64_t{3}, ui);
    const auto hasm = al_nth(int64_t{4}, ui);
    if (al_is_null(xa_avl_get(al_str(uid), pending))) {
      return xa_xao_pass1b_wave(
        al_tail(uinfos),
        pub_rmap0,
        hmap,
        tmap,
        pub_raw,
        pending,
        force,
        pend_acc,
        chg,
        al_cons(ui, acc)
      );
    } else {
      const auto rmap = xa_xao_merge_avl(priv_rmap0, pub_rmap0);
      const auto pmacs = xa_xao_collect_unit_priv_macs(um0, uid, mod_exps, rmap, nullptr);
      const auto mmap = xa_xao_index_mac_map(pmacs, nullptr);
      const auto todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, nullptr);
      const auto h0 = al_head(xa_xao_reach_all_ext(
        todo,
        hmap,
        tmap,
        mmap,
        al_cons(nullptr, nullptr),
        al_cons(nullptr, nullptr),
        nullptr,
        nullptr,
        nullptr,
        rmap
      ));
      const auto blocked = al_and(
        al_is_null(force),
        [&]() -> AlVal {
          return xa_xao_has_pending_sib_p(h0, uid, pending);
        }
      );
      if (al_truthy(blocked)) {
        return xa_xao_pass1b_wave(
          al_tail(uinfos),
          pub_rmap0,
          hmap,
          tmap,
          pub_raw,
          pending,
          force,
          xa_avl_put(al_str(uid), true, pend_acc),
          chg,
          al_cons(ui, acc)
        );
      } else {
        const auto sib_h = xa_xao_filter_other_uid(h0, uid, nullptr);
        const auto sib_forms = [&]() -> AlVal {
          if (al_is_null(sib_h)) {
            return nullptr;
          } else {
            const auto pal = al_tail(xa_xao_collect_pub_aliases(sib_h, pub_raw, nullptr, nullptr));
            return xa_append_fast(xa_xao_strip_tags(sib_h, nullptr), xa_xao_strip_alias_defs(pal, nullptr));
          }
        }();
        const auto um = xa_xao_expand_priv_mod_macs_with(um0, mod_exps, sib_forms);
        const auto priv_rmap1 = al_if(al_eq(um, um0), [&]() { return priv_rmap0; }, [&]() { return xa_xao_collect_priv_rmap(um, uid, nullptr); });
        return xa_xao_pass1b_wave(
          al_tail(uinfos),
          pub_rmap0,
          hmap,
          tmap,
          pub_raw,
          pending,
          force,
          pend_acc,
          true,
          al_cons(al_list(uid, mod_exps, um, priv_rmap1, hasm), acc)
        );
      }
    }
  }
}

/// Rebuild the shared public mangling map across all units after Pass 1b waves finish.
[[nodiscard]] AlVal xa_xao_pass1b_finish(auto uinfos, auto pub_rmap, auto acc) {
  if (al_is_null(uinfos)) {
    return al_cons(pub_rmap, al_reverse(acc));
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto um = al_nth(int64_t{2}, ui);
    return xa_xao_pass1b_finish(
      al_tail(uinfos),
      xa_xao_collect_pub_rmap(um, uid, pub_rmap),
      al_cons(al_list(uid, al_nth(int64_t{1}, ui), um, al_nth(int64_t{3}, ui)), acc)
    );
  }
}

/// Iterate Pass-1b waves in dependency order, re-indexing expanded supplier helpers between waves so a private macro
/// can call a sibling helper whose own body relies on that sibling's private macro.
// effects: !jit
[[nodiscard]] AlVal xa_xao_pass1b_fixpt(auto uinfos, auto pub_rmap0, auto hmap, auto tmap, auto pub_raw, auto pending, auto round) {
  if (al_is_null(pending) || (round >= int64_t{16})) {
    return uinfos;
  } else {
    const auto w = xa_xao_pass1b_wave(
      uinfos,
      pub_rmap0,
      hmap,
      tmap,
      pub_raw,
      pending,
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto uinfos1 = al_nth(int64_t{0}, w);
    const auto pend1 = al_nth(int64_t{1}, w);
    const auto chg = al_nth(int64_t{2}, w);
    if (al_is_null(pend1)) {
      return uinfos1;
    } else if (al_is_null(chg)) {
      return al_nth(int64_t{0}, xa_xao_pass1b_wave(
        uinfos,
        pub_rmap0,
        hmap,
        tmap,
        pub_raw,
        pending,
        true,
        nullptr,
        nullptr,
        nullptr
      ));
    } else {
      const auto pub1 = al_head(xa_xao_pass1b_finish(uinfos1, nullptr, nullptr));
      const auto idx1 = xa_xao_index_pass1a(uinfos1, pub1, nullptr, nullptr, nullptr);
      return xa_xao_pass1b_fixpt(
        uinfos1,
        pub1,
        al_nth(int64_t{0}, idx1),
        al_nth(int64_t{1}, idx1),
        al_nth(int64_t{2}, idx1),
        pend1,
        (round + int64_t{1})
      );
    }
  }
}

/// Pass 1 of XAO macro-prelude extraction: normalize, expand modules and needed private macros in dependency order
/// (with cross-unit pure helpers visible), and collect per-unit/public mangling maps.
// effects: !jit
[[nodiscard]] AlVal xa_xao_pass1_units(auto units, auto uid, auto pub_rmap, auto uinfo_acc, auto outer_types, auto outer_mods) {
  const auto p1a = xa_xao_pass1a_units(units, uid, pub_rmap, nullptr, outer_types, outer_mods);
  const auto pub0 = al_head(p1a);
  const auto uinfos0 = al_tail(p1a);
  const auto idx = xa_xao_index_pass1a(uinfos0, pub0, nullptr, nullptr, nullptr);
  const auto need_uids = xa_xao_pass1b_needed_uids(
    uinfos0,
    pub0,
    al_nth(int64_t{0}, idx),
    al_nth(int64_t{1}, idx),
    nullptr
  );
  const auto pending0 = xa_xao_pass1b_pending_init(uinfos0, need_uids, nullptr);
  const auto uinfos1 = xa_xao_pass1b_fixpt(
    uinfos0,
    pub0,
    al_nth(int64_t{0}, idx),
    al_nth(int64_t{1}, idx),
    al_nth(int64_t{2}, idx),
    pending0,
    int64_t{0}
  );
  const auto fin = xa_xao_pass1b_finish(uinfos1, pub_rmap, nullptr);
  return al_cons(al_head(fin), xa_append_fast(al_reverse(uinfo_acc), al_tail(fin)));
}

/// Collect deduplicated cross-unit helpers reachable from any unit's module-private `defmacro`s, expanding sibling
/// exported macros (`emmap`) a private macro's helpers call while being defined.
[[nodiscard]] AlVal xa_xao_collect_priv_ext_helpers(auto uinfos, auto rmaps, auto hmap, auto tmap, auto emmap, auto seen, auto acc) {
  if (al_is_null(uinfos)) {
    return acc;
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto mod_exps = al_nth(int64_t{1}, ui);
    const auto um = al_nth(int64_t{2}, ui);
    const auto rhit = xa_avl_get(al_str(uid), rmaps);
    const auto rmap = al_if(al_is_null(rhit), [&]() { return nullptr; }, [&]() { return al_tail(rhit); });
    const auto pmacs = xa_xao_collect_unit_priv_macs(um, uid, mod_exps, rmap, nullptr);
    if (al_is_null(pmacs)) {
      return xa_xao_collect_priv_ext_helpers(al_tail(uinfos), rmaps, hmap, tmap, emmap, seen, acc);
    } else {
      const auto mmap = xa_xao_merge_avl(xa_xao_index_mac_map(pmacs, nullptr), emmap);
      const auto todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, nullptr);
      const auto h0 = al_head(xa_xao_reach_all_ext(
        todo,
        hmap,
        tmap,
        mmap,
        al_cons(nullptr, nullptr),
        al_cons(nullptr, nullptr),
        nullptr,
        nullptr,
        nullptr,
        rmap
      ));
      const auto sib_h = xa_xao_filter_other_uid(h0, uid, nullptr);
      const auto dd = xa_xao_dedup_tagged_helpers(sib_h, seen, nullptr);
      return xa_xao_collect_priv_ext_helpers(
        al_tail(uinfos),
        rmaps,
        hmap,
        tmap,
        emmap,
        al_head(dd),
        xa_append_fast(acc, al_tail(dd))
      );
    }
  }
}

/// Collect non-local evaluated references of module-private `defmacro`s (and their local pure helpers and reached
/// local macros) in one unit, plus whether full-prelude extraction is required; returns `(cons ext-refs need-full)`.
[[nodiscard]] AlVal xa_xao_priv_mac_ext_refs(auto u0, auto types_avl) {
  const auto um0 = xa_expand_modules_with_mods_opt(u0, types_avl, nullptr, true);
  const auto mod_exps = xa_xao_unit_mod_exports(u0, nullptr);
  const auto hr = xa_xao_index_unit_helpers(um0, int64_t{0}, nullptr, nullptr, nullptr, nullptr, nullptr);
  const auto hmap = al_nth(int64_t{0}, hr);
  const auto tmap = al_nth(int64_t{1}, hr);
  const auto pmacs = xa_xao_collect_unit_priv_macs(um0, int64_t{0}, mod_exps, nullptr, nullptr);
  if (al_is_null(pmacs)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto mmap = xa_xao_index_mac_map(pmacs, nullptr);
    const auto todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, nullptr);
    const auto rr = xa_xao_reach_all_ext(
      todo,
      hmap,
      tmap,
      mmap,
      al_cons(nullptr, nullptr),
      al_cons(nullptr, nullptr),
      nullptr,
      nullptr,
      nullptr,
      nullptr
    );
    const auto helpers = al_head(rr);
    const auto ext0 = xa_xao_collect_mac_type_ext_refs(pmacs, hmap, tmap, al_tail(rr));
    const auto ext_refs = xa_xao_collect_helpers_ext_refs(helpers, hmap, tmap, mmap, ext0);
    const auto need_full = al_or(
      (!(al_is_null(xa_xao_macgen_set(pmacs, nullptr)))),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(ext_refs)),
          [&]() -> AlVal {
            return xa_xao_unit_has_unqual_import_stk(al_list(u0));
          }
        );
      }
    );
    return al_cons(ext_refs, need_full);
  }
}

/// Tail-recursively test whether a unit contains any unqualified `(import M)` (without `:as` alias).
[[nodiscard]] AlVal xa_xao_unit_has_unqual_import_stk(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_xao_unit_has_unqual_import_stk(al_tail(stk));
  } else {
    const auto f = al_head(al_head(stk));
    const auto rest = al_tail(al_head(stk));
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "import")) {
      if (al_truthy(xa_xao_imp_has_as_p(al_tail(al_tail(f))))) {
        return xa_xao_unit_has_unqual_import_stk(al_cons(rest, al_tail(stk)));
      } else {
        return true;
      }
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f))) {
      return xa_xao_unit_has_unqual_import_stk(al_cons(al_tail(al_tail(f)), al_cons(rest, al_tail(stk))));
    } else {
      return xa_xao_unit_has_unqual_import_stk(al_cons(rest, al_tail(stk)));
    }
  }
}

/// True when an `(import M ...)` option list carries `:as`.
[[nodiscard]] AlVal xa_xao_imp_has_as_p(auto opts) {
  if (al_is_null(al_is_pair(opts))) {
    return nullptr;
  } else if (al_is_sym(al_head(opts)) && al_equal(al_string_downcase(al_str(al_head(opts))), ":as")) {
    return true;
  } else {
    return xa_xao_imp_has_as_p(al_tail(opts));
  }
}

/// Pass 2 of XAO macro-prelude extraction: index all unit helpers and collect all alpha-renamed exported macros.
[[nodiscard]] AlVal xa_xao_pass2_units(auto uinfos, auto pub_rmap, auto mset, auto macs_acc, auto hmap, auto tmap, auto raw_pair, auto rmaps_acc) {
  if (al_is_null(uinfos)) {
    return al_list(al_reverse(macs_acc), hmap, tmap, raw_pair, rmaps_acc);
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto mod_exps = al_nth(int64_t{1}, ui);
    const auto um = al_nth(int64_t{2}, ui);
    const auto priv_rmap = al_nth(int64_t{3}, ui);
    const auto rmap = xa_xao_merge_avl(priv_rmap, pub_rmap);
    const auto hr = xa_xao_index_unit_helpers(
      um,
      uid,
      rmap,
      hmap,
      tmap,
      al_head(raw_pair),
      al_tail(raw_pair)
    );
    const auto mr = xa_xao_collect_unit_macs(um, uid, mod_exps, rmap, mset, macs_acc);
    return xa_xao_pass2_units(
      al_tail(uinfos),
      pub_rmap,
      al_head(mr),
      al_tail(mr),
      al_nth(int64_t{0}, hr),
      al_nth(int64_t{1}, hr),
      al_nth(int64_t{2}, hr),
      xa_avl_put(al_str(uid), rmap, rmaps_acc)
    );
  }
}

/// Index tagged `(uid . defmacro)` entries by lowercase macro name into an AVL map.
[[nodiscard]] AlVal xa_xao_index_mac_map(auto tmacs, auto acc) {
  if (al_is_null(tmacs)) {
    return acc;
  } else {
    const auto mf = al_tail(al_head(tmacs));
    const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
    return xa_xao_index_mac_map(al_tail(tmacs), xa_avl_put(mnm, mf, acc));
  }
}

/// Linear membership test checking whether `target` occurs in a list of lowercase symbol strings.
[[nodiscard]] bool xa_xao_sym_in_list_p(std::string target, XaCompStrList xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(al_head(xs), target)) {
    return true;
  } else {
    return xa_xao_sym_in_list_p(target, al_tail(xs));
  }
}

/// Filter symbols down to ADT constructors registered in the unit-tagged helper map.
[[nodiscard]] AlVal xa_xao_filter_tagged_data_syms(auto syms, auto hmap, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    const auto nm = al_head(syms);
    const auto hit = xa_avl_get(nm, hmap);
    if ((!al_is_null(hit)) &&
      al_is_pair(al_tail(hit)) &&
      al_is_pair(al_tail(al_tail(hit))) &&
      al_is_sym(al_head(al_tail(al_tail(hit)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(al_tail(hit))))), "data")) {
      return xa_xao_filter_tagged_data_syms(al_tail(syms), hmap, al_cons(al_cons(nullptr, nm), acc));
    } else {
      return xa_xao_filter_tagged_data_syms(al_tail(syms), hmap, acc);
    }
  }
}

/// Gather initial helper and type-alias dependency symbols from all exported macros (pulling all symbols if a macro generates `defmacro`).
[[nodiscard]] AlVal xa_xao_seed_mac_syms(auto tmacs, auto hmap, auto tmap, auto acc) {
  if (al_is_null(tmacs)) {
    return acc;
  } else {
    const auto mf = al_tail(al_head(tmacs));
    const auto body = al_tail(al_tail(al_tail(mf)));
    const auto mlex = xa_umac_bind_ps_avl(al_nth(int64_t{2}, mf), nullptr);
    const auto bsyms = xa_umac_scan_eval_syms(xa_umac_push_lex_list(body, mlex, nullptr), nullptr);
    const auto all_s = xa_umac_all_syms_loop(al_list(body), nullptr);
    const auto acc0 = xa_umac_tag_val_syms(bsyms, acc);
    const auto acc1 = xa_xao_filter_tagged_data_syms(all_s, hmap, acc0);
    const auto acc1b = xa_umac_filter_type_syms(all_s, tmap, acc1);
    const auto acc2 = al_if(xa_xao_sym_in_list_p("defmacro", all_s), [&]() { return xa_umac_tag_val_syms(all_s, acc1b); }, [&]() { return acc1b; });
    return xa_xao_seed_mac_syms(al_tail(tmacs), hmap, tmap, acc2);
  }
}

/// Collect type, refinement, and ADT-constructor dependencies for a unit-tagged helper form.
[[nodiscard]] AlVal xa_xao_tagged_extra_syms(auto hf, auto hmap) {
  const auto hhd = al_string_downcase(al_str(al_head(hf)));
  if (al_equal(hhd, "struct") || al_equal(hhd, "defstruct")) {
    return xa_umac_struct_field_type_syms(al_tail(al_tail(hf)), nullptr);
  } else if (al_equal(hhd, "data")) {
    return xa_umac_data_var_type_syms(al_tail(al_tail(hf)), nullptr);
  } else if (al_equal(hhd, "type")) {
    return xa_umac_tag_type_syms(
      xa_umac_all_syms_loop(al_list(al_nth(int64_t{2}, hf)), nullptr),
      nullptr
    );
  } else if (al_equal(hhd, "def") ||
    al_equal(hhd, "defun") ||
    al_equal(hhd, "def-") ||
    al_equal(hhd, "defun-local")) {
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(hf))));
    const auto hlex = xa_umac_bind_ps_avl(al_nth(int64_t{2}, hf), nullptr);
    const auto ts1 = xa_umac_param_type_syms(al_nth(int64_t{2}, hf), nullptr);
    const auto ts2 = al_if(al_truthy(al_head(sig)), [&]() { return xa_umac_ret_type_syms(al_nth(int64_t{1}, sig), ts1); }, [&]() { return ts1; });
    const auto rstk0 = xa_umac_param_ref_evals(al_nth(int64_t{2}, hf), hlex, nullptr);
    const auto rstk = al_if(al_truthy(al_head(sig)), [&]() { return xa_umac_ret_ref_evals(al_nth(int64_t{1}, sig), hlex, rstk0); }, [&]() { return rstk0; });
    const auto rsyms = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(rstk, nullptr), ts2);
    const auto hbody = al_nth(int64_t{4}, sig);
    return xa_xao_filter_tagged_data_syms(
      xa_umac_all_syms_loop(al_list(hbody), nullptr),
      hmap,
      rsyms
    );
  } else {
    return nullptr;
  }
}

/// Record an unresolved type reference into `ext` unless it is a builtin type name.
// local
[[nodiscard]] AlVal xa_xao_ext_put_type(auto nm, auto ext) {
  if (al_truthy(xa_str_in(
    nm,
    "i64",
    "f64",
    "bool",
    "str",
    "sym",
    "any",
    "vec",
    "list",
    "map",
    "pair",
    "pvec",
    "slice",
    "fn"
  ))) {
    return ext;
  } else {
    return xa_avl_put(nm, true, ext);
  }
}

/// Record an unresolved value reference into `ext` unless it is a non-overridable special form.
// local
[[nodiscard]] AlVal xa_xao_ext_put_val(auto nm, auto ext) {
  if (al_truthy(xa_xao_special_form_p(nm))) {
    return ext;
  } else {
    return xa_avl_put(nm, true, ext);
  }
}

/// Tag macro body symbols as value requirements, resolving unmangled quoted names through `rmap` into `hmap` keys.
// local
[[nodiscard]] AlVal xa_xao_tag_mac_syms(auto syms, auto mmap, auto rmap, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    const auto nm = al_head(syms);
    const auto rhit = al_if(al_is_null(rmap), [&]() { return nullptr; }, [&]() { return xa_avl_get(nm, rmap); });
    if (al_is_null(rhit)) {
      return xa_xao_tag_mac_syms(al_tail(syms), mmap, rmap, al_cons(al_cons(nullptr, nm), acc));
    } else if (al_is_null(xa_avl_get(nm, mmap))) {
      return xa_xao_tag_mac_syms(
        al_tail(syms),
        mmap,
        rmap,
        al_cons(al_cons(nullptr, al_string_downcase(al_str(al_tail(rhit)))), acc)
      );
    } else {
      return xa_xao_tag_mac_syms(
        al_tail(syms),
        mmap,
        rmap,
        al_cons(al_cons(nullptr, al_string_downcase(al_str(al_tail(rhit)))), al_cons(al_cons(nullptr, nm), acc))
      );
    }
  }
}

/// Transitive reachability closure collecting reached helpers/types and all unresolved external refs (including symbols
/// surfaced when expanding macros in `mmap`, resolved through `rmap`), returning `(cons helpers ext-avl)`.
[[nodiscard]] AlVal xa_xao_reach_all_ext(auto todo, auto hmap, auto tmap, auto mmap, auto vseen, auto tseen, auto mseen, auto facc, auto ext, auto rmap) {
  if (al_is_null(todo)) {
    return al_cons(al_reverse(facc), ext);
  } else {
    const auto it = al_head(todo);
    const auto is_treq = al_head(it);
    const auto nm = al_tail(it);
    const auto rem = al_tail(todo);
    if (al_truthy(is_treq)) {
      const auto tvis = al_head(tseen);
      const auto temit = al_tail(tseen);
      if (!(al_is_null(xa_avl_get(nm, tvis)))) {
        return xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap);
      } else {
        const auto hit = xa_avl_get(nm, tmap);
        if (al_is_null(hit)) {
          return xa_xao_reach_all_ext(
            rem,
            hmap,
            tmap,
            mmap,
            vseen,
            al_cons(xa_avl_put(nm, true, tvis), temit),
            mseen,
            facc,
            xa_xao_ext_put_type(nm, ext),
            rmap
          );
        } else {
          const auto tagf = al_tail(hit);
          const auto uid = al_head(tagf);
          const auto hf = al_tail(tagf);
          const auto hnm0 = al_string_downcase(al_str(al_if(al_is_pair(al_nth(int64_t{1}, hf)), [&]() { return al_head(al_nth(int64_t{1}, hf)); }, [&]() { return al_nth(int64_t{1}, hf); })));
          const auto tkey = al_cat(al_str(uid), al_cat(":", hnm0));
          const auto already = (!(al_is_null(xa_avl_get(tkey, temit))));
          const auto tseen1 = al_cons(xa_avl_put(nm, true, tvis), xa_avl_put(tkey, true, temit));
          const auto facc1 = al_if(al_truthy(already), [&]() { return facc; }, [&]() { return al_cons(tagf, facc); });
          const auto hsyms = al_if(al_truthy(already), [&]() { return nullptr; }, [&]() { return xa_xao_tagged_extra_syms(hf, hmap); });
          return xa_xao_reach_all_ext(
            xa_rev_prepend(hsyms, rem),
            hmap,
            tmap,
            mmap,
            vseen,
            tseen1,
            mseen,
            facc1,
            ext,
            rmap
          );
        }
      }
    } else {
      const auto vvis = al_head(vseen);
      const auto vemit = al_tail(vseen);
      if (!(al_is_null(xa_avl_get(nm, vvis)))) {
        return xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap);
      } else {
        const auto mhit = xa_avl_get(nm, mmap);
        if ((!al_is_null(mhit)) && al_is_null(xa_avl_get(nm, mseen))) {
          const auto mf = al_tail(mhit);
          const auto msyms = xa_xao_tag_mac_syms(
            xa_umac_all_syms_loop(al_list(al_tail(al_tail(al_tail(mf)))), nullptr),
            mmap,
            rmap,
            nullptr
          );
          const auto dhit = xa_avl_get(nm, hmap);
          const auto is_data = ((!al_is_null(dhit)) &&
            al_is_pair(al_tail(dhit)) &&
            al_is_pair(al_tail(al_tail(dhit))) &&
            al_is_sym(al_head(al_tail(al_tail(dhit)))) &&
            al_equal(al_string_downcase(al_str(al_head(al_tail(al_tail(dhit))))), "data"));
          const auto todo1 = xa_rev_prepend(msyms, rem);
          return xa_xao_reach_all_ext(
            al_if(al_truthy(is_data), [&]() { return al_cons(it, todo1); }, [&]() { return todo1; }),
            hmap,
            tmap,
            mmap,
            al_if(al_truthy(is_data), [&]() { return vseen; }, [&]() { return al_cons(xa_avl_put(nm, true, vvis), vemit); }),
            tseen,
            xa_avl_put(nm, true, mseen),
            facc,
            ext,
            rmap
          );
        } else {
          const auto hit = xa_avl_get(nm, hmap);
          if (al_is_null(hit)) {
            return xa_xao_reach_all_ext(
              rem,
              hmap,
              tmap,
              mmap,
              al_cons(xa_avl_put(nm, true, vvis), vemit),
              tseen,
              mseen,
              facc,
              xa_xao_ext_put_val(nm, ext),
              rmap
            );
          } else {
            const auto tagf = al_tail(hit);
            const auto uid = al_head(tagf);
            const auto hf = al_tail(tagf);
            const auto hhd = al_string_downcase(al_str(al_head(hf)));
            const auto is_type = (al_equal(hhd, "struct") ||
              al_equal(hhd, "defstruct") ||
              al_equal(hhd, "data") ||
              al_equal(hhd, "type"));
            const auto hnm0 = al_string_downcase(al_str(al_if(al_is_pair(al_nth(int64_t{1}, hf)), [&]() { return al_head(al_nth(int64_t{1}, hf)); }, [&]() { return al_nth(int64_t{1}, hf); })));
            const auto fkey = al_cat(al_str(uid), al_cat(":", hnm0));
            if (al_truthy(is_type)) {
              const auto tvis = al_head(tseen);
              const auto temit = al_tail(tseen);
              const auto already = (!(al_is_null(xa_avl_get(fkey, temit))));
              const auto vseen1 = al_cons(xa_avl_put(nm, true, vvis), vemit);
              const auto tseen1 = al_cons(tvis, xa_avl_put(fkey, true, temit));
              const auto facc1 = al_if(al_truthy(already), [&]() { return facc; }, [&]() { return al_cons(tagf, facc); });
              const auto hsyms = al_if(al_truthy(already), [&]() { return nullptr; }, [&]() { return xa_xao_tagged_extra_syms(hf, hmap); });
              return xa_xao_reach_all_ext(
                xa_rev_prepend(hsyms, rem),
                hmap,
                tmap,
                mmap,
                vseen1,
                tseen1,
                mseen,
                facc1,
                ext,
                rmap
              );
            } else {
              const auto already = (!(al_is_null(xa_avl_get(fkey, vemit))));
              const auto vseen1 = al_cons(xa_avl_put(nm, true, vvis), xa_avl_put(fkey, true, vemit));
              const auto facc1 = al_if(al_truthy(already), [&]() { return facc; }, [&]() { return al_cons(tagf, facc); });
              const auto is_def = (al_equal(hhd, "def") ||
                al_equal(hhd, "defun") ||
                al_equal(hhd, "def-") ||
                al_equal(hhd, "defun-local"));
              const auto hbody = al_if((al_truthy(is_def) && al_is_null(already)), [&]() { return al_nth(int64_t{4}, xa_split_defun_sig(al_tail(al_tail(al_tail(hf))))); }, [&]() { return nullptr; });
              const auto hlex = al_if((al_truthy(is_def) && al_is_null(already)), [&]() { return xa_umac_bind_ps_avl(al_nth(int64_t{2}, hf), nullptr); }, [&]() { return nullptr; });
              const auto hsyms0 = [&]() -> AlVal {
                if (al_truthy(already)) {
                  return nullptr;
                } else {
                  return xa_umac_tag_val_syms(
                    xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, nullptr), nullptr),
                    nullptr
                  );
                }
              }();
              const auto hsyms = al_if(al_truthy(already), [&]() { return nullptr; }, [&]() { return xa_rev_prepend(xa_xao_tagged_extra_syms(hf, hmap), hsyms0); });
              return xa_xao_reach_all_ext(
                xa_rev_prepend(hsyms, rem),
                hmap,
                tmap,
                mmap,
                vseen1,
                tseen,
                mseen,
                facc1,
                ext,
                rmap
              );
            }
          }
        }
      }
    }
  }
}

/// Transitive reachability closure across all XAO units collecting every helper and type needed by exported macros.
[[nodiscard]] AlVal xa_xao_reach_all(auto todo, auto hmap, auto tmap, auto mmap, auto vseen, auto tseen, auto mseen, auto facc) {
  return al_head(xa_xao_reach_all_ext(
    todo,
    hmap,
    tmap,
    mmap,
    vseen,
    tseen,
    mseen,
    facc,
    nullptr,
    nullptr
  ));
}

/// Identify macro-generating macros (macros whose bodies mention `defmacro`) requiring pre-harvesting across units.
[[nodiscard]] AlVal xa_xao_macgen_set(auto tmacs, auto acc) {
  if (al_is_null(tmacs)) {
    return acc;
  } else {
    const auto mf = al_tail(al_head(tmacs));
    const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
    const auto all_s = xa_umac_all_syms_loop(al_list(al_tail(al_tail(al_tail(mf)))), nullptr);
    if (xa_xao_sym_in_list_p("defmacro", all_s)) {
      return xa_xao_macgen_set(al_tail(tmacs), xa_avl_put(mnm, true, acc));
    } else {
      return xa_xao_macgen_set(al_tail(tmacs), acc);
    }
  }
}

/// Find top-level calls to macro-generating macros in a unit so their generated `defmacro`s can be harvested.
[[nodiscard]] AlVal xa_xao_pick_top_calls(auto forms, auto mgset, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!(al_is_null(xa_avl_get(al_string_downcase(al_str(al_head(f))), mgset))))) {
      return xa_xao_pick_top_calls(al_tail(forms), mgset, al_cons(f, acc));
    } else {
      return xa_xao_pick_top_calls(al_tail(forms), mgset, acc);
    }
  }
}

/// Strip leading unit-id tags from `(uid . form)` pairs.
[[nodiscard]] AlVal xa_xao_strip_tags(auto tforms, auto acc) {
  if (al_is_null(tforms)) {
    return al_reverse(acc);
  } else {
    return xa_xao_strip_tags(al_tail(tforms), al_cons(al_tail(al_head(tforms)), acc));
  }
}

/// Validate and collect exported `defmacro` forms produced by expanding macro-generating calls in a unit.
[[nodiscard]] AlVal xa_xao_pick_gen_macs(auto forms, auto uid, auto mod_exps, auto rmap, auto mset, auto acc) {
  if (al_is_null(forms)) {
    return al_cons(mset, acc);
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_umac_form_is_defmacro_p(f))) {
      if (al_is_null(xa_proper_list_p(f)) ||
        (xa_list_len(f) < int64_t{4}) ||
        al_is_null(al_is_sym(al_nth(int64_t{1}, f)))) {
        throw std::runtime_error(al_str("Malformed defmacro: expected (defmacro name (params...) body...)"));
      } else {
        const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
        const auto body = al_tail(al_tail(al_tail(f)));
        if (al_truthy(xa_umac_reserved_p(mnm))) {
          throw std::runtime_error(al_str(al_cat("Cannot define defmacro with reserved name: ", mnm)));
        } else if (!(al_is_null(xa_avl_get(mnm, mset)))) {
          throw std::runtime_error(al_str(al_cat("Duplicate defmacro: ", mnm)));
        } else if (al_is_pair(al_tail(body)) && al_truthy(xa_umac_cap_spec_p(al_head(body)))) {
          throw std::runtime_error(al_str(al_cat("defmacro must be pure; capability annotations are not allowed on ", mnm)));
        } else {
          [[maybe_unused]] const auto _pchk = xa_umac_parse_params_loop(al_nth(int64_t{2}, f), nullptr, nullptr, mnm);
          if (al_truthy(xa_xao_mac_exported_p(f, mod_exps))) {
            const auto nf = xa_xao_arw_mac_form(f, rmap);
            return xa_xao_pick_gen_macs(
              al_tail(forms),
              uid,
              mod_exps,
              rmap,
              xa_avl_put(mnm, true, mset),
              al_cons(al_cons(uid, nf), acc)
            );
          } else {
            return xa_xao_pick_gen_macs(al_tail(forms), uid, mod_exps, rmap, mset, acc);
          }
        }
      }
    } else {
      return xa_xao_pick_gen_macs(al_tail(forms), uid, mod_exps, rmap, mset, acc);
    }
  }
}

/// Expand top-level macro-generating calls across all XAO units to harvest dynamically generated cross-unit `defmacro`s.
// effects: !jit
[[nodiscard]] AlVal xa_xao_harvest_macgen_units(auto uinfos, auto mgset, auto base_forms, auto base_mset, auto rmaps, auto mset, auto acc) {
  if (al_is_null(uinfos)) {
    return acc;
  } else {
    const auto ui = al_head(uinfos);
    const auto uid = al_nth(int64_t{0}, ui);
    const auto mod_exps = al_nth(int64_t{1}, ui);
    const auto uforms = al_nth(int64_t{2}, ui);
    const auto calls = xa_xao_pick_top_calls(uforms, mgset, nullptr);
    if (al_is_null(calls)) {
      return xa_xao_harvest_macgen_units(
        al_tail(uinfos),
        mgset,
        base_forms,
        base_mset,
        rmaps,
        mset,
        acc
      );
    } else {
      const auto start_id = (xa_umac_max_mg_loop(al_list(base_forms, calls), int64_t{0}) + int64_t{1});
      const auto combined = xa_append_fast(base_forms, al_cons(al_list(al_sym("__xa_xao_unit_sep__")), calls));
      const auto res = xa_xao_run_base_waves(
        combined,
        base_mset,
        start_id,
        int64_t{0},
        true,
        xa_umac_total_fuel()
      );
      if (al_is_null(al_head(res))) {
        throw std::runtime_error(al_str(al_cat("Macro expansion error: ", al_tail(res))));
      } else {
        const auto out = xa_xao_after_sep(al_tail(res));
        const auto rhit = xa_avl_get(al_str(uid), rmaps);
        const auto urmap = al_if(al_is_null(rhit), [&]() { return nullptr; }, [&]() { return al_tail(rhit); });
        const auto pk = xa_xao_pick_gen_macs(out, uid, mod_exps, urmap, mset, acc);
        return xa_xao_harvest_macgen_units(
          al_tail(uinfos),
          mgset,
          base_forms,
          base_mset,
          rmaps,
          al_head(pk),
          al_tail(pk)
        );
      }
    }
  }
}

/// Strip type/refinement wrappers from a parameter list to build forwarding alias definitions.
[[nodiscard]] AlVal xa_xao_param_names_only(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_xao_param_names_only(
      al_tail(ps),
      al_cons(al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; }), acc)
    );
  }
}

/// Argument list a forwarding alias passes on: the bound parameter names only. The `&rest` marker names no
/// value, so it is dropped here while the alias keeps it in its own parameter list, and the rest parameter
/// (`&rest (xs (list T))` -> `xs`) forwards as the one positional slot that holds its list.
[[nodiscard]] AlVal xa_xao_param_args_only(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_xif_rest_marker_p(al_head(ps)))) {
    return xa_xao_param_args_only(al_tail(ps), acc);
  } else {
    const auto p = al_head(ps);
    return xa_xao_param_args_only(
      al_tail(ps),
      al_cons(al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; }), acc)
    );
  }
}

/// Body a forwarding alias calls its target with. A variadic alias forwards through `apply` so the rest
/// list it received is spread back into the target's rest slot; a plain call would hand that list on as
/// one more extra argument and the variadic lowering would pack it a second time.
[[nodiscard]] AlVal xa_xao_alias_call(auto msym, auto ps, auto pargs) {
  if (xa_rest_marker_idx(ps, int64_t{0}) < int64_t{0}) {
    return al_cons(msym, pargs);
  } else {
    return al_cons(al_sym("apply"), al_cons(msym, pargs));
  }
}

/// Generate `xao-pre-alias` forwarding stubs for public helpers referenced by macro-generating macros.
[[nodiscard]] AlVal xa_xao_collect_mg_pub_syms(auto syms, auto pub_raw, auto seen, auto extra_todo, auto aliases) {
  if (al_is_null(syms)) {
    return al_list(seen, extra_todo, aliases);
  } else {
    const auto nm = al_head(syms);
    if (!(al_is_null(xa_avl_get(nm, seen)))) {
      return xa_xao_collect_mg_pub_syms(al_tail(syms), pub_raw, seen, extra_todo, aliases);
    } else {
      const auto hit = xa_avl_get(nm, pub_raw);
      if (al_is_null(hit)) {
        return xa_xao_collect_mg_pub_syms(al_tail(syms), pub_raw, seen, extra_todo, aliases);
      } else {
        const auto info = al_tail(hit);
        const auto huid = al_nth(int64_t{0}, info);
        const auto onm = al_nth(int64_t{1}, info);
        const auto ps = xa_xao_param_names_only(al_nth(int64_t{2}, info), nullptr);
        const auto pargs = xa_xao_param_args_only(al_nth(int64_t{2}, info), nullptr);
        const auto msym = al_nth(int64_t{3}, info);
        const auto fdef = al_list(al_sym("def"), al_sym(onm), ps, xa_xao_alias_call(msym, ps, pargs));
        const auto aitem = al_list(al_sym("xao-pre-alias"), huid, onm, fdef);
        return xa_xao_collect_mg_pub_syms(
          al_tail(syms),
          pub_raw,
          xa_avl_put(nm, true, seen),
          al_cons(al_cons(nullptr, al_string_downcase(al_str(msym))), extra_todo),
          al_cons(aitem, aliases)
        );
      }
    }
  }
}

/// Collect public helper forwarding aliases across all macro-generating macros.
[[nodiscard]] AlVal xa_xao_collect_mg_pub(auto tmacs, auto mgset, auto pub_raw, auto seen, auto extra_todo, auto aliases) {
  if (al_is_null(tmacs)) {
    return al_list(seen, extra_todo, aliases);
  } else {
    const auto tm = al_head(tmacs);
    const auto mf = al_tail(tm);
    const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
    if (al_is_null(xa_avl_get(mnm, mgset))) {
      return xa_xao_collect_mg_pub(al_tail(tmacs), mgset, pub_raw, seen, extra_todo, aliases);
    } else {
      const auto all_s = xa_umac_all_syms_loop(al_list(al_tail(al_tail(al_tail(mf)))), nullptr);
      const auto r = xa_xao_collect_mg_pub_syms(all_s, pub_raw, seen, extra_todo, aliases);
      return xa_xao_collect_mg_pub(
        al_tail(tmacs),
        mgset,
        pub_raw,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Generate `xao-pre-alias` forwarding stubs for unambiguous unit-private helpers referenced by macro-generating macros.
[[nodiscard]] AlVal xa_xao_collect_mg_priv_syms(auto syms, auto muid, auto priv_raw, auto pub_raw, auto seen, auto priv_owners, auto extra_todo, auto aliases) {
  if (al_is_null(syms)) {
    return al_list(seen, priv_owners, extra_todo, aliases);
  } else {
    const auto nm = al_head(syms);
    const auto phit = xa_avl_get(al_cat(al_str(muid), al_cat(":", nm)), priv_raw);
    if (al_is_null(phit) || (!(al_is_null(xa_avl_get(nm, pub_raw))))) {
      return xa_xao_collect_mg_priv_syms(
        al_tail(syms),
        muid,
        priv_raw,
        pub_raw,
        seen,
        priv_owners,
        extra_todo,
        aliases
      );
    } else {
      const auto info = al_tail(phit);
      const auto huid = al_nth(int64_t{0}, info);
      const auto ohit = xa_avl_get(nm, priv_owners);
      if ((!al_is_null(ohit)) && (!(al_equal(al_tail(ohit), huid)))) {
        throw std::runtime_error(al_str(al_cat("Ambiguous cross-unit private macro-generator helper: ", nm)));
      } else if (!(al_is_null(xa_avl_get(nm, seen)))) {
        return xa_xao_collect_mg_priv_syms(
          al_tail(syms),
          muid,
          priv_raw,
          pub_raw,
          seen,
          priv_owners,
          extra_todo,
          aliases
        );
      } else {
        const auto onm = al_nth(int64_t{1}, info);
        const auto ps = xa_xao_param_names_only(al_nth(int64_t{2}, info), nullptr);
        const auto pargs = xa_xao_param_args_only(al_nth(int64_t{2}, info), nullptr);
        const auto msym = al_nth(int64_t{3}, info);
        const auto fdef = al_list(al_sym("def"), al_sym(onm), ps, xa_xao_alias_call(msym, ps, pargs));
        const auto aitem = al_list(al_sym("xao-pre-alias"), huid, onm, fdef);
        return xa_xao_collect_mg_priv_syms(
          al_tail(syms),
          muid,
          priv_raw,
          pub_raw,
          xa_avl_put(nm, true, seen),
          xa_avl_put(nm, huid, priv_owners),
          al_cons(al_cons(nullptr, al_string_downcase(al_str(msym))), extra_todo),
          al_cons(aitem, aliases)
        );
      }
    }
  }
}

/// Collect private helper forwarding aliases across all macro-generating macros.
[[nodiscard]] AlVal xa_xao_collect_mg_priv(auto tmacs, auto mgset, auto priv_raw, auto pub_raw, auto seen, auto priv_owners, auto extra_todo, auto aliases) {
  if (al_is_null(tmacs)) {
    return al_cons(extra_todo, al_reverse(aliases));
  } else {
    const auto tm = al_head(tmacs);
    const auto muid = al_head(tm);
    const auto mf = al_tail(tm);
    const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
    if (al_is_null(xa_avl_get(mnm, mgset))) {
      return xa_xao_collect_mg_priv(
        al_tail(tmacs),
        mgset,
        priv_raw,
        pub_raw,
        seen,
        priv_owners,
        extra_todo,
        aliases
      );
    } else {
      const auto all_s = xa_umac_all_syms_loop(al_list(al_tail(al_tail(al_tail(mf)))), nullptr);
      const auto r = xa_xao_collect_mg_priv_syms(
        all_s,
        muid,
        priv_raw,
        pub_raw,
        seen,
        priv_owners,
        extra_todo,
        aliases
      );
      return xa_xao_collect_mg_priv(
        al_tail(tmacs),
        mgset,
        priv_raw,
        pub_raw,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r)
      );
    }
  }
}

/// Collect both public and private forwarding aliases needed by macro-generating macros.
[[nodiscard]] AlVal xa_xao_collect_mg_aliases(auto tmacs, auto mgset, auto priv_raw, auto pub_raw) {
  const auto pr = xa_xao_collect_mg_pub(tmacs, mgset, pub_raw, nullptr, nullptr, nullptr);
  return xa_xao_collect_mg_priv(
    tmacs,
    mgset,
    priv_raw,
    pub_raw,
    al_nth(int64_t{0}, pr),
    nullptr,
    al_nth(int64_t{1}, pr),
    al_nth(int64_t{2}, pr)
  );
}

/// Wrap unit-tagged prelude forms as `(xao-pre-item uid form)` records for per-unit filtering.
[[nodiscard]] AlVal xa_xao_wrap_pre_items(auto tforms, auto acc) {
  if (al_is_null(tforms)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(tforms);
    return xa_xao_wrap_pre_items(
      al_tail(tforms),
      al_cons(al_list(al_sym("xao-pre-item"), al_head(it), al_tail(it)), acc)
    );
  }
}

/// Build an AVL set of lowercase macro names from unit-tagged macro records.
[[nodiscard]] AlVal xa_xao_mac_names_set(auto tmacs, auto acc) {
  if (al_is_null(tmacs)) {
    return acc;
  } else {
    const auto mnm = al_string_downcase(al_str(al_nth(int64_t{1}, al_tail(al_head(tmacs)))));
    return xa_xao_mac_names_set(al_tail(tmacs), xa_avl_put(mnm, true, acc));
  }
}

/// Recover the original unmangled function name from a `__xam_p<uid>_<name>` prelude helper symbol.
[[nodiscard]] AlVal xa_xao_mangled_orig_name(auto s) {
  const auto low = al_string_downcase(s);
  const auto n = al_len(low);
  if (al_truthy(xa_umac_xam_pre_p(low))) {
    const auto us = al_string_find(low, "_", int64_t{7});
    if ((us > int64_t{7}) && ((us + int64_t{1}) < n)) {
      return al_sub(low, (us + int64_t{1}), n);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Build `xao-pre-alias` stubs so unmangled public helper names remain callable in macro-expanded code across units.
[[nodiscard]] AlVal xa_xao_collect_pub_aliases(auto helpers, auto pub_raw, auto seen, auto acc) {
  if (al_is_null(helpers)) {
    return al_cons(seen, al_reverse(acc));
  } else {
    const auto it = al_head(helpers);
    const auto hf = al_tail(it);
    if (al_truthy(xa_xao_is_mangled_helper_p(hf))) {
      const auto onm = xa_xao_mangled_orig_name(al_str(xa_def_hdr_name(al_nth(int64_t{1}, hf))));
      if (al_is_null(onm) || (!(al_is_null(xa_avl_get(onm, seen))))) {
        return xa_xao_collect_pub_aliases(al_tail(helpers), pub_raw, seen, acc);
      } else {
        const auto hit = xa_avl_get(onm, pub_raw);
        if (al_is_null(hit) || (!(al_equal(al_nth(int64_t{0}, al_tail(hit)), al_head(it))))) {
          return xa_xao_collect_pub_aliases(al_tail(helpers), pub_raw, seen, acc);
        } else {
          const auto info = al_tail(hit);
          const auto huid = al_nth(int64_t{0}, info);
          const auto ps = xa_xao_param_names_only(al_nth(int64_t{2}, info), nullptr);
          const auto pargs = xa_xao_param_args_only(al_nth(int64_t{2}, info), nullptr);
          const auto msym = al_nth(int64_t{3}, info);
          const auto fdef = al_list(al_sym("def"), al_sym(onm), ps, xa_xao_alias_call(msym, ps, pargs));
          const auto aitem = al_list(al_sym("xao-pre-alias"), huid, onm, fdef);
          return xa_xao_collect_pub_aliases(
            al_tail(helpers),
            pub_raw,
            xa_avl_put(onm, true, seen),
            al_cons(aitem, acc)
          );
        }
      }
    } else {
      return xa_xao_collect_pub_aliases(al_tail(helpers), pub_raw, seen, acc);
    }
  }
}

/// Encode the outer namespace as plain reader data: module flattening needs names/arities, not an AVL object.
[[nodiscard]] AlVal xa_xao_pre_type_entries(auto keys, auto types, auto acc) {
  if (al_is_null(keys)) {
    return al_reverse(acc);
  } else {
    const auto key = al_head(keys);
    return xa_xao_pre_type_entries(
      al_tail(keys),
      types,
      al_cons(al_list(key, al_tail(xa_avl_get(key, types))), acc)
    );
  }
}

/// Include the outer type and module headers in the prelude so consumers use the same struct field syntax and cross-unit imports as prelude extraction.
// effects: !jit
[[nodiscard]] AlVal xa_xao_macro_prelude(auto units) {
  const auto outer_types = xa_xao_prescan_types(units, nullptr);
  const auto outer_mods = xa_xao_prescan_mods(units, nullptr, nullptr);
  const auto items0 = xa_xao_macro_prelude_with_types(units, outer_types, outer_mods);
  const auto items1 = al_if((al_truthy(items0) && al_truthy(outer_mods)), [&]() { return al_cons(al_list(al_sym("xao-pre-mods"), xa_xao_mod_metas_to_entries(outer_mods, nullptr)), items0); }, [&]() { return items0; });
  if (al_truthy(items1) && al_truthy(outer_types)) {
    return al_cons(al_list(
      al_sym("xao-pre-types"),
      xa_xao_pre_type_entries(
        xa_avl_keys_stk(al_list(outer_types), nullptr),
        outer_types,
        nullptr
      )
    ), items1);
  } else {
    return items1;
  }
}

/// Build the shared cross-unit macro prelude (`xao-pre-item`/`xao-pre-alias` records) for incremental multi-file XAO builds,
/// including cross-unit pure helpers called by module-private `defmacro`s.
// effects: !jit
[[nodiscard]] AlVal xa_xao_macro_prelude_with_types(auto units, auto outer_types, auto outer_mods) {
  const auto p1 = xa_xao_pass1_units(units, int64_t{0}, nullptr, nullptr, outer_types, outer_mods);
  const auto pub_rmap = al_head(p1);
  const auto uinfos = al_tail(p1);
  const auto p2 = xa_xao_pass2_units(
    uinfos,
    pub_rmap,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    al_cons(nullptr, nullptr),
    nullptr
  );
  const auto tmacs0 = al_nth(int64_t{0}, p2);
  const auto hmap = al_nth(int64_t{1}, p2);
  const auto tmap = al_nth(int64_t{2}, p2);
  const auto raw_pair = al_nth(int64_t{3}, p2);
  const auto priv_raw = al_head(raw_pair);
  const auto pub_raw = al_tail(raw_pair);
  const auto rmaps = al_nth(int64_t{4}, p2);
  const auto mmap0 = xa_xao_index_mac_map(tmacs0, nullptr);
  const auto priv_ext_h = xa_xao_collect_priv_ext_helpers(uinfos, rmaps, hmap, tmap, mmap0, nullptr, nullptr);
  if (al_is_null(tmacs0) && al_is_null(priv_ext_h)) {
    return nullptr;
  } else {
    const auto todo0 = xa_xao_seed_mac_syms(tmacs0, hmap, tmap, nullptr);
    const auto helpers0a = al_head(xa_xao_reach_all_ext(
      todo0,
      hmap,
      tmap,
      mmap0,
      al_cons(nullptr, nullptr),
      al_cons(nullptr, nullptr),
      nullptr,
      nullptr,
      nullptr,
      pub_rmap
    ));
    const auto helpers0 = al_if(al_is_null(priv_ext_h), [&]() { return helpers0a; }, [&]() { return al_tail(xa_xao_dedup_tagged_helpers(xa_append_fast(helpers0a, priv_ext_h), nullptr, nullptr)); });
    const auto mgset = xa_xao_macgen_set(tmacs0, nullptr);
    if (al_is_null(mgset)) {
      const auto pal = xa_xao_collect_pub_aliases(helpers0, pub_raw, nullptr, nullptr);
      const auto items = xa_xao_wrap_pre_items(xa_append_fast(helpers0, tmacs0), nullptr);
      return xa_append_fast(items, al_tail(pal));
    } else {
      const auto alr = xa_xao_collect_mg_aliases(tmacs0, mgset, priv_raw, pub_raw);
      const auto al_todo = al_head(alr);
      const auto mg_aliases = al_tail(alr);
      const auto base_forms = xa_append_fast(xa_xao_strip_tags(helpers0, nullptr), xa_xao_strip_tags(tmacs0, nullptr));
      const auto mset0 = xa_xao_mac_names_set(tmacs0, nullptr);
      const auto extra_tmacs = xa_xao_harvest_macgen_units(uinfos, mgset, base_forms, mset0, rmaps, mset0, nullptr);
      const auto tmacs1 = al_if(al_is_null(extra_tmacs), [&]() { return tmacs0; }, [&]() { return xa_append_fast(tmacs0, al_reverse(extra_tmacs)); });
      const auto mmap1 = xa_xao_index_mac_map(tmacs1, nullptr);
      const auto todo1 = xa_rev_prepend(al_todo, xa_xao_seed_mac_syms(tmacs1, hmap, tmap, nullptr));
      const auto helpers1a = al_head(xa_xao_reach_all_ext(
        todo1,
        hmap,
        tmap,
        mmap1,
        al_cons(nullptr, nullptr),
        al_cons(nullptr, nullptr),
        nullptr,
        nullptr,
        nullptr,
        pub_rmap
      ));
      const auto helpers1 = al_if(al_is_null(priv_ext_h), [&]() { return helpers1a; }, [&]() { return al_tail(xa_xao_dedup_tagged_helpers(xa_append_fast(helpers1a, priv_ext_h), nullptr, nullptr)); });
      const auto mg_seen = xa_xao_alias_names_set(mg_aliases, nullptr);
      const auto pal = xa_xao_collect_pub_aliases(helpers1, pub_raw, mg_seen, nullptr);
      const auto items = xa_xao_wrap_pre_items(xa_append_fast(helpers1, tmacs1), nullptr);
      return xa_append_fast(items, xa_append_fast(mg_aliases, al_tail(pal)));
    }
  }
}

/// Validate that every entry in `srcs` is a string and count the list length before parallel parsing.
[[nodiscard]] AlVal xa_xao_check_unit_srcs(auto srcs, auto n) {
  if (al_is_null(srcs)) {
    return n;
  } else if (al_is_null(al_is_pair(srcs))) {
    throw std::runtime_error(al_str("Malformed XAO unit source entry"));
  } else if (al_is_null(al_is_str(al_head(srcs)))) {
    throw std::runtime_error(al_str("Malformed XAO unit source entry"));
  } else {
    return xa_xao_check_unit_srcs(al_tail(srcs), al_fx_add(n, int64_t{1}));
  }
}

/// Worker parsing one XAO unit source string, returning sentinel `'__xa_deep_unit` when AST nesting exceeds safe IPC depth 200.
[[nodiscard]] AlVal xa_xao_parse_unit_worker(auto s) {
  const auto parsed = xa_std_parse_lisp(s);
  if (al_truthy(xa_ast_exceeds_depth_p(parsed, int64_t{200}))) {
    return al_sym("__xa_deep_unit");
  } else {
    return parsed;
  }
}

/// Reconstruct parsed unit list from worker results, sequentially re-parsing any unit flagged `'__xa_deep_unit` on the main thread.
[[nodiscard]] AlVal xa_xao_vec_to_list_rev(auto v, auto srcv, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto it = al_at(v, i);
    const auto val = al_if(al_eq(it, al_sym("__xa_deep_unit")), [&]() { return xa_std_parse_lisp(al_at(srcv, i)); }, [&]() { return it; });
    return xa_xao_vec_to_list_rev(v, srcv, al_fx_sub(i, int64_t{1}), al_cons(val, acc));
  }
}

/// Parse a list of unit source strings into S-expression lists for `xa-xao-macro-prelude-srcs`, using `pmap-vec` for >=4 units.
[[nodiscard]] AlVal xa_xao_parse_unit_srcs(auto srcs, auto acc) {
  if (al_is_null(acc) && al_is_pair(srcs)) {
    const auto n = xa_xao_check_unit_srcs(srcs, int64_t{0});
    if (n >= int64_t{4}) {
      const auto srcv = xa_air_list_to_vec(srcs);
      const auto pv = al_pmap(xa_xao_parse_unit_worker, srcv);
      return xa_xao_vec_to_list_rev(pv, srcv, al_fx_sub(al_len(pv), int64_t{1}), nullptr);
    } else {
      return xa_xao_parse_unit_srcs_seq(srcs, nullptr);
    }
  } else {
    return xa_xao_parse_unit_srcs_seq(srcs, acc);
  }
}

/// Sequential fallback parsing unit source strings into S-expression lists.
[[nodiscard]] AlVal xa_xao_parse_unit_srcs_seq(auto srcs, auto acc) {
  if (al_is_null(srcs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(srcs))) {
    throw std::runtime_error(al_str("Malformed XAO unit source entry"));
  } else {
    const auto s = al_head(srcs);
    if (al_is_null(al_is_str(s))) {
      throw std::runtime_error(al_str("Malformed XAO unit source entry"));
    } else {
      return xa_xao_parse_unit_srcs_seq(al_tail(srcs), al_cons(xa_std_parse_lisp(s), acc));
    }
  }
}

/// Convenience entrypoint building the cross-unit XAO macro prelude directly from raw source strings.
// effects: !jit
[[nodiscard]] AlVal xa_xao_macro_prelude_srcs(auto unit_srcs) {
  return xa_xao_macro_prelude(xa_xao_parse_unit_srcs(unit_srcs, nullptr));
}

/// Build an AVL set of original function names covered by a list of `xao-pre-alias` items.
[[nodiscard]] AlVal xa_xao_alias_names_set(auto aliases, auto acc) {
  if (al_is_null(aliases)) {
    return acc;
  } else {
    return xa_xao_alias_names_set(
      al_tail(aliases),
      xa_avl_put(al_nth(int64_t{2}, al_head(aliases)), true, acc)
    );
  }
}

/// Slice a combined prelude+unit form list to return only the expanded forms following `__xa_xao_unit_sep__`.
[[nodiscard]] AlVal xa_xao_after_sep(auto forms) {
  if (al_is_null(forms)) {
    throw std::runtime_error(al_str("Internal error: XAO macro unit separator missing"));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "__xa_xao_unit_sep__")) {
      return al_tail(forms);
    } else {
      return xa_xao_after_sep(al_tail(forms));
    }
  }
}

/// Collect all function, struct-op, and data-op names locally defined in a unit to avoid colliding with prelude aliases.
[[nodiscard]] AlVal xa_xao_unit_fn_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_truthy(xa_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local")) &&
        (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, f)))))) {
        return xa_xao_unit_fn_names(
          al_tail(forms),
          xa_avl_put(
            al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f)))),
            true,
            acc
          )
        );
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Struct error");
        const auto sn = al_nth(int64_t{0}, hinfo);
        const auto tpset = xa_str_list_to_avl(al_nth(int64_t{2}, hinfo), nullptr);
        const auto fields = xa_mac_struct_fields_in_with(f, nullptr, tpset);
        [[maybe_unused]] const auto _x_th_1 = xa_avl_put(al_cat("make-", sn), true, xa_avl_put(al_cat(sn, "-p"), true, acc));
        [[maybe_unused]] const auto _x_th_2 = xa_umac_add_struct_ops(sn, fields, true, _x_th_1);
        return xa_xao_unit_fn_names(al_tail(forms), _x_th_2);
      } else if (al_equal(hn, "data") &&
        (xa_list_len(f) >= int64_t{3}) &&
        (al_is_sym(al_nth(int64_t{1}, f)) ||
          (al_is_pair(al_nth(int64_t{1}, f)) && al_is_sym(al_head(al_nth(int64_t{1}, f)))))) {
        const auto hinfo = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Data error");
        const auto tn = al_nth(int64_t{0}, hinfo);
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = xa_avl_put(al_cat(tn, "-p"), true, _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_umac_add_data_ops(al_tail(al_tail(f)), true, _x_th_2);
        return xa_xao_unit_fn_names(al_tail(forms), _x_th_3);
      } else {
        return xa_xao_unit_fn_names(al_tail(forms), acc);
      }
    } else {
      return xa_xao_unit_fn_names(al_tail(forms), acc);
    }
  }
}

/// Check whether a form is a mangled `(def __xam_p<uid>_<name> ...)` prelude helper definition.
[[nodiscard]] AlVal xa_xao_is_mangled_helper_p(auto f) {
  const auto fn = [&]() -> AlVal {
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "def")) {
      return xa_def_hdr_name(al_nth(int64_t{1}, f));
    } else {
      return nullptr;
    }
  }();
  return al_and((!al_is_null(fn)), [&]() -> AlVal { return xa_umac_xam_pre_p(al_str(fn)); });
}

/// Filter cross-unit prelude items for a specific unit, dropping its own non-mangled items and any shadowed aliases.
[[nodiscard]] AlVal xa_xao_extract_other_prelude(auto pitems, auto uid_str, auto ufn_names, auto acc) {
  if (al_is_null(pitems)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(pitems);
    if (al_is_pair(it) && al_truthy(xa_proper_list_p(it)) && al_is_sym(al_head(it))) {
      const auto tag = al_string_downcase(al_str(al_head(it)));
      if (al_equal(tag, "xao-pre-item") && al_equal(xa_list_len(it), int64_t{3})) {
        const auto form = al_nth(int64_t{2}, it);
        if (al_equal(al_str(al_nth(int64_t{1}, it)), uid_str) &&
          al_is_null(xa_xao_is_mangled_helper_p(form))) {
          return xa_xao_extract_other_prelude(al_tail(pitems), uid_str, ufn_names, acc);
        } else {
          return xa_xao_extract_other_prelude(al_tail(pitems), uid_str, ufn_names, al_cons(form, acc));
        }
      } else if (al_equal(tag, "xao-pre-alias") && al_equal(xa_list_len(it), int64_t{4})) {
        if (al_equal(al_str(al_nth(int64_t{1}, it)), uid_str) ||
          (!(al_is_null(xa_avl_get(al_string_downcase(al_str(al_nth(int64_t{2}, it))), ufn_names))))) {
          return xa_xao_extract_other_prelude(al_tail(pitems), uid_str, ufn_names, acc);
        } else {
          return xa_xao_extract_other_prelude(
            al_tail(pitems),
            uid_str,
            ufn_names,
            al_cons(al_nth(int64_t{3}, it), acc)
          );
        }
      } else {
        throw std::runtime_error(al_str("Malformed XAO macro prelude item"));
      }
    } else {
      throw std::runtime_error(al_str("Malformed XAO macro prelude item"));
    }
  }
}

/// Decode only well-formed (name arity) headers before the macro pass uses them for field disambiguation.
[[nodiscard]] AlVal xa_xao_read_pre_types(auto entries, auto acc) {
  if (al_is_null(entries)) {
    return acc;
  } else if (!al_is_pair(entries)) {
    throw std::runtime_error(al_str("Malformed XAO macro prelude type headers"));
  } else {
    const auto e = al_head(entries);
    if (al_is_pair(e) &&
      al_is_str(al_head(e)) &&
      al_is_pair(al_tail(e)) &&
      al_is_null(al_tail(al_tail(e))) &&
      al_is_int(al_nth(int64_t{1}, e)) &&
      al_truthy(xa_fixnum_fits(al_nth(int64_t{1}, e))) &&
      (al_nth(int64_t{1}, e) >= int64_t{0})) {
      return xa_xao_read_pre_types(
        al_tail(entries),
        xa_avl_put(al_string_downcase(al_head(e)), al_nth(int64_t{1}, e), acc)
      );
    } else {
      throw std::runtime_error(al_str("Malformed XAO macro prelude type header"));
    }
  }
}

/// Decode validated `(mname exps typs nullaries macs)` entries from `xao-pre-mods` back into `__xa_mod_meta` records.
[[nodiscard]] AlVal xa_xao_read_pre_mods(auto entries, auto acc) {
  if (al_is_null(entries)) {
    return al_reverse(acc);
  } else if (!al_is_pair(entries)) {
    throw std::runtime_error(al_str("Malformed XAO macro prelude module headers"));
  } else {
    const auto m = al_cons(al_sym("__xa_mod_meta"), al_head(entries));
    if (al_truthy(xa_mod_valid_meta_p(m))) {
      return xa_xao_read_pre_mods(al_tail(entries), al_cons(m, acc));
    } else {
      throw std::runtime_error(al_str("Malformed XAO macro prelude module header"));
    }
  }
}

/// Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude, checking per-wave and
/// post-wave trait collisions against all active macros and unqualified imports; returns `(forms mac-names imp-names)`.
// effects: !jit
[[nodiscard]] AlVal xa_xao_expand_unit_core(auto unit_forms, auto prelude_items, auto unit_idx_str) {
  const auto uforms = xa_norm_vec_lits(unit_forms);
  const auto prelude = xa_norm_vec_lits(prelude_items);
  [[maybe_unused]] const auto _chk1 = xa_check_no_internal_syms_only(uforms);
  [[maybe_unused]] const auto _chk2 = xa_check_no_internal_syms_only(prelude);
  const auto has_types = (al_is_pair(prelude) &&
    al_is_pair(al_head(prelude)) &&
    al_equal(al_head(al_head(prelude)), al_sym("xao-pre-types")));
  [[maybe_unused]] const auto _thdr = [&]() -> AlVal {
    if (al_truthy(has_types) &&
      (!(al_is_pair(al_tail(al_head(prelude))) && al_is_null(al_tail(al_tail(al_head(prelude))))))) {
      throw std::runtime_error(al_str("Malformed XAO macro prelude type headers"));
    } else {
      return true;
    }
  }();
  const auto outer_types = al_if(al_truthy(has_types), [&]() { return xa_xao_read_pre_types(al_nth(int64_t{1}, al_head(prelude)), nullptr); }, [&]() { return nullptr; });
  const auto pitems0 = al_if(al_truthy(has_types), [&]() { return al_tail(prelude); }, [&]() { return prelude; });
  const auto has_mods = (al_is_pair(pitems0) &&
    al_is_pair(al_head(pitems0)) &&
    al_equal(al_head(al_head(pitems0)), al_sym("xao-pre-mods")));
  [[maybe_unused]] const auto _mhdr = [&]() -> AlVal {
    if (al_truthy(has_mods) &&
      (!(al_is_pair(al_tail(al_head(pitems0))) && al_is_null(al_tail(al_tail(al_head(pitems0))))))) {
      throw std::runtime_error(al_str("Malformed XAO macro prelude module headers"));
    } else {
      return true;
    }
  }();
  const auto outer_mods = al_if(al_truthy(has_mods), [&]() { return xa_xao_read_pre_mods(al_nth(int64_t{1}, al_head(pitems0)), nullptr); }, [&]() { return nullptr; });
  const auto pitems = al_if(al_truthy(has_mods), [&]() { return al_tail(pitems0); }, [&]() { return pitems0; });
  [[maybe_unused]] const auto _chk3 = xa_umac_chk_no_xam_pre_only(uforms);
  [[maybe_unused]] const auto _chk3b = xa_umac_chk_no_xam_defs(uforms);
  [[maybe_unused]] const auto _chk3p = xa_umac_chk_no_xam_in(pitems, true);
  [[maybe_unused]] const auto _nchk = xa_mod_chk_nested_modimp(uforms);
  const auto hasm = xa_mod_has_forms_p(uforms);
  const auto other_mods = al_if((al_truthy(hasm) && (!al_is_null(outer_mods))), [&]() { return xa_xao_other_mod_metas(uforms, outer_mods, nullptr); }, [&]() { return nullptr; });
  const auto seed_mods = al_if(al_is_null(other_mods), [&]() { return nullptr; }, [&]() { return xa_mod_ifm_mods(other_mods, nullptr); });
  const auto mres = al_if(al_truthy(hasm), [&]() { return xa_expand_modules_with_mods_ext(uforms, outer_types, seed_mods, nullptr, nullptr); }, [&]() { return al_cons(uforms, nullptr); });
  const auto umforms = al_head(mres);
  const auto top_unqual = al_tail(mres);
  const auto imp_names = al_if(al_is_null(top_unqual), [&]() { return nullptr; }, [&]() { return xa_avl_keys_stk(al_list(top_unqual), nullptr); });
  const auto umchk = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(umforms); }, [&]() { return umforms; });
  const auto ufn_names = xa_xao_unit_fn_names(umchk, nullptr);
  const auto other_p = xa_xao_extract_other_prelude(pitems, unit_idx_str, ufn_names, nullptr);
  const auto pcol = xa_umac_collect_macros(other_p, nullptr, nullptr);
  const auto pmset = al_head(pcol);
  if (al_is_null(xa_umac_has_defmacro_p(uforms)) &&
    al_is_null(hasm) &&
    al_is_null(xa_umac_mentions_any(uforms, pmset))) {
    return al_list(uforms, nullptr, nullptr, nullptr, nullptr);
  } else {
    [[maybe_unused]] const auto _clash0 = xa_umac_chk_fn_macro_clash(umforms, xa_umac_top_macro_names(umforms, nullptr));
    const auto start_id = (xa_umac_max_mg_loop(al_list(other_p, umforms), int64_t{0}) + int64_t{1});
    const auto combined = xa_append_fast(other_p, al_cons(al_list(al_sym("__xa_xao_unit_sep__")), umforms));
    const auto res = xa_umac_run_pass_core(
      combined,
      start_id,
      int64_t{0},
      true,
      nullptr,
      xa_umac_total_fuel(),
      nullptr,
      nullptr,
      top_unqual
    );
    if (al_is_null(al_head(res))) {
      throw std::runtime_error(al_str(al_cat("Macro expansion error: ", al_tail(res))));
    } else {
      const auto uout0 = xa_xao_after_sep(al_nth(int64_t{0}, al_tail(res)));
      const auto hset = al_nth(int64_t{1}, al_tail(res));
      const auto seen_unit = al_nth(int64_t{2}, al_tail(res));
      const auto mac_names = al_if(al_is_null(seen_unit), [&]() { return nullptr; }, [&]() { return xa_avl_keys_stk(al_list(seen_unit), nullptr); });
      const auto uout1 = al_if(al_truthy(hasm), [&]() { return xa_mod_enforce_privs(xa_mh_strip(uout0)); }, [&]() { return uout0; });
      [[maybe_unused]] const auto _chk4 = xa_check_no_internal_ops(uout1);
      return al_list(
        xa_umac_prune_dead_helpers(uout1, hset),
        mac_names,
        imp_names,
        xa_umac_out_privmap(hasm, uout0),
        al_if(al_truthy(hasm), [&]() { return al_head(xa_mod_unit_iface(uforms, other_mods)); }, [&]() { return nullptr; })
      );
    }
  }
}

/// Add `"@t:<sym>"` tags for every symbol in `syms` that is not a unit-local helper or type, constructors named like a
/// special form, builtin type or local macro included, so slicing takes the full prelude whenever a sibling defines it.
/// A unit-local `type` alias declares no constructor, so its name still records `"@c:<sym>"` for a sibling constructor.
[[nodiscard]] AlVal xa_xao_put_type_ext_syms(auto syms, auto hmap, auto tmap, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    const auto nm = al_head(syms);
    const auto thit = xa_avl_get(nm, tmap);
    const auto tag = [&]() -> AlVal {
      if (!(al_is_null(xa_avl_get(nm, hmap)))) {
        return nullptr;
      } else if (al_is_null(thit)) {
        return al_cat("@t:", nm);
      } else if (al_truthy(xa_xao_alias_hit_p(thit))) {
        return al_cat("@c:", nm);
      } else {
        return nullptr;
      }
    }();
    return xa_xao_put_type_ext_syms(
      al_tail(syms),
      hmap,
      tmap,
      al_if(al_is_null(tag), [&]() { return acc; }, [&]() { return xa_avl_put(tag, true, acc); })
    );
  }
}

/// True when a unit-local `tmap` hit is a `type` alias (no generated constructor or predicate that could clash at link).
[[nodiscard]] AlVal xa_xao_alias_hit_p(auto hit) {
  return (al_is_pair(hit) &&
    al_is_pair(al_tail(hit)) &&
    al_is_pair(al_tail(al_tail(hit))) &&
    al_is_sym(al_head(al_tail(al_tail(hit)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(al_tail(hit))))), "type"));
}

/// Collect `"@t:<sym>"` tags over every symbol in exported macro bodies for cross-unit ADT/type fallback matching.
[[nodiscard]] AlVal xa_xao_collect_mac_type_ext_refs(auto tmacs, auto hmap, auto tmap, auto acc) {
  if (al_is_null(tmacs)) {
    return acc;
  } else {
    const auto all_s = xa_umac_all_syms_loop(
      al_list(al_tail(al_tail(al_tail(al_tail(al_head(tmacs)))))),
      nullptr
    );
    return xa_xao_collect_mac_type_ext_refs(
      al_tail(tmacs),
      hmap,
      tmap,
      xa_xao_put_type_ext_syms(all_s, hmap, tmap, acc)
    );
  }
}

/// Add `"@t:<ctor>"` and constructor-only `"@c:<ctor>"` tags for every ADT variant of a top-level `data` form.
[[nodiscard]] AlVal xa_xao_add_data_type_tags(auto vars, auto acc) {
  if (al_is_null(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vn = al_string_downcase(al_str(al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; })));
    return xa_xao_add_data_type_tags(
      al_tail(vars),
      xa_avl_put(al_cat("@c:", vn), true, xa_avl_put(al_cat("@t:", vn), true, acc))
    );
  }
}

/// Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude and prune dead helpers.
// effects: !jit
[[nodiscard]] AlVal xa_xao_expand_unit(auto unit_forms, auto prelude_items, auto unit_idx_str) {
  return al_nth(int64_t{0}, xa_xao_expand_unit_core(unit_forms, prelude_items, unit_idx_str));
}

/// Concatenate a list or single AIR verification/lowering error into a semicolon-separated diagnostic string.
[[nodiscard]] AlVal xa_air_drv_join_errs(auto errs, auto acc) {
  if (al_is_null(errs)) {
    return acc;
  } else if (al_is_pair(errs)) {
    const auto hd = al_head(errs);
    const auto s = al_if(al_is_str(hd), [&]() { return hd; }, [&]() { return al_str(hd); });
    const auto nxt = al_if(al_equal(acc, ""), [&]() { return s; }, [&]() { return xa_cat3(acc, "; ", s); });
    return xa_air_drv_join_errs(al_tail(errs), nxt);
  } else {
    const auto s = al_if(al_is_str(errs), [&]() { return errs; }, [&]() { return al_str(errs); });
    if (al_equal(acc, "")) {
      return s;
    } else {
      return xa_cat3(acc, "; ", s);
    }
  }
}

/// Pick a collision-free synthetic top-level init function name (`__air_top_init[_N]`) not present in `funs`.
[[nodiscard]] AlVal xa_air_pick_top_fn(auto funs, auto idx) {
  const auto cand = al_if((idx == int64_t{0}), [&]() { return "__air_top_init"; }, [&]() { return al_cat("__air_top_init_", al_str(idx)); });
  if (al_is_null(xa_sb_get(cand, funs))) {
    return cand;
  } else {
    return xa_air_pick_top_fn(funs, al_fx_add(idx, int64_t{1}));
  }
}

/// Pick a collision-free XAO top-level init name (`pfx`, then `pfx_N`) absent from both the module's own `funs`
/// and the external-label map, so a user def or import named like the synthetic `xa_top_<obj>` never aliases it.
[[nodiscard]] AlVal xa_air_pick_top_fn_pfx(auto funs, auto ext_map, auto pfx, auto idx) {
  const auto cand = al_if((idx == int64_t{0}), [&]() { return pfx; }, [&]() { return al_cat(pfx, al_cat("_", al_str(idx))); });
  if (al_is_null(xa_sb_get(cand, funs)) &&
    (al_is_null(ext_map) || al_is_null(xa_sb_get(cand, ext_map)))) {
    return cand;
  } else {
    return xa_air_pick_top_fn_pfx(funs, ext_map, pfx, al_fx_add(idx, int64_t{1}));
  }
}

/// Build a map from function name to `(fn-label clo-label arity)` for AIR code generation.
[[nodiscard]] AlVal xa_air_build_fn_lbl_map_loop(auto names, auto cmod, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto fhit = xa_sb_get(fname, xa_cmod_xcmfuns(cmod));
    if (al_is_null(fhit)) {
      return xa_air_build_fn_lbl_map_loop(al_tail(names), cmod, acc);
    } else {
      const auto frec = al_tail(fhit);
      const auto fid = al_head(frec);
      const auto arity = al_nth(int64_t{1}, frec);
      const auto flbl = xa_fn_lbl_of(fid, fname, cmod);
      const auto clbl = xa_clo_lbl_of(fid, fname, cmod);
      return xa_air_build_fn_lbl_map_loop(
        al_tail(names),
        cmod,
        xa_sb_put(fname, al_list(flbl, clbl, arity, fid), acc)
      );
    }
  }
}

/// Build the complete AIR function-label map, adding the synthetic top-level init function when top-level forms exist.
[[nodiscard]] AlVal xa_air_build_fn_lbl_map(auto cmod, auto top_fn) {
  const auto m0 = xa_air_build_fn_lbl_map_loop(xa_cmod_xcmfunord(cmod), cmod, AlMap{});
  if (al_is_null(xa_cmod_xcmtops(cmod))) {
    return m0;
  } else {
    return xa_sb_put(
      top_fn,
      al_list(al_cat("xfn_", top_fn), al_cat("xclo_", top_fn), int64_t{0}, nullptr),
      m0
    );
  }
}

/// Gives every scanned definition missing from a function-label map (the Wave-T15 record guard predicates
/// `__xa_recg_*` the scan synthesizes, the dual-entry workers) a global label, so a parallel fused chunk never
/// mistakes one for a chunk-local lifted lambda that callers in other chunks cannot reach. An error scan is ignored.
[[nodiscard]] AlVal xa_air_add_scan_def_lbls(auto sr, auto lbl_map) {
  if (al_truthy(xa_air_err_p(sr))) {
    return lbl_map;
  } else {
    return xa_air_add_def_lbls_loop(
      al_nth(int64_t{1}, al_tail(sr)),
      al_nth(int64_t{0}, al_tail(sr)),
      lbl_map
    );
  }
}

/// Worker of `xa-air-add-scan-def-lbls` over scanned `(name params ...)` definitions (signatures `sigs`): `xfn_<name>` /
/// `xclo_<name>`, but a dual-entry worker of an owner with function id `f` gets the lambda pair `xfn_lam_<f>` /
/// `xclo_lam_f<f>_<f>`, whose closure record (xa-air-emit-lam-clos-loop) gives backtraces and `-g` symbols the owner's
/// name wherever the chunks place it.
[[nodiscard]] AlVal xa_air_add_def_lbls_loop(auto defs, auto sigs, auto m) {
  if (al_is_null(defs)) {
    return m;
  } else if (al_truthy(xa_sb_has_p(al_nth(int64_t{0}, al_head(defs)), m))) {
    return xa_air_add_def_lbls_loop(al_tail(defs), sigs, m);
  } else {
    const auto n = al_nth(int64_t{0}, al_head(defs));
    const auto o = al_if(al_is_str(n), [&]() { return xa_air_lam_owner(n); }, [&]() { return nullptr; });
    const auto oe = al_if((al_is_str(o) && al_equal(xa_air_l_dual_target(xa_sb_get_val(o, sigs)), n)), [&]() { return xa_sb_get_val(o, m); }, [&]() { return nullptr; });
    const auto f = al_if(al_is_pair(oe), [&]() { return xa_air_l_nth_or_nil(oe, int64_t{3}); }, [&]() { return nullptr; });
    const auto k = al_if(al_is_int(f), [&]() { return al_str(f); }, [&]() { return nullptr; });
    return xa_air_add_def_lbls_loop(
      al_tail(defs),
      sigs,
      xa_sb_put(
        n,
        al_list(
          al_if(al_is_null(k), [&]() { return al_cat("xfn_", n); }, [&]() { return al_cat("xfn_lam_", k); }),
          al_if(al_is_null(k), [&]() { return al_cat("xclo_", n); }, [&]() { return xa_cat4("xclo_lam_f", k, "_", k); }),
          xa_list_len(al_nth(int64_t{1}, al_head(defs))),
          nullptr
        ),
        m
      )
    );
  }
}

/// Index AIR module data items by label into `(kind payload)` entries for backend data lowering.
[[nodiscard]] AlVal xa_air_build_data_map_loop(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    const auto lbl = al_nth(int64_t{0}, it);
    const auto kind = al_nth(int64_t{1}, it);
    const auto payload = al_nth(int64_t{2}, it);
    return xa_air_build_data_map_loop(al_tail(items), xa_sb_put(lbl, al_list(kind, payload), acc));
  }
}

/// Identify the six additional public stdlib result/lookup helpers retained when referenced in AIR builds.
[[nodiscard]] AlVal xa_air_extra_pub_std_p(auto nm) {
  return (al_equal(nm, "map-get-or") ||
    al_equal(nm, "get-or") ||
    al_equal(nm, "vec-get-or") ||
    al_equal(nm, "pvec-get-or") ||
    al_equal(nm, "list-head-or") ||
    al_equal(nm, "try-parse-lisp"));
}

/// Identify embedded stdlib (`xa-std-*`, private `xa-pvec-*` locals or library entry points, or public stdlib)
/// functions vs user-defined roots.
[[nodiscard]] AlVal xa_air_embedded_std_fn_p(auto nm, auto locals) {
  const auto n = al_len(nm);
  return al_or(
    ((n >= int64_t{7}) && al_equal(al_sub(nm, int64_t{0}, int64_t{7}), "xa-std-")),
    [&]() -> AlVal {
      return al_or(
        al_and(
          (n >= int64_t{8}),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_sub(nm, int64_t{0}, int64_t{8}), "xa-pvec-"),
              [&]() -> AlVal {
                return xa_sb_get_val(nm, locals);
              }
            );
          }
        ),
        [&]() -> AlVal {
          return al_or(
            xa_std_twin_name_p(nm),
            [&]() -> AlVal {
              return al_or(xa_pub_std_name_p(nm), [&]() -> AlVal { return xa_air_extra_pub_std_p(nm); });
            }
          );
        }
      );
    }
  );
}

/// Collect non-stdlib user function names as reachability roots for AIR dead-function shaking.
[[nodiscard]] AlVal xa_air_collect_user_roots(auto names, auto locals, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    return xa_air_collect_user_roots(
      al_tail(names),
      locals,
      al_if(al_truthy(xa_air_embedded_std_fn_p(nm, locals)), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Set bit flags indicating which runtime-to-stdlib hooks (`parse-lisp`, `format-program`, `map-keys`, `eval`/`xa-jit-*`, `pvec`) a
/// symbol needs; 64 marks a direct reference to an embedded stdlib function (`xa-std-*`), which needs the stdlib embedded.
[[nodiscard]] AlVal xa_air_hook_mask_sym(auto sn0, auto mask) {
  const auto sn = xa_bi_name(sn0);
  if (al_equal(sn, "parse-lisp")) {
    return (mask | int64_t{1});
  } else if (al_equal(sn, "format-program")) {
    return (mask | int64_t{2});
  } else if (al_equal(sn, "map-keys")) {
    return (mask | int64_t{4});
  } else if (al_equal(sn, "eval") ||
    ((al_len(sn) >= int64_t{7}) && al_equal(al_sub(sn, int64_t{0}, int64_t{7}), "xa-jit-"))) {
    return (mask | int64_t{16});
  } else if (al_equal(sn, "try-parse-lisp") || al_equal(sn, "xa-std-parse-lisp-try")) {
    return (mask | int64_t{33});
  } else if (al_truthy(xa_std_twin_name_p(sn))) {
    return (mask | int64_t{32});
  } else if (al_truthy(xa_pub_std_name_p(sn)) ||
    al_truthy(xa_air_extra_pub_std_p(sn)) ||
    al_equal(sn, "unquote-splicing")) {
    return (mask | int64_t{32});
  } else if ((al_len(sn) >= int64_t{7}) && al_equal(al_sub(sn, int64_t{0}, int64_t{7}), "xa-std-")) {
    return (mask | int64_t{64});
  } else {
    return mask;
  }
}

/// Walk expanded forms (including raw `#(...)` vector literals) until all requested hooks are found, caching each symbol's name-only bits in `memo`.
[[nodiscard]] AlVal xa_air_hook_mask_walk(auto x, auto stk, auto mask, auto want, auto memo) {
  if ((mask & want) == want) {
    return mask;
  } else if (al_is_pair(x)) {
    return xa_air_hook_mask_walk(al_head(x), al_cons(al_tail(x), stk), mask, want, memo);
  } else if (al_is_vec(x)) {
    return xa_air_hook_mask_walk(
      xa_qq_vec_to_list(x, (al_len(x) - int64_t{1}), nullptr),
      stk,
      mask,
      want,
      memo
    );
  } else {
    const auto hit = al_if((al_is_sym(x) && (!al_is_null(x))), [&]() { return al_get(memo, x); }, [&]() { return int64_t{0}; });
    const auto bits = al_if(al_is_null(hit), [&]() { return xa_air_hook_mask_sym(al_str(x), int64_t{0}); }, [&]() { return hit; });
    if (al_is_null(stk)) {
      return (mask | bits);
    } else {
      return xa_air_hook_mask_walk(
        al_head(stk),
        al_tail(stk),
        (mask | bits),
        want,
        al_if(al_is_null(hit), [&]() { return al_put(memo, x, bits); }, [&]() { return memo; })
      );
    }
  }
}

/// Scan just the hooks this backend can use; explicit stdlib definitions make the scan unnecessary.
[[nodiscard]] AlVal xa_air_needed_hook_mask(auto forms, auto no_std_hooks_p, auto has_user_std) {
  if (al_truthy(has_user_std)) {
    return int64_t{0};
  } else {
    return xa_air_hook_mask_walk(
      forms,
      nullptr,
      int64_t{0},
      (al_truthy(no_std_hooks_p) ? int64_t{96} : int64_t{117}),
      AlMap{}
    );
  }
}

/// Walks forms (including raw `#(...)` vectors before normalization) for a reference to `apply`, the only head
/// whose variadic lowering can emit a runtime proper-list guard; quasiquoted vector templates evaluate unquoted
/// elements, so raw vectors are searched too.
[[nodiscard]] AlVal xa_air_has_apply_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(e, al_sym("apply"))) {
      return true;
    } else if (al_is_pair(e)) {
      return xa_air_has_apply_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)));
    } else if (al_is_vec(e)) {
      return xa_air_has_apply_loop(al_cons(xa_qq_vec_to_list(e, (al_len(e) - int64_t{1}), nullptr), rem));
    } else {
      return xa_air_has_apply_loop(rem);
    }
  }
}

/// True when a program can make the variadic lowering emit its runtime proper-list guard, which calls the
/// embedded `xa-std-proper-list-p`: that happens only for an `apply` whose callee is a `&rest` function or
/// lambda, so a program carrying both a `&rest` marker and an `apply` has to keep the prelude alive.
[[nodiscard]] AlVal xa_air_rest_apply_plp_p(auto forms) {
  return al_and(
    xa_rstl_has_rest_loop(al_list(forms)),
    [&]() -> AlVal {
      return xa_air_has_apply_loop(al_list(forms));
    }
  );
}

/// Derive the minimal list of embedded stdlib root functions to keep alive during AIR tree-shaking.
[[nodiscard]] AlVal xa_air_std_roots(auto no_std_hooks_p, auto mask, auto tfn) {
  const auto r0 = al_if(((!al_is_null(tfn)) && (al_len(tfn) > int64_t{0})), [&]() { return al_list("xa-std-json-str"); }, [&]() { return nullptr; });
  const auto r1 = [&]() -> AlVal {
    if (al_is_null(no_std_hooks_p) &&
      ((!((mask & int64_t{4}) == int64_t{0})) || (!((mask & int64_t{16}) == int64_t{0})))) {
      return al_cons("xa-std-sort-keys", r0);
    } else {
      return r0;
    }
  }();
  const auto r2 = al_if(al_is_null(no_std_hooks_p), [&]() { return al_cons("xa-std-format-program", r1); }, [&]() { return r1; });
  const auto r3 = [&]() -> AlVal {
    if (al_is_null(no_std_hooks_p) &&
      ((!((mask & int64_t{1}) == int64_t{0})) || (!((mask & int64_t{16}) == int64_t{0})))) {
      return al_cons("xa-std-parse-lisp", r2);
    } else {
      return r2;
    }
  }();
  const auto r4 = al_if(al_is_null(no_std_hooks_p), [&]() { return al_cons("xa-std-f64-parse", al_cons("xa-std-format-sexp", r3)); }, [&]() { return r3; });
  if (!((mask & int64_t{32}) == int64_t{0})) {
    return al_cons("pvec-empty", al_cons("pvecp", al_cons("pvec-len", al_cons("pvec-ref", al_cons("pvec-set", al_cons("pvec-push", al_cons("map-get-or", al_cons("get-or", al_cons("vec-get-or", al_cons("pvec-get-or", al_cons("list-head-or", al_cons("try-parse-lisp", r4))))))))))));
  } else {
    return r4;
  }
}

/// Seed and visit public roots, stopping when every definition is already proven reachable.
[[nodiscard]] AlVal xa_air_shake_all_loop(auto work, auto funs, auto vis, auto remaining) {
  if (al_len(vis) == remaining) {
    return nullptr;
  } else if (al_is_null(work)) {
    return vis;
  } else {
    const auto frec = xa_sb_get_val(al_head(work), funs);
    const auto res = xa_ref_scan_loop(al_nth(int64_t{3}, frec), funs, vis, al_tail(work));
    return xa_air_shake_all_loop(al_tail(res), funs, al_head(res), remaining);
  }
}

/// Use a saturated reachable set to retain the original function order without walking every public body.
/// Delegates reachability scanning to the symbol-cached `!map` BFS helper `xa-air-shake-seed2-u`.
[[nodiscard]] AlVal xa_air_shake_all_std(auto mod) {
  const auto funs = xa_cmod_xcmfuns(mod);
  if (al_is_null(funs)) {
    return mod;
  } else {
    const auto names = xa_cmod_xcmfunord(mod);
    const auto pubs = xa_append_fast(
      xa_shake_collect_pub(names, xa_cmod_xcmlocals(mod), nullptr),
      xa_trm_impl_roots(names, nullptr)
    );
    const auto stds = al_list(
      "xa-std-parse-lisp",
      "xa-std-format-sexp",
      "xa-std-format-program",
      "xa-std-sort-keys",
      "xa-std-f64-parse"
    );
    const auto tfn = xa_cmod_trace_fn(mod);
    const auto roots = al_if(((!al_is_null(tfn)) && (al_len(tfn) > int64_t{0})), [&]() { return al_cons("xa-std-json-str", stds); }, [&]() { return stds; });
    const auto vis = xa_air_shake_seed2_u(roots, pubs, xa_cmod_xcmtops(mod), funs, {}, nullptr, al_len(funs));
    if (al_is_null(vis)) {
      return mod;
    } else {
      const auto kept = xa_shake_filter_ord(names, vis, nullptr);
      const auto v = al_tail(al_tail(al_tail(mod)));
      return xa_cmod_with_v(mod, al_put(v, int64_t{1}, kept));
    }
  }
}

/// Root user exports and implicit trait dispatch, but not compiler-injected stdlib helpers merely because
/// their definitions are public. A user override of a public stdlib name remains a normal export.
[[nodiscard]] AlVal xa_air_shake_pub_roots(auto names, auto locals, auto st, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    const auto local_p = xa_sb_get_val(nm, locals);
    const auto keep = al_or(
      xa_trm_impl_fn_p(nm),
      [&]() -> AlVal {
        return al_and(
          al_is_null(local_p),
          [&]() -> AlVal {
            return al_or(
              (!(al_truthy(xa_air_embedded_std_fn_p(nm, locals)))),
              [&]() -> AlVal {
                return al_and(
                  xa_pub_std_name_p(nm),
                  [&]() -> AlVal {
                    return xa_sb_get_val(al_cat(" ?user_std:", nm), st);
                  }
                );
              }
            );
          }
        );
      }
    );
    return xa_air_shake_pub_roots(
      al_tail(names),
      locals,
      st,
      al_if(al_truthy(keep), [&]() { return al_cons(nm, acc); }, [&]() { return acc; })
    );
  }
}

/// Tree-shake a scanned module for AIR compilation, retaining user roots (or explicit exports) plus required
/// stdlib hook roots, and every lowered Wave-T9C impl method the unit defines.
[[nodiscard]] AlVal xa_air_shake_mod(auto mod, auto force, auto std_roots, auto keep_all_std_p) {
  const auto mod1 = xa_trm_keep_impls(mod);
  if (al_truthy(keep_all_std_p)) {
    if (al_truthy(force) &&
      al_is_null(xa_cmod_xcmexports(mod1)) &&
      (!al_is_null(xa_cmod_xcmfuns(mod1)))) {
      return xa_air_shake_all_std(mod1);
    } else {
      return xa_shake_mod_opts(mod1, force, true);
    }
  } else {
    const auto exps = xa_cmod_xcmexports(mod1);
    if (al_is_null(exps) && al_is_null(force)) {
      return xa_air_shake_finish_u(
        mod1,
        xa_air_collect_user_roots(xa_cmod_xcmfunord(mod1), xa_cmod_xcmlocals(mod1), nullptr),
        std_roots
      );
    } else if (al_is_null(exps)) {
      const auto tt = xa_cmod_typtbl(mod1);
      const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
      const auto pubs = xa_air_shake_pub_roots(xa_cmod_xcmfunord(mod1), xa_cmod_xcmlocals(mod1), st, nullptr);
      return xa_air_shake_finish_u(mod1, pubs, std_roots);
    } else {
      return xa_air_shake_finish_u(mod1, exps, std_roots);
    }
  }
}

/// Collect, in source order, user functions missing from the retained subsequence. A user override of a
/// prelude name is still user code and must go through the same dead-definition checking.
[[nodiscard]] AlVal xa_air_dropped_user_fns(auto names, auto kept, auto locals, auto st, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else if (al_is_pair(kept) && al_equal(al_head(names), al_head(kept))) {
    return xa_air_dropped_user_fns(al_tail(names), al_tail(kept), locals, st, acc);
  } else if (al_truthy(xa_air_embedded_std_fn_p(al_head(names), locals)) &&
    (!(al_truthy(xa_sb_get_val(al_cat(" ?user_std:", al_head(names)), st))))) {
    return xa_air_dropped_user_fns(al_tail(names), kept, locals, st, acc);
  } else {
    return xa_air_dropped_user_fns(al_tail(names), kept, locals, st, al_cons(al_head(names), acc));
  }
}

/// Check user defs the reachability shake dropped (`-O1` name/arity checks, static types, `--strict-types`) like
/// `--no-shake` and `--jit-aln`; an explicit `(export ...)` list drops unexported defs in every mode, so it is skipped.
/// The type pass also covers every function the dropped defs reach (in source order), so their callees' inferred
/// results and body-proven bottom slots (`" ?bot:<fn>"`) match the whole-module pass: without them `(Ok "x")` left
/// its error slot `any`, which no effect-annotated function type admits.
// effects: !try
[[nodiscard]] AlVal xa_air_check_dropped_user_fns(auto mod1u, auto mod1s) {
  const auto names = xa_cmod_xcmfunord(mod1u);
  const auto kept = xa_cmod_xcmfunord(mod1s);
  if (al_eq(names, kept) || (!al_is_null(xa_cmod_xcmexports(mod1u)))) {
    return true;
  } else {
    const auto tt = xa_cmod_typtbl(mod1u);
    const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    const auto dead = xa_air_dropped_user_fns(names, kept, xa_cmod_xcmlocals(mod1u), st, nullptr);
    if (al_is_null(dead)) {
      return true;
    } else {
      const auto funs = xa_cmod_xcmfuns(mod1u);
      [[maybe_unused]] const auto _pre = xa_o2_pre_check_defuns_with(dead, funs, xa_cmod_xcmglobs(mod1u), nullptr, AlMap{});
      const auto seed = xa_shake_seed_names(dead, funs, nullptr, nullptr);
      const auto reach = xa_shake_filter_ord(
        names,
        xa_shake_bfs_loop(al_tail(seed), funs, al_head(seed)),
        nullptr
      );
      const auto v = al_tail(al_tail(al_tail(mod1u)));
      const auto rmod = xa_cmod_with_v(mod1u, al_put(al_put(v, int64_t{1}, reach), int64_t{4}, nullptr));
      const auto r = al_try([=]() -> AlVal {
        return xa_infer_types_mod_chk_subset(rmod, dead);
      });
      if (al_equal(al_at_c<0>(r), al_sym("ok")) && (!al_is_null(al_at_c<1>(r)))) {
        return true;
      } else {
        [[maybe_unused]] const auto _ty = xa_infer_types_mod_opts(rmod, true, nullptr);
        return true;
      }
    }
  }
}

/// Typecheck mode from process argv: `nil`, `t` (`--no-typecheck`) or `'strict` (`--strict-types`), rejecting both.
// effects: (!io !try)
[[nodiscard]] AlVal xa_air_cli_tc_mode() {
  const auto no_tc = xa_cli_no_typecheck_p();
  const auto strict_tc = xa_cli_strict_types_p();
  if (al_truthy(no_tc) && al_truthy(strict_tc)) {
    throw std::runtime_error(al_str("CLI error: --strict-types cannot be combined with --no-typecheck"));
  } else if (al_truthy(no_tc)) {
    return true;
  } else if (al_truthy(strict_tc)) {
    return al_sym("strict");
  } else {
    return nullptr;
  }
}

/// Run the shared frontend (macro expand, conditional stdlib embed, scan, uniqueness/caps, shake, `-O2` precheck/transforms, types) for AIR.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_air_prep_cmod_opts(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto no_std_hooks_p) {
  return xa_xao_cmod_fp_contract(
    xa_air_prep_cmod_tc(
      forms,
      caps_str,
      shk,
      prof,
      pure,
      o2,
      contracts,
      trace_fn,
      no_std_hooks_p,
      xa_air_cli_tc_mode(),
      nullptr
    )
  );
}

/// `xa-air-prep-cmod-opts` with an explicit typecheck mode (`nil`, `t` for `--no-typecheck`, or `'strict` for `--strict-types`)
/// instead of reading process argv (so it needs no `!io`), and a non-nil `pre-p` for pre-macro-expanded forms: `t`, or
/// the module privacy map their expansion enforced (`xa-expand-user-macros-try`).
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_prep_cmod_tc(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto no_std_hooks_p, auto tc_mode, auto pre_p) {
  return xa_air_prep_cmod_core(
    forms,
    caps_str,
    shk,
    prof,
    pure,
    o2,
    contracts,
    trace_fn,
    no_std_hooks_p,
    tc_mode,
    pre_p,
    nullptr,
    nullptr
  );
}

/// AIR frontend preparation shared by every x86-64 / AArch64 build; `allow-stash` admits the host actor stash ops
/// (`__xa_recv_stash_take` / `__xa_recv_stash_put`) for the trusted `tools/xa_eval_ext.aln` evaluator build only;
/// `mt-opts` (xa-mt-opts-mk, or nil for a stock static ELF64) selects a multi-target object build.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_prep_cmod_core(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto no_std_hooks_p, auto tc_mode, auto pre_p, auto allow_stash, auto mt_opts) {
  const auto hd = xa_air_prep_cmod_head(
    forms,
    caps_str,
    shk,
    prof,
    pure,
    o2,
    contracts,
    trace_fn,
    no_std_hooks_p,
    tc_mode,
    pre_p,
    allow_stash,
    mt_opts
  );
  return xa_air_prep_cmod_canon_tail(al_at_c<0>(hd), al_at_c<1>(hd), o2);
}

/// Canonical frontend after `xa-air-prep-cmod-head`: the `-O2` declared-type precheck, then `-O2` precheck/transforms and
/// the final type pass with every check inline, in sequential order. Besides `xa-air-prep-cmod-core`, it is the fallback
/// that gives `xa-compile-air-m4b-elf-full-prof` its canonical errors.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_prep_cmod_canon_tail(auto mod1c, auto mres0, auto o2) {
  const auto prety = al_if(al_truthy(o2), [&]() { return xa_o2_precheck_types_with(mod1c, mres0); }, [&]() { return nullptr; });
  return al_head(xa_air_prep_cmod_tail(mod1c, mres0, o2, (!al_is_null(prety)), nullptr));
}

/// Frontend through the caps check (plus the `-O2` `mres` table), returning `#(mod1c mres0)` for `xa-air-prep-cmod-tail`;
/// the declared-type `-O2` precheck sits between the two halves so a caller may run it later. A non-nil `mt-opts` records
/// the object target (FFI validation, target capability denials) and roots export-c / ffi-callback functions like
/// `xa-air-prep-cmod-mt`.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_prep_cmod_head(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto no_std_hooks_p, auto tc_mode, auto pre_p, auto allow_stash, auto mt_opts) {
  const auto cspec = xa_parse_caps_spec(caps_str);
  const auto tfn = al_if((al_is_str(trace_fn) && (al_len(trace_fn) > int64_t{0})), [&]() { return trace_fn; }, [&]() { return nullptr; });
  const auto cflags0 = al_if((al_truthy(contracts) || (!al_is_null(cspec)) || (!al_is_null(tfn))), [&]() { return al_list(contracts, cspec, nullptr, tfn); }, [&]() { return nullptr; });
  const auto strict_tc = al_eq(tc_mode, al_sym("strict"));
  const auto no_tc = ((!al_truthy(strict_tc)) && (!al_is_null(tc_mode)));
  const auto cflags = xa_cflags_with_mt(xa_cflags_with_tc(cflags0, no_tc, strict_tc), mt_opts);
  const auto upm = al_if(al_truthy(pre_p), [&]() { return al_cons(xa_nt_desugar_forms(forms), al_if(al_eq(pre_p, true), [&]() { return nullptr; }, [&]() { return pre_p; })); }, [&]() { return xa_expand_user_macros_pm(forms, allow_stash, nullptr); });
  const auto uforms = al_head(upm);
  const auto has_user_std = (!(al_is_null(xa_prep_user_std_defs(uforms, nullptr))));
  const auto hmask = xa_air_needed_hook_mask(uforms, no_std_hooks_p, has_user_std);
  const auto needs_plp = xa_air_rest_apply_plp_p(uforms);
  const auto need_embed = al_or(
    al_is_null(no_std_hooks_p),
    [&]() -> AlVal {
      return al_or(
        has_user_std,
        [&]() -> AlVal {
          return al_or(
            needs_plp,
            [&]() -> AlVal {
              return ((!al_is_null(tfn)) || (!((hmask & int64_t{96}) == int64_t{0})));
            }
          );
        }
      );
    }
  );
  const auto pforms = xa_mod_localize_gen_privs(
    xa_prep_forms_opts(uforms, need_embed, allow_stash),
    al_tail(upm)
  );
  const auto std_roots0 = xa_air_std_roots(
    no_std_hooks_p,
    al_if((al_truthy(shk) && al_truthy(no_std_hooks_p)), [&]() { return int64_t{0}; }, [&]() { return hmask; }),
    tfn
  );
  const auto std_roots = al_if(al_truthy(needs_plp), [&]() { return al_cons("xa-std-proper-list-p", std_roots0); }, [&]() { return std_roots0; });
  const auto mod0a = xa_cmod_new();
  const auto xcmo2 = al_if((al_truthy(o2) || (!al_is_null(cflags))), [&]() { return al_list(o2, nullptr, nullptr, cflags); }, [&]() { return nullptr; });
  const auto mod0 = xa_cmod_upd(
    mod0a,
    al_sym(":prof"),
    prof,
    al_sym(":pure"),
    (al_truthy(pure) ? true : true),
    al_sym(":o2"),
    xcmo2
  );
  const auto mod1r = xa_scan_top_loop_pre(pforms, mod0);
  const auto mod1 = xa_rstl_lower_cmod(mod1r);
  const auto mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, al_is_null(shk)));
  const auto mod1s = xa_air_shake_mod(
    mod1u,
    shk,
    xa_air_mt_std_roots(mt_opts, mod1, std_roots),
    has_user_std
  );
  [[maybe_unused]] const auto _dead = xa_air_check_dropped_user_fns(mod1u, mod1s);
  const auto mod1c = xa_check_caps_mod(al_if((al_is_null(shk) || al_is_null(xa_cmod_caps(mod1s))), [&]() { return mod1s; }, [&]() { return xa_check_fn_caps_mod(mod1s, true); }));
  const auto mres0 = al_if(al_truthy(o2), [&]() { return xa_o2_mres_build(xa_cmod_xcmfunord(mod1c), xa_cmod_xcmfuns(mod1c), nullptr); }, [&]() { return nullptr; });
  return std::vector<AlVal>{mod1c, mres0};
}

/// Shake roots for a multi-target object frontend: export-c and ffi-callback functions (plus the CLI entry points for
/// non-library objects), as in `xa-air-prep-cmod-mt`; a stock build (nil mt-opts) keeps std-roots.
[[nodiscard]] AlVal xa_air_mt_std_roots(auto mt_opts, auto mod, auto std_roots) {
  if (al_is_null(mt_opts)) {
    return std_roots;
  } else {
    const auto ffi = xa_cmod_ffi(mod);
    const auto exps = al_if(al_is_pair(ffi), [&]() { return al_tail(ffi); }, [&]() { return nullptr; });
    const auto exp_roots = xa_obj_export_fn_names(exps, nullptr);
    const auto cb_roots = xa_obj_cb_fn_names(xa_ffi_collect_callbacks(mod), nullptr);
    const auto ent_roots = al_if(al_is_null(al_nth(int64_t{2}, mt_opts)), [&]() { return al_list("xa-cli-main", "main"); }, [&]() { return nullptr; });
    return xa_append_fast(
      ent_roots,
      xa_append_fast(cb_roots, xa_append_fast(exp_roots, std_roots))
    );
  }
}

/// Frontend after the `-O2` declared-type precheck (`pre-done` tells whether it ran or is deferred): `-O2` precheck and
/// transforms, then the final type pass; returns `(module . deferred-check)`, where `defer-gtyp` hands back the
/// final pass's generic checker (see `xa-infer-types-mod-core`). A deferred check has not run yet when the annotation
/// strip and later steps here raise, so only a caller that falls back to the canonical order may defer.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_air_prep_cmod_tail(auto mod1c, auto mres0, auto o2, auto pre_done, auto defer_gtyp) {
  const auto tr = xa_nte_stage(mod1c, mres0, o2, pre_done, defer_gtyp);
  return al_cons(xa_trace_cache_retcounts(al_head(tr)), al_tail(tr));
}

/// Standard AIR frontend preparation wrapper with stdlib hooks enabled.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_air_prep_cmod(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn) {
  return xa_air_prep_cmod_opts(
    forms,
    caps_str,
    shk,
    prof,
    pure,
    o2,
    contracts,
    trace_fn,
    nullptr
  );
}

/// Fused per-function AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over a module's functions.
[[nodiscard]] AlVal xa_air_opt_hl_fns_loop(auto fns, auto data_kinds, auto kd_ctx, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_hl_fns_loop(
      al_tail(fns),
      data_kinds,
      kd_ctx,
      al_cons(xa_air_opt_l_fn_pre(
        xa_air_opt_kd_apply_one(
          xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_head(fns), data_kinds), data_kinds),
          kd_ctx
        )
      ), acc)
    );
  }
}

/// Worker inner loop running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L pre-opt on one LPT bucket.
// local
[[nodiscard]] AlVal xa_air_opt_hl_par_loop(auto items, auto dk, auto kd_ctx, auto acc) {
  if (al_is_null(items)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto nfn = xa_air_opt_l_fn_pre(
      xa_air_opt_kd_apply_one(
        xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_tail(it), dk), dk),
        kd_ctx
      )
    );
    return xa_air_opt_hl_par_loop(
      al_tail(items),
      dk,
      kd_ctx,
      al_cons(al_cons(al_head(it), nfn), acc)
    );
  }
}

/// Parallel worker running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over one LPT bucket.
[[nodiscard]] AlVal xa_air_opt_hl_par_chunk(auto task) {
  const auto sh = al_tail(task);
  return xa_air_opt_hl_par_loop(al_head(task), al_head(sh), al_tail(sh), nullptr);
}

/// Build contiguous order-preserving chunks of functions paired with shared payload `shared` for `pmap-vec`.
[[nodiscard]] AlVal xa_air_opt_hl_split_loop(auto fns, auto k, auto nworkers, auto q, auto r, auto shared, auto acc) {
  if (k >= nworkers) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto ck = al_fx_add(q, ((k < r) ? int64_t{1} : int64_t{0}));
    const auto pr = xa_take_drop(fns, ck, nullptr);
    return xa_air_opt_hl_split_loop(
      al_tail(pr),
      al_fx_add(k, int64_t{1}),
      nworkers,
      q,
      r,
      shared,
      al_cons(al_cons(al_head(pr), shared), acc)
    );
  }
}

/// Flatten ordered chunk result lists back into module function order.
[[nodiscard]] AlVal xa_air_opt_hl_merge_loop(auto res_vec, auto idx, auto n, auto acc_rev) {
  if (idx >= n) {
    return al_reverse(acc_rev);
  } else {
    return xa_air_opt_hl_merge_loop(
      res_vec,
      al_fx_add(idx, int64_t{1}),
      n,
      xa_rev_prepend(al_at(res_vec, idx), acc_rev)
    );
  }
}

/// True when function `fn` carries an attribute or worker name incompatible with Proven-Writable Fast Twin wrapping
/// (`raw-f64-v2`/`raw-mv` non-legacy ABIs, W13-C `wproof-body` twins, `no-tc`/`isr`/`noguard`/`abi-entry`, or profiling).
[[nodiscard]] AlVal xa_air_ptw_forbid_attr_p(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto fname = xa_air_fn_name(fn);
  return al_or(
    xa_air_v_has_attr_p(attrs, "raw-f64-v2"),
    [&]() -> AlVal {
      return al_or(
        xa_air_v_has_attr_p(attrs, "raw-mv"),
        [&]() -> AlVal {
          return al_or(
            xa_air_v_has_attr_p(attrs, "wproof-body"),
            [&]() -> AlVal {
              return al_or(
                xa_air_v_has_attr_p(attrs, "no-tc"),
                [&]() -> AlVal {
                  return al_or(
                    xa_air_v_has_attr_p(attrs, "isr"),
                    [&]() -> AlVal {
                      return al_or(
                        xa_air_v_has_attr_p(attrs, "noguard"),
                        [&]() -> AlVal {
                          return al_or(
                            xa_air_v_has_attr_p(attrs, "abi-entry"),
                            [&]() -> AlVal {
                              return al_or(
                                xa_air_v_has_attr_p(attrs, "prof"),
                                [&]() -> AlVal {
                                  return al_or(
                                    xa_air_v_has_attr_p(attrs, "prof-id"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        xa_air_v_has_attr_p(attrs, "prof-fid"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            xa_air_v_has_attr_p(attrs, "trace"),
                                            [&]() -> AlVal {
                                              return xa_air_wproof_worker_sym_p(fname);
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

/// Mask PTW-incompatible functions with a temporary `ffi-export` attribute before `xa-air-ptw-mod-pass`, returning
/// `(masked-fns . orig-map)` so name collision tables and callee pruning stay exact.
// local
[[nodiscard]] AlVal xa_air_ptw_mask_fns(auto fns, auto acc, auto origs) {
  if (al_is_null(fns)) {
    return al_cons(al_reverse(acc), origs);
  } else {
    const auto fn = al_head(fns);
    const auto attrs = xa_air_fn_attrs(fn);
    if (al_truthy(xa_air_ptw_forbid_attr_p(fn)) &&
      (!(al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export"))))) {
      const auto mfn = xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_air_fn_blocks(fn),
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        al_cons("ffi-export", attrs)
      );
      return xa_air_ptw_mask_fns(
        al_tail(fns),
        al_cons(mfn, acc),
        al_put(origs, xa_air_fn_name(fn), fn)
      );
    } else {
      return xa_air_ptw_mask_fns(al_tail(fns), al_cons(fn, acc), origs);
    }
  }
}

/// Restore the original untouched function records for every function masked by `xa-air-ptw-mask-fns`.
// local
[[nodiscard]] AlVal xa_air_ptw_unmask_fns(auto fns, auto origs, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(fns);
    const auto orig = al_get(origs, xa_air_fn_name(fn));
    return xa_air_ptw_unmask_fns(
      al_tail(fns),
      origs,
      al_cons(al_if(al_is_null(orig), [&]() { return fn; }, [&]() { return orig; }), acc)
    );
  }
}

/// Guarded entry to `xa-air-ptw-mod-pass` that keeps non-legacy ABI (`raw-f64-v2`/`raw-mv`), W13-C `wproof-body`
/// twins, and TC-free/instrumented functions untouched so synthesized `ptw_go` tailcalls never violate ABI or wproof rules.
[[nodiscard]] AlVal xa_air_ptw_mod_pass_safe(auto fns, auto mod_data) {
  const auto mr = xa_air_ptw_mask_fns(fns, nullptr, AlMap{});
  const auto origs = al_tail(mr);
  if (al_len(origs) == int64_t{0}) {
    return xa_air_ptw_mod_pass(fns, mod_data);
  } else {
    return xa_air_ptw_unmask_fns(xa_air_ptw_mod_pass(al_head(mr), mod_data), origs, nullptr);
  }
}

/// Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions with configurable LPT parallel thresholds.
[[nodiscard]] AlVal xa_air_opt_hl_fns_opts(auto fns0, auto data_kinds0, auto mod_data, int64_t min_n, int64_t min_w) {
  const auto wcr = xa_air_wproof_certify_fns_opt(fns0, data_kinds0);
  const auto fns = al_head(wcr);
  const auto data_kinds = al_tail(wcr);
  const auto kd_ctx = xa_air_opt_kd_collect_seeds(fns, mod_data);
  const auto tg = xa_air_opt_par_tag_all(fns, int64_t{0}, nullptr, int64_t{0});
  const auto n = al_nth(int64_t{1}, tg);
  const auto tw = al_nth(int64_t{2}, tg);
  const auto pre = [&]() -> AlVal {
    if ((n < min_n) || (tw < min_w)) {
      return xa_air_opt_hl_fns_loop(fns, data_kinds, kd_ctx, nullptr);
    } else {
      const auto buckets = xa_air_opt_par_lpt_buckets(al_nth(int64_t{0}, tg), xa_air_choose_nchunks(n, nullptr));
      const auto tasks = xa_air_opt_par_mk_tasks(buckets, al_cons(data_kinds, kd_ctx), nullptr);
      const auto m = xa_air_opt_par_merge_res(al_pmap(xa_air_opt_hl_par_chunk, tasks));
      return xa_air_opt_par_strip_idx(al_tail(m), nullptr);
    }
  }();
  return xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(pre, mod_data), mod_data);
}

/// Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions, using LPT `pmap-vec` for >= 24 functions and >= 200 inst weight;
/// the module-wide W13-C certifier and closed-world `mod-local` seed scan run first, before any split.
[[nodiscard]] AlVal xa_air_opt_hl_fns(auto fns0, auto data_kinds0, auto mod_data) {
  return xa_air_opt_hl_fns_opts(fns0, data_kinds0, mod_data, int64_t{24}, int64_t{200});
}

/// Run AIR-H optimization, H-to-L lowering, and AIR-L optimization (skipping opt passes when `fast-p` is set).
/// The optimizing path fuses the per-function passes and runs the interprocedural effect fixpoint once on the
/// final AIR-L functions: the intermediate H/H2L fixpoints only rewrite function effect masks, which no pass
/// before the final fixpoint reads and which the fixpoint recomputes from instructions alone.
[[nodiscard]] AlVal xa_air_opt_compile_hmod_opts(auto fast_p, auto hmod, auto no_inline_p) {
  if (al_truthy(fast_p)) {
    const auto hlr = xa_air_h2l_mod(hmod);
    if (al_truthy(xa_air_err_p(hlr))) {
      throw std::runtime_error(al_str(al_tail(hlr)));
    } else {
      return al_tail(hlr);
    }
  } else if (!(al_is_pair(hmod) && al_eq(al_head(hmod), al_sym("air-mod")))) {
    throw std::runtime_error(al_str("xa-air-opt-h-mod: expected air-mod record"));
  } else {
    const auto hmod1 = al_if(al_truthy(no_inline_p), [&]() { return hmod; }, [&]() { return xa_air_opt_h_inline_mod(hmod); });
    const auto data_kinds = xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod1), AlMap{});
    const auto priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod1), "privileged");
    const auto lfns = xa_air_l_fix_effects_opts(
      xa_air_opt_hl_fns(xa_air_mod_funcs(hmod1), data_kinds, xa_air_mod_data(hmod1)),
      priv_p
    );
    return xa_air_mk_mod(
      xa_air_mod_name(hmod1),
      xa_air_mod_data(hmod1),
      lfns,
      xa_air_mod_attrs(hmod1)
    );
  }
}

/// Optimize and lower an AIR-H module to AIR-L with inlining enabled.
[[nodiscard]] AlVal xa_air_opt_compile_hmod(auto fast_p, auto hmod) {
  return xa_air_opt_compile_hmod_opts(fast_p, hmod, nullptr);
}

/// Optimize, verify AIR-H, lower H-to-L, optimize AIR-L, and verify AIR-L (enforcing verifier checks for sandbox/caps builds).
[[nodiscard]] AlVal xa_air_opt_verify_hmod_opts(auto sb, auto hmod, auto no_inline_p) {
  const auto hor = al_if(al_truthy(sb), [&]() { return xa_air_ok(hmod); }, [&]() { return xa_air_opt_h_mod_opts(hmod, no_inline_p); });
  if (al_truthy(xa_air_err_p(hor))) {
    throw std::runtime_error(al_str(al_tail(hor)));
  } else {
    const auto hmod1 = al_tail(hor);
    const auto vr1 = xa_air_verify_mod(hmod1);
    if (al_is_null(al_head(vr1))) {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr1), "")));
    } else {
      const auto hlr = xa_air_h2l_mod(hmod1);
      if (al_truthy(xa_air_err_p(hlr))) {
        throw std::runtime_error(al_str(al_tail(hlr)));
      } else {
        const auto lor = al_if(al_truthy(sb), [&]() { return hlr; }, [&]() { return xa_air_opt_l_mod(al_tail(hlr)); });
        if (al_truthy(xa_air_err_p(lor))) {
          throw std::runtime_error(al_str(al_tail(lor)));
        } else {
          const auto lmod = al_tail(lor);
          const auto vr2 = xa_air_verify_mod(lmod);
          if (al_is_null(al_head(vr2))) {
            throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr2), "")));
          } else {
            return lmod;
          }
        }
      }
    }
  }
}

/// Optimize, lower, and verify an AIR-H module with inlining enabled.
[[nodiscard]] AlVal xa_air_opt_verify_hmod(auto sb, auto hmod) {
  return xa_air_opt_verify_hmod_opts(sb, hmod, nullptr);
}

/// Find the last index `<= i` in `s` whose byte equals `ch`, returning `-1` if absent.
[[nodiscard]] AlVal xa_str_last_byte(auto s, auto ch, auto i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_equal(al_at(s, i), ch)) {
    return i;
  } else {
    return xa_str_last_byte(s, ch, (i - int64_t{1}));
  }
}

/// True when every byte of `s` from `i` to `n - 1` is an ASCII decimal digit (`0`..`9`).
[[nodiscard]] AlVal xa_str_digits_from_p(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return ((c >= int64_t{48}) && (c <= int64_t{57}));
  }())) {
    return xa_str_digits_from_p(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Strip any trailing `__sroa_env<digits>` suffix(es) from `fname`, returning the base name.
[[nodiscard]] AlVal xa_air_strip_sroa_env(auto fname) {
  const auto n = al_len(fname);
  const auto us = xa_str_last_byte(fname, int64_t{95}, al_fx_sub(n, int64_t{1}));
  const auto p = al_fx_sub(us, int64_t{6});
  if ((p > int64_t{0}) &&
    (al_fx_add(us, int64_t{4}) < n) &&
    al_string_eq_at(fname, p, "__sroa_env") &&
    al_truthy(xa_str_digits_from_p(fname, al_fx_add(us, int64_t{4}), n))) {
    return xa_air_strip_sroa_env(al_sub(fname, int64_t{0}, p));
  } else {
    return fname;
  }
}

/// Extract the enclosing owner function name from a lifted-lambda symbol `__air_lam_<owner>_<id>`, or `nil`.
[[nodiscard]] AlVal xa_air_lam_owner(auto fname) {
  const auto base = xa_air_strip_sroa_env(fname);
  const auto n = al_len(base);
  if ((n > int64_t{10}) && al_equal(al_sub(base, int64_t{0}, int64_t{10}), "__air_lam_")) {
    const auto us = xa_str_last_byte(base, int64_t{95}, al_fx_sub(n, int64_t{1}));
    if (us > int64_t{10}) {
      return al_sub(base, int64_t{10}, us);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return the integer function id for `name` in `fn-lbl-map` when it is a user function, else `nil`.
[[nodiscard]] AlVal xa_air_lbl_user_fid(auto name, auto fn_lbl_map) {
  const auto hit = al_if((al_is_null(name) || al_is_null(fn_lbl_map)), [&]() { return nullptr; }, [&]() { return xa_sb_get(name, fn_lbl_map); });
  if ((!al_is_null(hit)) && al_is_pair(al_tail(al_tail(al_tail(al_tail(hit)))))) {
    return al_nth(int64_t{3}, al_tail(hit));
  } else {
    return nullptr;
  }
}

/// Extract the originating source function name from an AIR function's `(ipa-owner ...)` attribute or lifted-lambda
/// name, skipping `xa-air-lam-owner` stripping whenever the name is a user function in `funs`.
[[nodiscard]] AlVal xa_air_fn_bt_owner(auto afn, auto funs) {
  const auto fname = xa_air_fn_name(afn);
  const auto a = xa_air_v_get_attr(xa_air_fn_attrs(afn), "ipa-owner");
  const auto io = al_if((al_is_pair(a) && al_is_str(al_tail(a))), [&]() { return al_tail(a); }, [&]() { return nullptr; });
  if (al_is_str(io)) {
    if ((!al_is_null(funs)) && (!(al_is_null(xa_sb_get(io, funs))))) {
      return io;
    } else {
      const auto lo = xa_air_lam_owner(io);
      if (al_is_str(lo)) {
        return lo;
      } else {
        return io;
      }
    }
  } else if ((!al_is_null(funs)) && (!(al_is_null(xa_sb_get(fname, funs))))) {
    return nullptr;
  } else {
    return xa_air_lam_owner(fname);
  }
}

/// Assign `(xfn_lam_*, xclo_lam_*, arity)` entries in `fn-lbl-map` for lambda functions lifted by AIR lowering.
[[nodiscard]] AlVal xa_air_reg_lifted_lams_pfx_loop(auto funcs, auto fn_lbl_map, auto objpfx, auto idx) {
  if (al_is_null(funcs)) {
    return fn_lbl_map;
  } else {
    const auto afn = al_head(funcs);
    const auto fname = xa_air_fn_name(afn);
    if (al_is_null(xa_sb_get(fname, fn_lbl_map))) {
      const auto a = xa_air_v_get_attr(xa_air_fn_attrs(afn), "ipa-owner");
      const auto io = al_if((al_is_pair(a) && al_is_str(al_tail(a))), [&]() { return al_tail(a); }, [&]() { return nullptr; });
      const auto ofid0 = al_if(al_is_str(io), [&]() { return xa_air_lbl_user_fid(io, fn_lbl_map); }, [&]() { return nullptr; });
      const auto owner = [&]() -> AlVal {
        if (!al_is_null(ofid0)) {
          return io;
        } else if (al_is_str(io)) {
          return xa_air_lam_owner(io);
        } else {
          return xa_air_lam_owner(fname);
        }
      }();
      const auto ofid = al_if((!al_is_null(ofid0)), [&]() { return ofid0; }, [&]() { return xa_air_lbl_user_fid(owner, fn_lbl_map); });
      const auto flbl = xa_cat3(objpfx, "xfn_lam_", al_str(idx));
      const auto clbl = al_if(al_is_null(ofid), [&]() { return xa_cat3(objpfx, "xclo_lam_t_", al_str(idx)); }, [&]() { return xa_cat4(objpfx, "xclo_lam_f", al_str(ofid), al_cat("_", al_str(idx))); });
      const auto arity = xa_list_len(xa_air_fn_params(afn));
      return xa_air_reg_lifted_lams_pfx_loop(
        al_tail(funcs),
        xa_sb_put(fname, al_list(flbl, clbl, arity), fn_lbl_map),
        objpfx,
        (idx + int64_t{1})
      );
    } else {
      return xa_air_reg_lifted_lams_pfx_loop(al_tail(funcs), fn_lbl_map, objpfx, idx);
    }
  }
}

/// Register lifted AIR lambda labels with an empty object prefix.
[[nodiscard]] AlVal xa_air_reg_lifted_lams_loop(auto funcs, auto fn_lbl_map, auto idx) {
  return xa_air_reg_lifted_lams_pfx_loop(funcs, fn_lbl_map, "", idx);
}

/// Emit static closure records (`xclo_lam_*`) in `.data` for lifted AIR lambda functions, and for the functions of
/// `funs` given a global lambda pair (the dual-entry workers of xa-air-add-def-lbls-loop).
[[nodiscard]] AlVal xa_air_emit_lam_clos_loop(auto funcs, auto fn_lbl_map, auto top_fn, auto funs, auto dacc) {
  if (al_is_null(funcs)) {
    return dacc;
  } else {
    const auto afn = al_head(funcs);
    const auto fname = xa_air_fn_name(afn);
    if ((al_is_null(xa_sb_get(fname, funs)) ||
        al_truthy(xa_air_lam_pair_p(xa_sb_get_val(fname, fn_lbl_map)))) &&
      (!(al_equal(fname, top_fn)))) {
      const auto hit = xa_sb_get(fname, fn_lbl_map);
      if (al_is_null(hit)) {
        return xa_air_emit_lam_clos_loop(al_tail(funcs), fn_lbl_map, top_fn, funs, dacc);
      } else {
        const auto spec = al_tail(hit);
        const auto flbl = al_nth(int64_t{0}, spec);
        const auto clbl = al_nth(int64_t{1}, spec);
        const auto arity = al_nth(int64_t{2}, spec);
        return xa_air_emit_lam_clos_loop(
          al_tail(funcs),
          fn_lbl_map,
          top_fn,
          funs,
          xa_rt_data_bclo(clbl, flbl, arity, dacc)
        );
      }
    } else {
      return xa_air_emit_lam_clos_loop(al_tail(funcs), fn_lbl_map, top_fn, funs, dacc);
    }
  }
}

/// True when label entry `e` (`(fn-label clo-label arity ...)`) carries an unprefixed lambda closure label.
[[nodiscard]] AlVal xa_air_lam_pair_p(auto e) {
  return (al_is_pair(e) &&
    al_is_pair(al_tail(e)) &&
    al_is_str(al_nth(int64_t{1}, e)) &&
    (al_len(al_nth(int64_t{1}, e)) > int64_t{10}) &&
    al_string_eq_at(al_nth(int64_t{1}, e), int64_t{0}, "xclo_lam_f"));
}

/// Append static closure records for all lifted AIR lambdas onto `cmod`'s data section.
[[nodiscard]] AlVal xa_air_emit_lam_clos(auto funcs, auto fn_lbl_map, auto top_fn, auto cmod) {
  const auto dacc = xa_air_emit_lam_clos_loop(
    funcs,
    fn_lbl_map,
    top_fn,
    xa_cmod_xcmfuns(cmod),
    xa_cmod_xcmdata(cmod)
  );
  return xa_cmod_upd(cmod, al_sym(":data"), dacc);
}

/// Attach a `("prof-fid" fid)` attribute to an AIR function so the x86-64 AIR backend emits `--profile` counters.
[[nodiscard]] AlVal xa_air_attach_prof_fid_one(auto afn, auto funs, auto top_fn) {
  const auto fname = xa_air_fn_name(afn);
  const auto fhit = al_if(al_equal(fname, top_fn), [&]() { return nullptr; }, [&]() { return xa_sb_get(fname, funs); });
  if (al_is_null(fhit)) {
    return afn;
  } else {
    return xa_air_mk_fn(
      xa_air_fn_name(afn),
      xa_air_fn_params(afn),
      xa_air_fn_rets(afn),
      xa_air_fn_effects(afn),
      xa_air_fn_caps(afn),
      xa_air_fn_blocks(afn),
      xa_air_fn_valtbl(afn),
      xa_air_fn_valord(afn),
      xa_air_fn_blkidx(afn),
      al_cons(al_list("prof-fid", al_head(al_tail(fhit))), xa_air_fn_attrs(afn))
    );
  }
}

/// Attach profiling function IDs across a list of AIR functions.
[[nodiscard]] AlVal xa_air_attach_prof_fids_loop(auto funcs, auto funs, auto top_fn, auto acc) {
  if (al_is_null(funcs)) {
    return al_reverse(acc);
  } else {
    return xa_air_attach_prof_fids_loop(
      al_tail(funcs),
      funs,
      top_fn,
      al_cons(xa_air_attach_prof_fid_one(al_head(funcs), funs, top_fn), acc)
    );
  }
}

/// Pre-intern AIR module strings, symbols, bignums and quoted vectors (one quote per `vec` label) before workers fork.
[[nodiscard]] AlVal xa_air_preintern_data_loop(auto items, auto mod) {
  if (al_is_null(items)) {
    return mod;
  } else {
    const auto it = al_head(items);
    const auto kind = al_nth(int64_t{1}, it);
    const auto payload = al_nth(int64_t{2}, it);
    if (al_equal(kind, "string") || (al_equal(kind, "bytes") && al_is_str(payload))) {
      if (al_len(payload) > int64_t{0}) {
        return xa_air_preintern_data_loop(al_tail(items), al_tail(xa_cmod_intern_str(payload, mod)));
      } else {
        return xa_air_preintern_data_loop(al_tail(items), mod);
      }
    } else if (al_equal(kind, "symbol")) {
      const auto low = al_string_downcase(al_str(payload));
      if (al_equal(low, "t")) {
        return xa_air_preintern_data_loop(al_tail(items), mod);
      } else {
        return xa_air_preintern_data_loop(al_tail(items), al_tail(xa_cmod_intern_sym(low, mod)));
      }
    } else if (al_equal(kind, "bigint")) {
      const auto dec = al_if(al_is_str(payload), [&]() { return payload; }, [&]() { return al_str(payload); });
      return xa_air_preintern_data_loop(al_tail(items), al_tail(xa_cmod_intern_big(dec, mod)));
    } else {
      return xa_air_preintern_data_loop(al_tail(items), xa_cmod_prereg_quote_item(it, mod));
    }
  }
}

/// Compile forms through the AIR frontend, verify AIR-H, and print the textual AIR-H module (`--emit-air`).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_emit_air_text(auto forms, auto caps_str, auto shk, auto o2) {
  const auto cmod = xa_air_prep_cmod_opts(forms, caps_str, shk, nullptr, true, o2, nullptr, nullptr, true);
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), int64_t{0});
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, al_list("module", true, nullptr));
  if (al_truthy(xa_air_err_p(lr))) {
    throw std::runtime_error(al_str(al_tail(lr)));
  } else {
    const auto hmod = al_tail(lr);
    const auto vr = xa_air_verify_mod(hmod);
    if (al_is_null(al_head(vr))) {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr), "")));
    } else {
      return xa_air_print_mod(hmod);
    }
  }
}

/// Compile forms through AIR-H, H-to-L lowering, optimization, and verification, printing textual AIR-L (`--emit-air-l`).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_emit_air_l_text(auto forms, auto caps_str, auto shk, auto o2) {
  const auto cmod = xa_air_prep_cmod_opts(forms, caps_str, shk, nullptr, true, o2, nullptr, nullptr, true);
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), int64_t{0});
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, al_list("module", true, nullptr));
  if (al_truthy(xa_air_err_p(lr))) {
    throw std::runtime_error(al_str(al_tail(lr)));
  } else {
    const auto lmod = xa_air_opt_verify_hmod(xa_cmod_sandbox_p(cmod), al_tail(lr));
    return xa_air_print_mod(lmod);
  }
}

/// Parse textual AIR-H, verify it, lower to AIR-L, verify AIR-L, and print the resulting AIR-L text.
[[nodiscard]] AlVal xa_air_h2l_text(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_is_null(al_head(pr))) {
    throw std::runtime_error(al_str(al_tail(pr)));
  } else {
    const auto hmod = al_tail(pr);
    const auto vr1 = xa_air_verify_mod(hmod);
    if (al_is_null(al_head(vr1))) {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr1), "")));
    } else {
      const auto lr = xa_air_h2l_mod(hmod);
      if (al_truthy(xa_air_err_p(lr))) {
        throw std::runtime_error(al_str(al_tail(lr)));
      } else {
        const auto lmod = al_tail(lr);
        const auto vr2 = xa_air_verify_mod(lmod);
        if (al_is_null(al_head(vr2))) {
          throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr2), "")));
        } else {
          return xa_air_print_mod(lmod);
        }
      }
    }
  }
}

/// Convenience wrapper lowering raw Alien source text directly to textual AIR-H.
[[nodiscard]] AlVal xa_air_lower_src_h_text(auto src) {
  const auto r = xa_air_lower_to_text("src_mod", src);
  if (al_truthy(xa_air_err_p(r))) {
    throw std::runtime_error(al_str(al_tail(r)));
  } else {
    return al_tail(r);
  }
}

/// Convenience wrapper lowering raw Alien source text directly to textual AIR-L.
[[nodiscard]] AlVal xa_air_lower_src_l_text(auto src) {
  const auto r = xa_air_lower_to_l_text("src_mod", src);
  if (al_truthy(xa_air_err_p(r))) {
    throw std::runtime_error(al_str(al_tail(r)));
  } else {
    return al_tail(r);
  }
}

/// Walk newly prepended cmod .data entries (from cur down to stop-tail) and extract each emitted `xjtbl_*`
/// jump table as `(jtbl-lbl slot0 slot1 ...)` preserving every slot in `.data` emission order (including duplicates)
/// so `alien-ir-verify` derives exact table span from the slot manifest length.
[[nodiscard]] AlVal xa_dump_air_mir_extract_jtbls(auto cur, auto stop_tail, auto tgts, auto tseen, auto acc) {
  if (al_is_null(cur) || al_eq(cur, stop_tail)) {
    return acc;
  } else {
    const auto it = al_head(cur);
    const auto op = al_if((al_is_pair(it) && al_is_int(al_head(it))), [&]() { return al_head(it); }, [&]() { return int64_t{-1}; });
    if ((op == int64_t{47}) && al_is_pair(al_tail(it)) && al_is_str(al_nth(int64_t{1}, it))) {
      const auto tgt = al_nth(int64_t{1}, it);
      return xa_dump_air_mir_extract_jtbls(al_tail(cur), stop_tail, al_cons(tgt, tgts), tseen, acc);
    } else if ((op == int64_t{0}) &&
      al_is_pair(al_tail(it)) &&
      al_is_str(al_nth(int64_t{1}, it)) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_nth(int64_t{1}, it);
        return ((al_len(s) >= int64_t{6}) && al_equal(al_sub(s, int64_t{0}, int64_t{6}), "xjtbl_"));
      }())) {
      return xa_dump_air_mir_extract_jtbls(
        al_tail(cur),
        stop_tail,
        nullptr,
        AlMap{},
        al_cons(al_cons(al_nth(int64_t{1}, it), tgts), acc)
      );
    } else {
      return xa_dump_air_mir_extract_jtbls(al_tail(cur), stop_tail, nullptr, AlMap{}, acc);
    }
  }
}

/// Serialize a list of escaped string labels as space-separated S-expression elements, closing with `)`.
[[nodiscard]] AlVal xa_dump_air_mir_jtbl_strs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_join_rev(al_cons(")", acc));
  } else {
    return xa_dump_air_mir_jtbl_strs(
      al_tail(xs),
      al_cons(xa_ir_sexp_esc(al_head(xs)), al_cons(" ", acc))
    );
  }
}

/// Serialize extracted jump-table entries `((jtbl-lbl tgt ...) ...)` for one MIR function entry.
[[nodiscard]] AlVal xa_dump_air_mir_jtbls_sexp_loop(auto jtbls, auto acc) {
  if (al_is_null(jtbls)) {
    return xa_join_rev(al_cons(")", acc));
  } else {
    const auto jt = al_head(jtbls);
    const auto item = xa_cat3(
      "(",
      xa_ir_sexp_esc(al_head(jt)),
      xa_dump_air_mir_jtbl_strs(al_tail(jt), nullptr)
    );
    return xa_dump_air_mir_jtbls_sexp_loop(
      al_tail(jtbls),
      al_cons(item, al_if(al_is_null(al_tail(acc)), [&]() { return acc; }, [&]() { return al_cons(" ", acc); }))
    );
  }
}

/// Serialize a function's emitted jump-table target lists (`nil` when none) for `(xa-air-mir-dump ...)`.
[[nodiscard]] AlVal xa_dump_air_mir_jtbls_sexp(auto jtbls) {
  if (al_is_null(jtbls)) {
    return "nil";
  } else {
    return xa_dump_air_mir_jtbls_sexp_loop(jtbls, al_list("("));
  }
}

/// Dump AIR-H, AIR-L, and AIR-lowered x86-64 MIR for external machine verification (alien-ir-verify --file).
/// Format:
///   (xa-air-mir-dump <mode-str> <air-h-mod> <air-l-mod> ((<fn-lbl> <n-gc-slots> <tot-bytes> <noguard-p> <insts> <jtbls>) ...))
[[nodiscard]] AlVal xa_dump_air_mir_fns_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto facts, auto ipra, auto acc) {
  if (al_is_null(funcs)) {
    return xa_join_rev(al_cons(")", acc));
  } else {
    const auto afn = al_head(funcs);
    const auto old_data = xa_cmod_xcmdata(cmod);
    const auto res = [&]() -> AlVal {
      if (al_is_null(facts)) {
        return xa_be_x64_compile_fn_opts(afn, fn_lbl_map, data_map, cmod, nullptr, true);
      } else {
        return xa_be_x64_compile_fn_with_facts_ipra(
          afn,
          fn_lbl_map,
          data_map,
          cmod,
          nullptr,
          true,
          al_nth(int64_t{0}, facts),
          al_nth(int64_t{1}, facts),
          al_nth(int64_t{2}, facts),
          al_nth(int64_t{3}, facts),
          al_if(al_is_null(ipra), [&]() { return nullptr; }, [&]() { return al_at_c<1>(ipra); })
        );
      }
    }();
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto meta = al_nth(int64_t{2}, payload);
      const auto n_gc_slots = al_nth(int64_t{1}, meta);
      const auto tot_bytes = al_nth(int64_t{2}, meta);
      const auto noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard");
      const auto opt = xa_peephole_for_mod(xa_be_x64_ipra_align(ipra, afn, ir_list), new_cmod);
      const auto ninsts = xa_norm_insts(opt);
      const auto flbl = xa_be_x64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
      const auto jtbls = xa_dump_air_mir_extract_jtbls(
        xa_cmod_xcmdata(new_cmod),
        old_data,
        nullptr,
        AlMap{},
        nullptr
      );
      const auto entry = xa_cat5(
        xa_cat5("(", xa_ir_sexp_esc(flbl), " ", al_str(n_gc_slots), " "),
        al_str(tot_bytes),
        (al_truthy(noguard_p) ? " t\n" : " nil\n"),
        xa_ir_sexp_list(ninsts),
        xa_cat4(
          " ",
          xa_dump_air_mir_jtbls_sexp(jtbls),
          xa_be_x64_tier2_dump_ev_data(afn, ninsts, xa_cmod_xcmdata(new_cmod)),
          ")\n"
        )
      );
      return xa_dump_air_mir_fns_loop(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        new_cmod,
        facts,
        xa_be_x64_ipra_record(ipra, afn, ir_list),
        al_cons(entry, acc)
      );
    }
  }
}

/// Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, returning chunk strings for streaming output.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_dump_air_mir_sexp_chunks(auto forms, auto m4b_p, auto o2) {
  const auto cmod0 = al_if(al_truthy(m4b_p), [&]() { return xa_air_prep_cmod_opts(forms, "all", true, nullptr, true, o2, nullptr, nullptr, true); }, [&]() { return xa_air_prep_cmod(forms, "all", nullptr, nullptr, true, o2, nullptr, nullptr); });
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto mod_data = xa_air_mod_data(hmod);
  const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
  const auto lmod0 = xa_air_opt_compile_hmod(nullptr, hmod);
  const auto lfuncs0 = xa_air_mod_funcs(lmod0);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_emit_lam_clos(lfuncs0, fn_lbl_map, top_fn, cmod0);
  const auto lmod = [&]() -> AlVal {
    if (al_truthy(m4b_p) &&
      al_is_null(xa_cmod_sandbox_p(cmod0b)) &&
      (!(al_truthy(xa_air_m4b_mod_uses_jit_p(lmod0, xa_air_rt_collect_bclo_refs(lmod0, cmod0b)))))) {
      return xa_air_opt_no_sb2_mod(lmod0);
    } else {
      return lmod0;
    }
  }();
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto sh = xa_air_print_mod(hmod);
  const auto sl = xa_air_print_mod(lmod);
  const auto production_p = al_and(m4b_p, [&]() -> AlVal { return o2; });
  const auto target = xa_air_ra_target_x64();
  const auto nhr = al_if(al_truthy(production_p), [&]() { return xa_be_x64_mk_nhr_ctx(lfuncs, target); }, [&]() { return nullptr; });
  const auto facts = [&]() -> AlVal {
    if (al_truthy(production_p)) {
      return al_list(
        target,
        xa_be_x64_compute_sv_lbls(lfuncs, fn_lbl_map),
        xa_be_x64_compute_nogc_fns(lfuncs),
        nhr
      );
    } else {
      return nullptr;
    }
  }();
  const auto smir = xa_dump_air_mir_fns_loop(
    lfuncs,
    fn_lbl_map,
    data_map,
    cmod0b,
    facts,
    al_if(al_truthy(production_p), [&]() { return xa_be_x64_ipra_init(lfuncs, nhr); }, [&]() { return nullptr; }),
    al_cons("(\n", nullptr)
  );
  const auto mode_str = [&]() -> AlVal {
    if (al_truthy(m4b_p)) {
      if (al_truthy(o2)) {
        return "\"air-m4b-o2\"";
      } else {
        return "\"air-m4b\"";
      }
    } else if (al_truthy(o2)) {
      return "\"air-o2\"";
    } else {
      return "\"air\"";
    }
  }();
  return al_list(
    xa_cat5("(", xa_be_x64_mir_dump_root(), " ", mode_str, "\n"),
    sh,
    "\n",
    sl,
    "\n",
    smir,
    xa_be_x64_mir_dump_rt_air(lmod),
    ")\n"
  );
}

/// Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, serializing into one S-expression string.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_dump_air_mir_sexp_core(auto forms, auto m4b_p, auto o2) {
  const auto cs = xa_dump_air_mir_sexp_chunks(forms, m4b_p, o2);
  return xa_cat5(
    xa_cat3(al_nth(int64_t{0}, cs), al_nth(int64_t{1}, cs), al_nth(int64_t{2}, cs)),
    al_nth(int64_t{3}, cs),
    al_nth(int64_t{4}, cs),
    al_nth(int64_t{5}, cs),
    al_cat(al_nth(int64_t{6}, cs), al_nth(int64_t{7}, cs))
  );
}

/// Dump default `-O1` AIR-H/AIR-L/MIR verification S-expressions to `out-path` (used by `alien-ir-verify`).
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_mir_to(auto forms, auto out_path) {
  return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, nullptr, nullptr));
}

/// Dump `-O2` AIR-H/AIR-L/MIR verification S-expressions to `out-path` for independent `-O2` auditing.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_mir_o2_to(auto forms, auto out_path) {
  return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, nullptr, true));
}

/// Dump M4b-enabled AIR-H/AIR-L/MIR verification S-expressions to `out-path` for M4b backend checks.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_m4b_mir_to(auto forms, auto out_path) {
  return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, true, nullptr));
}

/// Dump the shaken M4b -O2 path for independent production AIR/MIR checks.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_m4b_mir_o2_to(auto forms, auto out_path) {
  return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, true, true));
}

/// Format one symbolic AArch64 MIR instruction tuple as a single-line S-expression.
[[nodiscard]] AlVal xa_dump_air_a64_inst(auto ins) {
  const auto op = al_head(ins);
  const auto args = al_tail(ins);
  if (al_is_null(args)) {
    return xa_cat3("(", al_str(op), ")\n");
  } else {
    return xa_ir_sexp_args_loop(args, al_cons(al_str(op), al_cons("(", nullptr)));
  }
}

/// Serialize a list of symbolic AArch64 MIR instructions into an S-expression list body.
[[nodiscard]] AlVal xa_dump_air_a64_insts_loop(auto insts, auto acc) {
  if (al_is_null(insts)) {
    return xa_join_rev(al_cons(")", acc));
  } else {
    return xa_dump_air_a64_insts_loop(
      al_tail(insts),
      al_cons(xa_dump_air_a64_inst(al_head(insts)), acc)
    );
  }
}

/// Serialize a symbolic AArch64 MIR instruction sequence as a parenthesized S-expression list.
[[nodiscard]] AlVal xa_dump_air_a64_insts(auto insts) {
  if (al_is_null(insts)) {
    return "()";
  } else {
    return xa_dump_air_a64_insts_loop(insts, al_cons("(\n", nullptr));
  }
}

/// Compile each AIR-L function to symbolic AArch64 MIR (with module no-heap-regs facts `nhr`, nil to disable) and
/// serialize `(fn-lbl n-gc tot-bytes noguard insts jtbls)`.
[[nodiscard]] AlVal xa_dump_air_a64_fns_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto target, auto sv_m, auto nhr, auto acc) {
  if (al_is_null(funcs)) {
    return xa_join_rev(al_cons(")", acc));
  } else {
    const auto afn = al_head(funcs);
    const auto old_data = xa_cmod_xcmdata(cmod);
    const auto res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
      afn,
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      true,
      target,
      sv_m,
      nhr
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto meta = al_nth(int64_t{2}, payload);
      const auto n_gc_slots = al_nth(int64_t{1}, meta);
      const auto tot_bytes = al_nth(int64_t{2}, meta);
      const auto noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard");
      const auto flbl = xa_be_a64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
      const auto jtbls = xa_dump_air_mir_extract_jtbls(
        xa_cmod_xcmdata(new_cmod),
        old_data,
        nullptr,
        AlMap{},
        nullptr
      );
      const auto entry = xa_cat5(
        xa_cat5("(", xa_ir_sexp_esc(flbl), " ", al_str(n_gc_slots), " "),
        al_str(tot_bytes),
        (al_truthy(noguard_p) ? " t\n" : " nil\n"),
        xa_dump_air_a64_insts(ir_list),
        xa_cat4(
          " ",
          xa_dump_air_mir_jtbls_sexp(jtbls),
          xa_be_a64_mir_dump_ev_data(afn, ir_list, xa_cmod_xcmdata(new_cmod)),
          ")\n"
        )
      );
      return xa_dump_air_a64_fns_loop(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        new_cmod,
        target,
        sv_m,
        nhr,
        al_cons(entry, acc)
      );
    }
  }
}

/// Evidence-bound variant of xa-dump-air-a64-fns-loop for a `-v2` dump with AIR-L: each function is compiled with
/// xa-be-a64-compile-fn-ev, so its entry carries the `csp-v1` binding to the compiled AIR-L function; returns
/// `(entry-texts-reversed . compiled-fns)`, the compiled functions in order for the dump's AIR-L section.
[[nodiscard]] AlVal xa_dump_air_a64_fns_ev_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto target, auto sv_m, auto nhr, auto acc, auto fns) {
  if (al_is_null(funcs)) {
    return al_cons(acc, al_reverse(fns));
  } else {
    const auto afn = al_head(funcs);
    const auto old_data = xa_cmod_xcmdata(cmod);
    const auto res = xa_be_a64_compile_fn_ev(afn, fn_lbl_map, data_map, cmod, target, sv_m, nhr);
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list = al_nth(int64_t{0}, payload);
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto flbl = xa_be_a64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
      const auto jtbls = xa_dump_air_mir_extract_jtbls(
        xa_cmod_xcmdata(new_cmod),
        old_data,
        nullptr,
        AlMap{},
        nullptr
      );
      const auto entry = xa_cat5(
        xa_cat5(
          "(",
          xa_ir_sexp_esc(flbl),
          " ",
          al_str(al_nth(int64_t{1}, al_nth(int64_t{2}, payload))),
          " "
        ),
        al_str(al_nth(int64_t{2}, al_nth(int64_t{2}, payload))),
        (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard")) ? " t\n" : " nil\n"),
        xa_dump_air_a64_insts(ir_list),
        xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(jtbls), al_nth(int64_t{3}, payload), ")\n")
      );
      return xa_dump_air_a64_fns_ev_loop(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        new_cmod,
        target,
        sv_m,
        nhr,
        al_cons(entry, acc),
        al_cons(al_nth(int64_t{4}, payload), fns)
      );
    }
  }
}

/// Lower and optimize a module through AIR-H, AIR-L, and AArch64 MIR, serializing all three stages into one
/// `(xa-air-a64-mir-dump-v2 <mode> <air-h> <air-l> <mir-fns>)` S-expression for `alien-ir-verify`, returned as its text
/// chunks in order (a large module's dump exceeds the single-string limit; xa-dump-air-a64-write writes the chunks).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_dump_air_a64_mir_sexp_core(auto forms, auto o2) {
  const auto cmod0 = xa_air_prep_cmod_opts(forms, "all", true, nullptr, true, o2, nullptr, nullptr, true);
  const auto top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), int64_t{0});
  const auto fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
  const auto lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, al_list("module", true, nullptr));
  const auto hmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(lr))) {
      throw std::runtime_error(al_str(al_tail(lr)));
    } else {
      return al_tail(lr);
    }
  }();
  const auto mod_data = xa_air_mod_data(hmod);
  const auto data_map = xa_air_build_data_map_loop(mod_data, AlMap{});
  const auto lmod = xa_air_opt_compile_hmod(nullptr, hmod);
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, int64_t{0});
  const auto cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
  const auto sv_m = xa_be_a64_compute_sv_lbls(lfuncs, fn_lbl_map);
  const auto sh = xa_air_print_mod(hmod);
  const auto er = xa_dump_air_a64_fns_ev_loop(
    lfuncs,
    fn_lbl_map,
    data_map,
    cmod0b,
    xa_air_ra_target_a64(),
    sv_m,
    xa_be_a64_user_nhr_fns(lfuncs, cmod0b),
    nullptr,
    nullptr
  );
  const auto sl = xa_air_print_mod(
    xa_air_mk_mod(
      xa_air_mod_name(lmod),
      xa_air_mod_data(lmod),
      al_tail(er),
      xa_air_mod_attrs(lmod)
    )
  );
  const auto mode_str = (al_truthy(o2) ? "\"a64-o2\"" : "\"a64\"");
  return al_cons(xa_cat5("(", xa_be_a64_mir_dump_root(), " ", mode_str, "\n"), al_cons(sh, al_cons("\n", al_cons(sl, al_cons("\n(\n", al_reverse(al_cons("))\n", al_head(er))))))));
}

/// Write the dump text chunks `chunks` to `out-path` in order.
// effects: (!fs-rw !io !try)
[[nodiscard]] AlVal xa_dump_air_a64_write(auto out_path, auto chunks) {
  [[maybe_unused]] const auto _w = al_write_file(out_path, "");
  return xa_dump_air_a64_append(out_path, chunks);
}

/// Append each chunk of `chunks` to `out-path`, returning "OK".
// effects: (!fs-rw !io !try)
[[nodiscard]] AlVal xa_dump_air_a64_append(auto out_path, auto chunks) {
  if (al_is_null(chunks)) {
    return "OK";
  } else {
    [[maybe_unused]] const auto _a = append_file(out_path, al_head(chunks));
    return xa_dump_air_a64_append(out_path, al_tail(chunks));
  }
}

/// Dump default `-O1` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` (used by `alien-ir-verify --arch aarch64`).
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_a64_mir_to(auto forms, auto out_path) {
  return xa_dump_air_a64_write(out_path, xa_dump_air_a64_mir_sexp_core(forms, nullptr));
}

/// Dump `-O2` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` for independent AArch64 `-O2` auditing.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_a64_mir_o2_to(auto forms, auto out_path) {
  return xa_dump_air_a64_write(out_path, xa_dump_air_a64_mir_sexp_core(forms, true));
}

/// Build a direct `(name -> (name nil arity))` label map for a Typed Alien-S routine list.
[[nodiscard]] AlVal xa_dump_air_a64_s_lbls(auto routines, auto m) {
  if (al_is_null(routines)) {
    return m;
  } else {
    const auto hdr = xa_air_rt_parse_routine_hdr(al_head(routines));
    const auto nm = al_nth(int64_t{0}, hdr);
    const auto arity = xa_list_len(al_nth(int64_t{1}, hdr));
    return xa_dump_air_a64_s_lbls(al_tail(routines), xa_sb_put(nm, al_list(nm, nullptr, arity), m));
  }
}

/// Expand, lower, optimize, AIR-verify (Layer-0 privileged leaves), and dump a Typed Alien-S module's AArch64 MIR.
// effects: (!fs-rw !jit !io !try)
[[nodiscard]] AlVal xa_dump_air_a64_s_mir_to(auto s_forms, auto out_path) {
  const auto routines = xa_air_rt_s_expand_mod(s_forms);
  const auto m0 = xa_air_rt_lower_mod("alien_s_a64", routines, "aarch64");
  const auto opt = xa_air_opt_l_mod(m0);
  const auto lmod = [&]() -> AlVal {
    if (al_truthy(xa_air_err_p(opt))) {
      throw std::runtime_error(al_str(al_tail(opt)));
    } else {
      return al_tail(opt);
    }
  }();
  const auto vr = xa_air_verify_mod_opts(lmod, true);
  [[maybe_unused]] const auto _chk = [&]() -> AlVal {
    if (al_is_null(al_head(vr))) {
      throw std::runtime_error(al_str(xa_air_drv_join_errs(al_nth(int64_t{1}, vr), "")));
    } else {
      return true;
    }
  }();
  const auto lfuncs = xa_air_mod_funcs(lmod);
  const auto fn_lbl_map = xa_dump_air_a64_s_lbls(routines, AlMap{});
  const auto smir = xa_dump_air_a64_fns_loop(
    lfuncs,
    fn_lbl_map,
    AlMap{},
    xa_cmod_new(),
    xa_air_ra_target_a64(),
    nullptr,
    nullptr,
    al_cons("(\n", nullptr)
  );
  const auto src = xa_cat3(xa_be_a64_mir_dump_head("a64-alien-s", nullptr, lmod), smir, ")\n");
  (void)(al_write_file(out_path, src));
  return "OK";
}

/// AIR-L fixture typing each reserved W13-D op once, plus a reserved trailing clause, attr key or function attribute
/// selected by `variant` (0: clean, 3: mistyped `v.sdot`, others: see `xa-w13-st-fn-attrs` / `xa-w13-st-ret-line`).
[[nodiscard]] AlVal xa_w13_st_src(auto variant) {
  return al_cat("(air-module w13st (attrs privileged)\n", "  (func w13_ops ((p ptr) (h i64) (x f32)) -> (i64)\n", "    (attrs (effects read write) noguard", xa_w13_st_fn_attrs(variant), ")\n", "    (block b0 ((p ptr) (h i64) (x f32))\n", "      (= (acc (vec i32 4)) (v.load (type (vec i32 4)) p (i 0)))\n", "      (= (a (vec i16 8)) (v.load (type (vec i16 8)) p (i 16)))\n", "      (= (b (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n", ((variant == int64_t{3}) ? "      (= (d (vec i32 4)) (v.sdot acc a b))\n" : "      (= (d (vec i32 4)) (v.sdot acc a a))\n"), "      (= (w (vec f32 4)) (v.f16.widen a (i 1)))\n", "      (= (n (vec i16 8)) (v.f16.narrow w w))\n", "      (v.store (type (vec i32 4)) p (i 48) d)\n", "      (v.store (type (vec i16 8)) p (i 64) n)\n", "      (= (s f32) (l.f16.widen h))\n", "      (= (r i64) (l.f16.narrow s)", xa_w13_st_ret_line(variant), ")\n", "      (ret r))))\n");
}

/// Reserved function attribute appended to the fixture's `(attrs ...)` (2: `h-final`, 6: `(h-final)`, 7: `fpre`,
/// 8: `wproof-body`), else none.
[[nodiscard]] AlVal xa_w13_st_fn_attrs(auto variant) {
  if (variant == int64_t{2}) {
    return " h-final";
  } else if (variant == int64_t{6}) {
    return " (h-final)";
  } else if (variant == int64_t{7}) {
    return " fpre";
  } else if (variant == int64_t{8}) {
    return " wproof-body";
  } else {
    return "";
  }
}

/// Reserved trailing clause on the `l.f16.narrow` line (1: `(abi ...)`, 4: `(attr wproof (1))`, 5: `(attr fma3 t)`).
[[nodiscard]] AlVal xa_w13_st_ret_line(auto variant) {
  if (variant == int64_t{1}) {
    return " (abi (raw-mv))";
  } else if (variant == int64_t{4}) {
    return " (attr wproof (1))";
  } else if (variant == int64_t{5}) {
    return " (attr fma3 t)";
  } else {
    return "";
  }
}

/// Failing labels of the reserved-input fixtures `cases` (`(variant needle label)`) that parse or miss `needle`.
[[nodiscard]] AlVal xa_w13_st_reject_checks(auto cases, auto bad) {
  if (al_is_null(cases)) {
    return bad;
  } else {
    const auto c = al_head(cases);
    const auto p = xa_air_parse_str(xa_w13_st_src(al_nth(int64_t{0}, c)));
    return xa_w13_st_reject_checks(
      al_tail(cases),
      al_if((al_truthy(xa_air_err_p(p)) && xa_w13_st_has_p(al_str(al_tail(p)), al_nth(int64_t{1}, c))), [&]() { return bad; }, [&]() { return al_cons(al_nth(int64_t{2}, c), bad); })
    );
  }
}

/// Failing check labels of the W13-0 op table, fact schema, reserved parser clauses and verifier typing, onto `bad`.
[[nodiscard]] AlVal xa_w13_st_air_checks(auto bad) {
  const auto ops = al_list(
    al_cons("v.sdot", int64_t{3}),
    al_cons("v.f16.widen", int64_t{2}),
    al_cons("v.f16.narrow", int64_t{2}),
    al_cons("l.f16.widen", int64_t{1}),
    al_cons("l.f16.narrow", int64_t{1})
  );
  const auto b0 = al_if(al_truthy(xa_w13_st_ops_ok_p(ops)), [&]() { return bad; }, [&]() { return al_cons(al_sym("op-table"), bad); });
  const auto good = al_list(
    al_list("len-lin", int64_t{3}),
    al_list("len-lin", int64_t{-4}, al_list(int64_t{2}, "n"), al_list(int64_t{1}, "m")),
    al_list("shape", "pt")
  );
  const auto badf = al_list(
    al_list("len-lin", int64_t{-1}),
    al_list("len-lin", int64_t{1099511627776LL}),
    al_list("len-lin", int64_t{0}, al_list(int64_t{0}, "n")),
    al_list(
      "len-lin",
      int64_t{0},
      al_list(int64_t{1}, "a"),
      al_list(int64_t{1}, "b"),
      al_list(int64_t{1}, "c"),
      al_list(int64_t{1}, "d"),
      al_list(int64_t{1}, "e")
    ),
    al_list("shape", "")
  );
  const auto b1 = al_if((al_truthy(xa_w13_st_all_p(good, true)) && al_truthy(xa_w13_st_all_p(badf, nullptr))), [&]() { return b0; }, [&]() { return al_cons(al_sym("fact-schema"), b0); });
  const auto b2 = [&]() -> AlVal {
    if (al_truthy(xa_air_fact_dyn_p(al_list("shape", "pt"))) &&
      (!(al_truthy(xa_air_fact_dyn_p(al_list("len-lin", int64_t{3}))))) &&
      al_truthy(xa_air_fact_peer_p(al_list("len-lin", int64_t{0}, al_list(int64_t{1}, "n")))) &&
      (!(al_truthy(xa_air_fact_peer_p(al_list("len-lin", int64_t{3})))))) {
      return b1;
    } else {
      return al_cons(al_sym("fact-dyn-peer"), b1);
    }
  }();
  const auto p0 = xa_air_parse_str(xa_w13_st_src(int64_t{0}));
  const auto b3 = al_if((al_truthy(al_head(p0)) && al_truthy(al_head(xa_air_verify_mod_opts(al_tail(p0), true)))), [&]() { return b2; }, [&]() { return al_cons(al_sym("clean-fixture"), b2); });
  const auto b5 = xa_w13_st_reject_checks(
    al_list(
      al_list(int64_t{1}, "reserved (abi ...) clause", al_sym("abi-clause")),
      al_list(int64_t{2}, "reserved (h-final ...) clause", al_sym("h-final")),
      al_list(int64_t{4}, "reserved attr key wproof", al_sym("attr-wproof")),
      al_list(int64_t{5}, "reserved attr key fma3", al_sym("attr-fma3")),
      al_list(int64_t{6}, "reserved (h-final ...) clause", al_sym("h-final-list")),
      al_list(int64_t{7}, "reserved (fpre ...) clause", al_sym("fpre-atom")),
      al_list(int64_t{8}, "reserved (wproof-body ...) clause", al_sym("wproof-body-atom"))
    ),
    b3
  );
  const auto p3 = xa_air_parse_str(xa_w13_st_src(int64_t{3}));
  if (al_truthy(al_head(p3)) &&
    (!(al_truthy(al_head(xa_air_verify_mod_opts(al_tail(p3), true)))))) {
    return b5;
  } else {
    return al_cons(al_sym("sdot-typing"), b5);
  }
}

/// True when every reserved op of `ops` has its op-table arity.
[[nodiscard]] AlVal xa_w13_st_ops_ok_p(auto ops) {
  if (al_is_null(ops)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto oi = xa_air_op_info(al_head(al_head(ops)));
    return (al_is_pair(oi) && al_equal(al_nth(int64_t{2}, oi), al_tail(al_head(ops))));
  }())) {
    return xa_w13_st_ops_ok_p(al_tail(ops));
  } else {
    return nullptr;
  }
}

/// True when every fact of `fs` has validity `want`.
[[nodiscard]] AlVal xa_w13_st_all_p(auto fs, auto want) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_eq((!al_is_null(xa_air_fact_valid_p(al_head(fs)))), want)) {
    return xa_w13_st_all_p(al_tail(fs), want);
  } else {
    return nullptr;
  }
}

/// True when `s` contains `needle`.
[[nodiscard]] bool xa_w13_st_has_p(std::string s, std::string needle) {
  return (al_string_find(s, needle, int64_t{0}) >= int64_t{0});
}

/// True when thunk `f` raises an error whose text contains `needle` (the fail-closed backend and encoder stubs).
// effects: (!try)
[[nodiscard]] AlVal xa_w13_st_raises_p(auto f, std::string needle) {
  const auto r = al_try(f);
  return ((!(al_eq(al_at_c<0>(r), al_sym("ok")))) && xa_w13_st_has_p(al_str(al_at_c<1>(r)), needle));
}

/// Checks that the W13-D instruction shapes reach the size table, encoder and GAS printer.
[[nodiscard]] AlVal xa_w13_st_mir_forms_p(auto forms) {
  if (al_is_null(forms)) {
    return true;
  } else {
    const auto ins = al_head(forms);
    return al_and(
      al_is_null(xa_be_x64_chk_one_inst(ins, int64_t{0}, nullptr)),
      [&]() -> AlVal {
        return al_and(
          (xa_inst_size(ins, int64_t{0}) > int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(xa_enc_inst_raw(ins, int64_t{0}, AlMap{}, nullptr)),
              [&]() -> AlVal {
                return al_and(
                  (al_len(xa_gas_inst(ins)) > int64_t{0}),
                  [&]() -> AlVal {
                    return xa_w13_st_mir_forms_p(al_tail(forms));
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

/// Check MIR integration and ABI layouts; lowered FP16 and signed dot are covered by the end-to-end fixture.
// effects: (!io !try)
[[nodiscard]] AlVal xa_w13_st_be_checks(auto bad) {
  const auto b2 = [&]() -> AlVal {
    if (al_equal(xa_op_id("vfnmadd231sd-xxx"), int64_t{215}) &&
      al_equal(xa_op_id("pmaddwd-xx"), int64_t{217}) &&
      al_equal(xa_op_id("shufps-xxi"), int64_t{221}) &&
      al_equal(xa_op_id("cmpps-xxi"), int64_t{223}) &&
      al_equal(xa_op_id("vcvtps2ph-xxi"), int64_t{226})) {
      return bad;
    } else {
      return al_cons(al_sym("mir-names"), bad);
    }
  }();
  const auto forms = sexp(
    sexp(int64_t{215}, int64_t{15}, int64_t{8}, int64_t{2}),
    sexp(int64_t{216}, int64_t{2}, int64_t{9}, int64_t{12}),
    sexp(int64_t{217}, int64_t{10}, int64_t{1}),
    sexp(int64_t{218}, int64_t{11}, int64_t{3}),
    sexp(int64_t{219}, int64_t{2}, int64_t{12}),
    sexp(int64_t{220}, int64_t{13}, int64_t{8}),
    sexp(int64_t{221}, int64_t{0}, int64_t{15}, int64_t{221}),
    sexp(int64_t{222}, int64_t{15}, int64_t{14}),
    sexp(int64_t{223}, int64_t{8}, int64_t{9}, int64_t{3}),
    sexp(int64_t{224}, int64_t{9}, int64_t{15}),
    sexp(int64_t{225}, int64_t{10}, int64_t{2}),
    sexp(int64_t{226}, int64_t{15}, int64_t{8}, int64_t{0})
  );
  const auto b3 = [&]() -> AlVal {
    if (al_truthy(xa_w13_st_mir_forms_p(forms)) &&
      al_is_pair(xa_be_x64_chk_one_inst(sexp(int64_t{215}, int64_t{0}, int64_t{1}), int64_t{0}, nullptr)) &&
      al_is_pair(xa_be_x64_chk_one_inst(sexp(int64_t{217}, int64_t{0}, int64_t{16}), int64_t{0}, nullptr)) &&
      al_is_pair(xa_be_x64_chk_one_inst(
        sexp(int64_t{220}, int64_t{0}, int64_t{256}),
        int64_t{0},
        nullptr
      )) &&
      al_is_pair(xa_be_x64_chk_one_inst(
        sexp(int64_t{221}, int64_t{0}, int64_t{1}, int64_t{-1}),
        int64_t{0},
        nullptr
      )) &&
      al_is_pair(xa_be_x64_chk_one_inst(
        sexp(int64_t{223}, int64_t{0}, int64_t{1}, int64_t{3}, int64_t{4}),
        int64_t{0},
        nullptr
      )) &&
      al_is_pair(xa_be_x64_chk_one_inst(
        al_cons(int64_t{225}, al_cons(int64_t{0}, int64_t{1})),
        int64_t{0},
        nullptr
      )) &&
      al_is_pair(xa_be_x64_chk_one_inst(
        sexp(int64_t{226}, int64_t{0}, int64_t{1}, int64_t{1}),
        int64_t{0},
        nullptr
      )) &&
      al_is_pair(xa_be_x64_chk_one_inst(sexp(int64_t{999}, int64_t{0}, int64_t{1}), int64_t{0}, nullptr))) {
      return b2;
    } else {
      return al_cons(al_sym("mir-shapes"), b2);
    }
  }();
  const auto b4 = [&]() -> AlVal {
    if (al_truthy(xa_w13_st_raises_p(
        [=]() -> AlVal {
          return xa_inst_size(al_list(int64_t{999}, int64_t{0}, int64_t{1}), int64_t{0});
        },
        "Unknown x86-64 MIR opcode: 999"
      )) &&
      al_truthy(xa_w13_st_raises_p(
        [=]() -> AlVal {
          return xa_enc_inst_raw(
            al_list(int64_t{999}, int64_t{0}, int64_t{1}, int64_t{0}),
            int64_t{0},
            AlMap{},
            nullptr
          );
        },
        "Unknown x86-64 MIR opcode"
      )) &&
      al_truthy(xa_w13_st_raises_p(
        [=]() -> AlVal {
          return xa_enc_inst_raw(
            al_list(int64_t{146}, int64_t{0}, int64_t{1}),
            int64_t{0},
            AlMap{},
            nullptr
          );
        },
        "Unknown x86-64 MIR opcode"
      )) &&
      al_truthy(xa_w13_st_raises_p(
        [=]() -> AlVal {
          return xa_enc_inst_raw(al_list(int64_t{-1}, int64_t{0}), int64_t{0}, AlMap{}, nullptr);
        },
        "Unknown x86-64 MIR opcode"
      )) &&
      al_truthy(xa_w13_st_raises_p(
        [=]() -> AlVal {
          return xa_gas_inst(al_list(int64_t{999}, int64_t{0}, int64_t{1}, int64_t{2}));
        },
        "Unknown x86-64 MIR opcode"
      )) &&
      (xa_inst_size(al_list(int64_t{66}, int64_t{1}), int64_t{0}) == int64_t{3}) &&
      (xa_enc_chunks_len(
        xa_enc_inst_raw(al_list(int64_t{66}, int64_t{1}), int64_t{0}, AlMap{}, nullptr),
        int64_t{0}
      ) == int64_t{3}) &&
      al_equal(xa_gas_inst(al_list(int64_t{37}, int64_t{1}, int64_t{2})), "  imul rcx, rdx\n")) {
      return b3;
    } else {
      return al_cons(al_sym("mir-unknown"), b3);
    }
  }();
  return xa_w13_st_hook_checks(xa_w13_st_layout_checks(b4));
}

/// Failing check labels of the legacy argument and result layouts (GPR, FP and SIMD overflow, mixed order) onto `bad`.
[[nodiscard]] AlVal xa_w13_st_layout_checks(auto bad) {
  const auto a64 = xa_air_ra_target_a64();
  const auto x64 = xa_air_ra_target_x64();
  const auto reps = al_list(
    "val",
    "f64",
    "i64",
    "simd",
    "f64",
    "f64",
    "f64",
    "f64",
    "f64",
    "f64",
    "simd",
    "f64",
    "val",
    "val",
    "val",
    "val",
    "val",
    "val",
    "val"
  );
  const auto la = xa_air_int_arg_layout(a64, al_sym("legacy"), reps, al_list("val", "f64", "i64"));
  const auto lx = xa_air_int_arg_layout(
    x64,
    al_sym("raw-f64-v2"),
    reps,
    al_list("val", "val", "val", "val", "val", "f64")
  );
  const auto ok = al_and(
    al_equal(xa_air_int_arg_slot(la, int64_t{0}), al_list(al_sym("gpr"), int64_t{0})),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_air_int_arg_slot(la, int64_t{1}), al_list(al_sym("fp"), "d0")),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_int_arg_slot(la, int64_t{3}), al_list(al_sym("fp"), "d1")),
            [&]() -> AlVal {
              return al_and(
                al_equal(xa_air_int_arg_slot(la, int64_t{9}), al_list(al_sym("fp"), "d7")),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_int_arg_slot(la, int64_t{10}), al_list(al_sym("extra"), int64_t{0}, al_sym("simd"))),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_int_arg_slot(la, int64_t{11}), al_list(al_sym("extra"), int64_t{2}, al_sym("fp"))),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_air_int_arg_slot(la, int64_t{17}), al_list(al_sym("gpr"), int64_t{7})),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_air_int_arg_slot(la, int64_t{18}), al_list(al_sym("extra"), int64_t{3}, al_sym("gpr"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xa_air_int_arg_slot(lx, int64_t{16}), al_list(al_sym("extra"), int64_t{3}, al_sym("gpr"))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(xa_air_int_arg_slot(lx, int64_t{18}), al_list(al_sym("extra"), int64_t{5}, al_sym("gpr"))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(xa_air_int_ret_slot(la, int64_t{1}), al_list(al_sym("fp"), "d0")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(xa_air_int_ret_slot(la, int64_t{2}), al_list(al_sym("gpr"), "x1")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(xa_air_int_ret_slot(lx, int64_t{4}), al_list(al_sym("mv-root"), int64_t{0})),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_equal(xa_air_int_ret_slot(lx, int64_t{5}), al_list(al_sym("fp"), "xmm0")),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xa_air_int_fp_arg_reg_p(nullptr, int64_t{7}),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                (!(al_truthy(xa_air_int_fp_arg_reg_p(nullptr, int64_t{8})))),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xa_air_int_fp_arg_reg_p(la, int64_t{7}),
                                                                    [&]() -> AlVal {
                                                                      return ((!(al_truthy(xa_air_int_fp_ret_reg_p(la, int64_t{8})))) &&
                                                                        al_is_null(xa_air_int_call_layout(nullptr, a64)));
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
  if (al_truthy(ok)) {
    return bad;
  } else {
    return al_cons(al_sym("legacy-layout"), bad);
  }
}

/// Failing check labels of the R1 hook plumbing (function and terminator layouts, the Win64 FP bound, frame Tier-2
/// slots, the `--fp-contract` cmod record and the XAO descriptor / stale-record hooks) onto `bad`.
// effects: (!io !try)
[[nodiscard]] AlVal xa_w13_st_hook_checks(auto bad) {
  const auto a64 = xa_air_ra_target_a64();
  const auto fn = al_head(xa_air_mod_funcs(al_tail(xa_air_parse_str(xa_w13_st_src(int64_t{0})))));
  const auto fl = xa_air_int_fn_layout(fn, a64);
  const auto w7 = xa_air_int_arg_layout(
    xa_air_ra_target_win64(),
    al_sym("legacy"),
    al_list("f64", "f64", "f64", "f64", "f64", "f64", "f64"),
    nullptr
  );
  const auto fr26 = xa_air_list_to_vec(al_cons(al_sym("x64-frame"), xa_w13_st_nils(int64_t{25}, nullptr)));
  const auto frs = xa_be_x64_fr_with_scratch(fr26, xa_air_ra_target_x64());
  const auto ok = (al_equal(xa_air_int_arg_slot(fl, int64_t{0}), al_list(al_sym("gpr"), int64_t{0})) &&
    al_equal(xa_air_int_arg_slot(fl, int64_t{2}), al_list(al_sym("fp"), "d0")) &&
    al_equal(xa_air_int_ret_slot(fl, int64_t{0}), al_list(al_sym("gpr"), "x0")) &&
    al_is_null(xa_air_int_fn_layout(fn, nullptr)) &&
    al_eq(xa_air_int_term_layout(nullptr, "ret", fl, a64), fl) &&
    al_is_null(xa_air_int_term_layout(nullptr, "tailcall.rt", fl, a64)) &&
    al_equal(xa_air_int_arg_slot(w7, int64_t{5}), al_list(al_sym("fp"), "xmm5")) &&
    al_equal(xa_air_int_arg_slot(w7, int64_t{6}), al_list(al_sym("extra"), int64_t{0}, al_sym("fp"))) &&
    (xa_be_x64_fr_tier2_out_bytes(fr26) == int64_t{0}) &&
    (al_len(frs) == int64_t{29}) &&
    (al_at_c<27>(frs) == int64_t{0}) &&
    (xa_be_a64_fr_tier2_out_bytes(fr26) == int64_t{0}) &&
    al_equal(xa_cmod_fp_contract_key(xa_xao_cmod_fp_contract(xa_cmod_new())), "") &&
    al_equal(xa_nth_safe(
      int64_t{11},
      xa_xao_cflags_put11(
        al_list(int64_t{1}, int64_t{2}),
        int64_t{0},
        "fp-contract=fast",
        nullptr
      )
    ), "fp-contract=fast") &&
    al_equal(xa_xao_abi_desc_emit(nullptr, nullptr, true, "obj"), "obj") &&
    al_equal(xa_xao_abi_entry_stale_rebuild(al_list(int64_t{1}, int64_t{2})), al_list(int64_t{1}, int64_t{2})));
  return xa_w13_st_cflags_checks(al_if(al_truthy(ok), [&]() { return bad; }, [&]() { return al_cons(al_sym("hook-plumbing"), bad); }));
}

/// Failing check label when a `cflags` rebuilder (declared return counts, pending contracts, type-check, multi-target,
/// strict-drop or ACR preemption slots) drops slot 10 (`acr-preempt`) or slot 11 (`fp-contract=fast`), or grows a default flag list, onto `bad`.
[[nodiscard]] AlVal xa_w13_st_cflags_checks(auto bad) {
  const auto fk = "fp-contract=fast";
  const auto cf = xa_xao_cflags_put11(nullptr, int64_t{0}, fk, nullptr);
  const auto mf = xa_cmod_set_cflags(xa_cmod_new(), cf);
  const auto ma = xa_cmod_with_acr_preempt(xa_cmod_new());
  const auto ok = al_and(
    al_equal(xa_cmod_fp_contract_key(xa_scan_record_declared_retcnt("f", true, al_sym("f64"), mf)), fk),
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_cmod_fp_contract_key(xa_scan_record_pending_contract("f", al_list(nullptr, nullptr), mf)), fk),
        [&]() -> AlVal {
          return al_and(
            xa_cmod_acr_preempt_p(xa_scan_record_declared_retcnt("f", true, al_sym("f64"), ma)),
            [&]() -> AlVal {
              return al_and(
                xa_cmod_acr_preempt_p(xa_scan_record_pending_contract("f", al_list(nullptr, nullptr), ma)),
                [&]() -> AlVal {
                  return (al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_tc(cf, true, nullptr))), fk) &&
                    al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_tc(cf, nullptr, true))), fk) &&
                    al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_mt(cf, al_list(nullptr)))), fk) &&
                    al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_drop_strict(cf))), fk) &&
                    al_equal(xa_cmod_fp_contract_key(xa_cmod_with_acr_preempt(mf)), fk) &&
                    (xa_list_len(xa_cflags_with_tc(nullptr, true, nullptr)) == int64_t{7}) &&
                    (xa_list_len(xa_cflags_drop_strict(al_list(int64_t{1}, int64_t{2}))) == int64_t{8}));
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(ok)) {
    return bad;
  } else {
    return al_cons(al_sym("cflags-slot11"), bad);
  }
}

/// `acc` with `n` nil elements prepended.
[[nodiscard]] AlVal xa_w13_st_nils(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_w13_st_nils(al_fx_sub(n, int64_t{1}), al_cons(nullptr, acc));
  }
}

/// W13 scaffolding selftest: check AIR typing, fail-closed parsing, x86-64 MIR
/// opcode integration, unknown-opcode rejection, and legacy ABI layout conventions.
/// Returns t or raises with the failing labels.
// effects: (!io !try)
[[nodiscard]] AlVal xa_w13_scaffold_selftest() {
  const auto bad = xa_w13_st_be_checks(xa_w13_st_air_checks(nullptr));
  if (al_is_null(bad)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("W13-0 scaffold selftest failed: ", al_format_sexp(al_reverse(bad)))));
  }
}

/// Push every element of `xs` onto `stk` without reversing (order-independent reachability walk).
// local
[[nodiscard]] AlVal xa_air_shake_push_all(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_air_shake_push_all(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return stk;
  }
}

/// Push `case` clause bodies onto `stk`, skipping datum keys.
// local
[[nodiscard]] AlVal xa_air_shake_push_case(auto cls, auto stk) {
  if (al_is_pair(cls)) {
    const auto cl = al_head(cls);
    return xa_air_shake_push_case(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xa_air_shake_push_all(al_tail(cl), stk); }, [&]() { return stk; })
    );
  } else {
    return stk;
  }
}

/// Push `cond` clause forms onto `stk`.
// local
[[nodiscard]] AlVal xa_air_shake_push_cond(auto cls, auto stk) {
  if (al_is_pair(cls)) {
    const auto cl = al_head(cls);
    return xa_air_shake_push_cond(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xa_air_shake_push_all(cl, stk); }, [&]() { return stk; })
    );
  } else {
    return stk;
  }
}

/// Push `let`/`let*` binding RHSs onto `stk` matching `xa-push-mc-rhss`.
// local
[[nodiscard]] AlVal xa_air_shake_push_let_rhss(auto bnds, auto stk) {
  if (al_is_pair(bnds)) {
    const auto b = al_head(bnds);
    return xa_air_shake_push_let_rhss(
      al_tail(bnds),
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_nth(int64_t{1}, b), stk); }, [&]() { return stk; })
    );
  } else {
    return stk;
  }
}

/// Fast `!map`-backed reachability scanner caching every checked symbol pointer in `seen` so each distinct symbol
/// undergoes `symbol-to-string` and `funs` lookup at most once across the entire module; tail-calls `xa-air-shake-bfs-u`.
// local
// !unique: vis: !map, seen: !map
[[nodiscard]] AlVal xa_air_shake_scan_u(auto stk, auto work, auto funs, AlMap vis, AlMap seen, int64_t stop_at) {
  if (al_is_null(stk)) {
    return xa_air_shake_bfs_u(work, funs, vis, seen, stop_at);
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr)) {
      if (al_is_null(expr) || al_has(seen, expr)) {
        return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at);
      } else {
        const auto nm = al_str(expr);
        const AlMap ns = al_put(seen, expr, true); // !unique
        if (al_truthy(xa_sb_has_p(nm, funs)) && (!(al_has(vis, nm)))) {
          return xa_air_shake_scan_u(rem, al_cons(nm, work), funs, al_put(vis, nm, true), ns, stop_at);
        } else {
          return xa_air_shake_scan_u(rem, work, funs, vis, ns, stop_at);
        }
      }
    } else if (!al_is_pair(expr)) {
      return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (!al_is_sym(hd)) {
        return xa_air_shake_scan_u(xa_air_shake_push_all(expr, rem), work, funs, vis, seen, stop_at);
      } else if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
        return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at);
      } else if (al_eq(hd, al_sym("__xa_ffi_cb")) && al_is_pair(args) && al_is_str(al_head(args))) {
        const auto nm = al_head(args);
        if (al_truthy(xa_sb_has_p(nm, funs)) && (!(al_has(vis, nm)))) {
          return xa_air_shake_scan_u(rem, al_cons(nm, work), funs, al_put(vis, nm, true), seen, stop_at);
        } else {
          return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at);
        }
      } else if (al_eq(hd, al_sym("__xa_uniq"))) {
        return xa_air_shake_scan_u(
          al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_nth(int64_t{1}, args), rem); }, [&]() { return rem; }),
          work,
          funs,
          vis,
          seen,
          stop_at
        );
      } else if (al_eq(hd, al_sym("case"))) {
        return xa_air_shake_scan_u(
          al_cons(al_head(args), xa_air_shake_push_case(al_tail(args), rem)),
          work,
          funs,
          vis,
          seen,
          stop_at
        );
      } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*"))) {
        return xa_air_shake_scan_u(
          xa_air_shake_push_all(al_tail(args), xa_air_shake_push_let_rhss(al_head(args), rem)),
          work,
          funs,
          vis,
          seen,
          stop_at
        );
      } else if (al_eq(hd, al_sym("mv-let"))) {
        return xa_air_shake_scan_u(
          xa_air_shake_push_all(al_tail(args), rem),
          work,
          funs,
          vis,
          seen,
          stop_at
        );
      } else if (al_eq(hd, al_sym("lambda"))) {
        return xa_air_shake_scan_u(
          xa_air_shake_push_all(al_nth(int64_t{4}, xa_parse_lambda_hdr(args)), rem),
          work,
          funs,
          vis,
          seen,
          stop_at
        );
      } else if (al_eq(hd, al_sym("cond"))) {
        return xa_air_shake_scan_u(xa_air_shake_push_cond(args, rem), work, funs, vis, seen, stop_at);
      } else {
        const auto s1 = xa_air_shake_push_all(args, rem);
        if (al_is_null(hd) || al_has(seen, hd)) {
          return xa_air_shake_scan_u(s1, work, funs, vis, seen, stop_at);
        } else {
          const auto nm = al_str(hd);
          const AlMap ns = al_put(seen, hd, true); // !unique
          if (al_truthy(xa_sb_has_p(nm, funs)) && (!(al_has(vis, nm)))) {
            return xa_air_shake_scan_u(s1, al_cons(nm, work), funs, al_put(vis, nm, true), ns, stop_at);
          } else {
            return xa_air_shake_scan_u(s1, work, funs, vis, ns, stop_at);
          }
        }
      }
    }
  }
}

/// Seed `names1` then `names2` present in `funs` into `(vis !map)` and `work`, then start scanning `tops`.
// local
// !unique: vis: !map
[[nodiscard]] AlVal xa_air_shake_seed2_u(auto names1, auto names2, auto tops, auto funs, AlMap vis, auto work, int64_t stop_at) {
  if (al_is_pair(names1)) {
    const auto nm = al_head(names1);
    if (al_truthy(xa_sb_has_p(nm, funs)) && (!(al_has(vis, nm)))) {
      return xa_air_shake_seed2_u(
        al_tail(names1),
        names2,
        tops,
        funs,
        al_put(vis, nm, true),
        al_cons(nm, work),
        stop_at
      );
    } else {
      return xa_air_shake_seed2_u(al_tail(names1), names2, tops, funs, vis, work, stop_at);
    }
  } else if (al_is_pair(names2)) {
    const auto nm = al_head(names2);
    if (al_truthy(xa_sb_has_p(nm, funs)) && (!(al_has(vis, nm)))) {
      return xa_air_shake_seed2_u(
        nullptr,
        al_tail(names2),
        tops,
        funs,
        al_put(vis, nm, true),
        al_cons(nm, work),
        stop_at
      );
    } else {
      return xa_air_shake_seed2_u(nullptr, al_tail(names2), tops, funs, vis, work, stop_at);
    }
  } else {
    return xa_air_shake_scan_u(tops, work, funs, vis, {}, stop_at);
  }
}

/// BFS reachability closure over `funs` with early stop when all `stop-at` functions are visited (`stop-at > 0`).
// local
// !unique: vis: !map, seen: !map
[[nodiscard]] AlVal xa_air_shake_bfs_u(auto work, auto funs, AlMap vis, AlMap seen, int64_t stop_at) {
  if ((stop_at > int64_t{0}) && (al_len(vis) == stop_at)) {
    return nullptr;
  } else if (al_is_null(work)) {
    return vis;
  } else {
    const auto frec = xa_sb_get_val(al_head(work), funs);
    if (al_is_null(frec)) {
      return xa_air_shake_bfs_u(al_tail(work), funs, vis, seen, stop_at);
    } else {
      return xa_air_shake_scan_u(al_nth(int64_t{3}, frec), al_tail(work), funs, vis, seen, stop_at);
    }
  }
}

/// Finish AIR tree-shaking from root lists `roots` and `std-roots` using the symbol-cached `!map` BFS scanner.
// local
[[nodiscard]] AlVal xa_air_shake_finish_u(auto mod, auto roots, auto std_roots) {
  const auto funs = xa_cmod_xcmfuns(mod);
  if (al_is_null(funs)) {
    return mod;
  } else {
    const auto names = xa_cmod_xcmfunord(mod);
    const auto vis = xa_air_shake_seed2_u(
      std_roots,
      roots,
      xa_cmod_xcmtops(mod),
      funs,
      {},
      nullptr,
      al_len(funs)
    );
    if (al_is_null(vis)) {
      return mod;
    } else {
      const auto kept = xa_shake_filter_ord(names, vis, nullptr);
      const auto v = al_tail(al_tail(al_tail(mod)));
      return xa_cmod_with_v(mod, al_put(v, int64_t{1}, kept));
    }
  }
}

