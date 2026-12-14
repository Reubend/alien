// [Alien pure view (cpp) | 94 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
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

[[nodiscard]] AlVal xa_ref_ctr_acyc_walk(auto stk, auto ctab, auto ratab, auto tnames, auto st, auto n);
[[nodiscard]] AlVal xa_ref_ctr_acyc_type(auto u, auto rem, auto ctab, auto ratab, auto tnames, auto st, auto n);
[[nodiscard]] AlVal xa_ref_ctr_acyc_push(auto ts, auto stk);
[[nodiscard]] AlVal xa_ref_type_kids(auto u, auto tnames);
[[nodiscard]] AlVal xa_ref_ctr_strip_items(auto xs, auto tnames, auto tpset, auto acc);
[[nodiscard]] AlVal xa_ref_ctr_scan_loop(auto stk, auto n);
[[nodiscard]] AlVal xa_ref_ctr_scan_rec(auto items, auto stk);
[[nodiscard]] AlVal xa_ref_ctr_helpers_for(auto nms, auto used, auto forms, auto acc);
[[nodiscard]] AlVal xa_ref_wr_fix_direct(auto node, auto env, auto cx);
[[nodiscard]] AlVal xa_ref_wr_wrap_all(auto expr, auto parts, auto cx, auto hs, auto nm);
[[nodiscard]] AlVal xa_ref_wr_step(auto cx, auto kstk);
[[nodiscard]] AlVal xa_ref_wr_cont(auto v, auto cx, auto kstk);
[[nodiscard]] AlVal xa_ref_mark_top_type_p(auto x);
[[nodiscard]] AlVal xa_ref_chk_type_mark(auto stk, auto nm, auto n);
[[nodiscard]] AlVal xa_ref_plain_ctr_target(auto tgt);
[[nodiscard]] AlVal xa_ref_foreign_split(auto names, auto ct, auto rec_p, auto tnames, auto acc);
[[nodiscard]] AlVal xa_ref_lower_ctab(auto ks, auto ctab, auto rtab1, auto tnames, auto acc);
[[nodiscard]] AlVal xa_ref_ctr_rec_set(auto ks, auto ctab, auto rset, auto ratab, auto tnames);
[[nodiscard]] AlVal xa_ref_ctr_reaches_p(auto stk, auto ctab, auto ratab, auto tnames, auto seen, auto n);
[[nodiscard]] AlVal xa_ref_chk_ctr_self(auto forms, auto ctab, auto ban, auto tn);
[[nodiscard]] AlVal xa_ref_fv_chk_type_forms(auto forms, auto tnames);
[[nodiscard]] AlVal xa_ref_fv_chk_type(auto stk, auto tnames, auto ctx, auto n);
[[nodiscard]] AlVal xa_ref_ctr_final_form(auto tgt, auto rtab);
[[nodiscard]] AlVal xa_ref_ctab_opt_p(auto t0, auto rtab, auto n);
[[nodiscard]] AlVal xa_ref_export_loop(auto forms, auto rtab, auto tnames, auto acc);

