// [Alien pure view (cpp) | 63 fns, 0 structs | 0 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xae_t15r_reg_fields(auto fields, std::string nstr, auto tps, auto smap);
[[nodiscard]] AlVal xae_t15r_proj_res(std::string h, auto cty, auto smap, auto dflt_nil);
[[nodiscard]] AlVal xae_t15r_zip_map(auto ks, auto vs, auto acc);
[[nodiscard]] AlVal xae_t15r_getor_agree(std::string h, auto rt, auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15r_walk_others(auto args, auto skip, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15r_static_proj(std::string h, auto st, auto dflt_nil);
[[nodiscard]] bool xae_t15r_chk_rec_loop(auto tys, auto ivs, auto smap);
[[nodiscard]] AlVal xae_t15r_add_keys(auto ks, auto m);
[[nodiscard]] AlVal xae_t15r_rigid_tail(auto e, auto renv, auto tpset, auto ctx, int64_t d, auto eb);
[[nodiscard]] AlVal xae_t15r_rigid_cls(auto cls, auto renv, auto tpset, auto ctx, int64_t d, auto eb);
[[nodiscard]] bool xae_t15r_uncond_test_p(auto c, auto eb);
[[nodiscard]] bool xae_t15r_binds_else_p(auto bnds);
[[nodiscard]] bool xae_t15r_else_binder_p(auto b);
[[nodiscard]] AlVal xae_t15r_tv_of(auto rt, auto tpset);
[[nodiscard]] AlVal xae_t15r_last(auto xs);
[[nodiscard]] AlVal xae_t15r_vecn_len(auto x, std::string h);
[[nodiscard]] bool xae_t15r_len_arg_p(auto x);
[[nodiscard]] bool xae_t15r_reserved_type_name_p(std::string s);
[[nodiscard]] AlVal xae_t15r_undeclared(auto whole, auto x);
[[nodiscard]] bool xae_t15r_chk_binding_list(auto xs, auto whole, auto smap);
[[nodiscard]] bool xae_t15r_chk_binding_dyn(auto spec, auto whole, auto smap);
[[nodiscard]] bool xae_t15r_chk_binding_dyn_args(auto xs, auto whole, auto smap);
[[nodiscard]] bool xae_t15r_chk_binding_rec(auto xs, auto whole, auto smap);
[[nodiscard]] bool xae_t15r_bind_head_ok_p(std::string h, auto smap);
[[nodiscard]] bool xae_t15r_chk_mp_params(auto ps, auto sigs, std::string mlow, std::string tname, std::string disp, auto ttps, auto submap, auto btp, auto smap);
[[nodiscard]] bool xae_t15r_chk_mp_one(auto actual, auto expected, std::string pre, std::string verb, std::string tname, std::string disp, auto ttps, auto submap, auto btp, auto smap, bool is_ret);
[[nodiscard]] AlVal xae_t15r_strip_refine(auto ty, auto smap, auto tpset);

/// Lowercase type parameter names of a struct header `(Name a !e ...)`, or nil for a plain `Name` header.
// local
[[nodiscard]] AlVal xae_t15r_hdr_tps(auto hdr, auto acc) {
  if (!al_is_pair(hdr)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    return xae_t15r_hdr_tps(al_tail(hdr), al_cons(al_string_downcase(al_str(al_head(hdr))), acc));
  } else {
    return xae_t15r_hdr_tps(al_tail(hdr), acc);
  }
}

/// Builds a lowercase name set from a list of strings.
// local
[[nodiscard]] AlVal xae_t15r_str_set(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xae_t15r_str_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// Registers `__t15_acc:<struct>-<field>` -> `#(struct tparams field-type)` in `smap` for every typed field of a raw
/// `(struct ...)` / `(defstruct ...)` form, so the static record audit can type accessor results.
[[nodiscard]] AlVal xae_t15r_reg_struct(auto f, auto smap) {
  const auto hdr = al_head(al_tail(f));
  const auto nsym = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
  if (!(al_is_sym(nsym) && (!al_is_null(nsym)))) {
    return smap;
  } else {
    const auto nstr = al_string_downcase(al_str(nsym));
    const auto tps = al_if(al_is_pair(hdr), [&]() { return xae_t15r_hdr_tps(al_tail(hdr), nullptr); }, [&]() { return nullptr; });
    const auto tpset = xae_t15r_str_set(tps, AlMap{});
    const auto fields = xae_defstruct_raw_fields(al_tail(al_tail(f)), tpset, smap);
    return xae_t15r_reg_fields(fields, nstr, tps, smap);
  }
}

/// Walks raw struct field specs, recording each `(field T)` accessor's declared type.
// local
[[nodiscard]] AlVal xae_t15r_reg_fields(auto fields, std::string nstr, auto tps, auto smap) {
  if (!al_is_pair(fields)) {
    return smap;
  } else {
    const auto fs = al_head(fields);
    return xae_t15r_reg_fields(
      al_tail(fields),
      nstr,
      tps,
      [&]() -> AlVal {
        if (al_is_pair(fs) &&
          al_is_sym(al_head(fs)) &&
          (!al_is_null(al_head(fs))) &&
          al_is_pair(al_tail(fs))) {
          return al_put(smap, al_sym(al_cat("__t15_acc:", nstr, "-", al_string_downcase(al_str(al_head(fs))))), std::vector<AlVal>{nstr, tps, al_head(al_tail(fs))});
        } else {
          return smap;
        }
      }()
    );
  }
}

/// True for builtin heads whose result type is a projection of a typed container argument.
[[nodiscard]] bool xae_t15r_proj_head_p(std::string h) {
  return (al_equal(h, "car") ||
    al_equal(h, "cdr") ||
    al_equal(h, "cadr") ||
    al_equal(h, "cddr") ||
    al_equal(h, "nth") ||
    al_equal(h, "at") ||
    al_equal(h, "elt") ||
    al_equal(h, "vec-ref") ||
    al_equal(h, "pvec-ref") ||
    al_equal(h, "reverse") ||
    al_equal(h, "list-head-or") ||
    al_equal(h, "vec-get-or") ||
    al_equal(h, "pvec-get-or"));
}

/// Expands a named type alias and strips any refinement wrapper from `ty`.
// local
[[nodiscard]] AlVal xae_t15r_unalias(auto ty, auto smap) {
  const auto et = [&]() -> AlVal {
    if (al_is_sym(ty) &&
      (!al_is_null(ty)) &&
      (!(al_is_null(al_get(smap, al_sym(al_cat("__typ_decl:", al_string_downcase(al_str(ty))))))))) {
      return xae_expand_type(ty, smap, AlMap{}, AlMap{}, AlMap{});
    } else {
      return ty;
    }
  }();
  if (al_is_pair(et) && al_truthy(xae_t12_refine_p(et, smap, AlMap{}))) {
    return xae_t15r_unalias(al_head(et), smap);
  } else {
    return et;
  }
}

/// Normalizes a raw container type to `(kind . elem)` (`kind` one of "list", "vec", "pvec"), expanding a named alias
/// and stripping a refinement wrapper; returns nil for anything else (unknown, optional, map, or scalar types).
// local
[[nodiscard]] AlVal xae_t15r_cont_of(auto ty, auto smap) {
  const auto et = xae_t15r_unalias(ty, smap);
  if (!(al_is_pair(et) &&
    al_is_sym(al_head(et)) &&
    (!al_is_null(al_head(et))) &&
    al_is_pair(al_tail(et)))) {
    return nullptr;
  } else {
    const auto hs = xae_unbang_type_str(al_head(et));
    if (al_equal(hs, "list") || al_equal(hs, "vec") || al_equal(hs, "pvec")) {
      return al_cons(hs, al_head(al_tail(et)));
    } else {
      return nullptr;
    }
  }
}

/// Projection of a `(pair A B)` type for `car`/`cdr`/`cadr`/`cddr`, or nil when `cty` is not a pair.
// local
[[nodiscard]] AlVal xae_t15r_pair_proj(std::string h, auto cty, auto smap) {
  const auto et = xae_t15r_unalias(cty, smap);
  if (al_is_pair(et) &&
    al_truthy(xae_proper_list_p(et)) &&
    al_is_sym(al_head(et)) &&
    (!al_is_null(al_head(et))) &&
    al_equal(xae_unbang_type_str(al_head(et)), "pair") &&
    (xae_proper_list_len_loop(al_tail(et), int64_t{0}) == int64_t{2})) {
    if (al_equal(h, "car")) {
      return al_head(al_tail(et));
    } else if (al_equal(h, "cdr")) {
      return al_nth(int64_t{2}, et);
    } else if (al_equal(h, "cadr")) {
      return xae_t15r_proj_res("car", al_nth(int64_t{2}, et), smap, nullptr);
    } else if (al_equal(h, "cddr")) {
      return xae_t15r_proj_res("cdr", al_nth(int64_t{2}, et), smap, nullptr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Element type of a `(tuple T0 T1 ...)` at literal integer index `idx` (negative indices count from end), or nil.
// local
[[nodiscard]] AlVal xae_t15r_tuple_proj(std::string h, auto cty, auto idx, auto smap) {
  if (!((al_equal(h, "vec-ref") || al_equal(h, "at") || al_equal(h, "elt")) &&
    al_is_int(idx) &&
    (!al_is_f64(idx)))) {
    return nullptr;
  } else {
    const auto et = xae_t15r_unalias(cty, smap);
    if (al_is_pair(et) &&
      al_truthy(xae_proper_list_p(et)) &&
      al_is_sym(al_head(et)) &&
      (!al_is_null(al_head(et))) &&
      al_equal(xae_unbang_type_str(al_head(et)), "tuple")) {
      const auto ts = al_tail(et);
      const auto n = xae_proper_list_len_loop(ts, int64_t{0});
      const auto i = al_if((idx < int64_t{0}), [&]() { return al_fx_add(idx, n); }, [&]() { return idx; });
      if ((i >= int64_t{0}) && (i < n)) {
        return al_nth(i, ts);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Keyword string `":k"` of a literal quoted keyword expression `':k`, or nil.
// local
[[nodiscard]] AlVal xae_t15r_lit_kw(auto arg) {
  if (al_is_pair(arg) &&
    al_is_sym(al_head(arg)) &&
    (!al_is_null(al_head(arg))) &&
    al_equal(al_string_downcase(al_str(al_head(arg))), "quote") &&
    al_is_pair(al_tail(arg)) &&
    al_is_sym(al_head(al_tail(arg))) &&
    (!al_is_null(al_head(al_tail(arg))))) {
    const auto s = al_string_downcase(al_str(al_head(al_tail(arg))));
    if ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{58})) {
      return s;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Finds field descriptor `#(key opt-p ty)` matching keyword `k` in parsed record fields, or nil.
// local
[[nodiscard]] AlVal xae_t15r_rec_find(auto flds, std::string k) {
  if (!al_is_pair(flds)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(flds)), k)) {
    return al_head(flds);
  } else {
    return xae_t15r_rec_find(al_tail(flds), k);
  }
}

/// Wraps `ty` in `(? ty)` unless it is already an option type.
// local
[[nodiscard]] AlVal xae_t15r_wrap_opt(auto ty, auto smap) {
  if (!(al_is_null(xae_t15_unwrap_opt_ty(ty, smap, int64_t{0})))) {
    return ty;
  } else {
    return al_list(al_sym("?"), ty);
  }
}

/// Raw surface type for `(get|map-get|get-or|map-get-or m k [d])` on a `(record ...)` or typed `(map K V)`.
[[nodiscard]] AlVal xae_t15r_map_rec_read(std::string h, auto args, auto env, auto ctx) {
  const auto is_or = (al_equal(h, "get-or") || al_equal(h, "map-get-or"));
  const auto n = xae_proper_list_len_loop(args, int64_t{0});
  if (!(n == (al_truthy(is_or) ? int64_t{3} : int64_t{2}))) {
    return nullptr;
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto cty = xae_t15r_unalias(xae_t15_infer_raw_ty(al_head(args), env, ctx), smap);
    if (al_truthy(xae_t15_record_form_p(cty))) {
      const auto kw = xae_t15r_lit_kw(al_head(al_tail(args)));
      const auto fld = al_if(al_is_null(kw), [&]() { return nullptr; }, [&]() { return xae_t15r_rec_find(al_at_c<1>(xae_t15_parse_record(cty)), kw); });
      if (al_is_null(fld)) {
        return nullptr;
      } else {
        const auto ft = al_at_c<2>(fld);
        const auto opt_p = al_at_c<1>(fld);
        if (!al_truthy(opt_p)) {
          return ft;
        } else if ((!al_truthy(is_or)) || al_is_null(al_nth(int64_t{2}, args))) {
          return xae_t15r_wrap_opt(ft, smap);
        } else {
          const auto dt = xae_t15_infer_raw_ty(al_nth(int64_t{2}, args), env, ctx);
          if (al_is_null(dt) || al_equal(xae_t15_ty_norm_str(dt), xae_t15_ty_norm_str(ft))) {
            return ft;
          } else {
            return nullptr;
          }
        }
      }
    } else if (al_is_pair(cty) &&
      al_truthy(xae_proper_list_p(cty)) &&
      al_is_sym(al_head(cty)) &&
      (!al_is_null(al_head(cty))) &&
      al_equal(xae_unbang_type_str(al_head(cty)), "map") &&
      (xae_proper_list_len_loop(al_tail(cty), int64_t{0}) == int64_t{2})) {
      const auto vt = al_nth(int64_t{2}, cty);
      if ((!al_truthy(is_or)) || al_is_null(al_nth(int64_t{2}, args))) {
        return xae_t15r_wrap_opt(vt, smap);
      } else {
        const auto dt = xae_t15_infer_raw_ty(al_nth(int64_t{2}, args), env, ctx);
        if (al_is_null(dt) || al_equal(xae_t15_ty_norm_str(dt), xae_t15_ty_norm_str(vt))) {
          return vt;
        } else {
          return nullptr;
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Container kind each projection head accepts: "seq" (list or vec) or exactly one of "list", "vec", "pvec".
// local
[[nodiscard]] std::string xae_t15r_proj_kind(std::string h) {
  if (al_equal(h, "car") ||
    al_equal(h, "cadr") ||
    al_equal(h, "nth") ||
    al_equal(h, "cdr") ||
    al_equal(h, "cddr") ||
    al_equal(h, "reverse") ||
    al_equal(h, "list-head-or")) {
    return "list";
  } else if (al_equal(h, "elt") || al_equal(h, "at")) {
    return "seq";
  } else if (al_equal(h, "vec-ref") || al_equal(h, "vec-get-or")) {
    return "vec";
  } else {
    return "pvec";
  }
}

/// True when projection `h` accepts a container of kind `k`.
// local
[[nodiscard]] bool xae_t15r_kind_ok_p(std::string h, std::string k) {
  const auto pk = xae_t15r_proj_kind(h);
  return (al_equal(pk, k) || (al_equal(pk, "seq") && (!(al_equal(k, "pvec")))));
}

/// True for heads returning the container type itself rather than an element.
// local
[[nodiscard]] bool xae_t15r_keep_cont_p(std::string h) {
  return (al_equal(h, "cdr") || al_equal(h, "cddr") || al_equal(h, "reverse"));
}

/// True for `*-get-or` heads whose literal `nil` default makes the result optional.
// local
[[nodiscard]] bool xae_t15r_getor_p(std::string h) {
  return (al_equal(h, "list-head-or") || al_equal(h, "vec-get-or") || al_equal(h, "pvec-get-or"));
}

/// Result raw type of a container projection `h` given the container's raw type `cty`: the element type for element
/// projections (`(? T)` for a `*-get-or` whose default `dflt-nil` is a literal nil), the list type itself for
/// `cdr`/`cddr`/`reverse`, or pair component projections; nil when the container type is unknown or of the wrong kind.
// local
[[nodiscard]] AlVal xae_t15r_proj_res(std::string h, auto cty, auto smap, auto dflt_nil) {
  const auto c = xae_t15r_cont_of(cty, smap);
  if (al_is_null(c)) {
    return xae_t15r_pair_proj(h, cty, smap);
  } else if (!(xae_t15r_kind_ok_p(h, al_head(c)))) {
    return nullptr;
  } else if (xae_t15r_keep_cont_p(h)) {
    return al_list(al_sym("list"), al_tail(c));
  } else if (al_truthy(dflt_nil) && xae_t15r_getor_p(h)) {
    return al_list(al_sym("?"), al_tail(c));
  } else {
    return al_tail(c);
  }
}

/// Container argument of projection `h` (`nth` takes the index first), or nil when the arity does not fit.
// local
[[nodiscard]] AlVal xae_t15r_proj_arg(auto h, auto args) {
  const auto n = xae_proper_list_len_loop(args, int64_t{0});
  if ((n == int64_t{1}) &&
    (al_equal(h, "car") ||
      al_equal(h, "cdr") ||
      al_equal(h, "cadr") ||
      al_equal(h, "cddr") ||
      al_equal(h, "reverse"))) {
    return al_head(args);
  } else if ((n == int64_t{2}) && al_equal(h, "nth")) {
    return al_head(al_tail(args));
  } else if ((n == int64_t{2}) &&
    (al_equal(h, "at") ||
      al_equal(h, "elt") ||
      al_equal(h, "vec-ref") ||
      al_equal(h, "pvec-ref") ||
      al_equal(h, "list-head-or"))) {
    return al_head(args);
  } else if ((n == int64_t{3}) && (al_equal(h, "vec-get-or") || al_equal(h, "pvec-get-or"))) {
    return al_head(args);
  } else {
    return nullptr;
  }
}

/// True when the `*-get-or` default (the last argument) is a literal nil.
// local
[[nodiscard]] bool xae_t15r_dflt_nil_p(auto args) {
  if (!al_is_pair(args)) {
    return false;
  } else if (al_is_null(al_tail(args))) {
    return al_is_null(al_head(args));
  } else {
    return xae_t15r_dflt_nil_p(al_tail(args));
  }
}

/// Instantiates an accessor's declared field type for a generic struct from the argument's raw type `(S T ...)`;
/// a monomorphic struct returns the field type unchanged and an uninstantiable generic one returns nil.
// local
[[nodiscard]] AlVal xae_t15r_acc_inst(auto ent, auto aty, auto ctx) {
  const auto tps = al_at_c<1>(ent);
  if (al_is_null(tps)) {
    return al_at_c<2>(ent);
  } else if (al_is_pair(aty) &&
    al_is_sym(al_head(aty)) &&
    (!al_is_null(al_head(aty))) &&
    al_equal(al_string_downcase(al_str(al_head(aty))), al_at_c<0>(ent)) &&
    (xae_proper_list_len_loop(al_tail(aty), int64_t{0}) == xae_proper_list_len_loop(tps, int64_t{0}))) {
    return xae_t15_subst_and_proj(
      al_at_c<2>(ent),
      xae_t15r_zip_map(tps, al_tail(aty), AlMap{}),
      ctx,
      int64_t{0}
    );
  } else {
    return nullptr;
  }
}

/// Zips parallel name and type lists into a substitution map.
// local
[[nodiscard]] AlVal xae_t15r_zip_map(auto ks, auto vs, auto acc) {
  if ((!al_is_pair(ks)) || (!al_is_pair(vs))) {
    return acc;
  } else {
    return xae_t15r_zip_map(al_tail(ks), al_tail(vs), al_put(acc, al_head(ks), al_head(vs)));
  }
}

/// True when raw inference has a projection rule for call head `h`: a container projection builtin or a registered
/// struct accessor (callers have already ruled out local bindings and user definitions of `h`).
[[nodiscard]] bool xae_t15r_raw_hook_p(std::string h, auto smap) {
  return (xae_t15r_proj_head_p(h) || (!(al_is_null(al_get(smap, al_sym(al_cat("__t15_acc:", h)))))));
}

/// Raw surface type of a container projection or struct accessor call, or nil when the argument type is unknown.
[[nodiscard]] AlVal xae_t15r_raw_hook(std::string h, auto args, auto env, auto ctx) {
  const auto smap = al_at_c<0>(ctx);
  if (xae_t15r_proj_head_p(h)) {
    const auto ca = xae_t15r_proj_arg(h, args);
    if (al_is_null(ca)) {
      return nullptr;
    } else {
      const auto cty = xae_t15_infer_raw_ty(ca, env, ctx);
      const auto tt = al_if(al_is_pair(al_tail(args)), [&]() { return xae_t15r_tuple_proj(h, cty, al_head(al_tail(args)), smap); }, [&]() { return nullptr; });
      if (!al_is_null(tt)) {
        return tt;
      } else {
        return xae_t15r_getor_agree(
          h,
          xae_t15r_proj_res(h, cty, smap, xae_t15r_dflt_nil_p(args)),
          args,
          env,
          ctx
        );
      }
    }
  } else if (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{1}) {
    return xae_t15r_acc_inst(
      al_get(smap, al_sym(al_cat("__t15_acc:", h))),
      xae_t15_infer_raw_ty(al_head(args), env, ctx),
      ctx
    );
  } else {
    return nullptr;
  }
}

/// Keeps a `*-get-or` result type only when its non-nil default agrees with it (or has no inferred type); a default
/// of another type is the compiler's type error, so the result stays unknown rather than steering resolution.
// local
[[nodiscard]] AlVal xae_t15r_getor_agree(std::string h, auto rt, auto args, auto env, auto ctx) {
  if (al_is_null(rt) || (!xae_t15r_getor_p(h)) || xae_t15r_dflt_nil_p(args)) {
    return rt;
  } else {
    const auto dt = xae_t15_infer_raw_ty(xae_t15r_last(args), env, ctx);
    if (al_is_null(dt) || al_equal(xae_t15_ty_norm_str(dt), xae_t15_ty_norm_str(rt))) {
      return rt;
    } else {
      return nullptr;
    }
  }
}

/// True when the static audit types call head `h` by projection: it names the builtin or accessor itself.
[[nodiscard]] bool xae_t15r_static_hook_p(std::string h, auto env, auto ctx) {
  return ((!(al_has(env, h))) &&
    (!(al_has(al_at_c<4>(ctx), h))) &&
    xae_t15r_raw_hook_p(h, al_at_c<0>(ctx)));
}

/// Static audit type of a projection call: the element (or list) of a typed container argument's static type, or the
/// static form of an accessor's declared field type; arguments are audited first and unknown results stay `'any`.
[[nodiscard]] AlVal xae_t15r_static_hook(std::string h, auto args, auto env, auto ctx) {
  const auto ca = al_if(xae_t15r_proj_head_p(h), [&]() { return xae_t15r_proj_arg(h, args); }, [&]() { return nullptr; });
  if (xae_t15r_proj_head_p(h) && (!al_is_null(ca))) {
    (void)(xae_t15r_walk_others(args, ca, env, ctx));
    return xae_t15r_static_proj(
      h,
      xae_t15_rec_expr_ty(ca, env, nullptr, ctx),
      xae_t15r_dflt_nil_p(args)
    );
  } else {
    (void)(xae_t15r_walk_others(args, nullptr, env, ctx));
    const auto rt = xae_t15_infer_raw_ty(
      al_cons(al_sym(h), args),
      al_map_get_or(env, al_sym("__raw_env"), AlMap{}),
      ctx
    );
    if (al_is_null(rt)) {
      return al_sym("any");
    } else {
      return xae_t15_static_ty(rt, al_at_c<0>(ctx), AlMap{});
    }
  }
}

/// Audits every argument except the container argument `skip` (already audited by the caller).
// local
[[nodiscard]] AlVal xae_t15r_walk_others(auto args, auto skip, auto env, auto ctx) {
  if (!al_is_pair(args)) {
    return true;
  } else if ((!al_is_null(skip)) && al_eq(al_head(args), skip)) {
    return xae_t15r_walk_others(al_tail(args), nullptr, env, ctx);
  } else {
    (void)(xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx));
    return xae_t15r_walk_others(al_tail(args), skip, env, ctx);
  }
}

/// Static projection of a container descriptor `#(cont kind elem)` mirroring `xae-t15r-proj-res`.
// local
[[nodiscard]] AlVal xae_t15r_static_proj(std::string h, auto st, auto dflt_nil) {
  if (!(al_is_vec(st) && (al_len(st) >= int64_t{3}) && al_eq(al_at_c<0>(st), al_sym("cont")))) {
    return al_sym("any");
  } else if (!(xae_t15r_kind_ok_p(h, al_at_c<1>(st)))) {
    return al_sym("any");
  } else if (xae_t15r_keep_cont_p(h)) {
    if (al_equal(al_at_c<1>(st), "list")) {
      return st;
    } else {
      return al_sym("any");
    }
  } else if (al_truthy(dflt_nil) && xae_t15r_getor_p(h)) {
    return std::vector<AlVal>{al_sym("opt"), al_at_c<2>(st)};
  } else {
    return al_at_c<2>(st);
  }
}

/// Lowercase names of a parameterized impl's variables from `(a (b Trait ...) ...)`, as a set; malformed entries are
/// skipped here and reported by the impl's own validation.
// local
[[nodiscard]] AlVal xae_t15r_ivars(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xae_t15r_ivars(al_tail(xs), al_put(acc, al_string_downcase(al_str(al_head(xs))), true));
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs))))) {
    return xae_t15r_ivars(
      al_tail(xs),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(xs)))), true)
    );
  } else {
    return xae_t15r_ivars(al_tail(xs), acc);
  }
}

/// Expands type aliases at the head of `ty` without validating it (unknown names stay as written), letting the impl
/// variables in `ivs` shadow aliases of the same name; depth-bounded so a cyclic alias cannot loop.
// local
[[nodiscard]] AlVal xae_t15r_alias_head(auto ty, auto ivs, auto smap, int64_t d) {
  const auto hd = [&]() -> AlVal {
    if (al_is_sym(ty) && (!al_is_null(ty))) {
      return ty;
    } else if (al_is_pair(ty) &&
      al_truthy(xae_proper_list_p(ty)) &&
      al_is_sym(al_head(ty)) &&
      (!al_is_null(al_head(ty)))) {
      return al_head(ty);
    } else {
      return nullptr;
    }
  }();
  const auto low = al_if(al_is_null(hd), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(hd)); });
  const auto al = al_if((al_is_null(hd) || al_has(ivs, low) || (d > int64_t{32})), [&]() { return nullptr; }, [&]() { return al_get(smap, al_sym(al_cat("__typ_alias:", low))); });
  const auto args = al_if(al_is_pair(ty), [&]() { return al_tail(ty); }, [&]() { return nullptr; });
  if (al_is_null(al)) {
    return ty;
  } else if (!(xae_proper_list_len_loop(al_at_c<0>(al), int64_t{0}) == xae_proper_list_len_loop(args, int64_t{0}))) {
    return ty;
  } else {
    return xae_t15r_alias_head(
      xae_t15_subst_many(al_at_c<1>(al), xae_t15r_zip_map(al_at_c<0>(al), args, AlMap{})),
      ivs,
      smap,
      al_fx_add(d, int64_t{1})
    );
  }
}

/// Rejects an impl whose target position is a structural record type, written directly or through an alias, with the
/// native compiler's exact diagnostic (`xa-trmp-chk-rec-targets`) before any other impl validation; returns `args`.
[[nodiscard]] AlVal xae_t15r_chk_rec_targets(auto args, auto smap) {
  const auto isp = al_and(
    xae_t15_impl_par_form_p(args),
    [&]() -> AlVal {
      return (!(al_truthy(xae_impl_plain_hdr_p(al_head(args), smap))));
    }
  );
  const auto hdr = [&]() -> AlVal {
    if (al_truthy(isp)) {
      return al_head(al_tail(args));
    } else if (al_is_pair(args)) {
      return al_head(args);
    } else {
      return nullptr;
    }
  }();
  const auto ivs = al_if(al_truthy(isp), [&]() { return xae_t15r_ivars(al_head(args), AlMap{}); }, [&]() { return AlMap{}; });
  if (al_is_pair(hdr) && al_truthy(xae_proper_list_p(hdr))) {
    (void)(xae_t15r_chk_rec_loop(al_tail(hdr), ivs, smap));
    return args;
  } else {
    return args;
  }
}

/// Walks the target positions for `xae-t15r-chk-rec-targets`.
// local
[[nodiscard]] bool xae_t15r_chk_rec_loop(auto tys, auto ivs, auto smap) {
  if (!al_is_pair(tys)) {
    return true;
  } else if (al_truthy(xae_t15_record_form_p(xae_t15r_alias_head(al_head(tys), ivs, smap, int64_t{0})))) {
    return al_truthy(xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct"));
  } else {
    return xae_t15r_chk_rec_loop(al_tail(tys), ivs, smap);
  }
}

/// Returns the audit context extended with slot 5, the variable set of the parameterized impl whose `(a (b Trait) ...)`
/// list is `tpdecls`, so its method signatures read those variables as type variables, shadowing same-named aliases.
[[nodiscard]] AlVal xae_t15r_ctx_ivs(auto ctx, auto tpdecls) {
  if (al_is_null(tpdecls)) {
    return ctx;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(ctx),
      al_at_c<1>(ctx),
      al_at_c<2>(ctx),
      al_at_c<3>(ctx),
      al_at_c<4>(ctx),
      xae_t15r_ivars(tpdecls, AlMap{}),
    };
  }
}

/// A method's own type-parameter set merged with the enclosing impl's variables (audit context slot 5).
[[nodiscard]] AlVal xae_t15r_def_tpset(auto tpset, auto ctx) {
  const auto ivs = al_vec_get_or(ctx, int64_t{5}, AlMap{});
  return xae_t15r_add_keys(al_map_keys(ivs), tpset);
}

/// Adds every key of `ks` to set `m`.
// local
[[nodiscard]] AlVal xae_t15r_add_keys(auto ks, auto m) {
  if (!al_is_pair(ks)) {
    return m;
  } else {
    return xae_t15r_add_keys(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Rejects a definition whose declared scalar return type `want` receives a value whose type is one of its own rigid
/// type variables (as the compiler's generic body check does): some tail of the body infers to a variable of `tpset`.
[[nodiscard]] bool xae_t15r_chk_rigid_ret(auto want, auto body, auto env, auto tpset, auto ctx) {
  if (!(al_is_str(want) && al_is_pair(body))) {
    return true;
  } else {
    const auto tv = xae_t15r_rigid_tail(
      al_cons(al_sym("progn"), body),
      al_map_get_or(env, al_sym("__raw_env"), AlMap{}),
      tpset,
      ctx,
      int64_t{0},
      al_has(env, "else")
    );
    if (al_is_null(tv)) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Type error: return expected ", want, ", got ", tv)));
    }
  }
}

/// Lowercase name of the first rigid type variable of `tpset` that a tail position of `e` (through `progn`, `let`,
/// `let*`, both `if` branches and every `cond` clause) has as its raw inferred type, or nil. `eb` is true while a
/// local binding named `else` is in scope, which makes an `(else ...)` clause an ordinary test.
// local
[[nodiscard]] AlVal xae_t15r_rigid_tail(auto e, auto renv, auto tpset, auto ctx, int64_t d, auto eb) {
  const auto h = [&]() -> AlVal {
    if (al_is_pair(e) &&
      al_truthy(xae_proper_list_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e)))) {
      return al_string_downcase(al_str(al_head(e)));
    } else {
      return "";
    }
  }();
  if (d > int64_t{64}) {
    return nullptr;
  } else if (al_equal(h, "progn") && al_is_pair(al_tail(e))) {
    return xae_t15r_rigid_tail(
      xae_t15r_last(al_tail(e)),
      renv,
      tpset,
      ctx,
      al_fx_add(d, int64_t{1}),
      eb
    );
  } else if ((al_equal(h, "let") || al_equal(h, "let*")) &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_tail(al_tail(e)))) {
    return xae_t15r_rigid_tail(
      xae_t15r_last(al_tail(al_tail(e))),
      xae_t15_infer_let_env(al_head(al_tail(e)), renv, renv, al_equal(h, "let*"), ctx),
      tpset,
      ctx,
      al_fx_add(d, int64_t{1}),
      al_or(eb, [&]() -> AlVal { return xae_t15r_binds_else_p(al_head(al_tail(e))); })
    );
  } else if (al_equal(h, "if") && (xae_proper_list_len_loop(al_tail(e), int64_t{0}) == int64_t{3})) {
    const auto a = xae_t15r_rigid_tail(
      al_nth(int64_t{2}, e),
      renv,
      tpset,
      ctx,
      al_fx_add(d, int64_t{1}),
      eb
    );
    if (al_is_null(a)) {
      return xae_t15r_rigid_tail(
        al_nth(int64_t{3}, e),
        renv,
        tpset,
        ctx,
        al_fx_add(d, int64_t{1}),
        eb
      );
    } else {
      return a;
    }
  } else if (al_equal(h, "cond")) {
    return xae_t15r_rigid_cls(al_tail(e), renv, tpset, ctx, al_fx_add(d, int64_t{1}), eb);
  } else if (!(al_equal(h, ""))) {
    return xae_t15r_tv_of(xae_t15_infer_raw_ty(e, renv, ctx), tpset);
  } else if (al_is_sym(e)) {
    return xae_t15r_tv_of(xae_t15_infer_raw_ty(e, renv, ctx), tpset);
  } else {
    return nullptr;
  }
}

/// Checks the tail expression of each `cond` clause for `xae-t15r-rigid-tail`, stopping after an unconditional
/// `(t ...)` / `(else ...)` clause: the clauses after it are dead and the compiler does not type them. An `else`
/// test is unconditional only while no local binding named `else` is in scope (`eb`).
// local
[[nodiscard]] AlVal xae_t15r_rigid_cls(auto cls, auto renv, auto tpset, auto ctx, int64_t d, auto eb) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else {
    const auto a = al_if((al_is_pair(al_head(cls)) && al_is_pair(al_tail(al_head(cls)))), [&]() { return xae_t15r_rigid_tail(xae_t15r_last(al_tail(al_head(cls))), renv, tpset, ctx, d, eb); }, [&]() { return nullptr; });
    if (!al_is_null(a)) {
      return a;
    } else if (al_is_pair(al_head(cls)) && xae_t15r_uncond_test_p(al_head(al_head(cls)), eb)) {
      return nullptr;
    } else {
      return xae_t15r_rigid_cls(al_tail(cls), renv, tpset, ctx, d, eb);
    }
  }
}

/// True for a `cond` test that always holds: `t`, or `else` when no local binding named `else` shadows it.
// local
[[nodiscard]] bool xae_t15r_uncond_test_p(auto c, auto eb) {
  return (al_eq(c, true) ||
    ((!al_truthy(eb)) &&
      al_is_sym(c) &&
      (!al_is_null(c)) &&
      al_equal(al_string_downcase(al_str(c)), "else")));
}

/// True when a `let` / `let*` binding list (or a named `let`'s name) binds the name `else`.
// local
[[nodiscard]] bool xae_t15r_binds_else_p(auto bnds) {
  if (al_is_sym(bnds) && (!al_is_null(bnds))) {
    return al_equal(al_string_downcase(al_str(bnds)), "else");
  } else if (!al_is_pair(bnds)) {
    return false;
  } else if (xae_t15r_else_binder_p(al_head(bnds))) {
    return true;
  } else {
    return xae_t15r_binds_else_p(al_tail(bnds));
  }
}

/// True when one binding `(else v)`, `((else T) v)` or a bare `else` names `else`.
// local
[[nodiscard]] bool xae_t15r_else_binder_p(auto b) {
  const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
  if (al_is_pair(lhs) && al_is_sym(al_head(lhs)) && (!al_is_null(al_head(lhs)))) {
    return al_equal(al_string_downcase(al_str(al_head(lhs))), "else");
  } else if (al_is_sym(lhs) && (!al_is_null(lhs))) {
    return al_equal(al_string_downcase(al_str(lhs)), "else");
  } else {
    return false;
  }
}

/// Lowercase name of raw type `rt` when it is a variable of `tpset`, else nil.
// local
[[nodiscard]] AlVal xae_t15r_tv_of(auto rt, auto tpset) {
  if (al_is_sym(rt) && (!al_is_null(rt)) && al_has(tpset, al_string_downcase(al_str(rt)))) {
    return al_string_downcase(al_str(rt));
  } else {
    return nullptr;
  }
}

/// Last element of a proper list.
// local
[[nodiscard]] AlVal xae_t15r_last(auto xs) {
  if (al_is_pair(al_tail(xs))) {
    return xae_t15r_last(al_tail(xs));
  } else {
    return al_head(xs);
  }
}

/// Checks a new associated type name against the Section 3.2 namespace in the compiler's order and wording
/// (`xa-trat-chk-name`): builtin type, trait type parameter, declared type or alias, another trait's method or
/// associated type, then a duplicate in the same trait. Returns t when the name is free and raises otherwise.
[[nodiscard]] bool xae_t15r_assoc_clash(std::string anm, std::string tname, auto tpset, auto smap, auto seen) {
  const auto base = xae_base_name(anm);
  const auto mt = xae_trait_of_method(anm, smap);
  const auto oat = al_get(smap, al_sym(al_cat("__trait_at:", anm)));
  const auto what = [&]() -> AlVal {
    if (al_truthy(xae_known_type_sym_p(al_sym(base))) || al_equal(base, "record")) {
      return al_cat("builtin type ", base);
    } else if (al_has(tpset, anm)) {
      return al_cat("type parameter ", anm);
    } else if ((!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", anm)))))) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", anm)))))) ||
      (!(al_is_null(xae_lookup_alias(anm, smap))))) {
      return al_cat("type ", anm);
    } else if (!al_is_null(mt)) {
      return al_cat("trait ", al_string_downcase(al_str(mt)));
    } else if (!al_is_null(oat)) {
      return al_cat("trait ", al_string_downcase(al_str(al_at_c<0>(oat))));
    } else if (al_has(seen, anm)) {
      return xae_raise(al_cat("Trait error: duplicate associated type ", anm, " in trait ", tname));
    } else {
      return "";
    }
  }();
  if (al_equal(what, "")) {
    return true;
  } else {
    return al_truthy(xae_raise(al_cat("Trait error: associated type ", anm, " of trait ", tname, " collides with ", what)));
  }
}

