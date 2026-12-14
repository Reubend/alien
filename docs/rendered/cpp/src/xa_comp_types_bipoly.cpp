// [Alien pure view (cpp) | 123 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_gtyp_read_neg_chk(auto hn, auto tc, auto state, auto res);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_vec(auto hn, auto argc, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_actor(auto hn, auto argc, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_cons(auto hn, auto argc, auto args_orig, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_cons_arm(auto args_orig, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_cxr(auto hn, auto argc, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_caar(auto hn, auto argc, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_seq(auto hn, auto argc, auto args_orig, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_map(auto hn, auto argc, auto args_orig, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_map_merge(auto hn, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_fresh_uvs_eval(auto tp, auto tmap, auto uvmap, auto kstk, auto gid);
[[nodiscard]] AlVal xa_gtyp_inst_poly_eval(auto tp, auto min_gid, auto uvmap, auto kstk, auto gid);
[[nodiscard]] AlVal xa_gtyp_all_zero_p(auto xs);
[[nodiscard]] AlVal xa_gtyp_primary_list_loop(auto xs, auto subst, auto acc);
[[nodiscard]] AlVal xa_gtyp_rw_eff_cont(auto val, auto fneff, auto emap, auto mode, auto kstk);
[[nodiscard]] AlVal xa_gtyp_chk_eff_invariant(auto ev, auto hit, auto aef, auto invp);
[[nodiscard]] AlVal xa_gtyp_ro_tmap_loop(auto evs, auto eff, auto tmap);
[[nodiscard]] AlVal xa_gtyp_raw_signature(auto nm, auto state);
[[nodiscard]] AlVal xa_gtyp_chk_strict_lam_args(auto args_orig, auto exps, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_refine_lambda_args(auto hn, auto args_orig, auto arg_vals, auto exps, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_worker_eff(auto hn, auto ef, auto state);
[[nodiscard]] AlVal xa_gtyp_chk_workers_pure(auto hn, auto wts, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_get_claim_val(auto vt, auto subst);
[[nodiscard]] AlVal xa_gtyp_chk_pure_ho_idxs(auto hn, auto pidxs, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_claim_arg(auto hn, auto ta, auto tk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_apply_rest_claims(auto hn, auto lt, auto lo, auto ps, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_apply_rest_or(auto hn, auto ms, auto ps, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_apply_lit_claims(auto hn, auto es, auto ps, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_apply_same_claims(auto hn, auto ets, auto ps, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_apply_each_claim(auto hn, auto ets, auto tk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_apply_neg_ets(auto ets, auto subst, auto want, auto acc);
[[nodiscard]] AlVal xa_gtyp_chk_apply_sinks(auto hn, auto ets, auto tk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_apply_hard_loop(auto hn, auto ets, auto tk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_apply_soft_loop(auto ets, auto tk, auto dyn0, auto dyn, auto strict_p);

/// Polymorphic type inference and checking for built-in length, list, pair, and map primitives (`vec-len`, `len`,
/// `list`, `cons`, `car`/`cdr`/`cadr`/`cddr`, `nth`/`elt`, `reverse`, `append`, `make-map`/`map-*`); returns `nil` if unhandled.
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly(auto hn, auto argc, auto args_orig, auto arg_vals, auto state, auto dyn) {
  return al_or(
    xa_gtyp_eval_bi_poly_vec(hn, argc, arg_vals, state, dyn),
    [&]() -> AlVal {
      return al_or(
        xa_gtyp_eval_bi_poly_actor(hn, argc, arg_vals, state, dyn),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_eval_bi_poly_cons(hn, argc, args_orig, arg_vals, state, dyn),
            [&]() -> AlVal {
              return al_or(
                xa_gtyp_read_neg_chk(
                  hn,
                  al_head(arg_vals),
                  state,
                  xa_gtyp_eval_bi_poly_cxr(hn, argc, arg_vals, state, dyn)
                ),
                [&]() -> AlVal {
                  return al_or(
                    xa_gtyp_read_neg_chk(
                      hn,
                      al_head(arg_vals),
                      state,
                      xa_gtyp_eval_bi_poly_caar(hn, argc, arg_vals, state, dyn)
                    ),
                    [&]() -> AlVal {
                      return al_or(
                        xa_gtyp_read_neg_chk(
                          hn,
                          al_if(al_equal(hn, "nth"), [&]() { return al_nth(int64_t{1}, arg_vals); }, [&]() { return al_head(arg_vals); }),
                          state,
                          xa_gtyp_eval_bi_poly_seq(hn, argc, args_orig, arg_vals, state, dyn)
                        ),
                        [&]() -> AlVal {
                          return xa_gtyp_eval_bi_poly_map(hn, argc, args_orig, arg_vals, state, dyn);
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

/// `eval-bi-poly` answer `res` of a read (`car`/`cdr`/`cadr`/`cddr`, `nth`, `elt`) from the container type `tc`, refused
/// when it is `any` while `tc` owes a negative effect obligation (`xa-gtyp-vecref-neg-chk`), as a heterogeneous
/// `(list 1 pure-g)` does; nil when the bucket did not handle the call.
// local
[[nodiscard]] AlVal xa_gtyp_read_neg_chk(auto hn, auto tc, auto state, auto res) {
  if (al_is_null(res)) {
    return nullptr;
  } else {
    return xa_gtyp_vecref_neg_chk(hn, tc, nullptr, state, res);
  }
}

/// `eval-bi-poly` bucket for `vec-len`/`len`: bare-tagged arguments raise, every other shape resolves to `i64`.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_vec(auto hn, auto argc, auto arg_vals, auto state, auto dyn) {
  if (al_equal(hn, "vec-len") && al_equal(argc, int64_t{1})) {
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-len expected non-nullable vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else if (al_truthy(xa_gtyp_is_pvec_type_p(t0))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-len expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else if (al_truthy(xa_gtyp_no_len_p(t0)) ||
      (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_or_non_vec_p(al_nth(int64_t{1}, t0))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-len expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else if (al_truthy(xa_gtyp_vec_tp_p(t0)) ||
      (al_is_str(xa_gtyp_tp_ref_kind(t0)) &&
        al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0)))) ||
      al_equal(t0, "__err__") ||
      (al_is_pair(t0) &&
        al_equal(al_head(t0), "g") &&
        (!(al_truthy(xa_str_in(al_nth(int64_t{1}, t0), "list", "pair", "map", "pvec", "future", "pid")))))) {
      return al_cons("i64", dyn);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "tp")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list("vec"), state, dyn);
      return al_cons("i64", dyn1);
    } else if (al_truthy(xa_gtyp_nonvec_known_p(t0)) && al_truthy(xa_gtyp_gen_ctx_p(state))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-len expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else {
      return al_cons("i64", dyn);
    }
  } else if (al_equal(hn, "len") && al_equal(argc, int64_t{1})) {
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_truthy(xa_gtyp_no_len_p(t0)) ||
      (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_or_non_len_p(al_nth(int64_t{1}, t0)))) ||
      (al_truthy(xa_gtyp_nolen_known_p(t0)) && al_truthy(xa_gtyp_gen_ctx_p(state)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to len expected str, vec, map, slice, or list, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else {
      return al_cons("i64", dyn);
    }
  } else {
    return nullptr;
  }
}

/// `eval-bi-poly` bucket for concurrency ops (`force`, `send`, `monitor`): verifies `(future T)` / `(pid M)` shapes
/// and feeds unknown destinations through unification variables so later calls narrow them.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_actor(auto hn, auto argc, auto arg_vals, auto state, auto dyn) {
  if (al_equal(hn, "force") && al_equal(argc, int64_t{1})) {
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_is_null(t0) || al_equal(t0, "__err__") || al_equal(t0, "future")) {
      return al_cons(nullptr, dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(t0), "future")) {
      return xa_gtyp_vecref_neg_chk(
        hn,
        t0,
        nullptr,
        state,
        al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(t0, "#v"); }, [&]() { return nullptr; }), dyn)
      );
    } else if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_equal(al_nth(int64_t{1}, t0), "future") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1})) {
      return al_cons(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, t0)), al_head(dyn), nullptr), dyn);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      const auto dyn2 = xa_gtyp_chk_arg_pairs(
        hn,
        arg_vals,
        al_list(al_list("g", "future", al_list(uv))),
        state,
        dyn1
      );
      return al_cons(xa_gtyp_resolve_eval(uv, al_head(dyn2), nullptr), dyn2);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to force expected future, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    }
  } else if (al_equal(hn, "send") && al_equal(argc, int64_t{2})) {
    const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_is_null(t0) || al_equal(t0, "__err__") || al_equal(t0, "pid")) {
      return al_cons(nullptr, dyn);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      [[maybe_unused]] const auto _x_th_1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      [[maybe_unused]] const auto _x_th_2 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals)),
        al_list(al_list("g", "pid", al_list(uv))),
        state,
        _x_th_1
      );
      [[maybe_unused]] const auto _x_th_3 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list(uv),
        state,
        _x_th_2
      );
      return al_cons(nullptr, _x_th_3);
    } else if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_equal(al_nth(int64_t{1}, t0), "pid") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1})) {
      return al_cons(nullptr, xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list(al_head(al_nth(int64_t{2}, t0))),
        state,
        dyn
      ));
    } else if (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_all_pid_p(al_nth(int64_t{1}, t0)))) {
      return al_cons(nullptr, xa_gtyp_send_or_msg(al_nth(int64_t{1}, t0), al_nth(int64_t{1}, arg_vals), state, dyn));
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to send expected pid, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    }
  } else if (al_equal(hn, "monitor") && al_equal(argc, int64_t{1})) {
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_is_null(t0) || al_equal(t0, "__err__") || al_equal(t0, "pid")) {
      return al_cons(nullptr, dyn);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      return al_cons(nullptr, dyn);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "pid")) {
      return al_cons(nullptr, dyn);
    } else if (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_all_pid_p(al_nth(int64_t{1}, t0)))) {
      return al_cons(nullptr, dyn);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to monitor expected pid, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    }
  } else {
    return nullptr;
  }
}

/// `eval-bi-poly` bucket for `list`/`cons`: builds a closed union for a `list`, specializes `cons` into `(list E)`
/// when the tail is a known list (filling bottom slots), otherwise forms `(pair A B)`.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_cons(auto hn, auto argc, auto args_orig, auto arg_vals, auto state, auto dyn) {
  if (al_equal(hn, "list")) {
    if (al_is_null(arg_vals)) {
      return al_cons("nil", dyn);
    } else {
      const auto jr = xa_gtyp_join_list(arg_vals, dyn, al_at_c<10>(state));
      const auto jt = al_head(jr);
      const auto dyn1 = al_tail(jr);
      if (al_equal(jt, "__het__")) {
        const auto sub1 = al_head(dyn1);
        const auto hl = xa_gtyp_mk_het_list(arg_vals, sub1);
        if (al_truthy(al_at_c<10>(state)) &&
          al_is_null(xa_nth_safe(int64_t{2}, hl)) &&
          al_truthy(xa_gtyp_any_fn_p(arg_vals, sub1)) &&
          al_is_null(xa_gtyp_any_tp_p(arg_vals, sub1))) {
          return al_cons(al_list(
            "g",
            "list",
            al_list(xa_gtyp_mk_or(xa_gtyp_resolve_list(arg_vals, sub1, nullptr)))
          ), dyn1);
        } else {
          return al_cons(hl, dyn1);
        }
      } else if (al_equal(jt, "__err__")) {
        const auto gid = al_tail(dyn1);
        return al_cons(al_list("g", "list", al_list(al_list("uv", gid))), al_cons(al_head(dyn1), (gid + int64_t{1})));
      } else if (al_is_null(jt)) {
        return al_cons("list", dyn1);
      } else {
        return al_cons(al_list("g", "list", al_list(jt)), dyn1);
      }
    }
  } else if (al_equal(hn, "cons") && al_equal(argc, int64_t{2})) {
    return xa_gtyp_eval_bi_cons_arm(args_orig, arg_vals, state, dyn);
  } else {
    return nullptr;
  }
}

/// `cons` arm helper: keeps the `(list E)` shape when consing onto a known list (filling `E`'s bottoms from the head,
/// and strict-joining typed pids when compatible), and otherwise synthesizes `(pair A B)`.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_cons_arm(auto args_orig, auto arg_vals, auto state, auto dyn) {
  const auto ta0 = xa_gtyp_deref_raw(al_nth(int64_t{0}, arg_vals), al_head(dyn));
  const auto ta = xa_gtyp_strip_vec_tp(ta0);
  const auto tb = xa_gtyp_deref_raw(al_nth(int64_t{1}, arg_vals), al_head(dyn));
  if (al_truthy(xa_gtyp_lit_nil_p(al_nth(int64_t{1}, args_orig))) || al_equal(tb, "nil")) {
    if (al_is_null(ta) || al_equal(ta, "__err__")) {
      return al_cons("pair", dyn);
    } else {
      return al_cons(al_list("g", "pair", al_list(ta, "nil")), dyn);
    }
  } else if (al_is_pair(tb) &&
    al_equal(al_head(tb), "g") &&
    al_equal(al_nth(int64_t{1}, tb), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, tb)), int64_t{1})) {
    const auto eb = xa_gtyp_deref(al_head(al_nth(int64_t{2}, tb)), al_head(dyn));
    const auto sp = al_at_c<10>(state);
    if (al_truthy(xa_gtyp_ja_wash_p(ta, al_head(al_nth(int64_t{2}, tb)), al_head(dyn)))) {
      return al_cons(al_list("g", "pair", al_list(ta, tb)), dyn);
    } else if (al_truthy(sp) &&
      (al_truthy(xa_gtyp_type_has_typed_pid_p(ta, al_head(dyn))) ||
        al_truthy(xa_gtyp_type_has_typed_pid_p(eb, al_head(dyn)))) &&
      al_truthy(al_head(xa_gtyp_compat_one(
        ta0,
        xa_gtyp_bot_exp(ta, al_head(al_nth(int64_t{2}, tb)), al_head(dyn)),
        dyn
      )))) {
      const auto jr = xa_gtyp_join_list(al_list(ta, eb), dyn, true);
      if (al_is_null(al_head(jr)) || al_equal(al_head(jr), "__het__")) {
        return al_cons(al_list("g", "pair", al_list(ta, tb)), dyn);
      } else {
        return al_cons(al_list("g", "list", al_list(al_head(jr))), al_tail(jr));
      }
    } else {
      const auto ur = xa_gtyp_compat_one(
        ta0,
        xa_gtyp_bot_exp(ta, al_head(al_nth(int64_t{2}, tb)), al_head(dyn)),
        dyn
      );
      if (al_truthy(al_head(ur))) {
        const auto dyn1 = al_tail(ur);
        const auto rt = xa_gtyp_resolve_eval(tb, al_head(dyn1), nullptr);
        return al_cons([&]() -> AlVal {
          if (al_truthy(xa_gtyp_lit_bot_p(rt))) {
            return al_list(
              "g",
              "list",
              al_list(xa_gtyp_bot_keep(ta, al_head(al_nth(int64_t{2}, rt)), al_head(dyn1)))
            );
          } else {
            return rt;
          }
        }(), dyn1);
      } else {
        return al_cons(al_list("g", "pair", al_list(ta, tb)), dyn);
      }
    }
  } else {
    return al_cons(al_list("g", "pair", al_list(ta, tb)), dyn);
  }
}

/// `eval-bi-poly` bucket for `car`/`cdr`/`cadr`/`cddr`: shared pair/list projection semantics with `opt`-aware wrap
/// and gen-ctx strict-type errors for statically non-pair arguments.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_cxr(auto hn, auto argc, auto arg_vals, auto state, auto dyn) {
  if (al_equal(hn, "car") && al_equal(argc, int64_t{1})) {
    const auto subst = al_head(dyn);
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), subst);
    const auto uw = xa_gtyp_unwrap_opt_loop(t0, subst, nullptr);
    const auto base = al_head(uw);
    const auto optp = al_tail(uw);
    if (al_equal(base, "nil") || al_equal(xa_gtyp_tp_ref_kind(base), "nil")) {
      return al_cons("nil", dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(base), "pair")) {
      return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#0"), optp, subst); }, [&]() { return nullptr; }), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{2})) {
      return al_cons(xa_gtyp_opt_res(al_nth(int64_t{0}, al_nth(int64_t{2}, base)), optp, subst), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{1})) {
      return al_cons(xa_gtyp_opt_res(al_nth(int64_t{0}, al_nth(int64_t{2}, base)), optp, subst), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "h") &&
      al_equal(al_nth(int64_t{1}, base), "list")) {
      return xa_gtyp_hlist_car_res(base, optp, state, dyn);
    } else if (al_truthy(xa_gtyp_non_pair_p(base)) &&
      ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to car expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if (al_equal(hn, "cdr") && al_equal(argc, int64_t{1})) {
    const auto subst = al_head(dyn);
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), subst);
    const auto uw = xa_gtyp_unwrap_opt_loop(t0, subst, nullptr);
    const auto base = al_head(uw);
    const auto optp = al_tail(uw);
    if (al_equal(base, "nil") || al_equal(xa_gtyp_tp_ref_kind(base), "nil")) {
      return al_cons("nil", dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(base), "pair")) {
      return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1"), optp, subst); }, [&]() { return nullptr; }), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{2})) {
      return al_cons(xa_gtyp_opt_res(al_nth(int64_t{1}, al_nth(int64_t{2}, base)), optp, subst), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{1})) {
      return al_cons(xa_gtyp_opt_res(base, optp, subst), dyn);
    } else if (al_truthy(xa_gtyp_hlist_cdr_keep_p(base, state, subst))) {
      return al_cons(xa_gtyp_opt_res(base, optp, subst), dyn);
    } else if (al_truthy(xa_gtyp_non_pair_p(base)) &&
      ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to cdr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if (al_equal(hn, "cadr") && al_equal(argc, int64_t{1})) {
    const auto subst = al_head(dyn);
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), subst);
    const auto uw = xa_gtyp_unwrap_opt_loop(t0, subst, nullptr);
    const auto base = al_head(uw);
    const auto optp = al_tail(uw);
    if (al_equal(base, "nil") || al_equal(xa_gtyp_tp_ref_kind(base), "nil")) {
      return al_cons("nil", dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(base), "pair")) {
      return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1#0"), optp, subst); }, [&]() { return nullptr; }), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{1})) {
      return al_cons(xa_gtyp_opt_res(al_nth(int64_t{0}, al_nth(int64_t{2}, base)), optp, subst), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "h") &&
      al_equal(al_nth(int64_t{1}, base), "list")) {
      return xa_gtyp_hlist_car_res(base, optp, state, dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{2})) {
      const auto bw = xa_gtyp_unwrap_opt_loop(al_nth(int64_t{1}, al_nth(int64_t{2}, base)), subst, optp);
      const auto tb = al_head(bw);
      const auto opt2 = al_tail(bw);
      if (al_equal(tb, "nil") || al_equal(xa_gtyp_tp_ref_kind(tb), "nil")) {
        return al_cons("nil", dyn);
      } else if (al_equal(xa_gtyp_tp_ref_kind(tb), "pair")) {
        return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_opt_res(xa_gtyp_tp_elem(tb, "#0"), opt2, subst); }, [&]() { return nullptr; }), dyn);
      } else if (al_is_pair(tb) &&
        al_equal(al_head(tb), "g") &&
        al_equal(al_nth(int64_t{1}, tb), "pair") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, tb)), int64_t{2})) {
        return al_cons(xa_gtyp_opt_res(al_nth(int64_t{0}, al_nth(int64_t{2}, tb)), opt2, subst), dyn);
      } else if (al_is_pair(tb) &&
        al_equal(al_head(tb), "g") &&
        al_equal(al_nth(int64_t{1}, tb), "list") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, tb)), int64_t{1})) {
        return al_cons(xa_gtyp_opt_res(al_nth(int64_t{0}, al_nth(int64_t{2}, tb)), opt2, subst), dyn);
      } else if (al_truthy(xa_gtyp_non_pair_p(tb)) &&
        ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
          (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
          (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to cadr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))));
      } else {
        return al_cons(nullptr, dyn);
      }
    } else if (al_truthy(xa_gtyp_non_pair_p(base)) &&
      ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to cadr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if (al_equal(hn, "cddr") && al_equal(argc, int64_t{1})) {
    const auto subst = al_head(dyn);
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), subst);
    const auto uw = xa_gtyp_unwrap_opt_loop(t0, subst, nullptr);
    const auto base = al_head(uw);
    const auto optp = al_tail(uw);
    if (al_equal(base, "nil") || al_equal(xa_gtyp_tp_ref_kind(base), "nil")) {
      return al_cons("nil", dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(base), "pair")) {
      return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1#1"), optp, subst); }, [&]() { return nullptr; }), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{1})) {
      return al_cons(xa_gtyp_opt_res(base, optp, subst), dyn);
    } else if (al_truthy(xa_gtyp_hlist_cdr_keep_p(base, state, subst))) {
      return al_cons(xa_gtyp_opt_res(base, optp, subst), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      al_equal(al_nth(int64_t{1}, base), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{2})) {
      const auto bw = xa_gtyp_unwrap_opt_loop(al_nth(int64_t{1}, al_nth(int64_t{2}, base)), subst, optp);
      const auto tb = al_head(bw);
      const auto opt2 = al_tail(bw);
      if (al_equal(tb, "nil") || al_equal(xa_gtyp_tp_ref_kind(tb), "nil")) {
        return al_cons("nil", dyn);
      } else if (al_equal(xa_gtyp_tp_ref_kind(tb), "pair")) {
        return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_opt_res(xa_gtyp_tp_elem(tb, "#1"), opt2, subst); }, [&]() { return nullptr; }), dyn);
      } else if (al_is_pair(tb) &&
        al_equal(al_head(tb), "g") &&
        al_equal(al_nth(int64_t{1}, tb), "pair") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, tb)), int64_t{2})) {
        return al_cons(xa_gtyp_opt_res(al_nth(int64_t{1}, al_nth(int64_t{2}, tb)), opt2, subst), dyn);
      } else if (al_is_pair(tb) &&
        al_equal(al_head(tb), "g") &&
        al_equal(al_nth(int64_t{1}, tb), "list") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, tb)), int64_t{1})) {
        return al_cons(xa_gtyp_opt_res(tb, opt2, subst), dyn);
      } else if (al_truthy(xa_gtyp_non_pair_p(tb)) &&
        ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
          (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
          (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to cddr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))));
      } else {
        return al_cons(nullptr, dyn);
      }
    } else if (al_truthy(xa_gtyp_non_pair_p(base)) &&
      ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to cddr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else {
    return nullptr;
  }
}

/// `eval-bi-poly` bucket for `caar`/`cdar` and rigid-tp `assoc`/`member`: preserves opaque derived element types
/// under `--strict-types` so narrowed rigid pair/list parameters never erase to `any`.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_caar(auto hn, auto argc, auto arg_vals, auto state, auto dyn) {
  if ((al_equal(hn, "caar") || al_equal(hn, "cdar")) && al_equal(argc, int64_t{1})) {
    const auto subst = al_head(dyn);
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), subst);
    const auto uw = xa_gtyp_unwrap_opt_loop(t0, subst, nullptr);
    const auto base = al_head(uw);
    const auto optp = al_tail(uw);
    const auto is_caar = al_equal(hn, "caar");
    if (al_equal(base, "nil") || al_equal(xa_gtyp_tp_ref_kind(base), "nil")) {
      return al_cons("nil", dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(base), "pair")) {
      return al_cons([&]() -> AlVal {
        if (al_truthy(al_at_c<10>(state))) {
          return xa_gtyp_opt_res(
            xa_gtyp_tp_elem(base, (al_truthy(is_caar) ? "#0#0" : "#0#1")),
            optp,
            subst
          );
        } else {
          return nullptr;
        }
      }(), dyn);
    } else if (al_is_pair(base) &&
      al_equal(al_head(base), "g") &&
      ((al_equal(al_nth(int64_t{1}, base), "list") &&
          al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{1})) ||
        (al_equal(al_nth(int64_t{1}, base), "pair") &&
          al_equal(xa_list_len(al_nth(int64_t{2}, base)), int64_t{2})))) {
      const auto aw = xa_gtyp_unwrap_opt_loop(al_nth(int64_t{0}, al_nth(int64_t{2}, base)), subst, optp);
      const auto ta = al_head(aw);
      const auto opt2 = al_tail(aw);
      if (al_equal(ta, "nil") || al_equal(xa_gtyp_tp_ref_kind(ta), "nil")) {
        return al_cons("nil", dyn);
      } else if (al_equal(xa_gtyp_tp_ref_kind(ta), "pair")) {
        return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_opt_res(xa_gtyp_tp_elem(ta, (al_truthy(is_caar) ? "#0" : "#1")), opt2, subst); }, [&]() { return nullptr; }), dyn);
      } else if (al_is_pair(ta) &&
        al_equal(al_head(ta), "g") &&
        al_equal(al_nth(int64_t{1}, ta), "pair") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, ta)), int64_t{2})) {
        return al_cons(xa_gtyp_opt_res(
          al_nth((al_truthy(is_caar) ? int64_t{0} : int64_t{1}), al_nth(int64_t{2}, ta)),
          opt2,
          subst
        ), dyn);
      } else if (al_is_pair(ta) &&
        al_equal(al_head(ta), "g") &&
        al_equal(al_nth(int64_t{1}, ta), "list") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, ta)), int64_t{1})) {
        return al_cons(xa_gtyp_opt_res(
          al_if(al_truthy(is_caar), [&]() { return al_nth(int64_t{0}, al_nth(int64_t{2}, ta)); }, [&]() { return ta; }),
          opt2,
          subst
        ), dyn);
      } else if (al_truthy(xa_gtyp_non_pair_p(ta)) &&
        ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
          (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
          (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected nested pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))))));
      } else {
        return al_cons(nullptr, dyn);
      }
    } else if (al_truthy(xa_gtyp_non_pair_p(base)) &&
      ((!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_at_c<0>(state), al_at_c<2>(state))))) ||
        (!(al_is_null(xa_sb_get_val(al_cat(" ?gfn:", al_at_c<0>(state)), al_at_c<3>(state))))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, nullptr))))))));
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if ((al_equal(hn, "assoc") || al_equal(hn, "member")) && al_equal(argc, int64_t{2})) {
    return xa_gtyp_eval_assoc_member(
      hn,
      xa_gtyp_deref(al_nth(int64_t{1}, arg_vals), al_head(dyn)),
      state,
      dyn
    );
  } else {
    return nullptr;
  }
}

