// [Alien pure view (cpp) | 114 fns, 0 structs | 10 effectful]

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
template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }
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

[[nodiscard]] bool xae_t18_type_test_p(auto raw_ty, auto val, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t18_pat_dups_rec_loop(auto fields, auto genv, auto seen);
[[nodiscard]] AlVal xae_t18_pat_or_vars_rec_loop(auto fields, auto genv, auto acc);
[[nodiscard]] bool xae_t18_validate_pats_rt(auto pats, auto smap, auto tpset, bool in_or);
[[nodiscard]] bool xae_t18_validate_rec_subs_rt(auto fields, auto smap, auto tpset, bool in_or);
[[nodiscard]] bool xae_t18_chk_rec_no_dflt_in_or(auto args, bool in_or);
[[nodiscard]] bool xae_t18_chk_list_no_dflt_in_or(auto ps, bool in_or);
[[nodiscard]] bool xae_t18_smv_pt_chk_rec_subs(auto fields, auto allow_adt, auto tbl, bool in_or);
[[nodiscard]] bool xae_t18_smv_pt_chk_or(auto pat, auto allow_adt, auto tbl, bool in_or);
[[nodiscard]] bool xae_t18_smv_pt_chk_or_list(auto xs, auto allow_adt, auto tbl, bool in_or);
[[nodiscard]] bool xae_t18_walk_rec_dflts_loop(auto args, auto walk_fn);
[[nodiscard]] bool xae_t18_walk_pats_dflts_loop(auto ps, auto walk_fn);
[[nodiscard]] bool xae_t18_smv_walk_some_bnds(auto bnds, auto ctx);
[[nodiscard]] bool xae_t18_pv_some_bnds(auto bnds);
[[nodiscard]] bool xae_t18_validate_some_bnds_types(auto bnds, auto smap, auto tpset, auto effset);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18_mac_exp_rec_args(auto args, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18_mac_exp_pat_list(auto ps, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc);
[[nodiscard]] AlVal xae_t18_mac_uses_rec_dflts(auto args, auto lex, auto stk);
[[nodiscard]] AlVal xae_t18_mac_uses_pats_dflts(auto ps, auto lex, auto stk);
[[nodiscard]] AlVal xae_t18b_dyn_trait_in_list(auto ts, auto smap, auto tpset, int64_t depth);
[[nodiscard]] bool xae_t18b_ty_vec_like_list_p(auto ts, auto smap, auto tpset, int64_t depth);
[[nodiscard]] bool xae_t18b_chk_pats_opaque(auto ps, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx);
[[nodiscard]] bool xae_t18b_chk_vec_subpats(auto ps, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx);
[[nodiscard]] bool xae_t18b_chk_rec_subpats(auto fargs, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx);
[[nodiscard]] bool xae_t18b_chk_rec_fargs(auto fargs, auto rfs, auto mvt, int64_t arm_idx, auto smap, auto tpset, auto ctx);
[[nodiscard]] bool xae_t18b_chk_nested_pat(std::string hn, auto args, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx);

/// Unique sentinel marking pending Phase 2 record defaults inside a Phase 1 lenv prefix.
[[nodiscard]] AlVal xae_t18_dflt_tag() {
  return nullptr;
}

/// True when `pat` is a `(record ...)` pattern form.
[[nodiscard]] bool xae_t18_rec_pat_p(auto pat) {
  return (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    al_equal(al_string_downcase(al_str(al_head(pat))), "record"));
}

/// True when `pat` is a `(: ...)` type pattern form.
[[nodiscard]] bool xae_t18_ty_pat_p(auto pat) {
  return (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    al_equal(al_string_downcase(al_str(al_head(pat))), ":"));
}

/// True when `x` is a valid non-nil, non-t, non-`_`, non-keyword variable symbol for binding forms.
[[nodiscard]] bool xae_t18_valid_var_sym_p(auto x) {
  if (al_is_null(x) || al_eq(x, true) || (!al_is_sym(x))) {
    return false;
  } else {
    const auto s = al_string_downcase(al_str(x));
    return ((!(al_equal(s, "nil"))) &&
      (!(al_equal(s, "t"))) &&
      (!(al_equal(s, "_"))) &&
      (!al_truthy(xae_t15_kw_sym_p(s))));
  }
}

/// True when `x` is the symbol `t` or `nil` (returns "t", "nil", or nil).
// local
[[nodiscard]] AlVal xae_t18_bool_lit_name(auto x) {
  if (al_is_null(x)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "t";
  } else if (al_is_sym(x)) {
    const auto s = al_string_downcase(al_str(x));
    if (al_equal(s, "nil")) {
      return "nil";
    } else if (al_equal(s, "t")) {
      return "t";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Validates the binder slot of `(:k :opt x dflt)`, rejecting t/nil (pun diagnostic) and refutable patterns.
// local
[[nodiscard]] bool xae_t18_chk_dflt_binder(auto fp, auto k, auto x, [[maybe_unused]] auto allow_adt, auto dvar_p) {
  const auto bl = xae_t18_bool_lit_name(x);
  if (!al_is_null(bl)) {
    return al_truthy(xae_raise(al_cat("Match error: record pattern pun ", xae_format_sexp(fp), " cannot bind ", bl, "; write (", xae_format_sexp(k), " name)")));
  } else if (!al_is_sym(x)) {
    return al_truthy(xae_raise(al_cat("Match error: record pattern default for ", xae_format_sexp(k), " needs a binder or _ (a refutable pattern cannot follow a default)")));
  } else if (al_truthy([&]() -> AlVal {
    const auto low = al_string_downcase(al_str(x));
    return al_and((!(al_equal(low, "_"))), [&]() -> AlVal { return dvar_p(low); });
  }())) {
    return al_truthy(xae_raise(al_cat("Match error: record pattern default for ", al_string_downcase(al_str(k)), " needs a binder or _ (a variant is not a binder)")));
  } else {
    return true;
  }
}

/// Raises the canonical malformed record field pattern diagnostic for `fp`.
// local
[[nodiscard]] AlVal xae_t18_bad_fpat(auto fp) {
  return xae_raise(al_cat("Match error: malformed record field pattern ", xae_format_sexp(fp), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
}

/// True when `x` is the keyword symbol `:opt` (case-insensitive).
// local
[[nodiscard]] bool xae_t18_opt_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":opt"));
}

/// Parses one record field pattern into `#(klow ksym mode subpat dflt fp)` with exact Section 6 diagnostics.
// local
[[nodiscard]] AlVal xae_t18_parse_fpat(auto fp, auto seen, bool in_or, bool allow_adt, auto dvar_p) {
  const auto n = al_if(al_is_pair(fp), [&]() { return xae_proper_list_len_loop(fp, int64_t{0}); }, [&]() { return int64_t{-1}; });
  if ((n < int64_t{1}) || (n > int64_t{4})) {
    return xae_t18_bad_fpat(fp);
  } else {
    const auto k = al_head(fp);
    const auto klow = al_if((al_is_sym(k) && (!al_is_null(k))), [&]() { return al_string_downcase(al_str(k)); }, [&]() { return ""; });
    if (!al_truthy(xae_t15_kw_sym_p(klow))) {
      return xae_raise(al_cat("Match error: record pattern key must be a keyword symbol, got ", xae_format_sexp(k)));
    } else if (al_has(seen, klow)) {
      return xae_raise(al_cat("Match error: duplicate record pattern key ", xae_format_sexp(k)));
    } else if (n == int64_t{1}) {
      const auto ks = al_str(k);
      const auto bstr = al_sub(ks, int64_t{1}, al_len(ks));
      const auto blow = al_string_downcase(bstr);
      if (al_equal(blow, "t") || al_equal(blow, "nil")) {
        return xae_raise(al_cat("Match error: record pattern pun ", xae_format_sexp(fp), " cannot bind ", blow, "; write (", xae_format_sexp(k), " name)"));
      } else if ((!(al_equal(blow, "_"))) && al_truthy(dvar_p(blow))) {
        return xae_raise(al_cat("Match error: record pattern pun (", klow, ") names a variant; write (", klow, " name)"));
      } else {
        return std::vector<AlVal>{klow, al_sym(klow), al_sym("pun"), al_sym(bstr), nullptr, fp};
      }
    } else if (n == int64_t{2}) {
      if (xae_t18_opt_kw_p(al_head(al_tail(fp)))) {
        return xae_t18_bad_fpat(fp);
      } else {
        return std::vector<AlVal>{klow, al_sym(klow), al_sym("req"), al_head(al_tail(fp)), nullptr, fp};
      }
    } else if (n == int64_t{3}) {
      if (!xae_t18_opt_kw_p(al_head(al_tail(fp)))) {
        return xae_t18_bad_fpat(fp);
      } else {
        return std::vector<AlVal>{
          klow,
          al_sym(klow),
          al_sym("opt"),
          al_nth(int64_t{2}, fp),
          nullptr,
          fp,
        };
      }
    } else {
      if (!xae_t18_opt_kw_p(al_head(al_tail(fp)))) {
        return xae_t18_bad_fpat(fp);
      } else if (in_or) {
        return xae_raise("Match error: record pattern defaults are not allowed inside an or pattern");
      } else {
        (void)(xae_t18_chk_dflt_binder(fp, k, al_nth(int64_t{2}, fp), allow_adt, dvar_p));
        return std::vector<AlVal>{
          klow,
          al_sym(klow),
          al_sym("dflt"),
          al_nth(int64_t{2}, fp),
          al_nth(int64_t{3}, fp),
          fp,
        };
      }
    }
  }
}

/// Walks `(cdr pat)` of a `(record ...)` pattern into `#(closed fields)` in written order.
// local
[[nodiscard]] AlVal xae_t18_parse_rec_loop(auto xs, auto seen, auto acc, bool in_or, bool allow_adt, auto dvar_p) {
  if (al_is_null(xs)) {
    return std::vector<AlVal>{true, al_reverse(acc)};
  } else {
    const auto el = al_head(xs);
    const auto rest = al_tail(xs);
    if (al_is_sym(el) && (!al_is_null(el)) && al_equal(al_string_downcase(al_str(el)), "&open")) {
      if (al_is_null(rest)) {
        return std::vector<AlVal>{nullptr, al_reverse(acc)};
      } else {
        return xae_raise("Match error: &open must end a record pattern");
      }
    } else {
      const auto fld = xae_t18_parse_fpat(el, seen, in_or, allow_adt, dvar_p);
      return xae_t18_parse_rec_loop(
        rest,
        al_put(seen, al_at_c<0>(fld), true),
        al_cons(fld, acc),
        in_or,
        allow_adt,
        dvar_p
      );
    }
  }
}

/// Validates and parses `(record fpat ... [&open])` into `#(closed fields)`.
[[nodiscard]] AlVal xae_t18_parse_rec_pat(auto pat, bool in_or, bool allow_adt, auto dvar_p) {
  if (!al_truthy(xae_proper_list_p(al_tail(pat)))) {
    return xae_raise("match: invalid pattern list");
  } else {
    return xae_t18_parse_rec_loop(al_tail(pat), AlMap{}, nullptr, in_or, allow_adt, dvar_p);
  }
}

/// Validates and parses `(: p T)` into `(p . T)`, raising the exact Section 6 diagnostic if malformed.
[[nodiscard]] AlVal xae_t18_parse_ty_pat(auto pat) {
  if (al_is_pair(pat) &&
    al_truthy(xae_proper_list_p(al_tail(pat))) &&
    (xae_proper_list_len_loop(al_tail(pat), int64_t{0}) == int64_t{2})) {
    return al_cons(al_head(al_tail(pat)), al_nth(int64_t{2}, pat));
  } else {
    return xae_raise(al_cat("Match error: type pattern expects (: pattern type), got ", xae_format_sexp(pat)));
  }
}

/// Extracts the active generic type-parameter map from an evaluator lexical environment, or an empty map.
[[nodiscard]] AlVal xae_t18_lenv_tpset(auto lenv) {
  const auto hit = xae_lenv_find(al_sym("__xa_tscope"), lenv);
  if (al_is_pair(hit) && al_is_pair(al_tail(hit))) {
    return al_head(al_tail(hit));
  } else {
    return AlMap{};
  }
}

/// Evaluates a builtin leaf type name against `val`, returning `(ok . bool)` or `'unknown` if not a builtin leaf.
// local
[[nodiscard]] AlVal xae_t18_leaf_test(std::string s, auto val) {
  if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return al_cons(al_sym("ok"), al_and(
      al_is_int(val),
      [&]() -> AlVal {
        return al_and((!al_is_f64(val)), [&]() -> AlVal { return xae_fix61p(val); });
      }
    ));
  } else if (al_equal(s, "int") || al_equal(s, "integer")) {
    return al_cons(al_sym("ok"), (al_is_int(val) && (!al_is_f64(val))));
  } else if (al_equal(s, "num") || al_equal(s, "number")) {
    return al_cons(al_sym("ok"), (al_is_int(val) || al_is_f64(val)));
  } else if (al_equal(s, "f64") || al_equal(s, "float")) {
    return al_cons(al_sym("ok"), al_is_f64(val));
  } else if (al_equal(s, "str") || al_equal(s, "string")) {
    return al_cons(al_sym("ok"), al_is_str(val));
  } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
    return al_cons(al_sym("ok"), (al_is_sym(val) && (!al_is_null(val))));
  } else if (al_equal(s, "bool") || al_equal(s, "boolean")) {
    return al_cons(al_sym("ok"), (al_eq(val, true) || al_is_null(val)));
  } else if (al_equal(s, "nil")) {
    return al_cons(al_sym("ok"), al_is_null(val));
  } else if (al_equal(s, "any")) {
    return al_cons(al_sym("ok"), true);
  } else if (al_equal(s, "list")) {
    return al_cons(al_sym("ok"), (al_is_null(val) || al_is_pair(val)));
  } else if (al_equal(s, "pair")) {
    return al_cons(al_sym("ok"), al_is_pair(val));
  } else if (al_equal(s, "vec") || al_equal(s, "vector") || al_equal(s, "tuple")) {
    return al_cons(al_sym("ok"), xae_vecp(val));
  } else if (al_equal(s, "pvec")) {
    return al_cons(al_sym("ok"), al_and(xae_plain_vec_p(val), [&]() -> AlVal { return al_is_vec(val); }));
  } else if (al_equal(s, "map")) {
    return al_cons(al_sym("ok"), xae_mapp(val));
  } else if (al_equal(s, "strbuf")) {
    return al_cons(al_sym("ok"), strbufp(val));
  } else if (al_equal(s, "slice")) {
    return al_cons(al_sym("ok"), slicep(val));
  } else if (al_equal(s, "fn") || al_equal(s, "function")) {
    return al_cons(al_sym("ok"), al_and(functionp(val), [&]() -> AlVal { return (!al_truthy(xae_futurep(val))); }));
  } else if (al_equal(s, "pid")) {
    return al_cons(al_sym("ok"), al_is_pid(val));
  } else if (al_equal(s, "future")) {
    return al_cons(al_sym("ok"), xae_futurep(val));
  } else if (al_equal(s, "i64-vec")) {
    return al_cons(al_sym("ok"), al_is_vec(val));
  } else if (al_equal(s, "f64-vec")) {
    return al_cons(al_sym("ok"), al_is_vec(val));
  } else if (al_equal(s, "f32-vec")) {
    return al_cons(al_sym("ok"), al_is_vec(val));
  } else if (al_equal(s, "i32-vec")) {
    return al_cons(al_sym("ok"), al_is_vec(val));
  } else if (al_equal(s, "u8-vec")) {
    return al_cons(al_sym("ok"), al_is_vec(val));
  } else {
    return al_sym("unknown");
  }
}

/// True when `s` is a testable builtin leaf type name.
// local
[[nodiscard]] bool xae_t18_builtin_leaf_p(std::string s) {
  return al_is_pair(xae_t18_leaf_test(s, nullptr));
}

/// Tests `val` against a nominal struct, newtype, or ADT name in `smap`, returning `(ok . bool)` or `'unknown`.
// local
[[nodiscard]] AlVal xae_t18_nominal_test(auto nm, auto val, auto smap) {
  const auto st = xae_struct_lookup(nm, smap);
  if (!al_is_null(st)) {
    return al_cons(al_sym("ok"), (!(al_is_null(xae_pattern_payload(val, al_head(st), al_fx_add(al_tail(st), int64_t{1}), smap)))));
  } else {
    const auto low = al_string_downcase(al_str(nm));
    const auto dt = al_get(smap, al_sym(al_cat("__dtype:", low)));
    if (al_truthy(xae_t21a_is_newtype_p(low, smap))) {
      return al_cons(al_sym("ok"), xae_t21a_type_pat_test(low, val, smap));
    } else if (al_is_null(dt)) {
      return al_sym("unknown");
    } else {
      return al_cons(al_sym("ok"), al_and(
        xae_plain_vec_p(val),
        [&]() -> AlVal {
          return al_and(
            (al_len(val) >= int64_t{1}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto tg = al_at_c<0>(val);
                return al_and(
                  al_is_int(tg),
                  [&]() -> AlVal {
                    return al_and(
                      (!al_is_f64(tg)),
                      [&]() -> AlVal {
                        return al_and(
                          xae_fix61p(tg),
                          [&]() -> AlVal {
                            return ((tg >= al_head(dt)) && (tg < al_fx_add(al_head(dt), al_tail(dt))));
                          }
                        );
                      }
                    );
                  }
                );
              }();
            }
          );
        }
      ));
    }
  }
}

/// Tests every field of a parsed record type against map value `val` using strict T18 field tests.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18_rectype_fields_test(auto fields, auto val, auto smap, auto tpset, int64_t present_cnt) {
  if (al_is_null(fields)) {
    return std::make_tuple(true, present_cnt);
  } else {
    const auto f = al_head(fields);
    const auto ksym = al_sym(al_at_c<0>(f));
    const auto optp = al_at_c<1>(f);
    const auto ft = al_at_c<2>(f);
    const auto fv = al_get(val, ksym);
    const auto pres = (al_truthy(fv) ? true : al_has(val, ksym));
    if ((!al_truthy(optp)) && (!al_truthy(pres))) {
      return std::make_tuple(nullptr, int64_t{0});
    } else if (!al_truthy(pres)) {
      return xae_t18_rectype_fields_test(al_tail(fields), val, smap, tpset, present_cnt);
    } else if (!(xae_t18_type_test_p(ft, fv, smap, tpset))) {
      return std::make_tuple(nullptr, int64_t{0});
    } else {
      return xae_t18_rectype_fields_test(
        al_tail(fields),
        val,
        smap,
        tpset,
        al_fx_add(present_cnt, int64_t{1})
      );
    }
  }
}