/// Binder wording of the compiler's unguarded record cast diagnostic (`xa-gtrec-chk-binder-cast`) for an audit flow
/// context: `let binder`, `bind binder`, or `setq`.
[[nodiscard]] std::string xae_t15r_binder_word(AlSym k) {
  if (al_eq(k, al_sym("bind"))) {
    return "bind binder";
  } else if (al_eq(k, al_sym("setq"))) {
    return "setq";
  } else {
    return "let binder";
  }
}

/// Compiler-style display of an impl's target tuple for diagnostics: the lone target as written, or the whole tuple.
[[nodiscard]] std::string xae_t15r_tgt_disp(auto targets) {
  return al_string_downcase(xae_format_sexp(al_if((al_is_pair(targets) && al_is_null(al_tail(targets))), [&]() { return al_head(targets); }, [&]() { return targets; })));
}

/// Rejects the first expected required key that the actual record only has as optional.
[[nodiscard]] bool xae_t15r_chk_optreq(auto ks, auto a_fm, auto e_fm) {
  if (!al_is_pair(ks)) {
    return true;
  } else if (al_has(a_fm, al_head(ks)) &&
    (!(al_truthy(al_at_c<0>(al_get(e_fm, al_head(ks)))))) &&
    al_truthy(al_at_c<0>(al_get(a_fm, al_head(ks))))) {
    return al_truthy(xae_raise(al_cat("Type error: optional record key ", al_head(ks), " cannot satisfy required key ", al_head(ks))));
  } else {
    return xae_t15r_chk_optreq(al_tail(ks), a_fm, e_fm);
  }
}