/// `eval-bi-poly` bucket for sequence ops (`nth`, `elt`, `reverse`, `append`): carries indexed element types, tuples
/// delegate to `vecref`, and reverse keeps the full list shape.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_seq(auto hn, auto argc, auto args_orig, auto arg_vals, auto state, auto dyn) {
  if (al_equal(hn, "nth") && al_equal(argc, int64_t{2})) {
    const auto t1 = xa_gtyp_deref(al_nth(int64_t{1}, arg_vals), al_head(dyn));
    if (al_is_pair(t1) &&
      al_equal(al_head(t1), "g") &&
      al_equal(al_nth(int64_t{1}, t1), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t1)), int64_t{1})) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, t1)), al_head(dyn1), nullptr), dyn1);
    } else if (al_is_pair(t1) &&
      al_equal(al_head(t1), "g") &&
      al_equal(al_nth(int64_t{1}, t1), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t1)), int64_t{2})) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return xa_gtyp_pair_nth(al_head(args_orig), t1, state, dyn1);
    } else if (al_equal(t1, "nil") || al_equal(xa_gtyp_tp_ref_kind(t1), "nil")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons("nil", dyn1);
    } else if (al_is_pair(t1) && al_equal(al_head(t1), "h") && al_equal(al_nth(int64_t{1}, t1), "list")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return xa_gtyp_hlist_elem(xa_nth_safe(int64_t{2}, t1), state, dyn1);
    } else {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      const auto dyn2 = xa_gtyp_chk_arg_pairs(
        hn,
        arg_vals,
        al_list("i64", al_list("g", "list", al_list(uv))),
        state,
        dyn1
      );
      const auto rt = xa_gtyp_resolve_eval(uv, al_head(dyn2), nullptr);
      return al_cons(xa_gtyp_own_uv_or_nil(rt, gid), dyn2);
    }
  } else if (al_equal(hn, "elt") && al_equal(argc, int64_t{2})) {
    const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1}) &&
      (al_equal(al_nth(int64_t{1}, t0), "list") || al_equal(al_nth(int64_t{1}, t0), "vec"))) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, t0)), al_head(dyn1), nullptr), dyn1);
    } else if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_equal(al_nth(int64_t{1}, t0), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{2})) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return xa_gtyp_pair_nth(al_nth(int64_t{1}, args_orig), t0, state, dyn1);
    } else if (al_is_pair(t0) &&
      al_equal(al_head(t0), "h") &&
      (al_equal(al_nth(int64_t{1}, t0), "list") || al_equal(al_nth(int64_t{1}, t0), "vec"))) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      const auto idx = al_nth(int64_t{1}, args_orig);
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      if (al_equal(al_nth(int64_t{1}, t0), "vec") &&
        al_is_pair(lits) &&
        al_is_int(idx) &&
        (!al_is_f64(idx))) {
        const auto n = xa_list_len(lits);
        const auto ridx = al_if((idx < int64_t{0}), [&]() { return (n + idx); }, [&]() { return idx; });
        if ((ridx >= int64_t{0}) && (ridx < n)) {
          return al_cons(xa_gtyp_resolve_eval(al_nth(ridx, lits), al_head(dyn1), nullptr), dyn1);
        } else {
          return xa_gtyp_vecref_het_dyn(lits, state, dyn1);
        }
      } else if (al_equal(al_nth(int64_t{1}, t0), "list")) {
        return xa_gtyp_hlist_elem(lits, state, dyn1);
      } else {
        return xa_gtyp_vecref_het_dyn(lits, state, dyn1);
      }
    } else if (al_equal(t0, "str") || al_equal(xa_gtyp_tp_ref_kind(t0), "str")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons("str", dyn1);
    } else if (al_equal(xa_gtyp_tp_ref_kind(t0), "nil")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons("nil", dyn1);
    } else if (al_truthy(xa_str_in(xa_gtyp_tp_ref_kind(t0), "vec", "pair"))) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(t0, "#e"); }, [&]() { return nullptr; }), dyn1);
    } else if ((al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "tuple")) ||
      al_truthy(xa_gtyp_nom_struct_or_adt_p(t0))) {
      return xa_gtyp_eval_vecref("at", args_orig, arg_vals, al_cons(nullptr, nullptr), state, dyn);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to elt expected non-nullable sequence, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else if (al_truthy(xa_gtyp_is_pvec_type_p(t0)) ||
      al_equal(t0, "map") ||
      (al_truthy(xa_gtyp_scalar_str_p(t0)) &&
        (!(al_equal(t0, "str"))) &&
        (!(al_equal(t0, "nil")))) ||
      (al_is_pair(t0) && al_equal(al_head(t0), "fn")) ||
      (al_is_pair(t0) &&
        al_equal(al_head(t0), "tp") &&
        (!(al_truthy(xa_str_in(xa_gtyp_tp_ref_kind(t0), "vec", "str", "pair", "nil"))))) ||
      (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_or_non_idx_p(al_nth(int64_t{1}, t0)))) ||
      (al_is_pair(t0) &&
        (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) &&
        (al_equal(al_nth(int64_t{1}, t0), "map") || al_equal(al_nth(int64_t{1}, t0), "future")))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to elt expected sequence, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons(nullptr, dyn1);
    }
  } else if (al_equal(hn, "reverse") && al_equal(argc, int64_t{1})) {
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_equal(t0, "nil") || al_equal(xa_gtyp_tp_ref_kind(t0), "nil")) {
      return al_cons("nil", dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(t0), "pair")) {
      return al_cons(xa_gtyp_tp_derived(t0, "#rev", "pair"), dyn);
    } else if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_equal(al_nth(int64_t{1}, t0), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1})) {
      return al_cons(t0, dyn);
    } else if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_equal(al_nth(int64_t{1}, t0), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{2})) {
      return xa_gtyp_reverse_pair(t0, state, dyn);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "h") && al_equal(al_nth(int64_t{1}, t0), "list")) {
      return al_cons(t0, dyn);
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if (al_equal(hn, "append")) {
    [[maybe_unused]] const auto _ok = xa_gtyp_chk_append_args(arg_vals, state, al_head(dyn));
    return xa_gtyp_eval_append(arg_vals, dyn, al_at_c<10>(state));
  } else {
    return nullptr;
  }
}

/// `eval-bi-poly` bucket for `map` ops (make-map/map, map-put, map-get/get, map-has/has, map-del/del, map-keys,
/// map-merge, map-from-pairs): generic unification with k/v uvars seeded on unknown destinations.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_map(auto hn, auto argc, [[maybe_unused]] auto args_orig, auto arg_vals, auto state, auto dyn) {
  if ((al_equal(hn, "make-map") || al_equal(hn, "map")) && al_equal(argc, int64_t{0})) {
    const auto gid = al_tail(dyn);
    return al_cons(al_list("m", "map", al_list(al_list("uv", gid), al_list("uv", (gid + int64_t{1})))), al_cons(al_head(dyn), (gid + int64_t{2})));
  } else if (al_equal(hn, "map-put") && al_equal(argc, int64_t{3})) {
    const auto tm = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_is_null(tm) || al_equal(tm, "map")) {
      return xa_gtyp_upd_keep_neg(hn, al_tail(arg_vals), al_cons("map", dyn), state);
    } else if (al_equal(xa_gtyp_tp_ref_kind(tm), "map")) {
      return xa_gtyp_upd_keep_neg(
        hn,
        al_tail(arg_vals),
        al_cons(xa_gtyp_tp_derived(tm, "#p", "map"), dyn),
        state
      );
    } else if (al_is_pair(tm) &&
      al_equal(al_head(tm), "m") &&
      al_equal(al_nth(int64_t{1}, tm), "map") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tm)), int64_t{2})) {
      return xa_gtyp_put_inferred_map_chk(
        hn,
        al_nth(int64_t{2}, tm),
        al_nth(int64_t{1}, arg_vals),
        al_nth(int64_t{2}, arg_vals),
        state,
        dyn
      );
    } else {
      const auto gid = al_tail(dyn);
      const auto uk = al_list("uv", gid);
      const auto uv = al_list("uv", (gid + int64_t{1}));
      const auto mexp = al_list("g", "map", al_list(uk, uv));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{2}));
      const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(mexp, uk, uv), state, dyn1);
      return al_cons(xa_gtyp_resolve_eval(mexp, al_head(dyn2), nullptr), dyn2);
    }
  } else if ((al_equal(hn, "map-get") || al_equal(hn, "get")) && al_equal(argc, int64_t{2})) {
    const auto tm = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_equal(xa_gtyp_tp_ref_kind(tm), "map")) {
      return xa_gtyp_vecref_neg_chk(
        hn,
        tm,
        nullptr,
        state,
        al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(tm, "#v"); }, [&]() { return nullptr; }), dyn)
      );
    } else if (al_is_pair(tm) &&
      al_equal(al_head(tm), "m") &&
      al_equal(al_nth(int64_t{1}, tm), "map") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tm)), int64_t{2})) {
      const auto mk0 = xa_gtyp_deref(al_nth(int64_t{0}, al_nth(int64_t{2}, tm)), al_head(dyn));
      const auto ek = al_if(al_equal(mk0, "__het__"), [&]() { return nullptr; }, [&]() { return mk0; });
      const auto dyn1 = xa_gtyp_chk_arg_pairs(hn, al_tail(arg_vals), al_list(ek), state, dyn);
      return al_cons(xa_gtyp_get_claim_val(al_nth(int64_t{1}, al_nth(int64_t{2}, tm)), al_head(dyn1)), dyn1);
    } else {
      const auto gid = al_tail(dyn);
      const auto uk = al_list("uv", gid);
      const auto uv = al_list("uv", (gid + int64_t{1}));
      const auto mexp = al_list("g", "map", al_list(uk, uv));
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        arg_vals,
        al_list(mexp, uk),
        state,
        al_cons(al_head(dyn), (gid + int64_t{2}))
      );
      return al_cons(xa_gtyp_get_claim_val(uv, al_head(dyn1)), dyn1);
    }
  } else if ((al_equal(hn, "map-has") || al_equal(hn, "has")) && al_equal(argc, int64_t{2})) {
    const auto tm = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_equal(xa_gtyp_tp_ref_kind(tm), "map")) {
      return al_cons("bool", dyn);
    } else if (al_is_pair(tm) &&
      al_equal(al_head(tm), "m") &&
      al_equal(al_nth(int64_t{1}, tm), "map") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tm)), int64_t{2})) {
      const auto mk0 = xa_gtyp_deref(al_nth(int64_t{0}, al_nth(int64_t{2}, tm)), al_head(dyn));
      const auto ek = al_if(al_equal(mk0, "__het__"), [&]() { return nullptr; }, [&]() { return mk0; });
      return al_cons("bool", xa_gtyp_chk_arg_pairs(hn, al_tail(arg_vals), al_list(ek), state, dyn));
    } else {
      const auto gid = al_tail(dyn);
      const auto uk = al_list("uv", gid);
      const auto uv = al_list("uv", (gid + int64_t{1}));
      const auto mexp = al_list("g", "map", al_list(uk, uv));
      [[maybe_unused]] const auto _x_th_1 = al_cons(al_head(dyn), (gid + int64_t{2}));
      [[maybe_unused]] const auto _x_th_2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(mexp, uk), state, _x_th_1);
      return al_cons("bool", _x_th_2);
    }
  } else if ((al_equal(hn, "map-del") || al_equal(hn, "del")) && al_equal(argc, int64_t{2})) {
    const auto tm = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_is_null(tm) || al_equal(tm, "map")) {
      return al_cons("map", dyn);
    } else if (al_equal(xa_gtyp_tp_ref_kind(tm), "map")) {
      return al_cons(xa_gtyp_tp_derived(tm, "#d", "map"), dyn);
    } else if (al_is_pair(tm) &&
      al_equal(al_head(tm), "m") &&
      al_equal(al_nth(int64_t{1}, tm), "map") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tm)), int64_t{2})) {
      const auto mk0 = xa_gtyp_deref(al_nth(int64_t{0}, al_nth(int64_t{2}, tm)), al_head(dyn));
      const auto ek = al_if(al_equal(mk0, "__het__"), [&]() { return nullptr; }, [&]() { return mk0; });
      const auto dyn1 = xa_gtyp_chk_arg_pairs(hn, al_tail(arg_vals), al_list(ek), state, dyn);
      return al_cons(xa_gtyp_resolve_eval(tm, al_head(dyn1), nullptr), dyn1);
    } else {
      const auto gid = al_tail(dyn);
      const auto uk = al_list("uv", gid);
      const auto uv = al_list("uv", (gid + int64_t{1}));
      const auto mexp = al_list("g", "map", al_list(uk, uv));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{2}));
      const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(mexp, uk), state, dyn1);
      return al_cons(xa_gtyp_resolve_eval(mexp, al_head(dyn2), nullptr), dyn2);
    }
  } else if (al_equal(hn, "map-keys") && al_equal(argc, int64_t{1})) {
    const auto gid = al_tail(dyn);
    const auto uk = al_list("uv", gid);
    const auto uv = al_list("uv", (gid + int64_t{1}));
    const auto mexp = al_list("g", "map", al_list(uk, uv));
    const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{2}));
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(mexp), state, dyn1);
    const auto rk = xa_gtyp_resolve_eval(uk, al_head(dyn2), nullptr);
    if (al_is_null(xa_gtyp_own_uv_or_nil(rk, gid)) || al_equal(rk, "__het__")) {
      [[maybe_unused]] const auto _n = xa_gtyp_vecref_neg_chk(
        hn,
        xa_gtyp_deref(al_head(arg_vals), al_head(dyn)),
        nullptr,
        state,
        al_cons(nullptr, dyn2)
      );
      return al_cons("list", dyn2);
    } else {
      return al_cons(al_list("g", "list", al_list(rk)), dyn2);
    }
  } else if (al_equal(hn, "map-merge") && al_equal(argc, int64_t{2})) {
    return xa_gtyp_eval_bi_poly_map_merge(hn, arg_vals, state, dyn);
  } else if (al_equal(hn, "map-from-pairs") && al_equal(argc, int64_t{1})) {
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_is_pair(t0) &&
      al_equal(al_head(t0), "h") &&
      al_equal(al_nth(int64_t{1}, t0), "list") &&
      al_truthy(al_at_c<10>(state)) &&
      al_is_pair(xa_nth_safe(int64_t{2}, t0))) {
      const auto hr = xa_gtyp_map_from_pairs_hlist(xa_nth_safe(int64_t{2}, t0), state, dyn);
      if (!al_is_null(hr)) {
        return xa_gtyp_upd_keep_neg(hn, arg_vals, hr, state);
      } else {
        const auto gid = al_tail(dyn);
        const auto pexp = al_list(
          "g",
          "list",
          al_list(al_list("g", "pair", al_list(al_list("uv", gid), al_list("uv", (gid + int64_t{1})))))
        );
        const auto dyn2 = xa_gtyp_chk_arg_pairs(
          hn,
          arg_vals,
          al_list(pexp),
          state,
          al_cons(al_head(dyn), (gid + int64_t{2}))
        );
        return xa_gtyp_upd_keep_neg(hn, arg_vals, al_cons("map", dyn2), state);
      }
    } else if (al_is_null(t0) ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "list") ||
      (al_is_pair(t0) && al_equal(al_head(t0), "h") && al_equal(al_nth(int64_t{1}, t0), "list"))) {
      return xa_gtyp_upd_keep_neg(hn, arg_vals, al_cons("map", dyn), state);
    } else {
      const auto gid = al_tail(dyn);
      const auto uk = al_list("uv", gid);
      const auto uv = al_list("uv", (gid + int64_t{1}));
      const auto pexp = al_list("g", "list", al_list(al_list("g", "pair", al_list(uk, uv))));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{2}));
      const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(pexp), state, dyn1);
      const auto rk = xa_gtyp_resolve_eval(uk, al_head(dyn2), nullptr);
      const auto rv = xa_gtyp_resolve_eval(uv, al_head(dyn2), nullptr);
      if (al_is_null(xa_gtyp_own_uv_or_nil(rk, gid)) ||
        al_is_null(xa_gtyp_own_uv_or_nil(rv, (gid + int64_t{1})))) {
        return xa_gtyp_upd_keep_neg(hn, arg_vals, al_cons("map", dyn2), state);
      } else {
        return al_cons(al_list("g", "map", al_list(rk, rv)), dyn2);
      }
    }
  } else {
    return nullptr;
  }
}

/// `map-merge` arm of `xa-gtyp-eval-bi-poly-map`: preserves refined rigid-map provenance and strict-mode typed-pid
/// protocols across merged maps.
// local
[[nodiscard]] AlVal xa_gtyp_eval_bi_poly_map_merge(auto hn, auto arg_vals, auto state, auto dyn) {
  const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
  const auto t1 = xa_gtyp_deref(al_nth(int64_t{1}, arg_vals), al_head(dyn));
  if (al_equal(t0, "__err__") || al_equal(t1, "__err__")) {
    return al_cons("__err__", dyn);
  } else if (al_equal(xa_gtyp_tp_ref_kind(t0), "map") || al_equal(xa_gtyp_tp_ref_kind(t1), "map")) {
    const auto gid = al_tail(dyn);
    const auto m0 = al_list("g", "map", al_list(al_list("uv", gid), al_list("uv", (gid + int64_t{1}))));
    const auto m1 = al_list(
      "g",
      "map",
      al_list(al_list("uv", (gid + int64_t{2})), al_list("uv", (gid + int64_t{3})))
    );
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      arg_vals,
      al_list(m0, m1),
      state,
      al_cons(al_head(dyn), (gid + int64_t{4}))
    );
    const auto base = al_if(al_equal(xa_gtyp_tp_ref_kind(t0), "map"), [&]() { return t0; }, [&]() { return t1; });
    return xa_gtyp_upd_keep_neg(
      hn,
      al_list(t0, t1),
      al_cons(xa_gtyp_tp_derived(base, "#m", "map"), dyn1),
      state
    );
  } else if (al_is_null(t0) || al_equal(t0, "map") || al_is_null(t1) || al_equal(t1, "map")) {
    const auto gid = al_tail(dyn);
    const auto m0 = al_list("g", "map", al_list(al_list("uv", gid), al_list("uv", (gid + int64_t{1}))));
    const auto m1 = al_list(
      "g",
      "map",
      al_list(al_list("uv", (gid + int64_t{2})), al_list("uv", (gid + int64_t{3})))
    );
    return xa_gtyp_upd_keep_neg(
      hn,
      al_list(t0, t1),
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = al_cons(al_head(dyn), (gid + int64_t{4}));
        [[maybe_unused]] const auto _x_th_2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(m0, m1), state, _x_th_1);
        return al_cons("map", _x_th_2);
      }(),
      state
    );
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "m") &&
    al_equal(al_nth(int64_t{1}, t0), "map") &&
    al_is_pair(t1) &&
    al_equal(al_head(t1), "m") &&
    al_equal(al_nth(int64_t{1}, t1), "map")) {
    return xa_gtyp_merge_inferred_maps(
      hn,
      al_nth(int64_t{2}, t0),
      al_nth(int64_t{2}, t1),
      state,
      dyn
    );
  } else {
    const auto gid = al_tail(dyn);
    const auto uk = al_list("uv", gid);
    const auto uv = al_list("uv", (gid + int64_t{1}));
    const auto mexp = al_list("g", "map", al_list(uk, uv));
    const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{2}));
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(mexp, mexp), state, dyn1);
    const auto rm = xa_gtyp_resolve_eval(mexp, al_head(dyn2), nullptr);
    return xa_gtyp_strict_pid_merge2(
      al_nth(int64_t{0}, arg_vals),
      al_nth(int64_t{1}, arg_vals),
      rm,
      dyn2,
      al_at_c<10>(state)
    );
  }
}

/// Normalizes a list of gradual base types into generic-unifier base terms.
[[nodiscard]] AlVal xa_gtyp_norm_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_norm_list(al_tail(xs), al_cons(xa_gtyp_norm_base(al_head(xs)), acc));
  }
}

/// Replaces the slot at index `k` with gradual `(list any)` when the rest parameter carries no annotation.
[[nodiscard]] AlVal xa_rest_fix_loop(auto ts, auto k, auto i, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else if (al_equal(i, k) && al_is_null(al_head(ts))) {
    return xa_rest_fix_loop(
      al_tail(ts),
      k,
      (i + int64_t{1}),
      al_cons(al_list("g", "list", al_list(nullptr)), acc)
    );
  } else {
    return xa_rest_fix_loop(al_tail(ts), k, (i + int64_t{1}), al_cons(al_head(ts), acc));
  }
}

/// Types an unannotated `&rest xs` binder as gradual `(list any)` inside the function body, using the
/// rest index recorded at scan time (the compiled parameter list no longer carries the `&rest` marker).
[[nodiscard]] AlVal xa_rest_fix_ptypes(auto fname, auto st0, auto ptypes) {
  const auto rhit = al_if(al_truthy(xa_rest_any_p(st0)), [&]() { return xa_sb_get(al_cat(" ?rest:", fname), st0); }, [&]() { return nullptr; });
  if (al_is_null(rhit)) {
    return ptypes;
  } else {
    return xa_rest_fix_loop(ptypes, al_tail(rhit), int64_t{0}, nullptr);
  }
}

/// Continuation step of `xa-gtyp-fresh-uvs-eval` rebuilding instantiated `"g"`, `"m"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
[[nodiscard]] AlVal xa_gtyp_fresh_uvs_cont(auto val, auto tmap, auto uvmap, auto kstk, auto gid) {
  if (al_is_null(kstk)) {
    return al_list(val, uvmap, gid);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_fresh_uvs_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone)),
          tmap,
          uvmap,
          rem,
          gid
        );
      } else {
        return xa_gtyp_fresh_uvs_eval(
          al_head(todo),
          tmap,
          uvmap,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(todo)
          ), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_fresh_uvs_eval(
          al_nth(int64_t{3}, fr),
          tmap,
          uvmap,
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem),
          gid
        );
      } else {
        return xa_gtyp_fresh_uvs_eval(
          al_head(todo),
          tmap,
          uvmap,
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(todo),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_fresh_uvs_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        tmap,
        uvmap,
        rem,
        gid
      );
    } else if (al_equal(kind, int64_t{3})) {
      return xa_gtyp_fresh_uvs_eval(
        al_nth(int64_t{1}, fr),
        tmap,
        uvmap,
        al_cons(al_list(int64_t{4}, val), rem),
        gid
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_gtyp_fresh_uvs_cont(al_list("u", al_nth(int64_t{1}, fr), val), tmap, uvmap, rem, gid);
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto expl = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_fresh_uvs_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          tmap,
          uvmap,
          rem,
          gid
        );
      } else {
        return xa_gtyp_fresh_uvs_eval(
          al_head(todo),
          tmap,
          uvmap,
          al_cons(al_list(int64_t{5}, ndone, al_tail(todo), expl), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{9})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto inf = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_or_k(al_reverse(ndone), inf), tmap, uvmap, rem, gid);
      } else {
        return xa_gtyp_fresh_uvs_eval(
          al_head(todo),
          tmap,
          uvmap,
          al_cons(al_list(int64_t{9}, ndone, al_tail(todo), inf), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_gtyp_fresh_uvs_cont(
        [&]() -> AlVal {
          if (al_is_null(al_nth(int64_t{2}, fr))) {
            if (al_equal(al_nth(int64_t{1}, fr), "vec")) {
              return al_list("g", "vec", al_list(val));
            } else {
              return al_nth(int64_t{1}, fr);
            }
          } else {
            return xa_gtyp_mk_vn_k(
              al_nth(int64_t{1}, fr),
              val,
              al_nth(int64_t{2}, fr),
              al_nth(int64_t{3}, fr)
            );
          }
        }(),
        tmap,
        uvmap,
        rem,
        gid
      );
    } else if (al_equal(kind, int64_t{11})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_ja(al_reverse(ndone)), tmap, uvmap, rem, gid);
      } else {
        return xa_gtyp_fresh_uvs_eval(
          al_head(todo),
          tmap,
          uvmap,
          al_cons(al_list(int64_t{11}, ndone, al_tail(todo)), rem),
          gid
        );
      }
    } else {
      return xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_opt(val), tmap, uvmap, rem, gid);
    }
  }
}

/// Refreshes skolem `"tp"` parameters and `"uv"` variables in an inferred generic/function/nullable/values/union type at each call site.
[[nodiscard]] AlVal xa_gtyp_fresh_uvs_eval(auto tp, auto tmap, auto uvmap, auto kstk, auto gid) {
  if (al_is_pair(tp) && al_equal(al_head(tp), "tp") && (!al_is_null(tmap))) {
    const auto th = al_if(al_is_str(al_nth(int64_t{1}, tp)), [&]() { return xa_gtyp_lr_get(al_nth(int64_t{1}, tp), tmap); }, [&]() { return nullptr; });
    return xa_gtyp_fresh_uvs_cont(
      al_if(al_is_null(th), [&]() { return tp; }, [&]() { return al_tail(th); }),
      tmap,
      uvmap,
      kstk,
      gid
    );
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "uv")) {
    const auto uk = al_str(al_nth(int64_t{1}, tp));
    const auto uh = xa_avl_get(uk, uvmap);
    if (!al_is_null(uh)) {
      return xa_gtyp_fresh_uvs_cont(al_tail(uh), tmap, uvmap, kstk, gid);
    } else {
      const auto nv = al_list("uv", gid);
      return xa_gtyp_fresh_uvs_cont(nv, tmap, xa_avl_put(uk, nv, uvmap), kstk, (gid + int64_t{1}));
    }
  } else if (al_is_pair(tp) &&
    (al_equal(al_head(tp), "g") || al_equal(al_head(tp), "m")) &&
    al_is_pair(al_nth(int64_t{2}, tp))) {
    const auto args = al_nth(int64_t{2}, tp);
    return xa_gtyp_fresh_uvs_eval(
      al_head(args),
      tmap,
      uvmap,
      al_cons(al_list(int64_t{0}, al_head(tp), al_nth(int64_t{1}, tp), nullptr, al_tail(args)), kstk),
      gid
    );
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "values") && al_is_pair(al_nth(int64_t{1}, tp))) {
    const auto ts = al_nth(int64_t{1}, tp);
    return xa_gtyp_fresh_uvs_eval(
      al_head(ts),
      tmap,
      uvmap,
      al_cons(al_list(int64_t{5}, nullptr, al_tail(ts), xa_nth_safe(int64_t{2}, tp)), kstk),
      gid
    );
  } else if (al_truthy(xa_gtyp_or_p(tp))) {
    const auto ms = al_nth(int64_t{1}, tp);
    return xa_gtyp_fresh_uvs_eval(
      al_head(ms),
      tmap,
      uvmap,
      al_cons(al_list(int64_t{9}, nullptr, al_tail(ms), xa_nth_safe(int64_t{2}, tp)), kstk),
      gid
    );
  } else if (al_truthy(xa_gtyp_ja_p(tp)) && al_is_pair(al_nth(int64_t{1}, tp))) {
    const auto ms = al_nth(int64_t{1}, tp);
    return xa_gtyp_fresh_uvs_eval(
      al_head(ms),
      tmap,
      uvmap,
      al_cons(al_list(int64_t{11}, nullptr, al_tail(ms)), kstk),
      gid
    );
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "?")) {
    return xa_gtyp_fresh_uvs_eval(
      al_nth(int64_t{1}, tp),
      tmap,
      uvmap,
      al_cons(al_list(int64_t{6}), kstk),
      gid
    );
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "fn")) {
    const auto fps = al_nth(int64_t{1}, tp);
    const auto fret = al_nth(int64_t{2}, tp);
    const auto feff = xa_gtyp_fn_eff(tp);
    if (al_is_null(fps)) {
      return xa_gtyp_fresh_uvs_eval(
        fret,
        tmap,
        uvmap,
        al_cons(al_list(int64_t{2}, nullptr, feff), kstk),
        gid
      );
    } else {
      return xa_gtyp_fresh_uvs_eval(
        al_head(fps),
        tmap,
        uvmap,
        al_cons(al_list(int64_t{1}, nullptr, al_tail(fps), fret, feff), kstk),
        gid
      );
    }
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "u")) {
    return xa_gtyp_fresh_uvs_eval(
      al_nth(int64_t{1}, tp),
      tmap,
      uvmap,
      al_cons(al_list(int64_t{3}, al_nth(int64_t{2}, tp)), kstk),
      gid
    );
  } else if (al_truthy(xa_gtyp_vn_p(tp))) {
    const auto lr = xa_vecn_fresh_len(al_nth(int64_t{3}, tp), tmap, uvmap, gid);
    return xa_gtyp_fresh_uvs_eval(
      al_nth(int64_t{2}, tp),
      tmap,
      al_nth(int64_t{1}, lr),
      al_cons(al_list(
        int64_t{10},
        al_nth(int64_t{1}, tp),
        al_nth(int64_t{0}, lr),
        xa_nth_safe(int64_t{4}, tp)
      ), kstk),
      al_nth(int64_t{2}, lr)
    );
  } else {
    return xa_gtyp_fresh_uvs_cont(tp, tmap, uvmap, kstk, gid);
  }
}

/// Continuation step of `xa-gtyp-inst-poly-eval` rebuilding instantiated let-polymorphic terms.
[[nodiscard]] AlVal xa_gtyp_inst_poly_cont(auto val, auto min_gid, auto uvmap, auto kstk, auto gid) {
  if (al_is_null(kstk)) {
    return al_list(val, uvmap, gid);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_inst_poly_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone)),
          min_gid,
          uvmap,
          rem,
          gid
        );
      } else {
        return xa_gtyp_inst_poly_eval(
          al_head(todo),
          min_gid,
          uvmap,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(todo)
          ), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_inst_poly_eval(
          al_nth(int64_t{3}, fr),
          min_gid,
          uvmap,
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem),
          gid
        );
      } else {
        return xa_gtyp_inst_poly_eval(
          al_head(todo),
          min_gid,
          uvmap,
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(todo),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_inst_poly_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        min_gid,
        uvmap,
        rem,
        gid
      );
    } else if (al_equal(kind, int64_t{3})) {
      return xa_gtyp_inst_poly_eval(
        al_nth(int64_t{1}, fr),
        min_gid,
        uvmap,
        al_cons(al_list(int64_t{4}, val), rem),
        gid
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_gtyp_inst_poly_cont(
        al_list("u", al_nth(int64_t{1}, fr), val),
        min_gid,
        uvmap,
        rem,
        gid
      );
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto expl = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_inst_poly_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          min_gid,
          uvmap,
          rem,
          gid
        );
      } else {
        return xa_gtyp_inst_poly_eval(
          al_head(todo),
          min_gid,
          uvmap,
          al_cons(al_list(int64_t{5}, ndone, al_tail(todo), expl), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{9})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto inf = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_inst_poly_cont(
          xa_gtyp_mk_or_k(al_reverse(ndone), inf),
          min_gid,
          uvmap,
          rem,
          gid
        );
      } else {
        return xa_gtyp_inst_poly_eval(
          al_head(todo),
          min_gid,
          uvmap,
          al_cons(al_list(int64_t{9}, ndone, al_tail(todo), inf), rem),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_gtyp_inst_poly_cont(
        [&]() -> AlVal {
          if (al_is_null(al_nth(int64_t{2}, fr))) {
            if (al_equal(al_nth(int64_t{1}, fr), "vec")) {
              return al_list("g", "vec", al_list(val));
            } else {
              return al_nth(int64_t{1}, fr);
            }
          } else {
            return xa_gtyp_mk_vn_k(
              al_nth(int64_t{1}, fr),
              val,
              al_nth(int64_t{2}, fr),
              al_nth(int64_t{3}, fr)
            );
          }
        }(),
        min_gid,
        uvmap,
        rem,
        gid
      );
    } else if (al_equal(kind, int64_t{11})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_inst_poly_cont(xa_gtyp_mk_ja(al_reverse(ndone)), min_gid, uvmap, rem, gid);
      } else {
        return xa_gtyp_inst_poly_eval(
          al_head(todo),
          min_gid,
          uvmap,
          al_cons(al_list(int64_t{11}, ndone, al_tail(todo)), rem),
          gid
        );
      }
    } else {
      return xa_gtyp_inst_poly_cont(xa_gtyp_mk_opt(val), min_gid, uvmap, rem, gid);
    }
  }
}

