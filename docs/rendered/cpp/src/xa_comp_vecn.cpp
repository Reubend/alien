// [Alien pure view (cpp) | 77 fns, 0 structs | 0 effectful]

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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_vecn_sym_suffix_p(auto suf);
[[nodiscard]] AlVal xa_vecn_int_lit_p(auto n);
[[nodiscard]] AlVal xa_vecn_check_len(auto pr, auto typ);
[[nodiscard]] AlVal xa_vecn_roles_push_args(auto xs, auto rem);
[[nodiscard]] AlVal xa_gtyp_vec_lit_len(auto t0);
[[nodiscard]] AlVal xa_gtyp_packed_kind_or_nil(auto k);
[[nodiscard]] AlVal xa_gtyp_eval_packed_vecn_ext(auto hn, auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_vecn_len_guard_opt(auto psym, auto popt, auto peers);

/// Recognizes the five packed length-indexed vector constructors, whose element type is fixed by the kind
/// itself so `(f64-vec N)` takes only the compile-time length.
[[nodiscard]] AlVal xa_vecn_packed_kind_p(auto s) {
  return (al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Upper bound on a compile-time vector length index; it keeps `(vec T N)` lengths inside the fixnum range
/// every static length computation (index bounds, descriptor strings) assumes.
[[nodiscard]] AlVal xa_vecn_max_len() {
  return int64_t{1048576};
}

/// Tests whether `n` is a usable compile-time vector length literal (a non-negative fixnum within the budget).
[[nodiscard]] AlVal xa_vecn_len_ok_p(auto n) {
  return (al_is_int(n) && al_is_null(al_is_f64(n)) && (n >= int64_t{0}) && (n <= xa_vecn_max_len()));
}

/// Element type term of a packed length-indexed vector kind (`f64`-valued vs `i64`-valued lanes).
[[nodiscard]] AlVal xa_vecn_packed_elem(auto kind) {
  if (al_equal(kind, "f64-vec") || al_equal(kind, "f32-vec")) {
    return "f64";
  } else {
    return "i64";
  }
}

/// Runtime descriptor prefix of a length-indexed vector kind, the locked `xa-norm-type` contract shared with
/// the AIR lowering and evaluator guards (`(f64-vec 16)` -> `"f64vn:16"`).
[[nodiscard]] AlVal xa_vecn_desc_pfx(auto kind) {
  if (al_equal(kind, "vec")) {
    return "vecn:";
  } else if (al_equal(kind, "f64-vec")) {
    return "f64vn:";
  } else if (al_equal(kind, "i64-vec")) {
    return "i64vn:";
  } else if (al_equal(kind, "f32-vec")) {
    return "f32vn:";
  } else if (al_equal(kind, "i32-vec")) {
    return "i32vn:";
  } else {
    return "u8vn:";
  }
}

/// Builds the runtime descriptor string of a length-indexed vector type. A literal length prints as its
/// decimal count and a Wave-T12 symbolic length as the `"#name"` suffix `xa-vecn-sym-suffix` produced.
[[nodiscard]] AlVal xa_vecn_desc(auto kind, auto n) {
  return al_cat(xa_vecn_desc_pfx(kind), al_str(n));
}

/// Recovers the vector kind of a length-indexed runtime descriptor string, or `nil` for any other type code.
[[nodiscard]] AlVal xa_typ_vecn_kind(auto tp) {
  if (al_is_null(al_is_str(tp)) || (al_len(tp) < int64_t{6})) {
    return nullptr;
  } else if (al_equal(al_sub(tp, int64_t{0}, int64_t{5}), "vecn:")) {
    return "vec";
  } else if (al_equal(al_sub(tp, int64_t{0}, int64_t{6}), "f64vn:")) {
    return "f64-vec";
  } else if (al_equal(al_sub(tp, int64_t{0}, int64_t{6}), "i64vn:")) {
    return "i64-vec";
  } else if (al_equal(al_sub(tp, int64_t{0}, int64_t{6}), "f32vn:")) {
    return "f32-vec";
  } else if (al_equal(al_sub(tp, int64_t{0}, int64_t{6}), "i32vn:")) {
    return "i32-vec";
  } else if (al_equal(al_sub(tp, int64_t{0}, int64_t{5}), "u8vn:")) {
    return "u8-vec";
  } else {
    return nullptr;
  }
}

/// Tests whether a runtime descriptor string is length-indexed.
[[nodiscard]] AlVal xa_typ_is_vecn_p(auto tp) {
  return (!al_is_null(xa_typ_vecn_kind(tp)));
}

/// Length suffix of a length-indexed runtime descriptor string (the text after the kind prefix), or `nil`.
[[nodiscard]] AlVal xa_vecn_desc_suffix(auto tp) {
  const auto k = xa_typ_vecn_kind(tp);
  if (al_is_null(k)) {
    return nullptr;
  } else {
    return al_sub(tp, al_len(xa_vecn_desc_pfx(k)), al_len(tp));
  }
}

/// Parses the LITERAL declared length out of a length-indexed runtime descriptor string. A Wave-T12
/// symbolic length has no statically known count, so it reads as `nil` rather than a bogus zero.
[[nodiscard]] AlVal xa_typ_vecn_len(auto tp) {
  const auto suf = xa_vecn_desc_suffix(tp);
  if (al_is_null(suf)) {
    return nullptr;
  } else if (al_truthy(xa_vecn_sym_suffix_p(suf))) {
    return nullptr;
  } else {
    return xa_parse_uint_str(suf, int64_t{0}, int64_t{0});
  }
}

/// Byte code of the marker that opens a symbolic length suffix, chosen because `#` can never begin the
/// decimal count a Wave-T9B literal descriptor carries.
[[nodiscard]] AlVal xa_vecn_sym_mark() {
  return int64_t{35};
}

/// Encodes a declared length parameter name as the descriptor suffix `"#name"`.
[[nodiscard]] AlVal xa_vecn_sym_suffix(auto nm) {
  return al_cat("#", nm);
}

/// Tests whether a descriptor length suffix names a generic parameter rather than a literal count.
[[nodiscard]] AlVal xa_vecn_sym_suffix_p(auto suf) {
  return (al_is_str(suf) &&
    (al_len(suf) > int64_t{1}) &&
    al_equal(al_at_c<0>(suf), xa_vecn_sym_mark()));
}

/// Name of the symbolic length carried by a runtime descriptor string, or `nil` when its length is literal
/// or the string is not a length-indexed descriptor at all.
[[nodiscard]] AlVal xa_vecn_desc_sym_name(auto tp) {
  const auto suf = xa_vecn_desc_suffix(tp);
  if (al_truthy(xa_vecn_sym_suffix_p(suf)) && (!al_truthy(xa_vlin_desc_suffix_p(suf)))) {
    return al_sub(suf, int64_t{1}, al_len(suf));
  } else {
    return nullptr;
  }
}

/// Lowercased name of a symbolic length type argument, or `nil` when the argument cannot name one: an
/// effect token, a reserved built-in type name and a numeric type name all stay out of the length slot.
[[nodiscard]] AlVal xa_vecn_len_sym_name(auto x) {
  if (al_is_null(al_is_sym(x))) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(x));
    if (al_equal(al_len(s), int64_t{0})) {
      return nullptr;
    } else if (al_equal(al_at_c<0>(s), int64_t{33})) {
      return nullptr;
    } else if (al_truthy(xa_builtin_type_name_p(s))) {
      return nullptr;
    } else if (al_truthy(xa_numeric_type_name_p(s))) {
      return nullptr;
    } else {
      return s;
    }
  }
}

/// Tests whether a parsed length argument is a symbolic parameter rather than an integer literal.
[[nodiscard]] AlVal xa_vecn_len_sym_p(auto x) {
  return (!al_is_null(xa_vecn_len_sym_name(x)));
}

/// Tests whether a type argument may sit in a vector length slot at all, the shape test `xa-vecn-parse`
/// applies before any declaration lookup: an integer literal, or a plausible parameter name.
[[nodiscard]] AlVal xa_vecn_len_arg_p(auto x) {
  return al_or(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_or(xa_vecn_int_lit_p(x), [&]() -> AlVal { return xa_vecn_len_sym_p(x); });
    }
  );
}