/// Rejects the first expected key absent from the actual record: a required one always, an optional one when the
/// open actual might hold it at another type.
[[nodiscard]] bool xae_t15r_chk_missing(auto ks, auto a_cl, auto a_fm, auto e_fm) {
  if (!al_is_pair(ks)) {
    return true;
  } else if (al_has(a_fm, al_head(ks))) {
    return xae_t15r_chk_missing(al_tail(ks), a_cl, a_fm, e_fm);
  } else if (!(al_truthy(al_at_c<0>(al_get(e_fm, al_head(ks)))))) {
    return al_truthy(xae_raise(al_cat("Type error: record is missing required key ", al_head(ks))));
  } else if (!al_truthy(a_cl)) {
    return al_truthy(xae_raise(al_cat("Type error: open record may hold key ", al_head(ks), " at another type")));
  } else {
    return xae_t15r_chk_missing(al_tail(ks), a_cl, a_fm, e_fm);
  }
}

/// Rejects an associated type binding that names a variable the impl cannot declare, with the compiler's wording and
/// walk order (`xa-trat-chk-bind-loop`): an effect variable such as `!e`, a row variable after `&open`, a symbolic
/// `vec` length, or a constructor head that is neither builtin nor declared (`(i64 str)`, `(Foo i64)`). A `fn`
/// parameter list is a list of types. Uniqueness annotations and plain symbols are left to the regular validation.
[[nodiscard]] bool xae_t15r_chk_binding(auto x, auto whole, auto smap) {
  const auto h = [&]() -> AlVal {
    if (al_is_pair(x) &&
      al_truthy(xae_proper_list_p(x)) &&
      al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x)))) {
      return al_string_downcase(al_str(al_head(x)));
    } else {
      return "";
    }
  }();
  if (al_is_sym(x) && al_truthy(xae_eff_sym_shape_p(x))) {
    const auto base = xae_unbang_type_str(x);
    if (al_equal(base, "pure") || al_truthy(xae_cap_name_valid_p(base))) {
      return true;
    } else {
      return al_truthy(xae_t15r_undeclared(whole, x));
    }
  } else if (al_equal(h, "") || al_equal(h, "quote") || al_equal(al_at_c<0>(h), int64_t{33})) {
    return true;
  } else if (al_equal(h, "fn") || al_equal(h, "function")) {
    if (al_is_pair(al_head(al_tail(x)))) {
      (void)(xae_t15r_chk_binding_list(al_head(al_tail(x)), whole, smap));
    } else {
      (void)(xae_t15r_chk_binding(al_head(al_tail(x)), whole, smap));
    }
    return xae_t15r_chk_binding_list(al_tail(al_tail(x)), whole, smap);
  } else if (al_truthy(xae_t15_record_head_p(h))) {
    return xae_t15r_chk_binding_rec(al_tail(x), whole, smap);
  } else if (al_equal(h, "dyn") && (xae_proper_list_len_loop(x, int64_t{0}) == int64_t{2})) {
    return xae_t15r_chk_binding_dyn(al_head(al_tail(x)), whole, smap);
  } else if (!(al_is_null(xae_t15r_vecn_len(x, h)))) {
    const auto n = al_head(xae_t15r_vecn_len(x, h));
    if (!(al_is_int(n) && (!al_is_f64(n)) && (n >= int64_t{0}) && (n <= int64_t{1048576}))) {
      return al_truthy(xae_t15r_undeclared(whole, n));
    } else if (al_equal(h, "vec")) {
      return xae_t15r_chk_binding(al_head(al_tail(x)), whole, smap);
    } else {
      return true;
    }
  } else if (xae_t15r_bind_head_ok_p(h, smap)) {
    return xae_t15r_chk_binding_list(al_tail(x), whole, smap);
  } else {
    return al_truthy(xae_t15r_undeclared(whole, al_head(x)));
  }
}

