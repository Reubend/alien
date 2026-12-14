// [Alien pure view (cpp) | 177 fns, 0 structs | 0 effectful]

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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xa_trdyn_unref(auto ty);
[[nodiscard]] AlVal xa_trdyn_chk_no_borrow(auto stk);
[[nodiscard]] AlVal xa_trdyn_exp_binds(auto bs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_spec_args(auto xs, auto tlow, auto effs, auto binds);
[[nodiscard]] AlVal xa_trdyn_sort_binds(auto bs, auto acc);
[[nodiscard]] AlVal xa_trdyn_ins_bind(auto b, auto xs, auto acc);
[[nodiscard]] AlVal xa_trdyn_plain_trait_p(auto tlow);
[[nodiscard]] AlVal xa_trdyn_order_loop(auto stk, auto ctx, auto seen, auto acc, auto n);
[[nodiscard]] AlVal xa_trdyn_push_ms(auto tlow, auto recs, auto acc);
[[nodiscard]] AlVal xa_trdyn_chk_supers(auto ss, auto tdisp, auto binds, auto ctx, auto d);
[[nodiscard]] AlVal xa_trdyn_safe_try(auto tlow, auto binds, auto ctx, auto d);
[[nodiscard]] AlVal xa_trdyn_methods_ok_p(auto recs, auto tp, auto binds, auto tlow, auto ctx);
[[nodiscard]] AlVal xa_trdyn_chk_methods(auto recs, auto tp, auto binds, auto tlow, auto tdisp, auto ctx);
[[nodiscard]] AlVal xa_trdyn_method_why(auto r, auto tp, auto binds, auto tlow, auto ctx);
[[nodiscard]] AlVal xa_trdyn_bind_ty(auto ty, auto binds, auto tp);
[[nodiscard]] AlVal xa_trdyn_bind_ty1(auto ty, auto binds, auto tp);
[[nodiscard]] AlVal xa_trdyn_bind_tys(auto tys, auto binds, auto tp, auto acc);
[[nodiscard]] AlVal xa_trdyn_bind_of(auto nm, auto binds);
[[nodiscard]] AlVal xa_trdyn_proj_in(auto stk, auto tp, auto assocs, auto binds);
[[nodiscard]] AlVal xa_trdyn_assoc_declared_p(auto nm, auto assocs);
[[nodiscard]] AlVal xa_trdyn_col_sfields(auto fs, auto rem);
[[nodiscard]] AlVal xa_trdyn_collect_m(auto stk, auto acc, auto ctx);
[[nodiscard]] AlVal xa_trdyn_dyn_ty_p(auto x, auto ctx);
[[nodiscard]] AlVal xa_trdyn_pack_form_p(auto x);
[[nodiscard]] AlVal xa_trdyn_qq_form_p(auto x);
[[nodiscard]] AlVal xa_trdyn_qq_holes(auto x, auto rest);
[[nodiscard]] AlVal xa_trdyn_push_elems(auto x, auto rest);
[[nodiscard]] AlVal xa_trdyn_gen_name_p(auto nm);
[[nodiscard]] AlVal xa_trdyn_struct_meta(auto tlow, auto binds, auto nm, auto ctx);
[[nodiscard]] AlVal xa_trdyn_fn_kinds(auto xs, auto acc);
[[nodiscard]] AlVal xa_trdyn_field_types(auto order, auto selft, auto binds, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_method_fty(auto ent, auto selft, auto binds, auto ctx, auto sigma);
[[nodiscard]] AlVal xa_trdyn_rw_ty_elems(auto xs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_ty1(auto x, auto ctx);
[[nodiscard]] AlVal xa_trdyn_rw_sfields(auto fs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_pat1(auto p, auto ctx);
[[nodiscard]] AlVal xa_trdyn_rw_pat_elems(auto xs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_rec_items(auto its, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_elems(auto xs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw1(auto x, auto ctx);
[[nodiscard]] AlVal xa_trdyn_rw_qq(auto x, auto depth, auto ctx);
[[nodiscard]] AlVal xa_trdyn_rw_qq_elems(auto xs, auto depth, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_qq1(auto x, auto depth, auto ctx);
[[nodiscard]] AlVal xa_trdyn_trait_names(auto forms, auto ifm, auto acc);
[[nodiscard]] AlVal xa_trdyn_trec_specs(auto tns, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_trec_types(auto trec);
[[nodiscard]] AlVal xa_trdyn_mrec_types(auto recs, auto acc);
[[nodiscard]] AlVal xa_trdyn_ptypes(auto ps, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_mrecs(auto recs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_ps(auto ps, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_trecs(auto tns, auto ctx0, auto ctx);
[[nodiscard]] AlVal xa_trdyn_ab_specs(auto notes, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_ab_bind_specs(auto bs, auto ctx, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_ab_all(auto notes, auto ctx0, auto ctx);
[[nodiscard]] AlVal xa_trdyn_rw_ab_loop(auto notes, auto ctx0, auto ctx, auto ppseen, auto nacc);
[[nodiscard]] AlVal xa_trdyn_note_noms(auto specs, auto ctx);
[[nodiscard]] AlVal xa_trdyn_show_binds(auto bs, auto acc);
[[nodiscard]] AlVal xa_trdyn_show_sets(auto sets, auto acc);
[[nodiscard]] AlVal xa_trdyn_proj_bind(auto aname, auto c, auto ctx);
[[nodiscard]] AlVal xa_trdyn_erasable_p(auto c, auto binds, auto tlow, auto tps, auto ctx);
[[nodiscard]] AlVal xa_trdyn_free_impls_p(auto tls, auto head, auto ctx);
[[nodiscard]] AlVal xa_trdyn_cps_free_p(auto cps);
[[nodiscard]] AlVal xa_trdyn_mark(auto c);
[[nodiscard]] AlVal xa_trdyn_marks(auto xs, auto acc);
[[nodiscard]] AlVal xa_trdyn_unmark(auto c);
[[nodiscard]] AlVal xa_trdyn_some_mark_p(auto xs);
[[nodiscard]] AlVal xa_trdyn_unmarks(auto xs, auto acc);
[[nodiscard]] AlVal xa_trdyn_rw_pack_c(auto nt, auto nm, auto info, auto tlow, auto tdisp, auto e, auto c, auto ctx, auto st);
[[nodiscard]] AlVal xa_trdyn_nominal(auto x, auto ctx);
[[nodiscard]] AlVal xa_trdyn_eval_pack(auto spec, auto rhs, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_trdyn_eval_null(auto spec, auto rhs, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_trdyn_null_ok_p(auto rhs, auto ct, auto dt, auto env, auto state);
[[nodiscard]] AlVal xa_trdyn_null_xctor_p(auto nm, auto tname, auto st0);
[[nodiscard]] AlVal xa_trdyn_null_ctor_p(auto frec, auto tname, auto st0);
[[nodiscard]] AlVal xa_trdyn_chk_recv(auto e, auto exp_, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_trdyn_opaque_args(auto hn, auto vals, auto state, auto dyn, auto i, auto lim);
[[nodiscard]] AlVal xa_trdyn_opaque_keys(auto hn, auto vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_trdyn_reg_structs(auto specs, auto ctx, auto mod);
[[nodiscard]] AlVal xa_trdyn_declared(auto forms, auto acc);
[[nodiscard]] AlVal xa_trdyn_canon_elems(auto xs, auto acc);
[[nodiscard]] AlVal xa_trdyn_canon1(auto x);
[[nodiscard]] AlVal xa_trdyn_canon_args(auto xs, auto acc);

/// Tests whether a lowercase name is one of the two Wave-T18 dyn names a definition, macro or type may not take.
[[nodiscard]] AlVal xa_trdyn_reserved_name_p(auto nm) {
  return xa_str_in(nm, "dyn", "pack-dyn");
}

/// Tests whether a datum is a list headed by the symbol named `nm` (case-insensitive).
[[nodiscard]] AlVal xa_trdyn_head_p(auto x, auto nm) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    al_equal(al_string_downcase(al_str(al_head(x))), nm));
}

/// Tests whether a lowercase struct or type name is a dyn nominal (`" dyn:..."`).
[[nodiscard]] AlVal xa_trdyn_name_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{5}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{5}), " dyn:"));
}

/// Name of the dyn nominal a raw type denotes (`| dyn:t|`, `(| dyn:t| E ...)` or the `(struct | dyn:t|)` reference
/// alias expansion writes for `(type A (dyn T))`), or nil.
[[nodiscard]] AlVal xa_trdyn_ty_name(auto ty) {
  const auto u = xa_trdyn_unref(ty);
  const auto h = [&]() -> AlVal {
    if (al_is_sym(u)) {
      return u;
    } else if (al_is_pair(u) && al_is_sym(al_head(u))) {
      return al_head(u);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(h) && al_truthy(xa_trdyn_name_p(al_string_downcase(al_str(h))))) {
    return al_string_downcase(al_str(h));
  } else {
    return nullptr;
  }
}

/// Strips the `(struct X)` reference alias expansion wraps around a dyn nominal `X`, so an alias of a dyn type
/// dispatches, packs and stays opaque exactly as the spelled `(dyn T)`; any other type is returned unchanged.
[[nodiscard]] AlVal xa_trdyn_unref(auto ty) {
  if (al_truthy(xa_tr_struct_ref_p(ty)) &&
    al_truthy(xa_trdyn_name_p(al_string_downcase(al_str(al_nth(int64_t{1}, ty)))))) {
    return al_nth(int64_t{1}, ty);
  } else {
    return ty;
  }
}

/// Trait of a dyn nominal name (`xa-trdyn-nom-name` inverted): after `" dyn:"`, a `|<len>:` prefix gives the trait's
/// byte length; otherwise the trait runs up to an optional `|(...)` binding suffix (a plain trait name holds no `|(`,
/// and a binding list always starts with `(`).
[[nodiscard]] AlVal xa_trdyn_name_trait(auto nm) {
  if ((al_len(nm) > int64_t{6}) && al_equal(al_at_c<5>(nm), int64_t{124})) {
    const auto c = al_string_find(nm, ":", int64_t{6});
    const auto n = al_if((c > int64_t{6}), [&]() { return xa_tr_k_num(nm, int64_t{6}, c, int64_t{0}); }, [&]() { return int64_t{-1}; });
    const auto e = (c + (int64_t{1} + n));
    if ((n < int64_t{0}) || (e > al_len(nm))) {
      return al_sub(nm, int64_t{5}, al_len(nm));
    } else {
      return al_sub(nm, (c + int64_t{1}), e);
    }
  } else {
    const auto bar = al_string_find(nm, "|(", int64_t{5});
    if (bar < int64_t{0}) {
      return al_sub(nm, int64_t{5}, al_len(nm));
    } else {
      return al_sub(nm, int64_t{5}, bar);
    }
  }
}

/// Parses a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(tlow effect-args bindings)`.
[[nodiscard]] AlVal xa_trdyn_spec_parse(auto spec) {
  if (al_is_sym(spec) && (!al_is_null(spec))) {
    return al_list(al_string_downcase(al_str(spec)), nullptr, nullptr);
  } else if (al_is_pair(spec) &&
    al_truthy(xa_proper_list_p(spec)) &&
    al_is_sym(al_head(spec)) &&
    (!al_is_null(al_head(spec)))) {
    return xa_trdyn_spec_args(
      al_tail(spec),
      al_string_downcase(al_str(al_head(spec))),
      nullptr,
      nullptr
    );
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: malformed dyn type ", al_format_sexp(spec))));
  }
}

/// `xa-trdyn-spec-parse` with every binding's type expanded through the unit's type aliases, so a binding names
/// one nominal however the alias is spelled.
[[nodiscard]] AlVal xa_trdyn_spec_parse_x(auto spec, auto ctx) {
  const auto p = xa_trdyn_spec_parse(spec);
  [[maybe_unused]] const auto _b = xa_trdyn_chk_no_borrow(al_list(al_nth(int64_t{2}, p)));
  return al_list(
    al_nth(int64_t{0}, p),
    al_nth(int64_t{1}, p),
    xa_trdyn_exp_binds(al_nth(int64_t{2}, p), ctx, nullptr)
  );
}

/// Fails on a read-only borrow type anywhere inside a dyn spec's bindings (Wave-T18C allows `&` only at the top
/// level of a `def` parameter; a binding would otherwise erase it into the nominal's name).
[[nodiscard]] AlVal xa_trdyn_chk_no_borrow(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_truthy(xa_bor_type_p(al_head(stk)))) {
    throw std::runtime_error(al_str(xa_bor_pos_msg()));
  } else if (al_is_pair(al_head(stk))) {
    return xa_trdyn_chk_no_borrow(xa_trdyn_push_elems(al_head(stk), al_tail(stk)));
  } else {
    return xa_trdyn_chk_no_borrow(al_tail(stk));
  }
}

/// Alias-expanded `(name . type)` bindings.
[[nodiscard]] AlVal xa_trdyn_exp_binds(auto bs, auto ctx, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_exp_binds(
      al_tail(bs),
      ctx,
      al_cons(al_cons(al_head(al_head(bs)), xa_tr_exp_ty(al_tail(al_head(bs)), nullptr, ctx)), acc)
    );
  }
}

/// Argument walk of `xa-trdyn-spec-parse`: `(= (A) Ty)` entries are bindings, everything else an effect argument.
[[nodiscard]] AlVal xa_trdyn_spec_args(auto xs, auto tlow, auto effs, auto binds) {
  if (al_is_null(xs)) {
    return al_list(tlow, al_reverse(effs), al_reverse(binds));
  } else if (al_truthy(xa_trmp_eq_con_p(al_head(xs)))) {
    const auto c = al_head(xs);
    if (al_truthy(xa_proper_list_p(c)) &&
      al_equal(xa_list_len(c), int64_t{3}) &&
      al_is_pair(al_nth(int64_t{1}, c)) &&
      al_is_null(al_tail(al_nth(int64_t{1}, c))) &&
      al_is_sym(al_head(al_nth(int64_t{1}, c))) &&
      (!(al_is_null(al_head(al_nth(int64_t{1}, c)))))) {
      const auto anm = al_string_downcase(al_str(al_head(al_nth(int64_t{1}, c))));
      if (al_truthy(xa_trdyn_bind_of(xa_tr_base_name(anm), binds))) {
        throw std::runtime_error(al_str(al_cat("Type error: duplicate associated type binding ", al_cat(anm, al_cat(" in (dyn ", al_cat(tlow, ")"))))));
      } else {
        return xa_trdyn_spec_args(
          al_tail(xs),
          tlow,
          effs,
          al_cons(al_cons(anm, al_nth(int64_t{2}, c)), binds)
        );
      }
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: malformed associated type binding ", al_cat(al_format_sexp(c), " in a dyn type"))));
    }
  } else if (al_truthy(xa_tref_effarg_p(al_head(xs)))) {
    return xa_trdyn_spec_args(al_tail(xs), tlow, al_cons(al_head(xs), effs), binds);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid argument ", al_cat(al_format_sexp(al_head(xs)), al_cat(" of (dyn ", al_cat(tlow, ")"))))));
  }
}

/// Tests whether a raw effect argument names `!dyn`.
[[nodiscard]] AlVal xa_trdyn_has_dyn_p(auto x) {
  return xa_str_in_list_p("!dyn", xa_tref_norm(x, nullptr));
}

/// Normal-form effect sets of a spec's effect arguments, padded with pure sets to the trait's arity.
[[nodiscard]] AlVal xa_trdyn_spec_sets(auto effs, auto n, auto tdisp, auto acc) {
  if (al_is_null(effs)) {
    return xa_tref_pad(al_reverse(acc), n, nullptr);
  } else if (al_truthy(xa_trdyn_has_dyn_p(al_head(effs)))) {
    throw std::runtime_error(al_str(al_cat("Type error: !dyn is not an effect argument of (dyn ", al_cat(tdisp, ")"))));
  } else {
    return xa_trdyn_spec_sets(
      al_tail(effs),
      n,
      tdisp,
      al_cons(xa_tref_norm(al_head(effs), nullptr), acc)
    );
  }
}

/// Canonical text of a binding list, sorted by associated type name (the struct-name suffix).
[[nodiscard]] AlVal xa_trdyn_binds_key(auto binds) {
  if (al_is_null(binds)) {
    return "";
  } else {
    return al_cat("|", al_string_downcase(al_format_sexp(xa_trdyn_sort_binds(binds, nullptr))));
  }
}

/// Sorts `(name . type)` bindings by name.
[[nodiscard]] AlVal xa_trdyn_sort_binds(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_trdyn_sort_binds(al_tail(bs), xa_trdyn_ins_bind(al_head(bs), acc, nullptr));
  }
}

/// Inserts one binding into a name-sorted list.
[[nodiscard]] AlVal xa_trdyn_ins_bind(auto b, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xa_tr_rev_onto(acc, al_list(b));
  } else if (al_truthy(xa_tref_str_lt(al_head(b), al_head(al_head(xs))))) {
    return xa_tr_rev_onto(acc, al_cons(b, xs));
  } else {
    return xa_trdyn_ins_bind(b, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Nominal struct name of a parsed spec, injective in (trait, bindings): `" dyn:<trait><bindings-key>"` for a plain
/// trait name, else `" dyn:|<len>:<trait><bindings-key>"`. A trait name may hold any bytes, so without the length
/// prefix trait `|tt\|(("a" . i64))|` spelled the nominal of `(dyn (TT (= (A) i64)))` and one dyn type packed or
/// dispatched as the other. The two forms never overlap: only the prefixed one has a `|` right after `" dyn:"`.
[[nodiscard]] AlVal xa_trdyn_nom_name(auto tlow, auto binds) {
  if (al_truthy(xa_trdyn_plain_trait_p(tlow))) {
    return al_cat(" dyn:", al_cat(tlow, xa_trdyn_binds_key(binds)));
  } else {
    return al_cat(" dyn:|", al_cat(xa_tr_klen(tlow), xa_trdyn_binds_key(binds)));
  }
}

/// Tests whether a trait name keeps the readable nominal spelling `xa-trdyn-name-trait` splits back at the first
/// `|(`: non-empty, not `|`-led and holding no `|(` (`a|b` qualifies, `a|(b` does not).
[[nodiscard]] AlVal xa_trdyn_plain_trait_p(auto tlow) {
  return ((al_len(tlow) > int64_t{0}) &&
    (!(al_equal(al_at_c<0>(tlow), int64_t{124}))) &&
    (al_string_find(tlow, "|(", int64_t{0}) < int64_t{0}));
}

/// The nominal type of a struct name at effect arguments (rendered sets, or bare variable symbols).
[[nodiscard]] AlVal xa_trdyn_nom_type(auto nm, auto args) {
  if (al_is_null(args)) {
    return al_sym(nm);
  } else {
    return al_cons(al_sym(nm), args);
  }
}

/// Rendered clauses of a list of normal-form sets.
[[nodiscard]] AlVal xa_trdyn_render_all(auto sets, auto acc) {
  if (al_is_null(sets)) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_render_all(al_tail(sets), al_cons(xa_tref_render(al_head(sets)), acc));
  }
}

/// Methods of a trait and its supertraits in depth-first pre-order with first-visit de-duplication, as
/// `((tlow . method-record) ...)`: the canonical vtable slot order every unit agrees on.
[[nodiscard]] AlVal xa_trdyn_slot_order(auto tlow, auto ctx) {
  return xa_trdyn_order_loop(al_list(tlow), ctx, nullptr, nullptr, int64_t{0});
}

/// Explicit-stack walk of `xa-trdyn-slot-order` (supertraits pushed in reverse so the first is visited next).
[[nodiscard]] AlVal xa_trdyn_order_loop(auto stk, auto ctx, auto seen, auto acc, auto n) {
  if (al_is_null(stk) || (n > xa_tr_super_cap())) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(al_head(stk), seen))) {
    return xa_trdyn_order_loop(al_tail(stk), ctx, seen, acc, (n + int64_t{1}));
  } else {
    const auto trec = xa_trmp_trec(al_head(stk), ctx);
    return xa_trdyn_order_loop(
      xa_append_fast(
        al_reverse(xa_trmp_smap_names(xa_trmp_trec_smaps(trec), nullptr)),
        al_tail(stk)
      ),
      ctx,
      xa_avl_put(al_head(stk), true, seen),
      xa_trdyn_push_ms(
        al_head(stk),
        al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, trec); }),
        acc
      ),
      (n + int64_t{1})
    );
  }
}

/// Pushes `(tlow . rec)` for each method record onto a reversed list.
[[nodiscard]] AlVal xa_trdyn_push_ms(auto tlow, auto recs, auto acc) {
  if (al_is_null(recs)) {
    return acc;
  } else {
    return xa_trdyn_push_ms(tlow, al_tail(recs), al_cons(al_cons(tlow, al_head(recs)), acc));
  }
}

/// Fails with the object-safety diagnostic of Section 4.2.
[[nodiscard]] AlVal xa_trdyn_unsafe(auto tdisp, auto why) {
  throw std::runtime_error(al_str(al_cat("Trait error: trait ", al_cat(tdisp, al_cat(" is not object safe: ", why)))));
}

/// Tests whether a type mentions the symbol named `tp` at any depth.
[[nodiscard]] AlVal xa_trdyn_mentions_p(auto stk, auto tp) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xa_trdyn_mentions_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      tp
    );
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_equal(al_string_downcase(al_str(al_head(stk))), tp)) {
    return true;
  } else {
    return xa_trdyn_mentions_p(al_tail(stk), tp);
  }
}

/// Tests whether a type mentions a dyn nominal (`| dyn:t|`) at any depth.
[[nodiscard]] AlVal xa_trdyn_has_nom_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    return xa_trdyn_has_nom_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(xa_trdyn_name_p(al_string_downcase(al_str(al_head(stk)))))) {
    return true;
  } else {
    return xa_trdyn_has_nom_p(al_tail(stk));
  }
}

/// Rules O1 to O4 for one trait (supertraits included): one type parameter, every method dispatching on Self in
/// its first parameter, Self nowhere else once bound associated types are substituted, object-safe supertraits.
[[nodiscard]] AlVal xa_trdyn_chk_safe(auto tlow, auto binds, auto ctx, auto d) {
  const auto trec = xa_trmp_trec(tlow, ctx);
  const auto tdisp = xa_tr_trait_disp(tlow, ctx);
  [[maybe_unused]] const auto _k = [&]() -> AlVal {
    if (al_is_null(trec)) {
      throw std::runtime_error(al_str(al_cat("Type error: unknown trait ", al_cat(tlow, " in a dyn type"))));
    } else {
      return true;
    }
  }();
  const auto tps = xa_trmp_trec_tps(trec);
  [[maybe_unused]] const auto _o1 = [&]() -> AlVal {
    if (al_equal(xa_list_len(tps), int64_t{1})) {
      return true;
    } else {
      return xa_trdyn_unsafe(
        tdisp,
        al_cat("it has ", al_cat(al_str(xa_list_len(tps)), " type parameters (dyn needs exactly one)"))
      );
    }
  }();
  [[maybe_unused]] const auto _ms = xa_trdyn_chk_methods(al_nth(int64_t{2}, trec), al_head(tps), binds, tlow, tdisp, ctx);
  return xa_trdyn_chk_supers(
    al_tail(xa_trmp_super_names_close(al_list(tlow), ctx)),
    tdisp,
    binds,
    ctx,
    d
  );
}

/// O4: every supertrait, transitively, is object safe (and takes no effect parameters of its own this wave).
[[nodiscard]] AlVal xa_trdyn_chk_supers(auto ss, auto tdisp, auto binds, auto ctx, auto d) {
  if (al_is_null(ss)) {
    return true;
  } else if ((d > xa_tr_super_cap()) || al_is_pair(xa_tref_trec_eps(xa_trmp_trec(al_head(ss), ctx)))) {
    return xa_trdyn_unsafe(
      tdisp,
      al_cat("supertrait ", al_cat(xa_tr_trait_disp(al_head(ss), ctx), " is not object safe"))
    );
  } else {
    const auto ok = xa_trdyn_safe_try(al_head(ss), binds, ctx, (d + int64_t{1}));
    if (al_truthy(ok)) {
      return xa_trdyn_chk_supers(al_tail(ss), tdisp, binds, ctx, d);
    } else {
      return xa_trdyn_unsafe(
        tdisp,
        al_cat("supertrait ", al_cat(xa_tr_trait_disp(al_head(ss), ctx), " is not object safe"))
      );
    }
  }
}

/// Object safety of a supertrait as a boolean: one type parameter and every method passing O2 and O3.
[[nodiscard]] AlVal xa_trdyn_safe_try(auto tlow, auto binds, auto ctx, [[maybe_unused]] auto d) {
  const auto trec = xa_trmp_trec(tlow, ctx);
  const auto tps = xa_trmp_trec_tps(trec);
  return al_and(
    trec,
    [&]() -> AlVal {
      return al_and(
        al_equal(xa_list_len(tps), int64_t{1}),
        [&]() -> AlVal {
          return xa_trdyn_methods_ok_p(al_nth(int64_t{2}, trec), al_head(tps), binds, tlow, ctx);
        }
      );
    }
  );
}

/// Boolean form of the O2 / O3 method checks.
[[nodiscard]] AlVal xa_trdyn_methods_ok_p(auto recs, auto tp, auto binds, auto tlow, auto ctx) {
  if (al_is_null(recs)) {
    return true;
  } else if (al_is_null(xa_trdyn_method_why(al_head(recs), tp, binds, tlow, ctx))) {
    return xa_trdyn_methods_ok_p(al_tail(recs), tp, binds, tlow, ctx);
  } else {
    return nullptr;
  }
}

/// O2 / O3 with the Section 4.2 reason for each method of a trait.
[[nodiscard]] AlVal xa_trdyn_chk_methods(auto recs, auto tp, auto binds, auto tlow, auto tdisp, auto ctx) {
  if (al_is_null(recs)) {
    return true;
  } else {
    const auto why = xa_trdyn_method_why(al_head(recs), tp, binds, tlow, ctx);
    if (al_is_null(why)) {
      return xa_trdyn_chk_methods(al_tail(recs), tp, binds, tlow, tdisp, ctx);
    } else {
      return xa_trdyn_unsafe(tdisp, why);
    }
  }
}

/// Reason one method breaks O2 or O3, or nil.
[[nodiscard]] AlVal xa_trdyn_method_why(auto r, auto tp, auto binds, [[maybe_unused]] auto tlow, [[maybe_unused]] auto ctx) {
  const auto ps = al_nth(int64_t{2}, r);
  const auto p0 = al_if(al_is_pair(ps), [&]() { return al_tail(al_head(ps)); }, [&]() { return nullptr; });
  if (al_is_null((al_is_pair(ps) &&
    al_is_sym(p0) &&
    (!al_is_null(p0)) &&
    al_equal(al_string_downcase(al_str(p0)), tp)))) {
    return al_cat("method ", al_cat(al_nth(int64_t{1}, r), " does not take Self as its first parameter"));
  } else if (al_truthy(xa_trdyn_mentions_p(
    al_list(
      xa_trdyn_bind_tys(xa_tref_ptys(al_tail(ps), nullptr), binds, tp, nullptr),
      xa_trdyn_bind_ty(al_nth(int64_t{3}, r), binds, tp)
    ),
    tp
  ))) {
    return al_cat("method ", al_cat(al_nth(int64_t{1}, r), " mentions Self outside its receiver"));
  } else {
    return nullptr;
  }
}

/// Substitutes bound associated type projections `(A self)` in one type (unbound ones are left for the check).
[[nodiscard]] AlVal xa_trdyn_bind_ty(auto ty, auto binds, auto tp) {
  if (al_is_null(binds)) {
    return ty;
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))) &&
    al_is_sym(al_nth(int64_t{1}, ty)) &&
    al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, ty))), tp) &&
    al_truthy(xa_trdyn_bind_of(xa_tr_base_name(al_string_downcase(al_str(al_head(ty)))), binds))) {
    return al_tail(xa_trdyn_bind_of(xa_tr_base_name(al_string_downcase(al_str(al_head(ty)))), binds));
  } else if (al_is_pair(ty)) {
    return al_cons(xa_trdyn_bind_ty1(al_head(ty), binds, tp), xa_trdyn_bind_ty1(al_tail(ty), binds, tp));
  } else {
    return ty;
  }
}