/// Reports whether a symbolic length name is declared, by the enclosing header's own type parameters or
/// (where the caller admits them) by any generic declaration in scope.
[[nodiscard]] AlVal xa_vecn_len_declared_p(auto nm, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  return (((!al_is_null(tpset)) && (!(al_is_null(xa_sb_has_p(nm, tpset))))) ||
    ((!al_is_null(allow_alltp)) && (!(al_is_null(xa_all_tparams_has_p(nm, stbl, isstypes))))));
}

/// Acceptance test for a length argument in the syntactic type-expression validator: a literal inside the
/// budget, or a symbolic name the enclosing signature declared.
[[nodiscard]] AlVal xa_vecn_len_arg_ok_p(auto raw, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  const auto nm = xa_vecn_len_sym_name(raw);
  if (al_is_pair(raw)) {
    return (!(al_is_null(xa_vlin_norm_len(raw, al_list(al_sym("vec"), raw), stbl, isstypes, tpset, allow_alltp))));
  } else if (al_is_null(nm)) {
    return xa_vecn_len_ok_p(raw);
  } else {
    return xa_vecn_len_declared_p(nm, stbl, isstypes, tpset, allow_alltp);
  }
}

/// Validated length of a parsed length-indexed vector type: a literal stays its own count and a declared
/// parameter becomes its `"#name"` suffix. An undeclared name is the Wave-T12 compile-time rejection, named
/// so the fix (adding it to the generic header) is obvious.
[[nodiscard]] AlVal xa_vecn_norm_len(auto pr, auto typ, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  const auto nm = xa_vecn_len_sym_name(al_nth(int64_t{2}, pr));
  if (al_is_pair(al_nth(int64_t{2}, pr))) {
    return xa_vlin_norm_len(al_nth(int64_t{2}, pr), typ, stbl, isstypes, tpset, allow_alltp);
  } else if (al_is_null(nm)) {
    return xa_vecn_check_len(pr, typ);
  } else if (al_truthy(xa_vecn_len_declared_p(nm, stbl, isstypes, tpset, allow_alltp))) {
    return xa_vecn_sym_suffix(nm);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: undeclared length parameter ", al_cat(al_str(al_nth(int64_t{2}, pr)), al_cat(" in ", al_cat(al_format_sexp(typ), "; declare it in the generic header, as (def (f N) ((v (f64-vec N))) ...)"))))));
  }
}

/// Tests whether a type argument is an integer literal, the only shape that turns `(vec T x)` into a
/// length-indexed vector instead of the historical wrong-arity diagnostic.
[[nodiscard]] AlVal xa_vecn_int_lit_p(auto n) {
  return (al_is_int(n) && al_is_null(al_is_f64(n)));
}

/// Recognizes a length-indexed vector type expression (`(vec T N)`, `(!vec T N)`, `(f64-vec N)`, `(!u8-vec N)`),
/// returning `(kind elem-raw raw-N)` with the length argument still unvalidated, else `nil`. `raw-N` is an
/// integer literal or, since Wave-T12, a symbolic length parameter name.
[[nodiscard]] AlVal xa_vecn_parse(auto typ) {
  if (al_is_null(al_is_pair(typ)) ||
    al_is_null(al_is_sym(al_head(typ))) ||
    al_is_null(xa_asm_proper_list_p(typ))) {
    return nullptr;
  } else {
    const auto raw = al_string_downcase(al_str(al_head(typ)));
    const auto kind = [&]() -> AlVal {
      if ((al_len(raw) > int64_t{1}) &&
        (al_equal(al_at_c<0>(raw), int64_t{33}) || al_truthy(xa_bor_head_p(raw)))) {
        return al_sub(raw, int64_t{1}, al_len(raw));
      } else {
        return raw;
      }
    }();
    const auto args = al_tail(typ);
    const auto argc = xa_list_len(args);
    if (al_equal(kind, "vec") &&
      al_equal(argc, int64_t{2}) &&
      al_truthy(xa_vecn_len_arg_p(al_nth(int64_t{1}, args)))) {
      return al_list(kind, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args));
    } else if (al_truthy(xa_vecn_packed_kind_p(kind)) &&
      al_equal(argc, int64_t{1}) &&
      al_truthy(xa_vecn_len_arg_p(al_nth(int64_t{0}, args)))) {
      return al_list(kind, nullptr, al_nth(int64_t{0}, args));
    } else {
      return nullptr;
    }
  }
}

/// Validates the length argument of a parsed length-indexed vector type, raising a compile-time error for a
/// negative or over-budget `N`.
[[nodiscard]] AlVal xa_vecn_check_len(auto pr, [[maybe_unused]] auto typ) {
  const auto n = al_nth(int64_t{2}, pr);
  if (al_truthy(xa_vecn_len_ok_p(n))) {
    return n;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(al_nth(int64_t{0}, pr), al_cat(" length must be a non-negative integer literal <= 1048576, got ", al_str(al_nth(int64_t{2}, pr)))))));
  }
}

/// Pushes the type arguments of one type expression onto the role-scan worklist, tagging the length slot of
/// a length-indexed vector so one walk separates length names from value-type names. A `(fn ...)` type's
/// first argument is a LIST OF TYPES rather than a constructor application, so its elements are pushed one
/// by one; any other headless list is pushed element-wise for the same reason.
[[nodiscard]] AlVal xa_vecn_roles_push(auto typ, auto rem) {
  const auto pr = xa_vecn_parse(typ);
  if (!al_is_null(pr)) {
    const auto l = al_nth(int64_t{2}, pr);
    const auto rem1 = al_if(al_is_pair(l), [&]() { return xa_vlin_role_items(al_nth(int64_t{1}, xa_vlin_parse_data(l, nullptr)), rem); }, [&]() { return al_cons(al_cons(l, true), rem); });
    if (al_is_null(al_nth(int64_t{1}, pr))) {
      return rem1;
    } else {
      return al_cons(al_cons(al_nth(int64_t{1}, pr), nullptr), rem1);
    }
  } else if (al_is_null(al_and(al_is_pair(typ), [&]() -> AlVal { return xa_asm_proper_list_p(typ); }))) {
    return rem;
  } else if (al_truthy(xa_rec_type_p(typ))) {
    return xa_rec_roles_push(al_tail(typ), rem);
  } else if (al_is_sym(al_head(typ)) &&
    al_equal(al_string_downcase(al_str(al_head(typ))), "fn") &&
    al_is_pair(al_tail(typ))) {
    return xa_vecn_roles_push_args(
      xa_nth_safe(int64_t{1}, typ),
      xa_vecn_roles_push_args(al_tail(al_tail(typ)), rem)
    );
  } else if (al_is_sym(al_head(typ))) {
    return xa_vecn_roles_push_args(al_tail(typ), rem);
  } else {
    return xa_vecn_roles_push_args(typ, rem);
  }
}

/// Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
[[nodiscard]] AlVal xa_vecn_roles_push_args(auto xs, auto rem) {
  if (al_is_null(al_is_pair(xs))) {
    return rem;
  } else {
    return xa_vecn_roles_push_args(al_tail(xs), al_cons(al_cons(al_head(xs), nullptr), rem));
  }
}

/// Explicit-stack walk over a signature's type expressions collecting, into two sets, the declared parameter
/// names used as vector lengths and those used as ordinary value types. Returns `(lens . vals)`.
[[nodiscard]] AlVal xa_vecn_roles_loop(auto stk, auto tpset, auto lens, auto vals) {
  if (al_is_null(stk)) {
    return al_cons(lens, vals);
  } else {
    const auto it = al_head(stk);
    const auto typ = al_head(it);
    const auto islen = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_eq(islen, al_sym("row")) && al_is_sym(typ)) {
      const auto s = al_string_downcase(al_str(typ));
      return xa_vecn_roles_loop(
        rem,
        tpset,
        al_if(al_truthy(xa_sb_has_p(s, tpset)), [&]() { return xa_avl_put(al_cat(" row:", s), true, lens); }, [&]() { return lens; }),
        vals
      );
    } else if (al_truthy(islen) && al_is_sym(typ)) {
      const auto nm = xa_vecn_len_sym_name(typ);
      if ((!al_is_null(nm)) && (!(al_is_null(xa_sb_has_p(nm, tpset))))) {
        return xa_vecn_roles_loop(rem, tpset, xa_avl_put(nm, true, lens), vals);
      } else {
        return xa_vecn_roles_loop(rem, tpset, lens, vals);
      }
    } else if (al_is_sym(typ)) {
      const auto s = al_string_downcase(al_str(typ));
      if (!(al_is_null(xa_sb_has_p(s, tpset)))) {
        return xa_vecn_roles_loop(rem, tpset, lens, xa_avl_put(s, true, vals));
      } else {
        return xa_vecn_roles_loop(rem, tpset, lens, vals);
      }
    } else if (al_is_pair(typ) && al_truthy(xa_asm_proper_list_p(typ))) {
      return xa_vecn_roles_loop(xa_vecn_roles_push(typ, rem), tpset, lens, vals);
    } else {
      return xa_vecn_roles_loop(rem, tpset, lens, vals);
    }
  }
}

/// Names the first parameter that plays both roles in one signature, or `nil` when none does.
[[nodiscard]] AlVal xa_vecn_roles_clash(auto names, auto vals) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (!(al_is_null(xa_sb_has_p(al_head(names), vals)))) {
    return al_head(names);
  } else {
    return xa_vecn_roles_clash(al_tail(names), vals);
  }
}

/// Collects the declared type annotations of a `def` parameter list, skipping untyped parameters.
[[nodiscard]] AlVal xa_vecn_sig_param_types(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_asm_proper_list_p(al_head(ps))) &&
    (xa_list_len(al_head(ps)) >= int64_t{2})) {
    return xa_vecn_sig_param_types(
      al_tail(ps),
      al_cons(al_cons(al_nth(int64_t{1}, al_head(ps)), nullptr), acc)
    );
  } else {
    return xa_vecn_sig_param_types(al_tail(ps), acc);
  }
}

/// Collects the `-> RetType` annotations written in a `def` body so the return type joins the role scan.
[[nodiscard]] AlVal xa_vecn_sig_ret_types(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_sym(al_head(xs)) && al_equal(al_str(al_head(xs)), "->") && al_is_pair(al_tail(xs))) {
    return xa_vecn_sig_ret_types(
      al_tail(al_tail(xs)),
      al_cons(al_cons(al_nth(int64_t{1}, xs), nullptr), acc)
    );
  } else {
    return xa_vecn_sig_ret_types(al_tail(xs), acc);
  }
}

/// Rejects a generic signature that uses one declared parameter as BOTH a value type variable and a vector
/// length variable: no instantiation could satisfy both roles, so the header is a mistake rather than a
/// polymorphic signature. `hi` is the `xa-parse-fn-hdr` record and `args` the whole `def` tail.
[[nodiscard]] AlVal xa_vecn_chk_sig_roles(auto hi, auto args) {
  const auto tps = al_nth(int64_t{2}, hi);
  if (al_is_null(tps)) {
    return true;
  } else {
    const auto tpset = xa_str_list_to_avl(tps, nullptr);
    const auto stk = xa_vecn_sig_ret_types(
      al_tail(al_tail(args)),
      xa_vecn_sig_param_types(al_nth(int64_t{1}, args), nullptr)
    );
    const auto rr = xa_vecn_roles_loop(stk, tpset, nullptr, nullptr);
    const auto bad = xa_vecn_roles_clash(xa_avl_keys_stk(al_list(al_head(rr)), nullptr), al_tail(rr));
    [[maybe_unused]] const auto _rw = xa_rec_chk_row_roles(
      xa_avl_keys_stk(al_list(al_head(rr)), nullptr),
      al_head(rr),
      al_tail(rr),
      al_nth(int64_t{0}, hi)
    );
    if (al_is_null(bad)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_nth(int64_t{0}, hi), al_cat(": parameter ", al_cat(bad, " is used both as a vector length and as a value type; use two separate parameters"))))));
    }
  }
}

/// Recognizes the generic-unifier term of a length-indexed vector, `("vn" kind elem N)`.
[[nodiscard]] AlVal xa_gtyp_vn_p(auto tp) {
  return (al_is_pair(tp) && al_equal(al_head(tp), "vn"));
}

/// Constructs the generic-unifier term of a length-indexed vector type.
[[nodiscard]] AlVal xa_gtyp_mk_vn(auto kind, auto elem, auto n) {
  return al_list("vn", kind, elem, n);
}

/// Constructs a length-indexed vector term keeping the `'inf` marker of an INFERRED length (a `*-make`
/// call), which constant-index bounds rejection must not treat as a programmer-declared length.
[[nodiscard]] AlVal xa_gtyp_mk_vn_k(auto kind, auto elem, auto n, auto inf) {
  if (al_is_null(inf)) {
    return al_list("vn", kind, elem, n);
  } else {
    return al_list("vn", kind, elem, n, inf);
  }
}

/// Tests whether a length-indexed vector term's length was inferred from a constructor rather than declared.
[[nodiscard]] AlVal xa_gtyp_vn_inferred_p(auto tp) {
  return (!(al_is_null(xa_nth_safe(int64_t{4}, tp))));
}

/// Recognizes the FLEXIBLE length term a call site instantiates a generic length parameter to; it is an
/// ordinary unification variable, so one substitution carries both value-type and length bindings.
[[nodiscard]] AlVal xa_vecn_len_var_p(auto l) {
  return (al_is_pair(l) && al_equal(al_head(l), "uv"));
}

/// Recognizes the RIGID length term a generic body checks its own length slots against (a skolemized `N`).
[[nodiscard]] AlVal xa_vecn_len_rigid_p(auto l) {
  return (al_is_pair(l) && al_equal(al_head(l), "tp"));
}

/// Follows flexible variables inside any length slot (atomic or compound `"lin"`), collapsing
/// resolved sums to their canonical form or `nil` on budget overflow.
[[nodiscard]] AlVal xa_vecn_deref_len(auto l, auto subst) {
  return xa_vlu_deref_len(l, subst);
}