/// Length slot of a length-indexed vector type, as the compiler's `xa-vecn-parse` reads one: `(list N)` for
/// `(vec T N)` or a packed `(f64-vec N)` / `(i64-vec N)` / `(f32-vec N)` / `(i32-vec N)` / `(u8-vec N)` whose `N` is an
/// integer literal or a plausible length name, else nil.
// local
[[nodiscard]] AlVal xae_t15r_vecn_len(auto x, std::string h) {
  const auto n = xae_proper_list_len_loop(x, int64_t{0});
  if (al_equal(h, "vec") && (n == int64_t{3}) && xae_t15r_len_arg_p(al_nth(int64_t{2}, x))) {
    return al_list(al_nth(int64_t{2}, x));
  } else if ((al_equal(h, "f64-vec") ||
      al_equal(h, "i64-vec") ||
      al_equal(h, "f32-vec") ||
      al_equal(h, "i32-vec") ||
      al_equal(h, "u8-vec")) &&
    (n == int64_t{2}) &&
    xae_t15r_len_arg_p(al_head(al_tail(x)))) {
    return al_list(al_head(al_tail(x)));
  } else {
    return nullptr;
  }
}

/// True for a value that may sit in a vector length slot (`xa-vecn-len-arg-p`): an integer literal, or a symbol that
/// is not an effect token, a reserved builtin type name or a numeric type name.
// local
[[nodiscard]] bool xae_t15r_len_arg_p(auto x) {
  if (al_is_int(x)) {
    return (!al_is_f64(x));
  } else if (!(al_is_sym(x) && (!al_is_null(x)))) {
    return false;
  } else {
    const auto s = al_string_downcase(al_str(x));
    return (!((al_len(s) == int64_t{0}) ||
      (al_at_c<0>(s) == int64_t{33}) ||
      xae_t15r_reserved_type_name_p(s)));
  }
}