/// True for the length index of a length-indexed `(vec E N)`: an integer literal, a length variable symbol, or a
/// compound linear length expression headed by `+`, `-` or `*`.
[[nodiscard]] AlVal xa_ref_len_idx_p(auto x) {
  return al_or(
    (al_is_int(x) && (!al_is_f64(x))),
    [&]() -> AlVal {
      return al_or(
        (al_is_sym(x) && (!al_is_null(x))),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(x),
            [&]() -> AlVal {
              return al_and(
                xa_asm_proper_list_p(x),
                [&]() -> AlVal {
                  return al_and(
                    al_is_sym(al_head(x)),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(al_head(x))),
                        [&]() -> AlVal {
                          return xa_str_in(al_str(al_head(x)), "+", "-", "*");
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

/// Splits a container annotation whose element types may carry refinements into `(kind key-type elem-type)`:
/// `(list E)`, `(vec E)`, `(vec E N)`, `(&vec E)`, `(&vec E N)`, `(pvec E)` give a nil key type and `(map K V)` /
/// `(&map K V)` give both; a unique `(!vec E)` / `(!vec E N)` / `(!map K V)` reports kind `"uniq"`. Nil for every
/// other type, including a head the unit declares itself.
[[nodiscard]] AlVal xa_ref_ctr_parts(auto rawt, auto tnames) {
  if (al_is_pair(rawt) &&
    al_truthy(xa_asm_proper_list_p(rawt)) &&
    al_is_sym(al_head(rawt)) &&
    (!al_is_null(al_head(rawt)))) {
    const auto h = xa_ref_low(al_head(rawt));
    const auto n = xa_list_len(rawt);
    if (!(al_is_null(xa_sb_has_p(h, tnames)))) {
      return nullptr;
    } else if (al_equal(n, int64_t{2}) && al_truthy(xa_str_in(h, "list", "vec", "pvec"))) {
      return al_list(h, nullptr, al_nth(int64_t{1}, rawt));
    } else if (al_equal(n, int64_t{2}) && al_truthy(xa_str_in(h, "vector", "&vec"))) {
      return al_list("vec", nullptr, al_nth(int64_t{1}, rawt));
    } else if (al_equal(n, int64_t{3}) &&
      al_truthy(xa_str_in(h, "vec", "vector", "&vec")) &&
      al_truthy(xa_ref_len_idx_p(al_nth(int64_t{2}, rawt)))) {
      return al_list("vec", nullptr, al_nth(int64_t{1}, rawt));
    } else if (al_equal(n, int64_t{3}) && al_truthy(xa_str_in(h, "map", "&map"))) {
      return al_list("map", al_nth(int64_t{1}, rawt), al_nth(int64_t{2}, rawt));
    } else if (al_equal(n, int64_t{2}) && al_equal(h, "!vec")) {
      return al_list("uniq", nullptr, al_nth(int64_t{1}, rawt));
    } else if (al_equal(n, int64_t{3}) &&
      al_equal(h, "!vec") &&
      al_truthy(xa_ref_len_idx_p(al_nth(int64_t{2}, rawt)))) {
      return al_list("uniq", nullptr, al_nth(int64_t{1}, rawt));
    } else if (al_equal(n, int64_t{3}) && al_equal(h, "!map")) {
      return al_list("uniq", al_nth(int64_t{1}, rawt), al_nth(int64_t{2}, rawt));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True for an alias target the container-alias table follows: a non-borrow container form (whose head the unit does
/// not redeclare), a nullable `(? T)`, or another alias name (`(type MorePorts Ports)`).
[[nodiscard]] AlVal xa_ref_talias_target_p(auto tgt, auto tnames) {
  return al_and(
    al_is_null(xa_bor_type_p(tgt)),
    [&]() -> AlVal {
      return al_or(
        (!(al_is_null(xa_ref_ctr_parts(tgt, tnames)))),
        [&]() -> AlVal {
          return al_or(
            (al_is_sym(tgt) && (!al_is_null(tgt)) && (!(al_eq(tgt, true)))),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(tgt),
                [&]() -> AlVal {
                  return al_and(
                    xa_asm_proper_list_p(tgt),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_list_len(tgt), int64_t{2}),
                        [&]() -> AlVal {
                          return xa_rec_sym_is_p(al_head(tgt), "?");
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

/// Container-alias table entry of a 0-arity `(type Name T)` whose target `xa-ref-talias-target-p` accepts.
[[nodiscard]] AlVal xa_ref_ctr_alias_entry(auto f, auto tnames, auto acc) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(xa_ref_low(al_head(f)), "type") &&
    al_truthy(xa_asm_proper_list_p(f)) &&
    al_equal(xa_list_len(f), int64_t{3}) &&
    al_is_sym(al_nth(int64_t{1}, f)) &&
    (!(al_is_null(al_nth(int64_t{1}, f)))) &&
    al_truthy(xa_ref_talias_target_p(al_nth(int64_t{2}, f), tnames))) {
    return xa_avl_put(xa_ref_low(al_nth(int64_t{1}, f)), al_nth(int64_t{2}, f), acc);
  } else {
    return acc;
  }
}

/// Collects the unit's container-valued aliases (`(type Ports (vec Port))`) so a parameter typed by the alias
/// name carries the element refinement of its target.
[[nodiscard]] AlVal xa_ref_collect_ctr_aliases(auto forms, auto tnames, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    return xa_ref_collect_ctr_aliases(
      al_tail(forms),
      tnames,
      xa_ref_ctr_alias_entry(al_head(forms), tnames, acc)
    );
  }
}

/// True when expanding the container alias named `nm` (a key of `ctab`) never re-enters an alias on its own expansion
/// path, so the element-predicate recursion through `xa-ref-type-pred` and `xa-ref-ctr-alias-pred` is finite. The walk
/// reads the types that recursion reads (`xa-ref-ctr-acyc-type`), never a predicate, which is code: a binder `p` of
/// `(type P (vec (i64 p (> p 0))))` names no alias.
[[nodiscard]] AlVal xa_ref_ctr_acyclic_p(auto nm, auto ctab, auto ratab, auto tnames) {
  return xa_ref_ctr_acyc_walk(
    al_list(al_cons(int64_t{0}, al_sym(nm))),
    ctab,
    ratab,
    tnames,
    nullptr,
    int64_t{0}
  );
}

/// Depth-first worker of `xa-ref-ctr-acyclic-p` over `(tag . x)` items: tag 0 enters type `x`, tag 1 leaves alias `x`.
/// `st` maps each alias on the current path to 1 and each finished one to 2, so an alias two paths share (`X` of
/// `(type A (map X X))`) is walked once and is no cycle. The starting name used to be a string the walk never matched,
/// so nothing was ever pruned and `(type A (map str A))` overflowed the compiler's stack. Past its node budget the walk
/// fails closed instead of dropping the alias's element checks.
[[nodiscard]] AlVal xa_ref_ctr_acyc_walk(auto stk, auto ctab, auto ratab, auto tnames, auto st, auto n) {
  if (al_is_null(stk)) {
    return true;
  } else if (n > int64_t{65536}) {
    throw std::runtime_error(al_str("Type error: container type alias expansion too large to check for cycles"));
  } else if (al_equal(al_head(al_head(stk)), int64_t{1})) {
    return xa_ref_ctr_acyc_walk(
      al_tail(stk),
      ctab,
      ratab,
      tnames,
      xa_avl_put(al_tail(al_head(stk)), int64_t{2}, st),
      (n + int64_t{1})
    );
  } else {
    return xa_ref_ctr_acyc_type(
      al_head(xa_ref_unwrap_opt(al_tail(al_head(stk)), int64_t{0})),
      al_tail(stk),
      ctab,
      ratab,
      tnames,
      st,
      (n + int64_t{1})
    );
  }
}

/// One tag-0 item of `xa-ref-ctr-acyc-walk`, its `(? ...)` wrappers peeled: a container alias name, or a record alias
/// name (`xa-rec-refine-target`), is entered unless it is on the path (a cycle) or finished, and any other type pushes
/// the types inside it (`xa-ref-type-kids`).
[[nodiscard]] AlVal xa_ref_ctr_acyc_type(auto u, auto rem, auto ctab, auto ratab, auto tnames, auto st, auto n) {
  const auto nm = al_if((al_is_sym(u) && (!al_is_null(u))), [&]() { return xa_ref_low(u); }, [&]() { return ""; });
  const auto tgt = [&]() -> AlVal {
    if (al_equal(nm, "")) {
      return nullptr;
    } else if (!(al_is_null(xa_sb_get_val(nm, ctab)))) {
      return xa_sb_get_val(nm, ctab);
    } else {
      return xa_rec_refine_target(u, ratab);
    }
  }();
  const auto s = al_if(al_is_null(tgt), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, st); });
  if (al_equal(s, int64_t{1})) {
    return nullptr;
  } else if (al_equal(s, int64_t{2})) {
    return xa_ref_ctr_acyc_walk(rem, ctab, ratab, tnames, st, n);
  } else if (!al_is_null(tgt)) {
    return xa_ref_ctr_acyc_walk(
      al_cons(al_cons(int64_t{0}, tgt), al_cons(al_cons(int64_t{1}, nm), rem)),
      ctab,
      ratab,
      tnames,
      xa_avl_put(nm, int64_t{1}, st),
      n
    );
  } else {
    return xa_ref_ctr_acyc_walk(
      xa_ref_ctr_acyc_push(xa_ref_type_kids(u, tnames), rem),
      ctab,
      ratab,
      tnames,
      st,
      n
    );
  }
}

/// Pushes each type of `ts` onto the worklist of `xa-ref-ctr-acyc-walk` as a tag-0 item.
[[nodiscard]] AlVal xa_ref_ctr_acyc_push(auto ts, auto stk) {
  if (al_is_null(ts)) {
    return stk;
  } else {
    return xa_ref_ctr_acyc_push(al_tail(ts), al_cons(al_cons(int64_t{0}, al_head(ts)), stk));
  }
}

/// Keeps only the container aliases whose expansion is acyclic (`xa-ref-ctr-acyclic-p`); a cyclic one is left for the
/// type-alias expander to reject with its own diagnostic.
[[nodiscard]] AlVal xa_ref_ctr_prune(auto names, auto ctab, auto ratab, auto tnames, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_ref_ctr_prune(
      al_tail(names),
      ctab,
      ratab,
      tnames,
      al_if(al_truthy(xa_ref_ctr_acyclic_p(al_head(names), ctab, ratab, tnames)), [&]() { return xa_avl_put(al_head(names), xa_sb_get_val(al_head(names), ctab), acc); }, [&]() { return acc; })
    );
  }
}

/// The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
/// field types of an inline record (`xa-ref-rec-leaves`) or the key and element types of a container
/// (`xa-ref-ctr-elems`); nil for any other type.
[[nodiscard]] AlVal xa_ref_type_kids(auto u, auto tnames) {
  if (al_truthy(xa_rec_type_p(u))) {
    return xa_ref_rec_leaves(al_list(u), nullptr);
  } else {
    return xa_ref_ctr_elems(u, tnames);
  }
}

/// The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
/// and element types (`xa-ref-type-kids`): the positions whose refinement specs a record or element check runs.
[[nodiscard]] AlVal xa_ref_spec_leaves(auto stk, auto tnames, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(stk), int64_t{0}));
    const auto ks = xa_ref_type_kids(u, tnames);
    if (al_is_null(ks)) {
      return xa_ref_spec_leaves(al_tail(stk), tnames, al_cons(u, acc));
    } else {
      return xa_ref_spec_leaves(xa_append_fast(ks, al_tail(stk)), tnames, acc);
    }
  }
}

/// Element variable of the generated element-check `lambda`; each nesting level rebinds the same reserved name,
/// and the reserved `__xa_` namespace keeps user code from capturing it.
[[nodiscard]] AlVal xa_ref_el_var() {
  return al_sym("__xa_re");
}

/// `(lambda ((__xa_re any)) pred)` checking one element against `etype`, or nil when the element type is
/// unrefined. The binder is typed `any` (the container's own guard already checks element kinds), so
/// `--strict-types` accepts the lambda and no alias inside a generated predicate needs expanding.
[[nodiscard]] AlVal xa_ref_el_lam(auto etype, auto rtab, auto tnames, auto tpset, auto ctx) {
  if (al_is_null(etype)) {
    return nullptr;
  } else {
    const auto r = xa_ref_type_pred(etype, xa_ref_el_var(), rtab, tnames, tpset, ctx);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return al_list(al_sym("lambda"), al_list(al_list(xa_ref_el_var(), al_sym("any"))), al_tail(r));
    }
  }
}

/// Rejects an element refinement inside a unique `!vec` / `!map`: the generated all-elements check would read a
/// linear value outside its single owner, so it fails closed rather than dropping the predicate.
[[nodiscard]] AlVal xa_ref_ctr_uniq_chk(auto lk, auto lv, auto ctx) {
  if (al_is_null(lk) && al_is_null(lv)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: refined element type in a unique container is not supported in ", al_cat(ctx, "; use (vec T) / (map K V)"))));
  }
}

/// All-elements predicate over `to` of a container split by `xa-ref-ctr-parts`: a call of the shadow-proof,
/// tail-recursive `__xa_ref_all_<kind>` loop the desugaring appends to the unit, or nil when no element (or map
/// key) type is refined.
[[nodiscard]] AlVal xa_ref_ctr_pred(auto parts, auto to, auto rtab, auto tnames, auto tpset, auto ctx) {
  const auto kind = al_nth(int64_t{0}, parts);
  const auto lk = xa_ref_el_lam(al_nth(int64_t{1}, parts), rtab, tnames, tpset, ctx);
  const auto lv = xa_ref_el_lam(al_nth(int64_t{2}, parts), rtab, tnames, tpset, ctx);
  if (al_equal(kind, "uniq")) {
    [[maybe_unused]] const auto _u = xa_ref_ctr_uniq_chk(lk, lv, ctx);
    return nullptr;
  } else if (al_is_null(lk) && al_is_null(lv)) {
    return nullptr;
  } else if (al_equal(kind, "list")) {
    return al_list(al_sym("__xa_ref_all_list"), to, lv);
  } else if (al_equal(kind, "vec")) {
    return al_list(
      al_sym("__xa_ref_all_vec"),
      to,
      lv,
      int64_t{0},
      al_list(al_sym("__xa_b_len"), to)
    );
  } else if (al_equal(kind, "pvec")) {
    return al_list(al_sym("__xa_ref_all_pvec"), to, lv);
  } else {
    return al_list(al_sym("__xa_ref_all_map"), to, al_list(al_sym("__xa_b_map-keys"), to), lk, lv);
  }
}

/// `(base . pred)` of a container annotation with a refined element type, the base keeping its spelling with inline
/// element refinements stripped (`xa-rec-strip-ref`); nil when nothing inside is refined.
[[nodiscard]] AlVal xa_ref_ctr_type_pred(auto rawt, auto to, auto rtab, auto tnames, auto tpset, auto ctx) {
  const auto parts = xa_ref_ctr_parts(rawt, tnames);
  if (al_is_null(parts)) {
    return nullptr;
  } else {
    const auto p = xa_ref_ctr_pred(parts, to, rtab, tnames, tpset, ctx);
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return al_cons(xa_rec_strip_ref(rawt, tnames, tpset), p);
    }
  }
}

/// `(Name . pred)` for an alias name of the container-alias table (`Ports` from `(type Ports (vec Port))`, a chained
/// `(type MorePorts Ports)`, a nullable `(type OptPorts (? (vec Port)))`), or nil. The table is pruned acyclic, so
/// the recursion through `xa-ref-type-pred` is finite.
[[nodiscard]] AlVal xa_ref_ctr_alias_pred(auto rawt, auto to, auto rtab, auto tnames, auto tpset, auto ctx) {
  const auto tgt = xa_sb_get_val(xa_ref_low(rawt), xa_sb_get_val(" ?ctralias", rtab));
  if (al_is_null(tgt)) {
    return nullptr;
  } else {
    const auto r = xa_ref_type_pred(tgt, to, rtab, tnames, tpset, ctx);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return al_cons(rawt, al_tail(r));
    }
  }
}

/// Final non-alias target of a container-alias chain from `t0` (following alias names and peeling `(? ...)`),
/// bounded by 32 hops; `t0` itself when it is no alias.
[[nodiscard]] AlVal xa_ref_ctab_final(auto t0, auto rtab, auto n) {
  const auto t1 = al_head(xa_ref_unwrap_opt(t0, int64_t{0}));
  if (al_is_sym(t1) && (!al_is_null(t1)) && (n < int64_t{32})) {
    const auto tgt = xa_sb_get_val(xa_ref_low(t1), xa_sb_get_val(" ?ctralias", rtab));
    if (al_is_null(tgt)) {
      return t1;
    } else {
      return xa_ref_ctab_final(tgt, rtab, (n + int64_t{1}));
    }
  } else {
    return t1;
  }
}

/// Strips inline element refinements out of a container annotation (`(vec (i64 p (> p 0)))` -> `(vec i64)`) at
/// any depth, through `xa-rec-strip-ref` so records nested in elements and containers nested in record fields agree.
[[nodiscard]] AlVal xa_ref_ctr_strip(auto rawt, auto tnames, auto tpset) {
  return al_cons(al_head(rawt), xa_ref_ctr_strip_items(al_tail(rawt), tnames, tpset, nullptr));
}

/// Strips each type argument of a container annotation.
[[nodiscard]] AlVal xa_ref_ctr_strip_items(auto xs, auto tnames, auto tpset, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_ref_ctr_strip_items(
      al_tail(xs),
      tnames,
      tpset,
      al_cons(xa_rec_strip_ref(al_head(xs), tnames, tpset), acc)
    );
  }
}

/// True when a type nests a list of 3+ items inside a container element position (also under `(? ...)` and
/// record fields), the shallow signal that an inline element refinement may be present.
[[nodiscard]] AlVal xa_ref_ctr_scan_p(auto typ) {
  return xa_ref_ctr_scan_loop(al_list(al_cons(typ, nullptr)), int64_t{0});
}

/// Worklist worker of `xa-ref-ctr-scan-p`; each item is `(type . inside-element-p)`.
[[nodiscard]] AlVal xa_ref_ctr_scan_loop(auto stk, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto x = al_head(al_head(stk));
    const auto inel = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto parts = xa_ref_ctr_parts(x, nullptr);
    if (!al_is_null(parts)) {
      return xa_ref_ctr_scan_loop(
        al_cons(al_cons(al_nth(int64_t{2}, parts), true), al_cons(al_cons(al_nth(int64_t{1}, parts), true), rem)),
        (n + int64_t{1})
      );
    } else if (al_is_null(al_and(al_is_pair(x), [&]() -> AlVal { return xa_asm_proper_list_p(x); }))) {
      return xa_ref_ctr_scan_loop(rem, (n + int64_t{1}));
    } else if (al_equal(xa_list_len(x), int64_t{2}) && al_truthy(xa_rec_sym_is_p(al_head(x), "?"))) {
      return xa_ref_ctr_scan_loop(
        al_cons(al_cons(al_nth(int64_t{1}, x), inel), rem),
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_rec_type_p(x))) {
      return xa_ref_ctr_scan_loop(xa_ref_ctr_scan_rec(al_tail(x), rem), (n + int64_t{1}));
    } else if (al_truthy(inel) && al_truthy(xa_ref_spec_maybe_p(x))) {
      return true;
    } else {
      return xa_ref_ctr_scan_loop(rem, (n + int64_t{1}));
    }
  }
}

/// Pushes the field types of a record's items onto the container scan worklist (not as element positions).
[[nodiscard]] AlVal xa_ref_ctr_scan_rec(auto items, auto stk) {
  if (al_is_null(al_is_pair(items))) {
    return stk;
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_asm_proper_list_p(al_head(items))) &&
    (xa_list_len(al_head(items)) >= int64_t{2})) {
    return xa_ref_ctr_scan_rec(
      al_tail(items),
      al_cons(al_cons(al_head(al_reverse(al_head(items))), nullptr), stk)
    );
  } else {
    return xa_ref_ctr_scan_rec(al_tail(items), stk);
  }
}

/// Collects, as a lookup set, every generated `__xa_ref_all_<kind>` loop name the worklist `stk` of rewritten forms
/// mentions outside quoted data.
[[nodiscard]] AlVal xa_ref_ctr_used(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    const auto x = al_head(stk);
    if (al_is_sym(al_head(x)) &&
      al_truthy(xa_str_in(xa_ref_low(al_head(x)), "quote", "quasiquote"))) {
      return xa_ref_ctr_used(al_tail(stk), acc);
    } else {
      return xa_ref_ctr_used(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), acc);
    }
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(xa_ref_prefix_p(al_str(al_head(stk)), "__xa_ref_all_"))) {
    return xa_ref_ctr_used(al_tail(stk), xa_avl_put(al_str(al_head(stk)), true, acc));
  } else {
    return xa_ref_ctr_used(al_tail(stk), acc);
  }
}

/// Generated all-elements loop of one container kind: tail recursive, element reads through the shadow-proof
/// `__xa_b_` builtins (a `pvec` through the private stdlib readers `xa-pvec-len` / `xa-pvec-ref`, which no user
/// definition may replace, read inside the top-level helper so no local binding can shadow them either), and a map
/// checks each key and value test that is present.
[[nodiscard]] AlVal xa_ref_ctr_helper(auto nm) {
  if (al_equal(nm, "__xa_ref_all_list")) {
    return sexp(
      al_sym("def-"),
      al_sym("__xa_ref_all_list"),
      sexp(al_sym("xs"), al_sym("f")),
      sexp(
        al_sym("if"),
        sexp(al_sym("__xa_b_pairp"), al_sym("xs")),
        sexp(
          al_sym("if"),
          sexp(al_sym("__xa_b_funcall"), al_sym("f"), sexp(al_sym("__xa_b_car"), al_sym("xs"))),
          sexp(al_sym("__xa_ref_all_list"), sexp(al_sym("__xa_b_cdr"), al_sym("xs")), al_sym("f")),
          nullptr
        ),
        true
      )
    );
  } else if (al_equal(nm, "__xa_ref_all_vec")) {
    return al_list(
      al_sym("def-"),
      al_sym("__xa_ref_all_vec"),
      al_list(al_list(al_sym("v"), al_sym("&vec")), al_sym("f"), al_sym("i"), al_sym("n")),
      sexp(
        al_sym("if"),
        sexp(al_sym("__xa_b_fx<"), al_sym("i"), al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("__xa_b_funcall"),
            al_sym("f"),
            sexp(al_sym("__xa_b_at"), al_sym("v"), al_sym("i"))
          ),
          sexp(
            al_sym("__xa_ref_all_vec"),
            al_sym("v"),
            al_sym("f"),
            sexp(al_sym("__xa_b_fx+"), al_sym("i"), int64_t{1}),
            al_sym("n")
          ),
          nullptr
        ),
        true
      )
    );
  } else if (al_equal(nm, "__xa_ref_all_pvec")) {
    return sexp(
      al_sym("def-"),
      al_sym("__xa_ref_all_pvec"),
      sexp(al_sym("v"), al_sym("f")),
      sexp(
        al_sym("__xa_ref_all_pvec_l"),
        al_sym("v"),
        al_sym("f"),
        int64_t{0},
        sexp(al_sym("xa-pvec-len"), al_sym("v"))
      )
    );
  } else if (al_equal(nm, "__xa_ref_all_pvec_l")) {
    return sexp(
      al_sym("def-"),
      al_sym("__xa_ref_all_pvec_l"),
      sexp(al_sym("v"), al_sym("f"), al_sym("i"), al_sym("n")),
      sexp(
        al_sym("if"),
        sexp(al_sym("__xa_b_fx<"), al_sym("i"), al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("__xa_b_funcall"),
            al_sym("f"),
            sexp(al_sym("xa-pvec-ref"), al_sym("v"), al_sym("i"))
          ),
          sexp(
            al_sym("__xa_ref_all_pvec_l"),
            al_sym("v"),
            al_sym("f"),
            sexp(al_sym("__xa_b_fx+"), al_sym("i"), int64_t{1}),
            al_sym("n")
          ),
          nullptr
        ),
        true
      )
    );
  } else {
    return al_list(
      al_sym("def-"),
      al_sym("__xa_ref_all_map"),
      al_list(al_list(al_sym("m"), al_sym("&map")), al_sym("ks"), al_sym("kf"), al_sym("vf")),
      sexp(
        al_sym("if"),
        sexp(al_sym("__xa_b_pairp"), al_sym("ks")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("if"),
            sexp(al_sym("__xa_b_null"), al_sym("kf")),
            true,
            sexp(al_sym("__xa_b_funcall"), al_sym("kf"), sexp(al_sym("__xa_b_car"), al_sym("ks")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("if"),
              sexp(al_sym("__xa_b_null"), al_sym("vf")),
              true,
              sexp(
                al_sym("__xa_b_funcall"),
                al_sym("vf"),
                sexp(al_sym("__xa_b_map-get"), al_sym("m"), sexp(al_sym("__xa_b_car"), al_sym("ks")))
              )
            ),
            sexp(
              al_sym("__xa_ref_all_map"),
              al_sym("m"),
              sexp(al_sym("__xa_b_cdr"), al_sym("ks")),
              al_sym("kf"),
              al_sym("vf")
            ),
            nullptr
          ),
          nullptr
        ),
        true
      )
    );
  }
}

/// True when the unit already defines `nm` at top level (a second desugaring run over its own output).
[[nodiscard]] AlVal xa_ref_defines_p(auto forms, auto nm) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_sym(al_nth(int64_t{1}, al_head(forms))) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(forms))), nm)) {
    return true;
  } else {
    return xa_ref_defines_p(al_tail(forms), nm);
  }
}