/// Indirection keeping `xa-trdyn-bind-ty` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trdyn_bind_ty1(auto ty, auto binds, auto tp) {
  return xa_trdyn_bind_ty(ty, binds, tp);
}

/// Substitutes bindings in each type of a list.
[[nodiscard]] AlVal xa_trdyn_bind_tys(auto tys, auto binds, auto tp, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_bind_tys(
      al_tail(tys),
      binds,
      tp,
      al_cons(xa_trdyn_bind_ty(al_head(tys), binds, tp), acc)
    );
  }
}

/// The binding of one associated type name, or nil.
[[nodiscard]] AlVal xa_trdyn_bind_of(auto nm, auto binds) {
  if (al_is_null(binds)) {
    return nullptr;
  } else if (al_equal(xa_tr_base_name(al_head(al_head(binds))), nm)) {
    return al_head(binds);
  } else {
    return xa_trdyn_bind_of(nm, al_tail(binds));
  }
}

/// First associated type projection over Self that a slot-order method uses and the spec leaves unbound, as
/// `(assoc . method)`, or nil.
[[nodiscard]] AlVal xa_trdyn_unbound_assoc(auto order, auto binds, auto ctx) {
  if (al_is_null(order)) {
    return nullptr;
  } else {
    const auto tlow = al_head(al_head(order));
    const auto r = al_tail(al_head(order));
    const auto tp = al_head(xa_trmp_trec_tps(xa_trmp_trec(tlow, ctx)));
    const auto hit = xa_trdyn_proj_in(
      al_list(xa_tref_ptys(al_nth(int64_t{2}, r), nullptr), al_nth(int64_t{3}, r)),
      tp,
      xa_trmp_trec_assocs(xa_trmp_trec(tlow, ctx)),
      binds
    );
    if (al_truthy(hit)) {
      return al_cons(hit, al_nth(int64_t{1}, r));
    } else {
      return xa_trdyn_unbound_assoc(al_tail(order), binds, ctx);
    }
  }
}

/// First projection `(A self)` in a type list naming a declared associated type with no binding, or nil.
[[nodiscard]] AlVal xa_trdyn_proj_in(auto stk, auto tp, auto assocs, auto binds) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_trdyn_proj_in(al_tail(stk), tp, assocs, binds);
  } else if (al_truthy([&]() -> AlVal {
    const auto ty = al_head(stk);
    return al_and(
      al_is_sym(al_head(ty)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(al_head(ty))),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(ty)),
              [&]() -> AlVal {
                return al_and(
                  al_is_null(al_tail(al_tail(ty))),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_sym(al_nth(int64_t{1}, ty)),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, ty))), tp),
                          [&]() -> AlVal {
                            return al_and(
                              xa_trdyn_assoc_declared_p(
                                xa_tr_base_name(al_string_downcase(al_str(al_head(ty)))),
                                assocs
                              ),
                              [&]() -> AlVal {
                                return al_is_null(xa_trdyn_bind_of(xa_tr_base_name(al_string_downcase(al_str(al_head(ty)))), binds));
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
  }())) {
    return al_str(al_head(al_head(stk)));
  } else {
    return xa_trdyn_proj_in(xa_trdyn_push_elems(al_head(stk), al_tail(stk)), tp, assocs, binds);
  }
}

/// Tests whether an associated type name is declared by a trait record's assoc list.
[[nodiscard]] AlVal xa_trdyn_assoc_declared_p(auto nm, auto assocs) {
  if (al_is_null(assocs)) {
    return nullptr;
  } else if (al_equal(xa_tr_base_name(al_head(al_head(assocs))), nm)) {
    return true;
  } else {
    return xa_trdyn_assoc_declared_p(nm, al_tail(assocs));
  }
}

/// Tags every element of `xs` with walk mode `mode` onto stack `acc` (preserving order via reverse).
[[nodiscard]] AlVal xa_trdyn_tag_mode(auto xs, auto mode, auto acc) {
  if (al_is_pair(xs)) {
    return xa_trdyn_tag_mode(al_tail(xs), mode, al_cons(al_cons(al_head(xs), mode), acc));
  } else if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return al_reverse(al_cons(al_cons(xs, mode), acc));
  }
}

/// Prepends `(el . mode)` for every element of proper list `xs` (or car/cdr for dotted pair) onto `rem`.
[[nodiscard]] AlVal xa_trdyn_push_mode(auto xs, auto mode, auto rem) {
  if (al_truthy(xa_proper_list_p(xs))) {
    return xa_append_fast(xa_trdyn_tag_mode(xs, mode, nullptr), rem);
  } else {
    return al_cons(al_cons(al_head(xs), mode), al_cons(al_cons(al_tail(xs), mode), rem));
  }
}

/// Pushes typed parameter entries `((x T [pred...]) x ...)` onto the collect worklist (`T` as `'ty`, preds as `'expr`).
[[nodiscard]] AlVal xa_trdyn_col_params(auto ps, auto rem) {
  if (!al_is_pair(ps)) {
    return rem;
  } else {
    const auto p = al_head(ps);
    const auto r1 = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, p), al_sym("ty")), xa_trdyn_push_mode(al_tail(al_tail(p)), al_sym("expr"), rem)); }, [&]() { return rem; });
    return xa_trdyn_col_params(al_tail(ps), r1);
  }
}

/// Pushes `let`/`let*`/`par-let` bindings onto the collect worklist (plain `(v rhs)` walks only `rhs` as `'expr`,
/// typed `((v T [pred...]) rhs)` walks `T` as `'ty` and preds/`rhs` as `'expr`).
[[nodiscard]] AlVal xa_trdyn_col_bnds(auto bs, auto rem) {
  if (!al_is_pair(bs)) {
    return rem;
  } else {
    const auto b = al_head(bs);
    const auto r1 = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
        const auto r0 = al_cons(al_cons(al_nth(int64_t{1}, b), al_sym("expr")), rem);
        if (al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))) {
          return al_cons(al_cons(al_nth(int64_t{1}, al_head(b)), al_sym("ty")), xa_trdyn_push_mode(al_tail(al_tail(al_head(b))), al_sym("expr"), r0));
        } else {
          return r0;
        }
      } else {
        return al_cons(al_cons(b, al_sym("expr")), rem);
      }
    }();
    return xa_trdyn_col_bnds(al_tail(bs), r1);
  }
}

/// Pushes `if-some`/`when-some` binding spec (single `(v e)` / `((v T) e)` or list of bindings) onto `rem`.
[[nodiscard]] AlVal xa_trdyn_col_some(auto spec, auto rem) {
  if (!al_is_pair(spec)) {
    return rem;
  } else if (al_is_sym(al_head(spec))) {
    return xa_trdyn_col_bnds(al_list(spec), rem);
  } else if (al_is_pair(al_head(spec)) &&
    al_is_pair(al_tail(spec)) &&
    al_is_null(al_tail(al_tail(spec))) &&
    al_is_sym(al_head(al_head(spec))) &&
    al_is_pair(al_tail(al_head(spec))) &&
    al_is_null(al_tail(al_tail(al_head(spec)))) &&
    (!(al_is_pair(al_nth(int64_t{1}, spec)) &&
      al_is_pair(al_tail(al_nth(int64_t{1}, spec))) &&
      al_is_null(al_tail(al_tail(al_nth(int64_t{1}, spec))))))) {
    return xa_trdyn_col_bnds(al_list(spec), rem);
  } else {
    return xa_trdyn_col_bnds(spec, rem);
  }
}

/// Pushes `[-> ret] body...` tail of `def`/`lambda` onto `rem` (`ret` as `'ty`, rest as `'expr`).
[[nodiscard]] AlVal xa_trdyn_col_sig_tail(auto xs, auto rem) {
  if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_str(al_head(xs)), "->") &&
    al_is_pair(al_tail(xs))) {
    return al_cons(al_cons(al_nth(int64_t{1}, xs), al_sym("ty")), xa_trdyn_push_mode(al_tail(al_tail(xs)), al_sym("expr"), rem));
  } else {
    return xa_trdyn_push_mode(xs, al_sym("expr"), rem);
  }
}

/// Indirection keeping `xa-trdyn-col-sfields` free of non-tail direct self-recursion on wrapped field lists.
[[nodiscard]] AlVal xa_trdyn_col_sfields1(auto fs, auto rem) {
  return xa_trdyn_col_sfields(fs, rem);
}

/// Pushes `struct`/`defstruct` or `data`-variant field specs onto `rem` (`T` as `'ty`, preds as `'expr`).
[[nodiscard]] AlVal xa_trdyn_col_sfields(auto fs, auto rem) {
  if (!al_is_pair(fs)) {
    return rem;
  } else {
    const auto f = al_head(fs);
    const auto r1 = [&]() -> AlVal {
      if (!al_is_pair(f)) {
        return rem;
      } else if (al_is_pair(al_head(f))) {
        return xa_trdyn_col_sfields1(f, rem);
      } else if (al_is_pair(al_tail(f))) {
        return al_cons(al_cons(al_nth(int64_t{1}, f), al_sym("ty")), xa_trdyn_push_mode(al_tail(al_tail(f)), al_sym("expr"), rem));
      } else {
        return rem;
      }
    }();
    return xa_trdyn_col_sfields(al_tail(fs), r1);
  }
}

/// Pushes `data` variant specs `(V field...)` onto `rem`.
[[nodiscard]] AlVal xa_trdyn_col_dvars(auto vs, auto rem) {
  if (!al_is_pair(vs)) {
    return rem;
  } else {
    const auto v = al_head(vs);
    return xa_trdyn_col_dvars(
      al_tail(vs),
      al_if(al_is_pair(v), [&]() { return xa_trdyn_col_sfields(al_tail(v), rem); }, [&]() { return rem; })
    );
  }
}

/// Pushes `case` clause bodies onto `rem`, skipping every clause's literal datum key head.
[[nodiscard]] AlVal xa_trdyn_col_case_cls(auto cls, auto rem) {
  if (!al_is_pair(cls)) {
    return rem;
  } else {
    const auto cl = al_head(cls);
    return xa_trdyn_col_case_cls(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xa_trdyn_push_mode(al_tail(cl), al_sym("expr"), rem); }, [&]() { return rem; })
    );
  }
}

/// Pushes `match` (`recv-p` nil) or `recv-match` (`recv-p` t) clauses onto `rem`.
[[nodiscard]] AlVal xa_trdyn_col_mcls(auto cls, auto recv_p, auto rem) {
  if (!al_is_pair(cls)) {
    return rem;
  } else {
    const auto cl = al_head(cls);
    const auto r1 = [&]() -> AlVal {
      if (al_is_pair(cl)) {
        const auto pat = al_head(cl);
        const auto r0 = xa_trdyn_push_mode(al_tail(cl), al_sym("expr"), rem);
        if (al_truthy(recv_p) && al_truthy(xa_trdyn_head_p(pat, ":after"))) {
          return xa_trdyn_push_mode(al_tail(pat), al_sym("expr"), r0);
        } else {
          return al_cons(al_cons(pat, al_sym("pat")), r0);
        }
      } else {
        return rem;
      }
    }();
    return xa_trdyn_col_mcls(al_tail(cls), recv_p, r1);
  }
}