/// The compiler's reserved builtin type names (`xa-builtin-type-name-p`) plus the numeric names `num` / `number`.
// local
[[nodiscard]] bool xae_t15r_reserved_type_name_p(std::string s) {
  return al_has(xae_t15r_str_set(
    al_list(
      "any",
      "t",
      "nil",
      "_",
      "i64",
      "int",
      "fixnum",
      "f64",
      "float",
      "bool",
      "boolean",
      "str",
      "string",
      "sym",
      "symbol",
      "slice",
      "strbuf",
      "f64-vec",
      "i64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec",
      "vec",
      "vector",
      "pvec",
      "map",
      "pid",
      "pair",
      "list",
      "fn",
      "function",
      "values",
      "struct",
      "data",
      "type",
      "module",
      "import",
      "?",
      "tuple",
      "future",
      "or",
      "record",
      "num",
      "number"
    ),
    AlMap{}
  ), s);
}

/// Raises the compiler's undeclared-variable diagnostic for associated type binding `whole`.
// local
[[nodiscard]] AlVal xae_t15r_undeclared(auto whole, auto x) {
  return xae_raise(al_cat("Type error: associated type binding ", xae_format_sexp(whole), " names undeclared variable ", al_string_downcase(al_if(al_is_str(x), [&]() { return x; }, [&]() { return xae_format_sexp(x); }))));
}