/// Appends the generated loop of every container kind the rewritten unit references and does not define yet.
[[nodiscard]] AlVal xa_ref_ctr_add_helpers(auto forms) {
  const auto used = xa_ref_ctr_used(forms, nullptr);
  if (al_is_null(used)) {
    return forms;
  } else {
    return xa_append_fast(
      forms,
      xa_ref_ctr_helpers_for(
        al_list(
          "__xa_ref_all_list",
          "__xa_ref_all_vec",
          "__xa_ref_all_pvec",
          "__xa_ref_all_pvec_l",
          "__xa_ref_all_map"
        ),
        used,
        forms,
        nullptr
      )
    );
  }
}

/// Helper definitions for the used, not yet defined loop names of `nms`.
[[nodiscard]] AlVal xa_ref_ctr_helpers_for(auto nms, auto used, auto forms, auto acc) {
  if (al_is_null(nms)) {
    return al_reverse(acc);
  } else if (((!(al_is_null(xa_sb_has_p(al_head(nms), used)))) ||
      (al_equal(al_head(nms), "__xa_ref_all_pvec_l") &&
        (!(al_is_null(xa_sb_has_p("__xa_ref_all_pvec", used)))))) &&
    al_is_null(xa_ref_defines_p(forms, al_head(nms)))) {
    return xa_ref_ctr_helpers_for(
      al_tail(nms),
      used,
      forms,
      al_cons(xa_ref_ctr_helper(al_head(nms)), acc)
    );
  } else {
    return xa_ref_ctr_helpers_for(al_tail(nms), used, forms, acc);
  }
}

/// Value variable of a generated write check; reserved, so user code can neither bind nor capture it.
[[nodiscard]] AlVal xa_ref_wr_var() {
  return al_sym("__xa_rv");
}

/// Container parts `(kind key-type elem-type)` a declared binder type denotes, peeling `(? ...)` and following
/// container-alias chains; nil when the type is no container.
[[nodiscard]] AlVal xa_ref_wr_parts(auto rawt, auto rtab, auto tnames) {
  return xa_ref_ctr_parts(xa_ref_ctab_final(rawt, rtab, int64_t{0}), tnames);
}

/// Name a `let` / `let*` binding, `lambda` parameter or `bind` variable entry introduces (`x`, `(x T)`, `(x init)`,
/// `((x T) init)`), with its declared type when the entry carries one: `(name . type-or-nil)`, or nil.
[[nodiscard]] AlVal xa_ref_wr_bnd(auto b, auto let_p) {
  if (al_is_sym(b) && (!al_is_null(b))) {
    return al_cons(b, nullptr);
  } else if (al_is_null(al_is_pair(b))) {
    return nullptr;
  } else if (al_is_pair(al_head(b)) &&
    al_is_sym(al_head(al_head(b))) &&
    al_is_pair(al_tail(al_head(b)))) {
    return al_cons(al_head(al_head(b)), al_nth(int64_t{1}, al_head(b)));
  } else if (al_is_sym(al_head(b)) && al_truthy(let_p)) {
    return al_cons(al_head(b), nullptr);
  } else if (al_is_sym(al_head(b)) && al_is_pair(al_tail(b))) {
    return al_cons(al_head(b), al_nth(int64_t{1}, b));
  } else if (al_is_sym(al_head(b))) {
    return al_cons(al_head(b), nullptr);
  } else {
    return nullptr;
  }
}

/// Extends the write-check scope with one binder: a typed binder records its declared type, an untyped one
/// shadows any outer tracked binder of the same name.
[[nodiscard]] AlVal xa_ref_wr_env_add(auto env, auto nb) {
  if (al_is_null(nb) || al_is_null(al_head(nb))) {
    return env;
  } else {
    return xa_avl_put(
      xa_ref_low(al_head(nb)),
      al_if(al_is_null(al_tail(nb)), [&]() { return " ?sh"; }, [&]() { return al_tail(nb); }),
      env
    );
  }
}

/// Receiver a write or alias names, seen through `(progn ... last)` wrappers: the symbol or the original form.
[[nodiscard]] AlVal xa_ref_wr_recv(auto c) {
  if (al_is_pair(c) &&
    al_is_sym(al_head(c)) &&
    al_equal(xa_ref_low(al_head(c)), "progn") &&
    al_is_pair(al_tail(c)) &&
    al_truthy(xa_asm_proper_list_p(c))) {
    return xa_ref_wr_recv(al_head(al_reverse(c)));
  } else {
    return c;
  }
}

/// One `let` binding `(nm init)` as a scope entry: an untyped binding whose initializer names a tracked binder of
/// `oenv` (directly or through `progn`) inherits that binder's declared type, so `(let ((ys xs)) ...)` keeps the
/// write check; every other entry goes through `xa-ref-wr-bnd`.
[[nodiscard]] AlVal xa_ref_wr_let_bnd(auto b, auto oenv) {
  const auto init = [&]() -> AlVal {
    if (al_is_pair(b) &&
      al_is_sym(al_head(b)) &&
      al_is_pair(al_tail(b)) &&
      al_is_null(al_tail(al_tail(b)))) {
      return xa_ref_wr_recv(al_nth(int64_t{1}, b));
    } else {
      return nullptr;
    }
  }();
  const auto ty = al_if((al_is_sym(init) && (!al_is_null(init))), [&]() { return xa_sb_get_val(xa_ref_low(init), oenv); }, [&]() { return nullptr; });
  if (al_is_null(ty) || al_equal(ty, " ?sh")) {
    return xa_ref_wr_bnd(b, true);
  } else {
    return al_cons(al_head(b), ty);
  }
}

/// Extends `env` with every binding of a parallel `let` list, initializers read in the outer scope `oenv`.
[[nodiscard]] AlVal xa_ref_wr_env_lets(auto env, auto bs, auto oenv) {
  if (al_is_null(al_is_pair(bs))) {
    return env;
  } else {
    return xa_ref_wr_env_lets(
      xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(al_head(bs), oenv)),
      al_tail(bs),
      oenv
    );
  }
}

/// Extends the scope with every entry of a binding or parameter list.
[[nodiscard]] AlVal xa_ref_wr_env_adds(auto env, auto bs, auto let_p) {
  if (al_is_null(al_is_pair(bs))) {
    return env;
  } else {
    return xa_ref_wr_env_adds(
      xa_ref_wr_env_add(env, xa_ref_wr_bnd(al_head(bs), let_p)),
      al_tail(bs),
      let_p
    );
  }
}

/// Shadows every variable a pattern (a `match`/`recv-match`/`if-match`/`when-match` pattern or loop spec) binds,
/// handling `record` puns/sub-patterns and `(: pat T)` type patterns without shadowing default expressions or types.
[[nodiscard]] AlVal xa_ref_wr_env_shadow(auto stk, auto env) {
  if (al_is_null(stk)) {
    return env;
  } else if (al_is_pair(al_head(stk))) {
    const auto p = al_head(stk);
    const auto hn = al_if(al_is_sym(al_head(p)), [&]() { return xa_ref_low(al_head(p)); }, [&]() { return ""; });
    if (al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
      return xa_ref_wr_env_shadow(al_tail(stk), env);
    } else if (al_equal(hn, "record")) {
      return xa_ref_wr_env_shadow(xa_ref_fv_push_rec_items(al_tail(p), al_tail(stk)), env);
    } else if (al_equal(hn, ":") &&
      al_truthy(xa_asm_proper_list_p(p)) &&
      al_equal(xa_list_len(p), int64_t{3})) {
      return xa_ref_wr_env_shadow(al_cons(al_nth(int64_t{1}, p), al_tail(stk)), env);
    } else {
      return xa_ref_wr_env_shadow(al_cons(al_head(p), al_cons(al_tail(p), al_tail(stk))), env);
    }
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    return xa_ref_wr_env_shadow(al_tail(stk), xa_avl_put(xa_ref_low(al_head(stk)), " ?sh", env));
  } else {
    return xa_ref_wr_env_shadow(al_tail(stk), env);
  }
}

/// Plan items walking every element of `xs` as an expression under `env` (an improper tail stays verbatim).
[[nodiscard]] AlVal xa_ref_wr_items(auto xs, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, al_list(al_cons(al_sym("tail"), xs)));
  } else {
    return xa_ref_wr_items(al_tail(xs), env, al_cons(al_list(al_sym("e"), al_head(xs), env), acc));
  }
}

/// Plan items of a parallel `let` binding list: each initializer under the outer scope.
[[nodiscard]] AlVal xa_ref_wr_let_items(auto bs, auto env, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(bs))) {
    return xa_rev_prepend(acc, al_list(al_cons(al_sym("tail"), bs)));
  } else if (al_is_pair(al_head(bs)) &&
    al_truthy(xa_asm_proper_list_p(al_head(bs))) &&
    al_equal(xa_list_len(al_head(bs)), int64_t{2})) {
    return xa_ref_wr_let_items(
      al_tail(bs),
      env,
      al_cons(al_list(
        al_sym("s"),
        al_list(
          al_cons(al_sym("r"), al_head(al_head(bs))),
          al_list(al_sym("e"), al_nth(int64_t{1}, al_head(bs)), env)
        )
      ), acc)
    );
  } else {
    return xa_ref_wr_let_items(al_tail(bs), env, al_cons(al_cons(al_sym("r"), al_head(bs)), acc));
  }
}

/// Plan items of a sequential `let*` binding list: each initializer under the scope its predecessors extend;
/// returns `(items . body-env)`.
[[nodiscard]] AlVal xa_ref_wr_letstar_items(auto bs, auto env, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(al_reverse(acc), env);
  } else if (al_is_null(al_is_pair(bs))) {
    return al_cons(xa_rev_prepend(acc, al_list(al_cons(al_sym("tail"), bs))), env);
  } else if (al_is_pair(al_head(bs)) &&
    al_truthy(xa_asm_proper_list_p(al_head(bs))) &&
    al_equal(xa_list_len(al_head(bs)), int64_t{2})) {
    return xa_ref_wr_letstar_items(
      al_tail(bs),
      xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(al_head(bs), env)),
      al_cons(al_list(
        al_sym("s"),
        al_list(
          al_cons(al_sym("r"), al_head(al_head(bs))),
          al_list(al_sym("e"), al_nth(int64_t{1}, al_head(bs)), env)
        )
      ), acc)
    );
  } else {
    return xa_ref_wr_letstar_items(
      al_tail(bs),
      xa_ref_wr_env_add(env, xa_ref_wr_bnd(al_head(bs), true)),
      al_cons(al_cons(al_sym("r"), al_head(bs)), acc)
    );
  }
}