/// Pushes `(record ...)` pattern field items onto `rem` (defaults as `'expr`, sub-patterns as `'pat`).
[[nodiscard]] AlVal xa_trdyn_col_rec_items(auto its, auto rem) {
  if (!al_is_pair(its)) {
    return rem;
  } else {
    const auto it = al_head(its);
    const auto r1 = [&]() -> AlVal {
      if (!(al_is_pair(it) && al_truthy(xa_proper_list_p(it)))) {
        return rem;
      } else {
        const auto n = xa_list_len(it);
        if (al_equal(n, int64_t{4})) {
          return al_cons(al_cons(al_nth(int64_t{3}, it), al_sym("expr")), rem);
        } else if (al_equal(n, int64_t{3})) {
          return al_cons(al_cons(al_nth(int64_t{2}, it), al_sym("pat")), rem);
        } else if (al_equal(n, int64_t{2})) {
          return al_cons(al_cons(al_nth(int64_t{1}, it), al_sym("pat")), rem);
        } else {
          return rem;
        }
      }
    }();
    return xa_trdyn_col_rec_items(al_tail(its), r1);
  }
}

/// Pushes `impl` body entries onto `rem`: `(:type A T)` walks `T` as `'ty`, method definitions as `'expr`.
[[nodiscard]] AlVal xa_trdyn_col_impl(auto es, auto rem) {
  if (!al_is_pair(es)) {
    return rem;
  } else {
    const auto e = al_head(es);
    const auto r1 = [&]() -> AlVal {
      if (al_truthy(xa_trdyn_head_p(e, ":type")) &&
        al_is_pair(al_tail(e)) &&
        al_is_pair(al_tail(al_tail(e)))) {
        return al_cons(al_cons(al_nth(int64_t{2}, e), al_sym("ty")), rem);
      } else {
        return al_cons(al_cons(e, al_sym("expr")), rem);
      }
    }();
    return xa_trdyn_col_impl(al_tail(es), r1);
  }
}

/// Dispatches one expression/form node `x` for `xa-trdyn-collect-m` in `'expr` mode.
[[nodiscard]] AlVal xa_trdyn_col_expr_step(auto x, auto rem, auto acc, auto ctx) {
  if (!(al_is_sym(al_head(x)) && (!al_is_null(al_head(x))))) {
    return xa_trdyn_collect_m(xa_trdyn_push_mode(x, al_sym("expr"), rem), acc, ctx);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(x)));
    const auto args = al_tail(x);
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xa_trdyn_collect_m(rem, acc, ctx);
    } else if (al_truthy(xa_trdyn_qq_form_p(x))) {
      return xa_trdyn_collect_m(
        xa_trdyn_push_mode(xa_trdyn_qq_holes(x, nullptr), al_sym("expr"), rem),
        acc,
        ctx
      );
    } else if (al_truthy(xa_trdyn_pack_form_p(x))) {
      return xa_trdyn_collect_m(
        xa_trdyn_push_mode(al_tail(args), al_sym("expr"), rem),
        al_if(al_truthy(xa_trdyn_ty_name(al_head(args))), [&]() { return acc; }, [&]() { return al_cons(al_head(args), acc); }),
        ctx
      );
    } else if (al_equal(hn, "case") && al_is_pair(args)) {
      return xa_trdyn_collect_m(
        al_cons(al_cons(al_head(args), al_sym("expr")), xa_trdyn_col_case_cls(al_tail(args), rem)),
        acc,
        ctx
      );
    } else if (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) && al_is_pair(args)) {
      return xa_trdyn_collect_m(
        xa_trdyn_col_bnds(al_head(args), xa_trdyn_push_mode(al_tail(args), al_sym("expr"), rem)),
        acc,
        ctx
      );
    } else if (al_truthy(xa_str_in(hn, "mv-let", "bind")) && al_is_pair(args)) {
      return xa_trdyn_collect_m(
        xa_trdyn_col_params(
          al_head(args),
          xa_trdyn_push_mode(al_tail(args), al_sym("expr"), rem)
        ),
        acc,
        ctx
      );
    } else if (al_truthy(xa_str_in(hn, "if-some", "when-some")) && al_is_pair(args)) {
      return xa_trdyn_collect_m(
        xa_trdyn_col_some(al_head(args), xa_trdyn_push_mode(al_tail(args), al_sym("expr"), rem)),
        acc,
        ctx
      );
    } else if (al_equal(hn, "match") && al_is_pair(args)) {
      return xa_trdyn_collect_m(
        al_cons(al_cons(al_head(args), al_sym("expr")), xa_trdyn_col_mcls(al_tail(args), nullptr, rem)),
        acc,
        ctx
      );
    } else if (al_equal(hn, "recv-match")) {
      return xa_trdyn_collect_m(xa_trdyn_col_mcls(args, true, rem), acc, ctx);
    } else if (al_truthy(xa_str_in(hn, "if-match", "when-match")) && al_is_pair(args)) {
      return xa_trdyn_collect_m(
        al_cons(al_cons(al_head(args), al_sym("pat")), xa_trdyn_push_mode(al_tail(args), al_sym("expr"), rem)),
        acc,
        ctx
      );
    } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
      return xa_trdyn_collect_m(
        xa_trdyn_col_params(al_head(args), xa_trdyn_col_sig_tail(al_tail(args), rem)),
        acc,
        ctx
      );
    } else if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto r1 = xa_trdyn_col_params(
        al_nth(int64_t{1}, args),
        xa_trdyn_col_sig_tail(al_tail(al_tail(args)), rem)
      );
      const auto r2 = al_if(al_is_pair(al_head(args)), [&]() { return xa_trdyn_push_mode(al_tail(al_head(args)), al_sym("ty"), r1); }, [&]() { return r1; });
      return xa_trdyn_collect_m(r2, acc, ctx);
    } else if (al_truthy(xa_str_in(hn, "struct", "defstruct")) && al_is_pair(args)) {
      return xa_trdyn_collect_m(xa_trdyn_col_sfields(al_tail(args), rem), acc, ctx);
    } else if (al_equal(hn, "data") && al_is_pair(args)) {
      return xa_trdyn_collect_m(xa_trdyn_col_dvars(al_tail(args), rem), acc, ctx);
    } else if (al_truthy(xa_str_in(hn, "type", "newtype")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xa_trdyn_collect_m(
        al_cons(al_cons(al_nth(int64_t{1}, args), al_sym("ty")), rem),
        acc,
        ctx
      );
    } else if (al_equal(hn, "impl") && al_is_pair(args)) {
      return xa_trdyn_collect_m(xa_trdyn_col_impl(al_tail(args), rem), acc, ctx);
    } else if (al_equal(hn, "__xa_mod_top") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xa_trdyn_collect_m(
        al_cons(al_cons(al_nth(int64_t{1}, args), al_sym("expr")), rem),
        acc,
        ctx
      );
    } else if (al_truthy(xa_str_in(
      hn,
      "__xa_struct_meta",
      "__xa_data_meta",
      "__xa_type_meta",
      "__xa_newtype_meta",
      "__xa_trait_meta",
      "__xa_trait_meta2"
    ))) {
      return xa_trdyn_collect_m(xa_trdyn_push_mode(args, al_sym("ty"), rem), acc, ctx);
    } else if (al_equal(hn, "__xa_uniq") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto q = xa_nth_safe(int64_t{2}, args);
      const auto r1 = al_if((al_truthy(xa_trdyn_head_p(q, "quote")) && al_is_pair(al_tail(q))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, q), al_sym("ty")), rem); }, [&]() { return rem; });
      return xa_trdyn_collect_m(
        al_cons(al_cons(al_nth(int64_t{1}, args), al_sym("expr")), r1),
        acc,
        ctx
      );
    } else if (al_truthy(xa_str_in(hn, "law", "bidi-law", "verify-theorem")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xa_trdyn_collect_m(
        xa_trdyn_col_params(
          al_nth(int64_t{1}, args),
          xa_trdyn_push_mode(al_tail(al_tail(args)), al_sym("expr"), rem)
        ),
        acc,
        ctx
      );
    } else {
      return xa_trdyn_collect_m(xa_trdyn_push_mode(args, al_sym("expr"), rem), acc, ctx);
    }
  }
}

/// Mode-tagged collector of dyn specs: `'ty` recognizes `(dyn spec)` types, `'pat` walks pattern type/default slots,
/// and `'expr` walks declarations/expressions without treating local `(dyn ...)` calls, `let` bindings, or `case`
/// datum lists as dyn types.
[[nodiscard]] AlVal xa_trdyn_collect_m(auto stk, auto acc, auto ctx) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto mode = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(x))) {
      return xa_trdyn_collect_m(rem, acc, ctx);
    } else if (al_eq(mode, al_sym("ty"))) {
      if (al_truthy(xa_trdyn_head_p(x, "quote")) || al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit"))) {
        return xa_trdyn_collect_m(rem, acc, ctx);
      } else if (al_truthy(xa_trdyn_qq_form_p(x))) {
        return xa_trdyn_collect_m(
          xa_trdyn_push_mode(xa_trdyn_qq_holes(x, nullptr), al_sym("expr"), rem),
          acc,
          ctx
        );
      } else if (al_truthy(xa_trdyn_dyn_ty_p(x, ctx))) {
        return xa_trdyn_collect_m(rem, al_cons(al_nth(int64_t{1}, x), acc), ctx);
      } else if (al_truthy(xa_trdyn_pack_form_p(x))) {
        return xa_trdyn_collect_m(
          xa_trdyn_push_mode(al_tail(al_tail(x)), al_sym("expr"), rem),
          al_if(al_truthy(xa_trdyn_ty_name(al_nth(int64_t{1}, x))), [&]() { return acc; }, [&]() { return al_cons(al_nth(int64_t{1}, x), acc); }),
          ctx
        );
      } else {
        return xa_trdyn_collect_m(xa_trdyn_push_mode(x, al_sym("ty"), rem), acc, ctx);
      }
    } else if (al_eq(mode, al_sym("pat"))) {
      if (al_truthy(xa_trdyn_head_p(x, "quote")) || al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit"))) {
        return xa_trdyn_collect_m(rem, acc, ctx);
      } else if (al_truthy(xa_trdyn_head_p(x, ":")) &&
        al_truthy(xa_proper_list_p(x)) &&
        al_equal(xa_list_len(x), int64_t{3})) {
        return xa_trdyn_collect_m(
          al_cons(al_cons(al_nth(int64_t{1}, x), al_sym("pat")), al_cons(al_cons(al_nth(int64_t{2}, x), al_sym("ty")), rem)),
          acc,
          ctx
        );
      } else if (al_truthy(xa_trdyn_head_p(x, "record"))) {
        return xa_trdyn_collect_m(xa_trdyn_col_rec_items(al_tail(x), rem), acc, ctx);
      } else {
        return xa_trdyn_collect_m(xa_trdyn_push_mode(al_tail(x), al_sym("pat"), rem), acc, ctx);
      }
    } else {
      return xa_trdyn_col_expr_step(x, rem, acc, ctx);
    }
  }
}

/// Every dyn spec written in type positions or `(pack-dyn spec e)` coercions of a form list, quoted data and
/// non-type positions (`let` bindings, `case` keys, expression calls) excluded.
[[nodiscard]] AlVal xa_trdyn_collect(auto stk, auto acc, auto ctx) {
  return xa_trdyn_collect_m(xa_trdyn_tag_mode(stk, al_sym("expr"), nullptr), acc, ctx);
}

/// Every dyn spec written inside a list of pure type expressions (e.g. trait record signatures).
[[nodiscard]] AlVal xa_trdyn_collect_ty(auto stk, auto acc, auto ctx) {
  return xa_trdyn_collect_m(xa_trdyn_tag_mode(stk, al_sym("ty"), nullptr), acc, ctx);
}

/// Tests whether a form is a `(dyn spec)` type: the spec names a declared or seeded trait (with `ctx` the symbol
/// `all`, any spec). A list headed by a variable named `dyn`, such as the binding `(dyn (if ...))`, names none.
[[nodiscard]] AlVal xa_trdyn_dyn_ty_p(auto x, auto ctx) {
  return al_and(
    xa_trdyn_head_p(x, "dyn"),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(x)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(al_tail(x))),
            [&]() -> AlVal {
              return al_or(
                al_eq(ctx, al_sym("all")),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto sp = al_nth(int64_t{1}, x);
                    if (al_is_sym(sp) && (!al_is_null(sp))) {
                      return (!(al_is_null(xa_trmp_trec(al_string_downcase(al_str(sp)), ctx))));
                    } else if (al_is_pair(sp) && al_is_sym(al_head(sp)) && (!al_is_null(al_head(sp)))) {
                      return (!(al_is_null(xa_trmp_trec(al_string_downcase(al_str(al_head(sp))), ctx))));
                    } else {
                      return nullptr;
                    }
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

/// Tests whether a form is a `(pack-dyn spec expr)` coercion: exactly two operands, so a `case` clause such as
/// `(pack-dyn t)` that merely names the symbol is never read as one.
[[nodiscard]] AlVal xa_trdyn_pack_form_p(auto x) {
  return al_and(
    xa_trdyn_head_p(x, "pack-dyn"),
    [&]() -> AlVal {
      return (al_is_pair(al_tail(x)) &&
        al_is_pair(al_tail(al_tail(x))) &&
        al_is_null(al_tail(al_tail(al_tail(x)))));
    }
  );
}

/// Tests whether a form is a one-operand `quasiquote` template: its body is data, and only its depth-0 `,` and `,@`
/// holes are code, so a macro emitting `(pack-dyn Trait ,e)` names no trait of the unit that defines the macro.
[[nodiscard]] AlVal xa_trdyn_qq_form_p(auto x) {
  return al_and(
    xa_trdyn_head_p(x, "quasiquote"),
    [&]() -> AlVal {
      return (al_is_pair(al_tail(x)) && al_is_null(al_tail(al_tail(x))));
    }
  );
}

/// Pushes the depth-0 hole expressions of a `quasiquote` template onto a walk stack (the template itself is data).
[[nodiscard]] AlVal xa_trdyn_qq_holes(auto x, auto rest) {
  return xa_append_fast(
    xa_chk_push_qq_unq_raw(al_list(al_cons(al_nth(int64_t{1}, x), int64_t{0})), nullptr),
    rest
  );
}

/// Pushes the elements of a list onto a walk stack (a list's tail is never itself treated as a form, so
/// `(f x dyn (g))` names no dyn type); a dotted tail is pushed as one item.
[[nodiscard]] AlVal xa_trdyn_push_elems(auto x, auto rest) {
  if (al_truthy(xa_proper_list_p(x))) {
    return xa_append_fast(x, rest);
  } else {
    return al_cons(al_head(x), al_cons(al_tail(x), rest));
  }
}

/// Fails on a quoted dyn struct tag written in source (`'|__struct_ dyn:t|`): dyn values are built only by
/// pack-dyn, whose lowering Pass B emits after this check; source naming a generated thunk or stub fails too.
[[nodiscard]] AlVal xa_trdyn_chk_forge(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_trdyn_chk_forge(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (al_len(al_str(al_head(stk))) > int64_t{13}) &&
    al_equal(al_string_downcase(al_sub(al_str(al_head(stk)), int64_t{0}, int64_t{14})), "__struct_ dyn:")) {
    throw std::runtime_error(al_str("Type error: dyn values are built only by pack-dyn"));
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(xa_trdyn_gen_name_p(al_string_downcase(al_str(al_head(stk)))))) {
    throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(al_str(al_head(stk)), " names a compiler-generated dyn thunk or stub"))));
  } else {
    return xa_trdyn_chk_forge(al_tail(stk));
  }
}

/// Tests whether a name is one Pass B generates for dyn thunks (`__xat_dyn_`) or check-copy stubs (`__xat_stub_`).
[[nodiscard]] AlVal xa_trdyn_gen_name_p(auto nm) {
  return (((al_len(nm) > int64_t{10}) && al_equal(al_sub(nm, int64_t{0}, int64_t{10}), "__xat_dyn_")) ||
    ((al_len(nm) > int64_t{11}) && al_equal(al_sub(nm, int64_t{0}, int64_t{11}), "__xat_stub_")));
}

/// Trait-pass gate (`xa-tr-needs-loop`): a form needs Pass A when it writes a `pack-dyn` or a forged dyn tag, so
/// a trait-free unit still gets the unknown-trait and forging diagnostics (a `(dyn T)` type with no trait in
/// scope is left to the type checker, as a list headed by a variable named `dyn` is not a type).
[[nodiscard]] AlVal xa_trdyn_needs_p(auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    if (al_truthy(xa_trdyn_pack_form_p(al_head(stk)))) {
      return true;
    } else {
      return xa_trdyn_needs_p(xa_trdyn_push_elems(al_head(stk), al_tail(stk)), (n + int64_t{1}));
    }
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (al_len(al_str(al_head(stk))) > int64_t{13}) &&
    al_equal(al_string_downcase(al_sub(al_str(al_head(stk)), int64_t{0}, int64_t{14})), "__struct_ dyn:")) {
    return true;
  } else {
    return xa_trdyn_needs_p(al_tail(stk), (n + int64_t{1}));
  }
}

/// Tests whether a form list uses any dyn type or pack-dyn (Pass A's fast-path gate).
[[nodiscard]] AlVal xa_trdyn_forms_use_p(auto forms) {
  return al_is_pair(xa_trdyn_collect(al_list(forms), nullptr, al_sym("all")));
}

/// Nominal type of one dyn spec, validating its trait, effect arguments and bindings.
[[nodiscard]] AlVal xa_trdyn_spec_type(auto spec, auto ctx) {
  const auto p = xa_trdyn_spec_parse_x(spec, ctx);
  const auto trec = xa_trmp_trec(al_nth(int64_t{0}, p), ctx);
  const auto tdisp = xa_tr_trait_disp(al_nth(int64_t{0}, p), ctx);
  [[maybe_unused]] const auto _k = [&]() -> AlVal {
    if (al_is_null(trec)) {
      throw std::runtime_error(al_str(al_cat("Type error: unknown trait ", al_cat(al_nth(int64_t{0}, p), " in a dyn type"))));
    } else {
      return true;
    }
  }();
  const auto n = xa_list_len(xa_tref_trec_eps(trec));
  [[maybe_unused]] const auto _n = [&]() -> AlVal {
    if (xa_list_len(al_nth(int64_t{1}, p)) > n) {
      throw std::runtime_error(al_str(al_cat("Type error: (dyn ", al_cat(tdisp, al_cat(") gives more effect arguments than trait ", al_cat(tdisp, " declares"))))));
    } else {
      return true;
    }
  }();
  const auto sets = xa_trdyn_spec_sets(al_nth(int64_t{1}, p), n, tdisp, nullptr);
  return xa_trdyn_nom_type(
    xa_trdyn_nom_name(al_nth(int64_t{0}, p), al_nth(int64_t{2}, p)),
    xa_trdyn_render_all(sets, nullptr)
  );
}

/// One metadata-only struct record per distinct dyn nominal the specs name, after the object-safety and binding
/// checks; returns `(names-avl . metas)`.
[[nodiscard]] AlVal xa_trdyn_metas(auto specs, auto ctx, auto seen, auto acc) {
  if (al_is_null(specs)) {
    return al_cons(seen, al_reverse(acc));
  } else {
    const auto p = xa_trdyn_spec_parse_x(al_head(specs), ctx);
    const auto nm = xa_trdyn_nom_name(al_nth(int64_t{0}, p), al_nth(int64_t{2}, p));
    if (al_truthy(xa_sb_has_p(nm, seen))) {
      return xa_trdyn_metas(al_tail(specs), ctx, seen, acc);
    } else {
      [[maybe_unused]] const auto _t = xa_trdyn_spec_type(al_head(specs), ctx);
      return xa_trdyn_metas(
        al_tail(specs),
        ctx,
        xa_avl_put(nm, true, seen),
        al_cons(xa_trdyn_struct_meta(al_nth(int64_t{0}, p), al_nth(int64_t{2}, p), nm, ctx), acc)
      );
    }
  }
}