/// Instantiates only lambda-local unification variables (`uid >= min_gid`) of a let-bound polymorphic function type.
[[nodiscard]] AlVal xa_gtyp_inst_poly_eval(auto tp, auto min_gid, auto uvmap, auto kstk, auto gid) {
  if (al_is_pair(tp) && al_equal(al_head(tp), "uv") && (al_nth(int64_t{1}, tp) >= min_gid)) {
    const auto uk = al_str(al_nth(int64_t{1}, tp));
    const auto uh = xa_avl_get(uk, uvmap);
    if (!al_is_null(uh)) {
      return xa_gtyp_inst_poly_cont(al_tail(uh), min_gid, uvmap, kstk, gid);
    } else {
      const auto nv = al_list("uv", gid);
      return xa_gtyp_inst_poly_cont(nv, min_gid, xa_avl_put(uk, nv, uvmap), kstk, (gid + int64_t{1}));
    }
  } else if (al_is_pair(tp) &&
    (al_equal(al_head(tp), "g") || al_equal(al_head(tp), "m")) &&
    al_is_pair(al_nth(int64_t{2}, tp))) {
    const auto args = al_nth(int64_t{2}, tp);
    return xa_gtyp_inst_poly_eval(
      al_head(args),
      min_gid,
      uvmap,
      al_cons(al_list(int64_t{0}, al_head(tp), al_nth(int64_t{1}, tp), nullptr, al_tail(args)), kstk),
      gid
    );
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "values") && al_is_pair(al_nth(int64_t{1}, tp))) {
    const auto ts = al_nth(int64_t{1}, tp);
    return xa_gtyp_inst_poly_eval(
      al_head(ts),
      min_gid,
      uvmap,
      al_cons(al_list(int64_t{5}, nullptr, al_tail(ts), xa_nth_safe(int64_t{2}, tp)), kstk),
      gid
    );
  } else if (al_truthy(xa_gtyp_or_p(tp))) {
    const auto ms = al_nth(int64_t{1}, tp);
    return xa_gtyp_inst_poly_eval(
      al_head(ms),
      min_gid,
      uvmap,
      al_cons(al_list(int64_t{9}, nullptr, al_tail(ms), xa_nth_safe(int64_t{2}, tp)), kstk),
      gid
    );
  } else if (al_truthy(xa_gtyp_ja_p(tp)) && al_is_pair(al_nth(int64_t{1}, tp))) {
    const auto ms = al_nth(int64_t{1}, tp);
    return xa_gtyp_inst_poly_eval(
      al_head(ms),
      min_gid,
      uvmap,
      al_cons(al_list(int64_t{11}, nullptr, al_tail(ms)), kstk),
      gid
    );
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "?")) {
    return xa_gtyp_inst_poly_eval(
      al_nth(int64_t{1}, tp),
      min_gid,
      uvmap,
      al_cons(al_list(int64_t{6}), kstk),
      gid
    );
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "fn")) {
    const auto fps = al_nth(int64_t{1}, tp);
    const auto fret = al_nth(int64_t{2}, tp);
    const auto feff = xa_gtyp_fn_eff(tp);
    if (al_is_null(fps)) {
      return xa_gtyp_inst_poly_eval(
        fret,
        min_gid,
        uvmap,
        al_cons(al_list(int64_t{2}, nullptr, feff), kstk),
        gid
      );
    } else {
      return xa_gtyp_inst_poly_eval(
        al_head(fps),
        min_gid,
        uvmap,
        al_cons(al_list(int64_t{1}, nullptr, al_tail(fps), fret, feff), kstk),
        gid
      );
    }
  } else if (al_is_pair(tp) && al_equal(al_head(tp), "u")) {
    return xa_gtyp_inst_poly_eval(
      al_nth(int64_t{1}, tp),
      min_gid,
      uvmap,
      al_cons(al_list(int64_t{3}, al_nth(int64_t{2}, tp)), kstk),
      gid
    );
  } else if (al_truthy(xa_gtyp_vn_p(tp))) {
    const auto lr = xa_vlu_inst_poly_len(al_nth(int64_t{3}, tp), min_gid, uvmap, gid);
    return xa_gtyp_inst_poly_eval(
      al_nth(int64_t{2}, tp),
      min_gid,
      al_nth(int64_t{1}, lr),
      al_cons(al_list(
        int64_t{10},
        al_nth(int64_t{1}, tp),
        al_nth(int64_t{0}, lr),
        xa_nth_safe(int64_t{4}, tp)
      ), kstk),
      al_nth(int64_t{2}, lr)
    );
  } else {
    return xa_gtyp_inst_poly_cont(tp, min_gid, uvmap, kstk, gid);
  }
}

/// Checks whether any type term in `stk` contains an unbound unification variable with `uid >= min_gid`.
[[nodiscard]] AlVal xa_gtyp_has_uv_ge_p(auto stk, auto min_gid, auto subst) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = xa_gtyp_deref_raw(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      if (al_nth(int64_t{1}, t0) >= min_gid) {
        return true;
      } else {
        return xa_gtyp_has_uv_ge_p(rem, min_gid, subst);
      }
    } else if (al_is_pair(t0) && (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m"))) {
      return xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(int64_t{2}, t0), rem), min_gid, subst);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "values")) {
      return xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(int64_t{1}, t0), rem), min_gid, subst);
    } else if (al_truthy(xa_gtyp_or_p(t0))) {
      return xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(int64_t{1}, t0), rem), min_gid, subst);
    } else if (al_truthy(xa_gtyp_ja_p(t0)) && al_is_pair(al_nth(int64_t{1}, t0))) {
      return xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(int64_t{1}, t0), rem), min_gid, subst);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
      return xa_gtyp_has_uv_ge_p(al_cons(al_nth(int64_t{1}, t0), rem), min_gid, subst);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
      return xa_gtyp_has_uv_ge_p(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        min_gid,
        subst
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "u")) {
      return xa_gtyp_has_uv_ge_p(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        min_gid,
        subst
      );
    } else if (al_truthy(xa_gtyp_vn_p(t0))) {
      if (al_truthy(xa_vlu_len_has_uv_ge_p(al_nth(int64_t{3}, t0), min_gid, subst))) {
        return true;
      } else {
        return xa_gtyp_has_uv_ge_p(al_cons(al_nth(int64_t{2}, t0), rem), min_gid, subst);
      }
    } else {
      return xa_gtyp_has_uv_ge_p(rem, min_gid, subst);
    }
  }
}

/// Tests whether the current function being checked has no declared parameter or return type annotations
/// and `--strict-types` is not active (gradual untyped legacy mode).
[[nodiscard]] AlVal xa_gtyp_curfn_untyped_p(auto state) {
  const auto fn = al_at_c<0>(state);
  return al_and(
    al_is_null(al_at_c<10>(state)),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(fn, "<top>"))),
        [&]() -> AlVal {
          return xa_gtyp_rawsig_untyped_p(xa_gtyp_raw_signature(fn, state));
        }
      );
    }
  );
}

/// Widens one inferred (non-explicit) `"nil"`, `("?" T 'inf)`, or single-arg container carrying it.
[[nodiscard]] AlVal xa_gtyp_widen_inf_opt_one(auto t0) {
  if (al_equal(t0, "nil")) {
    return nullptr;
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "?") &&
    (!(al_is_null(xa_nth_safe(int64_t{2}, t0))))) {
    return nullptr;
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    (al_equal(al_nth(int64_t{1}, t0), "list") || al_equal(al_nth(int64_t{1}, t0), "vec")) &&
    al_is_pair(al_nth(int64_t{2}, t0)) &&
    al_truthy([&]() -> AlVal {
      const auto e0 = al_head(al_nth(int64_t{2}, t0));
      return (al_is_pair(e0) &&
        al_equal(al_head(e0), "?") &&
        (!(al_is_null(xa_nth_safe(int64_t{2}, e0)))));
    }())) {
    return al_nth(int64_t{1}, t0);
  } else {
    return t0;
  }
}

/// Maps `xa-gtyp-widen-inf-opt-one` across every slot of an inferred `("values" ts)` list.
[[nodiscard]] AlVal xa_gtyp_widen_inf_opt_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_widen_inf_opt_list(
      al_tail(xs),
      al_cons(xa_gtyp_widen_inf_opt_one(al_head(xs)), acc)
    );
  }
}

/// Widens inferred (non-explicit) `"nil"`, `("?" T 'inf)`, single-arg containers carrying it, and
/// unannotated `("values" ts)` slots for unannotated gradual defs.
[[nodiscard]] AlVal xa_gtyp_widen_inf_opt(auto t0) {
  if (al_is_pair(t0) &&
    al_equal(al_head(t0), "values") &&
    al_is_null(xa_nth_safe(int64_t{2}, t0))) {
    return al_list("values", xa_gtyp_widen_inf_opt_list(al_nth(int64_t{1}, t0), nullptr));
  } else {
    return xa_gtyp_widen_inf_opt_one(t0);
  }
}

/// Generalizes an unmutated `let`/`let*`-bound `("fn" ...)` carrying local UVs (`uid >= bgid`) into `("poly" bgid fn)`,
/// widening inferred (not explicit) `("?" T 'inf)` bindings only in unannotated `let`s of completely untyped gradual defs.
[[nodiscard]] AlVal xa_gtyp_bind_val_type(auto vn, auto val, auto bgid, auto mset, auto subst, auto state) {
  if (al_equal(val, "__err__") || (!(al_is_null(xa_sb_has_p(vn, mset))))) {
    return nullptr;
  } else {
    const auto rval = xa_gtyp_resolve_eval(val, subst, nullptr);
    if (al_is_pair(rval) &&
      al_equal(al_head(rval), "fn") &&
      al_truthy(xa_gtyp_has_uv_ge_p(al_list(rval), bgid, subst))) {
      const auto refs = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?efftp-refs"); });
      const auto prefs = al_if(al_is_null(refs), [&]() { return nullptr; }, [&]() { return xa_gtyp_eff_refs_ge(refs, bgid, subst, nullptr); });
      if (al_is_null(prefs)) {
        return al_list("poly", bgid, rval);
      } else {
        return al_list("poly", bgid, rval, prefs);
      }
    } else if (al_truthy(xa_gtyp_curfn_untyped_p(state))) {
      return xa_gtyp_widen_inf_opt(rval);
    } else {
      return rval;
    }
  }
}

/// Instantiates a `("poly" min_gid tp)` local binding on use, or returns a monomorphic binding unchanged.
[[nodiscard]] AlVal xa_gtyp_env_lookup_inst(auto tp, auto dyn) {
  if (al_is_pair(tp) && al_equal(al_head(tp), "poly")) {
    const auto ir = xa_gtyp_inst_poly_eval(
      al_nth(int64_t{2}, tp),
      al_nth(int64_t{1}, tp),
      nullptr,
      nullptr,
      al_tail(dyn)
    );
    const auto prefs = xa_nth_safe(int64_t{3}, tp);
    const auto s0 = al_head(dyn);
    const auto s1 = [&]() -> AlVal {
      if (al_is_null(prefs)) {
        return s0;
      } else {
        return xa_avl_put(
          " ?efftp-refs",
          xa_gtyp_eff_remap_refs(
            prefs,
            al_nth(int64_t{1}, ir),
            s0,
            al_if(al_is_null(s0), [&]() { return nullptr; }, [&]() { return al_get(s0, " ?efftp-refs"); })
          ),
          s0
        );
      }
    }();
    return al_cons(al_nth(int64_t{0}, ir), al_cons(s1, al_nth(int64_t{2}, ir)));
  } else {
    return al_cons(tp, dyn);
  }
}

/// Reports whether any type in `xs` derefs to a concrete/rigid type (neither `nil` nor an unbound `"uv"`).
[[nodiscard]] AlVal xa_gtyp_any_concrete_p(auto xs, auto subst) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(xs), subst);
    if ((!al_is_null(d)) && (!(al_is_pair(d) && al_equal(al_head(d), "uv")))) {
      return true;
    } else {
      return xa_gtyp_any_concrete_p(al_tail(xs), subst);
    }
  }
}

/// Reports whether a function type `("fn" fps fret)` carries at least one concrete/rigid parameter or return type.
[[nodiscard]] AlVal xa_gtyp_fn_has_concrete_p(auto ft, auto subst) {
  return al_and(
    al_is_pair(ft),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(ft), "fn"),
        [&]() -> AlVal {
          return xa_gtyp_any_concrete_p(al_cons(al_nth(int64_t{2}, ft), al_nth(int64_t{1}, ft)), subst);
        }
      );
    }
  );
}

/// Checks whether an `ft2` gradual signature `(ptypes . rtype)` has all-0 (completely unannotated) types.
[[nodiscard]] AlVal xa_gtyp_fhit_untyped_p(auto fhit) {
  if (al_is_null(fhit)) {
    return true;
  } else {
    return al_and(
      al_equal(al_tail(fhit), int64_t{0}),
      [&]() -> AlVal {
        return xa_gtyp_all_zero_p(al_head(fhit));
      }
    );
  }
}

/// Predicate returning `t` when every element in a normalized parameter type list is `0` (`any`).
[[nodiscard]] AlVal xa_gtyp_all_zero_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_equal(al_head(xs), int64_t{0}))) {
    return nullptr;
  } else {
    return xa_gtyp_all_zero_p(al_tail(xs));
  }
}

/// Builds a list of `n` `nil` (`any`) parameter slots for unannotated fixed-arity user functions.
[[nodiscard]] std::vector<AlVal> xa_gtyp_mk_nils(int64_t n, std::vector<AlVal> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_gtyp_mk_nils((n - int64_t{1}), al_cons(nullptr, acc));
  }
}

/// Generic return type of builtin `hn` at arity `argc`, preserving multi-value builtins like `ffi-f64-dot-norm-ptr`.
[[nodiscard]] AlVal xa_gtyp_bi_ret_type(auto hn, auto argc) {
  if (al_equal(argc, int64_t{3}) && al_equal(hn, "ffi-f64-dot-norm-ptr")) {
    return al_list("values", al_list("f64", "f64"), true);
  } else if (al_equal(argc, int64_t{2}) && al_equal(hn, "mod")) {
    return "int";
  } else {
    return xa_gtyp_norm_base(xa_typ_builtin_ret(hn, argc));
  }
}

/// Collects expected normalized parameter types for a fixed-arity builtin used as a first-class value.
[[nodiscard]] AlVal xa_gtyp_bi_arg_types(auto bi, auto arity, auto idx, auto acc) {
  if (idx >= arity) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_bi_arg_types(
      bi,
      arity,
      (idx + int64_t{1}),
      al_cons(xa_gtyp_norm_base(xa_typ_builtin_arg_type(bi, arity, idx)), acc)
    );
  }
}

/// Extracts the primary (first) value type when a multi-value `("values" ts ...)` appears in a single-value position.
[[nodiscard]] AlVal xa_gtyp_primary_type(auto val, auto subst) {
  const auto d = xa_gtyp_deref(val, subst);
  if (al_is_pair(d) && al_equal(al_head(d), "values")) {
    if (al_is_pair(al_nth(int64_t{1}, d))) {
      return al_head(al_nth(int64_t{1}, d));
    } else {
      return "nil";
    }
  } else {
    return val;
  }
}

/// Fast predicate testing whether any argument type in `xs` resolves to a multi-value `("values" ...)` tuple.
[[nodiscard]] AlVal xa_gtyp_primary_list_need_p(auto xs, auto subst) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x) &&
      al_truthy([&]() -> AlVal {
        const auto d = xa_gtyp_deref(x, subst);
        return (al_is_pair(d) && al_equal(al_head(d), "values"));
      }())) {
      return true;
    } else {
      return xa_gtyp_primary_list_need_p(al_tail(xs), subst);
    }
  }
}

/// Applies `xa-gtyp-primary-type` to every element of a call-argument type list, reusing `xs` when none is `"values"`.
[[nodiscard]] AlVal xa_gtyp_primary_list(auto xs, auto subst, auto acc) {
  if (al_is_null(acc) && al_is_null(xa_gtyp_primary_list_need_p(xs, subst))) {
    return xs;
  } else {
    return xa_gtyp_primary_list_loop(xs, subst, acc);
  }
}

/// Rebuilding loop for `xa-gtyp-primary-list` when at least one element resolves to `"values"`.
[[nodiscard]] AlVal xa_gtyp_primary_list_loop(auto xs, auto subst, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_primary_list_loop(
      al_tail(xs),
      subst,
      al_cons(xa_gtyp_primary_type(al_head(xs), subst), acc)
    );
  }
}

/// Looks up a module or external `.xao2` function's computed capability effect `("eff" mask efdecl)` from ` ?xfglobs` (` ?xf`/` ?xc`) and ` ?fneffdecl:` in `st0`.
[[nodiscard]] AlVal xa_gtyp_fn_cap_eff(auto nm, auto st0) {
  if (al_is_null(st0)) {
    return nullptr;
  } else {
    const auto globs = xa_sb_get_val(" ?xfglobs", st0);
    const auto hit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_cat(" ?xf ", al_string_downcase(nm)), globs); });
    const auto efdecl = al_if(al_truthy(xa_sb_has_p(" ?has_fneffdecl", st0)), [&]() { return xa_sb_get_val(al_cat(" ?fneffdecl:", nm), st0); }, [&]() { return nullptr; });
    if (!al_is_null(hit)) {
      return al_list("eff", al_tail(hit), efdecl);
    } else {
      const auto xhit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_fncap_ext_lookup(nm, globs); });
      if (!al_is_null(xhit)) {
        return al_list("eff", al_tail(xhit), efdecl);
      } else if (!al_is_null(efdecl)) {
        return al_list("eff", int64_t{0}, efdecl);
      } else {
        return nullptr;
      }
    }
  }
}

/// Replaces rigid effect variable names belonging to `fneff` with named `("euv" ev)` placeholders at a polymorphic call site.
[[nodiscard]] AlVal xa_gtyp_inst_eff_vars(auto evs, auto fneff, auto acc) {
  if (al_is_null(evs)) {
    return al_reverse(acc);
  } else {
    const auto ev = al_head(evs);
    return xa_gtyp_inst_eff_vars(
      al_tail(evs),
      fneff,
      al_cons(al_if((al_is_str(ev) && al_truthy(xa_str_in_list_p(ev, fneff))), [&]() { return al_list("euv", ev); }, [&]() { return ev; }), acc)
    );
  }
}

/// Checks whether any rigid effect variable name in `evs` belongs to `fneff`.
[[nodiscard]] AlVal xa_gtyp_evars_any_in_p(auto evs, auto fneff) {
  if (al_is_null(evs)) {
    return nullptr;
  } else if (al_is_str(al_head(evs)) && al_truthy(xa_str_in_list_p(al_head(evs), fneff))) {
    return true;
  } else {
    return xa_gtyp_evars_any_in_p(al_tail(evs), fneff);
  }
}

/// Substitutes each rigid effect variable in `evs` using `emap`. A variable bound to an UNKNOWN effect stands for
/// `!dyn` (bit 256): always for `'ndyn` (an argument of unknown type met it where nothing but this checker
/// accounts for it, such as the nominal `!e` of `(Router !e)`) and, for a nominal effect argument of a TYPE
/// (`nomty`), for `'dyn` too, so an unknown effect never reads back as a definite one a later `(Router !pure)`
/// could claim. An unbound variable (no argument mentions it, or the argument was the `nil` literal) and any
/// other `'dyn` binding (whose callable the capability pass's typed-effect argument checks account for)
/// contribute nothing; when nothing else remains (`open`) the result is `nil`, the unconstrained effect.
[[nodiscard]] AlVal xa_gtyp_subst_eff_vars_loop(auto evs, auto fneff, auto emap, auto mask, auto outevs, auto nomty, auto open) {
  if (al_is_null(evs)) {
    if (al_truthy(open) && al_equal(mask, int64_t{0}) && al_is_null(outevs)) {
      return nullptr;
    } else {
      return al_list("eff", mask, outevs);
    }
  } else {
    const auto ev = al_head(evs);
    if (al_is_str(ev) && al_truthy(xa_str_in_list_p(ev, fneff))) {
      const auto hit = xa_avl_get(ev, emap);
      const auto hv = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_tail(hit); });
      if (al_eq(hv, al_sym("ndyn")) || (al_truthy(nomty) && al_eq(hv, al_sym("dyn")))) {
        return xa_gtyp_subst_eff_vars_loop(
          al_tail(evs),
          fneff,
          emap,
          (mask | int64_t{256}),
          outevs,
          nomty,
          open
        );
      } else if (al_is_null(hv) || al_eq(hv, al_sym("dyn"))) {
        return xa_gtyp_subst_eff_vars_loop(al_tail(evs), fneff, emap, mask, outevs, nomty, true);
      } else {
        return xa_gtyp_subst_eff_vars_loop(
          al_tail(evs),
          fneff,
          emap,
          (mask | al_nth(int64_t{1}, hv)),
          xa_fncap_union_caps(al_nth(int64_t{2}, hv), outevs),
          nomty,
          open
        );
      }
    } else {
      return xa_gtyp_subst_eff_vars_loop(
        al_tail(evs),
        fneff,
        emap,
        mask,
        al_if((al_is_str(ev) && al_truthy(xa_str_in_list_p(ev, outevs))), [&]() { return outevs; }, [&]() { return al_cons(ev, outevs); }),
        nomty,
        open
      );
    }
  }
}

/// Drops the effect variables of `fneff` from `evs`, keeping every other entry in order.
[[nodiscard]] AlVal xa_gtyp_evars_minus(auto evs, auto fneff, auto acc) {
  if (al_is_null(evs)) {
    return al_reverse(acc);
  } else if (al_is_str(al_head(evs)) && al_truthy(xa_str_in_list_p(al_head(evs), fneff))) {
    return xa_gtyp_evars_minus(al_tail(evs), fneff, acc);
  } else {
    return xa_gtyp_evars_minus(al_tail(evs), fneff, al_cons(al_head(evs), acc));
  }
}

/// Rewrites one `("eff" mask evars)` record under `mode`: `'inst` (call-site placeholders), `'erase` (a
/// first-class reference, which no call instantiates), `'subst` (a call's charge via `emap`) or `'substt` (an
/// instantiated TYPE via `emap`). `nomp` marks a nominal effect argument (`!e` of `(Router !e)`) rather than a
/// function type's effect slot: erasing one, or substituting a `'dyn` binding into one, yields `!dyn` instead of
/// the unconstrained `nil`, which would let the value pass for `(Router !pure)` and charge nothing.
[[nodiscard]] AlVal xa_gtyp_eff_subst_one(auto ef, auto fneff, auto emap, auto mode, auto nomp) {
  if (al_is_null(ef) || al_is_null(fneff)) {
    return ef;
  } else if (al_eq(mode, al_sym("inst"))) {
    return al_list(
      "eff",
      al_nth(int64_t{1}, ef),
      xa_gtyp_inst_eff_vars(al_nth(int64_t{2}, ef), fneff, nullptr)
    );
  } else if (al_eq(mode, al_sym("erase"))) {
    if (al_is_null(xa_gtyp_evars_any_in_p(al_nth(int64_t{2}, ef), fneff))) {
      return ef;
    } else if (al_truthy(nomp)) {
      return al_list(
        "eff",
        (al_nth(int64_t{1}, ef) | int64_t{256}),
        xa_gtyp_evars_minus(al_nth(int64_t{2}, ef), fneff, nullptr)
      );
    } else {
      return nullptr;
    }
  } else {
    if (al_truthy(xa_gtyp_evars_any_in_p(al_nth(int64_t{2}, ef), fneff))) {
      return xa_gtyp_subst_eff_vars_loop(
        al_nth(int64_t{2}, ef),
        fneff,
        emap,
        al_nth(int64_t{1}, ef),
        nullptr,
        al_and(nomp, [&]() -> AlVal { return al_eq(mode, al_sym("substt")); }),
        nullptr
      );
    } else {
      return ef;
    }
  }
}

/// Explicit-stack type rewriter instantiating, substituting, or erasing `fneff` effect vars anywhere in `ty`.
[[nodiscard]] AlVal xa_gtyp_rw_eff_eval(auto ty, auto fneff, auto emap, auto mode, auto kstk) {
  if (al_is_null(ty) || al_is_null(fneff) || al_is_null(al_is_pair(ty))) {
    return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk);
  } else {
    const auto tg = al_head(ty);
    if (al_equal(tg, "fn")) {
      const auto ps = al_nth(int64_t{1}, ty);
      const auto rt = al_nth(int64_t{2}, ty);
      const auto ef = xa_gtyp_eff_subst_one(xa_gtyp_fn_eff(ty), fneff, emap, mode, nullptr);
      if (al_is_null(ps)) {
        return xa_gtyp_rw_eff_eval(
          rt,
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{1}, nullptr, ef), kstk)
        );
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(ps),
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{0}, nullptr, al_tail(ps), rt, ef), kstk)
        );
      }
    } else if (al_equal(tg, "?")) {
      return xa_gtyp_rw_eff_eval(
        al_nth(int64_t{1}, ty),
        fneff,
        emap,
        mode,
        al_cons(al_list(int64_t{2}, xa_nth_safe(int64_t{2}, ty)), kstk)
      );
    } else if (al_equal(tg, "values")) {
      const auto ts = al_nth(int64_t{1}, ty);
      const auto fl = xa_nth_safe(int64_t{2}, ty);
      if (al_is_null(ts)) {
        return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk);
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(ts),
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{3}, nullptr, al_tail(ts), fl), kstk)
        );
      }
    } else if (al_equal(tg, "g") || al_equal(tg, "m")) {
      const auto args = al_nth(int64_t{2}, ty);
      const auto lits = xa_nth_safe(int64_t{3}, ty);
      if (al_is_null(args)) {
        return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk);
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(args),
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{4}, tg, al_nth(int64_t{1}, ty), nullptr, al_tail(args), lits), kstk)
        );
      }
    } else if (al_equal(tg, "or")) {
      const auto ms = al_nth(int64_t{1}, ty);
      if (al_is_null(al_is_pair(ms))) {
        return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk);
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(ms),
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{5}, nullptr, al_tail(ms), xa_nth_safe(int64_t{2}, ty)), kstk)
        );
      }
    } else if (al_equal(tg, "u")) {
      return xa_gtyp_rw_eff_eval(
        al_nth(int64_t{1}, ty),
        fneff,
        emap,
        mode,
        al_cons(al_list(int64_t{6}, al_nth(int64_t{2}, ty)), kstk)
      );
    } else if (al_equal(tg, "eff")) {
      return xa_gtyp_rw_eff_cont(
        xa_gtyp_eff_subst_one(ty, fneff, emap, mode, true),
        fneff,
        emap,
        mode,
        kstk
      );
    } else if (al_equal(tg, "vn")) {
      return xa_gtyp_rw_eff_eval(
        al_nth(int64_t{2}, ty),
        fneff,
        emap,
        mode,
        al_cons(al_list(
          int64_t{8},
          al_nth(int64_t{1}, ty),
          al_nth(int64_t{3}, ty),
          xa_nth_safe(int64_t{4}, ty)
        ), kstk)
      );
    } else {
      return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk);
    }
  }
}