/// Plan items of `match` / `case` / `recv-match` clauses: a `match`/`recv-match` pattern walks record default
/// expressions under `env` and shadows its bound variables for the guard and body; `case` keys stay verbatim.
[[nodiscard]] AlVal xa_ref_wr_clause_items(auto cls, auto env, auto pat_p, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xa_rev_prepend(acc, al_list(al_cons(al_sym("tail"), cls)));
  } else if (al_is_pair(al_head(cls)) && al_truthy(xa_asm_proper_list_p(al_head(cls)))) {
    const auto cenv = al_if(al_truthy(pat_p), [&]() { return xa_ref_wr_env_shadow(al_list(al_head(al_head(cls))), env); }, [&]() { return env; });
    const auto hitem = al_if(al_truthy(pat_p), [&]() { return al_list(al_sym("p"), al_head(al_head(cls)), env); }, [&]() { return al_cons(al_sym("r"), al_head(al_head(cls))); });
    return xa_ref_wr_clause_items(
      al_tail(cls),
      env,
      pat_p,
      al_cons(al_list(
        al_sym("s"),
        al_cons(hitem, xa_ref_wr_items(al_tail(al_head(cls)), cenv, nullptr))
      ), acc)
    );
  } else {
    return xa_ref_wr_clause_items(
      al_tail(cls),
      env,
      pat_p,
      al_cons(al_cons(al_sym("r"), al_head(cls)), acc)
    );
  }
}

/// Plan items of `cond` clauses: every element of a clause (test and body) is walked as an expression, but the
/// clause list itself is never a call, so `(cond (vec-set xs 0 0) ...)` is not mistaken for a write.
[[nodiscard]] AlVal xa_ref_wr_cond_items(auto cls, auto env, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xa_rev_prepend(acc, al_list(al_cons(al_sym("tail"), cls)));
  } else if (al_is_pair(al_head(cls))) {
    return xa_ref_wr_cond_items(
      al_tail(cls),
      env,
      al_cons(al_list(al_sym("s"), xa_ref_wr_items(al_head(cls), env, nullptr)), acc)
    );
  } else {
    return xa_ref_wr_cond_items(
      al_tail(cls),
      env,
      al_cons(al_cons(al_sym("r"), al_head(cls)), acc)
    );
  }
}

/// Plan items of a `lambda`: parameters and an optional `-> T` stay verbatim, the body is walked under the
/// parameters' scope (a typed refined-container parameter is tracked).
[[nodiscard]] AlVal xa_ref_wr_lam_items(auto x, auto env) {
  const auto benv = xa_ref_wr_env_adds(env, al_nth(int64_t{1}, x), nullptr);
  const auto rest = al_tail(al_tail(x));
  const auto arrow = (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(xa_ref_low(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest)));
  return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_cons(al_sym("r"), al_nth(int64_t{1}, x)), al_if(al_truthy(arrow), [&]() { return al_cons(al_cons(al_sym("r"), al_head(rest)), al_cons(al_cons(al_sym("r"), al_nth(int64_t{1}, rest)), xa_ref_wr_items(al_tail(al_tail(rest)), benv, nullptr))); }, [&]() { return xa_ref_wr_items(rest, benv, nullptr); })));
}

/// Plan of the binding forms (`let`, `let*`, `par-let`, `lambda`, `bind`, `mv-let`) for the write-check walk.
[[nodiscard]] AlVal xa_ref_wr_plan_bind(auto x, auto hs, auto env) {
  if (al_equal(hs, "lambda")) {
    return xa_ref_wr_lam_items(x, env);
  } else if (al_truthy(xa_str_in(hs, "let", "par-let"))) {
    return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_list(al_sym("s"), xa_ref_wr_let_items(al_nth(int64_t{1}, x), env, nullptr)), xa_ref_wr_items(
      al_tail(al_tail(x)),
      xa_ref_wr_env_lets(env, al_nth(int64_t{1}, x), env),
      nullptr
    )));
  } else if (al_equal(hs, "let*")) {
    const auto r = xa_ref_wr_letstar_items(al_nth(int64_t{1}, x), env, nullptr);
    return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_list(al_sym("s"), al_head(r)), xa_ref_wr_items(al_tail(al_tail(x)), al_tail(r), nullptr)));
  } else {
    return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_cons(al_sym("r"), al_nth(int64_t{1}, x)), al_cons(al_list(al_sym("e"), al_nth(int64_t{2}, x), env), xa_ref_wr_items(
      al_tail(al_tail(al_tail(x))),
      xa_ref_wr_env_adds(env, al_nth(int64_t{1}, x), nullptr),
      nullptr
    ))));
  }
}

/// Plan of `if-some` / `when-some` for the write-check walk: tracks typed refined-container bindings in the
/// then-branch while keeping the else-branch under the outer scope `env`.
[[nodiscard]] AlVal xa_ref_wr_plan_some(auto x, auto hs, auto env) {
  const auto bs0 = al_nth(int64_t{1}, x);
  const auto rest = al_tail(al_tail(x));
  const auto is_if = al_equal(hs, "if-some");
  const auto then_es = [&]() -> AlVal {
    if (al_truthy(is_if)) {
      if (al_is_pair(rest)) {
        return al_list(al_head(rest));
      } else {
        return nullptr;
      }
    } else {
      return rest;
    }
  }();
  const auto else_es = al_if((al_truthy(is_if) && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
  if (al_is_pair(bs0) &&
    al_is_sym(al_head(bs0)) &&
    al_truthy(xa_asm_proper_list_p(bs0)) &&
    al_equal(xa_list_len(bs0), int64_t{2})) {
    const auto benv = xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(bs0, env));
    return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_list(
      al_sym("s"),
      al_list(
        al_cons(al_sym("r"), al_head(bs0)),
        al_list(al_sym("e"), al_nth(int64_t{1}, bs0), env)
      )
    ), xa_append_fast(
      xa_ref_wr_items(then_es, benv, nullptr),
      xa_ref_wr_items(else_es, env, nullptr)
    )));
  } else if (al_is_pair(bs0)) {
    const auto r = xa_ref_wr_letstar_items(bs0, env, nullptr);
    return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_list(al_sym("s"), al_head(r)), xa_append_fast(
      xa_ref_wr_items(then_es, al_tail(r), nullptr),
      xa_ref_wr_items(else_es, env, nullptr)
    )));
  } else {
    return xa_ref_wr_items(x, env, nullptr);
  }
}

/// Plan of `if-match` / `when-match` for the write-check walk: walks record pattern defaults and the scrutinee
/// under `env`, shadows pattern binders in the then-branch, and keeps any else-branch under `env`.
[[nodiscard]] AlVal xa_ref_wr_plan_ifm(auto x, auto hs, auto env) {
  const auto pat = al_nth(int64_t{1}, x);
  const auto scrut = al_nth(int64_t{2}, x);
  const auto rest = al_tail(al_tail(al_tail(x)));
  const auto is_if = al_equal(hs, "if-match");
  const auto penv = xa_ref_wr_env_shadow(al_list(pat), env);
  const auto then_es = [&]() -> AlVal {
    if (al_truthy(is_if)) {
      if (al_is_pair(rest)) {
        return al_list(al_head(rest));
      } else {
        return nullptr;
      }
    } else {
      return rest;
    }
  }();
  const auto else_es = al_if((al_truthy(is_if) && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
  return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_list(al_sym("p"), pat, env), al_cons(al_list(al_sym("e"), scrut, env), xa_append_fast(
    xa_ref_wr_items(then_es, penv, nullptr),
    xa_ref_wr_items(else_es, env, nullptr)
  ))));
}

/// Plan items of one pair node: how each element is rebuilt (`r` verbatim, `e` walked under a scope, `p` pattern
/// walked for record defaults, `s` a nested list of items, `tail` an improper tail). Quoted data is never walked.
[[nodiscard]] AlVal xa_ref_wr_plan(auto x, auto env) {
  const auto hs = al_if(al_is_sym(al_head(x)), [&]() { return xa_ref_low(al_head(x)); }, [&]() { return ""; });
  if (al_is_null(xa_asm_proper_list_p(x))) {
    return xa_ref_wr_items(x, env, nullptr);
  } else if (al_truthy(xa_str_in(hs, "quote", "quasiquote"))) {
    return nullptr;
  } else if (al_truthy(xa_str_in(hs, "let", "let*", "par-let", "lambda")) &&
    al_is_pair(al_tail(x)) &&
    al_is_pair(al_tail(al_tail(x)))) {
    return xa_ref_wr_plan_bind(x, hs, env);
  } else if (al_truthy(xa_str_in(hs, "bind", "mv-let")) && (xa_list_len(x) >= int64_t{3})) {
    return xa_ref_wr_plan_bind(x, hs, env);
  } else if (al_truthy(xa_str_in(hs, "if-some", "when-some")) && (xa_list_len(x) >= int64_t{3})) {
    return xa_ref_wr_plan_some(x, hs, env);
  } else if (al_truthy(xa_str_in(hs, "if-match", "when-match")) && (xa_list_len(x) >= int64_t{4})) {
    return xa_ref_wr_plan_ifm(x, hs, env);
  } else if (al_truthy(xa_str_in(hs, "match", "case")) && al_is_pair(al_tail(x))) {
    return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_list(al_sym("e"), al_nth(int64_t{1}, x), env), xa_ref_wr_clause_items(al_tail(al_tail(x)), env, al_equal(hs, "match"), nullptr)));
  } else if (al_equal(hs, "recv-match")) {
    return al_cons(al_cons(al_sym("r"), al_head(x)), xa_ref_wr_clause_items(al_tail(x), env, true, nullptr));
  } else if (al_equal(hs, "cond")) {
    return al_cons(al_cons(al_sym("r"), al_head(x)), xa_ref_wr_cond_items(al_tail(x), env, nullptr));
  } else if (al_truthy(xa_str_in(hs, "for", "dolist", "dotimes", "do")) && al_is_pair(al_tail(x))) {
    const auto benv = xa_ref_wr_env_shadow(al_list(al_nth(int64_t{1}, x)), env);
    return al_cons(al_cons(al_sym("r"), al_head(x)), al_cons(al_cons(al_sym("r"), al_nth(int64_t{1}, x)), xa_ref_wr_items(al_tail(al_tail(x)), benv, nullptr)));
  } else {
    return xa_ref_wr_items(x, env, nullptr);
  }
}

/// Wraps a written element `expr` in the `__xa_contract_check` marker testing it against `etype` (lowered to an
/// active check under `--check-contracts`, to `expr` itself otherwise); unchanged when `etype` is unrefined.
[[nodiscard]] AlVal xa_ref_wr_wrap(auto expr, auto etype, auto cx, auto hs, auto nm) {
  const auto p = [&]() -> AlVal {
    if (al_is_null(etype)) {
      return nullptr;
    } else {
      return xa_ref_type_pred(
        etype,
        xa_ref_wr_var(),
        al_nth(int64_t{0}, cx),
        al_nth(int64_t{1}, cx),
        al_nth(int64_t{2}, cx),
        al_nth(int64_t{3}, cx)
      );
    }
  }();
  if (al_is_null(p)) {
    return expr;
  } else {
    return al_list(
      al_sym("__xa_contract_check"),
      expr,
      xa_ref_wr_var(),
      al_tail(p),
      al_cat("Contract violation: ", al_cat(hs, al_cat(" element written into ", al_cat(al_str(nm), " failed refinement check"))))
    );
  }
}

/// Rewrites one rebuilt write `(vec-set c i v)`, `(vec-push c v)`, `(vec-append c other)`, `(put c k v)`,
/// `(map-put m k v)`, `(pvec-set c i v)`, `(pvec-push c v)` or `(map-merge m other)`, also called through
/// `(funcall vec-set ...)`, whose container is a binder in scope with a refined-element container type, so the written
/// key and element are checked; every other node is returned unchanged.
[[nodiscard]] AlVal xa_ref_wr_fix(auto node, auto env, auto cx) {
  const auto hs = al_if((al_is_pair(node) && al_is_sym(al_head(node))), [&]() { return xa_ref_low(al_head(node)); }, [&]() { return ""; });
  if (al_equal(hs, "funcall") &&
    al_is_pair(al_tail(node)) &&
    al_is_sym(al_nth(int64_t{1}, node)) &&
    (!(al_is_null(al_nth(int64_t{1}, node)))) &&
    al_is_null(xa_sb_get_val("funcall", env))) {
    return al_cons(al_head(node), xa_ref_wr_fix_direct(al_tail(node), env, cx));
  } else {
    return xa_ref_wr_fix_direct(node, env, cx);
  }
}

/// Looks up the container parts `(kind key-type elem-type)` of receiver expression `c` in scope `env`, or nil.
[[nodiscard]] AlVal xa_ref_wr_recv_parts(auto c, auto hs, auto env, auto cx) {
  const auto rc = xa_ref_wr_recv(c);
  const auto ty = al_if((al_is_sym(rc) && (!al_is_null(rc)) && al_is_null(xa_sb_get_val(hs, env))), [&]() { return xa_sb_get_val(xa_ref_low(rc), env); }, [&]() { return nullptr; });
  if (al_is_null(ty) || al_equal(ty, " ?sh")) {
    return nullptr;
  } else {
    return al_cons(rc, xa_ref_wr_parts(ty, al_nth(int64_t{0}, cx), al_nth(int64_t{1}, cx)));
  }
}