/// The `(__xa_struct_meta " dyn:<t>" ...)` record of one nominal: slot 1 the receiver (`any`), then one field per
/// slot-order method typed `(fn (any A2 ...) R E)`, the trait's effect parameters its own. The thunk's own dyn
/// parameter is written `any` here so it adds no negative occurrence: the effect variance is the trait's.
[[nodiscard]] AlVal xa_trdyn_struct_meta(auto tlow, auto binds, auto nm, auto ctx) {
  const auto trec = xa_trmp_trec(tlow, ctx);
  const auto tdisp = xa_tr_trait_disp(tlow, ctx);
  const auto order = xa_trdyn_slot_order(tlow, ctx);
  const auto ub = xa_trdyn_unbound_assoc(order, binds, ctx);
  [[maybe_unused]] const auto _ub = [&]() -> AlVal {
    if (al_is_null(ub)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: (dyn ", al_cat(tdisp, al_cat(") must bind associated type ", al_cat(al_head(ub), al_cat(" used by method ", al_cat(al_tail(ub), al_cat("; write (dyn (", al_cat(tdisp, al_cat(" (= (", al_cat(al_head(ub), ") T)))"))))))))))));
    }
  }();
  [[maybe_unused]] const auto _s = xa_trdyn_chk_safe(tlow, binds, ctx, int64_t{0});
  const auto eps = xa_tref_trec_eps(trec);
  const auto raws = al_cons(al_sym("any"), xa_trdyn_field_types(order, al_sym("any"), binds, ctx, nullptr));
  return al_list(
    al_sym("__xa_struct_meta"),
    nm,
    xa_list_len(raws),
    al_cons("any", xa_trdyn_fn_kinds(al_tail(raws), nullptr)),
    xa_list_len(eps),
    raws,
    eps
  );
}

/// `"fn"` kind strings, one per thunk field.
[[nodiscard]] AlVal xa_trdyn_fn_kinds(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_trdyn_fn_kinds(al_tail(xs), al_cons("fn", acc));
  }
}

/// Thunk field types of the slot-order methods.
[[nodiscard]] AlVal xa_trdyn_field_types(auto order, auto selft, auto binds, auto ctx, auto acc) {
  if (al_is_null(order)) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_field_types(
      al_tail(order),
      selft,
      binds,
      ctx,
      al_cons(xa_trdyn_method_fty(al_head(order), selft, binds, ctx, nullptr), acc)
    );
  }
}

/// Function type of one slot's thunk: the dyn value, then the method's other parameters, its result and clause,
/// all with bound associated types substituted and the effect clause under `sigma` (nil keeps variables).
[[nodiscard]] AlVal xa_trdyn_method_fty(auto ent, auto selft, auto binds, auto ctx, auto sigma) {
  const auto r = al_tail(ent);
  const auto tp = al_head(xa_trmp_trec_tps(xa_trmp_trec(al_head(ent), ctx)));
  const auto ps = xa_tref_subst(
    xa_trdyn_bind_tys(
      xa_tref_ptys(al_tail(al_nth(int64_t{2}, r)), nullptr),
      binds,
      tp,
      nullptr
    ),
    sigma
  );
  const auto ret = xa_tref_subst(xa_trdyn_bind_ty(al_nth(int64_t{3}, r), binds, tp), sigma);
  return al_list(
    al_sym("fn"),
    al_cons(selft, ps),
    ret,
    xa_tref_render(xa_tref_norm(al_nth(int64_t{4}, r), sigma))
  );
}

/// Rewrites `(dyn spec)` to its nominal type inside a pure type expression.
[[nodiscard]] AlVal xa_trdyn_rw_ty(auto x, auto ctx) {
  if (al_is_null(al_is_pair(x))) {
    return x;
  } else if (al_truthy(xa_trdyn_head_p(x, "quote")) || al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit"))) {
    return x;
  } else if (al_truthy(xa_trdyn_qq_form_p(x))) {
    return al_list(al_head(x), xa_trdyn_rw_qq(al_nth(int64_t{1}, x), int64_t{0}, ctx));
  } else if (al_truthy(xa_trdyn_dyn_ty_p(x, ctx))) {
    return xa_trdyn_spec_type(al_nth(int64_t{1}, x), ctx);
  } else if (al_truthy(xa_trdyn_pack_form_p(x))) {
    return al_cons(al_head(x), al_cons(xa_trdyn_nominal(al_nth(int64_t{1}, x), ctx), xa_trdyn_rw_elems(al_tail(al_tail(x)), ctx, nullptr)));
  } else {
    return xa_trdyn_rw_ty_elems(x, ctx, nullptr);
  }
}

/// Rewrites each element of a type list in `'ty` mode, preserving dotted tails.
[[nodiscard]] AlVal xa_trdyn_rw_ty_elems(auto xs, auto ctx, auto acc) {
  if (al_is_pair(xs)) {
    return xa_trdyn_rw_ty_elems(al_tail(xs), ctx, al_cons(xa_trdyn_rw_ty1(al_head(xs), ctx), acc));
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Indirection keeping `xa-trdyn-rw-ty` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trdyn_rw_ty1(auto x, auto ctx) {
  return xa_trdyn_rw_ty(x, ctx);
}

/// Rewrites typed parameter entries `((x T [pred...]) x ...)` (`T` as type, preds as expr).
[[nodiscard]] AlVal xa_trdyn_rw_params(auto ps, auto ctx, auto acc) {
  if (!al_is_pair(ps)) {
    return xa_rev_prepend(acc, ps);
  } else {
    const auto p = al_head(ps);
    const auto np = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xa_trdyn_rw_ty1(al_nth(int64_t{1}, p), ctx), xa_trdyn_rw_elems(al_tail(al_tail(p)), ctx, nullptr))); }, [&]() { return p; });
    return xa_trdyn_rw_params(al_tail(ps), ctx, al_cons(np, acc));
  }
}

/// Rewrites `let`/`let*`/`par-let` bindings (plain `(v rhs)` keeps `v` verbatim; typed `((v T [pred...]) rhs)` rewrites `T`).
[[nodiscard]] AlVal xa_trdyn_rw_bnds(auto bs, auto ctx, auto acc) {
  if (!al_is_pair(bs)) {
    return xa_rev_prepend(acc, bs);
  } else {
    const auto b = al_head(bs);
    const auto nb = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
        const auto nlhs = al_if((al_is_pair(al_head(b)) && al_is_pair(al_tail(al_head(b)))), [&]() { return al_cons(al_head(al_head(b)), al_cons(xa_trdyn_rw_ty1(al_nth(int64_t{1}, al_head(b)), ctx), xa_trdyn_rw_elems(al_tail(al_tail(al_head(b))), ctx, nullptr))); }, [&]() { return al_head(b); });
        return al_list(nlhs, xa_trdyn_rw1(al_nth(int64_t{1}, b), ctx));
      } else {
        return xa_trdyn_rw1(b, ctx);
      }
    }();
    return xa_trdyn_rw_bnds(al_tail(bs), ctx, al_cons(nb, acc));
  }
}

/// Rewrites `if-some`/`when-some` binding spec.
[[nodiscard]] AlVal xa_trdyn_rw_some(auto spec, auto ctx) {
  if (!al_is_pair(spec)) {
    return spec;
  } else if (al_is_sym(al_head(spec))) {
    return al_head(xa_trdyn_rw_bnds(al_list(spec), ctx, nullptr));
  } else if (al_is_pair(al_head(spec)) &&
    al_is_pair(al_tail(spec)) &&
    al_is_null(al_tail(al_tail(spec))) &&
    al_is_sym(al_head(al_head(spec))) &&
    al_is_pair(al_tail(al_head(spec))) &&
    al_is_null(al_tail(al_tail(al_head(spec)))) &&
    (!(al_is_pair(al_nth(int64_t{1}, spec)) &&
      al_is_pair(al_tail(al_nth(int64_t{1}, spec))) &&
      al_is_null(al_tail(al_tail(al_nth(int64_t{1}, spec))))))) {
    return al_head(xa_trdyn_rw_bnds(al_list(spec), ctx, nullptr));
  } else {
    return xa_trdyn_rw_bnds(spec, ctx, nullptr);
  }
}

/// Rewrites `[-> ret] body...` tail of `def`/`lambda`.
[[nodiscard]] AlVal xa_trdyn_rw_sig_tail(auto xs, auto ctx) {
  if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_str(al_head(xs)), "->") &&
    al_is_pair(al_tail(xs))) {
    return al_cons(al_head(xs), al_cons(xa_trdyn_rw_ty1(al_nth(int64_t{1}, xs), ctx), xa_trdyn_rw_elems(al_tail(al_tail(xs)), ctx, nullptr)));
  } else {
    return xa_trdyn_rw_elems(xs, ctx, nullptr);
  }
}

/// Indirection keeping `xa-trdyn-rw-sfields` free of non-tail direct self-recursion on wrapped field lists.
[[nodiscard]] AlVal xa_trdyn_rw_sfields1(auto fs, auto ctx) {
  return xa_trdyn_rw_sfields(fs, ctx, nullptr);
}

/// Rewrites `struct`/`defstruct` or `data`-variant field specs.
[[nodiscard]] AlVal xa_trdyn_rw_sfields(auto fs, auto ctx, auto acc) {
  if (!al_is_pair(fs)) {
    return xa_rev_prepend(acc, fs);
  } else {
    const auto f = al_head(fs);
    const auto nf = [&]() -> AlVal {
      if (!al_is_pair(f)) {
        return f;
      } else if (al_is_pair(al_head(f))) {
        return xa_trdyn_rw_sfields1(f, ctx);
      } else if (al_is_pair(al_tail(f))) {
        return al_cons(al_head(f), al_cons(xa_trdyn_rw_ty1(al_nth(int64_t{1}, f), ctx), xa_trdyn_rw_elems(al_tail(al_tail(f)), ctx, nullptr)));
      } else {
        return f;
      }
    }();
    return xa_trdyn_rw_sfields(al_tail(fs), ctx, al_cons(nf, acc));
  }
}

/// Rewrites `data` variant specs `(V field...)`.
[[nodiscard]] AlVal xa_trdyn_rw_dvars(auto vs, auto ctx, auto acc) {
  if (!al_is_pair(vs)) {
    return xa_rev_prepend(acc, vs);
  } else {
    const auto v = al_head(vs);
    const auto nv = al_if(al_is_pair(v), [&]() { return al_cons(al_head(v), xa_trdyn_rw_sfields(al_tail(v), ctx, nullptr)); }, [&]() { return v; });
    return xa_trdyn_rw_dvars(al_tail(vs), ctx, al_cons(nv, acc));
  }
}

/// Rewrites `case` clause bodies while keeping each clause's literal datum key head verbatim.
[[nodiscard]] AlVal xa_trdyn_rw_case_cls(auto cls, auto ctx, auto acc) {
  if (!al_is_pair(cls)) {
    return xa_rev_prepend(acc, cls);
  } else {
    const auto cl = al_head(cls);
    const auto ncl = al_if(al_is_pair(cl), [&]() { return al_cons(al_head(cl), xa_trdyn_rw_elems(al_tail(cl), ctx, nullptr)); }, [&]() { return cl; });
    return xa_trdyn_rw_case_cls(al_tail(cls), ctx, al_cons(ncl, acc));
  }
}

/// Rewrites a pattern: `(: inner T)` rewrites `T` as type, `(record ...)` defaults as expr, sub-patterns as pat.
[[nodiscard]] AlVal xa_trdyn_rw_pat(auto p, auto ctx) {
  if (!al_is_pair(p)) {
    return p;
  } else if (al_truthy(xa_trdyn_head_p(p, "quote")) || al_truthy(xa_trdyn_head_p(p, "__xa_vec_lit"))) {
    return p;
  } else if (al_truthy(xa_trdyn_head_p(p, ":")) &&
    al_truthy(xa_proper_list_p(p)) &&
    al_equal(xa_list_len(p), int64_t{3})) {
    return al_list(
      al_head(p),
      xa_trdyn_rw_pat1(al_nth(int64_t{1}, p), ctx),
      xa_trdyn_rw_ty1(al_nth(int64_t{2}, p), ctx)
    );
  } else if (al_truthy(xa_trdyn_head_p(p, "record"))) {
    return al_cons(al_head(p), xa_trdyn_rw_rec_items(al_tail(p), ctx, nullptr));
  } else {
    return al_cons(al_head(p), xa_trdyn_rw_pat_elems(al_tail(p), ctx, nullptr));
  }
}

/// Indirection keeping `xa-trdyn-rw-pat` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trdyn_rw_pat1(auto p, auto ctx) {
  return xa_trdyn_rw_pat(p, ctx);
}

/// Rewrites sub-pattern list elements in `'pat` mode.
[[nodiscard]] AlVal xa_trdyn_rw_pat_elems(auto xs, auto ctx, auto acc) {
  if (al_is_pair(xs)) {
    return xa_trdyn_rw_pat_elems(
      al_tail(xs),
      ctx,
      al_cons(xa_trdyn_rw_pat1(al_head(xs), ctx), acc)
    );
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Rewrites `(record ...)` pattern field items.
[[nodiscard]] AlVal xa_trdyn_rw_rec_items(auto its, auto ctx, auto acc) {
  if (!al_is_pair(its)) {
    return xa_rev_prepend(acc, its);
  } else {
    const auto it = al_head(its);
    const auto nit = [&]() -> AlVal {
      if (!(al_is_pair(it) && al_truthy(xa_proper_list_p(it)))) {
        return it;
      } else {
        const auto n = xa_list_len(it);
        if (al_equal(n, int64_t{4})) {
          return al_list(
            al_nth(int64_t{0}, it),
            al_nth(int64_t{1}, it),
            al_nth(int64_t{2}, it),
            xa_trdyn_rw1(al_nth(int64_t{3}, it), ctx)
          );
        } else if (al_equal(n, int64_t{3})) {
          return al_list(
            al_nth(int64_t{0}, it),
            al_nth(int64_t{1}, it),
            xa_trdyn_rw_pat1(al_nth(int64_t{2}, it), ctx)
          );
        } else if (al_equal(n, int64_t{2})) {
          return al_list(al_nth(int64_t{0}, it), xa_trdyn_rw_pat1(al_nth(int64_t{1}, it), ctx));
        } else {
          return it;
        }
      }
    }();
    return xa_trdyn_rw_rec_items(al_tail(its), ctx, al_cons(nit, acc));
  }
}

/// Rewrites `match` / `recv-match` clauses.
[[nodiscard]] AlVal xa_trdyn_rw_mcls(auto cls, auto recv_p, auto ctx, auto acc) {
  if (!al_is_pair(cls)) {
    return xa_rev_prepend(acc, cls);
  } else {
    const auto cl = al_head(cls);
    const auto ncl = [&]() -> AlVal {
      if (al_is_pair(cl)) {
        const auto pat = al_head(cl);
        return al_cons(al_if((al_truthy(recv_p) && al_truthy(xa_trdyn_head_p(pat, ":after"))), [&]() { return al_cons(al_head(pat), xa_trdyn_rw_elems(al_tail(pat), ctx, nullptr)); }, [&]() { return xa_trdyn_rw_pat1(pat, ctx); }), xa_trdyn_rw_elems(al_tail(cl), ctx, nullptr));
      } else {
        return cl;
      }
    }();
    return xa_trdyn_rw_mcls(al_tail(cls), recv_p, ctx, al_cons(ncl, acc));
  }
}

/// Rewrites `impl` body entries (`(:type A T)` rewrites `T` as type, methods as forms).
[[nodiscard]] AlVal xa_trdyn_rw_impl(auto es, auto ctx, auto acc) {
  if (!al_is_pair(es)) {
    return xa_rev_prepend(acc, es);
  } else {
    const auto e = al_head(es);
    const auto ne = [&]() -> AlVal {
      if (al_truthy(xa_trdyn_head_p(e, ":type")) &&
        al_is_pair(al_tail(e)) &&
        al_is_pair(al_tail(al_tail(e)))) {
        return al_list(
          al_nth(int64_t{0}, e),
          al_nth(int64_t{1}, e),
          xa_trdyn_rw_ty1(al_nth(int64_t{2}, e), ctx)
        );
      } else {
        return xa_trdyn_rw1(e, ctx);
      }
    }();
    return xa_trdyn_rw_impl(al_tail(es), ctx, al_cons(ne, acc));
  }
}

/// Rewrites `(dyn spec)` in type positions and `(pack-dyn spec e)` in expressions of a form/expression tree,
/// leaving quoted data, quasiquote templates (outside holes), `case` datum lists, `let` binder pairs, and
/// expression calls `(dyn ...)` untouched.
[[nodiscard]] AlVal xa_trdyn_rw(auto x, auto ctx) {
  if (al_is_null(al_is_pair(x))) {
    return x;
  } else if (!(al_is_sym(al_head(x)) && (!al_is_null(al_head(x))))) {
    return xa_trdyn_rw_elems(x, ctx, nullptr);
  } else {
    const auto hd = al_head(x);
    const auto hn = al_string_downcase(al_str(al_head(x)));
    const auto args = al_tail(x);
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return x;
    } else if (al_truthy(xa_trdyn_qq_form_p(x))) {
      return al_list(hd, xa_trdyn_rw_qq(al_head(args), int64_t{0}, ctx));
    } else if (al_truthy(xa_trdyn_pack_form_p(x))) {
      return al_cons(hd, al_cons(xa_trdyn_nominal(al_head(args), ctx), xa_trdyn_rw_elems(al_tail(args), ctx, nullptr)));
    } else if (al_equal(hn, "case") && al_is_pair(args)) {
      return al_cons(hd, al_cons(xa_trdyn_rw1(al_head(args), ctx), xa_trdyn_rw_case_cls(al_tail(args), ctx, nullptr)));
    } else if (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) && al_is_pair(args)) {
      return al_cons(hd, al_cons(xa_trdyn_rw_bnds(al_head(args), ctx, nullptr), xa_trdyn_rw_elems(al_tail(args), ctx, nullptr)));
    } else if (al_truthy(xa_str_in(hn, "mv-let", "bind")) && al_is_pair(args)) {
      return al_cons(hd, al_cons(xa_trdyn_rw_params(al_head(args), ctx, nullptr), xa_trdyn_rw_elems(al_tail(args), ctx, nullptr)));
    } else if (al_truthy(xa_str_in(hn, "if-some", "when-some")) && al_is_pair(args)) {
      return al_cons(hd, al_cons(xa_trdyn_rw_some(al_head(args), ctx), xa_trdyn_rw_elems(al_tail(args), ctx, nullptr)));
    } else if (al_equal(hn, "match") && al_is_pair(args)) {
      return al_cons(hd, al_cons(xa_trdyn_rw1(al_head(args), ctx), xa_trdyn_rw_mcls(al_tail(args), nullptr, ctx, nullptr)));
    } else if (al_equal(hn, "recv-match")) {
      return al_cons(hd, xa_trdyn_rw_mcls(args, true, ctx, nullptr));
    } else if (al_truthy(xa_str_in(hn, "if-match", "when-match")) && al_is_pair(args)) {
      return al_cons(hd, al_cons(xa_trdyn_rw_pat1(al_head(args), ctx), xa_trdyn_rw_elems(al_tail(args), ctx, nullptr)));
    } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
      return al_cons(hd, al_cons(xa_trdyn_rw_params(al_head(args), ctx, nullptr), xa_trdyn_rw_sig_tail(al_tail(args), ctx)));
    } else if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      const auto nhdr = al_if(al_is_pair(al_head(args)), [&]() { return al_cons(al_head(al_head(args)), xa_trdyn_rw_ty_elems(al_tail(al_head(args)), ctx, nullptr)); }, [&]() { return al_head(args); });
      return al_cons(hd, al_cons(nhdr, al_cons(xa_trdyn_rw_params(al_nth(int64_t{1}, args), ctx, nullptr), xa_trdyn_rw_sig_tail(al_tail(al_tail(args)), ctx))));
    } else if (al_truthy(xa_str_in(hn, "struct", "defstruct")) && al_is_pair(args)) {
      return al_cons(hd, al_cons(al_head(args), xa_trdyn_rw_sfields(al_tail(args), ctx, nullptr)));
    } else if (al_equal(hn, "data") && al_is_pair(args)) {
      return al_cons(hd, al_cons(al_head(args), xa_trdyn_rw_dvars(al_tail(args), ctx, nullptr)));
    } else if (al_truthy(xa_str_in(hn, "type", "newtype")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return al_cons(hd, al_cons(al_head(args), al_cons(xa_trdyn_rw_ty1(al_nth(int64_t{1}, args), ctx), al_tail(al_tail(args)))));
    } else if (al_equal(hn, "impl") && al_is_pair(args)) {
      return al_cons(hd, al_cons(al_head(args), xa_trdyn_rw_impl(al_tail(args), ctx, nullptr)));
    } else if (al_equal(hn, "__xa_mod_top") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      return al_list(hd, al_head(args), xa_trdyn_rw1(al_nth(int64_t{1}, args), ctx));
    } else if (al_truthy(xa_str_in(
      hn,
      "__xa_struct_meta",
      "__xa_data_meta",
      "__xa_type_meta",
      "__xa_newtype_meta",
      "__xa_trait_meta",
      "__xa_trait_meta2"
    ))) {
      return al_cons(hd, xa_trdyn_rw_ty_elems(args, ctx, nullptr));
    } else if (al_equal(hn, "__xa_uniq") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto q = xa_nth_safe(int64_t{2}, args);
      const auto nq = al_if((al_truthy(xa_trdyn_head_p(q, "quote")) && al_is_pair(al_tail(q))), [&]() { return al_list(al_head(q), xa_trdyn_rw_ty1(al_nth(int64_t{1}, q), ctx)); }, [&]() { return q; });
      if (al_is_pair(al_tail(al_tail(args)))) {
        return al_cons(hd, al_cons(al_head(args), al_cons(xa_trdyn_rw1(al_nth(int64_t{1}, args), ctx), al_cons(nq, al_tail(al_tail(al_tail(args)))))));
      } else {
        return al_list(hd, al_head(args), xa_trdyn_rw1(al_nth(int64_t{1}, args), ctx));
      }
    } else if (al_truthy(xa_str_in(hn, "law", "bidi-law", "verify-theorem")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return al_cons(hd, al_cons(al_head(args), al_cons(xa_trdyn_rw_params(al_nth(int64_t{1}, args), ctx, nullptr), xa_trdyn_rw_elems(al_tail(al_tail(args)), ctx, nullptr))));
    } else {
      return al_cons(hd, xa_trdyn_rw_elems(args, ctx, nullptr));
    }
  }
}