/// Human-readable spelling of a length slot for a diagnostic: counts print as themselves,
/// parameters by name, and compound linear lengths in user-facing grammar form.
[[nodiscard]] AlVal xa_vecn_fmt_len(auto l, auto subst) {
  return xa_vlu_fmt_len(l, subst);
}

/// Resolves a length slot for a reported or stored type: bound variables collapse to their count,
/// rigid parameter, or canonical linear slot; budget overflow or unknown `any` returns `nil` to widen.
[[nodiscard]] AlVal xa_vecn_resolve_len(auto l, auto subst) {
  return xa_vecn_deref_len(l, subst);
}

/// Binds a flexible length variable to `val` in the substitution, the one write length unification makes.
[[nodiscard]] AlVal xa_vecn_bind_len(auto l, auto val, auto subst) {
  return xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, l)), val, subst);
}

/// Unifies two length slots: equal canonical slots pass, any compound `"lin"` slot records an equation
/// in the active call length transaction instead of solving greedily, and atomic flexible variables
/// bind as in Wave-T12. Returns `(ok . subst)`.
[[nodiscard]] AlVal xa_vecn_unify_len(auto l1, auto l2, auto subst) {
  const auto d1 = xa_vecn_deref_len(l1, subst);
  const auto d2 = xa_vecn_deref_len(l2, subst);
  if (al_is_null(d1) || al_is_null(d2)) {
    return al_cons(nullptr, subst);
  } else if (al_equal(d1, d2)) {
    return al_cons(true, subst);
  } else if (al_truthy(xa_vlin_p(l1)) ||
    al_truthy(xa_vlin_p(l2)) ||
    al_truthy(xa_vlin_p(d1)) ||
    al_truthy(xa_vlin_p(d2)) ||
    (al_truthy(subst) &&
      (!(al_is_null(al_get(subst, " ?vlrec")))) &&
      (al_truthy(xa_vecn_len_var_p(d1)) || al_truthy(xa_vecn_len_var_p(d2))))) {
    if (al_truthy(subst) && (!(al_is_null(al_get(subst, " ?vltx"))))) {
      return al_cons(true, xa_vlu_tx_add(d1, d2, subst));
    } else {
      return al_cons(nullptr, subst);
    }
  } else if (al_truthy(xa_vecn_len_var_p(d1))) {
    return al_cons(true, xa_vecn_bind_len(d1, d2, subst));
  } else if (al_truthy(xa_vecn_len_var_p(d2))) {
    return al_cons(true, xa_vecn_bind_len(d2, d1, subst));
  } else {
    return al_cons(nullptr, subst);
  }
}

/// Diagnostic for a rejected length pairing, naming the parameter or compound expression when one
/// side is symbolic/linear and the two concrete counts otherwise.
[[nodiscard]] AlVal xa_vecn_len_mismatch_msg(auto l1, auto l2, auto subst) {
  const auto d1 = xa_vecn_deref_len(l1, subst);
  const auto d2 = xa_vecn_deref_len(l2, subst);
  if (al_truthy(xa_vecn_len_rigid_p(d1)) ||
    al_truthy(xa_vecn_len_rigid_p(d2)) ||
    al_truthy(xa_vlin_p(d1)) ||
    al_truthy(xa_vlin_p(d2))) {
    return al_cat("length mismatch: ", al_cat(xa_vecn_fmt_len(d2, subst), al_cat(" vs ", xa_vecn_fmt_len(d1, subst))));
  } else {
    return al_cat("vector length mismatch: expected ", al_cat(xa_vecn_fmt_len(d2, subst), al_cat(", got ", xa_vecn_fmt_len(d1, subst))));
  }
}

/// Extra clause appended to an argument type error when both sides are the same vector kind and only their
/// lengths disagree, naming the two lengths (declared parameters by name) so the cause reads as the length
/// rather than the element type. Empty for every other pairing.
[[nodiscard]] AlVal xa_vecn_arg_len_note(auto da, auto dk, auto subst) {
  if (al_truthy(xa_gtyp_vn_p(da)) &&
    al_truthy(xa_gtyp_vn_p(dk)) &&
    al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, dk)) &&
    al_is_null(al_head(xa_vecn_unify_len(al_nth(int64_t{3}, da), al_nth(int64_t{3}, dk), subst)))) {
    return al_cat("; ", xa_vecn_len_mismatch_msg(al_nth(int64_t{3}, da), al_nth(int64_t{3}, dk), subst));
  } else {
    return "";
  }
}

/// Unifies a length-indexed vector term against its partner, enforcing the one-way widening of the feature:
/// `(vec T N)` flows into `(vec T)` / `vec` / an N-element tuple (and a packed `(f64-vec N)` into `f64-vec`),
/// an exactly N-element vector literal flows into `(vec T N)`, and every other pairing (reverse widening or a
/// mismatched length) is rejected so a length index is never invented or silently dropped. Wave-T12 routes
/// the length slots through `xa-vecn-unify-len`, so a symbolic `N` unifies instead of comparing literally.
[[nodiscard]] AlVal xa_gtyp_unify_vn(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_truthy(xa_gtyp_vn_p(t1)) && al_truthy(xa_gtyp_vn_p(t2))) {
    if (al_is_null(al_equal(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2)))) {
      return al_cons(nullptr, subst);
    } else {
      const auto lr = xa_vecn_unify_len(al_nth(int64_t{3}, t1), al_nth(int64_t{3}, t2), subst);
      if (al_is_null(al_head(lr))) {
        return al_cons(nullptr, subst);
      } else if (al_truthy(xa_gtyp_cov_arg_ok_p(al_nth(int64_t{2}, t1), al_nth(int64_t{2}, t2), al_tail(lr)))) {
        return xa_gtyp_unify_loop_n(
          al_cons(al_cons(al_nth(int64_t{2}, t1), al_nth(int64_t{2}, t2)), rem),
          al_tail(lr),
          n
        );
      } else {
        return al_cons(nullptr, al_tail(lr));
      }
    }
  } else if (al_truthy(xa_gtyp_vn_p(t1))) {
    if (al_equal(t2, al_nth(int64_t{1}, t1))) {
      if (al_is_null(xa_gtyp_eff_claim_neg_p(al_nth(int64_t{2}, t1), subst))) {
        return xa_gtyp_unify_loop_n(rem, subst, n);
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_equal(al_nth(int64_t{1}, t1), "vec") &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "g") &&
      al_equal(al_nth(int64_t{1}, t2), "vec") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t2)), int64_t{1})) {
      if (al_truthy(xa_gtyp_cov_arg_ok_p(al_nth(int64_t{2}, t1), al_head(al_nth(int64_t{2}, t2)), subst))) {
        return xa_gtyp_unify_loop_n(
          al_cons(al_cons(al_nth(int64_t{2}, t1), al_head(al_nth(int64_t{2}, t2))), rem),
          subst,
          n
        );
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_equal(al_nth(int64_t{1}, t1), "vec") &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "g") &&
      al_equal(al_nth(int64_t{1}, t2), "tuple") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t2)), xa_vecn_deref_len(al_nth(int64_t{3}, t1), subst))) {
      return xa_gtyp_unify_loop_n(
        xa_trdyn_push_ms(al_nth(int64_t{2}, t1), al_nth(int64_t{2}, t2), rem),
        subst,
        n
      );
    } else {
      return al_cons(nullptr, subst);
    }
  } else if (al_is_null(al_equal(al_nth(int64_t{1}, t2), "vec"))) {
    return al_cons(nullptr, subst);
  } else if (al_is_pair(t1) &&
    al_equal(al_head(t1), "h") &&
    al_equal(al_nth(int64_t{1}, t1), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{2}, t1))) {
    const auto lr = xa_vecn_unify_len(
      xa_list_len(xa_nth_safe(int64_t{2}, t1)),
      al_nth(int64_t{3}, t2),
      subst
    );
    if (al_truthy(al_head(lr))) {
      return xa_gtyp_unify_loop_n(
        xa_air_opt_kd_add_ref_aliases(xa_nth_safe(int64_t{2}, t1), al_nth(int64_t{2}, t2), rem),
        al_tail(lr),
        n
      );
    } else {
      return al_cons(nullptr, subst);
    }
  } else if (al_is_pair(t1) && al_equal(al_head(t1), "g") && al_equal(al_nth(int64_t{1}, t1), "tuple")) {
    const auto lr = xa_vecn_unify_len(xa_list_len(al_nth(int64_t{2}, t1)), al_nth(int64_t{3}, t2), subst);
    if (al_truthy(al_head(lr))) {
      return xa_gtyp_unify_loop_n(
        xa_air_opt_kd_add_ref_aliases(al_nth(int64_t{2}, t1), al_nth(int64_t{2}, t2), rem),
        al_tail(lr),
        n
      );
    } else {
      return al_cons(nullptr, subst);
    }
  } else if (al_is_pair(t1) &&
    al_equal(al_head(t1), "g") &&
    al_equal(al_nth(int64_t{1}, t1), "vec") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t1)), int64_t{1}) &&
    (!al_is_null(xa_gtyp_vec_lit_len(t1)))) {
    const auto lr = xa_vecn_unify_len(xa_gtyp_vec_lit_len(t1), al_nth(int64_t{3}, t2), subst);
    if (al_is_null(al_head(lr))) {
      return al_cons(nullptr, subst);
    } else if (al_truthy(xa_gtyp_cov_arg_ok_p(
      al_head(al_nth(int64_t{2}, t1)),
      al_nth(int64_t{2}, t2),
      al_tail(lr)
    ))) {
      return xa_gtyp_unify_loop_n(
        al_cons(al_cons(al_head(al_nth(int64_t{2}, t1)), al_nth(int64_t{2}, t2)), rem),
        al_tail(lr),
        n
      );
    } else {
      return al_cons(nullptr, al_tail(lr));
    }
  } else {
    return al_cons(nullptr, subst);
  }
}