/// Tests an `(or T1 ...)` type pattern member list against `val`.
// local
[[nodiscard]] bool xae_t18_or_type_test(auto ts, auto val, auto smap, auto tpset) {
  if (al_is_null(ts)) {
    return false;
  } else if (xae_t18_type_test_p(al_head(ts), val, smap, tpset)) {
    return true;
  } else {
    return xae_t18_or_type_test(al_tail(ts), val, smap, tpset);
  }
}

/// Tests a compound expanded type `(hs ...)` against `val` per Contract Section 3.
// local
[[nodiscard]] bool xae_t18_compound_type_test(auto ty, auto raw_ty, auto val, auto smap, auto tpset) {
  const auto hd = al_head(ty);
  const auto args = al_tail(ty);
  const auto hs = al_string_downcase(al_str(hd));
  const auto n = xae_proper_list_len_loop(args, int64_t{0});
  if (n < int64_t{0}) {
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
  } else if (al_equal(hs, "quote") && (n == int64_t{1})) {
    const auto qv = al_head(args);
    if (al_is_sym(qv) &&
      (!al_is_null(qv)) &&
      (!(al_eq(qv, true))) &&
      (al_len(al_str(qv)) > int64_t{0})) {
      return al_eq(val, qv);
    } else {
      return al_truthy(xae_raise(al_cat("Type error: invalid quoted type '", xae_format_sexp(qv), ", expected a symbol literal")));
    }
  } else if (al_equal(hs, "?") && (n == int64_t{1})) {
    return (al_is_null(val) || xae_t18_type_test_p(al_head(args), val, smap, tpset));
  } else if (al_equal(hs, "or") && (n >= int64_t{1})) {
    return xae_t18_or_type_test(args, val, smap, tpset);
  } else if (al_truthy(xae_t15_record_head_p(hs))) {
    if (!al_truthy(xae_mapp(val))) {
      return false;
    } else {
      const auto rec = xae_t15_parse_record(ty);
      const auto bv = al_if(al_truthy(xae_nan_map_p(val)), [&]() { return xae_nan_map_base(val); }, [&]() { return val; });
      const auto [ok, pcnt] = xae_t18_rectype_fields_test(al_at_c<1>(rec), bv, smap, tpset, int64_t{0});
      return (al_truthy(ok) && ((!al_truthy(al_at_c<0>(rec))) || (xae_map_len_val(val) == pcnt)));
    }
  } else if (al_equal(hs, "struct") && (n == int64_t{1}) && al_is_sym(al_head(args))) {
    return xae_t18_type_test_p(al_head(args), val, smap, tpset);
  } else if (al_equal(hs, "list") && (n == int64_t{1})) {
    return (al_is_null(val) || al_is_pair(val));
  } else if (al_equal(hs, "pair") && (n == int64_t{2})) {
    return al_is_pair(val);
  } else if ((al_equal(hs, "vec") || al_equal(hs, "vector")) &&
    ((n == int64_t{1}) || (n == int64_t{2}))) {
    return al_truthy(xae_vecp(val));
  } else if (al_equal(hs, "tuple") && (n >= int64_t{1})) {
    return al_truthy(xae_vecp(val));
  } else if (al_equal(hs, "pvec") && (n == int64_t{1})) {
    return (al_truthy(xae_plain_vec_p(val)) && al_truthy(al_is_vec(val)));
  } else if (al_equal(hs, "map") && (n == int64_t{2})) {
    return al_truthy(xae_mapp(val));
  } else if ((al_equal(hs, "fn") || al_equal(hs, "function")) &&
    ((n == int64_t{2}) || (n == int64_t{3}))) {
    return (al_truthy(functionp(val)) && (!al_truthy(xae_futurep(val))));
  } else if (al_equal(hs, "pid") && (n == int64_t{1})) {
    return al_is_pid(val);
  } else if (al_equal(hs, "future") && (n == int64_t{1})) {
    return al_truthy(xae_futurep(val));
  } else if (al_equal(hs, "i64-vec") && (n == int64_t{1})) {
    return al_is_vec(val);
  } else if (al_equal(hs, "f64-vec") && (n == int64_t{1})) {
    return al_is_vec(val);
  } else if (al_equal(hs, "f32-vec") && (n == int64_t{1})) {
    return al_is_vec(val);
  } else if (al_equal(hs, "i32-vec") && (n == int64_t{1})) {
    return al_is_vec(val);
  } else if (al_equal(hs, "u8-vec") && (n == int64_t{1})) {
    return al_is_vec(val);
  } else if (al_equal(hs, "dyn") && (n == int64_t{1})) {
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(args));
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test (dyn ", al_if(al_is_null(sp), [&]() { return xae_format_sexp(al_head(args)); }, [&]() { return al_at_c<0>(sp); }), "); call a trait method instead")));
  } else if (al_truthy(xae_t12_refine_p(ty, smap, tpset))) {
    return xae_t18_type_test_p(al_head(ty), val, smap, tpset);
  } else {
    const auto nr = xae_t18_nominal_test(hd, val, smap);
    if (al_is_pair(nr)) {
      return al_truthy(al_tail(nr));
    } else {
      return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
    }
  }
}

/// Evaluates runtime type test `test(T, val)` for `(: p T)` after expanding type aliases.
[[nodiscard]] bool xae_t18_type_test_p(auto raw_ty, auto val, auto smap, auto tpset) {
  const auto ty = xae_expand_type(raw_ty, smap, tpset, AlMap{}, AlMap{});
  if (al_is_null(ty)) {
    return al_is_null(val);
  } else if (al_is_sym(ty)) {
    const auto low = al_string_downcase(al_str(ty));
    if (al_has(tpset, low)) {
      return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
    } else {
      const auto lr = xae_t18_leaf_test(low, val);
      if (al_is_pair(lr)) {
        return al_truthy(al_tail(lr));
      } else {
        const auto nr = xae_t18_nominal_test(ty, val, smap);
        if (al_is_pair(nr)) {
          return al_truthy(al_tail(nr));
        } else {
          return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
        }
      }
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    return xae_t18_compound_type_test(ty, raw_ty, val, smap, tpset);
  } else {
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
  }
}

/// Validates every field type of a parsed record type using `chk-fn`.
// local
[[nodiscard]] bool xae_t18_chk_rec_ftypes(auto fields, auto chk_fn) {
  if (al_is_null(fields)) {
    return true;
  } else {
    (void)(chk_fn(al_at_c<2>(al_head(fields))));
    return xae_t18_chk_rec_ftypes(al_tail(fields), chk_fn);
  }
}

/// Validates every member of a type list using `chk-fn`.
// local
[[nodiscard]] bool xae_t18_chk_ty_list(auto ts, auto chk_fn) {
  if (al_is_null(ts)) {
    return true;
  } else {
    (void)(chk_fn(al_head(ts)));
    return xae_t18_chk_ty_list(al_tail(ts), chk_fn);
  }
}

/// Validates a compound expanded type is testable, parameterized by nominal-exists predicate and recursive checker.
// local
[[nodiscard]] bool xae_t18_chk_compound_ty(auto ty, auto raw_ty, auto nom_p, auto refine_p, auto rec_chk) {
  const auto hd = al_head(ty);
  const auto args = al_tail(ty);
  const auto hs = al_string_downcase(al_str(hd));
  const auto n = xae_proper_list_len_loop(args, int64_t{0});
  if (n < int64_t{0}) {
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
  } else if (al_equal(hs, "quote") && (n == int64_t{1})) {
    const auto qv = al_head(args);
    if (al_is_sym(qv) &&
      (!al_is_null(qv)) &&
      (!(al_eq(qv, true))) &&
      (al_len(al_str(qv)) > int64_t{0})) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Type error: invalid quoted type '", xae_format_sexp(qv), ", expected a symbol literal")));
    }
  } else if (al_equal(hs, "?") && (n == int64_t{1})) {
    return al_truthy(rec_chk(al_head(args)));
  } else if (al_equal(hs, "or") && (n >= int64_t{1})) {
    return xae_t18_chk_ty_list(args, rec_chk);
  } else if (al_truthy(xae_t15_record_head_p(hs))) {
    return xae_t18_chk_rec_ftypes(al_at_c<1>(xae_t15_parse_record(ty)), rec_chk);
  } else if (al_equal(hs, "struct") && (n == int64_t{1}) && al_is_sym(al_head(args))) {
    return al_truthy(rec_chk(al_head(args)));
  } else if ((al_equal(hs, "list") && (n == int64_t{1})) ||
    (al_equal(hs, "pair") && (n == int64_t{2})) ||
    ((al_equal(hs, "vec") || al_equal(hs, "vector")) &&
      ((n == int64_t{1}) || (n == int64_t{2}))) ||
    (al_equal(hs, "tuple") && (n >= int64_t{1})) ||
    (al_equal(hs, "pvec") && (n == int64_t{1})) ||
    (al_equal(hs, "map") && (n == int64_t{2})) ||
    ((al_equal(hs, "fn") || al_equal(hs, "function")) &&
      ((n == int64_t{2}) || (n == int64_t{3}))) ||
    (al_equal(hs, "pid") && (n == int64_t{1})) ||
    (al_equal(hs, "future") && (n == int64_t{1})) ||
    ((al_equal(hs, "i64-vec") ||
        al_equal(hs, "f64-vec") ||
        al_equal(hs, "f32-vec") ||
        al_equal(hs, "i32-vec") ||
        al_equal(hs, "u8-vec")) &&
      (n == int64_t{1}))) {
    return true;
  } else if (al_equal(hs, "dyn") && (n == int64_t{1})) {
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(args));
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test (dyn ", al_if(al_is_null(sp), [&]() { return xae_format_sexp(al_head(args)); }, [&]() { return al_at_c<0>(sp); }), "); call a trait method instead")));
  } else if (al_truthy(refine_p(ty))) {
    return al_truthy(rec_chk(al_head(ty)));
  } else if (al_truthy(nom_p(hs))) {
    return true;
  } else {
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
  }
}