/// Rewrites a 2-container merge/append `(vec-append a b)` or `(map-merge a b)` checking whichever operand joins a
/// refined binder of matching container kind `want` (`"vec"` or `"map"`).
[[nodiscard]] AlVal xa_ref_wr_merge_fix(auto node, auto hs, auto want, auto env, auto cx) {
  const auto a = al_nth(int64_t{1}, node);
  const auto b = al_nth(int64_t{2}, node);
  const auto pa = xa_ref_wr_recv_parts(a, hs, env, cx);
  const auto pb = xa_ref_wr_recv_parts(b, hs, env, cx);
  const auto a_ok = ((!al_is_null(pa)) &&
    (!al_is_null(al_tail(pa))) &&
    al_equal(al_nth(int64_t{0}, al_tail(pa)), want));
  const auto b_ok = ((!al_is_null(pb)) &&
    (!al_is_null(al_tail(pb))) &&
    al_equal(al_nth(int64_t{0}, al_tail(pb)), want));
  if (al_truthy(a_ok) && al_truthy(b_ok)) {
    return al_list(
      al_head(node),
      xa_ref_wr_wrap_all(a, al_tail(pb), cx, hs, al_head(pb)),
      xa_ref_wr_wrap_all(b, al_tail(pa), cx, hs, al_head(pa))
    );
  } else if (al_truthy(a_ok)) {
    return al_list(al_head(node), a, xa_ref_wr_wrap_all(b, al_tail(pa), cx, hs, al_head(pa)));
  } else if (al_truthy(b_ok)) {
    return al_list(al_head(node), xa_ref_wr_wrap_all(a, al_tail(pb), cx, hs, al_head(pb)), b);
  } else {
    return node;
  }
}

/// `xa-ref-wr-fix` of a direct call node (also the callee-and-arguments tail of `(funcall vec-set ...)`): the
/// container is a refined binder in scope, named directly or through `progn` (and an untyped `let` alias of one,
/// see `xa-ref-wr-let-bnd`). `(map-merge a b)` and `(vec-append a b)` check entries joined into a refined binder.
[[nodiscard]] AlVal xa_ref_wr_fix_direct(auto node, auto env, auto cx) {
  const auto hs = al_if((al_is_pair(node) && al_is_sym(al_head(node))), [&]() { return xa_ref_low(al_head(node)); }, [&]() { return ""; });
  const auto n = [&]() -> AlVal {
    if (al_truthy(xa_str_in(
      hs,
      "vec-set",
      "vec-push",
      "vec-append",
      "put",
      "map-put",
      "pvec-set",
      "pvec-push",
      "map-merge"
    ))) {
      return xa_list_len(node);
    } else {
      return int64_t{0};
    }
  }();
  if (al_equal(n, int64_t{3}) && al_equal(hs, "vec-append")) {
    return xa_ref_wr_merge_fix(node, hs, "vec", env, cx);
  } else if (al_equal(n, int64_t{3}) && al_equal(hs, "map-merge")) {
    return xa_ref_wr_merge_fix(node, hs, "map", env, cx);
  } else if (n <= int64_t{2}) {
    return node;
  } else {
    const auto c = al_nth(int64_t{1}, node);
    const auto rp = xa_ref_wr_recv_parts(c, hs, env, cx);
    const auto rc = al_if(al_is_null(rp), [&]() { return nullptr; }, [&]() { return al_head(rp); });
    const auto parts = al_if(al_is_null(rp), [&]() { return nullptr; }, [&]() { return al_tail(rp); });
    const auto kind = al_if(al_is_null(parts), [&]() { return ""; }, [&]() { return al_nth(int64_t{0}, parts); });
    if (al_equal(n, int64_t{4}) &&
      al_equal(kind, "vec") &&
      al_truthy(xa_str_in(hs, "vec-set", "put"))) {
      return al_list(
        al_head(node),
        c,
        al_nth(int64_t{2}, node),
        xa_ref_wr_wrap(al_nth(int64_t{3}, node), al_nth(int64_t{2}, parts), cx, hs, rc)
      );
    } else if (al_equal(n, int64_t{3}) && al_equal(kind, "vec") && al_equal(hs, "vec-push")) {
      return al_list(
        al_head(node),
        c,
        xa_ref_wr_wrap(al_nth(int64_t{2}, node), al_nth(int64_t{2}, parts), cx, hs, rc)
      );
    } else if (al_equal(n, int64_t{4}) &&
      al_equal(kind, "map") &&
      al_truthy(xa_str_in(hs, "put", "map-put"))) {
      return al_list(
        al_head(node),
        c,
        xa_ref_wr_wrap(al_nth(int64_t{2}, node), al_nth(int64_t{1}, parts), cx, hs, rc),
        xa_ref_wr_wrap(al_nth(int64_t{3}, node), al_nth(int64_t{2}, parts), cx, hs, rc)
      );
    } else if (al_equal(n, int64_t{4}) && al_equal(kind, "pvec") && al_equal(hs, "pvec-set")) {
      return al_list(
        al_head(node),
        c,
        al_nth(int64_t{2}, node),
        xa_ref_wr_wrap(al_nth(int64_t{3}, node), al_nth(int64_t{2}, parts), cx, hs, rc)
      );
    } else if (al_equal(n, int64_t{3}) && al_equal(kind, "pvec") && al_equal(hs, "pvec-push")) {
      return al_list(
        al_head(node),
        c,
        xa_ref_wr_wrap(al_nth(int64_t{2}, node), al_nth(int64_t{2}, parts), cx, hs, rc)
      );
    } else {
      return node;
    }
  }
}

/// Wraps a whole merged-in map `expr` in a `__xa_contract_check` of the refined map's all-entries predicate.
[[nodiscard]] AlVal xa_ref_wr_wrap_all(auto expr, auto parts, auto cx, auto hs, auto nm) {
  const auto p = xa_ref_ctr_pred(
    parts,
    xa_ref_wr_var(),
    al_nth(int64_t{0}, cx),
    al_nth(int64_t{1}, cx),
    al_nth(int64_t{2}, cx),
    al_nth(int64_t{3}, cx)
  );
  if (al_is_null(p)) {
    return expr;
  } else {
    return al_list(
      al_sym("__xa_contract_check"),
      expr,
      xa_ref_wr_var(),
      p,
      al_cat("Contract violation: ", al_cat(hs, al_cat(" entries merged into ", al_cat(al_str(nm), " failed refinement check"))))
    );
  }
}

/// Starts walking expression `x` under scope `env`: a leaf or quoted datum is a finished value, a pair pushes a
/// node frame `(n items acc env tail)` holding its rebuild plan.
[[nodiscard]] AlVal xa_ref_wr_eval(auto x, auto env, auto cx, auto kstk) {
  if (al_is_null(al_is_pair(x))) {
    return xa_ref_wr_cont(x, cx, kstk);
  } else if (al_is_sym(al_head(x)) &&
    al_truthy(xa_str_in(xa_ref_low(al_head(x)), "quote", "quasiquote"))) {
    return xa_ref_wr_cont(x, cx, kstk);
  } else {
    return xa_ref_wr_step(
      cx,
      al_cons(al_list(al_sym("n"), xa_ref_wr_plan(x, env), nullptr, env, nullptr), kstk)
    );
  }
}

/// Plan items walking sub-patterns of a compound pattern for nested record default expressions.
[[nodiscard]] AlVal xa_ref_wr_pat_items(auto xs, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, al_list(al_cons(al_sym("tail"), xs)));
  } else {
    return xa_ref_wr_pat_items(
      al_tail(xs),
      env,
      al_cons(al_list(al_sym("p"), al_head(xs), env), acc)
    );
  }
}

/// Plan items walking `(record ...)` field items: default expressions (`n = 4`) are walked as code under `env`,
/// nested sub-patterns (`n = 2` / `n = 3`) are walked as patterns, and keys/puns/`&open` stay verbatim.
[[nodiscard]] AlVal xa_ref_wr_pat_rec_items(auto its, auto env, auto acc) {
  if (al_is_null(its)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(its))) {
    return xa_rev_prepend(acc, al_list(al_cons(al_sym("tail"), its)));
  } else if (al_is_null(al_is_pair(al_head(its))) || al_is_null(xa_asm_proper_list_p(al_head(its)))) {
    return xa_ref_wr_pat_rec_items(
      al_tail(its),
      env,
      al_cons(al_cons(al_sym("r"), al_head(its)), acc)
    );
  } else {
    const auto it = al_head(its);
    const auto n = xa_list_len(it);
    const auto item = [&]() -> AlVal {
      if (al_equal(n, int64_t{4})) {
        return al_list(
          al_sym("s"),
          al_list(
            al_cons(al_sym("r"), al_nth(int64_t{0}, it)),
            al_cons(al_sym("r"), al_nth(int64_t{1}, it)),
            al_cons(al_sym("r"), al_nth(int64_t{2}, it)),
            al_list(al_sym("e"), al_nth(int64_t{3}, it), env)
          )
        );
      } else if (al_equal(n, int64_t{3})) {
        return al_list(
          al_sym("s"),
          al_list(
            al_cons(al_sym("r"), al_nth(int64_t{0}, it)),
            al_cons(al_sym("r"), al_nth(int64_t{1}, it)),
            al_list(al_sym("p"), al_nth(int64_t{2}, it), env)
          )
        );
      } else if (al_equal(n, int64_t{2})) {
        return al_list(
          al_sym("s"),
          al_list(
            al_cons(al_sym("r"), al_nth(int64_t{0}, it)),
            al_list(al_sym("p"), al_nth(int64_t{1}, it), env)
          )
        );
      } else {
        return al_cons(al_sym("r"), it);
      }
    }();
    return xa_ref_wr_pat_rec_items(al_tail(its), env, al_cons(item, acc));
  }
}

/// Walks a pattern `p` for record default expressions under `env`, skipping patterns with no record/type slots.
[[nodiscard]] AlVal xa_ref_wr_pat(auto p, auto env, auto cx, auto kstk) {
  if (al_is_null(al_is_pair(p)) || al_is_null(xa_mpat_pslots_p(p))) {
    return xa_ref_wr_cont(p, cx, kstk);
  } else {
    const auto hn = xa_mpat_hn(p);
    if (al_equal(hn, "record")) {
      return xa_ref_wr_step(
        cx,
        al_cons(al_list(
          al_sym("s"),
          al_cons(al_cons(al_sym("r"), al_head(p)), xa_ref_wr_pat_rec_items(al_tail(p), env, nullptr)),
          nullptr,
          nullptr,
          nullptr
        ), kstk)
      );
    } else if (al_equal(hn, ":") &&
      al_truthy(xa_asm_proper_list_p(p)) &&
      al_equal(xa_list_len(p), int64_t{3})) {
      return xa_ref_wr_step(
        cx,
        al_cons(al_list(
          al_sym("s"),
          al_list(
            al_cons(al_sym("r"), al_head(p)),
            al_list(al_sym("p"), al_nth(int64_t{1}, p), env),
            al_cons(al_sym("r"), al_nth(int64_t{2}, p))
          ),
          nullptr,
          nullptr,
          nullptr
        ), kstk)
      );
    } else {
      return xa_ref_wr_step(
        cx,
        al_cons(al_list(
          al_sym("s"),
          al_cons(al_cons(al_sym("r"), al_head(p)), xa_ref_wr_pat_items(al_tail(p), env, nullptr)),
          nullptr,
          nullptr,
          nullptr
        ), kstk)
      );
    }
  }
}

/// Advances the top frame by one plan item; a finished node frame is rebuilt and passed through
/// `xa-ref-wr-fix`, a finished nested list frame is rebuilt as is.
[[nodiscard]] AlVal xa_ref_wr_step(auto cx, auto kstk) {
  const auto fr = al_head(kstk);
  const auto items = al_nth(int64_t{1}, fr);
  const auto acc = al_nth(int64_t{2}, fr);
  const auto rem = al_tail(kstk);
  if (al_is_null(items)) {
    const auto v = xa_rev_prepend(acc, al_nth(int64_t{4}, fr));
    return xa_ref_wr_cont(
      al_if(al_eq(al_head(fr), al_sym("n")), [&]() { return xa_ref_wr_fix(v, al_nth(int64_t{3}, fr), cx); }, [&]() { return v; }),
      cx,
      rem
    );
  } else {
    const auto it = al_head(items);
    const auto nfr = al_list(
      al_head(fr),
      al_tail(items),
      acc,
      al_nth(int64_t{3}, fr),
      al_nth(int64_t{4}, fr)
    );
    if (al_eq(al_head(it), al_sym("r"))) {
      return xa_ref_wr_step(
        cx,
        al_cons(al_list(
          al_head(fr),
          al_tail(items),
          al_cons(al_tail(it), acc),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr)
        ), rem)
      );
    } else if (al_eq(al_head(it), al_sym("tail"))) {
      return xa_ref_wr_step(
        cx,
        al_cons(al_list(al_head(fr), al_tail(items), acc, al_nth(int64_t{3}, fr), al_tail(it)), rem)
      );
    } else if (al_eq(al_head(it), al_sym("s"))) {
      return xa_ref_wr_step(
        cx,
        al_cons(al_list(al_sym("s"), al_nth(int64_t{1}, it), nullptr, nullptr, nullptr), al_cons(nfr, rem))
      );
    } else if (al_eq(al_head(it), al_sym("p"))) {
      return xa_ref_wr_pat(al_nth(int64_t{1}, it), al_nth(int64_t{2}, it), cx, al_cons(nfr, rem));
    } else {
      return xa_ref_wr_eval(al_nth(int64_t{1}, it), al_nth(int64_t{2}, it), cx, al_cons(nfr, rem));
    }
  }
}