/// Statically known element count of an inferred `(vec ...)` literal term (`'empty` marks the zero-element
/// literal), or `nil` when the term carries no literal element list.
[[nodiscard]] AlVal xa_gtyp_vec_lit_len(auto t0) {
  const auto lits = xa_nth_safe(int64_t{3}, t0);
  if (al_is_pair(lits)) {
    return xa_list_len(lits);
  } else if (al_eq(lits, al_sym("empty"))) {
    return int64_t{0};
  } else {
    return nullptr;
  }
}

/// Constant index of an indexing call on a DECLARED length-indexed vector; a length merely inferred from a
/// `*-make` call yields `nil` so such a call keeps the runtime trap its `xa-try` callers expect.
[[nodiscard]] AlVal xa_gtyp_vecn_decl_idx(auto t0, auto args_orig) {
  if (al_truthy(xa_gtyp_vn_inferred_p(t0))) {
    return nullptr;
  } else {
    return al_nth(int64_t{1}, args_orig);
  }
}

/// Rejects a compile-time constant index that provably traps on a length-indexed vector, accepting the
/// negative-from-the-end form `-N .. -1` exactly as the runtime does. A Wave-T12 symbolic length proves
/// nothing statically, so an indexing call on one is left to the runtime bounds check.
[[nodiscard]] AlVal xa_gtyp_chk_vecn_idx(auto hn, auto idx, auto n, auto state) {
  if (al_is_int(n) &&
    al_is_null(al_is_f64(n)) &&
    al_is_int(idx) &&
    al_is_null(al_is_f64(idx)) &&
    ((idx < (int64_t{0} - n)) || (idx >= n))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": index ", al_cat(al_str(idx), al_cat(" out of bounds for ", al_cat(hn, al_cat(" on a length-", al_str(n), " vector")))))))));
  } else {
    return true;
  }
}

/// Names the length-indexed vector kind a packed builtin operates on (`"f64-vec-ref"` -> `"f64-vec"`), or
/// `nil` when `hn` is not one of the packed `*-ref` / `*-set` / `*-make` operations at that arity.
[[nodiscard]] AlVal xa_gtyp_packed_bi_kind(auto hn, auto argc) {
  const auto n = al_len(hn);
  if (al_equal(argc, int64_t{2}) &&
    (n > int64_t{4}) &&
    al_equal(al_sub(hn, (n - int64_t{4}), n), "-ref")) {
    return xa_gtyp_packed_kind_or_nil(al_sub(hn, int64_t{0}, (n - int64_t{4})));
  } else if (al_equal(argc, int64_t{3}) &&
    (n > int64_t{4}) &&
    al_equal(al_sub(hn, (n - int64_t{4}), n), "-set")) {
    return xa_gtyp_packed_kind_or_nil(al_sub(hn, int64_t{0}, (n - int64_t{4})));
  } else if (al_equal(argc, int64_t{2}) &&
    (n > int64_t{5}) &&
    al_equal(al_sub(hn, (n - int64_t{5}), n), "-make")) {
    return xa_gtyp_packed_kind_or_nil(al_sub(hn, int64_t{0}, (n - int64_t{5})));
  } else {
    return nullptr;
  }
}

/// Returns `k` when it names a packed flat vector kind, else `nil`.
[[nodiscard]] AlVal xa_gtyp_packed_kind_or_nil(auto k) {
  if (al_truthy(xa_vecn_packed_kind_p(k))) {
    return k;
  } else {
    return nullptr;
  }
}

/// Names the packed vector kind CONSTRUCTED by a 1-argument `*-from-list` builtin, which is the only way
/// `f64-vec` values are built, so `(f64-vec N)` stays an inhabitable type rather than a dead annotation.
[[nodiscard]] AlVal xa_gtyp_packed_fromlist_kind(auto hn, auto argc) {
  const auto n = al_len(hn);
  if (al_equal(argc, int64_t{1}) &&
    (n > int64_t{10}) &&
    al_equal(al_sub(hn, (n - int64_t{10}), n), "-from-list")) {
    return xa_gtyp_packed_kind_or_nil(al_sub(hn, int64_t{0}, (n - int64_t{10})));
  } else {
    return nullptr;
  }
}

/// Names the packed vector kind of a LENGTH-PRESERVING elementwise builtin (`f64-vec-add`, `f64-vec-mul`,
/// `f64-vec-scale`, `f32-vec-add`, `f32-vec-scale`, `i32-vec-add`), whose result has exactly the length of
/// its first argument; `*-set` keeps its length through `xa-gtyp-eval-packed-vecn`'s 3-argument path.
[[nodiscard]] AlVal xa_gtyp_packed_keeplen_kind(auto hn, auto argc) {
  if (!(al_equal(argc, int64_t{2}))) {
    return nullptr;
  } else if (al_truthy(xa_str_in(hn, "f64-vec-add", "f64-vec-mul", "f64-vec-scale"))) {
    return "f64-vec";
  } else if (al_truthy(xa_str_in(hn, "f32-vec-add", "f32-vec-scale"))) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-add")) {
    return "i32-vec";
  } else {
    return nullptr;
  }
}