/// Walks the elements of a compound binding type for `xae-t15r-chk-binding`.
// local
[[nodiscard]] bool xae_t15r_chk_binding_list(auto xs, auto whole, auto smap) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    (void)(xae_t15r_chk_binding(al_head(xs), whole, smap));
    return xae_t15r_chk_binding_list(al_tail(xs), whole, smap);
  }
}

/// Walks a `(dyn spec)` associated type binding: verifies the trait exists and checks effect and `(= (A) Ty)` args.
// local
[[nodiscard]] bool xae_t15r_chk_binding_dyn(auto spec, auto whole, auto smap) {
  if (al_is_sym(spec) && (!al_is_null(spec))) {
    const auto tn = al_string_downcase(al_str(spec));
    if (al_is_null(al_get(smap, al_sym(al_cat("__trait:", tn))))) {
      return al_truthy(xae_raise(al_cat("Type error: unknown trait ", tn, " in a dyn type")));
    } else {
      return true;
    }
  } else if (al_is_pair(spec) &&
    al_truthy(xae_proper_list_p(spec)) &&
    al_is_sym(al_head(spec)) &&
    (!al_is_null(al_head(spec)))) {
    const auto tn = al_string_downcase(al_str(al_head(spec)));
    if (al_is_null(al_get(smap, al_sym(al_cat("__trait:", tn))))) {
      return al_truthy(xae_raise(al_cat("Type error: unknown trait ", tn, " in a dyn type")));
    } else {
      return xae_t15r_chk_binding_dyn_args(al_tail(spec), whole, smap);
    }
  } else {
    return al_truthy(xae_raise(al_cat("Type error: malformed dyn type ", xae_format_sexp(spec))));
  }
}