/// Rewrites each element of a list (never its tails as forms), keeping a dotted tail as written.
[[nodiscard]] AlVal xa_trdyn_rw_elems(auto xs, auto ctx, auto acc) {
  if (al_is_pair(xs)) {
    return xa_trdyn_rw_elems(al_tail(xs), ctx, al_cons(xa_trdyn_rw1(al_head(xs), ctx), acc));
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Indirection keeping `xa-trdyn-rw` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trdyn_rw1(auto x, auto ctx) {
  return xa_trdyn_rw(x, ctx);
}

/// Rebuilds a quasiquote template at nesting `depth`, rewriting only its depth-0 `,` / `,@` holes as code; nested
/// templates step the depth exactly as `xa-chk-push-qq-unq-raw` does, and `__xa_vec_lit` elements stay elements.
[[nodiscard]] AlVal xa_trdyn_rw_qq(auto x, auto depth, auto ctx) {
  if (al_is_null(al_is_pair(x))) {
    return x;
  } else if ((al_truthy(xa_trdyn_head_p(x, "unquote")) ||
      al_truthy(xa_trdyn_head_p(x, "unquote-splicing"))) &&
    al_is_pair(al_tail(x)) &&
    al_is_null(al_tail(al_tail(x)))) {
    return al_list(
      al_head(x),
      al_if(al_equal(depth, int64_t{0}), [&]() { return xa_trdyn_rw1(al_nth(int64_t{1}, x), ctx); }, [&]() { return xa_trdyn_rw_qq1(al_nth(int64_t{1}, x), (depth - int64_t{1}), ctx); })
    );
  } else if (al_truthy(xa_trdyn_qq_form_p(x))) {
    return al_list(al_head(x), xa_trdyn_rw_qq1(al_nth(int64_t{1}, x), (depth + int64_t{1}), ctx));
  } else if (al_truthy(xa_trdyn_head_p(x, "__xa_vec_lit"))) {
    return al_cons(al_head(x), xa_trdyn_rw_qq_elems(al_tail(x), depth, ctx, nullptr));
  } else {
    return al_cons(xa_trdyn_rw_qq1(al_head(x), depth, ctx), xa_trdyn_rw_qq1(al_tail(x), depth, ctx));
  }
}

/// Rebuilds each element of a quasiquoted `__xa_vec_lit` element list, keeping a dotted tail as written.
[[nodiscard]] AlVal xa_trdyn_rw_qq_elems(auto xs, auto depth, auto ctx, auto acc) {
  if (al_is_pair(xs)) {
    return xa_trdyn_rw_qq_elems(
      al_tail(xs),
      depth,
      ctx,
      al_cons(xa_trdyn_rw_qq1(al_head(xs), depth, ctx), acc)
    );
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Indirection keeping `xa-trdyn-rw-qq` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trdyn_rw_qq1(auto x, auto depth, auto ctx) {
  return xa_trdyn_rw_qq(x, depth, ctx);
}

/// Pass A entry (Section 4.2): checks object safety for every trait a dyn type or pack-dyn names, prepends one
/// metadata-only struct record per nominal (no constructor, predicate or accessor) and rewrites dyn types; takes
/// and returns Pass A's `(forms . ctx)`, recording each nominal's spec in `ctx` for Pass B.
[[nodiscard]] AlVal xa_trdyn_pass_a(auto forms0, auto r) {
  const auto forms = al_head(r);
  const auto ctx0 = al_tail(r);
  [[maybe_unused]] const auto _fg = xa_trdyn_chk_forge(al_list(forms));
  const auto tns = xa_trdyn_trait_names(
    forms0,
    [&]() -> AlVal {
      const auto h = xa_avl_get(" ?ifm", ctx0);
      if (al_truthy(h)) {
        return al_tail(h);
      } else {
        return nullptr;
      }
    }(),
    nullptr
  );
  const auto notes = xa_trmp_notes(ctx0);
  const auto specs = xa_trdyn_collect(
    al_list(forms),
    xa_trdyn_ab_specs(notes, ctx0, xa_trdyn_trec_specs(tns, ctx0, nullptr)),
    ctx0
  );
  if (al_is_null(specs)) {
    return r;
  } else {
    const auto ctx = xa_trdyn_rw_ab_all(notes, ctx0, xa_trdyn_rw_trecs(tns, ctx0, ctx0));
    const auto mr = xa_trdyn_metas(al_reverse(specs), ctx, nullptr, nullptr);
    return al_cons(xa_append_fast(al_tail(mr), xa_trdyn_rw(forms, ctx)), xa_trdyn_note_noms(specs, ctx));
  }
}

/// Lowercase names of the traits a unit declares (its `trait` forms) and seeds (sibling trait records).
[[nodiscard]] AlVal xa_trdyn_trait_names(auto forms, auto ifm, auto acc) {
  if (al_is_pair(forms)) {
    const auto f = al_head(forms);
    const auto h = al_if((al_truthy(xa_trdyn_head_p(f, "trait")) && al_is_pair(al_tail(f))), [&]() { return al_nth(int64_t{1}, f); }, [&]() { return nullptr; });
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(h) && (!al_is_null(h))) {
        return h;
      } else if (al_is_pair(h) && al_is_sym(al_head(h))) {
        return al_head(h);
      } else {
        return nullptr;
      }
    }();
    return xa_trdyn_trait_names(
      al_tail(forms),
      ifm,
      al_if(al_truthy(nm), [&]() { return al_cons(al_string_downcase(al_str(nm)), acc); }, [&]() { return acc; })
    );
  } else if (al_is_pair(ifm)) {
    const auto m = al_head(ifm);
    return xa_trdyn_trait_names(
      nullptr,
      al_tail(ifm),
      [&]() -> AlVal {
        if ((al_truthy(xa_trdyn_head_p(m, "__xa_trait_meta2")) ||
            al_truthy(xa_trdyn_head_p(m, "__xa_trait_meta"))) &&
          al_is_pair(al_tail(m)) &&
          al_is_str(al_nth(int64_t{1}, m))) {
          return al_cons(al_string_downcase(al_nth(int64_t{1}, m)), acc);
        } else {
          return acc;
        }
      }()
    );
  } else {
    return acc;
  }
}

/// Dyn specs written in the trait records' method signatures (Pass A lowers trait forms into records before
/// the dyn rewrite, so their dyn types need the nominal structs too).
[[nodiscard]] AlVal xa_trdyn_trec_specs(auto tns, auto ctx, auto acc) {
  if (al_is_null(tns)) {
    return acc;
  } else {
    return xa_trdyn_trec_specs(
      al_tail(tns),
      ctx,
      xa_trdyn_collect_ty(xa_trdyn_trec_types(xa_trmp_trec(al_head(tns), ctx)), acc, ctx)
    );
  }
}

/// Every method parameter and result type of a trait record (slot 2 holds the method records
/// `(_ name ((param . type) ...) ret ...)`).
[[nodiscard]] AlVal xa_trdyn_trec_types(auto trec) {
  return xa_trdyn_mrec_types(
    al_if(al_is_pair(trec), [&]() { return xa_nth_safe(int64_t{2}, trec); }, [&]() { return nullptr; }),
    nullptr
  );
}

/// Parameter and result types of a list of method records.
[[nodiscard]] AlVal xa_trdyn_mrec_types(auto recs, auto acc) {
  if (al_is_null(al_is_pair(recs))) {
    return acc;
  } else {
    const auto r = al_head(recs);
    return xa_trdyn_mrec_types(
      al_tail(recs),
      al_if((al_is_pair(r) && al_is_pair(al_tail(r)) && al_is_pair(al_tail(al_tail(r)))), [&]() { return al_cons(xa_nth_safe(int64_t{3}, r), xa_trdyn_ptypes(al_nth(int64_t{2}, r), acc)); }, [&]() { return acc; })
    );
  }
}

/// Types of `(param . type)` pairs.
[[nodiscard]] AlVal xa_trdyn_ptypes(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return acc;
  } else {
    return xa_trdyn_ptypes(
      al_tail(ps),
      al_if(al_is_pair(al_head(ps)), [&]() { return al_cons(al_tail(al_head(ps)), acc); }, [&]() { return acc; })
    );
  }
}

/// A trait record with the dyn types of its method parameters and results rewritten to nominals.
[[nodiscard]] AlVal xa_trdyn_rw_trec(auto trec, auto ctx) {
  return xa_tref_put_nth(
    trec,
    int64_t{2},
    xa_trdyn_rw_mrecs(al_nth(int64_t{2}, trec), ctx, nullptr),
    nullptr
  );
}

/// Method records with their parameter types and result rewritten.
[[nodiscard]] AlVal xa_trdyn_rw_mrecs(auto recs, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(recs))) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(recs);
    return xa_trdyn_rw_mrecs(
      al_tail(recs),
      ctx,
      al_cons([&]() -> AlVal {
        if (al_is_pair(r) &&
          al_is_pair(al_tail(r)) &&
          al_is_pair(al_tail(al_tail(r))) &&
          al_is_pair(al_tail(al_tail(al_tail(r))))) {
          return xa_tref_put_nth(
            xa_tref_put_nth(
              r,
              int64_t{2},
              xa_trdyn_rw_ps(al_nth(int64_t{2}, r), ctx, nullptr),
              nullptr
            ),
            int64_t{3},
            xa_trdyn_rw_ty(al_nth(int64_t{3}, r), ctx),
            nullptr
          );
        } else {
          return r;
        }
      }(), acc)
    );
  }
}

/// `(param . type)` pairs with each type rewritten.
[[nodiscard]] AlVal xa_trdyn_rw_ps(auto ps, auto ctx, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_rw_ps(
      al_tail(ps),
      ctx,
      al_cons(al_if(al_is_pair(al_head(ps)), [&]() { return al_cons(al_head(al_head(ps)), xa_trdyn_rw_ty(al_tail(al_head(ps)), ctx)); }, [&]() { return al_head(ps); }), acc)
    );
  }
}

/// Rewrites the dyn types inside every listed trait record that has one, so trait method signatures compare
/// against the nominal types callers use.
[[nodiscard]] AlVal xa_trdyn_rw_trecs(auto tns, auto ctx0, auto ctx) {
  if (al_is_null(tns)) {
    return ctx;
  } else {
    const auto tr = xa_trmp_trec(al_head(tns), ctx0);
    return xa_trdyn_rw_trecs(
      al_tail(tns),
      ctx0,
      al_if((al_is_null(tr) || al_is_null(xa_trdyn_collect_ty(xa_trdyn_trec_types(tr), nullptr, ctx0))), [&]() { return ctx; }, [&]() { return xa_avl_put(al_cat("t:", al_head(tns)), xa_trdyn_rw_trec(tr, ctx0), ctx); })
    );
  }
}

/// Collects dyn specs written in local impls' associated-type bindings (`(:type A (dyn T))`), which Pass A lowered
/// into `ctx` before `xa-trdyn-pass-a` ran.
[[nodiscard]] AlVal xa_trdyn_ab_specs(auto notes, auto ctx, auto acc) {
  if (al_is_null(notes)) {
    return acc;
  } else {
    return xa_trdyn_ab_specs(
      al_tail(notes),
      ctx,
      xa_trdyn_ab_bind_specs(al_nth(int64_t{6}, al_head(notes)), ctx, acc)
    );
  }
}

/// Collects dyn specs from one `(name . type)` associated-type binding list.
[[nodiscard]] AlVal xa_trdyn_ab_bind_specs(auto bs, auto ctx, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_trdyn_ab_bind_specs(
      al_tail(bs),
      ctx,
      xa_trdyn_collect_ty(al_list(al_tail(al_head(bs))), acc, ctx)
    );
  }
}

/// Rewrites `(dyn ...)` inside a `(name . type)` associated-type binding list.
[[nodiscard]] AlVal xa_trdyn_rw_ab_binds(auto bs, auto ctx, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_rw_ab_binds(
      al_tail(bs),
      ctx,
      al_cons(al_cons(al_head(al_head(bs)), xa_trdyn_rw_ty(al_tail(al_head(bs)), ctx)), acc)
    );
  }
}

/// Rewrites associated-type bindings inside `pp:<trait>` parameterized impl records.
[[nodiscard]] AlVal xa_trdyn_rw_pp_recs(auto recs, auto ctx, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto rec = al_head(recs);
    return xa_trdyn_rw_pp_recs(
      al_tail(recs),
      ctx,
      al_cons([&]() -> AlVal {
        if (al_is_null(al_nth(int64_t{3}, rec))) {
          return rec;
        } else {
          return xa_tref_put_nth(
            rec,
            int64_t{3},
            xa_trdyn_rw_ab_binds(al_nth(int64_t{3}, rec), ctx, nullptr),
            nullptr
          );
        }
      }(), acc)
    );
  }
}

/// Rewrites associated-type bindings inside `ab:`, `pp:`, `p:`, and ` ?mpimpls` entries of `ctx`.
[[nodiscard]] AlVal xa_trdyn_rw_ab_all(auto notes, auto ctx0, auto ctx) {
  if (al_is_null(notes)) {
    return ctx;
  } else {
    return xa_trdyn_rw_ab_loop(notes, ctx0, ctx, nullptr, nullptr);
  }
}

/// Worker of `xa-trdyn-rw-ab-all` updating concrete `ab:`, parameterized `pp:`/`p:`, and ` ?mpimpls` notes.
[[nodiscard]] AlVal xa_trdyn_rw_ab_loop(auto notes, auto ctx0, auto ctx, auto ppseen, auto nacc) {
  if (al_is_null(notes)) {
    return xa_avl_put(" ?mpimpls", al_reverse(nacc), ctx);
  } else {
    const auto info = al_head(notes);
    const auto bs = al_nth(int64_t{6}, info);
    if (al_is_null(bs) || al_is_null(xa_trdyn_ab_bind_specs(bs, ctx0, nullptr))) {
      return xa_trdyn_rw_ab_loop(al_tail(notes), ctx0, ctx, ppseen, al_cons(info, nacc));
    } else {
      const auto tlow = al_nth(int64_t{0}, info);
      const auto nbs = xa_trdyn_rw_ab_binds(bs, ctx0, nullptr);
      const auto ninfo = xa_tref_put_nth(info, int64_t{6}, nbs, nullptr);
      const auto ivars = al_nth(int64_t{5}, info);
      if (al_is_null(ivars)) {
        const auto ident = xa_trmp_tuple_ident(al_nth(int64_t{3}, info));
        return xa_trdyn_rw_ab_loop(
          al_tail(notes),
          ctx0,
          xa_avl_put(al_cat("ab:", xa_tr_k2(tlow, ident)), nbs, ctx),
          ppseen,
          al_cons(ninfo, nacc)
        );
      } else {
        const auto p0 = al_head(al_nth(int64_t{2}, info));
        const auto ctx1 = [&]() -> AlVal {
          if (al_is_null(al_tail(al_nth(int64_t{2}, info))) &&
            al_eq(al_head(p0), al_sym("k")) &&
            al_truthy(al_nth(int64_t{7}, info))) {
            const auto pk = al_cat("p:", xa_tr_k2(tlow, al_nth(int64_t{1}, p0)));
            const auto ph = xa_avl_get(pk, ctx);
            if (al_is_null(ph)) {
              return ctx;
            } else {
              return xa_avl_put(pk, xa_tref_put_nth(al_tail(ph), int64_t{4}, nbs, nullptr), ctx);
            }
          } else {
            return ctx;
          }
        }();
        const auto ctx2 = [&]() -> AlVal {
          if (al_truthy(xa_sb_has_p(tlow, ppseen))) {
            return ctx1;
          } else {
            const auto pph = xa_avl_get(al_cat("pp:", tlow), ctx1);
            if (al_is_null(pph)) {
              return ctx1;
            } else {
              return xa_avl_put(al_cat("pp:", tlow), xa_trdyn_rw_pp_recs(al_tail(pph), ctx0, nullptr), ctx1);
            }
          }
        }();
        return xa_trdyn_rw_ab_loop(
          al_tail(notes),
          ctx0,
          ctx2,
          xa_avl_put(tlow, true, ppseen),
          al_cons(ninfo, nacc)
        );
      }
    }
  }
}

/// Parsed spec `(tlow bindings)` of a dyn nominal name, recorded by Pass A under `dyn:<name>`.
[[nodiscard]] AlVal xa_trdyn_nom_info(auto nm, auto ctx) {
  const auto h = xa_avl_get(al_cat("dyn:", nm), ctx);
  if (al_is_null(h)) {
    return al_list(xa_trdyn_name_trait(nm), nullptr);
  } else {
    return al_tail(h);
  }
}

/// Records the parsed spec of every nominal a spec list names, for Pass B.
[[nodiscard]] AlVal xa_trdyn_note_noms(auto specs, auto ctx) {
  if (al_is_null(specs)) {
    return ctx;
  } else {
    const auto p = xa_trdyn_spec_parse_x(al_head(specs), ctx);
    return xa_trdyn_note_noms(
      al_tail(specs),
      xa_avl_put(
        al_cat("dyn:", xa_trdyn_nom_name(al_nth(int64_t{0}, p), al_nth(int64_t{2}, p))),
        al_list(al_nth(int64_t{0}, p), al_nth(int64_t{2}, p)),
        ctx
      )
    );
  }
}