/// Reports whether `hn` at arity `argc` is a packed vector operation whose length-indexed behavior
/// `xa-gtyp-eval-packed-vecn` refines (`*-ref` / `*-set` / `*-make`, `*-from-list`, length-preserving ops).
[[nodiscard]] AlVal xa_gtyp_packed_bi_p(auto hn, auto argc) {
  return ((!(al_is_null(xa_gtyp_packed_bi_kind(hn, argc)))) ||
    (!(al_is_null(xa_gtyp_packed_fromlist_kind(hn, argc)))) ||
    (!(al_is_null(xa_gtyp_packed_keeplen_kind(hn, argc)))));
}

/// Refines a packed vector builtin on a length-indexed receiver: `*-make` and `*-from-list` with a literal
/// length infer `(f64-vec N)`, an elementwise op keeps its first argument's length, `*-ref` / `*-set` reject
/// a provably out-of-range constant index, and `*-set` keeps the length in its result. Returns `nil` when no
/// length index is involved so the generic path applies.
[[nodiscard]] AlVal xa_gtyp_eval_packed_vecn(auto hn, auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto vk = xa_gtyp_packed_bi_kind(hn, argc);
  if (al_is_null(vk)) {
    return xa_gtyp_eval_packed_vecn_ext(hn, argc, args_orig, arg_vals, env, state, dyn);
  } else if (al_equal(argc, int64_t{2})) {
    if (al_equal(al_sub(hn, (al_len(hn) - int64_t{5}), al_len(hn)), "-make")) {
      const auto dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, int64_t{0}, state, dyn);
      const auto nlen = xa_vlu_len_expr(al_head(args_orig), env, state, al_head(dyn1));
      if ((!al_is_null(nlen)) && al_truthy(xa_vlin_nonneg_p(nlen, xa_vlu_facts(al_head(dyn1))))) {
        return al_cons(xa_gtyp_mk_vn_k(vk, xa_vecn_packed_elem(vk), nlen, al_sym("inf")), dyn1);
      } else {
        return al_cons(vk, dyn1);
      }
    } else {
      const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
      if (al_is_null(xa_gtyp_vn_p(t0))) {
        return nullptr;
      } else {
        const auto dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, int64_t{0}, state, dyn);
        [[maybe_unused]] const auto _b = xa_gtyp_chk_vecn_idx(
          hn,
          xa_gtyp_vecn_decl_idx(t0, args_orig),
          al_nth(int64_t{3}, t0),
          state
        );
        return al_cons(xa_vecn_packed_elem(vk), dyn1);
      }
    }
  } else {
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_is_null(xa_gtyp_vn_p(t0))) {
      return nullptr;
    } else {
      const auto dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, int64_t{0}, state, dyn);
      [[maybe_unused]] const auto _b = xa_gtyp_chk_vecn_idx(
        hn,
        xa_gtyp_vecn_decl_idx(t0, args_orig),
        al_nth(int64_t{3}, t0),
        state
      );
      return al_cons(t0, dyn1);
    }
  }
}

/// Types `(vec-make n init)` like a vector literal of its fill: `(vec T)` for a fill of type `T`, or `(vec T L)`
/// (length marked inferred, like the packed `*-make` builtins) when `n` is a length expression whose
/// non-negativity is entailed. A `nil` fill or a zero length leaves the element type unknown.
[[nodiscard]] AlVal xa_gtyp_eval_vec_make(auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto dyn1 = xa_gtyp_chk_bi_args("vec-make", int64_t{2}, arg_vals, int64_t{0}, state, dyn);
  const auto er = xa_gtyp_eval_vec_elems(al_tail(arg_vals), dyn1, al_at_c<10>(state));
  const auto vt = al_head(er);
  const auto et0 = al_if((al_is_pair(vt) && al_equal(al_head(vt), "g")), [&]() { return al_head(al_nth(int64_t{2}, vt)); }, [&]() { return nullptr; });
  const auto nlen = xa_vlu_len_expr(al_head(args_orig), env, state, al_head(al_tail(er)));
  const auto et = al_if((al_equal(et0, "nil") || al_equal(nlen, int64_t{0})), [&]() { return nullptr; }, [&]() { return et0; });
  if ((!al_is_null(nlen)) &&
    al_truthy(xa_vlin_nonneg_p(nlen, xa_vlu_facts(al_head(al_tail(er)))))) {
    return al_cons(xa_gtyp_mk_vn_k("vec", et, nlen, al_sym("inf")), al_tail(er));
  } else {
    return al_cons(al_list("g", "vec", al_list(et)), al_tail(er));
  }
}

/// Length-index refinement of the packed builtins outside the `*-ref` / `*-set` / `*-make` trio: a
/// `*-from-list` of a literal list of length `N` infers `(kind N)`, and an elementwise op inherits the
/// length index of its first argument. Lengths inferred here stay marked `'inf`, so they type-check as
/// `(f64-vec N)` without ever turning a runtime bounds trap into a compile-time rejection.
[[nodiscard]] AlVal xa_gtyp_eval_packed_vecn_ext(auto hn, auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto fk = xa_gtyp_packed_fromlist_kind(hn, argc);
  if (!al_is_null(fk)) {
    const auto nlit = xa_gtyp_lit_list_len(al_head(args_orig), env, state);
    const auto dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, int64_t{0}, state, dyn);
    if ((!al_is_null(nlit)) && al_truthy(xa_vecn_len_ok_p(nlit))) {
      return al_cons(xa_gtyp_mk_vn_k(fk, xa_vecn_packed_elem(fk), nlit, al_sym("inf")), dyn1);
    } else {
      return al_cons(fk, dyn1);
    }
  } else {
    const auto kk = xa_gtyp_packed_keeplen_kind(hn, argc);
    const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
    if (al_is_null(kk) ||
      al_is_null(xa_gtyp_vn_p(t0)) ||
      al_is_null(al_equal(al_nth(int64_t{1}, t0), kk))) {
      return nullptr;
    } else {
      const auto dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, int64_t{0}, state, dyn);
      return al_cons(xa_gtyp_mk_vn_k(kk, xa_vecn_packed_elem(kk), al_nth(int64_t{3}, t0), al_sym("inf")), dyn1);
    }
  }
}

/// Refreshes a length slot at a call site exactly as the element type is refreshed: a rigid parameter maps
/// through the skolem map, a variable through the call's variable map (allocating a fresh variable when new),
/// and a compound `"lin"` refreshes every term inside it. Returns `(len uvmap gid)`.
[[nodiscard]] AlVal xa_vecn_fresh_len(auto l, auto tmap, auto uvmap, auto gid) {
  if (al_truthy(xa_vlin_p(l))) {
    return xa_vlu_fresh_len(l, tmap, uvmap, gid);
  } else if (al_truthy(xa_vecn_len_rigid_p(l)) && (!al_is_null(tmap))) {
    const auto th = xa_gtyp_lr_get(al_nth(int64_t{1}, l), tmap);
    return al_list(
      al_if(al_is_null(th), [&]() { return l; }, [&]() { return al_tail(th); }),
      uvmap,
      gid
    );
  } else if (al_truthy(xa_vecn_len_var_p(l))) {
    const auto uk = al_str(al_nth(int64_t{1}, l));
    const auto uh = xa_avl_get(uk, uvmap);
    if (!al_is_null(uh)) {
      return al_list(al_tail(uh), uvmap, gid);
    } else {
      const auto nv = al_list("uv", gid);
      return al_list(nv, xa_avl_put(uk, nv, uvmap), (gid + int64_t{1}));
    }
  } else {
    return al_list(l, uvmap, gid);
  }
}