/// Validates at runtime that `raw-ty` in `(: p T)` is a testable type (even when an arm is not reached).
[[nodiscard]] bool xae_t18_rt_type_valid_p(auto raw_ty, auto smap, auto tpset) {
  const auto ty = xae_expand_type(raw_ty, smap, tpset, AlMap{}, AlMap{});
  if (al_is_null(ty)) {
    return true;
  } else if (al_is_sym(ty)) {
    const auto low = al_string_downcase(al_str(ty));
    if (al_has(tpset, low)) {
      return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
    } else if (xae_t18_builtin_leaf_p(low)) {
      return true;
    } else if ((!(al_is_null(xae_struct_lookup(ty, smap)))) ||
      al_truthy(xae_t21a_is_newtype_p(low, smap)) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", low))))))) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    return xae_t18_chk_compound_ty(
      ty,
      raw_ty,
      [=](auto hs) -> AlVal {
        return al_or(
          (!(al_is_null(xae_struct_lookup(al_sym(hs), smap)))),
          [&]() -> AlVal {
            return al_or(
              xae_t21a_is_newtype_p(hs, smap),
              [&]() -> AlVal {
                return (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", hs))))));
              }
            );
          }
        );
      },
      [=](auto x) -> AlVal {
        return xae_t12_refine_p(x, smap, tpset);
      },
      [=](auto sub) -> AlVal {
        return xae_t18_rt_type_valid_p(sub, smap, tpset);
      }
    );
  } else {
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
  }
}

/// Static-audit counterpart checking that `raw-ty` in `(: p T)` is testable using `tbl` and enclosing `fntps`.
[[nodiscard]] bool xae_t18_smv_type_valid_p(auto raw_ty, auto tbl, auto fntps) {
  const auto smap = al_map_get_or(tbl, " smap", AlMap{});
  const auto sub = xae_smv_id_sub(al_map_keys(fntps), AlMap{});
  const auto ty0 = xae_smv_expand_type(raw_ty, sub, tbl);
  const auto ty = al_if((al_equal(ty0, raw_ty) && (al_len(smap) > int64_t{0})), [&]() { return xae_expand_type(raw_ty, smap, fntps, AlMap{}, AlMap{}); }, [&]() { return ty0; });
  if (al_is_null(ty)) {
    return true;
  } else if (al_is_sym(ty)) {
    const auto low = al_string_downcase(al_str(ty));
    if (al_has(fntps, low)) {
      return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
    } else if (xae_t18_builtin_leaf_p(low)) {
      return true;
    } else if ((!(al_is_null(al_get(tbl, al_cat("s:", low))))) ||
      (!(al_is_null(al_get(tbl, al_cat("d:", low))))) ||
      (!(al_is_null(xae_struct_lookup(ty, smap)))) ||
      al_truthy(xae_t21a_is_newtype_p(low, smap)) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", low))))))) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    return xae_t18_chk_compound_ty(
      ty,
      raw_ty,
      [=](auto hs) -> AlVal {
        return al_or(
          (!(al_is_null(al_get(tbl, al_cat("s:", hs))))),
          [&]() -> AlVal {
            return al_or(
              (!(al_is_null(al_get(tbl, al_cat("d:", hs))))),
              [&]() -> AlVal {
                return al_or(
                  (!(al_is_null(xae_struct_lookup(al_sym(hs), smap)))),
                  [&]() -> AlVal {
                    return al_or(
                      xae_t21a_is_newtype_p(hs, smap),
                      [&]() -> AlVal {
                        return (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", hs))))));
                      }
                    );
                  }
                );
              }
            );
          }
        );
      },
      [=](auto x) -> AlVal {
        return al_and(
          (al_len(smap) > int64_t{0}),
          [&]() -> AlVal {
            return xae_t12_refine_p(x, smap, fntps);
          }
        );
      },
      [=](auto subt) -> AlVal {
        return xae_t18_smv_type_valid_p(subt, tbl, fntps);
      }
    );
  } else {
    return al_truthy(xae_raise(al_cat("Match error: type pattern cannot test ", xae_format_sexp(raw_ty))));
  }
}

/// Matches parsed record fields left-to-right in Phase 1 against host map `bv` (total key count `mlen`), deferring absent defaults into `lenv`.
// local
[[nodiscard]] AlVal xae_t18_match_rec_fields(auto fields, auto bv, int64_t mlen, auto lenv, auto genv, int64_t pcnt, bool closed) {
  if (al_is_null(fields)) {
    if (closed && (!(mlen == pcnt))) {
      return nullptr;
    } else {
      return al_cons(true, lenv);
    }
  } else {
    const auto f = al_head(fields);
    const auto ksym = al_at_c<1>(f);
    const auto mode = al_at_c<2>(f);
    const auto sub = al_at_c<3>(f);
    const auto dflt = al_at_c<4>(f);
    const auto rv = al_get(bv, ksym);
    const auto pres = (al_truthy(rv) ? true : al_has(bv, ksym));
    const auto np = al_if(al_truthy(pres), [&]() { return al_fx_add(pcnt, int64_t{1}); }, [&]() { return pcnt; });
    if (al_eq(mode, al_sym("pun"))) {
      if (!al_truthy(pres)) {
        return nullptr;
      } else {
        const auto nl = al_if(al_eq(sub, al_sym("_")), [&]() { return lenv; }, [&]() { return al_cons(al_cons(sub, rv), lenv); });
        return xae_t18_match_rec_fields(al_tail(fields), bv, mlen, nl, genv, np, closed);
      }
    } else if (al_eq(mode, al_sym("req"))) {
      if (!al_truthy(pres)) {
        return nullptr;
      } else {
        const auto r1 = xae_match_pat(sub, rv, lenv, genv);
        if (al_is_null(r1)) {
          return nullptr;
        } else {
          return xae_t18_match_rec_fields(al_tail(fields), bv, mlen, al_tail(r1), genv, np, closed);
        }
      }
    } else if (al_eq(mode, al_sym("opt"))) {
      const auto r1 = xae_match_pat(
        sub,
        al_if(al_truthy(pres), [&]() { return rv; }, [&]() { return nullptr; }),
        lenv,
        genv
      );
      if (al_is_null(r1)) {
        return nullptr;
      } else {
        return xae_t18_match_rec_fields(al_tail(fields), bv, mlen, al_tail(r1), genv, np, closed);
      }
    } else {
      if (al_truthy(pres)) {
        const auto nl = al_if(al_eq(sub, al_sym("_")), [&]() { return lenv; }, [&]() { return al_cons(al_cons(sub, rv), lenv); });
        return xae_t18_match_rec_fields(al_tail(fields), bv, mlen, nl, genv, np, closed);
      } else {
        const auto nl = al_cons(al_cons(xae_t18_dflt_tag, al_cons(sub, dflt)), lenv);
        return xae_t18_match_rec_fields(al_tail(fields), bv, mlen, nl, genv, np, closed);
      }
    }
  }
}

/// Phase 1 match handler for `(record fpat ... [&open])`.
[[nodiscard]] AlVal xae_t18_match_record(auto pat, auto val, auto lenv, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto rec = xae_t18_parse_rec_pat(
    pat,
    false,
    true,
    [=](auto low) -> AlVal {
      return (!(al_is_null(xae_dvar_lookup(al_sym(low), smap))));
    }
  );
  if (!al_truthy(xae_mapp(val))) {
    return nullptr;
  } else {
    const auto bv = al_if(al_truthy(xae_nan_map_p(val)), [&]() { return xae_nan_map_base(val); }, [&]() { return val; });
    return xae_t18_match_rec_fields(
      al_at_c<1>(rec),
      bv,
      xae_map_len_val(val),
      lenv,
      genv,
      int64_t{0},
      al_truthy(al_at_c<0>(rec))
    );
  }
}

/// Phase 1 match handler for `(: p T)`.
[[nodiscard]] AlVal xae_t18_match_type(auto pat, auto val, auto lenv, auto genv) {
  const auto pr = xae_t18_parse_ty_pat(pat);
  const auto sub = al_head(pr);
  const auto raw_ty = al_tail(pr);
  const auto smap = xae_genv_structs(genv);
  const auto tpset = xae_t18_lenv_tpset(lenv);
  if (xae_t18_type_test_p(raw_ty, val, smap, tpset)) {
    return xae_match_pat(sub, val, lenv, genv);
  } else {
    return nullptr;
  }
}

/// Returns true iff any entry between `cur` and `base` (by pointer identity) is a deferred Phase 2 default.
// local
[[nodiscard]] bool xae_t18_has_dflt_p(auto cur, auto base) {
  if (al_is_null(cur) || al_eq(cur, base)) {
    return false;
  } else if (al_is_pair(al_head(cur)) && al_eq(al_head(al_head(cur)), xae_t18_dflt_tag)) {
    return true;
  } else {
    return xae_t18_has_dflt_p(al_tail(cur), base);
  }
}

/// Splits the Phase 1 prefix `cur..base` into `(regular-bindings . written-order-defaults)`.
// local
[[nodiscard]] AlVal xae_t18_split_arm_env(auto cur, auto base, auto reg, auto dflts) {
  if (al_is_null(cur) || al_eq(cur, base)) {
    return al_cons(reg, dflts);
  } else if (al_is_pair(al_head(cur)) && al_eq(al_head(al_head(cur)), xae_t18_dflt_tag)) {
    return xae_t18_split_arm_env(al_tail(cur), base, reg, al_cons(al_tail(al_head(cur)), dflts));
  } else {
    return xae_t18_split_arm_env(al_tail(cur), base, al_cons(al_head(cur), reg), dflts);
  }
}

/// Prepends reversed regular bindings onto `base` while preserving original binding order.
// local
[[nodiscard]] AlVal xae_t18_prepend_reg(auto reg, auto base) {
  if (al_is_null(reg)) {
    return base;
  } else {
    return xae_t18_prepend_reg(al_tail(reg), al_cons(al_head(reg), base));
  }
}

/// Evaluates pending absent defaults in written order in the enclosing `base-lenv`, adding non-_ binders.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18_eval_dflts_d(auto dflts, auto base_lenv, auto out_lenv, auto genv, int64_t d) {
  if (al_is_null(dflts)) {
    return std::make_tuple(out_lenv, genv);
  } else {
    const auto entry = al_head(dflts);
    const auto bsym = al_head(entry);
    const auto dexpr = al_tail(entry);
    const auto [dv, ng] = xae_eval_nt_d(dexpr, base_lenv, genv, d);
    const auto nl = al_if(al_eq(bsym, al_sym("_")), [&]() { return out_lenv; }, [&]() { return al_cons(al_cons(bsym, dv), out_lenv); });
    return xae_t18_eval_dflts_d(al_tail(dflts), base_lenv, nl, ng, d);
  }
}

/// Runs Phase 2 for a matched arm: evaluates any deferred record defaults in enclosing `base-lenv`.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18_finish_arm_d(auto arm_lenv, auto base_lenv, auto genv, int64_t d) {
  if (!(xae_t18_has_dflt_p(arm_lenv, base_lenv))) {
    return std::make_tuple(arm_lenv, genv);
  } else {
    const auto sp = xae_t18_split_arm_env(arm_lenv, base_lenv, nullptr, nullptr);
    const auto reg_lenv = xae_t18_prepend_reg(al_head(sp), base_lenv);
    return xae_t18_eval_dflts_d(al_tail(sp), base_lenv, reg_lenv, genv, d);
  }
}

/// Scans top-level pattern alternatives (flattening top-level `or`), tracking record/type arms, nil arms, and ADT owners.
// local
[[nodiscard]] bool xae_t18_scan_top_pats(auto stk, auto dt_fn, auto has_nil, auto first_dt) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || (al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), "nil"))) {
      if (!al_is_null(first_dt)) {
        return true;
      } else {
        return xae_t18_scan_top_pats(rem, dt_fn, true, first_dt);
      }
    } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
      const auto hn = al_string_downcase(al_str(al_head(p)));
      if (al_equal(hn, "record") || al_equal(hn, ":")) {
        return true;
      } else if (al_equal(hn, "or")) {
        return xae_t18_scan_top_pats(
          al_append(al_if(al_truthy(xae_proper_list_p(al_tail(p))), [&]() { return al_tail(p); }, [&]() { return nullptr; }), rem),
          dt_fn,
          has_nil,
          first_dt
        );
      } else {
        const auto dt = dt_fn(hn);
        if (al_is_null(dt)) {
          return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt);
        } else if (al_truthy(has_nil)) {
          return true;
        } else if (al_is_null(first_dt)) {
          return xae_t18_scan_top_pats(rem, dt_fn, has_nil, dt);
        } else if (!(al_equal(dt, first_dt))) {
          return true;
        } else {
          return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt);
        }
      }
    } else if (al_is_sym(p)) {
      const auto sn = al_string_downcase(al_str(p));
      if (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t")) {
        return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt);
      } else {
        const auto dt = dt_fn(sn);
        if (al_is_null(dt)) {
          return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt);
        } else if (al_truthy(has_nil)) {
          return true;
        } else if (al_is_null(first_dt)) {
          return xae_t18_scan_top_pats(rem, dt_fn, has_nil, dt);
        } else if (!(al_equal(dt, first_dt))) {
          return true;
        } else {
          return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt);
        }
      }
    } else {
      return xae_t18_scan_top_pats(rem, dt_fn, has_nil, first_dt);
    }
  }
}

/// Collects raw top-level arm patterns from raw match clauses.
// local
[[nodiscard]] AlVal xae_t18_cls_pats(auto cls, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(cls))) {
    return xae_t18_cls_pats(al_tail(cls), al_cons(al_head(al_head(cls)), acc));
  } else {
    return xae_t18_cls_pats(al_tail(cls), acc);
  }
}

/// Collects top-level arm patterns from split SMV clauses `#(pat hasg guard body)`.
// local
[[nodiscard]] AlVal xae_t18_scls_pats(auto scls, auto acc) {
  if (al_is_null(scls)) {
    return al_reverse(acc);
  } else {
    return xae_t18_scls_pats(al_tail(scls), al_cons(al_at_c<0>(al_head(scls)), acc));
  }
}

/// Runtime typed-match detector per Contract Section 4 (record/: arm, nil beside variant, or >=2 data types).
[[nodiscard]] bool xae_t18_typed_match_p(auto cls, auto smap) {
  return xae_t18_scan_top_pats(
    xae_t18_cls_pats(cls, nullptr),
    [=](auto hn) -> AlVal {
      return al_get(smap, al_sym(al_cat("__dvar_dt:", hn)));
    },
    nullptr,
    nullptr
  );
}

/// Static-audit typed-match detector using `tbl`'s `"v:<name>"` variant-to-ADT map.
[[nodiscard]] bool xae_t18_smv_typed_match_p(auto scls, auto tbl) {
  return xae_t18_scan_top_pats(
    xae_t18_scls_pats(scls, nullptr),
    [=](auto hn) -> AlVal {
      const auto v = xae_smv_var(tbl, hn);
      if (al_is_null(v)) {
        return nullptr;
      } else {
        return al_at_c<0>(v);
      }
    },
    nullptr,
    nullptr
  );
}

/// Adds a binder symbol (skipping `_`) to a runtime duplicate-check `seen` map.
// local
[[nodiscard]] AlVal xae_t18_rt_add_binder(auto sym0, auto seen) {
  if (al_is_null(sym0) || al_eq(sym0, al_sym("_"))) {
    return seen;
  } else if (al_has(seen, sym0)) {
    return xae_raise(al_cat("Match error: duplicate pattern variable ", al_str(sym0)));
  } else {
    return al_put(seen, sym0, true);
  }
}

/// Runtime duplicate-variable checker for `(record ...)` patterns.
[[nodiscard]] AlVal xae_t18_pat_dups_rec(auto pat, auto genv, auto seen) {
  const auto smap = xae_genv_structs(genv);
  const auto rec = xae_t18_parse_rec_pat(
    pat,
    false,
    true,
    [=](auto low) -> AlVal {
      return (!(al_is_null(xae_dvar_lookup(al_sym(low), smap))));
    }
  );
  return xae_t18_pat_dups_rec_loop(al_at_c<1>(rec), genv, seen);
}

/// Helper folding runtime duplicate checks across parsed record fields.
// local
[[nodiscard]] AlVal xae_t18_pat_dups_rec_loop(auto fields, auto genv, auto seen) {
  if (al_is_null(fields)) {
    return seen;
  } else {
    const auto f = al_head(fields);
    const auto mode = al_at_c<2>(f);
    const auto sub = al_at_c<3>(f);
    const auto ns = al_if((al_eq(mode, al_sym("pun")) || al_eq(mode, al_sym("dflt"))), [&]() { return xae_t18_rt_add_binder(sub, seen); }, [&]() { return xae_pat_check_dups(sub, genv, seen); });
    return xae_t18_pat_dups_rec_loop(al_tail(fields), genv, ns);
  }
}

/// Runtime `or`-variable collector for `(record ...)` patterns.
[[nodiscard]] AlVal xae_t18_pat_or_vars_rec(auto pat, auto genv, auto acc) {
  const auto smap = xae_genv_structs(genv);
  const auto rec = xae_t18_parse_rec_pat(
    pat,
    false,
    true,
    [=](auto low) -> AlVal {
      return (!(al_is_null(xae_dvar_lookup(al_sym(low), smap))));
    }
  );
  return xae_t18_pat_or_vars_rec_loop(al_at_c<1>(rec), genv, acc);
}

/// Helper collecting bound variables across parsed record fields.
// local
[[nodiscard]] AlVal xae_t18_pat_or_vars_rec_loop(auto fields, auto genv, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    const auto f = al_head(fields);
    const auto mode = al_at_c<2>(f);
    const auto sub = al_at_c<3>(f);
    const auto na = [&]() -> AlVal {
      if (al_eq(mode, al_sym("pun")) || al_eq(mode, al_sym("dflt"))) {
        if (al_is_null(sub) || al_eq(sub, al_sym("_"))) {
          return acc;
        } else {
          return al_put(acc, sub, true);
        }
      } else {
        return xae_pat_or_vars(sub, genv, acc);
      }
    }();
    return xae_t18_pat_or_vars_rec_loop(al_tail(fields), genv, na);
  }
}

/// Runtime validator for record patterns, type patterns, and defaults-inside-or across any pattern tree.
[[nodiscard]] bool xae_t18_validate_pat_rt(auto pat, auto smap, auto tpset, bool in_or) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return true;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return true;
  } else if (xae_t18_ty_pat_p(pat)) {
    const auto pr = xae_t18_parse_ty_pat(pat);
    (void)(xae_t18_rt_type_valid_p(al_tail(pr), smap, tpset));
    return xae_t18_validate_pat_rt(al_head(pr), smap, tpset, in_or);
  } else if (xae_t18_rec_pat_p(pat)) {
    const auto rec = xae_t18_parse_rec_pat(
      pat,
      in_or,
      true,
      [=](auto low) -> AlVal {
        return (!(al_is_null(xae_dvar_lookup(al_sym(low), smap))));
      }
    );
    return xae_t18_validate_rec_subs_rt(al_at_c<1>(rec), smap, tpset, in_or);
  } else if (al_eq(al_head(pat), al_sym("or"))) {
    return xae_t18_validate_pats_rt(al_tail(pat), smap, tpset, true);
  } else {
    return xae_t18_validate_pats_rt(al_tail(pat), smap, tpset, in_or);
  }
}