/// Hands a finished value to the frame below it (or returns it when the stack is empty).
[[nodiscard]] AlVal xa_ref_wr_cont(auto v, auto cx, auto kstk) {
  if (al_is_null(kstk)) {
    return v;
  } else {
    const auto fr = al_head(kstk);
    return xa_ref_wr_step(
      cx,
      al_cons(al_list(
        al_head(fr),
        al_nth(int64_t{1}, fr),
        al_cons(v, al_nth(int64_t{2}, fr)),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr)
      ), al_tail(kstk))
    );
  }
}

/// True when a definition's parameters declare a container type, the cheap gate for the write-check walk.
[[nodiscard]] AlVal xa_ref_wr_any_ctr_p(auto ps, auto rtab, auto tnames) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    (!(al_is_null(xa_ref_wr_parts(al_nth(int64_t{1}, al_head(ps)), rtab, tnames))))) {
    return true;
  } else {
    return xa_ref_wr_any_ctr_p(al_tail(ps), rtab, tnames);
  }
}

/// True when a body mentions a lambda or typed binder that may declare a container (a cheap textual gate: any
/// `lambda`, `let`, `let*`, `par-let`, `bind`, `mv-let`, `if-some` or `when-some` head outside quoted data).
[[nodiscard]] AlVal xa_ref_wr_binders_p(auto stk, auto n) {
  if (al_is_null(stk) || (n > int64_t{200000})) {
    return (n > int64_t{200000});
  } else if (al_is_pair(al_head(stk))) {
    const auto x = al_head(stk);
    if (al_is_sym(al_head(x)) &&
      al_truthy(xa_str_in(xa_ref_low(al_head(x)), "quote", "quasiquote"))) {
      return xa_ref_wr_binders_p(al_tail(stk), (n + int64_t{1}));
    } else if (al_is_sym(al_head(x)) &&
      al_truthy(xa_str_in(
        xa_ref_low(al_head(x)),
        "lambda",
        "let",
        "let*",
        "par-let",
        "bind",
        "mv-let",
        "if-some",
        "when-some"
      ))) {
      return true;
    } else {
      return xa_ref_wr_binders_p(
        al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))),
        (n + int64_t{1})
      );
    }
  } else {
    return xa_ref_wr_binders_p(al_tail(stk), (n + int64_t{1}));
  }
}

/// Write-check walk of one definition body (a list of forms) under the scope of its raw parameter list `ps`.
[[nodiscard]] AlVal xa_ref_wr_body(auto body, auto ps, auto rtab, auto tnames, auto tpset, auto ctx) {
  if (al_is_null(xa_ref_wr_any_ctr_p(ps, rtab, tnames)) &&
    al_is_null(xa_ref_wr_binders_p(al_list(body), int64_t{0}))) {
    return body;
  } else {
    return xa_ref_wr_eval(
      body,
      xa_ref_wr_env_adds(nullptr, ps, nullptr),
      al_list(rtab, tnames, tpset, ctx),
      nullptr
    );
  }
}

/// Node budget of one serialized refinement mark, so a hostile interface record cannot make validation loop.
[[nodiscard]] AlVal xa_ref_mark_lim() {
  return int64_t{4096};
}

/// True when the worklist `stk` holds no symbol in the reserved `__xa_` namespace and fits the node budget.
[[nodiscard]] AlVal xa_ref_mark_clean_p(auto stk, auto n) {
  if (al_is_null(stk)) {
    return true;
  } else if (n > xa_ref_mark_lim()) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xa_ref_mark_clean_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      (n + int64_t{1})
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(xa_ref_prefix_p(xa_ref_low(al_head(stk)), "__xa_"))) {
    return nullptr;
  } else {
    return xa_ref_mark_clean_p(al_tail(stk), (n + int64_t{1}));
  }
}

/// Fails closed on a malformed refinement mark of foreign alias `nm`.
[[nodiscard]] AlVal xa_ref_mark_err(auto nm) {
  throw std::runtime_error(al_str(al_cat("Type error: malformed refinement predicate in __xa_type_meta record for ", nm)));
}

/// Validates one serialized chain level `(binder pred ...)` of foreign alias `nm` exactly as a local refined alias
/// is validated (binder shape, predicate grammar, free variables, and the frontend's internal-op scan).
[[nodiscard]] AlVal xa_ref_chk_level(auto lv, auto nm) {
  if (al_is_null(al_and(
    al_is_pair(lv),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(lv),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(lv) >= int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                xa_ref_binder_sym_p(al_head(lv)),
                [&]() -> AlVal {
                  return xa_ref_preds_shape_p(al_tail(lv));
                }
              );
            }
          );
        }
      );
    }
  ))) {
    return xa_ref_mark_err(nm);
  } else {
    [[maybe_unused]] const auto _fv = xa_ref_fv_chk_preds(al_tail(lv), al_head(lv), al_cat("type ", nm), nullptr);
    [[maybe_unused]] const auto _fe = xa_fe_scan_forms_opts(al_tail(lv), nullptr);
    return true;
  }
}

/// Validates every chain level of a `(refine lv ...)` mark.
[[nodiscard]] AlVal xa_ref_chk_levels(auto lvs, auto nm) {
  if (al_is_null(lvs)) {
    return true;
  } else if (al_is_null(al_is_pair(lvs))) {
    return xa_ref_mark_err(nm);
  } else {
    [[maybe_unused]] const auto _l = xa_ref_chk_level(al_head(lvs), nm);
    return xa_ref_chk_levels(al_tail(lvs), nm);
  }
}

/// Validates slot 5 of a foreign `__xa_type_meta`: `(refine lv ...)` (a refined alias with its base-first chain
/// levels) or `(ctr T)` (a container alias whose raw target carries element refinements); returns the mark.
[[nodiscard]] AlVal xa_ref_chk_mark(auto nm, auto mark) {
  if (al_is_null(al_and(
    al_is_pair(mark),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(mark),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(mark)),
            [&]() -> AlVal {
              return xa_ref_mark_clean_p(al_list(mark), int64_t{0});
            }
          );
        }
      );
    }
  ))) {
    return xa_ref_mark_err(nm);
  } else if (al_is_sym(al_head(mark)) && al_equal(xa_ref_low(al_head(mark)), "refine")) {
    [[maybe_unused]] const auto _c = xa_ref_chk_levels(al_tail(mark), nm);
    return mark;
  } else if (al_is_sym(al_head(mark)) &&
    al_equal(xa_ref_low(al_head(mark)), "ctr") &&
    al_is_null(al_tail(al_tail(mark))) &&
    al_truthy(xa_ref_mark_top_type_p(al_nth(int64_t{1}, mark)))) {
    [[maybe_unused]] const auto _t = xa_ref_chk_type_mark(al_list(al_nth(int64_t{1}, mark)), nm, int64_t{0});
    return mark;
  } else {
    return xa_ref_mark_err(nm);
  }
}

/// True for the top of a `(ctr T)` mark: a non-borrow container, a nullable `(? container)` or `(? Name)`, or a record form.
[[nodiscard]] AlVal xa_ref_mark_top_type_p(auto x) {
  const auto uw = xa_ref_unwrap_opt(x, int64_t{0});
  const auto t0 = al_head(uw);
  return al_and(
    al_is_null(xa_bor_type_p(t0)),
    [&]() -> AlVal {
      return al_or(
        xa_rec_type_p(t0),
        [&]() -> AlVal {
          return (((al_tail(uw) > int64_t{0}) && al_is_sym(t0) && (!al_is_null(t0)) && (!(al_eq(t0, true)))) ||
            ((!(al_is_null(xa_ref_ctr_parts(t0, nullptr)))) &&
              (!(al_equal(al_head(xa_ref_ctr_parts(t0, nullptr)), "uniq")))));
        }
      );
    }
  );
}

/// Validates every type node of a `(ctr T)` mark: names, length indices, containers (never unique or borrow), `(? T)`,
/// record forms and inline refinement specs, each spec's predicates checked like a `(refine ...)` level.
[[nodiscard]] AlVal xa_ref_chk_type_mark(auto stk, auto nm, auto n) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (n > xa_ref_mark_lim()) {
      return xa_ref_mark_err(nm);
    } else if (al_truthy(xa_bor_type_p(x))) {
      return xa_ref_mark_err(nm);
    } else if (al_is_sym(x) || al_truthy(xa_ref_len_idx_p(x))) {
      return xa_ref_chk_type_mark(rem, nm, (n + int64_t{1}));
    } else if (al_is_null(al_and(al_is_pair(x), [&]() -> AlVal { return xa_asm_proper_list_p(x); }))) {
      return xa_ref_mark_err(nm);
    } else if (!(al_is_null(xa_ref_ctr_parts(x, nullptr)))) {
      if (al_equal(al_head(xa_ref_ctr_parts(x, nullptr)), "uniq")) {
        return xa_ref_mark_err(nm);
      } else {
        return xa_ref_chk_type_mark(xa_append_fast(al_tail(x), rem), nm, (n + int64_t{1}));
      }
    } else if (al_equal(xa_list_len(x), int64_t{2}) && al_truthy(xa_rec_sym_is_p(al_head(x), "?"))) {
      return xa_ref_chk_type_mark(al_cons(al_nth(int64_t{1}, x), rem), nm, (n + int64_t{1}));
    } else if (al_truthy(xa_rec_type_p(x))) {
      return xa_ref_chk_type_mark(xa_rec_ref_scan_items(al_tail(x), rem), nm, (n + int64_t{1}));
    } else if (al_equal(xa_ref_spec_kind(x, nullptr, nullptr), int64_t{2})) {
      [[maybe_unused]] const auto _l = xa_ref_chk_level(al_cons(al_nth(int64_t{1}, x), al_tail(al_tail(x))), nm);
      return xa_ref_chk_type_mark(al_cons(al_head(x), rem), nm, (n + int64_t{1}));
    } else {
      return xa_ref_mark_err(nm);
    }
  }
}