/// Effect sets a dyn nominal type carries (its effect arguments in normal form).
[[nodiscard]] AlVal xa_trdyn_ty_sets(auto ty) {
  if (al_is_pair(ty)) {
    return xa_tref_norm_sets(al_tail(ty), nullptr, nullptr);
  } else {
    return nullptr;
  }
}

/// Display of a dyn nominal type as its source spec, `(source !fs)`.
[[nodiscard]] AlVal xa_trdyn_show(auto ty, auto ctx) {
  const auto nm = xa_trdyn_ty_name(ty);
  return al_cat("(", al_cat(xa_tr_trait_disp(xa_trdyn_name_trait(nm), ctx), al_cat(xa_trdyn_show_sets(xa_trdyn_ty_sets(ty), ""), al_cat(xa_trdyn_show_binds(al_nth(int64_t{1}, xa_trdyn_nom_info(nm, ctx)), ""), ")"))));
}

/// Space-led display of `(= (A) T)` bindings.
[[nodiscard]] AlVal xa_trdyn_show_binds(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    return xa_trdyn_show_binds(
      al_tail(bs),
      al_cat(acc, al_cat(" (= (", al_cat(al_head(al_head(bs)), al_cat(") ", al_cat(xa_tr_ty_show(al_tail(al_head(bs))), ")")))))
    );
  }
}

/// Space-led display of a list of sets.
[[nodiscard]] AlVal xa_trdyn_show_sets(auto sets, auto acc) {
  if (al_is_null(sets)) {
    return acc;
  } else {
    return xa_trdyn_show_sets(al_tail(sets), al_cat(acc, al_cat(" ", xa_tref_show(al_head(sets)))));
  }
}

/// Tests whether an inferred receiver type is unusable for packing: unknown, `any`, open or itself dyn.
[[nodiscard]] AlVal xa_trdyn_bad_recv_p(auto c, auto tps) {
  return al_or(
    al_is_null(c),
    [&]() -> AlVal {
      return al_or(
        al_equal(xa_tr_ty_key(c), "any"),
        [&]() -> AlVal {
          return al_or(
            (!al_is_null(xa_trdyn_ty_name(c))),
            [&]() -> AlVal {
              return xa_tr_ty_open_p(c, tps);
            }
          );
        }
      );
    }
  );
}

/// Variance check of a pack's effect arguments against the receiver's instance effects (Section 4.4).
[[nodiscard]] AlVal xa_trdyn_chk_pack_effs(auto teps, auto vars, auto eff, auto req, auto tdisp, auto cshow, auto spec) {
  if (al_is_null(teps) ||
    al_is_null(eff) ||
    (al_is_null(al_is_pair(eff)) && al_is_null(al_is_pair(req)))) {
    return true;
  } else {
    const auto var = al_if(al_is_pair(vars), [&]() { return al_head(vars); }, [&]() { return "inv"; });
    const auto e = al_if(al_is_pair(eff), [&]() { return al_head(eff); }, [&]() { return nullptr; });
    const auto r = al_if(al_is_pair(req), [&]() { return al_head(req); }, [&]() { return nullptr; });
    if (al_truthy(xa_tref_var_ok_p(var, e, r))) {
      return xa_trdyn_chk_pack_effs(
        al_tail(teps),
        al_if(al_is_pair(vars), [&]() { return al_tail(vars); }, [&]() { return nullptr; }),
        al_if(al_is_pair(eff), [&]() { return al_tail(eff); }, [&]() { return nullptr; }),
        al_if(al_is_pair(req), [&]() { return al_tail(req); }, [&]() { return nullptr; }),
        tdisp,
        cshow,
        spec
      );
    } else {
      throw std::runtime_error(al_str(xa_tref_cat_all(
  al_list(
    "Type error: pack-dyn: impl ",
    tdisp,
    " for ",
    cshow,
    " has effects ",
    xa_tref_show(e),
    " incompatible with (dyn ",
    spec,
    ") (",
    xa_tref_var_word(var),
    " effect parameter ",
    al_head(teps),
    ")"
  ),
  ""
)));
    }
  }
}

/// Associated-type equality of a pack (Section 4.4): every binding of the spec equals the impl's own.
[[nodiscard]] AlVal xa_trdyn_chk_pack_binds(auto binds, auto tlow, auto c, auto tdisp, auto cshow, auto spec, auto ctx) {
  if (al_is_null(binds)) {
    return true;
  } else {
    const auto ident = xa_tr_ty_ident(c);
    const auto ab = al_if(al_is_null(ident), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("ab:", xa_tr_k2(tlow, ident)), ctx); });
    const auto hit0 = al_if(al_is_null(ab), [&]() { return nullptr; }, [&]() { return xa_trdyn_bind_of(al_head(al_head(binds)), al_tail(ab)); });
    const auto hit = al_if(al_truthy(hit0), [&]() { return hit0; }, [&]() { return xa_trdyn_proj_bind(al_head(al_head(binds)), c, ctx); });
    const auto want = al_tail(al_head(binds));
    if (al_truthy(hit) && al_equal(xa_tr_ty_key(al_tail(hit)), xa_tr_ty_key(want))) {
      return xa_trdyn_chk_pack_binds(al_tail(binds), tlow, c, tdisp, cshow, spec, ctx);
    } else {
      throw std::runtime_error(al_str(xa_tref_cat_all(
  al_list(
    "Type error: pack-dyn: impl ",
    tdisp,
    " for ",
    cshow,
    " binds ",
    al_head(al_head(binds)),
    " to ",
    al_if(al_truthy(hit), [&]() { return xa_tr_ty_show(al_tail(hit)); }, [&]() { return "nothing"; }),
    ", but (dyn ",
    spec,
    ") requires ",
    xa_tr_ty_show(want)
  ),
  ""
)));
    }
  }
}

/// Binding of an associated type at receiver `c` that no concrete `ab:` record holds directly (a parameterized
/// impl's binding, or one an object-safe supertrait's impl makes): the projection `(A c)` normalized through
/// every impl, as `(name . type)`, or nil when no impl selects it.
[[nodiscard]] AlVal xa_trdyn_proj_bind(auto aname, auto c, auto ctx) {
  const auto proj = al_list(al_sym(aname), c);
  const auto nt = al_if(al_truthy(xa_trat_proj_p(proj, ctx)), [&]() { return xa_trat_normalize(proj, ctx, nullptr); }, [&]() { return proj; });
  if (al_equal(nt, proj)) {
    return nullptr;
  } else {
    return al_cons(aname, nt);
  }
}

/// Name of the thunk serving slot method `m` of trait `tlow` in a pack of receiver component `comp` into nominal `nm`.
/// The thunk's first parameter has the nominal's type, so the name keys on it: the plain nominal of `tlow` keeps
/// `__xat_dyn_<t>_<c>_<m>`, and any other one (a subtrait's, or one binding associated types) is prefixed as
/// `__xat_dyn__<nominal>_<t>_<c>_<m>`. z-encoded components hold no `_` and are never empty, so the forms never meet.
[[nodiscard]] AlVal xa_trdyn_thunk_name(auto nm, auto tlow, auto comp, auto m) {
  const auto tail = al_cat(xa_tr_zenc(tlow), al_cat("_", al_cat(xa_tr_zenc(comp), al_cat("_", xa_tr_zenc(xa_tr_base_name(m))))));
  if (al_equal(nm, xa_trdyn_nom_name(tlow, nullptr))) {
    return al_cat("__xat_dyn_", tail);
  } else {
    return al_cat("__xat_dyn__", al_cat(xa_tr_zenc(al_sub(nm, int64_t{5}, al_len(nm))), al_cat("_", tail)));
  }
}

/// Typed thunk parameters `((p1 A1) ...)`.
[[nodiscard]] AlVal xa_trdyn_thunk_ps(auto tys, auto i, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_thunk_ps(
      al_tail(tys),
      (i + int64_t{1}),
      al_cons(al_list(al_sym(al_cat("__xa_dyn_p", al_str(i))), al_head(tys)), acc)
    );
  }
}

/// Builds (once per unit and nominal) and rewrites the thunk of one slot: a private `def-` taking the dyn value and
/// the method's other parameters, declaring only the method's own effects under the receiver's impl, and calling the
/// receiver's impl through a `__xa_dynself` read of slot 1. A receiver the naming contract cannot spell (`xa-tr-ty-comp`
/// nil) is refused with `xa-tr-rw-bmethod`'s diagnostic instead of reaching the name encoder. `dth:<name>` records the
/// canonical key (`xa-tr-ty-key`) of the receiver the thunk was built for: two receivers whose components meet (a `_`
/// join, or a printed-form argument against a type name) would otherwise share one thunk, which calls the first
/// receiver's impl on the second one's value, so a different key fails closed as in `xa-tr-enqueue`. Returns
/// `(name . state)`.
[[nodiscard]] AlVal xa_trdyn_thunk(auto ent, auto c, auto dt, auto nm, auto binds, auto ctx, auto st) {
  const auto comp = xa_trmp_tuple_comp(al_list(c), nullptr);
  [[maybe_unused]] const auto _c = [&]() -> AlVal {
    if (al_is_null(comp)) {
      throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(xa_trdyn_unmark(c)), al_cat(" cannot instantiate trait ", xa_tr_trait_disp(al_head(ent), ctx))))));
    } else {
      return true;
    }
  }();
  const auto name = xa_trdyn_thunk_name(nm, al_head(ent), comp, al_nth(int64_t{0}, al_tail(ent)));
  const auto key = al_cat("dth:", name);
  const auto okey = xa_tr_ty_key(c);
  const auto prev = xa_avl_get(key, al_nth(int64_t{0}, st));
  if ((!al_is_null(prev)) && al_equal(al_tail(prev), okey)) {
    return al_cons(name, st);
  } else if (!al_is_null(prev)) {
    throw std::runtime_error(al_str(al_cat("Impl error: pack-dyn receivers ", al_cat(al_tail(prev), al_cat(" and ", al_cat(okey, al_cat(" both generate ", al_cat(name, "; rename one so the generated names stay distinct"))))))));
  } else {
    const auto trec = xa_trmp_trec(al_head(ent), ctx);
    const auto sigma = xa_tref_mk_sigma(
      xa_tref_trec_eps(trec),
      xa_tref_inst_effs(al_head(ent), al_list(c), ctx, int64_t{0}),
      nullptr
    );
    const auto fty = xa_trdyn_method_fty(ent, dt, binds, ctx, sigma);
    const auto ps = xa_trdyn_thunk_ps(al_tail(al_nth(int64_t{1}, fty)), int64_t{1}, nullptr);
    const auto recv = al_list(
      al_sym("__xa_uniq"),
      nullptr,
      al_list(al_sym("__xa_b_vec-ref"), al_sym("__xa_dyn_d"), int64_t{1}),
      nullptr,
      al_list(al_sym("quote"), al_list(al_sym("__xa_dynself"), xa_trdyn_unmark(c), dt, c))
    );
    const auto body = al_cons(al_sym(al_nth(int64_t{1}, al_tail(ent))), al_cons(recv, xa_tr_binder_syms(ps, nullptr)));
    const auto eff = al_nth(int64_t{3}, fty);
    const auto tail = al_if(al_truthy(xa_tref_pure_sym_p(eff)), [&]() { return al_list(body); }, [&]() { return al_list(eff, body); });
    const auto f = al_cons(al_sym("defun-local"), al_cons(al_sym(name), al_cons(al_cons(al_list(al_sym("__xa_dyn_d"), dt), ps), al_cons(al_sym("->"), al_cons(al_nth(int64_t{2}, fty), tail)))));
    const auto r = xa_tr_rw_def(f, xa_parse_fn_hdr(al_sym(name), "Function error"), ctx, st);
    const auto s0 = al_nth(int64_t{0}, al_nth(int64_t{1}, r));
    const auto old = xa_avl_get(" ?dynths", s0);
    return al_cons(name, al_list(
      xa_avl_put(
        " ?dynths",
        al_cons(al_nth(int64_t{0}, r), al_if(al_is_null(old), [&]() { return nullptr; }, [&]() { return al_tail(old); })),
        xa_avl_put(key, okey, s0)
      ),
      al_nth(int64_t{1}, al_nth(int64_t{1}, r)),
      al_nth(int64_t{2}, al_nth(int64_t{1}, r))
    ));
  }
}

/// Thunks of every slot-order method, returning `(names . state)`.
[[nodiscard]] AlVal xa_trdyn_thunks(auto order, auto c, auto dt, auto nm, auto binds, auto ctx, auto st, auto acc) {
  if (al_is_null(order)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto r = xa_trdyn_thunk(al_head(order), c, dt, nm, binds, ctx, st);
    return xa_trdyn_thunks(
      al_tail(order),
      c,
      dt,
      nm,
      binds,
      ctx,
      al_tail(r),
      al_cons(al_sym(al_head(r)), acc)
    );
  }
}

/// Every thunk definition built during Pass B, in creation order.
[[nodiscard]] AlVal xa_trdyn_thunk_forms(auto seen) {
  const auto h = xa_avl_get(" ?dynths", seen);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_reverse(al_tail(h));
  }
}

/// Rewrites `(pack-dyn <nominal> e)`: types the operand with Pass B's inferencer, checks the receiver's impl, its
/// effects by variance and its associated-type bindings, builds the slot thunks and lowers to
/// `(__xa_uniq nil (__xa_b_vec '|__struct_ dyn:t| e th ...) nil '(__xa_dynpack <nominal> C))`. Inside a
/// template's check copy the operand is only typed (`__xa_dynabs`); each specialization packs concretely.
[[nodiscard]] AlVal xa_trdyn_rw_pack(auto args, auto env, auto tps, auto ctx, auto st) {
  const auto nt = xa_trdyn_nominal(al_head(args), ctx);
  const auto nm = xa_trdyn_ty_name(nt);
  const auto info = xa_trdyn_nom_info(nm, ctx);
  const auto tlow = al_nth(int64_t{0}, info);
  const auto tdisp = xa_tr_trait_disp(tlow, ctx);
  const auto re = xa_tr_rw_expr(al_nth(int64_t{1}, args), env, xa_trmp_want_clear(tps), ctx, st);
  const auto c = al_nth(int64_t{1}, re);
  if (al_truthy(xa_tr_abs_p(tps)) && al_truthy(c) && al_truthy(xa_tr_ty_open_p(c, tps))) {
    [[maybe_unused]] const auto _e = xa_trmp_chk_entailed(tlow, tdisp, al_list(c), tps, ctx);
    return al_list(
      al_list(
        al_sym("__xa_uniq"),
        nullptr,
        al_nth(int64_t{0}, re),
        nullptr,
        al_list(al_sym("quote"), al_list(al_sym("__xa_dynabs"), nt))
      ),
      nt,
      al_nth(int64_t{2}, re)
    );
  } else if (al_truthy(xa_trdyn_erasable_p(c, al_nth(int64_t{1}, info), tlow, tps, ctx))) {
    return xa_trdyn_rw_pack_c(
      nt,
      nm,
      info,
      tlow,
      tdisp,
      al_nth(int64_t{0}, re),
      xa_trdyn_mark(c),
      ctx,
      al_nth(int64_t{2}, re)
    );
  } else if (al_truthy(xa_trdyn_bad_recv_p(c, tps))) {
    throw std::runtime_error(al_str(al_cat("Type error: pack-dyn needs a statically known receiver type for trait ", al_cat(tdisp, "; annotate the operand"))));
  } else {
    return xa_trdyn_rw_pack_c(
      nt,
      nm,
      info,
      tlow,
      tdisp,
      al_nth(int64_t{0}, re),
      c,
      ctx,
      al_nth(int64_t{2}, re)
    );
  }
}