/// Applies `xae-t18-validate-pat-rt` to each sub-pattern of a list.
// local
[[nodiscard]] bool xae_t18_validate_pats_rt(auto pats, auto smap, auto tpset, bool in_or) {
  if (al_is_pair(pats)) {
    (void)(xae_t18_validate_pat_rt(al_head(pats), smap, tpset, in_or));
    return xae_t18_validate_pats_rt(al_tail(pats), smap, tpset, in_or);
  } else {
    return true;
  }
}

/// Applies `xae-t18-validate-pat-rt` to each `req`/`opt` field sub-pattern of a parsed record pattern.
// local
[[nodiscard]] bool xae_t18_validate_rec_subs_rt(auto fields, auto smap, auto tpset, bool in_or) {
  if (al_is_null(fields)) {
    return true;
  } else {
    const auto f = al_head(fields);
    if (al_eq(al_at_c<2>(f), al_sym("req")) || al_eq(al_at_c<2>(f), al_sym("opt"))) {
      (void)(xae_t18_validate_pat_rt(al_at_c<3>(f), smap, tpset, in_or));
    } else {
      (void)(true);
    }
    return xae_t18_validate_rec_subs_rt(al_tail(fields), smap, tpset, in_or);
  }
}

/// Rejects any record pattern default nested inside an `or` pattern (checked before `or`-distribution strips `or`).
[[nodiscard]] bool xae_t18_chk_no_dflt_in_or(auto pat, bool in_or) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return true;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return true;
  } else if (xae_t18_ty_pat_p(pat)) {
    if (al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
      return xae_t18_chk_no_dflt_in_or(al_head(al_tail(pat)), in_or);
    } else {
      return true;
    }
  } else if (xae_t18_rec_pat_p(pat)) {
    return xae_t18_chk_rec_no_dflt_in_or(al_tail(pat), in_or);
  } else if (al_equal(al_string_downcase(al_str(al_head(pat))), "or")) {
    return xae_t18_chk_list_no_dflt_in_or(al_tail(pat), true);
  } else {
    return xae_t18_chk_list_no_dflt_in_or(al_tail(pat), in_or);
  }
}

/// Helper rejecting defaults inside record fields when `in-or` is true and recursing on sub-patterns.
// local
[[nodiscard]] bool xae_t18_chk_rec_no_dflt_in_or(auto args, bool in_or) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto el = al_head(args);
    if (al_is_pair(el) && al_truthy(xae_proper_list_p(el))) {
      const auto n = xae_proper_list_len_loop(el, int64_t{0});
      if ((n == int64_t{2}) && (!xae_t18_opt_kw_p(al_head(al_tail(el))))) {
        (void)(xae_t18_chk_no_dflt_in_or(al_head(al_tail(el)), in_or));
      } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        (void)(xae_t18_chk_no_dflt_in_or(al_nth(int64_t{2}, el), in_or));
      } else if ((n == int64_t{4}) && xae_t18_opt_kw_p(al_head(al_tail(el))) && in_or) {
        (void)(xae_raise("Match error: record pattern defaults are not allowed inside an or pattern"));
      } else {
        (void)(true);
      }
    } else {
      (void)(true);
    }
    return xae_t18_chk_rec_no_dflt_in_or(al_tail(args), in_or);
  }
}

/// Helper mapping `xae-t18-chk-no-dflt-in-or` over a sub-pattern list.
// local
[[nodiscard]] bool xae_t18_chk_list_no_dflt_in_or(auto ps, bool in_or) {
  if (al_is_pair(ps)) {
    (void)(xae_t18_chk_no_dflt_in_or(al_head(ps), in_or));
    return xae_t18_chk_list_no_dflt_in_or(al_tail(ps), in_or);
  } else {
    return true;
  }
}

/// Static-audit `xae-smv-pt-chk` handler for `(record ...)` and `(: ...)` patterns (with `in-or` tracking).
[[nodiscard]] bool xae_t18_smv_pt_chk_rec(auto pat, auto allow_adt, auto tbl, bool in_or) {
  const auto rec = xae_t18_parse_rec_pat(
    pat,
    in_or,
    al_truthy(allow_adt),
    [=](auto low) -> AlVal {
      return (!(al_is_null(xae_smv_var(tbl, low))));
    }
  );
  return xae_t18_smv_pt_chk_rec_subs(al_at_c<1>(rec), allow_adt, tbl, in_or);
}

/// Recursively checks `req`/`opt` sub-patterns of a parsed record pattern in static audit.
// local
[[nodiscard]] bool xae_t18_smv_pt_chk_rec_subs(auto fields, auto allow_adt, auto tbl, bool in_or) {
  if (al_is_null(fields)) {
    return true;
  } else {
    const auto f = al_head(fields);
    if (al_eq(al_at_c<2>(f), al_sym("req")) || al_eq(al_at_c<2>(f), al_sym("opt"))) {
      (void)(xae_t18_smv_pt_chk_or(al_at_c<3>(f), allow_adt, tbl, in_or));
    } else {
      (void)(true);
    }
    return xae_t18_smv_pt_chk_rec_subs(al_tail(fields), allow_adt, tbl, in_or);
  }
}

/// Static-audit `xae-smv-pt-chk` handler for `(: p T)` patterns.
[[nodiscard]] bool xae_t18_smv_pt_chk_ty(auto pat, auto allow_adt, auto tbl, bool in_or) {
  const auto pr = xae_t18_parse_ty_pat(pat);
  const auto fntps = al_map_get_or(tbl, " fntps", AlMap{});
  (void)(xae_t18_smv_type_valid_p(al_tail(pr), tbl, fntps));
  return xae_t18_smv_pt_chk_or(al_head(pr), allow_adt, tbl, in_or);
}

/// In-or-aware static pattern checker delegating back to `xae-smv-pt-chk` outside `or` contexts.
[[nodiscard]] bool xae_t18_smv_pt_chk_or(auto pat, auto allow_adt, auto tbl, bool in_or) {
  if (!in_or) {
    return al_truthy(xae_smv_pt_chk(pat, allow_adt, tbl));
  } else if (!al_is_pair(pat)) {
    return al_truthy(xae_smv_pt_chk(pat, allow_adt, tbl));
  } else if (!al_is_sym(al_head(pat))) {
    return al_truthy(xae_raise("match: invalid pattern"));
  } else {
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return true;
    } else if (al_equal(hn, "record")) {
      return xae_t18_smv_pt_chk_rec(pat, allow_adt, tbl, true);
    } else if (al_equal(hn, ":")) {
      return xae_t18_smv_pt_chk_ty(pat, allow_adt, tbl, true);
    } else if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "or")) {
      return xae_t18_smv_pt_chk_or_list(al_tail(pat), allow_adt, tbl, true);
    } else if (al_equal(hn, "cons")) {
      if (xae_proper_list_len_loop(al_tail(pat), int64_t{0}) == int64_t{2}) {
        return xae_t18_smv_pt_chk_or_list(al_tail(pat), allow_adt, tbl, true);
      } else {
        return al_truthy(xae_raise("match: cons pattern expects 2 args"));
      }
    } else if (!(al_is_null(al_get(tbl, al_cat("s:", hn))))) {
      if (xae_proper_list_len_loop(al_tail(pat), int64_t{0}) == al_get(tbl, al_cat("s:", hn))) {
        return xae_t18_smv_pt_chk_or_list(al_tail(pat), allow_adt, tbl, true);
      } else {
        return al_truthy(xae_raise(al_cat("match: wrong arity for struct ", hn)));
      }
    } else {
      const auto v = xae_smv_var(tbl, hn);
      if (al_is_null(v)) {
        return al_truthy(xae_raise(al_cat("match: unknown pattern head: ", hn)));
      } else {
        (void)(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(al_tail(pat), int64_t{0})));
        return xae_t18_smv_pt_chk_or_list(al_tail(pat), allow_adt, tbl, true);
      }
    }
  }
}

/// Maps `xae-t18-smv-pt-chk-or` across a sub-pattern list.
[[nodiscard]] bool xae_t18_smv_pt_chk_or_list(auto xs, auto allow_adt, auto tbl, bool in_or) {
  if (al_is_pair(xs)) {
    (void)(xae_t18_smv_pt_chk_or(al_head(xs), allow_adt, tbl, in_or));
    return xae_t18_smv_pt_chk_or_list(al_tail(xs), allow_adt, tbl, in_or);
  } else {
    return true;
  }
}

/// Extracts binders and sub-patterns from raw record pattern args leniently (syntax errors checked by pt-chk).
[[nodiscard]] AlVal xae_t18_rec_extract_items(auto args, auto binders_acc, auto subpats_acc) {
  if (!al_is_pair(args)) {
    return al_cons(al_reverse(binders_acc), al_reverse(subpats_acc));
  } else {
    const auto el = al_head(args);
    if (al_is_pair(el) && al_truthy(xae_proper_list_p(el))) {
      const auto n = xae_proper_list_len_loop(el, int64_t{0});
      const auto k = al_head(el);
      if ((n == int64_t{1}) &&
        al_is_sym(k) &&
        (!al_is_null(k)) &&
        al_truthy(xae_t15_kw_sym_p(al_string_downcase(al_str(k))))) {
        const auto ks = al_str(k);
        const auto bstr = al_sub(ks, int64_t{1}, al_len(ks));
        const auto blow = al_string_downcase(bstr);
        if (al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil")) {
          return xae_t18_rec_extract_items(al_tail(args), binders_acc, subpats_acc);
        } else {
          return xae_t18_rec_extract_items(
            al_tail(args),
            al_cons(al_sym(bstr), binders_acc),
            subpats_acc
          );
        }
      } else if ((n == int64_t{2}) && (!xae_t18_opt_kw_p(al_head(al_tail(el))))) {
        return xae_t18_rec_extract_items(
          al_tail(args),
          binders_acc,
          al_cons(al_head(al_tail(el)), subpats_acc)
        );
      } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        return xae_t18_rec_extract_items(
          al_tail(args),
          binders_acc,
          al_cons(al_nth(int64_t{2}, el), subpats_acc)
        );
      } else if ((n == int64_t{4}) &&
        xae_t18_opt_kw_p(al_head(al_tail(el))) &&
        al_is_sym(al_nth(int64_t{2}, el)) &&
        (!(al_is_null(al_nth(int64_t{2}, el))))) {
        const auto bx = al_nth(int64_t{2}, el);
        const auto blow = al_string_downcase(al_str(bx));
        if (al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil")) {
          return xae_t18_rec_extract_items(al_tail(args), binders_acc, subpats_acc);
        } else {
          return xae_t18_rec_extract_items(al_tail(args), al_cons(bx, binders_acc), subpats_acc);
        }
      } else {
        return xae_t18_rec_extract_items(al_tail(args), binders_acc, subpats_acc);
      }
    } else {
      return xae_t18_rec_extract_items(al_tail(args), binders_acc, subpats_acc);
    }
  }
}

/// Adds extracted record-pattern binders (puns and default binders) into a duplicate-check `seen` set.
[[nodiscard]] AlVal xae_t18_smv_add_binders_dup(auto bs, auto seen) {
  if (al_is_null(bs)) {
    return seen;
  } else {
    const auto low = al_string_downcase(al_str(al_head(bs)));
    if (al_has(seen, low)) {
      return xae_raise(al_cat("Match error: duplicate pattern variable ", al_str(al_head(bs))));
    } else {
      return xae_t18_smv_add_binders_dup(al_tail(bs), al_put(seen, low, true));
    }
  }
}

/// Adds extracted record-pattern binders into a lowercase string set without duplicate errors.
[[nodiscard]] AlVal xae_t18_add_binders_set(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xae_t18_add_binders_set(
      al_tail(bs),
      al_put(acc, al_string_downcase(al_str(al_head(bs))), true)
    );
  }
}

/// Walks default expressions inside any record pattern nested in `pat`, invoking `walk-fn` on each default.
[[nodiscard]] bool xae_t18_walk_pat_dflts(auto pat, auto walk_fn) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return true;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return true;
  } else if (xae_t18_ty_pat_p(pat)) {
    if (al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
      return xae_t18_walk_pat_dflts(al_head(al_tail(pat)), walk_fn);
    } else {
      return true;
    }
  } else if (xae_t18_rec_pat_p(pat)) {
    return xae_t18_walk_rec_dflts_loop(al_tail(pat), walk_fn);
  } else {
    return xae_t18_walk_pats_dflts_loop(al_tail(pat), walk_fn);
  }
}

/// Helper walking record field patterns for default expressions and nested sub-pattern defaults.
// local
[[nodiscard]] bool xae_t18_walk_rec_dflts_loop(auto args, auto walk_fn) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto el = al_head(args);
    if (al_is_pair(el) && al_truthy(xae_proper_list_p(el))) {
      const auto n = xae_proper_list_len_loop(el, int64_t{0});
      if (n == int64_t{2}) {
        (void)(xae_t18_walk_pat_dflts(al_head(al_tail(el)), walk_fn));
      } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        (void)(xae_t18_walk_pat_dflts(al_nth(int64_t{2}, el), walk_fn));
      } else if ((n == int64_t{4}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        (void)(walk_fn(al_nth(int64_t{3}, el)));
      } else {
        (void)(true);
      }
    } else {
      (void)(true);
    }
    return xae_t18_walk_rec_dflts_loop(al_tail(args), walk_fn);
  }
}

/// Helper walking a list of sub-patterns for nested record defaults.
// local
[[nodiscard]] bool xae_t18_walk_pats_dflts_loop(auto ps, auto walk_fn) {
  if (al_is_pair(ps)) {
    (void)(xae_t18_walk_pat_dflts(al_head(ps), walk_fn));
    return xae_t18_walk_pats_dflts_loop(al_tail(ps), walk_fn);
  } else {
    return true;
  }
}

/// Walks default expressions across all match clauses (called from SMV, prevalidation, and type validation).
[[nodiscard]] bool xae_t18_walk_cls_dflts(auto cls, auto walk_fn) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_t18_walk_pat_dflts(al_head(al_head(cls)), walk_fn));
    } else {
      (void)(true);
    }
    return xae_t18_walk_cls_dflts(al_tail(cls), walk_fn);
  }
}