/// Continuation step for `xa-gtyp-rw-eff-eval` rebuilding rewritten function, optional, values, unique, union, and container types.
[[nodiscard]] AlVal xa_gtyp_rw_eff_cont(auto val, auto fneff, auto emap, auto mode, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (al_equal(k, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_rw_eff_eval(
          al_nth(int64_t{3}, fr),
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{1}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem)
        );
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(todo),
          fneff,
          emap,
          mode,
          al_cons(al_list(
            int64_t{0},
            ndone,
            al_tail(todo),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem)
        );
      }
    } else if (al_equal(k, int64_t{1})) {
      return xa_gtyp_rw_eff_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        fneff,
        emap,
        mode,
        rem
      );
    } else if (al_equal(k, int64_t{2})) {
      const auto inf = al_nth(int64_t{1}, fr);
      return xa_gtyp_rw_eff_cont(
        al_if(al_is_null(inf), [&]() { return al_list("?", val); }, [&]() { return al_list("?", val, inf); }),
        fneff,
        emap,
        mode,
        rem
      );
    } else if (al_equal(k, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        const auto fl = al_nth(int64_t{3}, fr);
        return xa_gtyp_rw_eff_cont(
          al_if(al_is_null(fl), [&]() { return al_list("values", al_reverse(ndone)); }, [&]() { return al_list("values", al_reverse(ndone), fl); }),
          fneff,
          emap,
          mode,
          rem
        );
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(todo),
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (al_equal(k, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto inf = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_gtyp_rw_eff_cont(xa_gtyp_mk_or_k(al_reverse(ndone), inf), fneff, emap, mode, rem);
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(todo),
          fneff,
          emap,
          mode,
          al_cons(al_list(int64_t{5}, ndone, al_tail(todo), inf), rem)
        );
      }
    } else if (al_equal(k, int64_t{6})) {
      return xa_gtyp_rw_eff_eval(
        al_nth(int64_t{1}, fr),
        fneff,
        emap,
        mode,
        al_cons(al_list(int64_t{7}, val), rem)
      );
    } else if (al_equal(k, int64_t{7})) {
      return xa_gtyp_rw_eff_cont(al_list("u", al_nth(int64_t{1}, fr), val), fneff, emap, mode, rem);
    } else if (al_equal(k, int64_t{8})) {
      return xa_gtyp_rw_eff_cont(
        xa_gtyp_mk_vn_k(
          al_nth(int64_t{1}, fr),
          val,
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr)
        ),
        fneff,
        emap,
        mode,
        rem
      );
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto todo = al_nth(int64_t{4}, fr);
      if (al_is_null(todo)) {
        const auto lits = al_nth(int64_t{5}, fr);
        return xa_gtyp_rw_eff_cont(
          al_if(al_is_null(lits), [&]() { return al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone)); }, [&]() { return al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone), lits); }),
          fneff,
          emap,
          mode,
          rem
        );
      } else {
        return xa_gtyp_rw_eff_eval(
          al_head(todo),
          fneff,
          emap,
          mode,
          al_cons(al_list(
            int64_t{4},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(todo),
            al_nth(int64_t{5}, fr)
          ), rem)
        );
      }
    }
  }
}

/// Applies `xa-gtyp-rw-eff-eval` to every type in `pts`.
[[nodiscard]] AlVal xa_gtyp_rw_eff_list(auto pts, auto fneff, auto emap, auto mode, auto acc) {
  if (al_is_null(pts)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_rw_eff_list(
      al_tail(pts),
      fneff,
      emap,
      mode,
      al_cons(xa_gtyp_rw_eff_eval(al_head(pts), fneff, emap, mode, nullptr), acc)
    );
  }
}

/// Merges an actual effect `aef` (or `'dyn` when `nil`) into `emap` for each effect variable in `pevs` belonging to
/// `fneff`. A non-nil `invp` marks an INVARIANT occurrence (the effect argument of a nominal type such as `(Sink !e)`),
/// where a second, different actual effect is a type error rather than a bitwise union: `(Sink !pure)` and `(Sink !io)`
/// are unrelated types, so one `!e` can never stand for both.
[[nodiscard]] AlVal xa_gtyp_bind_eff_evars_k(auto pevs, auto aef, auto fneff, auto emap, auto invp) {
  if (al_is_null(pevs)) {
    return emap;
  } else {
    const auto ev = al_head(pevs);
    if (al_is_str(ev) && al_truthy(xa_str_in_list_p(ev, fneff))) {
      const auto hit = xa_avl_get(ev, emap);
      [[maybe_unused]] const auto _ic = xa_gtyp_chk_eff_invariant(ev, hit, aef, invp);
      const auto nval = [&]() -> AlVal {
        if ((!al_is_null(hit)) && al_eq(al_tail(hit), al_sym("ndyn"))) {
          return al_sym("ndyn");
        } else if (al_is_null(aef)) {
          return al_sym("dyn");
        } else if (al_is_null(hit)) {
          return aef;
        } else if (al_eq(al_tail(hit), al_sym("dyn"))) {
          return al_sym("dyn");
        } else {
          return al_list(
            "eff",
            (al_nth(int64_t{1}, al_tail(hit)) | al_nth(int64_t{1}, aef)),
            xa_fncap_union_caps(al_nth(int64_t{2}, aef), al_nth(int64_t{2}, al_tail(hit)))
          );
        }
      }();
      return xa_gtyp_bind_eff_evars_k(al_tail(pevs), aef, fneff, xa_avl_put(ev, nval, emap), invp);
    } else {
      return xa_gtyp_bind_eff_evars_k(al_tail(pevs), aef, fneff, emap, invp);
    }
  }
}

/// Rejects a second, different effect bound to the same effect variable at an invariant occurrence, comparing
/// effect sets order-insensitively and rejecting a definite non-!dyn effect paired with an unknown/dynamic one.
[[nodiscard]] AlVal xa_gtyp_chk_eff_invariant(auto ev, auto hit, auto aef, auto invp) {
  if (al_is_null(invp) || al_is_null(hit) || al_is_null(aef)) {
    return true;
  } else if (al_eq(al_tail(hit), al_sym("dyn")) || al_eq(al_tail(hit), al_sym("ndyn"))) {
    if (al_truthy(xa_gtyp_eff_definite_p(aef))) {
      throw std::runtime_error(al_str(al_cat("Type error: effect argument !", al_cat(ev, al_cat(" of an invariant type is bound to both !dyn and ", xa_gtyp_fmt_eff(aef))))));
    } else {
      return true;
    }
  } else if (al_is_null(xa_gtyp_eff_eq_p(al_tail(hit), aef))) {
    throw std::runtime_error(al_str(al_cat("Type error: effect argument !", al_cat(ev, al_cat(" of an invariant type is bound to both ", al_cat(xa_gtyp_fmt_eff(al_tail(hit)), al_cat(" and ", xa_gtyp_fmt_eff(aef))))))));
  } else {
    return true;
  }
}

/// Marks each effect variable of `fneff` in `evs` as `'ndyn` in invariant map `imap`, rejecting a conflict with an
/// already-pinned definite non-!dyn invariant effect.
[[nodiscard]] AlVal xa_gtyp_bind_eff_inv_unk(auto evs, auto fneff, auto imap) {
  if (al_is_null(evs)) {
    return imap;
  } else {
    const auto ev = al_head(evs);
    if (al_is_str(ev) && al_truthy(xa_str_in_list_p(ev, fneff))) {
      const auto hit = xa_avl_get(ev, imap);
      if ((!al_is_null(hit)) &&
        al_is_pair(al_tail(hit)) &&
        al_truthy(xa_gtyp_eff_definite_p(al_tail(hit)))) {
        throw std::runtime_error(al_str(al_cat("Type error: effect argument !", al_cat(ev, al_cat(" of an invariant type is bound to both ", al_cat(xa_gtyp_fmt_eff(al_tail(hit)), " and !dyn"))))));
      } else {
        return xa_gtyp_bind_eff_inv_unk(al_tail(evs), fneff, xa_avl_put(ev, al_sym("ndyn"), imap));
      }
    } else {
      return xa_gtyp_bind_eff_inv_unk(al_tail(evs), fneff, imap);
    }
  }
}

/// Covariant binding of effect variables, used where a wider effect still accepts a narrower actual one
/// (a callback parameter's own `(fn ... !e)` annotation).
[[nodiscard]] AlVal xa_gtyp_bind_eff_evars(auto pevs, auto aef, auto fneff, auto emap) {
  return xa_gtyp_bind_eff_evars_k(pevs, aef, fneff, emap, nullptr);
}

/// Pushes parallel `(param-type . actual-type)` pairs onto a worklist `stk`.
[[nodiscard]] AlVal xa_gtyp_push_type_pairs(auto ps, auto as, auto stk) {
  if (al_is_null(ps) || al_is_null(as)) {
    return stk;
  } else {
    return xa_gtyp_push_type_pairs(
      al_tail(ps),
      al_tail(as),
      al_cons(al_cons(al_head(ps), al_head(as)), stk)
    );
  }
}

/// Pushes parallel `(list param-type actual-type invp)` items onto the effect-binding worklist `stk`.
[[nodiscard]] AlVal xa_gtyp_push_eff_pairs(auto ps, auto as, auto invp, auto stk) {
  if (al_is_null(ps) || al_is_null(as)) {
    return stk;
  } else {
    return xa_gtyp_push_eff_pairs(
      al_tail(ps),
      al_tail(as),
      invp,
      al_cons(al_list(al_head(ps), al_head(as), invp), stk)
    );
  }
}

/// Pushes `(list pt at_i invp)` for every actual type in `ats` onto `stk`.
[[nodiscard]] AlVal xa_gtyp_push_eff_one_to_all(auto pt, auto ats, auto invp, auto stk) {
  if (al_is_null(ats)) {
    return stk;
  } else {
    return xa_gtyp_push_eff_one_to_all(
      pt,
      al_tail(ats),
      invp,
      al_cons(al_list(pt, al_head(ats), invp), stk)
    );
  }
}

/// Pushes `(list pt_i at invp)` for every parameter type in `pts` onto `stk`.
[[nodiscard]] AlVal xa_gtyp_push_eff_all_to_one(auto pts, auto at, auto invp, auto stk) {
  if (al_is_null(pts)) {
    return stk;
  } else {
    return xa_gtyp_push_eff_all_to_one(
      al_tail(pts),
      at,
      invp,
      al_cons(al_list(al_head(pts), at, invp), stk)
    );
  }
}

/// Tests whether a union member has the same head shape as the actual argument type, so only the member
/// that can really be instantiated at this call site contributes effect bindings.
[[nodiscard]] AlVal xa_gtyp_eff_or_shape_p(auto m, auto at) {
  return (al_is_pair(m) && al_is_pair(at) && al_equal(al_head(m), al_head(at)));
}

/// Pushes the shape-matching members of a closed union onto the effect-binding worklist, carrying `invp`
/// so a union-wrapped callback (`(or (fn (i64) i64 !e) i64)`) still binds `!e` from the actual argument.
[[nodiscard]] AlVal xa_gtyp_push_eff_or(auto ms, auto at, auto invp, auto stk) {
  if (al_is_null(ms)) {
    return stk;
  } else if (al_truthy(xa_gtyp_eff_or_shape_p(al_head(ms), at))) {
    return xa_gtyp_push_eff_or(al_tail(ms), at, invp, al_cons(al_list(al_head(ms), at, invp), stk));
  } else {
    return xa_gtyp_push_eff_or(al_tail(ms), at, invp, stk);
  }
}

/// Pushes the shape-matching cross product of a union parameter's members and a union ACTUAL's members, so
/// `(or (Router !e) i64)` still binds `!e` when the argument is itself the union `(or (Router !io) i64)`.
[[nodiscard]] AlVal xa_gtyp_push_eff_or_ors(auto ms, auto ats, auto invp, auto stk) {
  if (al_is_null(ats)) {
    return stk;
  } else {
    return xa_gtyp_push_eff_or_ors(
      ms,
      al_tail(ats),
      invp,
      xa_gtyp_push_eff_or(ms, al_head(ats), invp, stk)
    );
  }
}

/// Element terms an actual vector-like type offers to one parameter element position: `(vec T)` and
/// `(vec T N)` offer their element, a heterogeneous or tuple term offers each slot, so a cross-tag
/// coercion (`(vec (fn ... !e))` from `(vec (fn ... !io) 2)`) never drops the effect binding.
[[nodiscard]] AlVal xa_gtyp_eff_vec_elems(auto at) {
  if (al_is_null(al_is_pair(at))) {
    return nullptr;
  } else if (al_equal(al_head(at), "vn")) {
    return al_list(al_nth(int64_t{2}, at));
  } else if (al_equal(al_head(at), "g") &&
    al_truthy(xa_str_in(al_nth(int64_t{1}, at), "vec", "tuple", "list", "pvec"))) {
    return al_nth(int64_t{2}, at);
  } else if (al_equal(al_head(at), "h") && al_truthy(xa_str_in(al_nth(int64_t{1}, at), "vec", "list"))) {
    return al_nth(int64_t{2}, at);
  } else {
    return nullptr;
  }
}

/// Tests whether a parameter type tag names a sequence container whose single element position accepts
/// every slot of a differently tagged actual sequence (`(list T)` from a `(pair A B)`, `(vec T)` from a tuple).
[[nodiscard]] AlVal xa_gtyp_eff_seq_tag_p(auto nm) {
  return xa_str_in(nm, "vec", "list", "pvec", "tuple");
}

/// Marks every effect variable of `fneff` in `evs` as bound to an UNKNOWN effect `val` (`'dyn` or `'ndyn`, see
/// `xa-gtyp-subst-eff-vars-loop`); `'ndyn` absorbs every other binding and `'dyn` absorbs all but `'ndyn`.
[[nodiscard]] AlVal xa_gtyp_bind_eff_mark(auto evs, auto fneff, auto emap, auto val) {
  if (al_is_null(evs)) {
    return emap;
  } else {
    const auto ev = al_head(evs);
    if (al_is_str(ev) && al_truthy(xa_str_in_list_p(ev, fneff))) {
      const auto hit = xa_avl_get(ev, emap);
      return xa_gtyp_bind_eff_mark(
        al_tail(evs),
        fneff,
        al_if(((!al_is_null(hit)) && al_eq(al_tail(hit), al_sym("ndyn"))), [&]() { return emap; }, [&]() { return xa_avl_put(ev, val, emap); }),
        val
      );
    } else {
      return xa_gtyp_bind_eff_mark(al_tail(evs), fneff, emap, val);
    }
  }
}

/// Tags every type in `pts` with invariant flag `invp`, prepending `(cons ty invp)` items onto `acc`.
[[nodiscard]] AlVal xa_gtyp_tag_inv_list(auto pts, auto invp, auto acc) {
  if (al_is_null(al_is_pair(pts))) {
    return acc;
  } else {
    return xa_gtyp_tag_inv_list(al_tail(pts), invp, al_cons(al_cons(al_head(pts), invp), acc));
  }
}

/// Tags each type argument of a `("g"/"m" name args)` term with per-position invariance (`'strict` and `'contra`
/// force `t`), prepending `(cons arg ninv)` items onto `acc`.
[[nodiscard]] AlVal xa_gtyp_tag_inv_g(auto name, auto mode, auto args, auto invp, auto idx, auto subst, auto acc) {
  if (al_is_null(al_is_pair(args))) {
    return acc;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    const auto ninv = al_or(
      invp,
      [&]() -> AlVal {
        return (al_eq(m, al_sym("strict")) || al_eq(m, al_sym("contra")));
      }
    );
    return xa_gtyp_tag_inv_g(
      name,
      mode,
      al_tail(args),
      invp,
      (idx + int64_t{1}),
      subst,
      al_cons(al_cons(al_head(args), ninv), acc)
    );
  }
}

/// Pushes paired `("g"/"m" name args)` parameter and actual types onto `xa-gtyp-bind-eff-work`'s worklist using
/// each argument position's computed variance (`'strict` and `'contra` force `ninv = t`).
[[nodiscard]] AlVal xa_gtyp_push_eff_g_pairs(auto name, auto mode, auto pts, auto ats, auto invp, auto idx, auto subst, auto acc) {
  if (al_is_null(al_is_pair(pts)) || al_is_null(al_is_pair(ats))) {
    return acc;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    const auto ninv = [&]() -> AlVal {
      if (al_is_null(invp) && al_truthy(xa_gtyp_eff_cov_at_p(name, idx, subst))) {
        return al_sym("cov");
      } else if (al_truthy(invp) || al_eq(m, al_sym("strict")) || al_eq(m, al_sym("contra"))) {
        return true;
      } else {
        return nullptr;
      }
    }();
    return xa_gtyp_push_eff_g_pairs(
      name,
      mode,
      al_tail(pts),
      al_tail(ats),
      invp,
      (idx + int64_t{1}),
      subst,
      al_cons(al_list(al_head(pts), al_head(ats), ninv), acc)
    );
  }
}

/// Splits the effect variables a worklist of `(type . invp)` items mentions into `(fnevs . nomevs)`:
/// covariant callback effect slots go to `fnevs`, while nominal effect arguments (`!e` of `(Router !e)`),
/// function parameter types, and anything nested inside an invariant (`'strict`) or contravariant (`'contra`)
/// container/nominal position go to `nomevs`.
[[nodiscard]] AlVal xa_gtyp_type_evars_split(auto stk, auto fnevs, auto nomevs, auto subst) {
  if (al_is_null(stk)) {
    return al_cons(fnevs, nomevs);
  } else {
    const auto it = al_head(stk);
    const auto t0 = al_head(it);
    const auto invp = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(t0))) {
      return xa_gtyp_type_evars_split(rem, fnevs, nomevs, subst);
    } else if (al_equal(al_head(t0), "eff")) {
      return xa_gtyp_type_evars_split(
        rem,
        fnevs,
        xa_fncap_union_caps(al_nth(int64_t{2}, t0), nomevs),
        subst
      );
    } else if (al_equal(al_head(t0), "fn")) {
      const auto ef = xa_gtyp_fn_eff(t0);
      const auto r1 = al_cons(al_cons(al_nth(int64_t{2}, t0), invp), xa_gtyp_tag_inv_list(al_nth(int64_t{1}, t0), true, rem));
      if (al_truthy(invp)) {
        return xa_gtyp_type_evars_split(
          r1,
          fnevs,
          al_if(al_is_pair(ef), [&]() { return xa_fncap_union_caps(al_nth(int64_t{2}, ef), nomevs); }, [&]() { return nomevs; }),
          subst
        );
      } else {
        return xa_gtyp_type_evars_split(
          r1,
          al_if(al_is_pair(ef), [&]() { return xa_fncap_union_caps(al_nth(int64_t{2}, ef), fnevs); }, [&]() { return fnevs; }),
          nomevs,
          subst
        );
      }
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      const auto nm = al_nth(int64_t{1}, t0);
      return xa_gtyp_type_evars_split(
        xa_gtyp_tag_inv_g(
          nm,
          xa_gtyp_inv_mode(nm),
          al_nth(int64_t{2}, t0),
          invp,
          int64_t{0},
          subst,
          al_if(al_is_pair(lits), [&]() { return xa_gtyp_tag_inv_list(lits, invp, rem); }, [&]() { return rem; })
        ),
        fnevs,
        nomevs,
        subst
      );
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_type_evars_split(
        al_if(al_is_pair(lits), [&]() { return xa_gtyp_tag_inv_list(lits, invp, rem); }, [&]() { return rem; }),
        fnevs,
        nomevs,
        subst
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_type_evars_split(
        xa_gtyp_tag_inv_list(al_nth(int64_t{1}, t0), invp, rem),
        fnevs,
        nomevs,
        subst
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_type_evars_split(
        al_cons(al_cons(al_nth(int64_t{1}, t0), invp), rem),
        fnevs,
        nomevs,
        subst
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_type_evars_split(
        al_cons(al_cons(al_nth(int64_t{1}, t0), invp), al_cons(al_cons(al_nth(int64_t{2}, t0), invp), rem)),
        fnevs,
        nomevs,
        subst
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_type_evars_split(
        al_cons(al_cons(al_nth(int64_t{2}, t0), invp), rem),
        fnevs,
        nomevs,
        subst
      );
    } else {
      return xa_gtyp_type_evars_split(rem, fnevs, nomevs, subst);
    }
  }
}

/// Binds every effect variable of `fneff` mentioned in `pts` (under invariant flag `invp` and substitution `subst`)
/// to an unknown effect, updating `(emap . imap)`: covariant slots mark `'dyn` in `emap`, nominal/invariant/
/// contravariant slots mark `'ndyn` in `imap`.
[[nodiscard]] AlVal xa_gtyp_bind_eff_unknown_pair(auto pts, auto invp, auto fneff, auto subst, auto emap, auto imap) {
  const auto sp = xa_gtyp_type_evars_split(
    xa_gtyp_tag_inv_list(pts, invp, nullptr),
    nullptr,
    nullptr,
    subst
  );
  return al_cons(xa_gtyp_bind_eff_mark(al_head(sp), fneff, emap, al_sym("dyn")), xa_gtyp_bind_eff_inv_unk(al_tail(sp), fneff, imap));
}

/// Reconciles invariant (`imap`) and covariant (`emap`) effect bindings for every callee effect parameter:
/// each invariant binding pins the parameter's exact effect, and any covariant binding must be a sub-effect of it.
[[nodiscard]] AlVal xa_gtyp_reconcile_eff_maps(auto fneff, auto emap, auto imap) {
  if (al_is_null(fneff)) {
    return emap;
  } else {
    const auto ev = al_head(fneff);
    const auto ihit = xa_avl_get(ev, imap);
    const auto chit = xa_avl_get(ev, emap);
    if (al_is_null(ihit)) {
      return xa_gtyp_reconcile_eff_maps(al_tail(fneff), emap, imap);
    } else if (al_eq(al_tail(ihit), al_sym("ndyn")) || al_eq(al_tail(ihit), al_sym("dyn"))) {
      const auto nval = [&]() -> AlVal {
        if (al_eq(al_tail(ihit), al_sym("ndyn")) ||
          ((!al_is_null(chit)) && al_eq(al_tail(chit), al_sym("ndyn")))) {
          return al_sym("ndyn");
        } else {
          return al_sym("dyn");
        }
      }();
      return xa_gtyp_reconcile_eff_maps(al_tail(fneff), xa_avl_put(ev, nval, emap), imap);
    } else if (al_is_null(chit)) {
      return xa_gtyp_reconcile_eff_maps(al_tail(fneff), xa_avl_put(ev, al_tail(ihit), emap), imap);
    } else if (al_eq(al_tail(chit), al_sym("dyn")) || al_eq(al_tail(chit), al_sym("ndyn"))) {
      if (al_truthy(xa_gtyp_eff_definite_p(al_tail(ihit)))) {
        throw std::runtime_error(al_str(al_cat("Type error: effect argument !", al_cat(ev, al_cat(" of an invariant type is bound to both ", al_cat(xa_gtyp_fmt_eff(al_tail(ihit)), " and !dyn"))))));
      } else {
        return xa_gtyp_reconcile_eff_maps(al_tail(fneff), xa_avl_put(ev, al_tail(ihit), emap), imap);
      }
    } else if (al_truthy(xa_gtyp_eff_sub_p(al_tail(chit), al_tail(ihit)))) {
      return xa_gtyp_reconcile_eff_maps(al_tail(fneff), xa_avl_put(ev, al_tail(ihit), emap), imap);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: effect argument !", al_cat(ev, al_cat(" of an invariant type is bound to both ", al_cat(xa_gtyp_fmt_eff(al_tail(ihit)), al_cat(" and ", xa_gtyp_fmt_eff(al_tail(chit)))))))));
    }
  }
}

/// Effect variables of `fneff` that no raw parameter type in `rawps` mentions: only the return type publishes
/// them, so no argument can bind them.
[[nodiscard]] AlVal xa_gtyp_ret_only_evars(auto rawps, auto fneff) {
  if (al_is_null(fneff)) {
    return nullptr;
  } else {
    return xa_gtyp_evars_minus(fneff, xa_fncap_rawt_evars(rawps, nullptr), nullptr);
  }
}

/// The `("eff" mask nil)` record of `fn`'s own inferred capabilities when it has return-only effect variables
/// and some capability, else nil. Every callable `fn`'s body builds into its result is charged to `fn`, so those
/// capabilities bound what a callback typed with such a variable can do; a function with none keeps the variable
/// polymorphic, as the phantom effect argument of a generated constructor (`make-Phantom`) needs.
[[nodiscard]] AlVal xa_gtyp_ret_only_eff(auto fn, auto rawps, auto fneff, auto st0) {
  if (al_is_null(xa_gtyp_ret_only_evars(rawps, fneff))) {
    return nullptr;
  } else {
    const auto ce = xa_gtyp_fn_cap_eff(fn, st0);
    const auto m = al_if(al_is_pair(ce), [&]() { return al_nth(int64_t{1}, ce); }, [&]() { return int64_t{0}; });
    if (al_is_int(m) && (!(al_equal(m, int64_t{0})))) {
      return al_list("eff", m, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Binds each effect variable of `evs` the call left unbound in `emap` to `eff`.
[[nodiscard]] AlVal xa_gtyp_bind_ro_loop(auto evs, auto eff, auto emap) {
  if (al_is_null(evs)) {
    return emap;
  } else if (!(al_is_null(xa_avl_get(al_head(evs), emap)))) {
    return xa_gtyp_bind_ro_loop(al_tail(evs), eff, emap);
  } else {
    return xa_gtyp_bind_ro_loop(al_tail(evs), eff, xa_avl_put(al_head(evs), eff, emap));
  }
}

/// Binds the return-only effect variables of a call to `hn` to `hn`'s own capabilities (`xa-gtyp-ret-only-eff`),
/// so `(specs ls)` of `(def (specs !e) ((ls (list i64))) -> (list (ChildSpec sym sym !e)) (!io !actors !e) ...)`
/// reads back as `(list (ChildSpec sym sym (!io !actors)))`, never as a polymorphic result passing for `!pure`.
[[nodiscard]] AlVal xa_gtyp_bind_ret_only(auto hn, auto rawps, auto fneff, auto st0, auto emap) {
  const auto eff = xa_gtyp_ret_only_eff(hn, rawps, fneff, st0);
  if (al_is_null(eff)) {
    return emap;
  } else {
    return xa_gtyp_bind_ro_loop(xa_gtyp_ret_only_evars(rawps, fneff), eff, emap);
  }
}

/// Extends the skolem type map of `fn`'s body check so each return-only effect variable reads as `fn`'s own
/// capabilities (`xa-gtyp-ret-only-eff`), exactly what every call site binds it to.
[[nodiscard]] AlVal xa_gtyp_ret_only_tmap(auto fn, auto rawps, auto st0, auto tmap) {
  const auto fneff = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?gfneff:", fn), st0); });
  const auto eff = xa_gtyp_ret_only_eff(fn, rawps, fneff, st0);
  if (al_is_null(eff)) {
    return tmap;
  } else {
    return xa_gtyp_ro_tmap_loop(xa_gtyp_ret_only_evars(rawps, fneff), eff, tmap);
  }
}

/// Maps the effect token `!ev` of each `ev` in `evs` to `eff` in `tmap`.
[[nodiscard]] AlVal xa_gtyp_ro_tmap_loop(auto evs, auto eff, auto tmap) {
  if (al_is_null(evs)) {
    return tmap;
  } else {
    return xa_gtyp_ro_tmap_loop(
      al_tail(evs),
      eff,
      xa_avl_put(al_cat("!", al_head(evs)), eff, tmap)
    );
  }
}

/// True when actual type `at` says nothing about the effects the structured parameter type `pt` carries: gradual
/// `any`, an unbound unification variable, the heterogeneous-slot marker, a heterogeneous literal that records no
/// element types, or a bare container name standing for any instance of `pt`. A `(Router !e)` parameter met by
/// such an argument cannot bind `!e`; leaving it unbound would charge nothing for the callbacks inside.
[[nodiscard]] AlVal xa_gtyp_eff_at_unknown_p(auto pt, auto at) {
  if (al_is_null(at)) {
    return true;
  } else if (al_equal(at, "__het__")) {
    return true;
  } else if (al_is_str(at)) {
    return al_and(
      (al_equal(al_head(pt), "g") || al_equal(al_head(pt), "m")),
      [&]() -> AlVal {
        return xa_gtyp_gradual_compat_p(pt, at);
      }
    );
  } else if (al_equal(al_head(at), "uv")) {
    return true;
  } else if (al_equal(al_head(at), "h")) {
    return al_is_null(xa_gtyp_het_elems(at));
  } else {
    return nullptr;
  }
}

/// Explicit-worklist matcher binding callee effect parameters `fneff` from instantiated param types and actual arg
/// types. Each worklist entry carries `(list pt at invp)` so nominal effect arguments and types nested inside a
/// strict invariant container (`(pid M)`) pin exact bindings in `imap`, while covariant callback occurrences collect
/// lower bounds in `emap` checked as sub-effects by `xa-gtyp-reconcile-eff-maps`.
[[nodiscard]] AlVal xa_gtyp_bind_eff_work(auto stk, auto fneff, auto subst, auto emap, auto imap) {
  if (al_is_null(stk)) {
    return xa_gtyp_reconcile_eff_maps(fneff, emap, imap);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto pt = al_nth(int64_t{0}, it);
    const auto at = xa_gtyp_deref(al_nth(int64_t{1}, it), subst);
    const auto invp = al_nth(int64_t{2}, it);
    if (al_is_null(pt) ||
      al_is_null(al_is_pair(pt)) ||
      al_equal(at, "nil") ||
      al_equal(at, "__err__")) {
      return xa_gtyp_bind_eff_work(rem, fneff, subst, emap, imap);
    } else {
      const auto tg = al_head(pt);
      if (al_is_null(xa_str_in(tg, "eff", "fn", "?", "or")) &&
        al_truthy(xa_gtyp_eff_at_unknown_p(pt, at))) {
        const auto res = xa_gtyp_bind_eff_unknown_pair(al_list(pt), invp, fneff, subst, emap, imap);
        return xa_gtyp_bind_eff_work(rem, fneff, subst, al_head(res), al_tail(res));
      } else if (al_is_pair(at) && al_equal(al_head(at), "u")) {
        return xa_gtyp_bind_eff_work(
          al_cons(al_list(pt, al_nth(int64_t{1}, at), invp), al_cons(al_list(pt, al_nth(int64_t{2}, at), invp), rem)),
          fneff,
          subst,
          emap,
          imap
        );
      } else if ((!(al_equal(tg, "or"))) && al_truthy(xa_gtyp_or_p(at))) {
        return xa_gtyp_bind_eff_work(
          xa_gtyp_push_eff_one_to_all(pt, al_nth(int64_t{1}, at), invp, rem),
          fneff,
          subst,
          emap,
          imap
        );
      } else if ((!(al_equal(tg, "?"))) && al_is_pair(at) && al_equal(al_head(at), "?")) {
        return xa_gtyp_bind_eff_work(
          al_cons(al_list(pt, al_nth(int64_t{1}, at), invp), rem),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "fn")) {
        const auto pef = xa_gtyp_fn_eff(pt);
        const auto atfn = (al_is_pair(at) && al_equal(al_head(at), "fn"));
        const auto aef0 = al_if(al_truthy(atfn), [&]() { return xa_gtyp_fn_eff(at); }, [&]() { return nullptr; });
        const auto aef = al_if((al_is_pair(aef0) && al_truthy(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, aef0)))), [&]() { return nullptr; }, [&]() { return aef0; });
        const auto hasp = al_and(
          (!al_is_null(pef)),
          [&]() -> AlVal {
            return xa_gtyp_evars_any_in_p(al_nth(int64_t{2}, pef), fneff);
          }
        );
        const auto emap1 = al_if((al_is_null(invp) && al_truthy(hasp)), [&]() { return xa_gtyp_bind_eff_evars(al_nth(int64_t{2}, pef), aef, fneff, emap); }, [&]() { return emap; });
        const auto imap1 = [&]() -> AlVal {
          if ((!al_is_null(invp)) && al_truthy(hasp)) {
            if (!al_is_null(aef)) {
              return xa_gtyp_bind_eff_evars_k(al_nth(int64_t{2}, pef), aef, fneff, imap, true);
            } else {
              return xa_gtyp_bind_eff_inv_unk(al_nth(int64_t{2}, pef), fneff, imap);
            }
          } else {
            return imap;
          }
        }();
        if (al_truthy(atfn)) {
          return xa_gtyp_bind_eff_work(
            xa_gtyp_push_eff_pairs(
              al_nth(int64_t{1}, pt),
              al_nth(int64_t{1}, at),
              true,
              al_cons(al_list(al_nth(int64_t{2}, pt), al_nth(int64_t{2}, at), invp), rem)
            ),
            fneff,
            subst,
            emap1,
            imap1
          );
        } else {
          const auto r1 = xa_gtyp_bind_eff_unknown_pair(
            al_list(al_nth(int64_t{2}, pt)),
            invp,
            fneff,
            subst,
            emap1,
            imap1
          );
          const auto r2 = xa_gtyp_bind_eff_unknown_pair(
            al_nth(int64_t{1}, pt),
            true,
            fneff,
            subst,
            al_head(r1),
            al_tail(r1)
          );
          return xa_gtyp_bind_eff_work(rem, fneff, subst, al_head(r2), al_tail(r2));
        }
      } else if (al_equal(tg, "?")) {
        if (al_is_pair(at) && al_equal(al_head(at), "?")) {
          return xa_gtyp_bind_eff_work(
            al_cons(al_list(al_nth(int64_t{1}, pt), al_nth(int64_t{1}, at), invp), rem),
            fneff,
            subst,
            emap,
            imap
          );
        } else if (al_equal(at, "nil")) {
          return xa_gtyp_bind_eff_work(rem, fneff, subst, emap, imap);
        } else {
          return xa_gtyp_bind_eff_work(
            al_cons(al_list(al_nth(int64_t{1}, pt), at, invp), rem),
            fneff,
            subst,
            emap,
            imap
          );
        }
      } else if ((al_equal(tg, "g") || al_equal(tg, "m")) &&
        al_is_pair(at) &&
        (al_equal(al_head(at), "g") || al_equal(al_head(at), "m")) &&
        al_equal(al_nth(int64_t{1}, pt), al_nth(int64_t{1}, at))) {
        return xa_gtyp_bind_eff_work(
          xa_gtyp_push_eff_g_pairs(
            al_nth(int64_t{1}, pt),
            xa_gtyp_inv_mode(al_nth(int64_t{1}, pt)),
            al_nth(int64_t{2}, pt),
            al_nth(int64_t{2}, at),
            invp,
            int64_t{0},
            subst,
            rem
          ),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "g") &&
        al_equal(al_nth(int64_t{1}, pt), "pair") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, pt)), int64_t{2}) &&
        al_is_pair(at) &&
        (al_equal(al_head(at), "g") || al_equal(al_head(at), "h")) &&
        al_equal(al_nth(int64_t{1}, at), "list") &&
        al_is_pair(al_nth(int64_t{2}, at))) {
        return xa_gtyp_bind_eff_work(
          al_cons(al_list(
            al_nth(int64_t{0}, al_nth(int64_t{2}, pt)),
            al_head(al_nth(int64_t{2}, at)),
            invp
          ), al_cons(al_list(al_nth(int64_t{1}, al_nth(int64_t{2}, pt)), at, invp), rem)),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "g") &&
        al_equal(al_nth(int64_t{1}, pt), "list") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, pt)), int64_t{1}) &&
        al_is_pair(at) &&
        al_equal(al_head(at), "g") &&
        al_equal(al_nth(int64_t{1}, at), "pair") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, at)), int64_t{2})) {
        return xa_gtyp_bind_eff_work(
          al_cons(al_list(
            al_head(al_nth(int64_t{2}, pt)),
            al_nth(int64_t{0}, al_nth(int64_t{2}, at)),
            invp
          ), al_cons(al_list(pt, al_nth(int64_t{1}, al_nth(int64_t{2}, at)), invp), rem)),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "g") &&
        al_equal(al_nth(int64_t{1}, pt), "tuple") &&
        al_is_pair(al_nth(int64_t{2}, pt)) &&
        al_is_pair(xa_gtyp_eff_vec_elems(at))) {
        const auto es = xa_gtyp_eff_vec_elems(at);
        return xa_gtyp_bind_eff_work(
          al_if(al_equal(xa_list_len(es), xa_list_len(al_nth(int64_t{2}, pt))), [&]() { return xa_gtyp_push_eff_pairs(al_nth(int64_t{2}, pt), es, invp, rem); }, [&]() { return xa_gtyp_push_eff_all_to_one(al_nth(int64_t{2}, pt), al_head(es), invp, rem); }),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "g") &&
        al_truthy(xa_gtyp_eff_seq_tag_p(al_nth(int64_t{1}, pt))) &&
        al_equal(xa_list_len(al_nth(int64_t{2}, pt)), int64_t{1}) &&
        al_is_pair(xa_gtyp_eff_vec_elems(at))) {
        return xa_gtyp_bind_eff_work(
          xa_gtyp_push_eff_one_to_all(
            al_head(al_nth(int64_t{2}, pt)),
            xa_gtyp_eff_vec_elems(at),
            invp,
            rem
          ),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "or")) {
        const auto ats = al_if((al_is_pair(at) && al_equal(al_head(at), "or")), [&]() { return al_nth(int64_t{1}, at); }, [&]() { return al_list(at); });
        const auto sel = xa_gtyp_push_eff_or_ors(al_nth(int64_t{1}, pt), ats, invp, nullptr);
        return xa_gtyp_bind_eff_work(
          xa_rev_prepend(
            al_if(al_is_null(sel), [&]() { return xa_gtyp_push_eff_all_to_one(al_nth(int64_t{1}, pt), at, invp, nullptr); }, [&]() { return sel; }),
            rem
          ),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "values") && al_is_pair(at) && al_equal(al_head(at), "values")) {
        return xa_gtyp_bind_eff_work(
          xa_gtyp_push_eff_pairs(al_nth(int64_t{1}, pt), al_nth(int64_t{1}, at), invp, rem),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "vn")) {
        const auto es = xa_gtyp_eff_vec_elems(at);
        return xa_gtyp_bind_eff_work(
          al_if(al_is_null(es), [&]() { return rem; }, [&]() { return xa_gtyp_push_eff_one_to_all(al_nth(int64_t{2}, pt), es, invp, rem); }),
          fneff,
          subst,
          emap,
          imap
        );
      } else if (al_equal(tg, "eff") && al_eq(invp, al_sym("cov"))) {
        const auto defp = (al_is_pair(at) &&
          al_equal(al_head(at), "eff") &&
          al_is_null(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, at))));
        const auto inp = xa_gtyp_evars_any_in_p(al_nth(int64_t{2}, pt), fneff);
        return xa_gtyp_bind_eff_work(
          rem,
          fneff,
          subst,
          al_if((al_truthy(defp) && al_truthy(inp)), [&]() { return xa_gtyp_bind_eff_evars(al_nth(int64_t{2}, pt), at, fneff, emap); }, [&]() { return emap; }),
          [&]() -> AlVal {
            if (al_is_null(at) || al_is_null(inp)) {
              return imap;
            } else if (al_truthy(defp)) {
              return imap;
            } else {
              return xa_gtyp_bind_eff_inv_unk(al_nth(int64_t{2}, pt), fneff, imap);
            }
          }()
        );
      } else if (al_equal(tg, "eff")) {
        return xa_gtyp_bind_eff_work(
          rem,
          fneff,
          subst,
          emap,
          [&]() -> AlVal {
            if (al_is_null(at) || al_is_null(xa_gtyp_evars_any_in_p(al_nth(int64_t{2}, pt), fneff))) {
              return imap;
            } else if (al_is_pair(at) &&
              al_equal(al_head(at), "eff") &&
              al_is_null(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, at)))) {
              return xa_gtyp_bind_eff_evars_k(al_nth(int64_t{2}, pt), at, fneff, imap, true);
            } else {
              return xa_gtyp_bind_eff_inv_unk(al_nth(int64_t{2}, pt), fneff, imap);
            }
          }()
        );
      } else {
        const auto res = xa_gtyp_bind_eff_unknown_pair(al_list(pt), invp, fneff, subst, emap, imap);
        return xa_gtyp_bind_eff_work(rem, fneff, subst, al_head(res), al_tail(res));
      }
    }
  }
}