/// Tests whether a pack receiver that mentions type variables of an unconstrained generic may pack through the one
/// generic instance of a blanket impl (`xa-trdyn-mark`): outside a template's check copy, a structured receiver whose
/// trait and every supertrait resolve through a blanket impl of its constructor with no element constraint (so no
/// impl body or effect depends on its arguments), and no associated-type binding on the dyn spec (so no slot type
/// mentions them).
[[nodiscard]] AlVal xa_trdyn_erasable_p(auto c, auto binds, auto tlow, auto tps, auto ctx) {
  return al_and(
    c,
    [&]() -> AlVal {
      return al_and(
        al_is_null(binds),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xa_tr_abs_p(tps)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(c),
                [&]() -> AlVal {
                  return al_and(
                    xa_proper_list_p(c),
                    [&]() -> AlVal {
                      return al_and(
                        xa_tr_ty_open_p(c, tps),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_is_null(xa_tr_ty_head(c))),
                            [&]() -> AlVal {
                              return xa_trdyn_free_impls_p(al_cons(tlow, xa_tr_all_supers(tlow, ctx)), xa_tr_ty_head(c), ctx);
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

/// True when each trait has a blanket impl for constructor `head` whose element constraints are all empty.
[[nodiscard]] AlVal xa_trdyn_free_impls_p(auto tls, auto head, auto ctx) {
  if (al_is_null(tls)) {
    return true;
  } else {
    const auto pr = xa_avl_get(al_cat("p:", xa_tr_k2(al_head(tls), head)), ctx);
    return al_and(
      pr,
      [&]() -> AlVal {
        return al_and(
          xa_trdyn_cps_free_p(al_nth(int64_t{0}, al_tail(pr))),
          [&]() -> AlVal {
            return xa_trdyn_free_impls_p(al_tail(tls), head, ctx);
          }
        );
      }
    );
  }
}

/// True when no `(tvar trait ...)` element constraint of a blanket impl names a trait or effect.
[[nodiscard]] AlVal xa_trdyn_cps_free_p(auto cps) {
  if (al_is_null(cps)) {
    return true;
  } else if (al_is_pair(al_head(cps)) && al_is_null(al_tail(al_head(cps)))) {
    return xa_trdyn_cps_free_p(al_tail(cps));
  } else {
    return nullptr;
  }
}

/// The receiver of a free blanket impl's generic instance: every argument of the constructor application `c`
/// replaced by the marker `__xat_any`, so the instance (`xa-tr-make-spec`) keeps the impl's type variables as its
/// own header parameters instead of fixing them, and its name differs from every concrete instance.
[[nodiscard]] AlVal xa_trdyn_mark(auto c) {
  return al_cons(al_head(c), xa_trdyn_marks(al_tail(c), nullptr));
}

/// One `__xat_any` marker per element of a list.
[[nodiscard]] AlVal xa_trdyn_marks(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return acc;
  } else {
    return xa_trdyn_marks(al_tail(xs), al_cons(al_sym("__xat_any"), acc));
  }
}

/// Tests whether a type is the `__xat_any` marker.
[[nodiscard]] AlVal xa_trdyn_mark_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), "__xat_any"));
}

/// The checker's view of a marked receiver: each `__xat_any` argument read as gradual `any` (identity otherwise).
[[nodiscard]] AlVal xa_trdyn_unmark(auto c) {
  if (al_is_pair(c) &&
    al_truthy(xa_proper_list_p(c)) &&
    al_truthy(xa_trdyn_some_mark_p(al_tail(c)))) {
    return al_cons(al_head(c), xa_trdyn_unmarks(al_tail(c), nullptr));
  } else {
    return c;
  }
}

/// Tests whether a list holds a `__xat_any` marker.
[[nodiscard]] AlVal xa_trdyn_some_mark_p(auto xs) {
  if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_truthy(xa_trdyn_mark_p(al_head(xs)))) {
    return true;
  } else {
    return xa_trdyn_some_mark_p(al_tail(xs));
  }
}

/// Each marker of a list replaced by `any`.
[[nodiscard]] AlVal xa_trdyn_unmarks(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_trdyn_unmarks(
      al_tail(xs),
      al_cons(al_if(al_truthy(xa_trdyn_mark_p(al_head(xs))), [&]() { return al_sym("any"); }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// The receiver a blanket-impl method call dispatches on: outside a check copy, a structured receiver open in
/// `tps` whose constructor's impl of `tlow` constrains no element goes to the impl's generic instance (marked);
/// any other receiver is returned unchanged.
[[nodiscard]] AlVal xa_trdyn_disp_ty(auto dty, auto tlow, auto tps, auto ctx) {
  const auto pr = [&]() -> AlVal {
    if (al_is_pair(dty) &&
      al_truthy(xa_proper_list_p(dty)) &&
      al_is_null(xa_tr_abs_p(tps)) &&
      al_truthy(xa_tr_ty_open_p(dty, tps)) &&
      (!al_is_null(xa_tr_ty_head(dty)))) {
      return xa_avl_get(al_cat("p:", xa_tr_k2(tlow, xa_tr_ty_head(dty))), ctx);
    } else {
      return nullptr;
    }
  }();
  if (al_truthy(pr) &&
    al_truthy(xa_trdyn_cps_free_p(al_nth(int64_t{0}, al_tail(pr)))) &&
    al_equal(xa_list_len(al_nth(int64_t{1}, al_tail(pr))), xa_list_len(al_tail(dty)))) {
    return xa_trdyn_mark(dty);
  } else {
    return dty;
  }
}

/// Type variables of a blanket-impl template that an instance binds to the marker (its generic header parameters).
[[nodiscard]] AlVal xa_trdyn_marked_vars(auto tvs, auto benv, auto acc) {
  if (al_is_null(tvs)) {
    return al_reverse(acc);
  } else if (al_truthy([&]() -> AlVal {
    const auto h = xa_avl_get(al_head(tvs), benv);
    return al_and(h, [&]() -> AlVal { return xa_trdyn_mark_p(al_tail(h)); });
  }())) {
    return xa_trdyn_marked_vars(al_tail(tvs), benv, al_cons(al_head(tvs), acc));
  } else {
    return xa_trdyn_marked_vars(al_tail(tvs), benv, acc);
  }
}

/// An instance substitution with each marker-bound type variable mapped to itself, so it stays generic.
[[nodiscard]] AlVal xa_trdyn_unmark_env(auto tvs, auto benv) {
  if (al_is_null(tvs)) {
    return benv;
  } else if (al_truthy([&]() -> AlVal {
    const auto h = xa_avl_get(al_head(tvs), benv);
    return al_and(h, [&]() -> AlVal { return xa_trdyn_mark_p(al_tail(h)); });
  }())) {
    return xa_trdyn_unmark_env(al_tail(tvs), xa_avl_put(al_head(tvs), al_sym(al_head(tvs)), benv));
  } else {
    return xa_trdyn_unmark_env(al_tail(tvs), benv);
  }
}

/// The concrete-receiver half of `xa-trdyn-rw-pack`.
[[nodiscard]] AlVal xa_trdyn_rw_pack_c(auto nt, auto nm, auto info, auto tlow, auto tdisp, auto e, auto c, auto ctx, auto st) {
  const auto cshow = xa_tr_ty_show(xa_trdyn_unmark(c));
  const auto spec = al_sub(xa_trdyn_show(nt, ctx), int64_t{1}, (al_len(xa_trdyn_show(nt, ctx)) - int64_t{1}));
  [[maybe_unused]] const auto _im = al_if(al_truthy(xa_trmp_has_impl_p(tlow, al_list(c), ctx, int64_t{0})), [&]() { return true; }, [&]() { return xa_trmp_no_impl(tdisp, al_list(c), ctx); });
  const auto trec = xa_trmp_trec(tlow, ctx);
  const auto eff = xa_tref_inst_effs(tlow, al_list(c), ctx, int64_t{0});
  [[maybe_unused]] const auto _ef = xa_trdyn_chk_pack_effs(
    xa_tref_trec_eps(trec),
    xa_tref_trec_vars(trec),
    eff,
    xa_trdyn_ty_sets(nt),
    tdisp,
    cshow,
    spec
  );
  [[maybe_unused]] const auto _bd = xa_trdyn_chk_pack_binds(al_nth(int64_t{1}, info), tlow, c, tdisp, cshow, spec, ctx);
  const auto dt = xa_trdyn_nom_type(nm, xa_trdyn_render_all(eff, nullptr));
  const auto tr = xa_trdyn_thunks(
    xa_trdyn_slot_order(tlow, ctx),
    c,
    dt,
    nm,
    al_nth(int64_t{1}, info),
    ctx,
    st,
    nullptr
  );
  const auto vecf = al_cons(al_sym("__xa_b_vec"), al_cons(al_list(al_sym("quote"), al_sym(al_cat("__struct_", nm))), al_cons(e, al_head(tr))));
  return al_list(
    al_list(
      al_sym("__xa_uniq"),
      nullptr,
      vecf,
      nullptr,
      al_list(
        al_sym("quote"),
        al_list(
          al_sym("__xa_dynpack"),
          nt,
          xa_trdyn_unmark(c),
          al_if(al_truthy(xa_str_in_list_p("contra", xa_tref_trec_vars(trec))), [&]() { return nullptr; }, [&]() { return dt; })
        )
      )
    ),
    nt,
    al_tail(tr)
  );
}

/// Index of a method in a slot order, or -1.
[[nodiscard]] AlVal xa_trdyn_slot_of(auto m, auto order, auto i) {
  if (al_is_null(order)) {
    return int64_t{-1};
  } else if (al_equal(al_nth(int64_t{0}, al_tail(al_head(order))), m)) {
    return i;
  } else {
    return xa_trdyn_slot_of(m, al_tail(order), (i + int64_t{1}));
  }
}

/// Tests whether a trait method call's receiver (its first argument type) is a dyn value.
[[nodiscard]] AlVal xa_trdyn_recv_p(auto tys) {
  return al_and(
    al_is_pair(tys),
    [&]() -> AlVal {
      return al_or(
        (!al_is_null(xa_trdyn_ty_name(al_head(tys)))),
        [&]() -> AlVal {
          return xa_trdyn_head_p(al_head(tys), "dyn");
        }
      );
    }
  );
}

/// The nominal type of a dyn spec or type, accepting both Pass A's nominal and a raw `(dyn spec)` / bare spec a
/// sibling's transported template still spells in source form.
[[nodiscard]] AlVal xa_trdyn_nominal(auto x, auto ctx) {
  if (!al_is_null(xa_trdyn_ty_name(x))) {
    return xa_trdyn_unref(x);
  } else if (al_truthy(xa_trdyn_head_p(x, "dyn")) && al_is_pair(al_tail(x))) {
    return xa_trdyn_spec_type(al_nth(int64_t{1}, x), ctx);
  } else {
    return xa_trdyn_spec_type(x, ctx);
  }
}

/// Rewrites a trait method call on a dyn receiver (Section 4.5):
///   (let ((__xa_dyn_r d)) (funcall (__xa_uniq nil (__xa_b_vec-ref __xa_dyn_r <2+i>) nil '(__xa_dynm <nominal> <fn-type>)) __xa_dyn_r x ...))
/// the `fn` type being the slot's method at the receiver's effect arguments. Returns `(form type state)`.
[[nodiscard]] AlVal xa_trdyn_rw_call(auto hn, auto args, auto tys, auto ctx, auto st) {
  const auto nt = xa_trdyn_nominal(al_head(tys), ctx);
  const auto nm = xa_trdyn_ty_name(nt);
  const auto info = xa_trdyn_nom_info(nm, ctx);
  const auto tlow = al_nth(int64_t{0}, info);
  const auto order = xa_trdyn_slot_order(tlow, ctx);
  const auto i = xa_trdyn_slot_of(hn, order, int64_t{0});
  [[maybe_unused]] const auto _i = [&]() -> AlVal {
    if (i < int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("Type error: trait method ", al_cat(hn, al_cat(" is not a method of (dyn ", al_cat(xa_tr_trait_disp(tlow, ctx), ")"))))));
    } else {
      return true;
    }
  }();
  const auto ent = al_nth(i, order);
  [[maybe_unused]] const auto _ar = [&]() -> AlVal {
    if (al_equal(xa_list_len(args), xa_list_len(al_nth(int64_t{2}, al_tail(ent))))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: trait method ", al_cat(hn, al_cat(" expects ", al_cat(al_str(xa_list_len(al_nth(int64_t{2}, al_tail(ent)))), " arguments"))))));
    }
  }();
  const auto sigma = [&]() -> AlVal {
    if (al_equal(al_head(ent), tlow)) {
      return xa_tref_mk_sigma(
        xa_tref_trec_eps(xa_trmp_trec(tlow, ctx)),
        xa_trdyn_ty_sets(nt),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto fty = xa_trdyn_method_fty(ent, nt, al_nth(int64_t{1}, info), ctx, sigma);
  const auto callee = al_list(
    al_sym("__xa_uniq"),
    nullptr,
    al_list(al_sym("__xa_b_vec-ref"), al_sym("__xa_dyn_r"), (i + int64_t{2})),
    nullptr,
    al_list(al_sym("quote"), al_list(al_sym("__xa_dynm"), nt, fty))
  );
  return al_list(
    al_list(
      al_sym("let"),
      al_list(al_list(al_sym("__xa_dyn_r"), al_head(args))),
      al_cons(al_sym("funcall"), al_cons(callee, al_cons(al_sym("__xa_dyn_r"), al_tail(args))))
    ),
    al_nth(int64_t{2}, fty),
    st
  );
}

/// Types a nullary variant of a generic ADT at its expected type (Wave-T20): the checker gives `(LNil)` the type
/// `(LSeq any)`, which no dyn element or claiming type parameter accepts, so a call `(C)` whose expected type is
/// `(Owner T ...)` mentioning a dyn nominal or an open type variable is wrapped in
/// `(__xa_uniq nil (C) nil '(__xa_dynnull (Owner T ...)))`. Sound because a nullary variant holds no value, so it
/// inhabits every instance. Otherwise returns the plain call's `(form type state)` built from the rewritten
/// arguments `r0`.
[[nodiscard]] AlVal xa_trdyn_null_wrap(auto hn, auto r0, auto e, auto env, auto tps, auto ctx) {
  const auto r = al_list(
    al_cons(al_head(e), al_nth(int64_t{0}, r0)),
    xa_tr_call_ty(hn, al_nth(int64_t{1}, r0), al_nth(int64_t{0}, r0), tps, ctx),
    al_nth(int64_t{2}, r0)
  );
  const auto vf = al_if((al_is_pair(al_tail(e)) || al_truthy(xa_tr_env_has_p(hn, env))), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("vf:", hn), ctx); });
  const auto w = al_if(al_is_null(vf), [&]() { return nullptr; }, [&]() { return xa_trmp_unopt(xa_trmp_want_get(tps)); });
  if (al_truthy(vf) &&
    al_is_null(al_tail(al_tail(al_tail(vf)))) &&
    al_is_pair(al_head(al_tail(al_tail(vf)))) &&
    al_is_pair(w) &&
    al_is_sym(al_head(w)) &&
    al_equal(al_string_downcase(al_str(al_head(w))), al_head(al_tail(vf))) &&
    al_equal(xa_list_len(al_tail(w)), xa_list_len(al_head(al_tail(al_tail(vf))))) &&
    al_is_null(xa_trdyn_mentions_p(al_list(w), "__xat_w")) &&
    al_is_null(xa_trat_has_proj_p(w, ctx)) &&
    (al_truthy(xa_tr_ty_open_p(w, tps)) || al_truthy(xa_trdyn_has_nom_p(al_list(w))))) {
    return al_list(
      al_list(
        al_sym("__xa_uniq"),
        nullptr,
        al_nth(int64_t{0}, r),
        nullptr,
        al_list(al_sym("quote"), al_list(al_sym("__xa_dynnull"), w))
      ),
      w,
      al_nth(int64_t{2}, r)
    );
  } else {
    return r;
  }
}

/// The dyn marker spec `(__xa_dynpack ...)` / `(__xa_dynm ...)` / `(__xa_dynself ...)` / `(__xa_dynabs ...)` /
/// `(__xa_dynnull ...)` of a 4-slot `__xa_uniq` argument list `(nil X nil 'spec)`, or nil.
[[nodiscard]] AlVal xa_trdyn_mspec(auto args) {
  if (al_is_pair(args) &&
    al_is_null(al_head(args)) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_nth(int64_t{2}, args)) &&
    al_is_pair(al_tail(al_tail(al_tail(args)))) &&
    al_is_null(al_tail(al_tail(al_tail(al_tail(args)))))) {
    const auto q = al_nth(int64_t{3}, args);
    if (al_truthy(xa_trdyn_head_p(q, "quote")) &&
      al_is_pair(al_tail(q)) &&
      al_is_pair(al_nth(int64_t{1}, q)) &&
      al_is_sym(al_head(al_nth(int64_t{1}, q))) &&
      (!(al_is_null(al_head(al_nth(int64_t{1}, q))))) &&
      al_truthy(xa_str_in(
        al_string_downcase(al_str(al_head(al_nth(int64_t{1}, q)))),
        "__xa_dynpack",
        "__xa_dynm",
        "__xa_dynself",
        "__xa_dynabs",
        "__xa_dynnull"
      ))) {
      return al_nth(int64_t{1}, q);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Lowercase kind of a marker spec (`"__xa_dynm"`, ...).
[[nodiscard]] AlVal xa_trdyn_mkind(auto spec) {
  return al_string_downcase(al_str(al_head(spec)));
}

/// Pass B's local type of a dyn marker form (the form itself is already lowered): the packed nominal, the slot's
/// `fn` type, the receiver type of a `__xa_dynself` read (its marked dispatch type when it records one), the abstract
/// nominal, or a nullary variant's expected type.
[[nodiscard]] AlVal xa_trdyn_rw_marker(auto hd, auto args, auto st) {
  const auto spec = xa_trdyn_mspec(args);
  const auto k = xa_trdyn_mkind(spec);
  return al_list(
    al_cons(hd, args),
    [&]() -> AlVal {
      if (al_equal(k, "__xa_dynabs")) {
        return al_nth(int64_t{1}, spec);
      } else if (al_equal(k, "__xa_dynm")) {
        return al_nth(int64_t{2}, spec);
      } else if (al_equal(k, "__xa_dynself") && al_is_pair(al_tail(al_tail(al_tail(spec))))) {
        return al_nth(int64_t{3}, spec);
      } else {
        return al_nth(int64_t{1}, spec);
      }
    }(),
    st
  );
}

/// Checker raw-type evaluation of a quoted type.
[[nodiscard]] AlVal xa_trdyn_raw(auto rawt, auto state) {
  return xa_gtyp_raw_eval(rawt, al_at_c<7>(state), al_at_c<3>(state), nullptr);
}

/// Types a dyn marker in the generic checker (Section 4.5): the receiver of a pack is checked against `C` like
/// an argument (Pass B's inference is re-checked, never trusted) and the pack has its nominal type; a slot read
/// checks the dyn value against the marker's nominal and has the slot's `fn` type; a `__xa_dynself` read checks
/// the thunk's dyn parameter and has the receiver type; the wrapped vector operation itself is never evaluated.
[[nodiscard]] AlVal xa_trdyn_eval_marker(auto args, auto env, auto kstk, auto state, auto dyn) {
  const auto spec = xa_trdyn_mspec(args);
  const auto k = xa_trdyn_mkind(spec);
  const auto rhs = al_nth(int64_t{1}, args);
  if (al_equal(k, "__xa_dynpack")) {
    return xa_trdyn_eval_pack(spec, rhs, env, kstk, state, dyn);
  } else if (al_equal(k, "__xa_dynnull")) {
    return xa_trdyn_eval_null(spec, rhs, env, kstk, state, dyn);
  } else if (al_equal(k, "__xa_dynm")) {
    return xa_gtyp_cont(
      xa_trdyn_raw(al_nth(int64_t{2}, spec), state),
      env,
      kstk,
      state,
      xa_trdyn_chk_recv(
        al_nth(int64_t{1}, rhs),
        xa_trdyn_raw(al_nth(int64_t{1}, spec), state),
        env,
        state,
        dyn
      )
    );
  } else if (al_equal(k, "__xa_dynself")) {
    return xa_gtyp_cont(
      xa_trdyn_raw(al_nth(int64_t{1}, spec), state),
      env,
      kstk,
      state,
      xa_trdyn_chk_recv(
        al_nth(int64_t{1}, rhs),
        xa_trdyn_raw(al_nth(int64_t{2}, spec), state),
        env,
        state,
        dyn
      )
    );
  } else {
    return xa_gtyp_cont(
      xa_trdyn_raw(al_nth(int64_t{1}, spec), state),
      env,
      kstk,
      state,
      al_tail(xa_gtyp_eval(rhs, env, nullptr, state, dyn))
    );
  }
}

/// A pack in the checker: the receiver is checked against `C` in check mode (a possibly-`nil` or `any` operand is
/// refused exactly as at a typed return), and the impl's own dyn type (its instance effects) must flow into the
/// packed nominal through the metadata struct's effect variance (re-checking Pass B's variance check whenever the
/// checker can express it: it has no contravariance, so a trait with a contravariant parameter records no impl
/// type); the result is the packed nominal.
[[nodiscard]] AlVal xa_trdyn_eval_pack(auto spec, auto rhs, auto env, auto kstk, auto state, auto dyn) {
  const auto nt = xa_trdyn_raw(al_nth(int64_t{1}, spec), state);
  const auto d1 = xa_gtyp_chk_loop(
    al_list(al_list(al_nth(int64_t{2}, rhs), env, xa_trdyn_raw(al_nth(int64_t{2}, spec), state))),
    state,
    dyn
  );
  const auto dt = al_if(al_is_null(xa_nth_safe(int64_t{3}, spec)), [&]() { return nt; }, [&]() { return xa_trdyn_raw(al_nth(int64_t{3}, spec), state); });
  const auto ur = xa_gtyp_unify_one(dt, nt, d1);
  if (al_truthy(al_head(ur))) {
    return xa_gtyp_cont(nt, env, kstk, state, al_tail(ur));
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": pack-dyn: the receiver's dyn type ", al_cat(xa_gtyp_fmt_eval(dt, al_head(d1), nullptr), al_cat(" does not flow into ", xa_gtyp_fmt_eval(nt, al_head(d1), nullptr))))))));
  }
}

/// A `__xa_dynnull` marker in the checker: the call is typed as usual, then re-checked to be an unshadowed nullary
/// variant of the ADT the recorded type applies (`xa-trdyn-null-ok-p`); only then does it take the recorded type,
/// so a marker on anything else keeps the call's own type and the ordinary checks apply.
[[nodiscard]] AlVal xa_trdyn_eval_null(auto spec, auto rhs, auto env, auto kstk, auto state, auto dyn) {
  const auto r = xa_gtyp_eval(rhs, env, nullptr, state, dyn);
  const auto dt = xa_trdyn_raw(al_nth(int64_t{1}, spec), state);
  const auto ct = xa_gtyp_deref(al_head(r), al_head(al_tail(r)));
  return xa_gtyp_cont(
    al_if(al_truthy(xa_trdyn_null_ok_p(rhs, ct, dt, env, state)), [&]() { return dt; }, [&]() { return al_head(r); }),
    env,
    kstk,
    state,
    al_tail(r)
  );
}

/// Tests whether `rhs` is a call `(C)`, `C` not lexically bound, whose checker type `ct` and the recorded type `dt`
/// are instances of one ADT and whose callee is that ADT's generated nullary constructor: no parameters and the
/// single body form `(__xa_vec_lit k)` (a tag-only vector no source can spell), `k` a tag of the same ADT. A user
/// definition replacing the constructor's name never matches. With no local body for `C` (none, or the body-less record
/// of an extern), a sibling unit's constructor qualifies when its interface stub carried that generated body
/// (`" ?xnull:<C>"`, `xa-xif-record-xnull`).
[[nodiscard]] AlVal xa_trdyn_null_ok_p(auto rhs, auto ct, auto dt, auto env, auto state) {
  const auto tname = [&]() -> AlVal {
    if (al_is_pair(dt) &&
      al_equal(al_head(dt), "g") &&
      al_is_pair(al_tail(dt)) &&
      al_is_str(al_nth(int64_t{1}, dt))) {
      return al_nth(int64_t{1}, dt);
    } else {
      return nullptr;
    }
  }();
  return al_and(
    tname,
    [&]() -> AlVal {
      return al_and(
        al_is_pair(rhs),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(rhs)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(rhs))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(rhs)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(xa_avl_get(al_str(al_head(rhs)), al_head(env))),
                        [&]() -> AlVal {
                          return al_and(
                            (al_equal(ct, al_cat("struct:", tname)) ||
                              (al_is_pair(ct) && al_equal(al_head(ct), "g") && al_equal(al_nth(int64_t{1}, ct), tname))),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto frec = al_if(al_is_null(al_at_c<1>(state)), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<1>(state), al_str(al_head(rhs))); });
                                if (al_is_null(frec) ||
                                  (al_is_pair(frec) &&
                                    al_equal(xa_list_len(frec), int64_t{4}) &&
                                    al_is_null(al_nth(int64_t{3}, frec)))) {
                                  return xa_trdyn_null_xctor_p(al_str(al_head(rhs)), tname, al_at_c<3>(state));
                                } else {
                                  return xa_trdyn_null_ctor_p(frec, tname, al_at_c<3>(state));
                                }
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
  );
}

/// Tests whether a sibling interface proved `nm` a generated nullary constructor whose tag belongs to ADT `tname`.
[[nodiscard]] AlVal xa_trdyn_null_xctor_p(auto nm, auto tname, auto st0) {
  const auto k = xa_sb_get_val(al_cat(" ?xnull:", al_string_downcase(nm)), st0);
  return (al_is_int(k) &&
    al_equal(xa_sb_get_val(al_cat("datatag:", al_str(k)), st0), al_cat("struct:", tname)));
}

/// Tests whether a function record `(idx n params body)` is a generated nullary constructor of ADT `tname`.
[[nodiscard]] AlVal xa_trdyn_null_ctor_p(auto frec, auto tname, auto st0) {
  const auto b = [&]() -> AlVal {
    if (al_is_pair(frec) &&
      al_equal(xa_list_len(frec), int64_t{4}) &&
      al_is_null(al_nth(int64_t{2}, frec)) &&
      al_is_pair(al_nth(int64_t{3}, frec)) &&
      al_is_null(al_tail(al_nth(int64_t{3}, frec)))) {
      return al_head(al_nth(int64_t{3}, frec));
    } else {
      return nullptr;
    }
  }();
  return (al_is_pair(b) &&
    al_is_sym(al_head(b)) &&
    al_equal(al_str(al_head(b)), "__xa_vec_lit") &&
    al_is_pair(al_tail(b)) &&
    al_is_null(al_tail(al_tail(b))) &&
    al_is_int(al_nth(int64_t{1}, b)) &&
    (!(al_is_f64(al_nth(int64_t{1}, b)))) &&
    al_equal(xa_sb_get_val(al_cat("datatag:", al_str(al_nth(int64_t{1}, b))), st0), al_cat("struct:", tname)));
}

/// Checks a marker's receiver expression against the type the marker records, like an argument against a
/// parameter: its static type must unify with the expected one (an unknown type is absorbed). Returns the state.
[[nodiscard]] AlVal xa_trdyn_chk_recv(auto e, auto exp_, auto env, auto state, auto dyn) {
  const auto r = xa_gtyp_eval(e, env, nullptr, state, dyn);
  const auto ur = xa_gtyp_unify_one(al_head(r), exp_, al_tail(r));
  if (al_truthy(al_head(ur))) {
    return al_tail(ur);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": expected ", al_cat(xa_gtyp_fmt_eval(exp_, al_head(al_tail(r)), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(al_head(r), al_head(al_tail(r)), nullptr))))))));
  }
}