/// Validates and parses one multi-binding entry `(x e)` or `((x T) e)` into `#(x raw-ty init)`.
// local
[[nodiscard]] AlVal xae_t18_parse_one_some_bnd(auto b, std::string hn) {
  const auto n = al_if(al_is_pair(b), [&]() { return xae_proper_list_len_loop(b, int64_t{0}); }, [&]() { return int64_t{-1}; });
  if (!(n == int64_t{2})) {
    return xae_raise(al_cat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
  } else {
    const auto lhs = al_head(b);
    const auto init = al_head(al_tail(b));
    if (xae_t18_valid_var_sym_p(lhs)) {
      return std::vector<AlVal>{lhs, nullptr, init};
    } else if (al_is_pair(lhs) &&
      (xae_proper_list_len_loop(lhs, int64_t{0}) == int64_t{2}) &&
      xae_t18_valid_var_sym_p(al_head(lhs))) {
      return std::vector<AlVal>{al_head(lhs), al_head(al_tail(lhs)), init};
    } else {
      return xae_raise(al_cat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
    }
  }
}

/// Parses a multi-binding list `((x e) ...)` of `if-some`/`when-some`.
// local
[[nodiscard]] AlVal xae_t18_parse_some_bnds_list(auto bnds, std::string hn, auto acc) {
  if (al_is_null(bnds)) {
    return al_reverse(acc);
  } else {
    return xae_t18_parse_some_bnds_list(
      al_tail(bnds),
      hn,
      al_cons(xae_t18_parse_one_some_bnd(al_head(bnds), hn), acc)
    );
  }
}

/// Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into `#(bnds then/body has-else else)`.
[[nodiscard]] AlVal xae_t18_parse_some(std::string hn, auto args) {
  const auto n = xae_proper_list_len_loop(args, int64_t{0});
  const auto is_if = al_equal(hn, "if-some");
  if (n < int64_t{2}) {
    return xae_raise(al_cat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
  } else if (al_truthy(is_if) && (n > int64_t{3})) {
    return xae_raise("if-some: expected at most 1 else expression");
  } else {
    const auto bnds = al_head(args);
    if ((!al_is_pair(bnds)) || (!al_truthy(xae_proper_list_p(bnds)))) {
      return xae_raise(al_cat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
    } else {
      const auto pb = [&]() -> AlVal {
        if (al_is_sym(al_head(bnds))) {
          if ((xae_proper_list_len_loop(bnds, int64_t{0}) == int64_t{2}) &&
            xae_t18_valid_var_sym_p(al_head(bnds))) {
            return al_list(std::vector<AlVal>{al_head(bnds), nullptr, al_head(al_tail(bnds))});
          } else {
            return xae_raise(al_cat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
          }
        } else if (al_is_pair(al_head(bnds))) {
          return xae_t18_parse_some_bnds_list(bnds, hn, nullptr);
        } else {
          return xae_raise(al_cat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
        }
      }();
      if (al_truthy(is_if)) {
        return std::vector<AlVal>{
          pb,
          al_head(al_tail(args)),
          (n == int64_t{3}),
          al_if((n == int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
        };
      } else {
        return std::vector<AlVal>{pb, al_tail(args), nullptr, nullptr};
      }
    }
  }
}

/// Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into `#(pat e then/body has-else else)`.
[[nodiscard]] AlVal xae_t18_parse_ifmatch(std::string hn, auto args) {
  const auto n = xae_proper_list_len_loop(args, int64_t{0});
  const auto is_if = al_equal(hn, "if-match");
  if (al_truthy(is_if) && ((n < int64_t{3}) || (n > int64_t{4}))) {
    return xae_raise("if-match: expected (if-match pattern expr then [else])");
  } else if ((!al_truthy(is_if)) && (n < int64_t{3})) {
    return xae_raise("when-match: expected (when-match pattern expr body ...)");
  } else if (al_truthy(is_if)) {
    return std::vector<AlVal>{
      al_head(args),
      al_head(al_tail(args)),
      al_nth(int64_t{2}, args),
      (n == int64_t{4}),
      al_if((n == int64_t{4}), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return nullptr; }),
    };
  } else {
    return std::vector<AlVal>{
      al_head(args),
      al_head(al_tail(args)),
      al_tail(al_tail(args)),
      nullptr,
      nullptr,
    };
  }
}

/// Evaluates sequential `if-some`/`when-some` bindings, short-circuiting to `else` (or nil) on the first nil.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18_eval_some_loop(auto bnds, auto cur_lenv, auto base_lenv, auto genv, bool is_if, auto body, bool has_else, auto else_e, int64_t d) {
  if (al_is_null(bnds)) {
    const auto mg = [&]() -> AlVal {
      if ((xae_genv_hot_redef(genv) == int64_t{0}) &&
        al_truthy(xae_lenv_has_hot_bi_p(cur_lenv, base_lenv))) {
        return al_put(genv, int64_t{16}, int64_t{1});
      } else {
        return genv;
      }
    }();
    if (is_if) {
      return xae_eval_raw_d(body, cur_lenv, mg, d);
    } else {
      return xae_eval_seq_d(body, cur_lenv, mg, d);
    }
  } else {
    const auto b = al_head(bnds);
    const auto var = al_at_c<0>(b);
    const auto rawt = al_at_c<1>(b);
    const auto init = al_at_c<2>(b);
    const auto [v, ng] = xae_eval_nt_d(init, cur_lenv, genv, d);
    if (al_is_null(v)) {
      if (is_if && has_else) {
        return xae_eval_raw_d(else_e, base_lenv, ng, d);
      } else {
        return std::make_tuple(nullptr, ng);
      }
    } else {
      const auto nl = al_cons(al_cons(var, v), cur_lenv);
      const auto ng2 = al_if(((xae_genv_hot_redef(ng) == int64_t{0}) && al_truthy(xae_hot_bi_p(var))), [&]() { return al_put(ng, int64_t{16}, int64_t{1}); }, [&]() { return ng; });
      if (al_is_null(rawt)) {
        return xae_t18_eval_some_loop(
          al_tail(bnds),
          nl,
          base_lenv,
          ng2,
          is_if,
          body,
          has_else,
          else_e,
          d
        );
      } else {
        const auto [_ok, ng3] = xae_t12_check_typed_binder(
          al_list(var, rawt),
          nl,
          ng2,
          (is_if ? "if-some" : "when-some")
        );
        return xae_t18_eval_some_loop(
          al_tail(bnds),
          nl,
          base_lenv,
          ng3,
          is_if,
          body,
          has_else,
          else_e,
          d
        );
      }
    }
  }
}

/// Evaluates `(if-some ...)` or `(when-some ...)` in tail position.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_t18_eval_some_d(std::string hn, auto args, auto lenv, auto genv, int64_t d) {
  const auto sp = xae_t18_parse_some(hn, args);
  return xae_t18_eval_some_loop(
    al_at_c<0>(sp),
    lenv,
    lenv,
    genv,
    al_equal(hn, "if-some"),
    al_at_c<1>(sp),
    al_truthy(al_at_c<2>(sp)),
    al_at_c<3>(sp),
    d
  );
}

/// Evaluates `(if-match ...)` or `(when-match ...)` in tail position with two-phase record defaults.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t18_eval_ifmatch_d(std::string hn, auto args, auto lenv, auto genv, int64_t d) {
  const auto sp = xae_t18_parse_ifmatch(hn, args);
  const auto npat = xae_norm_top_pat(al_at_c<0>(sp), nullptr);
  const auto is_if = al_equal(hn, "if-match");
  const auto smap = xae_genv_structs(genv);
  const auto tpset = xae_t18_lenv_tpset(lenv);
  (void)(xae_pat_check_dups(npat, genv, AlMap{}));
  (void)(xae_pat_check_ors(npat, genv));
  (void)(xae_t18_validate_pat_rt(npat, smap, tpset, false));
  const auto [scrut, ng1] = xae_eval_nt_d(al_at_c<1>(sp), lenv, genv, d);
  const auto res = xae_match_pat(npat, scrut, lenv, ng1);
  if (al_is_null(res)) {
    if (al_truthy(is_if) && al_truthy(al_at_c<3>(sp))) {
      return xae_eval_raw_d(al_at_c<4>(sp), lenv, ng1, d);
    } else {
      return std::make_tuple(nullptr, ng1);
    }
  } else {
    const auto [alenv, ng2] = xae_t18_finish_arm_d(al_tail(res), lenv, ng1, d);
    const auto mg = al_if(((xae_genv_hot_redef(ng2) == int64_t{0}) && al_truthy(xae_lenv_has_hot_bi_p(alenv, lenv))), [&]() { return al_put(ng2, int64_t{16}, int64_t{1}); }, [&]() { return ng2; });
    if (al_truthy(is_if)) {
      return xae_eval_raw_d(al_at_c<2>(sp), alenv, mg, d);
    } else {
      return xae_eval_seq_d(al_at_c<2>(sp), alenv, mg, d);
    }
  }
}

/// Validates `if-some`/`when-some` bindings and bodies in `xae-smv-walk`.
[[nodiscard]] bool xae_t18_smv_walk_some(std::string hn, auto args, auto ctx) {
  const auto sp = xae_t18_parse_some(hn, args);
  (void)(xae_t18_smv_walk_some_bnds(al_at_c<0>(sp), ctx));
  if (al_equal(hn, "if-some")) {
    (void)(xae_smv_walk(al_at_c<1>(sp), ctx));
    if (al_truthy(al_at_c<2>(sp))) {
      return al_truthy(xae_smv_walk(al_at_c<3>(sp), ctx));
    } else {
      return true;
    }
  } else {
    return al_truthy(xae_smv_walk_list(al_at_c<1>(sp), ctx));
  }
}

/// Walks initializers of parsed `if-some`/`when-some` bindings in `xae-smv-walk`.
// local
[[nodiscard]] bool xae_t18_smv_walk_some_bnds(auto bnds, auto ctx) {
  if (al_is_null(bnds)) {
    return true;
  } else {
    (void)(xae_smv_walk(al_at_c<2>(al_head(bnds)), ctx));
    return xae_t18_smv_walk_some_bnds(al_tail(bnds), ctx);
  }
}

/// Validates `if-match`/`when-match` expressions and patterns in `xae-smv-walk`.
[[nodiscard]] bool xae_t18_smv_walk_ifmatch(std::string hn, auto args, auto ctx) {
  const auto sp = xae_t18_parse_ifmatch(hn, args);
  const auto npat = xae_norm_top_pat(al_at_c<0>(sp), nullptr);
  const auto tbl = al_put(al_at_c<0>(ctx), " fntps", al_at_c<1>(ctx));
  const auto allow_adt = xae_smv_any_adt_pat(al_list(npat), tbl);
  (void)(xae_smv_walk(al_at_c<1>(sp), ctx));
  (void)(xae_t18_walk_pat_dflts(
    npat,
    [=](auto e) -> AlVal {
      return xae_smv_walk(e, ctx);
    }
  ));
  if (al_equal(hn, "if-match")) {
    (void)(xae_smv_walk(al_at_c<2>(sp), ctx));
    if (al_truthy(al_at_c<3>(sp))) {
      (void)(xae_smv_walk(al_at_c<4>(sp), ctx));
    } else {
      (void)(true);
    }
  } else {
    (void)(xae_smv_walk_list(al_at_c<2>(sp), ctx));
  }
  (void)(xae_smv_dup_loop(
    al_list(npat),
    AlMap{},
    nullptr,
    allow_adt,
    tbl,
    int64_t{1},
    int64_t{0},
    int64_t{0}
  ));
  (void)(xae_smv_check_or_vars(npat, allow_adt, tbl));
  return al_truthy(xae_smv_arm_chk(npat, allow_adt, tbl));
}

/// Collects binder names from `if-some`/`when-some` for `xae-smv-binders`.
[[nodiscard]] AlVal xae_t18_smv_some_binders(auto args, auto acc) {
  if (al_is_pair(args) && al_is_pair(al_head(args))) {
    const auto bnds = al_head(args);
    if (al_is_sym(al_head(bnds))) {
      return al_put(acc, al_string_downcase(al_str(al_head(bnds))), true);
    } else {
      return xae_smv_bnd_names(bnds, acc);
    }
  } else {
    return acc;
  }
}

/// Prevalidates `if-some`/`when-some` bindings and bodies for forbidden symbols.
[[nodiscard]] bool xae_t18_pv_some(std::string hn, auto args) {
  const auto sp = xae_t18_parse_some(hn, args);
  (void)(xae_t18_pv_some_bnds(al_at_c<0>(sp)));
  if (al_equal(hn, "if-some")) {
    (void)(xae_pv_expr(al_at_c<1>(sp), nullptr));
    if (al_truthy(al_at_c<2>(sp))) {
      return al_truthy(xae_pv_expr(al_at_c<3>(sp), nullptr));
    } else {
      return true;
    }
  } else {
    return al_truthy(xae_pv_exprs(al_at_c<1>(sp), nullptr));
  }
}

/// Checks forbidden binder names and initializer expressions in `if-some`/`when-some`.
// local
[[nodiscard]] bool xae_t18_pv_some_bnds(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    const auto v = al_at_c<0>(b);
    if (al_truthy(xae_pv_bad_bind_p(al_str(v), true))) {
      (void)(xae_pv_forbid(al_str(v)));
    } else {
      (void)(true);
    }
    if (!al_is_null(al_at_c<1>(b))) {
      (void)(xae_pv_decl(al_at_c<1>(b)));
    } else {
      (void)(true);
    }
    (void)(xae_pv_expr(al_at_c<2>(b), nullptr));
    return xae_t18_pv_some_bnds(al_tail(bnds));
  }
}

/// Prevalidates `if-match`/`when-match` expressions and record defaults (leaving patterns unwalked as calls).
[[nodiscard]] bool xae_t18_pv_ifmatch(std::string hn, auto args) {
  const auto sp = xae_t18_parse_ifmatch(hn, args);
  (void)(xae_pv_expr(al_at_c<1>(sp), nullptr));
  (void)(xae_t18_walk_pat_dflts(
    al_at_c<0>(sp),
    [=](auto e) -> AlVal {
      return xae_pv_expr(e, nullptr);
    }
  ));
  if (al_equal(hn, "if-match")) {
    (void)(xae_pv_expr(al_at_c<2>(sp), nullptr));
    if (al_truthy(al_at_c<3>(sp))) {
      return al_truthy(xae_pv_expr(al_at_c<4>(sp), nullptr));
    } else {
      return true;
    }
  } else {
    return al_truthy(xae_pv_exprs(al_at_c<2>(sp), nullptr));
  }
}

/// Validates type annotations in `if-some`/`when-some` (typed binders and sub-expressions).
[[nodiscard]] bool xae_t18_validate_some_types(std::string hn, auto args, auto smap, auto tpset, auto effset) {
  const auto sp = xae_t18_parse_some(hn, args);
  (void)(xae_t18_validate_some_bnds_types(al_at_c<0>(sp), smap, tpset, effset));
  if (al_equal(hn, "if-some")) {
    (void)(xae_validate_expr_types(al_at_c<1>(sp), smap, tpset, effset));
    if (al_truthy(al_at_c<2>(sp))) {
      return al_truthy(xae_validate_expr_types(al_at_c<3>(sp), smap, tpset, effset));
    } else {
      return true;
    }
  } else {
    return al_truthy(xae_validate_exprs_types(al_at_c<1>(sp), smap, tpset, effset));
  }
}

/// Validates optional type annotations and initializers of `if-some`/`when-some` bindings.
// local
[[nodiscard]] bool xae_t18_validate_some_bnds_types(auto bnds, auto smap, auto tpset, auto effset) {
  if (al_is_null(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    if (!al_is_null(al_at_c<1>(b))) {
      (void)(xae_chk_not_values_type(xae_validate_and_expand_type(al_at_c<1>(b), smap, tpset, effset)));
    } else {
      (void)(true);
    }
    (void)(xae_validate_expr_types(al_at_c<2>(b), smap, tpset, effset));
    return xae_t18_validate_some_bnds_types(al_tail(bnds), smap, tpset, effset);
  }
}

/// Validates type annotations in `if-match`/`when-match` expressions and pattern defaults.
[[nodiscard]] bool xae_t18_validate_ifmatch_types(std::string hn, auto args, auto smap, auto tpset, auto effset) {
  const auto sp = xae_t18_parse_ifmatch(hn, args);
  (void)(xae_validate_expr_types(al_at_c<1>(sp), smap, tpset, effset));
  (void)(xae_t18_walk_pat_dflts(
    al_at_c<0>(sp),
    [=](auto e) -> AlVal {
      return xae_validate_expr_types(e, smap, tpset, effset);
    }
  ));
  if (al_equal(hn, "if-match")) {
    (void)(xae_validate_expr_types(al_at_c<2>(sp), smap, tpset, effset));
    if (al_truthy(al_at_c<3>(sp))) {
      return al_truthy(xae_validate_expr_types(al_at_c<4>(sp), smap, tpset, effset));
    } else {
      return true;
    }
  } else {
    return al_truthy(xae_validate_exprs_types(al_at_c<2>(sp), smap, tpset, effset));
  }
}

/// Module-rewrites a `(record ...)` pattern: qualifies defaults in enclosing `base-lex`, leaves keys literal, binds puns/vars.
[[nodiscard]] AlVal xae_t18_mod_rw_rec_pat(auto args, auto base_lex, auto env, auto pvars, auto acc) {
  if (!al_is_pair(args)) {
    return al_cons(al_reverse(acc), pvars);
  } else {
    const auto el = al_head(args);
    if (al_is_pair(el) && al_truthy(xae_proper_list_p(el))) {
      const auto n = xae_proper_list_len_loop(el, int64_t{0});
      const auto k = al_head(el);
      if ((n == int64_t{1}) &&
        al_is_sym(k) &&
        (!al_is_null(k)) &&
        al_truthy(xae_t15_kw_sym_p(al_string_downcase(al_str(k))))) {
        const auto ks = al_str(k);
        const auto blow = al_string_downcase(al_sub(ks, int64_t{1}, al_len(ks)));
        return xae_t18_mod_rw_rec_pat(
          al_tail(args),
          base_lex,
          env,
          al_if((al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil")), [&]() { return pvars; }, [&]() { return al_put(pvars, blow, true); }),
          al_cons(el, acc)
        );
      } else if ((n == int64_t{2}) && (!xae_t18_opt_kw_p(al_head(al_tail(el))))) {
        const auto r1 = xae_mod_subpat_eval(al_head(al_tail(el)), nullptr, env, pvars, base_lex);
        return xae_t18_mod_rw_rec_pat(
          al_tail(args),
          base_lex,
          env,
          al_tail(r1),
          al_cons(al_list(k, al_head(r1)), acc)
        );
      } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        const auto r1 = xae_mod_subpat_eval(al_nth(int64_t{2}, el), nullptr, env, pvars, base_lex);
        return xae_t18_mod_rw_rec_pat(
          al_tail(args),
          base_lex,
          env,
          al_tail(r1),
          al_cons(al_list(k, al_head(al_tail(el)), al_head(r1)), acc)
        );
      } else if ((n == int64_t{4}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        const auto bx = al_nth(int64_t{2}, el);
        const auto ndflt = xae_mod_rw_expr(al_nth(int64_t{3}, el), base_lex, env);
        const auto np = [&]() -> AlVal {
          if (al_is_sym(bx) && (!al_is_null(bx))) {
            const auto blow = al_string_downcase(al_str(bx));
            if (al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil")) {
              return pvars;
            } else {
              return al_put(pvars, blow, true);
            }
          } else {
            return pvars;
          }
        }();
        return xae_t18_mod_rw_rec_pat(
          al_tail(args),
          base_lex,
          env,
          np,
          al_cons(al_list(k, al_head(al_tail(el)), bx, ndflt), acc)
        );
      } else {
        return xae_t18_mod_rw_rec_pat(al_tail(args), base_lex, env, pvars, al_cons(el, acc));
      }
    } else {
      return xae_t18_mod_rw_rec_pat(al_tail(args), base_lex, env, pvars, al_cons(el, acc));
    }
  }
}

/// Module-rewrites `if-some`/`when-some` bindings sequentially and scopes binders over then/body only (not else).
[[nodiscard]] AlVal xae_t18_mod_rw_some(auto hd, std::string hn, auto args, auto lex, auto env) {
  const auto bnds = al_head(args);
  const auto is_if = al_equal(hn, "if-some");
  if (!(al_is_pair(bnds) && al_truthy(xae_proper_list_p(bnds)))) {
    return al_cons(hd, xae_mod_rw_exprs(args, lex, env));
  } else if (al_is_sym(al_head(bnds))) {
    if (xae_proper_list_len_loop(bnds, int64_t{0}) == int64_t{2}) {
      const auto ne = xae_mod_rw_expr(al_head(al_tail(bnds)), lex, env);
      const auto nlex = al_put(lex, al_string_downcase(al_str(al_head(bnds))), true);
      const auto nb = al_list(al_head(bnds), ne);
      if (al_truthy(is_if)) {
        const auto nt = xae_mod_rw_expr(al_head(al_tail(args)), nlex, env);
        if (al_is_pair(al_tail(al_tail(args)))) {
          return al_list(hd, nb, nt, xae_mod_rw_expr(al_nth(int64_t{2}, args), lex, env));
        } else {
          return al_list(hd, nb, nt);
        }
      } else {
        return al_cons(hd, al_cons(nb, xae_mod_rw_exprs(al_tail(args), nlex, env)));
      }
    } else {
      return al_cons(hd, xae_mod_rw_exprs(args, lex, env));
    }
  } else {
    const auto br = xae_mod_rw_let_bnds(bnds, lex, lex, true, env, nullptr);
    const auto rbnds = al_head(br);
    const auto blex = al_tail(br);
    if (al_truthy(is_if)) {
      const auto nt = xae_mod_rw_expr(al_head(al_tail(args)), blex, env);
      if (al_is_pair(al_tail(al_tail(args)))) {
        return al_list(hd, rbnds, nt, xae_mod_rw_expr(al_nth(int64_t{2}, args), lex, env));
      } else {
        return al_list(hd, rbnds, nt);
      }
    } else {
      return al_cons(hd, al_cons(rbnds, xae_mod_rw_exprs(al_tail(args), blex, env)));
    }
  }
}

/// Module-rewrites `if-match`/`when-match` (pat binders scope over then/body only, never else).
[[nodiscard]] AlVal xae_t18_mod_rw_ifmatch(auto hd, std::string hn, auto args, auto lex, auto env) {
  const auto is_if = al_equal(hn, "if-match");
  const auto pr = xae_mod_pat_eval(al_head(args), nullptr, env, lex);
  const auto npat = al_head(pr);
  const auto clex = al_tail(pr);
  const auto ne = xae_mod_rw_expr(al_head(al_tail(args)), lex, env);
  if (al_truthy(is_if)) {
    const auto nt = xae_mod_rw_expr(al_nth(int64_t{2}, args), clex, env);
    if (al_is_pair(al_tail(al_tail(al_tail(args))))) {
      return al_list(hd, npat, ne, nt, xae_mod_rw_expr(al_nth(int64_t{3}, args), lex, env));
    } else {
      return al_list(hd, npat, ne, nt);
    }
  } else {
    return al_cons(hd, al_cons(npat, al_cons(ne, xae_mod_rw_exprs(al_tail(al_tail(args)), clex, env))));
  }
}

/// Macro-expands record pattern defaults in `pat` under enclosing `lex` without touching keys or types.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18_mac_exp_pat(auto pat, auto mmap, auto lex, auto mid, auto tot, auto menv) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return std::make_tuple(pat, mid, tot);
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return std::make_tuple(pat, mid, tot);
  } else if (xae_t18_ty_pat_p(pat)) {
    if (al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
      const auto [np, m1, t1] = xae_t18_mac_exp_pat(al_head(al_tail(pat)), mmap, lex, mid, tot, menv);
      return std::make_tuple(al_cons(al_head(pat), al_cons(np, al_tail(al_tail(pat)))), m1, t1);
    } else {
      return std::make_tuple(pat, mid, tot);
    }
  } else if (xae_t18_rec_pat_p(pat)) {
    const auto [nf, m1, t1] = xae_t18_mac_exp_rec_args(al_tail(pat), mmap, lex, mid, tot, menv, nullptr);
    return std::make_tuple(al_cons(al_head(pat), nf), m1, t1);
  } else {
    const auto [ns, m1, t1] = xae_t18_mac_exp_pat_list(al_tail(pat), mmap, lex, mid, tot, menv, nullptr);
    return std::make_tuple(al_cons(al_head(pat), ns), m1, t1);
  }
}

/// Helper macro-expanding record field sub-patterns and default expressions.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18_mac_exp_rec_args(auto args, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(args)) {
    return std::make_tuple(al_reverse(acc), mid, tot);
  } else {
    const auto el = al_head(args);
    if (al_is_pair(el) && al_truthy(xae_proper_list_p(el))) {
      const auto n = xae_proper_list_len_loop(el, int64_t{0});
      if ((n == int64_t{2}) && (!xae_t18_opt_kw_p(al_head(al_tail(el))))) {
        const auto [np, m1, t1] = xae_t18_mac_exp_pat(al_head(al_tail(el)), mmap, lex, mid, tot, menv);
        return xae_t18_mac_exp_rec_args(
          al_tail(args),
          mmap,
          lex,
          m1,
          t1,
          menv,
          al_cons(al_list(al_head(el), np), acc)
        );
      } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        const auto [np, m1, t1] = xae_t18_mac_exp_pat(al_nth(int64_t{2}, el), mmap, lex, mid, tot, menv);
        return xae_t18_mac_exp_rec_args(
          al_tail(args),
          mmap,
          lex,
          m1,
          t1,
          menv,
          al_cons(al_list(al_head(el), al_head(al_tail(el)), np), acc)
        );
      } else if ((n == int64_t{4}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        const auto [nd, m1, t1] = xae_mac_exp_expr(al_nth(int64_t{3}, el), mmap, lex, int64_t{0}, mid, tot, menv);
        return xae_t18_mac_exp_rec_args(
          al_tail(args),
          mmap,
          lex,
          m1,
          t1,
          menv,
          al_cons(al_list(al_head(el), al_head(al_tail(el)), al_nth(int64_t{2}, el), nd), acc)
        );
      } else {
        return xae_t18_mac_exp_rec_args(al_tail(args), mmap, lex, mid, tot, menv, al_cons(el, acc));
      }
    } else {
      return xae_t18_mac_exp_rec_args(al_tail(args), mmap, lex, mid, tot, menv, al_cons(el, acc));
    }
  }
}

/// Helper macro-expanding a list of sub-patterns.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18_mac_exp_pat_list(auto ps, auto mmap, auto lex, auto mid, auto tot, auto menv, auto acc) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(al_reverse(acc), mid, tot);
  } else {
    const auto [np, m1, t1] = xae_t18_mac_exp_pat(al_head(ps), mmap, lex, mid, tot, menv);
    return xae_t18_mac_exp_pat_list(al_tail(ps), mmap, lex, m1, t1, menv, al_cons(np, acc));
  }
}