/// Checks effect arguments and `(= (A) Ty)` bindings inside a `(dyn (Trait ...))` associated type binding.
// local
[[nodiscard]] bool xae_t15r_chk_binding_dyn_args(auto xs, auto whole, auto smap) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    const auto a = al_head(xs);
    if (al_is_pair(a) &&
      al_truthy(xae_proper_list_p(a)) &&
      (xae_proper_list_len_loop(a, int64_t{0}) == int64_t{3}) &&
      al_is_sym(al_head(a)) &&
      (!al_is_null(al_head(a))) &&
      al_equal(al_str(al_head(a)), "=")) {
      (void)(xae_t15r_chk_binding(al_nth(int64_t{2}, a), whole, smap));
    } else if (al_is_pair(a)) {
      (void)(xae_t15r_chk_binding_list(a, whole, smap));
    } else {
      (void)(xae_t15r_chk_binding(a, whole, smap));
    }
    return xae_t15r_chk_binding_dyn_args(al_tail(xs), whole, smap);
  }
}

/// Walks the arguments of a `record` binding type: a row variable after `&open` is undeclared, field types are walked.
// local
[[nodiscard]] bool xae_t15r_chk_binding_rec(auto xs, auto whole, auto smap) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_is_sym(al_head(xs)) && al_equal(al_string_downcase(al_str(al_head(xs))), "&open")) {
    if (al_is_pair(al_tail(xs)) &&
      al_is_sym(al_head(al_tail(xs))) &&
      (!al_is_null(al_head(al_tail(xs))))) {
      return al_truthy(xae_t15r_undeclared(whole, al_head(al_tail(xs))));
    } else {
      return true;
    }
  } else if (al_is_pair(al_head(xs))) {
    (void)(xae_t15r_chk_binding_list(al_tail(al_head(xs)), whole, smap));
    return xae_t15r_chk_binding_rec(al_tail(xs), whole, smap);
  } else {
    return xae_t15r_chk_binding_rec(al_tail(xs), whole, smap);
  }
}