/// Dyn nominal name of a checker type (`"struct: dyn:t"` or `("g" " dyn:t" ...)`), or nil.
[[nodiscard]] AlVal xa_trdyn_cty_name(auto t0) {
  if (al_is_str(t0) &&
    (al_len(t0) > int64_t{12}) &&
    al_equal(al_sub(t0, int64_t{0}, int64_t{7}), "struct:") &&
    al_truthy(xa_trdyn_name_p(al_sub(t0, int64_t{7}, al_len(t0))))) {
    return al_sub(t0, int64_t{7}, al_len(t0));
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_is_pair(al_tail(t0)) &&
    al_truthy(xa_trdyn_name_p(al_nth(int64_t{1}, t0)))) {
    return al_nth(int64_t{1}, t0);
  } else {
    return nullptr;
  }
}

/// Dyn nominal name inside a checker type, looking through closed unions `("or" (m ...))`, join unions
/// `("ja" (m ...))`, two-sided joins `("u" a b)` and optionals `("?" t)` (bounded walk), or nil.
[[nodiscard]] AlVal xa_trdyn_cty_find(auto stk, auto n) {
  if (al_is_null(stk) || (n > int64_t{256})) {
    return nullptr;
  } else if (!al_is_null(xa_trdyn_cty_name(al_head(stk)))) {
    return xa_trdyn_cty_name(al_head(stk));
  } else if (al_is_pair(al_head(stk)) &&
    al_truthy(xa_str_in(al_head(al_head(stk)), "or", "ja")) &&
    al_is_pair(al_tail(al_head(stk))) &&
    al_is_pair(al_nth(int64_t{1}, al_head(stk)))) {
    return xa_trdyn_cty_find(
      xa_append_fast(al_nth(int64_t{1}, al_head(stk)), al_tail(stk)),
      (n + int64_t{1})
    );
  } else if (al_is_pair(al_head(stk)) && al_truthy(xa_str_in(al_head(al_head(stk)), "u", "?"))) {
    return xa_trdyn_cty_find(xa_append_fast(al_tail(al_head(stk)), al_tail(stk)), (n + int64_t{1}));
  } else {
    return xa_trdyn_cty_find(al_tail(stk), (n + int64_t{1}));
  }
}

/// Opacity (Section 4.4): fails when a vector read, write or comparison receives a dyn value.
[[nodiscard]] AlVal xa_trdyn_opaque_chk([[maybe_unused]] auto hn, auto t0, auto state) {
  const auto nm = xa_trdyn_cty_find(al_list(t0), int64_t{0});
  if (al_is_null(nm)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": dyn values are opaque; call a trait method of ", xa_trdyn_name_trait(nm))))));
  }
}

/// Opacity over a builtin call (Section 4.4, Decision B11): structural readers, comparisons and hashing reject a
/// dyn value in any argument, keyed collection operations in their target or key position, and a `map` literal
/// in a key position; storing a dyn value (a list or vector element, a map value) and passing it stay legal.
[[nodiscard]] AlVal xa_trdyn_bi_opaque(auto hn, auto arg_vals, auto state, auto dyn) {
  if (al_truthy(xa_str_in(
    hn,
    "at",
    "vec-ref",
    "elt",
    "nth",
    "len",
    "vec-len",
    "length",
    "equal",
    "eq",
    "=",
    "hash",
    "vec->list",
    "vec-slice",
    "vec-sub",
    "vec-append",
    "vec-take",
    "vec-drop",
    "vec-tail",
    "vec-copy",
    "vec-concat",
    "pvec-ref",
    "pvec-get",
    "pvec-get-or",
    "pvec-len",
    "slice",
    "sub",
    "car",
    "cdr",
    "first",
    "rest",
    "reverse",
    "string-length",
    "aref"
  ))) {
    return xa_trdyn_opaque_args(hn, arg_vals, state, dyn, int64_t{0}, int64_t{1000});
  } else if (al_truthy(xa_str_in(
    hn,
    "put",
    "get",
    "get-or",
    "map-get",
    "map-get-or",
    "map-put",
    "has",
    "map-has",
    "del",
    "map-del",
    "vec-set",
    "vec-get-or"
  ))) {
    return xa_trdyn_opaque_args(hn, arg_vals, state, dyn, int64_t{0}, int64_t{2});
  } else if (al_truthy(xa_str_in(hn, "vec-push", "pvec-push", "pvec-set"))) {
    return xa_trdyn_opaque_args(hn, arg_vals, state, dyn, int64_t{0}, int64_t{1});
  } else if (al_equal(hn, "pmap-vec")) {
    if (al_is_pair(arg_vals) && al_is_pair(al_tail(arg_vals))) {
      return xa_trdyn_opaque_chk(
        hn,
        xa_gtyp_deref_raw(al_nth(int64_t{1}, arg_vals), al_head(dyn)),
        state
      );
    } else {
      return true;
    }
  } else if (al_equal(hn, "pfold")) {
    if (al_is_pair(arg_vals) &&
      al_is_pair(al_tail(arg_vals)) &&
      al_is_pair(al_tail(al_tail(arg_vals))) &&
      al_is_pair(al_tail(al_tail(al_tail(arg_vals))))) {
      return xa_trdyn_opaque_chk(
        hn,
        xa_gtyp_deref_raw(al_nth(int64_t{3}, arg_vals), al_head(dyn)),
        state
      );
    } else {
      return true;
    }
  } else if (al_equal(hn, "map")) {
    return xa_trdyn_opaque_keys(hn, arg_vals, state, dyn);
  } else {
    return true;
  }
}

/// Opacity check of argument positions `i` up to (not including) `lim`.
[[nodiscard]] AlVal xa_trdyn_opaque_args(auto hn, auto vals, auto state, auto dyn, auto i, auto lim) {
  if (al_is_null(al_is_pair(vals)) || (i >= lim)) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(al_head(vals), al_head(dyn)), state);
    return xa_trdyn_opaque_args(hn, al_tail(vals), state, dyn, (i + int64_t{1}), lim);
  }
}

/// Opacity check of the key positions (even indices) of a `map` literal.
[[nodiscard]] AlVal xa_trdyn_opaque_keys(auto hn, auto vals, auto state, auto dyn) {
  if (al_is_null(al_is_pair(vals))) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(al_head(vals), al_head(dyn)), state);
    return xa_trdyn_opaque_keys(
      hn,
      al_if(al_is_pair(al_tail(vals)), [&]() { return al_tail(al_tail(vals)); }, [&]() { return nullptr; }),
      state,
      dyn
    );
  }
}

/// `equal` / `eq` over two argument types: fails on a dyn operand, else answers the builtin's `bool`.
[[nodiscard]] AlVal xa_trdyn_eq_chk(auto arg_vals, auto state, auto res) {
  [[maybe_unused]] const auto _a = xa_trdyn_opaque_chk("equal", al_head(arg_vals), state);
  [[maybe_unused]] const auto _b = xa_trdyn_opaque_chk("equal", al_nth(int64_t{1}, arg_vals), state);
  return res;
}

/// Tests whether an escaping function is a dyn thunk (Section 4.5): taken only by a pack, effect-tracked through
/// the dyn type, so it needs no `!dyn`; an effectful one still sets the module's escape flag.
[[nodiscard]] AlVal xa_trdyn_thunk_fn_p(auto nm) {
  return (al_is_str(nm) &&
    (al_len(nm) > int64_t{10}) &&
    al_equal(al_sub(nm, int64_t{0}, int64_t{10}), "__xat_dyn_"));
}

/// Escaping functions minus the dyn thunks: a pack does not inherit its thunks' effects (each dyn call is
/// charged them through the dyn type instead).
[[nodiscard]] AlVal xa_trdyn_drop_thunks(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_trdyn_thunk_fn_p(al_head(xs)))) {
    return xa_trdyn_drop_thunks(al_tail(xs), acc);
  } else {
    return xa_trdyn_drop_thunks(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// The dyn thunks among escaping function names.
[[nodiscard]] AlVal xa_trdyn_keep_thunks(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_trdyn_thunk_fn_p(al_head(xs)))) {
    return xa_trdyn_keep_thunks(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return xa_trdyn_keep_thunks(al_tail(xs), acc);
  }
}

/// Tests whether a dynamic call target is a `__xa_dynm` slot read (an effect-tracked call charged the method's
/// effects by the checker, never a pure indirect call).
[[nodiscard]] AlVal xa_trdyn_dynm_callee_p(auto e) {
  return (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_str(al_head(e)), "__xa_uniq") &&
    (!al_is_null(xa_trdyn_mspec(al_tail(e)))) &&
    al_equal(xa_trdyn_mkind(xa_trdyn_mspec(al_tail(e))), "__xa_dynm"));
}

/// A sibling's signature stub with every dyn type rewritten to this unit's nominal, as `(stub . mod)`: the trait
/// comes from the sibling's seeded metadata, and a nominal this unit has not declared itself gets its
/// metadata-only struct registered here (the struct is never published, so each importer synthesizes its own;
/// layout and slot order depend only on the trait, so values cross units unchanged).
[[nodiscard]] AlVal xa_trdyn_stub_fix(auto stub, auto ifm, auto mod) {
  if (al_is_null(xa_trdyn_collect(al_list(stub), nullptr, al_sym("all")))) {
    return al_cons(stub, mod);
  } else {
    const auto ctx = xa_tr_seed_ctx(ifm, nullptr);
    const auto specs = xa_trdyn_collect(al_list(stub), nullptr, ctx);
    return al_cons(xa_trdyn_rw(stub, ctx), xa_trdyn_reg_structs(specs, ctx, mod));
  }
}

/// Registers the metadata-only struct of each spec's nominal unless the module's type table already has it.
[[nodiscard]] AlVal xa_trdyn_reg_structs(auto specs, auto ctx, auto mod) {
  if (al_is_null(specs)) {
    return mod;
  } else {
    const auto p = xa_trdyn_spec_parse_x(al_head(specs), ctx);
    const auto nm = xa_trdyn_nom_name(al_nth(int64_t{0}, p), al_nth(int64_t{2}, p));
    const auto tt = xa_cmod_typtbl(mod);
    const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
    const auto have = xa_sb_get_val(al_cat("struct:", nm), st);
    return xa_trdyn_reg_structs(
      al_tail(specs),
      ctx,
      [&]() -> AlVal {
        if (al_truthy(have)) {
          return mod;
        } else {
          return xa_scan_pre_struct_meta(
            xa_trdyn_struct_meta(al_nth(int64_t{0}, p), al_nth(int64_t{2}, p), nm, ctx),
            mod
          );
        }
      }()
    );
  }
}

/// Rewrites the dyn types that expanding a sibling's type aliases exposed (Pass A ran before the seeded aliases
/// were expanded), prepending the metadata struct of every nominal the unit did not already declare.
[[nodiscard]] AlVal xa_trdyn_post_alias(auto forms, auto ctx) {
  const auto specs = al_if(al_is_null(ctx), [&]() { return nullptr; }, [&]() { return xa_trdyn_collect(al_list(forms), nullptr, ctx); });
  if (al_is_null(specs)) {
    return forms;
  } else {
    const auto mr = xa_trdyn_metas(al_reverse(specs), ctx, xa_trdyn_declared(forms, nullptr), nullptr);
    return xa_append_fast(al_tail(mr), xa_trdyn_rw(forms, ctx));
  }
}

/// Names of the dyn metadata structs a form list already declares, as an AVL set.
[[nodiscard]] AlVal xa_trdyn_declared(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else if (al_truthy(xa_trdyn_head_p(al_head(forms), "__xa_struct_meta")) &&
    al_truthy(xa_trdyn_name_p(xa_nth_safe(int64_t{1}, al_head(forms))))) {
    return xa_trdyn_declared(
      al_tail(forms),
      xa_avl_put(al_nth(int64_t{1}, al_head(forms)), true, acc)
    );
  } else {
    return xa_trdyn_declared(al_tail(forms), acc);
  }
}

/// A published signature with every dyn type's effect arguments in normal form (sorted, de-duplicated capability
/// lists, `!pure` written explicitly), so equal dyn types print identically in XIF1 (Section 9.1).
[[nodiscard]] AlVal xa_trdyn_canon(auto x) {
  if (al_is_null(al_is_pair(x))) {
    return x;
  } else if (al_truthy(xa_trdyn_head_p(x, "quote"))) {
    return x;
  } else if (al_truthy(xa_trdyn_head_p(x, "dyn")) &&
    al_is_pair(al_tail(x)) &&
    al_is_null(al_tail(al_tail(x))) &&
    al_is_pair(al_nth(int64_t{1}, x)) &&
    al_is_sym(al_head(al_nth(int64_t{1}, x)))) {
    return al_list(
      al_head(x),
      al_cons(al_head(al_nth(int64_t{1}, x)), xa_trdyn_canon_args(al_tail(al_nth(int64_t{1}, x)), nullptr))
    );
  } else {
    return xa_trdyn_canon_elems(x, nullptr);
  }
}

/// `xa-trdyn-canon` over each element of a list.
[[nodiscard]] AlVal xa_trdyn_canon_elems(auto xs, auto acc) {
  if (al_is_pair(xs)) {
    return xa_trdyn_canon_elems(al_tail(xs), al_cons(xa_trdyn_canon1(al_head(xs)), acc));
  } else {
    return xa_rev_prepend(acc, xs);
  }
}

/// Indirection keeping `xa-trdyn-canon` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_trdyn_canon1(auto x) {
  return xa_trdyn_canon(x);
}

/// Normal-form effect arguments of a dyn spec (bindings kept as written).
[[nodiscard]] AlVal xa_trdyn_canon_args(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_tref_effarg_p(al_head(xs)))) {
    return xa_trdyn_canon_args(
      al_tail(xs),
      al_cons([&]() -> AlVal {
        const auto n = xa_tref_norm(al_head(xs), nullptr);
        if (al_is_null(n)) {
          return al_sym("!pure");
        } else {
          return xa_tref_render(n);
        }
      }(), acc)
    );
  } else {
    return xa_trdyn_canon_args(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Fails on a `(: x (dyn T))` type pattern: a dyn value's effect arguments are erased at run time, so no runtime
/// test can tell `(dyn (T !io))` from `(dyn (T !pure))`; dispatch through a trait method instead.
[[nodiscard]] AlVal xa_trdyn_pat_untestable(auto nm) {
  throw std::runtime_error(al_str(al_cat("Match error: type pattern cannot test (dyn ", al_cat(xa_trdyn_name_trait(nm), "); call a trait method instead"))));
}

/// Tests whether a typed-match pattern member would take a dyn scrutinee member apart as a vector (Section 4.4
/// opacity): a `vec` / `tuple` pattern against a dyn member.
[[nodiscard]] AlVal xa_trdyn_mty_opaque_p(auto tm, auto m) {
  return al_and(
    (!(al_is_null(xa_trdyn_cty_find(al_list(m), int64_t{0})))),
    [&]() -> AlVal {
      return al_or(
        al_and(al_is_str(tm), [&]() -> AlVal { return xa_str_in(tm, "vec", "tuple", "vector"); }),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(tm),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(tm), "g"),
                [&]() -> AlVal {
                  return xa_str_in(al_nth(int64_t{1}, tm), "vec", "tuple", "vector");
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Trait of the dyn nominal inside a checker member, for diagnostics.
[[nodiscard]] AlVal xa_trdyn_mty_trait(auto m) {
  const auto nm = xa_trdyn_cty_find(al_list(m), int64_t{0});
  if (al_is_null(nm)) {
    return "?";
  } else {
    return xa_trdyn_name_trait(nm);
  }
}