/// Macro-expands `if-some`/`when-some` bindings and branches with proper sequential lexical shadowing.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18_mac_exp_some(auto hd, std::string hn, auto args, auto mmap, auto lex, auto mid, auto tot, auto menv) {
  const auto bnds = al_head(args);
  const auto is_if = al_equal(hn, "if-some");
  if (!(al_is_pair(bnds) && al_truthy(xae_proper_list_p(bnds)))) {
    const auto [na, m1, t1] = xae_mac_exp_list(args, mmap, lex, mid, tot, menv, nullptr);
    return std::make_tuple(al_cons(hd, na), m1, t1);
  } else if (al_is_sym(al_head(bnds)) && (xae_proper_list_len_loop(bnds, int64_t{0}) == int64_t{2})) {
    const auto [ne, m1, t1] = xae_mac_exp_expr(al_head(al_tail(bnds)), mmap, lex, int64_t{0}, mid, tot, menv);
    const auto nlex = al_put(lex, al_string_downcase(al_str(al_head(bnds))), true);
    const auto nb = al_list(al_head(bnds), ne);
    if (al_truthy(is_if)) {
      const auto [nt, m2, t2] = xae_mac_exp_expr(al_head(al_tail(args)), mmap, nlex, int64_t{0}, m1, t1, menv);
      if (al_is_pair(al_tail(al_tail(args)))) {
        const auto [nel, m3, t3] = xae_mac_exp_expr(al_nth(int64_t{2}, args), mmap, lex, int64_t{0}, m2, t2, menv);
        return std::make_tuple(al_list(hd, nb, nt, nel), m3, t3);
      } else {
        return std::make_tuple(al_list(hd, nb, nt), m2, t2);
      }
    } else {
      const auto [nbody, m2, t2] = xae_mac_exp_list(al_tail(args), mmap, nlex, m1, t1, menv, nullptr);
      return std::make_tuple(al_cons(hd, al_cons(nb, nbody)), m2, t2);
    }
  } else {
    const auto [nb, blex, m1, t1] = xae_mac_exp_let_bnds(bnds, mmap, lex, lex, true, mid, tot, menv, nullptr);
    if (al_truthy(is_if)) {
      const auto [nt, m2, t2] = xae_mac_exp_expr(al_head(al_tail(args)), mmap, blex, int64_t{0}, m1, t1, menv);
      if (al_is_pair(al_tail(al_tail(args)))) {
        const auto [nel, m3, t3] = xae_mac_exp_expr(al_nth(int64_t{2}, args), mmap, lex, int64_t{0}, m2, t2, menv);
        return std::make_tuple(al_list(hd, nb, nt, nel), m3, t3);
      } else {
        return std::make_tuple(al_list(hd, nb, nt), m2, t2);
      }
    } else {
      const auto [nbody, m2, t2] = xae_mac_exp_list(al_tail(args), mmap, blex, m1, t1, menv, nullptr);
      return std::make_tuple(al_cons(hd, al_cons(nb, nbody)), m2, t2);
    }
  }
}

/// Macro-expands `if-match`/`when-match` scrutinee, pattern defaults, and branches under pattern shadowing.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t18_mac_exp_ifmatch(auto hd, std::string hn, auto args, auto mmap, auto lex, auto mid, auto tot, auto menv) {
  const auto is_if = al_equal(hn, "if-match");
  const auto [npat, m0, t0] = xae_t18_mac_exp_pat(al_head(args), mmap, lex, mid, tot, menv);
  const auto [ne, m1, t1] = xae_mac_exp_expr(al_head(al_tail(args)), mmap, lex, int64_t{0}, m0, t0, menv);
  const auto nlex = xae_mac_clause_pat_lex(npat, lex);
  if (al_truthy(is_if)) {
    const auto [nt, m2, t2] = xae_mac_exp_expr(al_nth(int64_t{2}, args), mmap, nlex, int64_t{0}, m1, t1, menv);
    if (al_is_pair(al_tail(al_tail(al_tail(args))))) {
      const auto [nel, m3, t3] = xae_mac_exp_expr(al_nth(int64_t{3}, args), mmap, lex, int64_t{0}, m2, t2, menv);
      return std::make_tuple(al_list(hd, npat, ne, nt, nel), m3, t3);
    } else {
      return std::make_tuple(al_list(hd, npat, ne, nt), m2, t2);
    }
  } else {
    const auto [nbody, m2, t2] = xae_mac_exp_list(al_tail(al_tail(args)), mmap, nlex, m1, t1, menv, nullptr);
    return std::make_tuple(al_cons(hd, al_cons(npat, al_cons(ne, nbody))), m2, t2);
  }
}

/// Pushes macro-use work items for record defaults nested in `pat` onto `stk` under enclosing `lex`.
[[nodiscard]] AlVal xae_t18_mac_uses_pat_dflts(auto pat, auto lex, auto stk) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return stk;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return stk;
  } else if (xae_t18_ty_pat_p(pat)) {
    if (al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
      return xae_t18_mac_uses_pat_dflts(al_head(al_tail(pat)), lex, stk);
    } else {
      return stk;
    }
  } else if (xae_t18_rec_pat_p(pat)) {
    return xae_t18_mac_uses_rec_dflts(al_tail(pat), lex, stk);
  } else {
    return xae_t18_mac_uses_pats_dflts(al_tail(pat), lex, stk);
  }
}

/// Helper pushing default expressions from record field patterns onto the macro-use stack.
// local
[[nodiscard]] AlVal xae_t18_mac_uses_rec_dflts(auto args, auto lex, auto stk) {
  if (!al_is_pair(args)) {
    return stk;
  } else {
    const auto el = al_head(args);
    const auto s1 = [&]() -> AlVal {
      if (al_is_pair(el) && al_truthy(xae_proper_list_p(el))) {
        const auto n = xae_proper_list_len_loop(el, int64_t{0});
        if ((n == int64_t{2}) && (!xae_t18_opt_kw_p(al_head(al_tail(el))))) {
          return xae_t18_mac_uses_pat_dflts(al_head(al_tail(el)), lex, stk);
        } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
          return xae_t18_mac_uses_pat_dflts(al_nth(int64_t{2}, el), lex, stk);
        } else if ((n == int64_t{4}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
          return al_cons(al_cons(al_nth(int64_t{3}, el), lex), stk);
        } else {
          return stk;
        }
      } else {
        return stk;
      }
    }();
    return xae_t18_mac_uses_rec_dflts(al_tail(args), lex, s1);
  }
}