/// True for a constructor head a binding may apply: a builtin constructor (the compiler's `xa-builtin-type-ctor-p`)
/// or a declared struct, data type, alias or associated type.
// local
[[nodiscard]] bool xae_t15r_bind_head_ok_p(std::string h, auto smap) {
  return (al_equal(h, "vec") ||
    al_equal(h, "list") ||
    al_equal(h, "pvec") ||
    al_equal(h, "map") ||
    al_equal(h, "pair") ||
    al_equal(h, "values") ||
    al_equal(h, "struct") ||
    al_equal(h, "?") ||
    al_equal(h, "tuple") ||
    al_equal(h, "future") ||
    al_equal(h, "pid") ||
    al_equal(h, "or") ||
    (!(al_is_null(al_get(smap, al_sym(al_cat("__typ_decl:", h)))))) ||
    (!(al_is_null(al_get(smap, al_sym(al_cat("__trait_at:", h)))))) ||
    (!(al_is_null(xae_lookup_alias(h, smap)))));
}

/// Checks each method of a Wave-T15 impl against the trait signature instantiated at the impl's targets, as the
/// compiler's `xa-tr-chk-params` and return check do: the trait type is alias-expanded with the trait parameters
/// shadowing aliases, then instantiated through `submap`, and the impl type is expanded with the impl variables `btp`
/// shadowing aliases. Positions whose trait type mentions an associated projection are left to resolution.
[[nodiscard]] bool xae_t15r_chk_mp_sigs(auto dfs, auto trec, std::string tname, std::string disp, auto submap, auto btp, auto smap) {
  if (!al_is_pair(dfs)) {
    return true;
  } else {
    const auto d = al_head(dfs);
    const auto rec = [&]() -> AlVal {
      if (al_is_pair(d) &&
        al_truthy(xae_proper_list_p(d)) &&
        al_is_pair(al_tail(d)) &&
        al_is_sym(al_head(al_tail(d))) &&
        (!al_is_null(al_head(al_tail(d))))) {
        return xae_trait_method_rec(al_at_c<2>(trec), al_string_downcase(al_str(al_head(al_tail(d)))));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(rec) || (!al_is_pair(al_tail(al_tail(d))))) {
      return xae_t15r_chk_mp_sigs(al_tail(dfs), trec, tname, disp, submap, btp, smap);
    } else {
      const auto mlow = al_at_c<0>(rec);
      const auto ttps = xae_t15r_str_set(xae_t15_trec_tps(trec), AlMap{});
      const auto after = al_tail(al_tail(al_tail(d)));
      (void)(xae_t15r_chk_mp_params(
        al_nth(int64_t{2}, d),
        al_at_c<1>(rec),
        mlow,
        tname,
        disp,
        ttps,
        submap,
        btp,
        smap
      ));
      if (al_truthy(xae_return_arrow_p(after)) && al_is_pair(al_tail(after))) {
        (void)(xae_t15r_chk_mp_one(
          al_head(xae_split_ret_refinement(al_head(al_tail(after)), smap, btp)),
          al_head(xae_split_ret_refinement(al_at_c<2>(rec), smap, ttps)),
          al_cat("method ", mlow),
          "must return",
          tname,
          disp,
          ttps,
          submap,
          btp,
          smap,
          true
        ));
      } else {
        (void)(true);
      }
      return xae_t15r_chk_mp_sigs(al_tail(dfs), trec, tname, disp, submap, btp, smap);
    }
  }
}

/// Checks impl parameters `ps` against trait parameter signatures `sigs` position by position.
// local
[[nodiscard]] bool xae_t15r_chk_mp_params(auto ps, auto sigs, std::string mlow, std::string tname, std::string disp, auto ttps, auto submap, auto btp, auto smap) {
  if ((!al_is_pair(ps)) || (!al_is_pair(sigs))) {
    return true;
  } else if (!(al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_pair(al_head(sigs)) &&
    al_is_pair(al_tail(al_head(sigs))))) {
    return xae_t15r_chk_mp_params(
      al_tail(ps),
      al_tail(sigs),
      mlow,
      tname,
      disp,
      ttps,
      submap,
      btp,
      smap
    );
  } else {
    (void)(xae_t15r_chk_mp_one(
      al_head(al_tail(al_head(ps))),
      al_head(al_tail(al_head(sigs))),
      al_cat("parameter ", al_string_downcase(al_str(al_head(al_head(ps)))), " of method ", mlow),
      "must have type",
      tname,
      disp,
      ttps,
      submap,
      btp,
      smap,
      false
    ));
    return xae_t15r_chk_mp_params(
      al_tail(ps),
      al_tail(sigs),
      mlow,
      tname,
      disp,
      ttps,
      submap,
      btp,
      smap
    );
  }
}

/// Compares one impl signature type with the instantiated trait type (effect arguments covariant, as for N = 1).
// local
[[nodiscard]] bool xae_t15r_chk_mp_one(auto actual, auto expected, std::string pre, std::string verb, std::string tname, std::string disp, auto ttps, auto submap, auto btp, auto smap, bool is_ret) {
  if (al_truthy(xae_t15_has_open_ty_p(expected, AlMap{}, smap)) ||
    (!al_truthy(xae_type_tree_proper_p(al_list(actual)))) ||
    (!al_truthy(xae_type_tree_proper_p(al_list(expected))))) {
    return true;
  } else {
    const auto want = xae_impl_sig_type(
      xae_t15_subst_many(
        xae_expand_type(
          xae_t15r_strip_refine(expected, smap, ttps),
          smap,
          ttps,
          AlMap{},
          AlMap{}
        ),
        submap
      ),
      smap,
      btp
    );
    const auto got = xae_impl_sig_type(xae_t15r_strip_refine(actual, smap, btp), smap, btp);
    if (al_truthy(al_if(is_ret, [&]() { return xae_ty_flows_p(got, want, smap); }, [&]() { return xae_ty_flows_p(want, got, smap); }))) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Impl error: ", pre, " of trait ", tname, " for ", disp, " ", verb, " ", xae_format_sexp(want))));
    }
  }
}

/// Base type of an inline refinement type `(T v pred)` (the refinement is a contract, not part of the signature the
/// impl checks compare, as the compiler's refinement desugaring leaves it); any other type is returned unchanged.
[[nodiscard]] AlVal xae_t15r_strip_refine(auto ty, auto smap, auto tpset) {
  if (al_truthy(xae_t12_refine_p(ty, smap, tpset))) {
    return al_head(ty);
  } else {
    return ty;
  }
}