/// Instantiates rigid effect parameters `fneff` inside instantiated callee parameter types `iptypes` at a call site.
[[nodiscard]] AlVal xa_gtyp_inst_eff_ptypes(auto pts, auto fneff, auto acc) {
  return xa_gtyp_rw_eff_list(pts, fneff, nullptr, al_sym("inst"), acc);
}

/// Unwraps an optional `("p" min_gid inner)` poly-scheme wrapper when inspecting local function types.
[[nodiscard]] AlVal xa_gtyp_unwrap_poly(auto vt) {
  if (al_is_pair(vt) && al_equal(al_head(vt), "p")) {
    return al_nth(int64_t{2}, vt);
  } else {
    return vt;
  }
}

/// Analyzes a callable argument executed by a higher-order form (`xa-try`, `spawn`, `pmap*`, `pfold`, `__xa_future`,
/// `__xa_par_run`, `funcall`/`apply`, or an effect-polymorphic callee) inside a lambda body, returning
/// `(list nstk nmask nevs)` or `nil` when the callee is dynamic/unknown (an `extern-c` name is never a builtin).
[[nodiscard]] AlVal xa_gtyp_lam_eff_ho_arg(auto targ, auto shad, auto env, auto state, auto subst, auto rem, auto mask, auto evs) {
  if (al_truthy(xa_fncap_is_inline_lam_p(targ))) {
    const auto lh = xa_parse_lambda_hdr(al_tail(targ));
    const auto nshad = xa_sym_set_add_list(al_nth(int64_t{1}, lh), shad);
    return al_list(xa_push_exprs_with(nshad, rem, al_nth(int64_t{4}, lh)), mask, evs);
  } else if (al_is_sym(targ)) {
    const auto tn = al_str(targ);
    if (al_truthy(xa_sb_has_p(tn, shad))) {
      return nullptr;
    } else if (!(al_is_null(xa_avl_get(tn, al_head(env))))) {
      const auto vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(al_tail(xa_avl_get(tn, al_head(env)))), subst);
      if (al_is_pair(vt) && al_equal(al_head(vt), "fn") && (!al_is_null(xa_gtyp_fn_eff(vt)))) {
        const auto ve = xa_gtyp_fn_eff(vt);
        if (al_truthy(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, ve)))) {
          return nullptr;
        } else {
          return al_list(
            rem,
            (mask | al_nth(int64_t{1}, ve)),
            xa_fncap_union_caps(al_nth(int64_t{2}, ve), evs)
          );
        }
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_sb_has_p(tn, al_at_c<1>(state)))) {
      if ((!(al_is_null(xa_sb_get_val(al_cat(" ?fneffdecl:", tn), al_at_c<3>(state))))) ||
        (!(al_is_null(xa_fncap_callee_eff_params(tn, al_at_c<3>(state)))))) {
        return nullptr;
      } else {
        const auto fe = xa_gtyp_fn_cap_eff(tn, al_at_c<3>(state));
        if (al_is_null(fe)) {
          return nullptr;
        } else {
          return al_list(rem, (mask | al_nth(int64_t{1}, fe)), evs);
        }
      }
    } else if (al_is_null(xa_extern_c_p(tn, al_at_c<3>(state))) &&
      (!al_is_null(xa_builtin_info(xa_bi_name(tn))))) {
      const auto bn = xa_bi_name(tn);
      const auto thk = xa_fncap_ho_kind(bn);
      if (!al_is_null(thk)) {
        return nullptr;
      } else {
        const auto rc = xa_op_required_cap(bn);
        return al_list(
          rem,
          al_if(al_is_null(rc), [&]() { return mask; }, [&]() { return (mask | xa_cap_one_mask(rc)); }),
          evs
        );
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Explicit-stack predicate testing whether a raw type mentions an effect var in `efdecl`, either on a nested
/// `(fn ... eff)` annotation or as the effect ARGUMENT of an effect-parameterized nominal type (`(Router !e)`);
/// missing the second form made every lambda that captures such a value look dynamic-effect.
[[nodiscard]] AlVal xa_gtyp_rawt_has_evar_p(auto stk, auto efdecl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(t0) && al_truthy(xa_proper_list_p(t0)) && al_is_sym(al_head(t0))) {
      const auto hs = al_string_downcase(al_str(al_head(t0)));
      const auto as = al_tail(t0);
      if (al_equal(hs, "fn") &&
        al_equal(xa_list_len(as), int64_t{3}) &&
        al_truthy(xa_proper_list_p(al_nth(int64_t{0}, as)))) {
        const auto pe = xa_parse_fn_type_eff(al_nth(int64_t{2}, as), nullptr, nullptr);
        if ((!al_is_null(pe)) && al_truthy(xa_fncap_any_in_list_p(al_nth(int64_t{2}, pe), efdecl))) {
          return true;
        } else {
          return xa_gtyp_rawt_has_evar_p(
            al_cons(al_nth(int64_t{1}, as), xa_rev_prepend(al_nth(int64_t{0}, as), rem)),
            efdecl
          );
        }
      } else if (al_equal(hs, "fn") &&
        al_equal(xa_list_len(as), int64_t{2}) &&
        al_truthy(xa_proper_list_p(al_nth(int64_t{0}, as)))) {
        return xa_gtyp_rawt_has_evar_p(
          al_cons(al_nth(int64_t{1}, as), xa_rev_prepend(al_nth(int64_t{0}, as), rem)),
          efdecl
        );
      } else if (al_truthy(xa_eff_list_targ_p(t0))) {
        return xa_gtyp_rawt_has_evar_p(xa_rev_prepend(t0, rem), efdecl);
      } else {
        return xa_gtyp_rawt_has_evar_p(xa_rev_prepend(as, rem), efdecl);
      }
    } else {
      const auto ev = xa_eff_token_name(t0);
      if (al_is_str(ev) && al_truthy(xa_str_in_list_p(ev, efdecl))) {
        return true;
      } else {
        return xa_gtyp_rawt_has_evar_p(rem, efdecl);
      }
    }
  }
}

/// Verifies that every declared effect variable in `efdecl` occurs somewhere inside callee raw parameter types `rawps`.
[[nodiscard]] AlVal xa_gtyp_rawps_cover_efdecl_p(auto efdecl, auto rawps) {
  if (al_is_null(efdecl)) {
    return true;
  } else if (al_truthy(xa_gtyp_rawt_has_evar_p(rawps, al_list(al_head(efdecl))))) {
    return xa_gtyp_rawps_cover_efdecl_p(al_tail(efdecl), rawps);
  } else {
    return nullptr;
  }
}

/// Pushes `(rawp . elem)` pairs for every element of `xs` onto a poly-arg matching worklist `stk`.
[[nodiscard]] AlVal xa_gtyp_lam_eff_push_one_to_all(auto rawp, auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_gtyp_lam_eff_push_one_to_all(
      rawp,
      al_tail(xs),
      al_cons(al_cons(rawp, al_head(xs)), stk)
    );
  }
}

/// Pushes all non-tail expressions of a non-empty `progn` onto `rem`, returning `(last-expr . new-rem)`.
[[nodiscard]] AlVal xa_gtyp_lam_eff_push_progn(auto xs, auto shad, auto rem) {
  if (al_is_null(al_tail(xs))) {
    return al_cons(al_head(xs), rem);
  } else {
    return xa_gtyp_lam_eff_push_progn(al_tail(xs), shad, al_cons(al_cons(al_head(xs), shad), rem));
  }
}