/// Shallow shape of a slot-5 refinement mark, the interface-reader check (`xa-ta-valid-meta-p`); the full
/// validation runs when a unit's refinement pass seeds itself from the record (`xa-ref-chk-mark`).
[[nodiscard]] AlVal xa_ref_mark_shape_p(auto mark) {
  return al_and(
    al_is_pair(mark),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(mark),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(mark)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(mark)),
                [&]() -> AlVal {
                  return xa_str_in(xa_ref_low(al_head(mark)), "refine", "ctr");
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Raw foreign alias tables `(alias-table . container-table)` read from the sibling interface metas `ifm`: every
/// `__xa_type_meta` maps to `(own-levels . target)` (own levels from a validated `(refine ...)` mark, else nil), and a
/// validated `(ctr T)` mark maps the alias to its raw container target.
[[nodiscard]] AlVal xa_ref_foreign_raw(auto ifm, auto at, auto ct) {
  if (al_is_null(al_is_pair(ifm))) {
    return al_cons(at, ct);
  } else {
    const auto m = al_head(ifm);
    if (al_is_pair(m) &&
      al_is_sym(al_head(m)) &&
      al_equal(xa_ref_low(al_head(m)), "__xa_type_meta") &&
      al_truthy(xa_asm_proper_list_p(m)) &&
      (xa_list_len(m) >= int64_t{5}) &&
      al_is_str(al_nth(int64_t{1}, m))) {
      const auto nm = al_string_downcase(al_nth(int64_t{1}, m));
      const auto mark = al_if((al_equal(xa_list_len(m), int64_t{6}) && al_is_pair(al_nth(int64_t{5}, m))), [&]() { return xa_ref_chk_mark(nm, al_nth(int64_t{5}, m)); }, [&]() { return nullptr; });
      const auto refp = ((!al_is_null(mark)) && al_equal(xa_ref_low(al_head(mark)), "refine"));
      const auto at1 = xa_avl_put(
        nm,
        al_cons(al_if(al_truthy(refp), [&]() { return al_tail(mark); }, [&]() { return nullptr; }), al_nth(int64_t{4}, m)),
        at
      );
      const auto ctgt = [&]() -> AlVal {
        if (al_truthy(refp)) {
          return nullptr;
        } else if (!al_is_null(mark)) {
          return al_nth(int64_t{1}, mark);
        } else {
          return xa_ref_plain_ctr_target(al_nth(int64_t{4}, m));
        }
      }();
      return xa_ref_foreign_raw(
        al_tail(ifm),
        at1,
        al_if(al_is_null(ctgt), [&]() { return ct; }, [&]() { return xa_avl_put(nm, ctgt, ct); })
      );
    } else {
      return xa_ref_foreign_raw(al_tail(ifm), at, ct);
    }
  }
}

/// Container-alias table target an UNMARKED foreign alias contributes: its target when it is an alias name, a
/// nullable, container or record form carrying no inline refinement spec (an interface written before a sibling's
/// refined element alias was known keeps that name, so the importer still resolves it); else nil.
[[nodiscard]] AlVal xa_ref_plain_ctr_target(auto tgt) {
  if (al_is_sym(tgt) && (!al_is_null(tgt)) && (!(al_eq(tgt, true)))) {
    return tgt;
  } else if (al_is_null(xa_ref_mark_top_type_p(tgt)) ||
    al_truthy(xa_ref_ctr_scan_p(tgt)) ||
    al_truthy(xa_rec_ref_scan_p(tgt))) {
    return nullptr;
  } else if (al_is_null(xa_ref_mark_clean_p(al_list(tgt), int64_t{0}))) {
    return nullptr;
  } else {
    return tgt;
  }
}

/// Base-first refinement levels of foreign alias `nm`: its own serialized levels after those of the foreign alias
/// its target names, followed through plain and refined foreign aliases alike (an interface written before its
/// siblings were known keeps a chained base unexpanded); a cycle stops the walk for the alias validator to reject.
[[nodiscard]] AlVal xa_ref_foreign_resolve(auto nm, auto at, auto seen, auto acc) {
  const auto e = xa_sb_get_val(nm, at);
  if (al_is_null(e) || (!(al_is_null(xa_sb_has_p(nm, seen))))) {
    return acc;
  } else {
    const auto acc1 = xa_append_fast(al_head(e), acc);
    const auto tg = al_tail(e);
    if (al_is_sym(tg) && (!al_is_null(tg))) {
      return xa_ref_foreign_resolve(xa_ref_low(tg), at, xa_avl_put(nm, true, seen), acc1);
    } else {
      return acc1;
    }
  }
}

/// Resolved foreign levels table over every name of the raw alias table, keeping the refined ones.
[[nodiscard]] AlVal xa_ref_foreign_levels(auto names, auto at, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto lvs = xa_ref_foreign_resolve(al_head(names), at, nullptr, nullptr);
    return xa_ref_foreign_levels(
      al_tail(names),
      at,
      al_if(al_is_null(lvs), [&]() { return acc; }, [&]() { return xa_avl_put(al_head(names), lvs, acc); })
    );
  }
}

/// Foreign refinement tables `(levels-table . container-table)` seeded from the sibling interface metas `ifm`,
/// validating every serialized mark; nil tables when no sibling publishes a refinement.
[[nodiscard]] AlVal xa_ref_foreign_tabs(auto ifm, auto lt, auto ct) {
  const auto raw = xa_ref_foreign_raw(ifm, nullptr, ct);
  const auto at = al_head(raw);
  return al_cons(al_if(al_is_null(at), [&]() { return lt; }, [&]() { return xa_ref_foreign_levels(xa_avl_keys_stk(al_list(at), nullptr), at, lt); }), al_tail(raw));
}

/// Type names (with arities) the sibling metas `ifm` declare, so the pass reads a foreign `Score` as a whole-program
/// compile would: unseen, `(struct Wrap (x Score))` was spliced as two bare fields ("make-wrap expects 2 arguments").
[[nodiscard]] AlVal xa_ref_foreign_tnames(auto ifm, auto acc) {
  if (al_is_null(al_is_pair(ifm))) {
    return acc;
  } else {
    const auto m = al_head(ifm);
    const auto hd = [&]() -> AlVal {
      if (al_is_pair(m) &&
        al_is_sym(al_head(m)) &&
        al_is_pair(al_tail(m)) &&
        al_is_str(al_nth(int64_t{1}, m))) {
        return xa_ref_low(al_head(m));
      } else {
        return "";
      }
    }();
    const auto ar = [&]() -> AlVal {
      if (al_truthy(xa_str_in(hd, "__xa_type_meta", "__xa_newtype_meta"))) {
        return xa_nth_safe(int64_t{2}, m);
      } else if (al_truthy(xa_str_in(hd, "__xa_struct_meta", "__xa_data_meta"))) {
        if (al_is_int(xa_nth_safe(int64_t{4}, m))) {
          return al_nth(int64_t{4}, m);
        } else {
          return int64_t{0};
        }
      } else {
        return nullptr;
      }
    }();
    return xa_ref_foreign_tnames(
      al_tail(ifm),
      al_if(al_is_int(ar), [&]() { return xa_avl_put(al_string_downcase(al_nth(int64_t{1}, m)), ar, acc); }, [&]() { return acc; })
    );
  }
}

/// Copies every foreign alias's levels into the resolved table unless the unit resolved that name itself.
[[nodiscard]] AlVal xa_ref_add_foreign(auto names, auto lt, auto rtab) {
  if (al_is_null(names)) {
    return rtab;
  } else {
    return xa_ref_add_foreign(
      al_tail(names),
      lt,
      al_if(al_is_null(xa_sb_has_p(al_head(names), rtab)), [&]() { return xa_avl_put(al_head(names), xa_sb_get_val(al_head(names), lt), rtab); }, [&]() { return rtab; })
    );
  }
}

/// Foreign container-alias table entries (every non-record target of the foreign table `ct`).
[[nodiscard]] AlVal xa_ref_foreign_ctr_aliases(auto ct, auto tnames) {
  return xa_ref_foreign_split(
    xa_avl_keys_stk(al_list(ct), nullptr),
    ct,
    nullptr,
    tnames,
    nullptr
  );
}

/// Record alias table seeded with the record-form targets of the foreign table `ct`.
[[nodiscard]] AlVal xa_ref_foreign_rec_aliases(auto ct, auto ratab) {
  return xa_ref_foreign_split(xa_avl_keys_stk(al_list(ct), nullptr), ct, true, nullptr, ratab);
}

/// Worker of the two foreign splits: copies the record-form targets when `rec-p`, every other accepted target
/// otherwise, keeping an entry the unit already declares.
[[nodiscard]] AlVal xa_ref_foreign_split(auto names, auto ct, auto rec_p, auto tnames, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto tg = xa_sb_get_val(al_head(names), ct);
    const auto isrec = xa_rec_type_p(tg);
    const auto take = al_and(
      al_is_null(xa_sb_has_p(al_head(names), acc)),
      [&]() -> AlVal {
        return al_if(al_truthy(rec_p), [&]() { return isrec; }, [&]() { return al_and(al_is_null(isrec), [&]() -> AlVal { return xa_ref_talias_target_p(tg, tnames); }); });
      }
    );
    return xa_ref_foreign_split(
      al_tail(names),
      ct,
      rec_p,
      tnames,
      al_if(al_truthy(take), [&]() { return xa_avl_put(al_head(names), tg, acc); }, [&]() { return acc; })
    );
  }
}

/// Builds `(rtab tnames rtabl tnr raw)` for a unit seeded with the foreign tables `ft`: local refined aliases (a local
/// alias whose chain reaches a foreign refined alias inherits its levels) and foreign refined aliases, their predicates'
/// `lambda`s and typed binders lowered (`xa-ref-lower-lams`), record aliases, and local plus foreign container aliases.
/// The alias audits run first: a refined alias's predicate may name no refined, record or container alias
/// (`xa-ref-chk-no-self`; `(let (((v Evens) ...)) t)` there was never lowered, so a `let` or `lambda` binder typed with
/// such an alias dropped the container check), a record alias's field specs no record alias and no container alias that
/// reaches one (`xa-ref-chk-rec-self`), a container alias's element specs neither (`xa-ref-chk-ctr-self`), and record
/// alias declarations and exported aliases take the hygiene, type-parameter and private-helper checks. Those bans layer
/// the lowering: refined aliases first, then container alias targets over them (`xa-ref-lower-ctab`), then record alias
/// field specs over both (`xa-ref-lower-ratab`), so `rtabl`, `rtab` with the lowered container and record tables, holds
/// every nested refined `let`, `bind` and `lambda` already lowered for the lambda pass, which never walks the checks it
/// synthesizes. `tnr` is the type names carrying the raw record and container alias tables for the use-site hygiene walk
/// (`xa-ref-hy-push-recal`), and `raw` the table with every predicate as written, which the unit's interface marks
/// publish (`xa-ref-export-marks`). `ftn` seeds the type names with the sibling units' (`xa-ref-foreign-tnames`).
[[nodiscard]] AlVal xa_ref_build_tabs(auto forms, auto ft, auto ftn) {
  const auto tnames = xa_ref_collect_vars(forms, xa_ref_collect_tnames(forms, ftn));
  const auto col = xa_ref_collect_refs(forms, tnames, nullptr, nullptr, nullptr);
  const auto lt = al_head(ft);
  const auto tab = al_if(al_is_null(lt), [&]() { return al_nth(int64_t{0}, col); }, [&]() { return xa_avl_put(" ?foreign", lt, al_nth(int64_t{0}, col)); });
  const auto rtab00 = xa_ref_resolve_all(al_nth(int64_t{2}, col), tab, al_nth(int64_t{1}, col), nullptr);
  const auto rtab0 = al_if(al_is_null(lt), [&]() { return rtab00; }, [&]() { return xa_ref_add_foreign(xa_avl_keys_stk(al_list(lt), nullptr), lt, rtab00); });
  const auto ratab = xa_ref_foreign_rec_aliases(al_tail(ft), xa_rec_collect_aliases(forms, nullptr));
  const auto ctab0 = xa_ref_collect_ctr_aliases(
    forms,
    tnames,
    xa_ref_foreign_ctr_aliases(al_tail(ft), tnames)
  );
  const auto cks = xa_avl_keys_stk(al_list(ctab0), nullptr);
  const auto ctab = al_if(al_is_null(ctab0), [&]() { return nullptr; }, [&]() { return xa_ref_ctr_prune(cks, ctab0, ratab, tnames, nullptr); });
  const auto rset = xa_ref_rec_alias_set(forms, xa_avl_keys_stk(al_list(ratab), nullptr));
  [[maybe_unused]] const auto _self = xa_ref_chk_no_self(
    al_nth(int64_t{2}, col),
    rtab0,
    xa_str_list_to_avl(
      cks,
      xa_str_list_to_avl(xa_avl_keys_stk(al_list(rset), nullptr), rtab0)
    )
  );
  [[maybe_unused]] const auto _rself = xa_ref_chk_rec_self(forms, xa_ref_ctr_rec_set(cks, ctab0, rset, ratab, tnames), tnames);
  [[maybe_unused]] const auto _cself = xa_ref_chk_ctr_self(forms, ctab0, xa_str_list_to_avl(cks, rset), tnames);
  const auto rtab1 = xa_ref_lower_lams(
    xa_append_fast(al_nth(int64_t{2}, col), xa_avl_keys_stk(al_list(lt), nullptr)),
    rtab0,
    tnames,
    rtab0
  );
  const auto ctabl = al_if(al_is_null(ctab), [&]() { return nullptr; }, [&]() { return xa_ref_lower_ctab(xa_avl_keys_stk(al_list(ctab), nullptr), ctab, rtab1, tnames, nullptr); });
  const auto rtab2 = al_if(al_is_null(ratab), [&]() { return rtab1; }, [&]() { return xa_avl_put(" ?recalias", ratab, rtab1); });
  const auto rtab = al_if(al_is_null(ctab), [&]() { return rtab2; }, [&]() { return xa_avl_put(" ?ctralias", ctab, rtab2); });
  const auto raw2 = al_if(al_is_null(ratab), [&]() { return rtab0; }, [&]() { return xa_avl_put(" ?recalias", ratab, rtab0); });
  const auto raw = al_if(al_is_null(ctab), [&]() { return raw2; }, [&]() { return xa_avl_put(" ?ctralias", ctab, raw2); });
  const auto tnr0 = al_if(al_is_null(ratab), [&]() { return tnames; }, [&]() { return xa_avl_put(" ?recalias", ratab, tnames); });
  const auto tnr = al_if(al_is_null(ctab), [&]() { return tnr0; }, [&]() { return xa_avl_put(" ?ctralias", ctab, tnr0); });
  [[maybe_unused]] const auto _rcyc = xa_ref_chk_rec_cycles(forms, ratab, ctab0, tnames);
  [[maybe_unused]] const auto _tfv = xa_ref_fv_chk_type_forms(forms, tnames);
  [[maybe_unused]] const auto _dec = xa_ref_chk_rec_decls(forms, rtab, tnames);
  [[maybe_unused]] const auto _exp = xa_ref_chk_exported(forms, al_nth(int64_t{2}, col), rtab, tnames);
  const auto rtabc = al_if(al_is_null(ctabl), [&]() { return rtab1; }, [&]() { return xa_avl_put(" ?ctralias", ctabl, rtab1); });
  const auto rtabl0 = al_if(al_is_null(ctabl), [&]() { return rtab; }, [&]() { return xa_avl_put(" ?ctralias", ctabl, rtab); });
  const auto rtabl = [&]() -> AlVal {
    if (al_is_null(ratab)) {
      return rtabl0;
    } else {
      return xa_avl_put(
        " ?recalias",
        xa_ref_lower_ratab(
          xa_avl_keys_stk(al_list(ratab), nullptr),
          ratab,
          rtabc,
          tnames,
          nullptr
        ),
        rtabl0
      );
    }
  }();
  return al_list(rtab, tnames, rtabl, tnr, raw);
}