/// Length term of a RAW surface type for the generic checker: a literal stays its count and a declared
/// parameter becomes the term its enclosing signature bound it to, rigid while checking a generic body and
/// a fresh variable at each call site, so one substitution carries value-type and length bindings alike.
[[nodiscard]] AlVal xa_vecn_raw_len(auto pr, auto rawt, auto tmap, auto st0) {
  const auto nm = xa_vecn_len_sym_name(al_nth(int64_t{2}, pr));
  if (al_is_pair(al_nth(int64_t{2}, pr))) {
    return xa_vlin_raw_len(al_nth(int64_t{2}, pr), rawt, tmap, st0);
  } else if (al_is_null(nm)) {
    return xa_vecn_check_len(pr, rawt);
  } else {
    return xa_vlin_raw_name(nm, rawt, tmap, st0);
  }
}

/// Runtime guard for a length-indexed vector value: its kind predicate, plus an exact-length check only
/// when the length is a literal count. A symbolic length has no count until the call, so it is covered by
/// the shared-length entry guard of Section 6 instead.
[[nodiscard]] AlVal xa_vecn_guard_and_len(auto kindg, auto lenexpr, auto n) {
  if (al_is_null(n)) {
    return kindg;
  } else {
    return al_list(al_sym("and"), kindg, al_list(al_sym("__xa_b_fx="), lenexpr, n));
  }
}

/// Symbolic length name of a normalized parameter type, or `nil` when the parameter is not a vector whose
/// length is a generic parameter. This is the key the shared-length entry guard groups on. A nullable
/// `(? (f64-vec N))` normalizes to an `"opt:"`-prefixed descriptor and shares the same length, so the
/// prefix is looked through rather than hiding the parameter from the guard.
[[nodiscard]] AlVal xa_vecn_ptype_sym(auto pt) {
  if (al_is_null(al_is_str(pt))) {
    return nullptr;
  } else if ((al_len(pt) > int64_t{4}) && al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "opt:")) {
    return xa_vecn_desc_sym_name(al_sub(pt, int64_t{4}, al_len(pt)));
  } else {
    return xa_vecn_desc_sym_name(pt);
  }
}

/// Source-level entry guard asserting that two values sharing one symbolic length are equally long. It is
/// emitted with the other parameter guards, so it holds across `-O1`, `-O2`, GC64K, `--no-typecheck` and
/// every backend.
[[nodiscard]] AlVal xa_vecn_len_eq_guard(auto psym, auto anchor) {
  return al_list(
    al_sym("__xa_b_fx="),
    al_list(al_sym("__xa_b_len"), psym),
    al_list(al_sym("__xa_b_len"), anchor)
  );
}

/// True when a normalized parameter or return type is the nullable `(? ...)` form, whose value may be `nil`
/// at run time and therefore has no length to compare.
[[nodiscard]] AlVal xa_vecn_ptype_opt_p(auto pt) {
  return (al_is_str(pt) &&
    (al_len(pt) > int64_t{4}) &&
    al_equal(al_sub(pt, int64_t{0}, int64_t{4}), "opt:"));
}

/// True when `popt` or any peer of the group is nullable, the case that needs the pairwise form.
[[nodiscard]] AlVal xa_vecn_peers_any_opt_p(auto popt, auto peers) {
  if (!al_is_null(popt)) {
    return true;
  } else if (al_is_null(peers)) {
    return nullptr;
  } else if (!al_is_null(al_tail(al_head(peers)))) {
    return true;
  } else {
    return xa_vecn_peers_any_opt_p(nullptr, al_tail(peers));
  }
}

/// One pairwise length check between two values sharing a symbolic length, skipped at run time for
/// whichever side is a nullable `(? ...)` holding `nil`, so `(f v nil)` passes while two present vectors of
/// different lengths still trap.
[[nodiscard]] AlVal xa_vecn_len_pair_guard(auto psym, auto popt, auto qsym, auto qopt) {
  const auto eqg = xa_vecn_len_eq_guard(psym, qsym);
  if (al_is_null(popt) && al_is_null(qopt)) {
    return eqg;
  } else if (al_is_null(qopt)) {
    return al_list(al_sym("or"), al_list(al_sym("__xa_b_null"), psym), eqg);
  } else if (al_is_null(popt)) {
    return al_list(al_sym("or"), al_list(al_sym("__xa_b_null"), qsym), eqg);
  } else {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_null"), psym),
      al_list(al_sym("__xa_b_null"), qsym),
      eqg
    );
  }
}

/// Folds a guard list into one expression, keeping a single-element list as the bare guard.
[[nodiscard]] AlVal xa_vecn_conj_list(auto gs) {
  if (al_is_null(gs)) {
    return nullptr;
  } else if (al_is_null(al_tail(gs))) {
    return al_head(gs);
  } else {
    return al_cons(al_sym("and"), gs);
  }
}

/// Conjunction of the pairwise checks of `psym` against every peer, which is exactly "all present values of
/// the group have the same length" once every parameter of the group carries its own conjunction.
[[nodiscard]] AlVal xa_vecn_len_conj(auto psym, auto popt, auto peers, auto acc) {
  if (al_is_null(peers)) {
    return xa_vecn_conj_list(al_reverse(acc));
  } else {
    return xa_vecn_len_conj(
      psym,
      popt,
      al_tail(peers),
      al_cons(xa_vecn_len_pair_guard(psym, popt, al_head(al_head(peers)), al_tail(al_head(peers))), acc)
    );
  }
}

/// Length guard of one value against the parameters sharing its symbolic length: the plain equality against
/// the leftmost peer when no nullable parameter takes part (the shape every non-nullable signature already
/// emitted), and the nil-tolerant pairwise conjunction otherwise.
[[nodiscard]] AlVal xa_vecn_len_guard_of(auto psym, auto pt, auto peers) {
  return xa_vecn_len_guard_opt(psym, xa_vecn_ptype_opt_p(pt), peers);
}

/// `xa-vecn-len-guard-of` for a value (a parameter symbol or a pure record field read) whose nullability `popt`
/// the caller already knows.
[[nodiscard]] AlVal xa_vecn_len_guard_opt(auto psym, auto popt, auto peers) {
  if (al_is_null(peers)) {
    return nullptr;
  } else if (al_truthy(xa_vecn_peers_any_opt_p(popt, peers))) {
    return xa_vecn_len_conj(psym, popt, peers, nullptr);
  } else {
    return xa_vecn_len_eq_guard(psym, al_head(al_head(peers)));
  }
}

/// Symbolic-length occurrences `(expr name nullable)` of one parameter or result: the value itself when its type
/// has a symbolic length, then every record field (Wave-T15) with one, read through `__xa_b_map-get`.
[[nodiscard]] AlVal xa_vecn_occs_of(auto psym, auto pt) {
  const auto nm = xa_vecn_ptype_sym(pt);
  const auto rs = xa_rec_len_occs(psym, pt);
  const auto lin = xa_vlin_ptype_lin(pt);
  if (al_truthy(lin)) {
    return al_cons(al_list(psym, lin, xa_vecn_ptype_opt_p(pt)), rs);
  } else if (al_truthy(nm)) {
    return al_cons(al_list(psym, nm, xa_vecn_ptype_opt_p(pt)), rs);
  } else if (al_truthy(xa_vlin_ptype_union_p(pt))) {
    return xa_vlin_union_occs(xa_vlin_ptype_slots(pt), psym, rs);
  } else {
    return rs;
  }
}