/// Explicit-stack folder extracting `(mask . evs)` contributed to `efdecl` from `(raw-param-type . var-type)` pairs for
/// local variables passed to top-level or nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-polymorphic params.
[[nodiscard]] AlVal xa_gtyp_lam_eff_ty_fold(auto stk, auto efdecl, auto subst, auto mask, auto evs) {
  if (al_is_null(stk)) {
    return al_cons(mask, evs);
  } else {
    const auto pr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto rawp = al_head(pr);
    const auto vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(al_tail(pr)), subst);
    if (!(al_truthy(xa_gtyp_rawt_has_evar_p(al_list(rawp), efdecl)))) {
      return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs);
    } else if (al_is_pair(vt) && al_equal(al_head(vt), "u")) {
      return xa_gtyp_lam_eff_ty_fold(
        al_cons(al_cons(rawp, al_nth(int64_t{1}, vt)), al_cons(al_cons(rawp, al_nth(int64_t{2}, vt)), rem)),
        efdecl,
        subst,
        mask,
        evs
      );
    } else if ((!al_is_null(xa_eff_token_name(rawp))) || al_truthy(xa_eff_list_targ_p(rawp))) {
      if (al_is_pair(vt) &&
        al_equal(al_head(vt), "eff") &&
        al_is_null(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, vt)))) {
        return xa_gtyp_lam_eff_ty_fold(
          rem,
          efdecl,
          subst,
          (mask | al_nth(int64_t{1}, vt)),
          xa_fncap_union_caps(al_nth(int64_t{2}, vt), evs)
        );
      } else {
        return nullptr;
      }
    } else if (!(al_is_pair(rawp) && al_truthy(xa_proper_list_p(rawp)) && al_is_sym(al_head(rawp)))) {
      return nullptr;
    } else {
      const auto hs0 = al_string_downcase(al_str(al_head(rawp)));
      const auto hs = al_if(((al_len(hs0) > int64_t{1}) && al_equal(al_at_c<0>(hs0), int64_t{33})), [&]() { return al_sub(hs0, int64_t{1}, al_len(hs0)); }, [&]() { return hs0; });
      const auto as = al_tail(rawp);
      if (al_equal(hs, "fn") &&
        al_equal(xa_list_len(as), int64_t{3}) &&
        al_truthy(xa_proper_list_p(al_nth(int64_t{0}, as)))) {
        if (!(al_is_pair(vt) && al_equal(al_head(vt), "fn"))) {
          return nullptr;
        } else {
          const auto pe = xa_parse_fn_type_eff(al_nth(int64_t{2}, as), nullptr, nullptr);
          const auto has_out = al_and(
            (!al_is_null(pe)),
            [&]() -> AlVal {
              return xa_fncap_any_in_list_p(al_nth(int64_t{2}, pe), efdecl);
            }
          );
          const auto has_in = xa_gtyp_rawt_has_evar_p(al_cons(al_nth(int64_t{1}, as), al_nth(int64_t{0}, as)), efdecl);
          const auto ve = xa_gtyp_fn_eff(vt);
          if (al_truthy(has_out) &&
            (al_is_null(ve) || al_truthy(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, ve))))) {
            return nullptr;
          } else {
            const auto m1 = al_if(al_truthy(has_out), [&]() { return (mask | al_nth(int64_t{1}, ve)); }, [&]() { return mask; });
            const auto e1 = al_if(al_truthy(has_out), [&]() { return xa_fncap_union_caps(al_nth(int64_t{2}, ve), evs); }, [&]() { return evs; });
            if (al_truthy(has_in)) {
              if (!(al_equal(xa_list_len(al_nth(int64_t{0}, as)), xa_list_len(al_nth(int64_t{1}, vt))))) {
                return nullptr;
              } else {
                return xa_gtyp_lam_eff_ty_fold(
                  al_cons(al_cons(al_nth(int64_t{1}, as), al_nth(int64_t{2}, vt)), xa_gtyp_push_type_pairs(al_nth(int64_t{0}, as), al_nth(int64_t{1}, vt), rem)),
                  efdecl,
                  subst,
                  m1,
                  e1
                );
              }
            } else {
              return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, m1, e1);
            }
          }
        }
      } else if (al_equal(hs, "fn") &&
        al_equal(xa_list_len(as), int64_t{2}) &&
        al_truthy(xa_proper_list_p(al_nth(int64_t{0}, as)))) {
        if (al_is_pair(vt) &&
          al_equal(al_head(vt), "fn") &&
          al_equal(xa_list_len(al_nth(int64_t{0}, as)), xa_list_len(al_nth(int64_t{1}, vt)))) {
          return xa_gtyp_lam_eff_ty_fold(
            al_cons(al_cons(al_nth(int64_t{1}, as), al_nth(int64_t{2}, vt)), xa_gtyp_push_type_pairs(al_nth(int64_t{0}, as), al_nth(int64_t{1}, vt), rem)),
            efdecl,
            subst,
            mask,
            evs
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(hs, "?") && al_equal(xa_list_len(as), int64_t{1})) {
        if (al_equal(vt, "nil")) {
          return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs);
        } else if (al_is_pair(vt) && al_equal(al_head(vt), "?")) {
          return xa_gtyp_lam_eff_ty_fold(
            al_cons(al_cons(al_head(as), al_nth(int64_t{1}, vt)), rem),
            efdecl,
            subst,
            mask,
            evs
          );
        } else {
          return xa_gtyp_lam_eff_ty_fold(
            al_cons(al_cons(al_head(as), vt), rem),
            efdecl,
            subst,
            mask,
            evs
          );
        }
      } else if (al_equal(hs, "list") && al_equal(xa_list_len(as), int64_t{1}) && al_equal(vt, "nil")) {
        return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs);
      } else if (al_equal(hs, "list") &&
        al_equal(xa_list_len(as), int64_t{1}) &&
        al_is_pair(vt) &&
        al_equal(al_head(vt), "g") &&
        al_equal(al_nth(int64_t{1}, vt), "pair") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, vt)), int64_t{2})) {
        return xa_gtyp_lam_eff_ty_fold(
          al_cons(al_cons(al_head(as), al_nth(int64_t{0}, al_nth(int64_t{2}, vt))), al_cons(al_cons(rawp, al_nth(int64_t{1}, al_nth(int64_t{2}, vt))), rem)),
          efdecl,
          subst,
          mask,
          evs
        );
      } else if (al_equal(hs, "vec") &&
        al_equal(xa_list_len(as), int64_t{1}) &&
        al_is_pair(vt) &&
        al_equal(al_head(vt), "g") &&
        al_equal(al_nth(int64_t{1}, vt), "tuple")) {
        return xa_gtyp_lam_eff_ty_fold(
          xa_gtyp_lam_eff_push_one_to_all(al_head(as), al_nth(int64_t{2}, vt), rem),
          efdecl,
          subst,
          mask,
          evs
        );
      } else if (al_equal(hs, "tuple") &&
        al_is_pair(vt) &&
        al_equal(al_head(vt), "g") &&
        al_equal(al_nth(int64_t{1}, vt), "vec") &&
        al_is_pair(xa_nth_safe(int64_t{3}, vt)) &&
        al_equal(xa_list_len(al_nth(int64_t{3}, vt)), xa_list_len(as))) {
        return xa_gtyp_lam_eff_ty_fold(
          xa_gtyp_push_type_pairs(as, al_nth(int64_t{3}, vt), rem),
          efdecl,
          subst,
          mask,
          evs
        );
      } else if (al_is_pair(vt) && al_equal(al_head(vt), "h") && al_is_pair(xa_nth_safe(int64_t{2}, vt))) {
        if (al_equal(hs, al_nth(int64_t{1}, vt)) && al_equal(xa_list_len(as), int64_t{1})) {
          return xa_gtyp_lam_eff_ty_fold(
            xa_gtyp_lam_eff_push_one_to_all(al_head(as), al_nth(int64_t{2}, vt), rem),
            efdecl,
            subst,
            mask,
            evs
          );
        } else if (al_equal(hs, "tuple") &&
          al_equal(al_nth(int64_t{1}, vt), "vec") &&
          al_equal(xa_list_len(as), xa_list_len(al_nth(int64_t{2}, vt)))) {
          return xa_gtyp_lam_eff_ty_fold(
            xa_gtyp_push_type_pairs(as, al_nth(int64_t{2}, vt), rem),
            efdecl,
            subst,
            mask,
            evs
          );
        } else {
          return nullptr;
        }
      } else if (al_is_pair(vt) &&
        (al_equal(al_head(vt), "g") || al_equal(al_head(vt), "m")) &&
        al_equal(al_nth(int64_t{1}, vt), hs) &&
        al_equal(xa_list_len(al_nth(int64_t{2}, vt)), xa_list_len(as))) {
        return xa_gtyp_lam_eff_ty_fold(
          xa_gtyp_push_type_pairs(as, al_nth(int64_t{2}, vt), rem),
          efdecl,
          subst,
          mask,
          evs
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Explicit-stack worker matching call arguments against effect-polymorphic raw parameter types (including nested
/// `(? (fn ... !e))`, `(list (fn ... !e))`, `(vec ...)`, `(pair ...)`, `(tuple ...)`, and typed local vars).
[[nodiscard]] AlVal xa_gtyp_lam_eff_poly_work(auto stk, auto efdecl, auto shad, auto env, auto state, auto subst, auto rem, auto mask, auto evs) {
  if (al_is_null(stk)) {
    return al_list(rem, mask, evs);
  } else {
    const auto pr = al_head(stk);
    const auto srem = al_tail(stk);
    const auto rawp = al_head(pr);
    const auto arg = al_tail(pr);
    if (!(al_truthy(xa_gtyp_rawt_has_evar_p(al_list(rawp), efdecl)))) {
      return xa_gtyp_lam_eff_poly_work(
        srem,
        efdecl,
        shad,
        env,
        state,
        subst,
        al_cons(al_cons(arg, shad), rem),
        mask,
        evs
      );
    } else if (al_is_pair(arg) &&
      al_truthy(xa_proper_list_p(arg)) &&
      al_is_sym(al_head(arg)) &&
      al_equal(al_str(al_head(arg)), "if") &&
      al_equal(xa_list_len(al_tail(arg)), int64_t{3})) {
      return xa_gtyp_lam_eff_poly_work(
        al_cons(al_cons(rawp, al_nth(int64_t{2}, arg)), al_cons(al_cons(rawp, al_nth(int64_t{3}, arg)), srem)),
        efdecl,
        shad,
        env,
        state,
        subst,
        al_cons(al_cons(al_nth(int64_t{1}, arg), shad), rem),
        mask,
        evs
      );
    } else if (al_is_pair(arg) &&
      al_truthy(xa_proper_list_p(arg)) &&
      al_is_sym(al_head(arg)) &&
      al_equal(al_str(al_head(arg)), "progn") &&
      al_is_pair(al_tail(arg))) {
      const auto pgr = xa_gtyp_lam_eff_push_progn(al_tail(arg), shad, rem);
      return xa_gtyp_lam_eff_poly_work(
        al_cons(al_cons(rawp, al_head(pgr)), srem),
        efdecl,
        shad,
        env,
        state,
        subst,
        al_tail(pgr),
        mask,
        evs
      );
    } else if (!(al_is_pair(rawp) && al_truthy(xa_proper_list_p(rawp)) && al_is_sym(al_head(rawp)))) {
      return nullptr;
    } else {
      const auto hs0 = al_string_downcase(al_str(al_head(rawp)));
      const auto hs = al_if(((al_len(hs0) > int64_t{1}) && al_equal(al_at_c<0>(hs0), int64_t{33})), [&]() { return al_sub(hs0, int64_t{1}, al_len(hs0)); }, [&]() { return hs0; });
      const auto as = al_tail(rawp);
      const auto lhit = al_if((al_is_sym(arg) && (!al_is_null(arg)) && al_is_null(xa_sb_has_p(al_str(arg), shad))), [&]() { return xa_avl_get(al_str(arg), al_head(env)); }, [&]() { return nullptr; });
      if (al_equal(hs, "fn") &&
        al_equal(xa_list_len(as), int64_t{3}) &&
        al_truthy(xa_proper_list_p(al_nth(int64_t{0}, as)))) {
        if (al_truthy(xa_gtyp_rawt_has_evar_p(al_cons(al_nth(int64_t{1}, as), al_nth(int64_t{0}, as)), efdecl))) {
          if (al_is_null(lhit)) {
            return nullptr;
          } else {
            const auto tr = xa_gtyp_lam_eff_ty_fold(al_list(al_cons(rawp, al_tail(lhit))), efdecl, subst, mask, evs);
            if (al_is_null(tr)) {
              return nullptr;
            } else {
              return xa_gtyp_lam_eff_poly_work(
                srem,
                efdecl,
                shad,
                env,
                state,
                subst,
                rem,
                al_head(tr),
                al_tail(tr)
              );
            }
          }
        } else {
          const auto r = xa_gtyp_lam_eff_ho_arg(arg, shad, env, state, subst, rem, mask, evs);
          if (al_is_null(r)) {
            return nullptr;
          } else {
            return xa_gtyp_lam_eff_poly_work(
              srem,
              efdecl,
              shad,
              env,
              state,
              subst,
              al_nth(int64_t{0}, r),
              al_nth(int64_t{1}, r),
              al_nth(int64_t{2}, r)
            );
          }
        }
      } else if (al_equal(hs, "?") && al_equal(xa_list_len(as), int64_t{1})) {
        if (al_is_null(arg) || al_equal(arg, sexp(al_sym("quote"), nullptr))) {
          return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, mask, evs);
        } else if (!al_is_null(lhit)) {
          const auto tr = xa_gtyp_lam_eff_ty_fold(al_list(al_cons(rawp, al_tail(lhit))), efdecl, subst, mask, evs);
          if (al_is_null(tr)) {
            return nullptr;
          } else {
            return xa_gtyp_lam_eff_poly_work(
              srem,
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              al_head(tr),
              al_tail(tr)
            );
          }
        } else {
          return xa_gtyp_lam_eff_poly_work(
            al_cons(al_cons(al_head(as), arg), srem),
            efdecl,
            shad,
            env,
            state,
            subst,
            rem,
            mask,
            evs
          );
        }
      } else if (al_equal(hs, "list") && al_equal(xa_list_len(as), int64_t{1})) {
        if (al_is_null(arg) || al_equal(arg, sexp(al_sym("quote"), nullptr))) {
          return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, mask, evs);
        } else if (!al_is_null(lhit)) {
          const auto tr = xa_gtyp_lam_eff_ty_fold(al_list(al_cons(rawp, al_tail(lhit))), efdecl, subst, mask, evs);
          if (al_is_null(tr)) {
            return nullptr;
          } else {
            return xa_gtyp_lam_eff_poly_work(
              srem,
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              al_head(tr),
              al_tail(tr)
            );
          }
        } else if (al_is_pair(arg) && al_truthy(xa_proper_list_p(arg)) && al_is_sym(al_head(arg))) {
          const auto ahn = al_str(al_head(arg));
          const auto abn = xa_bi_name(ahn);
          if (al_truthy(xa_sb_has_p(ahn, shad)) ||
            al_truthy(xa_sb_has_p(ahn, al_at_c<1>(state))) ||
            (!(al_is_null(xa_avl_get(ahn, al_head(env))))) ||
            al_truthy(xa_extern_c_p(ahn, al_at_c<3>(state)))) {
            return nullptr;
          } else if (al_equal(abn, "list")) {
            return xa_gtyp_lam_eff_poly_work(
              xa_gtyp_lam_eff_push_one_to_all(al_head(as), al_tail(arg), srem),
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              mask,
              evs
            );
          } else if (al_equal(abn, "cons") && al_equal(xa_list_len(al_tail(arg)), int64_t{2})) {
            return xa_gtyp_lam_eff_poly_work(
              al_cons(al_cons(al_head(as), al_nth(int64_t{1}, arg)), al_cons(al_cons(rawp, al_nth(int64_t{2}, arg)), srem)),
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              mask,
              evs
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else if (al_equal(hs, "vec") && al_equal(xa_list_len(as), int64_t{1})) {
        if (!al_is_null(lhit)) {
          const auto tr = xa_gtyp_lam_eff_ty_fold(al_list(al_cons(rawp, al_tail(lhit))), efdecl, subst, mask, evs);
          if (al_is_null(tr)) {
            return nullptr;
          } else {
            return xa_gtyp_lam_eff_poly_work(
              srem,
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              al_head(tr),
              al_tail(tr)
            );
          }
        } else if (al_is_pair(arg) && al_truthy(xa_proper_list_p(arg)) && al_is_sym(al_head(arg))) {
          const auto ahn = al_str(al_head(arg));
          const auto abn = xa_bi_name(ahn);
          if (al_is_null(xa_sb_has_p(ahn, shad)) &&
            al_is_null(xa_sb_has_p(ahn, al_at_c<1>(state))) &&
            al_is_null(xa_avl_get(ahn, al_head(env))) &&
            al_is_null(xa_extern_c_p(ahn, al_at_c<3>(state))) &&
            al_equal(abn, "vec")) {
            return xa_gtyp_lam_eff_poly_work(
              xa_gtyp_lam_eff_push_one_to_all(al_head(as), al_tail(arg), srem),
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              mask,
              evs
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else if (al_equal(hs, "pair") && al_equal(xa_list_len(as), int64_t{2})) {
        if (!al_is_null(lhit)) {
          const auto tr = xa_gtyp_lam_eff_ty_fold(al_list(al_cons(rawp, al_tail(lhit))), efdecl, subst, mask, evs);
          if (al_is_null(tr)) {
            return nullptr;
          } else {
            return xa_gtyp_lam_eff_poly_work(
              srem,
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              al_head(tr),
              al_tail(tr)
            );
          }
        } else if (al_is_pair(arg) &&
          al_truthy(xa_proper_list_p(arg)) &&
          al_is_sym(al_head(arg)) &&
          al_equal(xa_list_len(al_tail(arg)), int64_t{2})) {
          const auto ahn = al_str(al_head(arg));
          const auto abn = xa_bi_name(ahn);
          if (al_is_null(xa_sb_has_p(ahn, shad)) &&
            al_is_null(xa_sb_has_p(ahn, al_at_c<1>(state))) &&
            al_is_null(xa_avl_get(ahn, al_head(env))) &&
            al_is_null(xa_extern_c_p(ahn, al_at_c<3>(state))) &&
            al_equal(abn, "cons")) {
            return xa_gtyp_lam_eff_poly_work(
              al_cons(al_cons(al_nth(int64_t{0}, as), al_nth(int64_t{1}, arg)), al_cons(al_cons(al_nth(int64_t{1}, as), al_nth(int64_t{2}, arg)), srem)),
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              mask,
              evs
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else if (al_equal(hs, "tuple")) {
        if (!al_is_null(lhit)) {
          const auto tr = xa_gtyp_lam_eff_ty_fold(al_list(al_cons(rawp, al_tail(lhit))), efdecl, subst, mask, evs);
          if (al_is_null(tr)) {
            return nullptr;
          } else {
            return xa_gtyp_lam_eff_poly_work(
              srem,
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              al_head(tr),
              al_tail(tr)
            );
          }
        } else if (al_is_pair(arg) &&
          al_truthy(xa_proper_list_p(arg)) &&
          al_is_sym(al_head(arg)) &&
          al_equal(xa_list_len(al_tail(arg)), xa_list_len(as))) {
          const auto ahn = al_str(al_head(arg));
          const auto abn = xa_bi_name(ahn);
          if (al_is_null(xa_sb_has_p(ahn, shad)) &&
            al_is_null(xa_sb_has_p(ahn, al_at_c<1>(state))) &&
            al_is_null(xa_avl_get(ahn, al_head(env))) &&
            al_is_null(xa_extern_c_p(ahn, al_at_c<3>(state))) &&
            al_equal(abn, "vec")) {
            return xa_gtyp_lam_eff_poly_work(
              xa_gtyp_push_type_pairs(as, al_tail(arg), srem),
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              mask,
              evs
            );
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else {
        if (al_is_null(lhit)) {
          return nullptr;
        } else {
          const auto tr = xa_gtyp_lam_eff_ty_fold(al_list(al_cons(rawp, al_tail(lhit))), efdecl, subst, mask, evs);
          if (al_is_null(tr)) {
            return nullptr;
          } else {
            return xa_gtyp_lam_eff_poly_work(
              srem,
              efdecl,
              shad,
              env,
              state,
              subst,
              rem,
              al_head(tr),
              al_tail(tr)
            );
          }
        }
      }
    }
  }
}

/// Analyzes positional call arguments to an effect-polymorphic callee inside `xa-gtyp-lam-eff-loop`, folding top-level
/// and nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-variable args into `(mask, evs)` or returning `nil`.
[[nodiscard]] AlVal xa_gtyp_lam_eff_poly_args(auto args, auto rawps, auto efdecl, auto shad, auto env, auto state, auto subst, auto rem, auto mask, auto evs) {
  return xa_gtyp_lam_eff_poly_work(
    xa_gtyp_push_type_pairs(rawps, args, nullptr),
    efdecl,
    shad,
    env,
    state,
    subst,
    rem,
    mask,
    evs
  );
}

/// Scans every thunk inside `(__xa_par_vec ...)` for `xa-gtyp-lam-eff-loop`, returning `nil` if any thunk is dynamic.
[[nodiscard]] AlVal xa_gtyp_lam_eff_par_vec(auto elems, auto shad, auto env, auto state, auto subst, auto rem, auto mask, auto evs) {
  if (al_is_null(elems)) {
    return al_list(rem, mask, evs);
  } else {
    const auto r = xa_gtyp_lam_eff_ho_arg(al_head(elems), shad, env, state, subst, rem, mask, evs);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_gtyp_lam_eff_par_vec(
        al_tail(elems),
        shad,
        env,
        state,
        subst,
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Explicit-stack fast scanner computing `("eff" mask evars)` of a lambda body under `env` and `state` (`nil` if dynamic/unknown).
[[nodiscard]] AlVal xa_gtyp_lam_eff_loop(auto stk, auto env, auto state, auto subst, auto mask, auto evs) {
  if (al_is_null(stk)) {
    return al_list("eff", mask, evs);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(it);
    const auto shad = al_tail(it);
    if (al_is_null(al_is_pair(expr))) {
      return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return nullptr;
      } else {
        const auto hn = al_str(hd);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs);
        } else if (al_equal(hn, "let")) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs);
          } else {
            const auto bnds = al_head(args);
            const auto s1 = xa_fncap_push_let_rhss(bnds, shad, rem);
            const auto nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, nullptr), shad);
            return xa_gtyp_lam_eff_loop(
              xa_push_exprs_with(nshad, s1, al_tail(args)),
              env,
              state,
              subst,
              mask,
              evs
            );
          }
        } else if (al_equal(hn, "let*")) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs);
          } else {
            const auto lr = xa_fncap_push_letstar(al_head(args), shad, rem);
            return xa_gtyp_lam_eff_loop(
              xa_push_exprs_with(al_head(lr), al_tail(lr), al_tail(args)),
              env,
              state,
              subst,
              mask,
              evs
            );
          }
        } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args))))) {
            return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs);
          } else {
            const auto nshad = xa_sym_set_add_list(xa_pure_param_names(al_head(args), nullptr), shad);
            const auto s1 = al_cons(al_cons(al_nth(int64_t{1}, args), shad), xa_push_exprs_with(nshad, rem, al_tail(al_tail(args))));
            return xa_gtyp_lam_eff_loop(s1, env, state, subst, mask, evs);
          }
        } else if (al_equal(hn, "lambda")) {
          return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs);
        } else if (al_equal(hn, "cond")) {
          return xa_gtyp_lam_eff_loop(xa_fncap_push_cond(args, shad, rem), env, state, subst, mask, evs);
        } else if (al_equal(hn, "case")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs);
          } else {
            return xa_gtyp_lam_eff_loop(
              al_cons(al_cons(al_head(args), shad), xa_fncap_push_case(al_tail(args), shad, rem)),
              env,
              state,
              subst,
              mask,
              evs
            );
          }
        } else if (al_equal(hn, "if") ||
          al_equal(hn, "and") ||
          al_equal(hn, "or") ||
          al_equal(hn, "progn") ||
          al_equal(hn, "values") ||
          al_equal(hn, "with-arena") ||
          al_equal(hn, "catch-return") ||
          al_equal(hn, "return-val") ||
          al_equal(hn, "__xa_while")) {
          return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, mask, evs);
        } else if (al_equal(hn, "__xa_uniq") || al_equal(hn, "__xa_setq")) {
          return xa_gtyp_lam_eff_loop(
            al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, args), shad), rem); }, [&]() { return rem; }),
            env,
            state,
            subst,
            mask,
            evs
          );
        } else if (al_truthy(xa_sb_has_p(hn, shad))) {
          return nullptr;
        } else if (!(al_is_null(xa_avl_get(hn, al_head(env))))) {
          const auto vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(al_tail(xa_avl_get(hn, al_head(env)))), subst);
          if (al_is_pair(vt) && al_equal(al_head(vt), "fn") && (!al_is_null(xa_gtyp_fn_eff(vt)))) {
            const auto ve = xa_gtyp_fn_eff(vt);
            if (al_truthy(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, ve)))) {
              return nullptr;
            } else {
              return xa_gtyp_lam_eff_loop(
                xa_push_exprs_with(shad, rem, args),
                env,
                state,
                subst,
                (mask | al_nth(int64_t{1}, ve)),
                xa_fncap_union_caps(al_nth(int64_t{2}, ve), evs)
              );
            }
          } else {
            return nullptr;
          }
        } else if (al_truthy(xa_sb_has_p(hn, al_at_c<1>(state)))) {
          const auto st0 = al_at_c<3>(state);
          const auto fe = xa_gtyp_fn_cap_eff(hn, st0);
          const auto efdecl = xa_sb_get_val(al_cat(" ?fneffdecl:", hn), st0);
          if (al_is_null(fe)) {
            return nullptr;
          } else if (al_is_null(efdecl)) {
            return xa_gtyp_lam_eff_loop(
              xa_push_exprs_with(shad, rem, args),
              env,
              state,
              subst,
              (mask | al_nth(int64_t{1}, fe)),
              evs
            );
          } else {
            const auto ghit = xa_gtyp_raw_signature(hn, state);
            const auto rawps = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_head(ghit); });
            if (al_is_null(ghit) ||
              (!(xa_list_len(args) == xa_list_len(rawps))) ||
              (!(al_truthy(xa_gtyp_rawps_cover_efdecl_p(efdecl, rawps))))) {
              return nullptr;
            } else {
              const auto pr = xa_gtyp_lam_eff_poly_args(
                args,
                rawps,
                efdecl,
                shad,
                env,
                state,
                subst,
                rem,
                (mask | al_nth(int64_t{1}, fe)),
                evs
              );
              if (al_is_null(pr)) {
                return nullptr;
              } else {
                return xa_gtyp_lam_eff_loop(
                  al_nth(int64_t{0}, pr),
                  env,
                  state,
                  subst,
                  al_nth(int64_t{1}, pr),
                  al_nth(int64_t{2}, pr)
                );
              }
            }
          }
        } else if (al_truthy(xa_extern_c_p(hn, al_at_c<3>(state)))) {
          return xa_gtyp_lam_eff_loop(
            xa_push_exprs_with(shad, rem, args),
            env,
            state,
            subst,
            (mask | xa_cap_one_mask("ffi")),
            evs
          );
        } else {
          const auto bn = xa_bi_name(hn);
          const auto rc = xa_op_call_required_cap(bn, args);
          const auto hk = xa_fncap_ho_kind(bn);
          if (al_equal(hk, int64_t{3})) {
            if (al_is_null(al_is_pair(args))) {
              return nullptr;
            } else {
              const auto sr0 = xa_push_exprs_with(shad, rem, al_tail(args));
              const auto r0 = xa_gtyp_lam_eff_ho_arg(al_head(args), shad, env, state, subst, sr0, mask, evs);
              if (al_is_null(r0)) {
                return nullptr;
              } else {
                return xa_gtyp_lam_eff_loop(
                  al_nth(int64_t{0}, r0),
                  env,
                  state,
                  subst,
                  al_nth(int64_t{1}, r0),
                  al_nth(int64_t{2}, r0)
                );
              }
            }
          } else if (!al_is_null(hk)) {
            const auto hrc = xa_fncap_ho_req(hk);
            const auto m0 = al_if(al_is_null(hrc), [&]() { return mask; }, [&]() { return (mask | xa_cap_one_mask(hrc)); });
            if (al_equal(hk, int64_t{7})) {
              if (al_is_pair(args) &&
                al_is_null(al_tail(args)) &&
                al_is_pair(al_head(args)) &&
                al_is_sym(al_head(al_head(args))) &&
                al_equal(al_str(al_head(al_head(args))), "__xa_par_vec")) {
                const auto pr = xa_gtyp_lam_eff_par_vec(al_tail(al_head(args)), shad, env, state, subst, rem, m0, evs);
                if (al_is_null(pr)) {
                  return nullptr;
                } else {
                  return xa_gtyp_lam_eff_loop(
                    al_nth(int64_t{0}, pr),
                    env,
                    state,
                    subst,
                    al_nth(int64_t{1}, pr),
                    al_nth(int64_t{2}, pr)
                  );
                }
              } else {
                return nullptr;
              }
            } else if (al_equal(hk, int64_t{5})) {
              if (al_is_pair(args) && al_is_pair(al_tail(args))) {
                const auto sr0 = xa_push_exprs_with(shad, rem, al_tail(al_tail(args)));
                const auto r0 = xa_gtyp_lam_eff_ho_arg(al_head(args), shad, env, state, subst, sr0, m0, evs);
                if (al_is_null(r0)) {
                  return nullptr;
                } else {
                  const auto r1 = xa_gtyp_lam_eff_ho_arg(
                    al_nth(int64_t{1}, args),
                    shad,
                    env,
                    state,
                    subst,
                    al_nth(int64_t{0}, r0),
                    al_nth(int64_t{1}, r0),
                    al_nth(int64_t{2}, r0)
                  );
                  if (al_is_null(r1)) {
                    return nullptr;
                  } else {
                    return xa_gtyp_lam_eff_loop(
                      al_nth(int64_t{0}, r1),
                      env,
                      state,
                      subst,
                      al_nth(int64_t{1}, r1),
                      al_nth(int64_t{2}, r1)
                    );
                  }
                }
              } else {
                return nullptr;
              }
            } else {
              if (al_is_null(al_is_pair(args))) {
                return nullptr;
              } else {
                const auto sr0 = xa_push_exprs_with(shad, rem, al_tail(args));
                const auto r0 = xa_gtyp_lam_eff_ho_arg(al_head(args), shad, env, state, subst, sr0, m0, evs);
                if (al_is_null(r0)) {
                  return nullptr;
                } else {
                  return xa_gtyp_lam_eff_loop(
                    al_nth(int64_t{0}, r0),
                    env,
                    state,
                    subst,
                    al_nth(int64_t{1}, r0),
                    al_nth(int64_t{2}, r0)
                  );
                }
              }
            }
          } else if (!al_is_null(rc)) {
            return xa_gtyp_lam_eff_loop(
              xa_push_exprs_with(shad, rem, args),
              env,
              state,
              subst,
              (mask | xa_cap_one_mask(rc)),
              evs
            );
          } else {
            return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, mask, evs);
          }
        }
      }
    }
  }
}

/// Computes the static capability effect `("eff" mask evars)` of a lambda body (or `nil` if it performs dynamic calls).
[[nodiscard]] AlVal xa_gtyp_lam_eff_body(auto body, auto env, auto state, auto subst) {
  return xa_gtyp_lam_eff_loop(
    xa_push_exprs_with(nullptr, nullptr, body),
    env,
    state,
    subst,
    int64_t{0},
    nullptr
  );
}

/// Validates an inline surface type annotation inside a `lambda`/`bind`/`mv-let` against `st0`, function type params, and effect vars.
[[nodiscard]] AlVal xa_gtyp_validate_body_type(auto rawt, auto state) {
  const auto curfn = al_at_c<0>(state);
  const auto st0 = al_at_c<3>(state);
  const auto fntps = xa_sb_get_val(al_cat(" ?gfntp:", curfn), st0);
  const auto tpset = al_if(al_is_null(fntps), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(fntps, nullptr); });
  const auto fneff = xa_sb_get_val(al_cat(" ?gfneff:", curfn), st0);
  const auto effset = al_if(al_is_null(fneff), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(fneff, nullptr); });
  [[maybe_unused]] const auto _v1 = xa_norm_type_validate_loop(al_list(al_cons(rawt, nullptr)), st0, true, tpset, true);
  return xa_validate_fn_type_effs(al_list(rawt), effset);
}

/// `xa-gtyp-validate-body-type` for a `lambda` parameter or `bind`/`mv-let` binder, where `(values ...)` is never valid.
[[nodiscard]] AlVal xa_gtyp_validate_binder_type(auto rawt, auto state) {
  [[maybe_unused]] const auto _vchk = xa_chk_not_values_type(rawt);
  return xa_gtyp_validate_body_type(rawt, state);
}

/// Allocates parameter bindings for a `(lambda rawps ...)`: typed params use their declared types,
/// while untyped params allocate fresh UVs (or raise under `--strict-types` when `check-strict` is set).
[[nodiscard]] AlVal xa_gtyp_alloc_lam_params(auto rawps, auto env, auto gid, auto acc, auto state, auto check_strict) {
  if (al_is_null(rawps)) {
    return al_list(env, al_reverse(acc), gid);
  } else {
    const auto p = al_head(rawps);
    const auto st0 = al_at_c<3>(state);
    const auto strict_p = al_and(
      check_strict,
      [&]() -> AlVal {
        return ((!al_is_null(st0)) && (!(al_is_null(xa_sb_get_val(" ?strict_tc", st0)))));
      }
    );
    if (al_truthy(xa_rest_marker_p(p))) {
      [[maybe_unused]] const auto _rok = xa_chk_rest_tail_type(al_tail(rawps));
      const auto rp = al_if(al_is_pair(al_tail(rawps)), [&]() { return al_head(al_tail(rawps)); }, [&]() { return nullptr; });
      if (al_is_null(rp)) {
        return al_list(env, al_reverse(acc), gid);
      } else if (al_is_pair(rp)) {
        return xa_gtyp_alloc_lam_params(al_tail(rawps), env, gid, acc, state, check_strict);
      } else {
        const auto lt = al_list("g", "list", al_list(nullptr));
        return xa_gtyp_alloc_lam_params(
          al_tail(al_tail(rawps)),
          xa_gtyp_env_put(al_str(rp), lt, env),
          gid,
          al_cons(lt, acc),
          state,
          check_strict
        );
      }
    } else if (al_is_pair(p)) {
      const auto nm = al_str(al_head(p));
      const auto rawt = al_nth(int64_t{1}, p);
      [[maybe_unused]] const auto _v = xa_gtyp_validate_binder_type(rawt, state);
      const auto pt = xa_gtyp_raw_eval(rawt, al_at_c<7>(state), st0, nullptr);
      return xa_gtyp_alloc_lam_params(
        al_tail(rawps),
        xa_gtyp_env_put(nm, pt, env),
        gid,
        al_cons(pt, acc),
        state,
        check_strict
      );
    } else {
      const auto nm = al_str(p);
      if (al_truthy(strict_p)) {
        throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(al_at_c<0>(state), al_cat(": untyped lambda parameter ", nm)))));
      } else {
        const auto uv = al_list("uv", gid);
        return xa_gtyp_alloc_lam_params(
          al_tail(rawps),
          xa_gtyp_env_put(nm, uv, env),
          (gid + int64_t{1}),
          al_cons(uv, acc),
          state,
          check_strict
        );
      }
    }
  }
}

/// Binds `lambda` parameters against expected `(fn (fps...) ...)` parameter types, checking explicit annotations
/// contravariantly (`expected <: declared`) and enforcing `--strict-types` when expected param is `any`.
[[nodiscard]] AlVal xa_gtyp_bind_lam_expected(auto rawps, auto fps, auto env, auto state, auto dyn) {
  if (al_is_null(rawps) || al_is_null(fps)) {
    return al_cons(env, dyn);
  } else {
    const auto p = al_head(rawps);
    const auto fp = al_head(fps);
    const auto st0 = al_at_c<3>(state);
    const auto strict_p = ((!al_is_null(st0)) && (!(al_is_null(xa_sb_get_val(" ?strict_tc", st0)))));
    if (al_truthy(xa_rest_marker_p(p))) {
      return xa_gtyp_bind_lam_expected(al_tail(rawps), fps, env, state, dyn);
    } else if (al_is_pair(p)) {
      const auto nm = al_str(al_head(p));
      const auto rawt = al_nth(int64_t{1}, p);
      [[maybe_unused]] const auto _v = xa_gtyp_validate_binder_type(rawt, state);
      const auto pt = xa_gtyp_raw_eval(rawt, al_at_c<7>(state), st0, nullptr);
      const auto ur = xa_gtyp_unify_one(fp, pt, dyn);
      if (al_truthy(al_head(ur))) {
        return xa_gtyp_bind_lam_expected(
          al_tail(rawps),
          al_tail(fps),
          xa_gtyp_env_put(nm, pt, env),
          state,
          al_tail(ur)
        );
      } else {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": lambda parameter ", al_cat(nm, al_cat(" declared ", al_cat(xa_gtyp_fmt_eval(pt, al_head(dyn), nullptr), al_cat(" incompatible with expected ", xa_gtyp_fmt_eval(fp, al_head(dyn), nullptr))))))))));
      }
    } else {
      const auto nm = al_str(p);
      const auto dfp = xa_gtyp_deref(fp, al_head(dyn));
      if (al_truthy(strict_p) && al_is_null(dfp)) {
        throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(al_at_c<0>(state), al_cat(": untyped lambda parameter ", nm)))));
      } else {
        return xa_gtyp_bind_lam_expected(
          al_tail(rawps),
          al_tail(fps),
          xa_gtyp_env_put(nm, fp, env),
          state,
          dyn
        );
      }
    }
  }
}