/// The container alias table with every target's inline element specs lowered by the lambda pass under `rtab1`, the
/// lowered refined aliases (`xa-ref-lower-rec`), as `xa-ref-lower-ratab` lowers a record alias's field specs: a `let` or
/// `lambda` binder typed `(type Vs (vec (i64 p (let (((z Even) p)) t))))` got an element check whose `z` binder was never
/// lowered, so `Even` was silently dropped. Those specs name no container or record alias (`xa-ref-chk-ctr-self`).
[[nodiscard]] AlVal xa_ref_lower_ctab(auto ks, auto ctab, auto rtab1, auto tnames, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xa_ref_lower_ctab(
      al_tail(ks),
      ctab,
      rtab1,
      tnames,
      xa_avl_put(
        al_head(ks),
        xa_ref_lower_rec(xa_sb_get_val(al_head(ks), ctab), rtab1, tnames, nullptr),
        acc
      )
    );
  }
}

/// `rset` with every container alias of `ks` (keys of `ctab`) added whose expansion reaches a record alias
/// (`xa-ref-ctr-reaches-p`): its use expands that record's field contracts, so a record alias's field spec may not name it
/// (`xa-ref-chk-rec-self`) any more than the record alias itself, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
[[nodiscard]] AlVal xa_ref_ctr_rec_set(auto ks, auto ctab, auto rset, auto ratab, auto tnames) {
  if (al_is_null(ks)) {
    return rset;
  } else if (al_truthy(xa_ref_ctr_reaches_p(
    al_list(xa_sb_get_val(al_head(ks), ctab)),
    ctab,
    ratab,
    tnames,
    nullptr,
    int64_t{0}
  ))) {
    return xa_ref_ctr_rec_set(
      al_tail(ks),
      ctab,
      xa_avl_put(al_head(ks), true, rset),
      ratab,
      tnames
    );
  } else {
    return xa_ref_ctr_rec_set(al_tail(ks), ctab, rset, ratab, tnames);
  }
}

/// True when a type on the worklist names a record (a record alias name or application, `xa-rec-refine-target`),
/// directly or through `(? ...)`, container key and element types, inline record field types and container alias names,
/// each alias followed once (at most 4096 steps).
[[nodiscard]] AlVal xa_ref_ctr_reaches_p(auto stk, auto ctab, auto ratab, auto tnames, auto seen, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(stk), int64_t{0}));
    const auto nm = al_if((al_is_sym(u) && (!al_is_null(u))), [&]() { return xa_ref_low(u); }, [&]() { return ""; });
    const auto ct = al_if((al_equal(nm, "") || (!(al_is_null(xa_sb_has_p(nm, seen))))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(nm, ctab); });
    if (al_is_null(xa_rec_type_p(u)) && (!(al_is_null(xa_rec_refine_target(u, ratab))))) {
      return true;
    } else if (!al_is_null(ct)) {
      return xa_ref_ctr_reaches_p(
        al_cons(ct, al_tail(stk)),
        ctab,
        ratab,
        tnames,
        xa_avl_put(nm, true, seen),
        (n + int64_t{1})
      );
    } else {
      return xa_ref_ctr_reaches_p(
        xa_append_fast(xa_ref_type_kids(u, tnames), al_tail(stk)),
        ctab,
        ratab,
        tnames,
        seen,
        (n + int64_t{1})
      );
    }
  }
}

/// Rejects a container alias whose inline element specs (through `(? ...)`, nested containers and inline records) name a
/// container or record alias (`ban`), itself included: the element specs are lowered once, over the refined aliases only
/// (`xa-ref-lower-ctab`), so a nested alias check there would go unlowered or re-enter the alias, as `(type Vs (vec (i64
/// p (let (((w Vs) (vec p))) t))))` does. A refined alias stays nameable, as in a record alias's field spec.
[[nodiscard]] AlVal xa_ref_chk_ctr_self(auto forms, auto ctab, auto ban, auto tn) {
  if (al_is_null(forms) || al_is_null(ctab)) {
    return true;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(xa_ref_low2(al_head(al_head(forms))), "type") &&
    al_truthy(xa_asm_proper_list_p(al_head(forms))) &&
    al_equal(xa_list_len(al_head(forms)), int64_t{3}) &&
    al_is_sym(al_nth(int64_t{1}, al_head(forms))) &&
    al_is_pair(al_nth(int64_t{2}, al_head(forms))) &&
    (!(al_is_null(xa_sb_has_p(xa_ref_low2(al_nth(int64_t{1}, al_head(forms))), ctab))))) {
    const auto hit = xa_ref_rec_self_hit(
      xa_ref_spec_leaves(al_list(al_nth(int64_t{2}, al_head(forms))), tn, nullptr),
      ban,
      tn,
      nullptr
    );
    if (al_is_null(hit)) {
      return xa_ref_chk_ctr_self(al_tail(forms), ctab, ban, tn);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: refinement predicate of ", al_cat(xa_ref_low(al_nth(int64_t{1}, al_head(forms))), al_cat(" may not name the refined type alias ", hit)))));
    }
  } else {
    return xa_ref_chk_ctr_self(al_tail(forms), ctab, ban, tn);
  }
}

/// Runs the free-variable check over the inline refinement specs nested inside every compound `(type Name T)` target
/// (container elements, `(? ...)`, record fields): an alias is expanded at every use site, so such a predicate may
/// name only its own binder and functions, exactly like a top-level refined alias.
[[nodiscard]] AlVal xa_ref_fv_chk_type_forms(auto forms, auto tnames) {
  if (al_is_null(forms)) {
    return true;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(xa_ref_low(al_head(al_head(forms))), "type") &&
    al_truthy(xa_asm_proper_list_p(al_head(forms))) &&
    al_equal(xa_list_len(al_head(forms)), int64_t{3}) &&
    al_is_pair(al_nth(int64_t{2}, al_head(forms))) &&
    (!(al_equal(xa_ref_spec_kind(al_nth(int64_t{2}, al_head(forms)), tnames, nullptr), int64_t{2})))) {
    [[maybe_unused]] const auto _c = xa_ref_fv_chk_type(
      al_list(al_nth(int64_t{2}, al_head(forms))),
      tnames,
      al_cat("type ", al_str(al_nth(int64_t{1}, al_head(forms)))),
      int64_t{0}
    );
    return xa_ref_fv_chk_type_forms(al_tail(forms), tnames);
  } else {
    return xa_ref_fv_chk_type_forms(al_tail(forms), tnames);
  }
}

/// Worklist worker of `xa-ref-fv-chk-type-forms` over one target's type nodes, bounded by a node budget.
[[nodiscard]] AlVal xa_ref_fv_chk_type(auto stk, auto tnames, auto ctx, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_and(al_is_pair(x), [&]() -> AlVal { return xa_asm_proper_list_p(x); }))) {
      return xa_ref_fv_chk_type(rem, tnames, ctx, (n + int64_t{1}));
    } else if (!(al_is_null(xa_ref_ctr_parts(x, tnames)))) {
      return xa_ref_fv_chk_type(xa_append_fast(al_tail(x), rem), tnames, ctx, (n + int64_t{1}));
    } else if (al_equal(xa_list_len(x), int64_t{2}) && al_truthy(xa_rec_sym_is_p(al_head(x), "?"))) {
      return xa_ref_fv_chk_type(al_cons(al_nth(int64_t{1}, x), rem), tnames, ctx, (n + int64_t{1}));
    } else if (al_truthy(xa_rec_type_p(x))) {
      return xa_ref_fv_chk_type(
        xa_rec_ref_scan_items(al_tail(x), rem),
        tnames,
        ctx,
        (n + int64_t{1})
      );
    } else if (al_equal(xa_ref_spec_kind(x, tnames, nullptr), int64_t{2})) {
      [[maybe_unused]] const auto _f = xa_ref_fv_chk_preds(al_tail(al_tail(x)), al_nth(int64_t{1}, x), ctx, tnames);
      return xa_ref_fv_chk_type(rem, tnames, ctx, (n + int64_t{1}));
    } else {
      return xa_ref_fv_chk_type(rem, tnames, ctx, (n + int64_t{1}));
    }
  }
}

/// Slot-5 mark the unit publishes for its own alias `nm`: `(refine lv ...)` when it resolves to refinement levels
/// (refined, chained, or a plain alias of a refined one), `(ctr T)` with `T` the raw container (or `(? container)`)
/// a container-alias chain ends at, or the raw record form of a record alias, when it carries a refinement; else nil.
[[nodiscard]] AlVal xa_ref_own_mark(auto nm, auto rtab, auto tnames) {
  const auto lvs = xa_sb_get_val(nm, rtab);
  const auto ctgt = xa_sb_get_val(nm, xa_sb_get_val(" ?ctralias", rtab));
  const auto cfin = al_if(al_is_null(ctgt), [&]() { return nullptr; }, [&]() { return xa_ref_ctr_final_form(ctgt, rtab); });
  const auto rtgt = xa_rec_refine_target(al_sym(nm), xa_sb_get_val(" ?recalias", rtab));
  if (!al_is_null(lvs)) {
    return al_cons(al_sym("refine"), lvs);
  } else if ((!al_is_null(cfin)) &&
    (!(al_equal(al_head(xa_ref_ctr_parts(al_head(xa_ref_unwrap_opt(cfin, int64_t{0})), tnames)), "uniq"))) &&
    (!(al_is_null(xa_ref_type_pred(cfin, al_sym("__xa_re"), rtab, tnames, nullptr, al_cat("type ", nm)))))) {
    return al_list(al_sym("ctr"), cfin);
  } else if ((!al_is_null(rtgt)) &&
    (!(al_is_null(xa_rec_refine_pred(
      rtgt,
      al_sym("__xa_re"),
      rtab,
      tnames,
      nullptr,
      al_cat("type ", nm),
      xa_sb_get_val(" ?recalias", rtab)
    ))))) {
    return al_list(al_sym("ctr"), rtgt);
  } else {
    return nullptr;
  }
}

/// Raw form a container-alias chain ends at, keeping one `(? ...)` wrapper when any link is nullable: the container
/// form, `(? container)` or `(? Name)` (a nullable refined alias) a `(ctr T)` mark publishes, or nil otherwise.
[[nodiscard]] AlVal xa_ref_ctr_final_form(auto tgt, auto rtab) {
  const auto fin = xa_ref_ctab_final(tgt, rtab, int64_t{0});
  const auto opt = xa_ref_ctab_opt_p(tgt, rtab, int64_t{0});
  if (al_truthy(opt) && al_is_sym(fin) && (!al_is_null(fin))) {
    return al_list(al_sym("?"), fin);
  } else if (al_is_null(xa_ref_ctr_parts(fin, nullptr))) {
    return nullptr;
  } else if (al_truthy(opt)) {
    return al_list(al_sym("?"), fin);
  } else {
    return fin;
  }
}

/// True when some link of a container-alias chain from `t0` is a nullable `(? ...)`.
[[nodiscard]] AlVal xa_ref_ctab_opt_p(auto t0, auto rtab, auto n) {
  if (n > int64_t{32}) {
    return nullptr;
  } else if (al_tail(xa_ref_unwrap_opt(t0, int64_t{0})) > int64_t{0}) {
    return true;
  } else if (al_is_sym(t0) && (!al_is_null(t0))) {
    const auto tgt = xa_sb_get_val(xa_ref_low(t0), xa_sb_get_val(" ?ctralias", rtab));
    if (al_is_null(tgt)) {
      return nullptr;
    } else {
      return xa_ref_ctab_opt_p(tgt, rtab, (n + int64_t{1}));
    }
  } else {
    return nullptr;
  }
}

/// Marks of the unit's own `(type Name ...)` aliases as a table name -> mark, read from the RAW forms (the
/// desugaring rewrites refined aliases into plain ones) under the foreign tables of `ifm`.
[[nodiscard]] AlVal xa_ref_export_marks(auto forms0, auto ifm) {
  const auto ft = xa_ref_foreign_tabs(ifm, nullptr, nullptr);
  if (al_is_null(al_head(ft)) &&
    al_is_null(al_tail(ft)) &&
    al_is_null(xa_ref_needs_top_p(forms0)) &&
    al_is_null(xa_ref_collect_ctr_aliases(forms0, nullptr, nullptr))) {
    return nullptr;
  } else {
    const auto bt = xa_ref_build_tabs(forms0, ft, xa_ref_foreign_tnames(ifm, nullptr));
    return xa_ref_export_loop(forms0, al_nth(int64_t{4}, bt), al_nth(int64_t{1}, bt), nullptr);
  }
}

/// Worker of `xa-ref-export-marks`.
[[nodiscard]] AlVal xa_ref_export_loop(auto forms, auto rtab, auto tnames, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(xa_ref_low(al_head(f)), "type") &&
      al_truthy(xa_asm_proper_list_p(f)) &&
      al_equal(xa_list_len(f), int64_t{3})) {
      const auto nm = al_string_downcase(al_nth(int64_t{0}, xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error")));
      const auto mk = xa_ref_own_mark(nm, rtab, tnames);
      return xa_ref_export_loop(
        al_tail(forms),
        rtab,
        tnames,
        al_if(al_is_null(mk), [&]() { return acc; }, [&]() { return xa_avl_put(nm, mk, acc); })
      );
    } else {
      return xa_ref_export_loop(al_tail(forms), rtab, tnames, acc);
    }
  }
}