/// Helper pushing default expressions from a list of sub-patterns onto the macro-use stack.
// local
[[nodiscard]] AlVal xae_t18_mac_uses_pats_dflts(auto ps, auto lex, auto stk) {
  if (!al_is_pair(ps)) {
    return stk;
  } else {
    return xae_t18_mac_uses_pats_dflts(
      al_tail(ps),
      lex,
      xae_t18_mac_uses_pat_dflts(al_head(ps), lex, stk)
    );
  }
}

/// Pushes macro-use work items for `if-some`/`when-some` onto `rem`.
[[nodiscard]] AlVal xae_t18_mac_uses_some(std::string hn, auto tl, auto lex, auto rem) {
  const auto bnds = al_head(tl);
  const auto is_if = al_equal(hn, "if-some");
  if (!(al_is_pair(bnds) && al_truthy(xae_proper_list_p(bnds)))) {
    return xae_mac_push_lex(tl, lex, rem);
  } else if (al_is_sym(al_head(bnds)) && (xae_proper_list_len_loop(bnds, int64_t{0}) == int64_t{2})) {
    const auto nlex = al_put(lex, al_string_downcase(al_str(al_head(bnds))), true);
    const auto r1 = al_cons(al_cons(al_head(al_tail(bnds)), lex), rem);
    if (al_truthy(is_if)) {
      const auto r2 = al_cons(al_cons(al_head(al_tail(tl)), nlex), r1);
      if (al_is_pair(al_tail(al_tail(tl)))) {
        return al_cons(al_cons(al_nth(int64_t{2}, tl), lex), r2);
      } else {
        return r2;
      }
    } else {
      return xae_mac_push_lex(al_tail(tl), nlex, r1);
    }
  } else {
    const auto pr = xae_mac_uses_let_bnds(bnds, lex, lex, true, rem);
    if (al_truthy(is_if)) {
      const auto r1 = al_cons(al_cons(al_head(al_tail(tl)), al_tail(pr)), al_head(pr));
      if (al_is_pair(al_tail(al_tail(tl)))) {
        return al_cons(al_cons(al_nth(int64_t{2}, tl), lex), r1);
      } else {
        return r1;
      }
    } else {
      return xae_mac_push_lex(al_tail(tl), al_tail(pr), al_head(pr));
    }
  }
}

/// Pushes macro-use work items for `if-match`/`when-match` (including record defaults) onto `rem`.
[[nodiscard]] AlVal xae_t18_mac_uses_ifmatch(std::string hn, auto tl, auto lex, auto rem) {
  const auto pat = al_head(tl);
  const auto is_if = al_equal(hn, "if-match");
  const auto nlex = xae_mac_clause_pat_lex(pat, lex);
  const auto r0 = xae_t18_mac_uses_pat_dflts(pat, lex, al_cons(al_cons(al_head(al_tail(tl)), lex), rem));
  if (al_truthy(is_if)) {
    const auto r1 = al_cons(al_cons(al_nth(int64_t{2}, tl), nlex), r0);
    if (al_is_pair(al_tail(al_tail(al_tail(tl))))) {
      return al_cons(al_cons(al_nth(int64_t{3}, tl), lex), r1);
    } else {
      return r1;
    }
  } else {
    return xae_mac_push_lex(al_tail(al_tail(tl)), nlex, r0);
  }
}

/// Maps `xae-smv-plug` over expanded `or` alternatives of a `(: p T)` sub-pattern without touching `T`.
// local
[[nodiscard]] AlVal xae_t18_plug_ty_alts(auto hd, auto alts, auto tail, auto ctx, auto acc) {
  if (al_is_null(alts)) {
    return al_reverse(acc);
  } else {
    return xae_t18_plug_ty_alts(
      hd,
      al_tail(alts),
      tail,
      ctx,
      al_cons(xae_smv_plug(al_cons(hd, al_cons(al_head(alts), tail)), ctx), acc)
    );
  }
}

/// Finds the leftmost `or` inside `(: p T)`'s `p` only (ignoring `T`), else continues `xae-smv-find-or-cont`.
[[nodiscard]] AlVal xae_t18_smv_find_or_ty(auto cur, auto ctx) {
  if (al_is_pair(al_tail(cur)) && al_is_pair(al_tail(al_tail(cur)))) {
    const auto alts = xae_smv_find_or(al_head(al_tail(cur)), nullptr);
    if (al_is_null(alts)) {
      return xae_smv_find_or_cont(cur, ctx);
    } else {
      return xae_t18_plug_ty_alts(al_head(cur), alts, al_tail(al_tail(cur)), ctx, nullptr);
    }
  } else {
    return xae_smv_find_or_cont(cur, ctx);
  }
}

/// Rebuilds a record pattern for each expanded `or` alternative in one field slot and plugs into `ctx`.
// local
[[nodiscard]] AlVal xae_t18_plug_rec_alts(auto hd, auto prev_rev, auto field_fn, auto alts, auto rest, auto ctx, auto acc) {
  if (al_is_null(alts)) {
    return al_reverse(acc);
  } else {
    const auto nrec = al_cons(hd, xae_rev_onto(prev_rev, al_cons(field_fn(al_head(alts)), rest)));
    return xae_t18_plug_rec_alts(
      hd,
      prev_rev,
      field_fn,
      al_tail(alts),
      rest,
      ctx,
      al_cons(xae_smv_plug(nrec, ctx), acc)
    );
  }
}

/// Searches `req`/`opt` sub-patterns of a `(record ...)` pattern for a leftmost `or`, skipping keys and defaults.
// local
[[nodiscard]] AlVal xae_t18_smv_find_or_rec_loop(auto hd, auto xs, auto prev_rev, auto cur, auto ctx) {
  if (!al_is_pair(xs)) {
    return xae_smv_find_or_cont(cur, ctx);
  } else {
    const auto el = al_head(xs);
    const auto rest = al_tail(xs);
    if (al_is_pair(el) && al_truthy(xae_proper_list_p(el))) {
      const auto n = xae_proper_list_len_loop(el, int64_t{0});
      if ((n == int64_t{2}) && (!xae_t18_opt_kw_p(al_head(al_tail(el))))) {
        const auto alts = xae_smv_find_or(al_head(al_tail(el)), nullptr);
        if (al_is_null(alts)) {
          return xae_t18_smv_find_or_rec_loop(hd, rest, al_cons(el, prev_rev), cur, ctx);
        } else {
          return xae_t18_plug_rec_alts(
            hd,
            prev_rev,
            [=](auto a) -> AlVal {
              return al_list(al_head(el), a);
            },
            alts,
            rest,
            ctx,
            nullptr
          );
        }
      } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        const auto alts = xae_smv_find_or(al_nth(int64_t{2}, el), nullptr);
        if (al_is_null(alts)) {
          return xae_t18_smv_find_or_rec_loop(hd, rest, al_cons(el, prev_rev), cur, ctx);
        } else {
          return xae_t18_plug_rec_alts(
            hd,
            prev_rev,
            [=](auto a) -> AlVal {
              return al_list(al_head(el), al_head(al_tail(el)), a);
            },
            alts,
            rest,
            ctx,
            nullptr
          );
        }
      } else {
        return xae_t18_smv_find_or_rec_loop(hd, rest, al_cons(el, prev_rev), cur, ctx);
      }
    } else {
      return xae_t18_smv_find_or_rec_loop(hd, rest, al_cons(el, prev_rev), cur, ctx);
    }
  }
}

/// Entry point for `xae-smv-find-or` on `(record ...)` patterns.
[[nodiscard]] AlVal xae_t18_smv_find_or_rec(auto cur, auto ctx) {
  return xae_t18_smv_find_or_rec_loop(al_head(cur), al_tail(cur), nullptr, cur, ctx);
}