/// Binds `mv-let`/`bind` variables slot-by-slot against `ts` (`nil` pads extra untyped slots), validating explicit
/// annotations and unifying each annotated slot against its produced type.
[[nodiscard]] AlVal xa_gtyp_bind_mvlet_slots(auto vars, auto ts, auto env, auto state, auto dyn) {
  if (al_is_null(vars)) {
    return al_cons(env, dyn);
  } else {
    const auto v = al_head(vars);
    const auto nm = al_str(xa_chk_binder_name(v));
    const auto st = al_if(al_is_pair(ts), [&]() { return al_head(ts); }, [&]() { return "nil"; });
    const auto rts = al_if(al_is_pair(ts), [&]() { return al_tail(ts); }, [&]() { return nullptr; });
    const auto st0 = al_at_c<3>(state);
    if (al_is_pair(v)) {
      const auto rawt = al_nth(int64_t{1}, v);
      [[maybe_unused]] const auto _v = xa_gtyp_validate_binder_type(rawt, state);
      const auto declt = xa_gtyp_raw_eval(rawt, al_at_c<7>(state), st0, nullptr);
      if (al_is_null(declt) || al_equal(st, "__err__")) {
        return xa_gtyp_bind_mvlet_slots(
          al_tail(vars),
          rts,
          xa_gtyp_env_put(nm, declt, env),
          state,
          dyn
        );
      } else {
        const auto dst = xa_gtyp_deref(st, al_head(dyn));
        [[maybe_unused]] const auto _sa = [&]() -> AlVal {
          if (al_truthy(al_at_c<10>(state)) && al_is_null(dst) && al_is_null(xa_gtyp_ea_p(declt))) {
            throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": bind variable ", al_cat(nm, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(declt, al_head(dyn), nullptr), ", got any"))))))));
          } else {
            return true;
          }
        }();
        [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(
          al_cat("bind ", nm),
          al_list(st),
          al_list(declt),
          state,
          dyn
        );
        [[maybe_unused]] const auto _bc = xa_gtrec_chk_binder_cast(st, declt, al_head(dyn), "bind binder");
        [[maybe_unused]] const auto _nt = xa_nt_gchk_refined(st, declt, state, dyn);
        const auto ur = xa_gtyp_unify_one(st, declt, dyn);
        if (al_truthy(al_head(ur))) {
          const auto dyn1 = al_tail(ur);
          return xa_gtyp_bind_mvlet_slots(
            al_tail(vars),
            rts,
            xa_gtyp_env_put(nm, xa_gtyp_resolve_eval(declt, al_head(dyn1), nullptr), env),
            state,
            dyn1
          );
        } else {
          throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": bind variable ", al_cat(nm, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(declt, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(st, al_head(dyn), nullptr))))))))));
        }
      }
    } else {
      return xa_gtyp_bind_mvlet_slots(
        al_tail(vars),
        rts,
        xa_gtyp_env_put(
          nm,
          al_if(al_equal(st, "__err__"), [&]() { return nullptr; }, [&]() { return xa_gtyp_resolve_eval(st, al_head(dyn), nullptr); }),
          env
        ),
        state,
        dyn
      );
    }
  }
}

/// Binds `mv-let`/`bind` variables when the producer type `prod` is unknown (`any`/`"__err__"`/`"uv"`), validating
/// any explicit annotations and binding unannotated variables to `nil`. Effects are erased at runtime, so a binder
/// annotated with a definite effect claim (`(r (Router !pure))`) never accepts a producer of unknown type; under
/// `--strict-types`, no typed binder accepts an `any` producer.
[[nodiscard]] AlVal xa_gtyp_bind_mvlet_any(auto vars, auto prod, auto env, auto state, auto dyn) {
  if (al_is_null(vars)) {
    return al_cons(env, dyn);
  } else {
    const auto v = al_head(vars);
    const auto nm = al_str(xa_chk_binder_name(v));
    const auto st0 = al_at_c<3>(state);
    if (al_is_pair(v)) {
      const auto rawt = al_nth(int64_t{1}, v);
      [[maybe_unused]] const auto _v = xa_gtyp_validate_binder_type(rawt, state);
      const auto declt = xa_gtyp_raw_eval(rawt, al_at_c<7>(state), st0, nullptr);
      [[maybe_unused]] const auto _rc = al_if(al_equal(prod, "__err__"), [&]() { return true; }, [&]() { return xa_gtrec_chk_binder_cast(nullptr, declt, al_head(dyn), "bind binder"); });
      [[maybe_unused]] const auto _nt = al_if(al_equal(prod, "__err__"), [&]() { return true; }, [&]() { return xa_nt_gchk_refined(nullptr, declt, state, dyn); });
      [[maybe_unused]] const auto _c = [&]() -> AlVal {
        if ((!(al_equal(prod, "__err__"))) &&
          (al_truthy(xa_gtyp_eff_cast_bad_p(declt, al_head(dyn))) ||
            (al_truthy(al_at_c<10>(state)) && (!al_is_null(declt)) && al_is_null(xa_gtyp_ea_p(declt))))) {
          throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": bind/mv-let binder ", al_cat(nm, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(declt, al_head(dyn), nullptr), ", got any"))))))));
        } else {
          return true;
        }
      }();
      return xa_gtyp_bind_mvlet_any(al_tail(vars), prod, xa_gtyp_env_put(nm, declt, env), state, dyn);
    } else {
      return xa_gtyp_bind_mvlet_any(
        al_tail(vars),
        prod,
        xa_gtyp_env_put(
          nm,
          [&]() -> AlVal {
            if (al_truthy(al_at_c<10>(state)) &&
              al_is_null(prod) &&
              al_is_null(xa_gtyp_curfn_untyped_p(state))) {
              return "__unk__";
            } else {
              return nullptr;
            }
          }(),
          env
        ),
        state,
        dyn
      );
    }
  }
}

/// Type-checks `mv-let`/`bind` binders against producer type `pt`, enforcing slot arity on typed `bind`, declared
/// `-> (values ...)`, and `--strict-types` while keeping legacy untyped nil-padding semantics intact.
[[nodiscard]] AlVal xa_gtyp_bind_mvlet(auto vars, auto pt, auto env, auto state, auto dyn) {
  const auto dpt = xa_gtyp_deref(pt, al_head(dyn));
  const auto nvars = xa_list_len(vars);
  const auto has_ann = xa_pure_typed_binder_p(vars);
  const auto st0 = al_at_c<3>(state);
  const auto strict_p = ((!al_is_null(st0)) && (!(al_is_null(xa_sb_get_val(" ?strict_tc", st0)))));
  if (al_is_pair(dpt) && al_equal(al_head(dpt), "values")) {
    const auto ts = al_nth(int64_t{1}, dpt);
    const auto nts = xa_list_len(ts);
    const auto expl = (!(al_is_null(xa_nth_safe(int64_t{2}, dpt))));
    if ((!(al_equal(nvars, nts))) &&
      (al_truthy(has_ann) || al_truthy(strict_p) || al_truthy(expl))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": bind/mv-let expected ", al_cat(al_str(nvars), al_cat(" values, got ", al_str(nts))))))));
    } else {
      return xa_gtyp_bind_mvlet_slots(vars, ts, env, state, dyn);
    }
  } else if (al_is_null(dpt) ||
    al_equal(dpt, "__err__") ||
    (al_is_pair(dpt) && al_equal(al_head(dpt), "uv"))) {
    if (al_equal(nvars, int64_t{1}) &&
      al_is_pair(dpt) &&
      al_equal(al_head(dpt), "uv") &&
      al_is_pair(al_head(vars))) {
      return xa_gtyp_bind_mvlet_slots(vars, al_list(dpt), env, state, dyn);
    } else {
      return xa_gtyp_bind_mvlet_any(vars, dpt, env, state, dyn);
    }
  } else if (al_equal(nvars, int64_t{1})) {
    return xa_gtyp_bind_mvlet_slots(vars, al_list(dpt), env, state, dyn);
  } else if (al_truthy(has_ann) || al_truthy(strict_p)) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": bind/mv-let expected ", al_cat(al_str(nvars), al_cat(" values, got single value ", xa_gtyp_fmt_eval(dpt, al_head(dyn), nullptr))))))));
  } else {
    return xa_gtyp_bind_mvlet_slots(vars, al_list(dpt), env, state, dyn);
  }
}

/// Looks up a raw signature without constructing a prefixed string at each call or function reference.
[[nodiscard]] AlVal xa_gtyp_raw_signature(auto nm, auto state) {
  return xa_sb_get_val(nm, al_at_c<9>(state));
}

/// Infers a first-class function type `("fn" params ret [eff])` for a top-level function or builtin reference.
[[nodiscard]] AlVal xa_gtyp_fn_ref_type(auto nm, auto state, auto dyn) {
  const auto funs = al_at_c<1>(state);
  const auto ft2 = al_at_c<2>(state);
  const auto st0 = al_at_c<3>(state);
  const auto grtbl = al_at_c<5>(state);
  const auto frec = xa_sb_get_val(nm, funs);
  const auto ghit = xa_gtyp_raw_signature(nm, state);
  const auto fhit = xa_sb_get_val(nm, ft2);
  const auto grhit0 = xa_sb_get_val(nm, grtbl);
  const auto grw = xa_gtyp_widened_p(grhit0);
  const auto grhit = al_if(al_truthy(grw), [&]() { return nullptr; }, [&]() { return grhit0; });
  const auto feff = xa_gtyp_fn_cap_eff(nm, st0);
  if ((!al_is_null(ghit)) && (!al_truthy(xa_gtyp_rawsig_untyped_p(ghit)))) {
    const auto rawps = al_head(ghit);
    const auto rawret = al_tail(ghit);
    const auto fntps = xa_sb_get_val(al_cat(" ?gfntp:", nm), st0);
    const auto fneff = xa_sb_get_val(al_cat(" ?gfneff:", nm), st0);
    const auto fr0 = xa_gtyp_fresh_from_list(fntps, nullptr, al_tail(dyn));
    const auto alltp = xa_sb_get_val(" ?all_tparams", st0);
    const auto fr = xa_gtyp_fresh_tmap_loop(al_list(rawps, rawret), alltp, al_head(fr0), al_tail(fr0), st0);
    const auto tmap1 = al_head(fr);
    const auto gid1 = al_tail(fr);
    const auto subst1 = xa_vlu_note_tmap_names(
      tmap1,
      al_head(xa_gtyp_eff_tp_note_ref(nm, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn))
    );
    const auto iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, nullptr);
    const auto iptypes = al_if(al_is_null(fneff), [&]() { return iptypes0; }, [&]() { return xa_gtyp_inst_eff_ptypes(iptypes0, fneff, nullptr); });
    const auto feff1 = al_if(al_is_null(fneff), [&]() { return feff; }, [&]() { return xa_gtyp_eff_subst_one(feff, fneff, nullptr, al_sym("erase"), nullptr); });
    if (!al_is_null(rawret)) {
      const auto iret0 = xa_gtyp_raw_eval(rawret, tmap1, st0, nullptr);
      const auto iret = al_if(al_is_null(fneff), [&]() { return iret0; }, [&]() { return xa_gtyp_rw_eff_eval(iret0, fneff, nullptr, al_sym("erase"), nullptr); });
      return al_cons(xa_gtyp_mk_fn(iptypes, iret, feff1), al_cons(subst1, gid1));
    } else if (!al_is_null(grhit)) {
      const auto ufr = xa_gtyp_fresh_uvs_eval(grhit, tmap1, nullptr, nullptr, gid1);
      const auto iret = al_if(al_is_null(fneff), [&]() { return al_nth(int64_t{0}, ufr); }, [&]() { return xa_gtyp_rw_eff_eval(al_nth(int64_t{0}, ufr), fneff, nullptr, al_sym("erase"), nullptr); });
      return al_cons(xa_gtyp_mk_fn(iptypes, iret, feff1), al_cons(subst1, al_nth(int64_t{2}, ufr)));
    } else if (al_truthy(grw)) {
      return al_cons(xa_gtyp_mk_fn(iptypes, nullptr, feff1), al_cons(subst1, gid1));
    } else {
      const auto rbase = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(al_tail(fhit)); });
      const auto iret = al_if(al_truthy(xa_typ_stypes_generic_p(rbase, st0)), [&]() { return nullptr; }, [&]() { return rbase; });
      return al_cons(xa_gtyp_mk_fn(iptypes, iret, feff1), al_cons(subst1, gid1));
    }
  } else if ((!al_is_null(fhit)) && (!al_truthy(xa_gtyp_fhit_untyped_p(fhit)))) {
    const auto ptypes = xa_gtyp_norm_list(al_head(fhit), nullptr);
    if (!al_is_null(grhit)) {
      const auto ufr = xa_gtyp_fresh_uvs_eval(grhit, nullptr, nullptr, nullptr, al_tail(dyn));
      return al_cons(xa_gtyp_mk_fn(ptypes, al_nth(int64_t{0}, ufr), feff), al_cons(al_head(dyn), al_nth(int64_t{2}, ufr)));
    } else if (al_truthy(grw)) {
      return al_cons(xa_gtyp_mk_fn(ptypes, nullptr, feff), dyn);
    } else {
      const auto rbase = xa_gtyp_norm_base(al_tail(fhit));
      const auto iret = al_if(al_truthy(xa_typ_stypes_generic_p(rbase, st0)), [&]() { return nullptr; }, [&]() { return rbase; });
      return al_cons(xa_gtyp_mk_fn(ptypes, iret, feff), dyn);
    }
  } else if (!al_is_null(frec)) {
    if ((!al_is_null(grhit)) && (!(al_equal(grhit, "fn")))) {
      const auto ptypes = xa_gtyp_mk_nils(al_nth(int64_t{1}, frec), {});
      const auto ufr = xa_gtyp_fresh_uvs_eval(grhit, nullptr, nullptr, nullptr, al_tail(dyn));
      return al_cons(xa_gtyp_mk_fn(ptypes, al_nth(int64_t{0}, ufr), feff), al_cons(al_head(dyn), al_nth(int64_t{2}, ufr)));
    } else {
      return al_cons(xa_gtyp_mk_fn(xa_gtyp_mk_nils(al_nth(int64_t{1}, frec), {}), nullptr, feff), dyn);
    }
  } else {
    const auto bi = xa_bi_name(nm);
    const auto binfo = xa_builtin_info(bi);
    if (al_is_null(binfo)) {
      return al_cons(nullptr, dyn);
    } else if (al_truthy(al_at_c<10>(state)) &&
      al_is_null(al_at_c<6>(state)) &&
      (al_equal(bi, "funcall") || al_equal(bi, "apply") || al_equal(bi, "spawn"))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": cannot use higher-order builtin ", al_cat(bi, " as a first-class value under --strict-types"))))));
    } else if (al_head(binfo) < int64_t{0}) {
      return al_cons("fn", dyn);
    } else {
      const auto ar = al_head(binfo);
      const auto ps = xa_gtyp_bi_arg_types(bi, ar, int64_t{0}, nullptr);
      const auto rt = xa_gtyp_bi_ret_type(bi, ar);
      const auto rc = xa_op_required_cap(bi);
      const auto beff = [&]() -> AlVal {
        if (!al_is_null(xa_fncap_ho_kind(bi))) {
          return nullptr;
        } else {
          return al_list(
            "eff",
            al_if(al_is_null(rc), [&]() { return int64_t{0}; }, [&]() { return xa_cap_one_mask(rc); }),
            nullptr
          );
        }
      }();
      return al_cons(xa_gtyp_mk_fn(ps, rt, beff), dyn);
    }
  }
}

/// Verifies that calling a function value with declared effect `feff` is permitted by the enclosing function's declared caps and effect vars.
[[nodiscard]] AlVal xa_gtyp_chk_call_eff_allowed(auto callee, auto feff, auto state) {
  const auto curfn = al_at_c<0>(state);
  const auto st0 = al_at_c<3>(state);
  if (al_is_null(feff) ||
    al_is_null(st0) ||
    al_equal(curfn, "<top>") ||
    al_truthy(al_at_c<6>(state))) {
    return true;
  } else {
    const auto globs = xa_sb_get_val(" ?xfglobs", st0);
    const auto dhit = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get(al_cat(" ?xd ", al_string_downcase(curfn)), globs); });
    if (al_is_null(dhit)) {
      return true;
    } else {
      const auto dmask = al_tail(dhit);
      if (!(al_equal((dmask & int64_t{256}), int64_t{0}))) {
        return true;
      } else {
        const auto efdecl = xa_sb_get_val(al_cat(" ?fneffdecl:", curfn), st0);
        const auto allowed = al_list("eff", dmask, efdecl);
        if (al_truthy(xa_gtyp_eff_sub_p(feff, allowed))) {
          return true;
        } else {
          throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(curfn, al_cat(": calling ", al_cat(callee, al_cat(" requires effect ", al_cat(xa_gtyp_fmt_eff(feff), al_cat(" not declared on ", curfn)))))))));
        }
      }
    }
  }
}

/// Effect parameters of the function being checked. They are rigid inside its body, so a call through a callback
/// typed with one is charged that very variable instead of instantiating it from the call's own arguments (which
/// would let `(funcall (R2-h x) pure-router)` read `x`'s `!e` as `!pure`).
[[nodiscard]] AlVal xa_gtyp_scope_evars(auto state) {
  const auto st0 = al_at_c<3>(state);
  if (al_is_null(st0)) {
    return nullptr;
  } else {
    return xa_sb_get_val(al_cat(" ?gfneff:", al_at_c<0>(state)), st0);
  }
}

/// Checks a higher-order call (`funcall`, local fn variable, or direct expression call) against a callee type: exact
/// arity for every `("fn" ...)` term, argument types (fitting list/vector literals as direct calls do via
/// `xa-gtyp-lit-args`), effect bounds, and bidirectional checking of literal lambda arguments. An unknown or bare `fn`
/// callee checks nothing, so an argument owing a negative effect obligation is refused (`xa-gtyp-chk-any-args`), and a
/// `functionp`-refined type parameter whose instance owes one is not called at all (`xa-gtyp-tp-fn-neg-chk`).
[[nodiscard]] AlVal xa_gtyp_call_fn_type(auto callee, auto ftype, auto arg_vals, auto args_orig, auto env, auto state, auto dyn) {
  const auto ft = xa_gtyp_deref(ftype, al_head(dyn));
  if (al_is_null(ft) || al_equal(ft, "fn") || al_equal(ft, "__err__")) {
    if (al_truthy(al_at_c<10>(state)) &&
      (!(al_equal(ft, "__err__"))) &&
      al_truthy(xa_gtyp_any_typed_pid_p(arg_vals, al_head(dyn)))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": cannot pass typed (pid ...) argument to untyped callable ", al_cat(callee, " under --strict-types"))))));
    } else {
      [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
      return al_cons(nullptr, al_if(al_equal(ft, "__err__"), [&]() { return dyn; }, [&]() { return xa_gtyp_chk_any_args(callee, arg_vals, state, dyn); }));
    }
  } else if (al_equal(xa_gtyp_tp_ref_kind(ft), "fn")) {
    if (al_truthy(al_at_c<10>(state)) && al_is_pair(arg_vals)) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": cannot call functionp-refined type parameter ", al_cat(callee, al_cat(" of type ", al_cat(xa_gtyp_fmt_eval(ft, al_head(dyn), nullptr), " with arguments under --strict-types"))))))));
    } else {
      [[maybe_unused]] const auto _ng = xa_gtyp_tp_fn_neg_chk(callee, ft, state, al_head(dyn));
      [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
      return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(ft, "#r"); }, [&]() { return nullptr; }), xa_gtyp_chk_any_args(callee, arg_vals, state, dyn));
    }
  } else if (al_is_pair(ft) && al_equal(al_head(ft), "fn")) {
    const auto fps = al_nth(int64_t{1}, ft);
    const auto fret = al_nth(int64_t{2}, ft);
    const auto feff = xa_gtyp_fn_eff(ft);
    const auto want = xa_list_len(fps);
    const auto got = xa_list_len(arg_vals);
    if (!(al_equal(want, got))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": call to ", al_cat(callee, al_cat(" expects ", al_cat(al_str(want), al_cat((al_equal(want, int64_t{1}) ? " argument, got " : " arguments, got "), al_str(got))))))))));
    } else {
      const auto evs = xa_gtyp_evars_minus(
        al_if(al_is_null(feff), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, feff); }),
        xa_gtyp_scope_evars(state),
        nullptr
      );
      const auto has_ev = al_is_pair(evs);
      const auto fps1 = al_if(al_truthy(has_ev), [&]() { return xa_gtyp_inst_eff_ptypes(fps, evs, nullptr); }, [&]() { return fps; });
      const auto la = xa_gtyp_lit_args(args_orig, arg_vals, fps1, env, state, dyn, nullptr);
      const auto dyn1 = xa_gtyp_chk_arg_pairs(callee, al_head(la), fps1, state, al_tail(la));
      [[maybe_unused]] const auto _bs = xa_gtyp_chk_bot_sinks(callee, al_head(la), fps1, state, dyn1);
      [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(callee, al_head(la), fps1, state, dyn1);
      [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, fps1, state, dyn1);
      const auto dyn2 = xa_gtyp_refine_lambda_args(callee, args_orig, arg_vals, fps1, env, state, dyn1);
      const auto emap = [&]() -> AlVal {
        if (al_truthy(has_ev)) {
          return xa_gtyp_bind_eff_work(
            xa_gtyp_push_eff_pairs(fps, arg_vals, nullptr, nullptr),
            evs,
            al_head(dyn2),
            nullptr,
            nullptr
          );
        } else {
          return nullptr;
        }
      }();
      const auto feff2 = al_if(al_is_null(emap), [&]() { return feff; }, [&]() { return xa_gtyp_eff_subst_one(feff, evs, emap, al_sym("subst"), nullptr); });
      [[maybe_unused]] const auto _efok = xa_gtyp_chk_call_eff_allowed(callee, feff2, state);
      const auto fret2 = al_if(al_is_null(emap), [&]() { return fret; }, [&]() { return xa_gtyp_rw_eff_eval(fret, evs, emap, al_sym("substt"), nullptr); });
      return al_cons(xa_vlu_widen_call_ret(
        xa_gtyp_resolve_eval(fret2, al_head(dyn2), nullptr),
        al_cons(fret2, fps1)
      ), dyn2);
    }
  } else if (al_is_pair(ft) && al_equal(al_head(ft), "uv")) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    const auto gid = al_tail(dyn);
    const auto ruv = al_list("uv", gid);
    const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
    const auto ur = xa_gtyp_unify_one(ft, al_list("fn", arg_vals, ruv), dyn1);
    if (al_truthy(al_head(ur))) {
      return al_cons(xa_gtyp_resolve_eval(ruv, al_head(al_tail(ur)), nullptr), al_tail(ur));
    } else {
      return al_cons(nullptr, dyn1);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": cannot call non-function ", al_cat(callee, al_cat(" of type ", xa_gtyp_fmt_eval(ft, al_head(dyn), nullptr))))))));
  }
}

/// Counts occurrences of an unbound unification variable `uid` across a worklist of type terms.
[[nodiscard]] AlVal xa_gtyp_count_uv(auto uid, auto stk, auto subst, auto cnt) {
  if (al_is_null(stk)) {
    return cnt;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      return xa_gtyp_count_uv(
        uid,
        rem,
        subst,
        al_if(al_equal(al_nth(int64_t{1}, t0), uid), [&]() { return (cnt + int64_t{1}); }, [&]() { return cnt; })
      );
    } else if (al_is_pair(t0) && (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m"))) {
      const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, t0), rem);
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
      return xa_gtyp_count_uv(uid, s2, subst, cnt);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_count_uv(
        uid,
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst,
        cnt
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "values")) {
      return xa_gtyp_count_uv(uid, xa_rev_prepend(al_nth(int64_t{1}, t0), rem), subst, cnt);
    } else if (al_truthy(xa_gtyp_or_p(t0))) {
      return xa_gtyp_count_uv(uid, xa_rev_prepend(al_nth(int64_t{1}, t0), rem), subst, cnt);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
      return xa_gtyp_count_uv(uid, al_cons(al_nth(int64_t{1}, t0), rem), subst, cnt);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "u")) {
      return xa_gtyp_count_uv(
        uid,
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        cnt
      );
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
      return xa_gtyp_count_uv(
        uid,
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        subst,
        cnt
      );
    } else if (al_truthy(xa_gtyp_vn_p(t0))) {
      return xa_gtyp_count_uv(
        uid,
        al_cons(al_nth(int64_t{2}, t0), al_cons(al_nth(int64_t{3}, t0), rem)),
        subst,
        cnt
      );
    } else if (al_truthy(xa_vlin_p(t0))) {
      return xa_gtyp_count_uv(uid, xa_vlu_push_vars(al_nth(int64_t{2}, t0), rem), subst, cnt);
    } else {
      return xa_gtyp_count_uv(uid, rem, subst, cnt);
    }
  }
}

/// Widens unconstrained, disconnected lambda-parameter UVs (count == 1) to `nil` (`any`) for gradual interop.
[[nodiscard]] AlVal xa_gtyp_clean_orphan_uvs(auto puvs, auto rparams, auto allterms, auto subst, auto acc) {
  if (al_is_null(puvs) || al_is_null(rparams)) {
    return al_reverse(acc);
  } else {
    const auto ou = al_head(puvs);
    const auto rp = al_head(rparams);
    if (al_is_pair(ou) &&
      al_equal(al_head(ou), "uv") &&
      al_is_pair(rp) &&
      al_equal(al_head(rp), "uv") &&
      al_equal(al_nth(int64_t{1}, ou), al_nth(int64_t{1}, rp)) &&
      al_equal(xa_gtyp_count_uv(al_nth(int64_t{1}, ou), allterms, subst, int64_t{0}), int64_t{1})) {
      return xa_gtyp_clean_orphan_uvs(
        al_tail(puvs),
        al_tail(rparams),
        allterms,
        subst,
        al_cons(nullptr, acc)
      );
    } else {
      return xa_gtyp_clean_orphan_uvs(
        al_tail(puvs),
        al_tail(rparams),
        allterms,
        subst,
        al_cons(rp, acc)
      );
    }
  }
}

/// Checks whether a `(lambda ...)` expression has any unannotated parameter, returning the first such name or `nil`.
[[nodiscard]] AlVal xa_gtyp_first_untyped_param(auto rawps) {
  if (al_is_null(rawps)) {
    return nullptr;
  } else if (al_truthy(xa_rest_marker_p(al_head(rawps)))) {
    return xa_gtyp_first_untyped_param(al_tail(rawps));
  } else if (al_is_sym(al_head(rawps))) {
    return al_str(al_head(rawps));
  } else {
    return xa_gtyp_first_untyped_param(al_tail(rawps));
  }
}

/// Finds the first unannotated parameter in `rawps` whose corresponding expected type in `fps` is `any` or an unbound UV.
[[nodiscard]] AlVal xa_gtyp_first_unconcrete_param(auto rawps, auto fps, auto subst) {
  if (al_is_null(rawps)) {
    return nullptr;
  } else if (al_is_sym(al_head(rawps))) {
    const auto ft = al_if(al_is_pair(fps), [&]() { return xa_gtyp_deref(al_head(fps), subst); }, [&]() { return nullptr; });
    if (al_is_null(ft) || (al_is_pair(ft) && al_equal(al_head(ft), "uv"))) {
      return al_str(al_head(rawps));
    } else {
      return xa_gtyp_first_unconcrete_param(
        al_tail(rawps),
        al_if(al_is_pair(fps), [&]() { return al_tail(fps); }, [&]() { return nullptr; }),
        subst
      );
    }
  } else {
    return xa_gtyp_first_unconcrete_param(
      al_tail(rawps),
      al_if(al_is_pair(fps), [&]() { return al_tail(fps); }, [&]() { return nullptr; }),
      subst
    );
  }
}

/// Dereferences `t0` and strips one or more enclosing `("?" ...)` optional wrappers for bidirectional checking.
[[nodiscard]] AlVal xa_gtyp_unwrap_opt(auto t0, auto subst) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_is_pair(d) && al_equal(al_head(d), "?")) {
    return xa_gtyp_unwrap_opt(al_nth(int64_t{1}, d), subst);
  } else {
    return d;
  }
}

/// Enforces under `--strict-types` that any inline `(lambda ...)` call argument without concrete `(fn (E ...) R)`
/// expected parameter types cannot omit explicit parameter type annotations.
[[nodiscard]] AlVal xa_gtyp_chk_strict_lam_args(auto args_orig, auto exps, auto state, auto dyn) {
  if (al_is_null(al_at_c<10>(state)) || al_is_null(args_orig)) {
    return true;
  } else {
    const auto ao = al_head(args_orig);
    const auto et = al_if(al_is_pair(exps), [&]() { return xa_gtyp_unwrap_opt(al_head(exps), al_head(dyn)); }, [&]() { return nullptr; });
    const auto rexp = al_if(al_is_pair(exps), [&]() { return al_tail(exps); }, [&]() { return nullptr; });
    if (al_is_pair(ao) &&
      al_is_sym(al_head(ao)) &&
      al_equal(al_str(al_head(ao)), "lambda") &&
      al_is_pair(al_tail(ao))) {
      const auto rawps = al_nth(int64_t{1}, ao);
      const auto bad = [&]() -> AlVal {
        if (al_is_pair(et) &&
          al_equal(al_head(et), "fn") &&
          al_equal(xa_list_len(rawps), xa_list_len(al_nth(int64_t{1}, et)))) {
          return xa_gtyp_first_unconcrete_param(rawps, al_nth(int64_t{1}, et), al_head(dyn));
        } else {
          return xa_gtyp_first_untyped_param(rawps);
        }
      }();
      if (!al_is_null(bad)) {
        throw std::runtime_error(al_str(al_cat("Strict type error in ", al_cat(al_at_c<0>(state), al_cat(": untyped lambda parameter ", bad)))));
      } else {
        return xa_gtyp_chk_strict_lam_args(al_tail(args_orig), rexp, state, dyn);
      }
    } else {
      return xa_gtyp_chk_strict_lam_args(al_tail(args_orig), rexp, state, dyn);
    }
  }
}