/// Every occurrence of the parameters of a reversed prefix, in source order.
[[nodiscard]] AlVal xa_vecn_prefix_occs(auto rparams, auto rptypes, auto acc) {
  if (al_is_null(rparams) || al_is_null(rptypes)) {
    return acc;
  } else {
    return xa_vecn_prefix_occs(
      al_tail(rparams),
      al_tail(rptypes),
      xa_append_fast(xa_vecn_occs_of(al_head(rparams), al_head(rptypes)), acc)
    );
  }
}

/// Peer cells `(expr . nullable)` of the earlier occurrences sharing name `nm`, in source order, without `self`.
[[nodiscard]] AlVal xa_vecn_occ_peers(auto occs, auto nm, auto self, auto acc) {
  if (al_is_null(occs)) {
    return al_reverse(acc);
  } else if (al_equal(al_nth(int64_t{1}, al_head(occs)), nm) &&
    (!(al_equal(al_nth(int64_t{0}, al_head(occs)), self)))) {
    return xa_vecn_occ_peers(
      al_tail(occs),
      nm,
      self,
      al_cons(al_cons(al_nth(int64_t{0}, al_head(occs)), al_nth(int64_t{2}, al_head(occs))), acc)
    );
  } else {
    return xa_vecn_occ_peers(al_tail(occs), nm, self, acc);
  }
}

/// Conjoined length guards of the occurrences `own` against all earlier occurrences (`prior`, then the earlier
/// ones of `own` itself).
[[nodiscard]] AlVal xa_vecn_occs_guards(auto own, auto prior, auto acc) {
  if (al_is_null(own)) {
    return xa_vecn_conj_list(al_reverse(acc));
  } else {
    const auto o = al_head(own);
    const auto g = [&]() -> AlVal {
      if (al_truthy(xa_vlin_p(al_nth(int64_t{1}, o)))) {
        return nullptr;
      } else {
        return xa_vecn_len_guard_opt(
          al_nth(int64_t{0}, o),
          al_nth(int64_t{2}, o),
          xa_vecn_occ_peers(prior, al_nth(int64_t{1}, o), al_nth(int64_t{0}, o), nullptr)
        );
      }
    }();
    return xa_vecn_occs_guards(
      al_tail(own),
      xa_append_fast(prior, al_list(o)),
      al_if(al_is_null(g), [&]() { return acc; }, [&]() { return al_cons(g, acc); })
    );
  }
}

/// Entry length-equality guard for one parameter of a `def`, given the reversed prefix of the parameters
/// walked before it, or `nil` when no length of it is symbolic and shared. Record parameters contribute their
/// fields' lengths (Wave-T15), nil-tolerant below an optional key.
[[nodiscard]] AlVal xa_vecn_param_len_guard(auto psym, auto pt, auto rparams, auto rptypes) {
  const auto own = xa_vecn_occs_of(psym, pt);
  if (al_is_null(own)) {
    return nullptr;
  } else {
    return xa_vecn_occs_guards(own, xa_vecn_prefix_occs(rparams, rptypes, nullptr), nullptr);
  }
}

/// Conjoins a parameter's own type guard with its shared-length equality guard, keeping a single `and` so
/// the emitted entry block stays one check chain whichever of the two is present.
[[nodiscard]] AlVal xa_vecn_join_guard(auto g, auto ge) {
  if (al_is_null(ge)) {
    return g;
  } else if (al_is_null(g)) {
    return ge;
  } else {
    return al_list(al_sym("and"), g, ge);
  }
}

/// Parameter types for a closed-world rewrap, with each dropped struct parameter's type replaced by untyped
/// `0`. A type carrying a shared symbolic length is never zeroed, whatever the closed-world proof says: the
/// proof covers a value's KIND and never its length (`(S tup nil)` and `(O . "f64-vec")` carry no count at
/// all), so zeroing it would silently erase that parameter's entry length guard and the anchor every later
/// parameter of the same length group compares itself against.
[[nodiscard]] AlVal xa_vecn_cw_drop_types(auto pts, auto drops, auto acc) {
  if (al_is_null(pts)) {
    return al_reverse(acc);
  } else {
    return xa_vecn_cw_drop_types(
      al_tail(pts),
      al_if(al_is_pair(drops), [&]() { return al_tail(drops); }, [&]() { return nullptr; }),
      al_cons([&]() -> AlVal {
        if (al_is_pair(drops) &&
          al_truthy(al_head(drops)) &&
          al_is_null(xa_vecn_occs_of(al_sym("x"), al_head(pts)))) {
          return int64_t{0};
        } else {
          return al_head(pts);
        }
      }(), acc)
    );
  }
}

/// Runtime guard asserting that a symbolic-length return is exactly as long as the parameters anchoring the
/// same length name. The declared length of a return such as `-> (f64-vec n)` is a promise every caller
/// reads as `n`, and without this check a body may return a vector of any length, which later indexes and
/// `-O2` bounds-check elimination then trust. Nil for a literal, unshared or unparameterized length.
[[nodiscard]] AlVal xa_vecn_ret_len_guard(auto rsym, auto rtype, auto params, auto ptypes) {
  const auto own = xa_vecn_occs_of(rsym, rtype);
  if (al_is_null(own)) {
    return nullptr;
  } else {
    const auto rp = xa_air_l_cmod_rev_param_types(params, ptypes, nullptr, nullptr);
    return xa_vecn_occs_guards(
      own,
      xa_vecn_prefix_occs(al_head(rp), al_tail(rp), nullptr),
      nullptr
    );
  }
}

/// Wraps a definition body in its symbolic-length return check, binding the result once so the body is
/// evaluated exactly as before and a failure traps with the same `Runtime type error` every other
/// synthesized guard raises.
[[nodiscard]] AlVal xa_vecn_wrap_ret_len(auto body, auto rtype, auto params, auto ptypes) {
  const auto expected = xa_vlin_ret_expected(rtype, params, ptypes);
  const auto g = al_if(al_truthy(expected), [&]() { return nullptr; }, [&]() { return xa_vecn_ret_len_guard(al_sym("__air_ret"), rtype, params, ptypes); });
  if (al_truthy(expected)) {
    return xa_vlin_wrap_ret_expected(body, rtype, expected);
  } else if (al_is_null(g)) {
    return body;
  } else {
    return al_list(
      al_list(
        al_sym("let"),
        al_list(al_list(al_sym("__air_ret"), xa_air_l_cmod_body_expr(body))),
        al_list(
          al_sym("if"),
          g,
          al_sym("__air_ret"),
          sexp(al_sym("__xa_b_error"), "Runtime type error\n")
        )
      )
    );
  }
}

/// Both return guards of a compiler-module definition in one call site: the struct/ADT/union kind guard the
/// AIR lowering synthesizes (`symret`), then the symbolic-length check around it. Keeping them together lets
/// the lowering store one wrapped body for the closed-world pass to rebuild from, so no guard is lost when
/// closed-world elision rewraps a definition.
[[nodiscard]] AlVal xa_vecn_wrap_ret_guards(auto body, auto rtype, auto symret, auto params, auto ptypes, auto cmod) {
  return xa_vlin_wrap_ret_union(
    xa_vecn_wrap_ret_len(
      al_if(al_is_null(symret), [&]() { return body; }, [&]() { return xa_air_l_cmod_wrap_ret_guard(body, rtype, cmod); }),
      rtype,
      params,
      ptypes
    ),
    rtype,
    params,
    ptypes,
    cmod
  );
}