/// Finds the first dyn trait name inside `raw-ty`, looking through type aliases, `?`, `or`, and `u` (never into containers).
[[nodiscard]] AlVal xae_t18b_dyn_trait_in(auto raw_ty, auto smap, auto tpset, int64_t depth) {
  if (al_is_null(raw_ty) || (depth > int64_t{32})) {
    return nullptr;
  } else {
    const auto ty = xae_expand_type(raw_ty, smap, tpset, AlMap{}, AlMap{});
    if (al_truthy(xae_t18b_dyn_form_p(ty))) {
      const auto sp = al_if(al_is_pair(al_tail(ty)), [&]() { return xae_t18b_try_parse_dyn_spec(al_head(al_tail(ty))); }, [&]() { return nullptr; });
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        return al_at_c<0>(sp);
      }
    } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
      const auto hs = al_string_downcase(al_str(al_head(ty)));
      if (al_equal(hs, "?") && al_is_pair(al_tail(ty))) {
        return xae_t18b_dyn_trait_in(al_head(al_tail(ty)), smap, tpset, al_fx_add(depth, int64_t{1}));
      } else if (al_equal(hs, "or") || al_equal(hs, "u")) {
        return xae_t18b_dyn_trait_in_list(al_tail(ty), smap, tpset, al_fx_add(depth, int64_t{1}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Scans union member types for the first dyn trait name.
// local
[[nodiscard]] AlVal xae_t18b_dyn_trait_in_list(auto ts, auto smap, auto tpset, int64_t depth) {
  if (!al_is_pair(ts)) {
    return nullptr;
  } else {
    const auto hit = xae_t18b_dyn_trait_in(al_head(ts), smap, tpset, depth);
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return xae_t18b_dyn_trait_in_list(al_tail(ts), smap, tpset, depth);
    }
  }
}

/// Returns the trait name when `raw-ty` is purely `(dyn T)` (or nullable `(? (dyn T))`), never a multi-member union.
// local
[[nodiscard]] AlVal xae_t18b_pure_dyn_trait(auto raw_ty, auto smap, auto tpset, int64_t depth) {
  if (al_is_null(raw_ty) || (depth > int64_t{32})) {
    return nullptr;
  } else {
    const auto ty = xae_expand_type(raw_ty, smap, tpset, AlMap{}, AlMap{});
    if (al_truthy(xae_t18b_dyn_form_p(ty))) {
      const auto sp = al_if(al_is_pair(al_tail(ty)), [&]() { return xae_t18b_try_parse_dyn_spec(al_head(al_tail(ty))); }, [&]() { return nullptr; });
      if (al_is_null(sp)) {
        return nullptr;
      } else {
        return al_at_c<0>(sp);
      }
    } else if (al_is_pair(ty) &&
      al_is_sym(al_head(ty)) &&
      (!al_is_null(al_head(ty))) &&
      al_equal(al_string_downcase(al_str(al_head(ty))), "?") &&
      al_is_pair(al_tail(ty))) {
      return xae_t18b_pure_dyn_trait(al_head(al_tail(ty)), smap, tpset, al_fx_add(depth, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Raises the compiler-parity static opacity diagnostic naming the current function (when inside one) and trait `tn`.
// local
[[nodiscard]] AlVal xae_t18b_opaque_err(std::string tn, auto ctx) {
  const auto fnm = al_vec_get_or(ctx, int64_t{4}, nullptr);
  return xae_raise(al_cat("Type error", al_if(al_is_null(fnm), [&]() { return ""; }, [&]() { return al_cat(" in ", fnm); }), ": dyn values are opaque; call a trait method of ", tn));
}

/// Checks that no argument at index `i < lim` has a statically dyn type.
// local
[[nodiscard]] bool xae_t18b_chk_opaque_args(auto args, int64_t i, int64_t lim, auto env, auto tpset, auto ctx) {
  if ((!al_is_pair(args)) || (i >= lim)) {
    return true;
  } else {
    const auto ty = xae_t18b_infer_ty(al_head(args), env, tpset, ctx);
    const auto tn = xae_t18b_dyn_trait_in(ty, al_at_c<0>(ctx), tpset, int64_t{0});
    if (!al_is_null(tn)) {
      return al_truthy(xae_t18b_opaque_err(tn, ctx));
    } else {
      return xae_t18b_chk_opaque_args(al_tail(args), al_fx_add(i, int64_t{1}), lim, env, tpset, ctx);
    }
  }
}

/// Checks that no key argument (even positions) of a `(map k v ...)` literal has a statically dyn type.
// local
[[nodiscard]] bool xae_t18b_chk_opaque_keys(auto args, auto env, auto tpset, auto ctx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto ty = xae_t18b_infer_ty(al_head(args), env, tpset, ctx);
    const auto tn = xae_t18b_dyn_trait_in(ty, al_at_c<0>(ctx), tpset, int64_t{0});
    if (!al_is_null(tn)) {
      return al_truthy(xae_t18b_opaque_err(tn, ctx));
    } else {
      return xae_t18b_chk_opaque_keys(
        al_if(al_is_pair(al_tail(args)), [&]() { return al_tail(al_tail(args)); }, [&]() { return nullptr; }),
        env,
        tpset,
        ctx
      );
    }
  }
}

/// Enforces `(dyn Trait)` opacity on builtin calls, mirroring the compiler's `xa-trdyn-bi-opaque`.
[[nodiscard]] bool xae_t18b_chk_bi_opaque(std::string h, auto args, auto env, auto tpset, auto ctx) {
  if (al_has(env, h) ||
    al_has(al_at_c<1>(ctx), h) ||
    al_has(al_at_c<2>(ctx), h) ||
    al_has(al_at_c<3>(ctx), h) ||
    (!(al_is_null(xae_trait_of_method(h, al_at_c<0>(ctx)))))) {
    return true;
  } else if (al_equal(h, "funcall") &&
    al_is_pair(args) &&
    al_is_sym(al_head(args)) &&
    (!al_is_null(al_head(args)))) {
    return xae_t18b_chk_bi_opaque(
      al_string_downcase(al_str(al_head(args))),
      al_tail(args),
      env,
      tpset,
      ctx
    );
  } else if (al_equal(h, "at") ||
    al_equal(h, "vec-ref") ||
    al_equal(h, "elt") ||
    al_equal(h, "nth") ||
    al_equal(h, "len") ||
    al_equal(h, "vec-len") ||
    al_equal(h, "length") ||
    al_equal(h, "equal") ||
    al_equal(h, "eq") ||
    al_equal(h, "=") ||
    al_equal(h, "hash") ||
    al_equal(h, "vec->list") ||
    al_equal(h, "vec-slice") ||
    al_equal(h, "vec-sub") ||
    al_equal(h, "vec-append") ||
    al_equal(h, "vec-take") ||
    al_equal(h, "vec-drop") ||
    al_equal(h, "vec-tail") ||
    al_equal(h, "vec-copy") ||
    al_equal(h, "vec-concat") ||
    al_equal(h, "pvec-ref") ||
    al_equal(h, "pvec-get") ||
    al_equal(h, "pvec-get-or") ||
    al_equal(h, "pvec-len") ||
    al_equal(h, "slice") ||
    al_equal(h, "sub") ||
    al_equal(h, "car") ||
    al_equal(h, "cdr") ||
    al_equal(h, "first") ||
    al_equal(h, "rest") ||
    al_equal(h, "reverse") ||
    al_equal(h, "string-length") ||
    al_equal(h, "aref")) {
    return xae_t18b_chk_opaque_args(args, int64_t{0}, int64_t{1000}, env, tpset, ctx);
  } else if (al_equal(h, "put") ||
    al_equal(h, "get") ||
    al_equal(h, "get-or") ||
    al_equal(h, "map-get") ||
    al_equal(h, "map-get-or") ||
    al_equal(h, "map-put") ||
    al_equal(h, "has") ||
    al_equal(h, "map-has") ||
    al_equal(h, "del") ||
    al_equal(h, "map-del") ||
    al_equal(h, "vec-set") ||
    al_equal(h, "vec-get-or")) {
    return xae_t18b_chk_opaque_args(args, int64_t{0}, int64_t{2}, env, tpset, ctx);
  } else if (al_equal(h, "vec-push") || al_equal(h, "pvec-push") || al_equal(h, "pvec-set")) {
    return xae_t18b_chk_opaque_args(args, int64_t{0}, int64_t{1}, env, tpset, ctx);
  } else if (al_equal(h, "pmap-vec")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xae_t18b_chk_opaque_args(al_tail(args), int64_t{0}, int64_t{1}, env, tpset, ctx);
    } else {
      return true;
    }
  } else if (al_equal(h, "pfold")) {
    if (al_is_pair(args) &&
      al_is_pair(al_tail(args)) &&
      al_is_pair(al_tail(al_tail(args))) &&
      al_is_pair(al_tail(al_tail(al_tail(args))))) {
      return xae_t18b_chk_opaque_args(
        al_tail(al_tail(al_tail(args))),
        int64_t{0},
        int64_t{1},
        env,
        tpset,
        ctx
      );
    } else {
      return true;
    }
  } else if (al_equal(h, "map")) {
    return xae_t18b_chk_opaque_keys(args, env, tpset, ctx);
  } else {
    return true;
  }
}

/// True when `raw-ty` (expanded, peeling `?` and `or`) contains a `vec`, `vector`, or `tuple` type pattern member.
// local
[[nodiscard]] bool xae_t18b_ty_vec_like_p(auto raw_ty, auto smap, auto tpset, int64_t depth) {
  if (al_is_null(raw_ty) || (depth > int64_t{32})) {
    return false;
  } else {
    const auto ty = xae_expand_type(raw_ty, smap, tpset, AlMap{}, AlMap{});
    if (al_is_sym(ty) && (!al_is_null(ty))) {
      const auto s = al_string_downcase(al_str(ty));
      return (al_equal(s, "vec") || al_equal(s, "vector") || al_equal(s, "tuple"));
    } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
      const auto hs = al_string_downcase(al_str(al_head(ty)));
      if (al_equal(hs, "vec") || al_equal(hs, "vector") || al_equal(hs, "tuple")) {
        return true;
      } else if (al_equal(hs, "?") && al_is_pair(al_tail(ty))) {
        return xae_t18b_ty_vec_like_p(al_head(al_tail(ty)), smap, tpset, al_fx_add(depth, int64_t{1}));
      } else if (al_equal(hs, "or")) {
        return xae_t18b_ty_vec_like_list_p(al_tail(ty), smap, tpset, al_fx_add(depth, int64_t{1}));
      } else {
        return false;
      }
    } else {
      return false;
    }
  }
}

/// Scans a union member list for any vec/vector/tuple member.
// local
[[nodiscard]] bool xae_t18b_ty_vec_like_list_p(auto ts, auto smap, auto tpset, int64_t depth) {
  if (!al_is_pair(ts)) {
    return false;
  } else if (xae_t18b_ty_vec_like_p(al_head(ts), smap, tpset, depth)) {
    return true;
  } else {
    return xae_t18b_ty_vec_like_list_p(al_tail(ts), smap, tpset, depth);
  }
}

/// True when `raw-ty` expands to a structural `(record ...)` or `map` type that can never match a pure `(dyn T)`.
// local
[[nodiscard]] bool xae_t18b_ty_rec_or_map_p(auto raw_ty, auto smap, auto tpset) {
  const auto ty = xae_expand_type(raw_ty, smap, tpset, AlMap{}, AlMap{});
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_equal(al_string_downcase(al_str(ty)), "map");
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    const auto hs = al_string_downcase(al_str(al_head(ty)));
    return (al_truthy(xae_t15_record_head_p(hs)) || al_equal(hs, "map"));
  } else {
    return false;
  }
}

/// Recursively checks `pat` against scrutinee type `sty` for forged dyn tags, opaque vector/literal patterns,
/// impossible record patterns, and nested sub-pattern opacity (`cons`, `list`, `vec`, `record`, struct/ADT, `:`, `or`).
[[nodiscard]] bool xae_t18b_chk_pat_opaque(auto pat, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  const auto dyn_tn = xae_t18b_dyn_trait_in(sty, smap, tpset, int64_t{0});
  const auto pure_tn = xae_t18b_pure_dyn_trait(sty, smap, tpset, int64_t{0});
  if (al_is_vec(pat)) {
    if (al_truthy(xae_t18b_has_forged_dyn_p(pat))) {
      return al_truthy(xae_raise("Type error: dyn values are built only by pack-dyn"));
    } else if (!al_is_null(dyn_tn)) {
      return al_truthy(xae_t18b_opaque_err(dyn_tn, ctx));
    } else {
      return true;
    }
  } else if (!(al_is_pair(pat) && al_is_sym(al_head(pat)) && (!al_is_null(al_head(pat))))) {
    return true;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    const auto fnm = al_vec_get_or(ctx, int64_t{4}, nullptr);
    if (al_equal(hn, "quote")) {
      if (al_truthy(xae_t18b_has_forged_dyn_p(al_tail(pat)))) {
        return al_truthy(xae_raise("Type error: dyn values are built only by pack-dyn"));
      } else {
        return true;
      }
    } else if (al_equal(hn, "__xa_vec_lit")) {
      if (al_truthy(xae_t18b_has_forged_dyn_p(al_tail(pat)))) {
        return al_truthy(xae_raise("Type error: dyn values are built only by pack-dyn"));
      } else if (!al_is_null(dyn_tn)) {
        return al_truthy(xae_t18b_opaque_err(dyn_tn, ctx));
      } else {
        return true;
      }
    } else if (al_equal(hn, "or")) {
      return xae_t18b_chk_pats_opaque(al_tail(pat), sty, arm_idx, smap, tpset, ctx);
    } else if (al_equal(hn, "vec")) {
      if (!al_is_null(dyn_tn)) {
        return al_truthy(xae_t18b_opaque_err(dyn_tn, ctx));
      } else {
        return xae_t18b_chk_vec_subpats(al_tail(pat), sty, arm_idx, smap, tpset, ctx);
      }
    } else if (al_equal(hn, ":") && al_is_pair(al_tail(pat)) && al_is_pair(al_tail(al_tail(pat)))) {
      const auto sub = al_head(al_tail(pat));
      const auto rty = al_nth(int64_t{2}, pat);
      if ((!al_is_null(dyn_tn)) && xae_t18b_ty_vec_like_p(rty, smap, tpset, int64_t{0})) {
        return al_truthy(xae_t18b_opaque_err(dyn_tn, ctx));
      } else if ((!al_is_null(pure_tn)) && xae_t18b_ty_rec_or_map_p(rty, smap, tpset)) {
        return al_truthy(xae_raise(al_cat("Type error", al_if(al_is_null(fnm), [&]() { return ""; }, [&]() { return al_cat(" in ", fnm); }), ": match arm ", al_str(arm_idx), " (", xae_format_sexp(pat), ") can never match struct: dyn:", xae_t18b_dyn_nom(pure_tn))));
      } else {
        return xae_t18b_chk_pat_opaque(sub, sty, arm_idx, smap, tpset, ctx);
      }
    } else if (al_equal(hn, "record")) {
      if (!al_is_null(pure_tn)) {
        return al_truthy(xae_raise(al_cat("Type error", al_if(al_is_null(fnm), [&]() { return ""; }, [&]() { return al_cat(" in ", fnm); }), ": match arm ", al_str(arm_idx), " (", xae_format_sexp(pat), ") can never match struct: dyn:", xae_t18b_dyn_nom(pure_tn))));
      } else {
        return xae_t18b_chk_rec_subpats(al_tail(pat), sty, arm_idx, smap, tpset, ctx);
      }
    } else {
      return xae_t18b_chk_nested_pat(hn, al_tail(pat), sty, arm_idx, smap, tpset, ctx);
    }
  }
}

/// Applies `xae-t18b-chk-pat-opaque` across every alternative of an `or` pattern.
// local
[[nodiscard]] bool xae_t18b_chk_pats_opaque(auto ps, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    (void)(xae_t18b_chk_pat_opaque(al_head(ps), sty, arm_idx, smap, tpset, ctx));
    return xae_t18b_chk_pats_opaque(al_tail(ps), sty, arm_idx, smap, tpset, ctx);
  }
}

/// Checks paired sub-patterns against corresponding element types (or nil when the type list ends).
// local
[[nodiscard]] bool xae_t18b_chk_zip_pats(auto ps, auto ts, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    (void)(xae_t18b_chk_pat_opaque(
      al_head(ps),
      al_if(al_is_pair(ts), [&]() { return al_head(ts); }, [&]() { return nullptr; }),
      arm_idx,
      smap,
      tpset,
      ctx
    ));
    return xae_t18b_chk_zip_pats(
      al_tail(ps),
      al_if(al_is_pair(ts), [&]() { return al_tail(ts); }, [&]() { return nullptr; }),
      arm_idx,
      smap,
      tpset,
      ctx
    );
  }
}

/// Checks every sub-pattern in `ps` against one uniform element type `ety`.
// local
[[nodiscard]] bool xae_t18b_chk_all_pats(auto ps, auto ety, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    (void)(xae_t18b_chk_pat_opaque(al_head(ps), ety, arm_idx, smap, tpset, ctx));
    return xae_t18b_chk_all_pats(al_tail(ps), ety, arm_idx, smap, tpset, ctx);
  }
}

/// Descends into `(vec p ...)` sub-patterns using element/tuple types from expanded `sty`.
// local
[[nodiscard]] bool xae_t18b_chk_vec_subpats(auto ps, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  const auto u = al_if(al_is_null(sty), [&]() { return nullptr; }, [&]() { return xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, AlMap{}, AlMap{}); });
  const auto ch = al_if((al_is_pair(u) && al_is_sym(al_head(u)) && (!al_is_null(al_head(u)))), [&]() { return xae_unbang_type_str(al_head(u)); }, [&]() { return ""; });
  if ((al_equal(ch, "vec") || al_equal(ch, "vector")) && al_is_pair(al_tail(u))) {
    return xae_t18b_chk_all_pats(ps, al_head(al_tail(u)), arm_idx, smap, tpset, ctx);
  } else if (al_equal(ch, "tuple")) {
    return xae_t18b_chk_zip_pats(ps, al_tail(u), arm_idx, smap, tpset, ctx);
  } else {
    return xae_t18b_chk_all_pats(ps, nullptr, arm_idx, smap, tpset, ctx);
  }
}

/// Descends into `(record f ...)` field sub-patterns using field types from an expanded record or map `sty`.
// local
[[nodiscard]] bool xae_t18b_chk_rec_subpats(auto fargs, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  if (!al_is_pair(fargs)) {
    return true;
  } else {
    const auto u = al_if(al_is_null(sty), [&]() { return nullptr; }, [&]() { return xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, AlMap{}, AlMap{}); });
    const auto ch = al_if((al_is_pair(u) && al_is_sym(al_head(u)) && (!al_is_null(al_head(u)))), [&]() { return xae_unbang_type_str(al_head(u)); }, [&]() { return ""; });
    const auto rfs = al_if(al_truthy(xae_t15_record_head_p(ch)), [&]() { return al_at_c<1>(xae_t15_parse_record(u)); }, [&]() { return nullptr; });
    const auto mvt = al_if((al_equal(ch, "map") && al_is_pair(al_tail(al_tail(u)))), [&]() { return al_list(al_sym("?"), al_nth(int64_t{2}, u)); }, [&]() { return nullptr; });
    return xae_t18b_chk_rec_fargs(fargs, rfs, mvt, arm_idx, smap, tpset, ctx);
  }
}

/// Walks raw record pattern entries checking `(:k sub)` and `(:k :opt sub)` sub-patterns against their field types.
// local
[[nodiscard]] bool xae_t18b_chk_rec_fargs(auto fargs, auto rfs, auto mvt, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  if (!al_is_pair(fargs)) {
    return true;
  } else {
    const auto el = al_head(fargs);
    if (al_is_pair(el) &&
      al_truthy(xae_proper_list_p(el)) &&
      al_is_sym(al_head(el)) &&
      (!al_is_null(al_head(el)))) {
      const auto n = xae_proper_list_len_loop(el, int64_t{0});
      const auto kw = al_string_downcase(al_str(al_head(el)));
      const auto ft0 = al_if(al_is_null(rfs), [&]() { return mvt; }, [&]() { return xae_t18b_rec_fty(rfs, kw, nullptr); });
      if ((n == int64_t{2}) && (!xae_t18_opt_kw_p(al_head(al_tail(el))))) {
        (void)(xae_t18b_chk_pat_opaque(al_head(al_tail(el)), ft0, arm_idx, smap, tpset, ctx));
      } else if ((n == int64_t{3}) && xae_t18_opt_kw_p(al_head(al_tail(el)))) {
        (void)(xae_t18b_chk_pat_opaque(
          al_nth(int64_t{2}, el),
          al_if(al_is_null(ft0), [&]() { return nullptr; }, [&]() { return al_list(al_sym("?"), ft0); }),
          arm_idx,
          smap,
          tpset,
          ctx
        ));
      } else {
        (void)(true);
      }
    } else {
      (void)(true);
    }
    return xae_t18b_chk_rec_fargs(al_tail(fargs), rfs, mvt, arm_idx, smap, tpset, ctx);
  }
}

/// Descends into `cons`, `list`, and struct/ADT constructor sub-patterns using component types from expanded `sty`.
// local
[[nodiscard]] bool xae_t18b_chk_nested_pat(std::string hn, auto args, auto sty, int64_t arm_idx, auto smap, auto tpset, auto ctx) {
  const auto u = al_if(al_is_null(sty), [&]() { return nullptr; }, [&]() { return xae_expand_type(xae_t12_unwrap_opt(sty), smap, tpset, AlMap{}, AlMap{}); });
  const auto ch = al_if((al_is_pair(u) && al_is_sym(al_head(u)) && (!al_is_null(al_head(u)))), [&]() { return xae_unbang_type_str(al_head(u)); }, [&]() { return ""; });
  if (al_equal(hn, "cons") && al_is_pair(args) && al_is_pair(al_tail(args))) {
    if (al_equal(ch, "list") && al_is_pair(al_tail(u))) {
      (void)(xae_t18b_chk_pat_opaque(al_head(args), al_head(al_tail(u)), arm_idx, smap, tpset, ctx));
      return xae_t18b_chk_pat_opaque(al_head(al_tail(args)), u, arm_idx, smap, tpset, ctx);
    } else if (al_equal(ch, "pair") && al_is_pair(al_tail(al_tail(u)))) {
      (void)(xae_t18b_chk_pat_opaque(al_head(args), al_head(al_tail(u)), arm_idx, smap, tpset, ctx));
      return xae_t18b_chk_pat_opaque(
        al_head(al_tail(args)),
        al_nth(int64_t{2}, u),
        arm_idx,
        smap,
        tpset,
        ctx
      );
    } else {
      return xae_t18b_chk_all_pats(args, nullptr, arm_idx, smap, tpset, ctx);
    }
  } else if (al_equal(hn, "list")) {
    return xae_t18b_chk_all_pats(
      args,
      al_if((al_equal(ch, "list") && al_is_pair(al_tail(u))), [&]() { return al_head(al_tail(u)); }, [&]() { return nullptr; }),
      arm_idx,
      smap,
      tpset,
      ctx
    );
  } else {
    const auto sctors = al_at_c<2>(ctx);
    const auto mp = xae_split_mod_prefix(hn);
    const auto crec = al_or(
      al_get(sctors, al_cat(al_head(mp), "make-", al_tail(mp))),
      [&]() -> AlVal {
        return al_get(sctors, hn);
      }
    );
    const auto ftys = [&]() -> AlVal {
      if (al_is_null(crec)) {
        return nullptr;
      } else if (al_is_pair(al_at_c<1>(crec)) &&
        al_is_pair(u) &&
        al_equal(ch, al_at_c<0>(crec)) &&
        (xae_proper_list_len_loop(al_at_c<1>(crec), int64_t{0}) == xae_proper_list_len_loop(al_tail(u), int64_t{0}))) {
        return xae_t15_subst_many_list(
          al_at_c<2>(crec),
          xae_t18b_zip_binds(al_at_c<1>(crec), al_tail(u), AlMap{}),
          nullptr
        );
      } else {
        return al_at_c<2>(crec);
      }
    }();
    return xae_t18b_chk_zip_pats(args, ftys, arm_idx, smap, tpset, ctx);
  }
}