/// Unconditionally re-checks literal `(lambda ...)` call arguments against resolved expected parameter and return types
/// (supporting optional typed lambda params and `-> RetType`); also re-checks branch expressions with tail lambdas.
[[nodiscard]] AlVal xa_gtyp_refine_lambda_args(auto hn, auto args_orig, auto arg_vals, auto exps, auto env, auto state, auto dyn) {
  if (al_is_null(args_orig) || al_is_null(arg_vals) || al_is_null(exps)) {
    return dyn;
  } else {
    const auto ao = al_head(args_orig);
    const auto et = al_if(al_is_pair(ao), [&]() { return xa_gtyp_unwrap_opt(al_head(exps), al_head(dyn)); }, [&]() { return nullptr; });
    if (al_is_pair(et) &&
      al_equal(al_head(et), "fn") &&
      al_is_pair(ao) &&
      al_is_sym(al_head(ao)) &&
      al_equal(al_str(al_head(ao)), "lambda") &&
      al_is_pair(al_tail(ao)) &&
      al_is_pair(al_tail(al_tail(ao))) &&
      al_equal(xa_list_len(al_nth(int64_t{1}, ao)), xa_list_len(al_nth(int64_t{1}, et)))) {
      const auto lh = xa_parse_lambda_hdr(al_tail(ao));
      const auto rawps = al_nth(int64_t{0}, lh);
      const auto hasret = al_nth(int64_t{2}, lh);
      const auto rawret = al_nth(int64_t{3}, lh);
      const auto lbody = al_nth(int64_t{4}, lh);
      const auto fps = xa_gtyp_resolve_list(al_nth(int64_t{1}, et), al_head(dyn), nullptr);
      const auto fret = xa_gtyp_deref(al_nth(int64_t{2}, et), al_head(dyn));
      const auto br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn);
      const auto nenv = al_head(br);
      const auto dyn0 = al_tail(br);
      if (al_truthy(hasret)) {
        [[maybe_unused]] const auto _rv = xa_gtyp_validate_body_type(rawret, state);
        const auto declret = xa_gtyp_raw_eval(rawret, al_at_c<7>(state), al_at_c<3>(state), nullptr);
        const auto dyn1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, declret, nullptr), state, dyn0);
        if (al_is_null(fret)) {
          return xa_gtyp_refine_lambda_args(
            hn,
            al_tail(args_orig),
            al_tail(arg_vals),
            al_tail(exps),
            env,
            state,
            dyn1
          );
        } else {
          const auto dyn1b = [&]() -> AlVal {
            if (al_truthy(al_at_c<10>(state)) &&
              al_truthy(xa_gtyp_type_has_bare_pid_p(fret, al_head(dyn1))) &&
              al_truthy(xa_gtyp_type_has_typed_pid_p(declret, al_head(dyn1)))) {
              const auto rb = xa_gtyp_strict_pid_rebind_loop(
                al_list(al_cons(declret, al_nth(int64_t{2}, et))),
                dyn1,
                int64_t{0},
                nullptr
              );
              if (al_truthy(al_head(rb))) {
                return al_tail(rb);
              } else {
                return dyn1;
              }
            } else {
              return dyn1;
            }
          }();
          const auto fretb = xa_gtyp_deref(al_nth(int64_t{2}, et), al_head(dyn1b));
          const auto ur = xa_gtyp_compat_one(declret, fretb, dyn1b);
          if (al_truthy(al_head(ur)) &&
            (al_is_null(al_at_c<10>(state)) ||
              al_is_null(xa_gtyp_strict_pid_bare_erasure_loop(
                al_list(al_cons(declret, fretb)),
                al_tail(ur),
                int64_t{0}
              )))) {
            return xa_gtyp_refine_lambda_args(
              hn,
              al_tail(args_orig),
              al_tail(arg_vals),
              al_tail(exps),
              env,
              state,
              al_tail(ur)
            );
          } else {
            throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected return ", al_cat(xa_gtyp_fmt_eval(fretb, al_head(dyn1b), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(declret, al_head(dyn1b), nullptr))))))))));
          }
        }
      } else if ((!al_is_null(fret)) && (!(al_is_pair(fret) && al_equal(al_head(fret), "uv")))) {
        if (al_truthy(al_at_c<10>(state)) &&
          al_truthy(xa_gtyp_type_has_bare_pid_p(fret, al_head(dyn0)))) {
          const auto er = xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, nullptr, state, dyn0);
          const auto tr = al_head(er);
          const auto dyn1 = al_tail(er);
          if ((!al_is_null(tr)) &&
            (!(al_equal(tr, "__err__"))) &&
            al_truthy(xa_gtyp_type_has_typed_pid_p(tr, al_head(dyn1)))) {
            const auto rb = xa_gtyp_strict_pid_rebind_loop(
              al_list(al_cons(tr, al_nth(int64_t{2}, et))),
              dyn1,
              int64_t{0},
              nullptr
            );
            if (al_truthy(al_head(rb))) {
              const auto dyn2 = al_tail(rb);
              const auto nfret = xa_gtyp_deref(al_nth(int64_t{2}, et), al_head(dyn2));
              const auto dyn3 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, nfret, nullptr), state, dyn2);
              return xa_gtyp_refine_lambda_args(
                hn,
                al_tail(args_orig),
                al_tail(arg_vals),
                al_tail(exps),
                env,
                state,
                dyn3
              );
            } else if (al_truthy(xa_gtyp_strict_pid_bare_erasure_loop(al_list(al_cons(tr, fret)), dyn1, int64_t{0}))) {
              throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected return ", al_cat(xa_gtyp_fmt_eval(fret, al_head(dyn1), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(tr, al_head(dyn1), nullptr))))))))));
            } else {
              const auto dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, nullptr), state, dyn1);
              return xa_gtyp_refine_lambda_args(
                hn,
                al_tail(args_orig),
                al_tail(arg_vals),
                al_tail(exps),
                env,
                state,
                dyn2
              );
            }
          } else {
            const auto dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, nullptr), state, dyn1);
            return xa_gtyp_refine_lambda_args(
              hn,
              al_tail(args_orig),
              al_tail(arg_vals),
              al_tail(exps),
              env,
              state,
              dyn2
            );
          }
        } else {
          const auto dyn1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, nullptr), state, dyn0);
          return xa_gtyp_refine_lambda_args(
            hn,
            al_tail(args_orig),
            al_tail(arg_vals),
            al_tail(exps),
            env,
            state,
            dyn1
          );
        }
      } else {
        const auto er = xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, nullptr, state, dyn0);
        const auto tr = al_head(er);
        const auto dyn1 = al_tail(er);
        if (al_is_null(tr) || al_equal(tr, "__err__") || al_is_null(fret)) {
          return xa_gtyp_refine_lambda_args(
            hn,
            al_tail(args_orig),
            al_tail(arg_vals),
            al_tail(exps),
            env,
            state,
            al_if((al_is_null(tr) && (!al_is_null(fret))), [&]() { return al_cons(xa_gtyp_absorb_unk_deep(fret, al_head(dyn1)), al_tail(dyn1)); }, [&]() { return dyn1; })
          );
        } else {
          const auto ur = xa_gtyp_compat_one(tr, fret, dyn1);
          if (al_truthy(al_head(ur))) {
            return xa_gtyp_refine_lambda_args(
              hn,
              al_tail(args_orig),
              al_tail(arg_vals),
              al_tail(exps),
              env,
              state,
              al_tail(ur)
            );
          } else {
            throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected return ", al_cat(xa_gtyp_fmt_eval(fret, al_head(dyn1), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(tr, al_head(dyn1), nullptr))))))))));
          }
        }
      }
    } else if (al_is_pair(et) &&
      al_equal(al_head(et), "fn") &&
      al_is_pair(ao) &&
      al_truthy(xa_gtyp_tail_lambda_p(al_list(ao))) &&
      al_truthy(xa_gtyp_fn_has_concrete_p(et, al_head(dyn)))) {
      const auto dyn1 = xa_gtyp_chk_loop(
        al_list(al_list(ao, env, xa_gtyp_resolve_eval(et, al_head(dyn), nullptr))),
        state,
        dyn
      );
      return xa_gtyp_refine_lambda_args(
        hn,
        al_tail(args_orig),
        al_tail(arg_vals),
        al_tail(exps),
        env,
        state,
        dyn1
      );
    } else {
      return xa_gtyp_refine_lambda_args(
        hn,
        al_tail(args_orig),
        al_tail(arg_vals),
        al_tail(exps),
        env,
        state,
        dyn
      );
    }
  }
}

/// Rejects a parallel worker (a `pmap`/`pmap-vec`/`pfold` callable, a `par-let` thunk or a `future` body) whose type
/// `wt` carries a definite effect other than `!pure`. Workers run on other threads with no capability at all, so an
/// effect a worker body performs, such as the instantiated `!io` of `(dispatch r x)` on an `(Router !io)`, is an
/// error rather than a charge on the enclosing function. An unknown effect is left to the capability pass.
[[nodiscard]] AlVal xa_gtyp_chk_worker_pure(auto hn, auto wt, auto state, auto dyn) {
  const auto ft = xa_gtyp_deref(wt, al_head(dyn));
  if (al_is_pair(ft) && al_equal(al_head(ft), "fn")) {
    return xa_gtyp_chk_worker_eff(hn, xa_gtyp_fn_eff(ft), state);
  } else if (al_truthy(xa_gtyp_or_p(ft))) {
    return xa_gtyp_chk_workers_pure(hn, al_nth(int64_t{1}, ft), state, dyn);
  } else {
    return true;
  }
}

/// `xa-gtyp-chk-worker-pure` for a worker whose static effect `ef` is already known (`nil` when unknown).
[[nodiscard]] AlVal xa_gtyp_chk_worker_eff(auto hn, auto ef, auto state) {
  if (al_is_pair(ef) &&
    al_equal(al_head(ef), "eff") &&
    ((!(al_equal(al_nth(int64_t{1}, ef), int64_t{0}))) ||
      (!(al_is_null(al_nth(int64_t{2}, ef)))))) {
    throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(al_at_c<0>(state), al_cat(": parallel worker of ", al_cat(hn, al_cat(" must be pure, got effect ", xa_gtyp_fmt_eff(ef))))))));
  } else {
    return true;
  }
}

/// Applies `xa-gtyp-chk-worker-pure` to every worker type in `wts`.
[[nodiscard]] AlVal xa_gtyp_chk_workers_pure(auto hn, auto wts, auto state, auto dyn) {
  if (al_is_null(wts)) {
    return true;
  } else {
    [[maybe_unused]] const auto _w = xa_gtyp_chk_worker_pure(hn, al_head(wts), state, dyn);
    return xa_gtyp_chk_workers_pure(hn, al_tail(wts), state, dyn);
  }
}

/// `(list T)` when `(apply vec lst)` spreads a list `lst` of element type `T` into the unshadowed `vec` builtin, else
/// nil. The vector holds exactly the list's elements, so it is typed `(vec T)` rather than `any`, which a binding
/// such as `((entries (vec (Route v w !e))) (apply vec routes))` could not accept for its definite effect claim.
[[nodiscard]] AlVal xa_gtyp_apply_vec_elem(auto args_orig, auto arg_vals, auto env, auto state, auto subst) {
  if (al_is_pair(args_orig) &&
    al_is_sym(al_head(args_orig)) &&
    al_equal(xa_bi_name(al_str(al_head(args_orig))), "vec") &&
    al_truthy(xa_gtyp_builtin_head_p(al_str(al_head(args_orig)), env, state))) {
    const auto lt = xa_gtyp_deref(al_nth(int64_t{1}, arg_vals), subst);
    if (al_is_pair(lt) &&
      al_equal(al_head(lt), "g") &&
      al_equal(al_nth(int64_t{1}, lt), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, lt)), int64_t{1})) {
      return al_list(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, lt)), subst, nullptr));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Result type of `(get m k)`: `any`, as for every map lookup, except that a value type `vt` making a definite effect
/// claim (`xa-gtyp-eff-claim-p`), owing one (`xa-gtyp-eff-claim-neg-p`), or under `--strict-types` carrying a typed
/// `(pid M)`, nominal newtype, function type, or rigid type parameter (`xa-gtyp-strict-keep-val-p`) is kept.
[[nodiscard]] AlVal xa_gtyp_get_claim_val(auto vt, auto subst) {
  const auto r = xa_gtyp_resolve_eval(vt, subst, nullptr);
  if ((!al_is_null(r)) &&
    (al_truthy(xa_gtyp_eff_claim_p(al_list(r), subst, int64_t{0})) ||
      al_truthy(xa_gtyp_eff_claim_neg_p(r, subst)) ||
      al_truthy(xa_gtyp_strict_keep_val_p(r, subst)))) {
    return r;
  } else {
    return nullptr;
  }
}

/// At a direct call of `hn`, a verified pure higher-order function (`" ?xsafe <hn>"` from the capability pass: its
/// dynamic calls of the parameters at those indices need no `!dyn`), refuses an argument there whose function type
/// trusts a parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), such as `(r (Router !pure))` or an
/// unannotated lambda parameter inferred as one: `hn` calls it with values of unchecked type, so an `!io` router
/// could run inside that "pure" function uncharged.
[[nodiscard]] AlVal xa_gtyp_chk_pure_ho_args(auto hn, auto arg_vals, auto state, auto dyn) {
  const auto st0 = al_at_c<3>(state);
  const auto globs = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?xfglobs", st0); });
  const auto pidxs = al_if(al_is_null(globs), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?xsafe ", al_string_downcase(hn)), globs); });
  if (al_is_null(pidxs)) {
    return true;
  } else {
    return xa_gtyp_chk_pure_ho_idxs(hn, pidxs, arg_vals, state, dyn);
  }
}

/// Worker of `xa-gtyp-chk-pure-ho-args` over the dynamically called parameter indices `pidxs`.
[[nodiscard]] AlVal xa_gtyp_chk_pure_ho_idxs(auto hn, auto pidxs, auto arg_vals, auto state, auto dyn) {
  if (al_is_null(pidxs)) {
    return true;
  } else {
    const auto at = xa_gtyp_deref(xa_nth_safe(al_head(pidxs), arg_vals), al_head(dyn));
    if (al_is_pair(at) &&
      al_equal(al_head(at), "fn") &&
      al_truthy(xa_gtyp_eff_claim_p(al_nth(int64_t{1}, at), al_head(dyn), int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(hn, al_cat(": dynamic closure call requires !dyn when module has escaping effectful closures (argument ", al_cat(al_str((al_head(pidxs) + int64_t{1})), al_cat(" passed in ", al_cat(al_at_c<0>(state), al_cat(" has type ", al_cat(xa_gtyp_fmt_eval(at, al_head(dyn), nullptr), ", whose parameter types make effect claims the dynamic call cannot check)"))))))))));
    } else {
      return xa_gtyp_chk_pure_ho_idxs(hn, al_tail(pidxs), arg_vals, state, dyn);
    }
  }
}

/// Checks the arguments `avs` (source forms `aos`) of `(apply f a1 ... an xs)`, or of `(spawn f xs)`, against `f`'s
/// parameter types `ps` as a direct call would (`xa-gtyp-chk-apply-each-claim`): builtin `hn` hands them over
/// unchecked (`apply` types its result from `ps` themselves), so a positional argument meets the parameter it fills, and
/// every element the spread list `xs` may hold meets each parameter it may fill (`xa-gtyp-chk-apply-rest-claims`).
/// Returns the updated `dyn`.
[[nodiscard]] AlVal xa_gtyp_chk_apply_claims(auto hn, auto avs, auto aos, auto ps, auto env, auto state, auto dyn) {
  if (al_is_null(avs) || al_is_null(ps)) {
    return dyn;
  } else if (al_is_null(al_tail(avs))) {
    return xa_gtyp_chk_apply_rest_claims(
      hn,
      xa_gtyp_deref(al_head(avs), al_head(dyn)),
      al_if(al_is_pair(aos), [&]() { return al_head(aos); }, [&]() { return nullptr; }),
      ps,
      env,
      state,
      dyn
    );
  } else {
    return xa_gtyp_chk_apply_claims(
      hn,
      al_tail(avs),
      al_if(al_is_pair(aos), [&]() { return al_tail(aos); }, [&]() { return nullptr; }),
      al_tail(ps),
      env,
      state,
      xa_gtyp_chk_claim_arg(hn, al_head(avs), al_head(ps), state, dyn)
    );
  }
}

/// Checks one argument type `ta` (nil when unknown) that builtin `hn` passes to the parameter type `tk` it fills
/// (`xa-gtyp-chk-apply-each-claim`).
[[nodiscard]] AlVal xa_gtyp_chk_claim_arg(auto hn, auto ta, auto tk, auto state, auto dyn) {
  return xa_gtyp_chk_apply_each_claim(hn, al_list(ta), tk, state, dyn);
}

/// `xa-gtyp-chk-apply-claims` for the spread list of type `lt` and source form `lo` against the parameters `ps` it
/// fills: `nil` fills nothing, a literal `(list e1 ... en)` fills them in order (each element typed on its own), a
/// `(pair A B)` fills one with `A` and the rest from `B`, a `(list E)` fills each with `E`, a heterogeneous list of
/// recorded element types may put any of them anywhere, an element-less one owing obligations (slot 3) may put any of
/// them or an unknown value anywhere, a union or `(? L)` may be any of its lists, and any other list holds elements of
/// unknown type (a refined type parameter owing an obligation is refused there, `xa-gtyp-vecref-neg-chk`).
[[nodiscard]] AlVal xa_gtyp_chk_apply_rest_claims(auto hn, auto lt, auto lo, auto ps, auto env, auto state, auto dyn) {
  if (al_is_null(ps) || al_equal(lt, "nil") || al_equal(xa_gtyp_tp_ref_kind(lt), "nil")) {
    return dyn;
  } else if (al_truthy(xa_gtyp_or_p(lt))) {
    return xa_gtyp_chk_apply_rest_or(hn, al_nth(int64_t{1}, lt), ps, env, state, dyn);
  } else if (al_is_pair(lt) && al_equal(al_head(lt), "?")) {
    return xa_gtyp_chk_apply_rest_claims(
      hn,
      xa_gtyp_deref(al_nth(int64_t{1}, lt), al_head(dyn)),
      nullptr,
      ps,
      env,
      state,
      dyn
    );
  } else if (al_is_pair(lo) &&
    al_is_sym(al_head(lo)) &&
    al_equal(xa_bi_name(al_str(al_head(lo))), "list") &&
    al_truthy(xa_gtyp_builtin_head_p(al_str(al_head(lo)), env, state)) &&
    al_truthy(xa_proper_list_p(lo))) {
    return xa_gtyp_chk_apply_lit_claims(hn, al_tail(lo), ps, env, state, dyn);
  } else if (al_is_pair(lt) && al_equal(al_head(lt), "tp")) {
    [[maybe_unused]] const auto _n = al_if(al_truthy(al_at_c<10>(state)), [&]() { return true; }, [&]() { return xa_gtyp_vecref_neg_chk(hn, lt, nullptr, state, al_cons(nullptr, dyn)); });
    return xa_gtyp_chk_apply_same_claims(
      hn,
      al_list(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(lt, "#e"); }, [&]() { return nullptr; })),
      ps,
      state,
      dyn
    );
  } else if (al_is_pair(lt) &&
    al_equal(al_head(lt), "g") &&
    al_equal(al_nth(int64_t{1}, lt), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, lt)), int64_t{2})) {
    const auto dyn1 = xa_gtyp_chk_claim_arg(
      hn,
      al_nth(int64_t{0}, al_nth(int64_t{2}, lt)),
      al_head(ps),
      state,
      dyn
    );
    return xa_gtyp_chk_apply_rest_claims(
      hn,
      xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, lt)), al_head(dyn1)),
      nullptr,
      al_tail(ps),
      env,
      state,
      dyn1
    );
  } else if (al_is_pair(lt) &&
    al_equal(al_head(lt), "g") &&
    al_equal(al_nth(int64_t{1}, lt), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, lt)), int64_t{1})) {
    return xa_gtyp_chk_apply_same_claims(
      hn,
      al_list(al_head(al_nth(int64_t{2}, lt))),
      ps,
      state,
      dyn
    );
  } else if (al_is_pair(lt) &&
    al_equal(al_head(lt), "h") &&
    al_equal(al_nth(int64_t{1}, lt), "list") &&
    al_is_pair(xa_nth_safe(int64_t{2}, lt))) {
    return xa_gtyp_chk_apply_same_claims(hn, al_nth(int64_t{2}, lt), ps, state, dyn);
  } else if (al_is_pair(lt) && al_equal(al_head(lt), "h") && al_is_pair(xa_gtyp_het_obl(lt))) {
    return xa_gtyp_chk_apply_same_claims(hn, al_cons(nullptr, xa_gtyp_het_obl(lt)), ps, state, dyn);
  } else {
    return xa_gtyp_chk_apply_same_claims(hn, al_list(nullptr), ps, state, dyn);
  }
}

/// `xa-gtyp-chk-apply-rest-claims` for each member type of a spread list union `ms`, any of which `hn` may spread.
[[nodiscard]] AlVal xa_gtyp_chk_apply_rest_or(auto hn, auto ms, auto ps, auto env, auto state, auto dyn) {
  if (al_is_null(ms)) {
    return dyn;
  } else {
    return xa_gtyp_chk_apply_rest_or(
      hn,
      al_tail(ms),
      ps,
      env,
      state,
      xa_gtyp_chk_apply_rest_claims(
        hn,
        xa_gtyp_deref(al_head(ms), al_head(dyn)),
        nullptr,
        ps,
        env,
        state,
        dyn
      )
    );
  }
}

/// Types each element form of a literal spread list in `env` and checks it against the parameter it fills.
[[nodiscard]] AlVal xa_gtyp_chk_apply_lit_claims(auto hn, auto es, auto ps, auto env, auto state, auto dyn) {
  if (al_is_null(es) || al_is_null(ps)) {
    return dyn;
  } else {
    const auto er = xa_gtyp_eval(al_head(es), env, nullptr, state, dyn);
    return xa_gtyp_chk_apply_lit_claims(
      hn,
      al_tail(es),
      al_tail(ps),
      env,
      state,
      xa_gtyp_chk_claim_arg(hn, al_head(er), al_head(ps), state, al_tail(er))
    );
  }
}

/// Checks every possible spread-list element type in `ets` (nil when unknown) against every parameter in `ps`.
[[nodiscard]] AlVal xa_gtyp_chk_apply_same_claims(auto hn, auto ets, auto ps, auto state, auto dyn) {
  if (al_is_null(ps)) {
    return dyn;
  } else {
    return xa_gtyp_chk_apply_same_claims(
      hn,
      ets,
      al_tail(ps),
      state,
      xa_gtyp_chk_apply_each_claim(hn, ets, al_head(ps), state, dyn)
    );
  }
}

/// Checks the possible types `ets` (nil when unknown) of the value builtin `hn` passes to a parameter of type `tk`, as
/// a direct call checks its argument. A parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), or under
/// `--strict-types` carrying a typed `(pid M)` protocol (`xa-gtyp-type-has-typed-pid-p`, including through generic
/// struct/ADT fields) or a `fn` type (`xa-gtyp-type-has-fn-p`), is unified with each of them and raises the direct
/// call's type error on a mismatch, and so is every one of them that owes a negative effect obligation
/// (`xa-gtyp-eff-claim-neg-p`). Any other value is unified with the parameter in turn (`xa-gtyp-apply-soft-loop`),
/// so its open variables, such as the `A` of `(def (id A) ((x A)) -> A x)`, are bound to the types they receive:
/// `(apply id (list r))` then types as `r` does, never as an open variable a later use could claim as `(Router !pure)`.
[[nodiscard]] AlVal xa_gtyp_chk_apply_each_claim(auto hn, auto ets, auto tk, auto state, auto dyn) {
  [[maybe_unused]] const auto _bs = xa_gtyp_chk_apply_sinks(hn, ets, tk, state, dyn);
  const auto sp = al_at_c<10>(state);
  if (al_truthy(xa_gtyp_eff_claim_p(al_list(tk), al_head(dyn), int64_t{0})) ||
    al_truthy(xa_gtyp_type_has_nt_p(tk, al_at_c<3>(state), al_head(dyn))) ||
    (al_truthy(sp) &&
      (al_truthy(xa_gtyp_type_has_typed_pid_p(tk, al_head(dyn))) ||
        al_truthy(xa_gtyp_type_has_fn_p(tk, al_head(dyn)))))) {
    return xa_gtyp_chk_apply_hard_loop(hn, ets, tk, state, dyn);
  } else {
    const auto neg = xa_gtyp_apply_neg_ets(ets, al_head(dyn), true, nullptr);
    const auto dyn1 = al_if(al_is_null(neg), [&]() { return dyn; }, [&]() { return xa_gtyp_chk_apply_hard_loop(hn, neg, tk, state, dyn); });
    const auto rest = al_if(al_is_null(neg), [&]() { return ets; }, [&]() { return xa_gtyp_apply_neg_ets(ets, al_head(dyn), nullptr, nullptr); });
    return xa_gtyp_apply_soft_loop(rest, tk, dyn1, dyn1, sp);
  }
}

/// The members of `ets` that owe a negative effect obligation (`want` t) or that owe none (`want` nil), in order.
[[nodiscard]] AlVal xa_gtyp_apply_neg_ets(auto ets, auto subst, auto want, auto acc) {
  if (al_is_null(ets)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_apply_neg_ets(
      al_tail(ets),
      subst,
      want,
      al_if(al_eq((!(al_truthy(xa_gtyp_eff_claim_neg_p(al_head(ets), subst)))), (!al_truthy(want))), [&]() { return al_cons(al_head(ets), acc); }, [&]() { return acc; })
    );
  }
}

/// Rejects a value of `ets` that builtin `hn` would pass into a bottom slot of the parameter type `tk`
/// (`xa-gtyp-chk-bot-sinks`); returns nil when none does.
[[nodiscard]] AlVal xa_gtyp_chk_apply_sinks(auto hn, auto ets, auto tk, auto state, auto dyn) {
  if (al_is_null(ets)) {
    return nullptr;
  } else {
    [[maybe_unused]] const auto _bs = xa_gtyp_chk_bot_sinks(hn, al_list(al_head(ets)), al_list(tk), state, dyn);
    return xa_gtyp_chk_apply_sinks(hn, al_tail(ets), tk, state, dyn);
  }
}

/// Worker of `xa-gtyp-chk-apply-each-claim` for a claiming, newtype, strict typed-pid, or strict function parameter `tk`.
[[nodiscard]] AlVal xa_gtyp_chk_apply_hard_loop(auto hn, auto ets, auto tk, auto state, auto dyn) {
  if (al_is_null(ets)) {
    return dyn;
  } else {
    const auto ta = al_head(ets);
    if (al_is_null(ta) &&
      al_truthy(al_at_c<10>(state)) &&
      (al_truthy(xa_gtyp_type_has_typed_pid_p(tk, al_head(dyn))) ||
        al_truthy(xa_gtyp_type_has_fn_p(tk, al_head(dyn))) ||
        al_truthy(xa_gtyp_type_has_nt_p(tk, al_at_c<3>(state), al_head(dyn))))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(tk, al_head(dyn), nullptr), ", got any"))))))));
    } else {
      return xa_gtyp_chk_apply_hard_loop(
        hn,
        al_tail(ets),
        tk,
        state,
        xa_gtyp_chk_arg_pairs(hn, al_list(ta), al_list(tk), state, dyn)
      );
    }
  }
}

/// Worker of `xa-gtyp-chk-apply-each-claim` for a non-claiming parameter type `tk`: unifies it with each of `ets` in
/// turn. Under `--strict-types`, an unknown (`nil`) or mismatching argument drops bindings made since `dyn0` and binds
/// open variables of `tk` to fresh unforgeable opaque rigid types (`xa-gtyp-absorb-opaque-deep`) so `apply` never erases
/// a generic or heterogeneous argument's protocol to `any`; in gradual mode, open variables absorb gradual `any`.
[[nodiscard]] AlVal xa_gtyp_apply_soft_loop(auto ets, auto tk, auto dyn0, auto dyn, auto strict_p) {
  if (al_is_null(ets)) {
    return dyn;
  } else if (al_truthy(strict_p) && al_is_null(al_head(ets))) {
    return xa_gtyp_absorb_opaque_deep(tk, al_cons(al_head(dyn0), al_tail(dyn)));
  } else {
    const auto ur = xa_gtyp_compat_one(al_head(ets), tk, dyn);
    if (al_truthy(al_head(ur))) {
      return xa_gtyp_apply_soft_loop(al_tail(ets), tk, dyn0, al_tail(ur), strict_p);
    } else if (al_truthy(strict_p)) {
      return xa_gtyp_absorb_opaque_deep(tk, al_cons(al_head(dyn0), al_tail(dyn)));
    } else {
      return al_cons(xa_gtyp_absorb_unk_deep(tk, al_head(dyn0)), al_tail(dyn));
    }
  }
}

