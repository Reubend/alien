// [Alien pure view (cpp) | 170 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_mpat_chk_var_binders(auto fs, auto stbl);
[[nodiscard]] AlVal xa_mpat_view_list(auto hd, auto items, auto mode, auto kstk);
[[nodiscard]] AlVal xa_mpat_view_cont(auto val, auto mode, auto kstk);
[[nodiscard]] AlVal xa_mpat_alts_cont(auto val, auto kstk);
[[nodiscard]] AlVal xa_mpat_tt_rec_next(auto fr, auto stbl, auto gid, auto kstk);
[[nodiscard]] AlVal xa_mpat_tt_rec_done(auto fr);
[[nodiscard]] AlVal xa_mpat_count_expr(auto nreq, auto hs);
[[nodiscard]] AlVal xa_mpat_tt_eval(auto rt, auto v, auto stbl, auto gid, auto kstk);
[[nodiscard]] AlVal xa_mpat_tt_cont(auto val, auto stbl, auto gid, auto kstk);
[[nodiscard]] AlVal xa_mpat_member_equal_p(auto x, auto xs);
[[nodiscard]] AlVal xa_mpat_mv_wrap(auto code, auto sdxl, auto vnames, auto nv, auto hasg, auto guard, auto body, auto next, auto gid);
[[nodiscard]] AlVal xa_mpat_mv_arm(auto alts, auto vnames, auto nv, auto hasg, auto guard, auto body, auto next, auto ctx, auto gid);
[[nodiscard]] AlVal xa_mpat_sum_cont(auto val, auto allow_adt, auto stbl, auto kstk);
[[nodiscard]] AlVal xa_mpat_summary(auto p, auto allow_adt, auto stbl);
[[nodiscard]] AlVal xa_mpat_sum_data_loop(auto stk, auto d);
[[nodiscard]] AlVal xa_mpat_scan_alts(auto scls, auto stbl, auto rich, auto top, auto nilp, auto datas, auto alts);
[[nodiscard]] AlVal xa_mpat_flush_run(auto r_scls, auto r_sums, auto r_pris, auto acc);
[[nodiscard]] AlVal xa_mpat_validate_all(auto scls, auto stbl);
[[nodiscard]] AlVal xa_mpat_pfill_eval(auto p, auto vals, auto kstk, auto full);
[[nodiscard]] AlVal xa_mpat_pfill_cont(auto val, auto vals, auto kstk, auto full);
[[nodiscard]] AlVal xa_mpat_dflt_exprs_loop(auto slots, auto acc);
[[nodiscard]] AlVal xa_mpat_names_refined_p(auto stk, auto rtab);
[[nodiscard]] AlVal xa_mpat_ref_mark_cont(auto val, auto rtab, auto kstk);
[[nodiscard]] AlVal xa_mpat_ref_unsentinel(auto r);
[[nodiscard]] AlVal xa_mpat_ref_mark_cls(auto cls, auto rtab, auto acc);
[[nodiscard]] AlVal xa_mpat_alias_defs(auto stk, auto acc, auto n);
[[nodiscard]] AlVal xa_mpat_ref_closure(auto defs, auto rtab, auto n);
[[nodiscard]] AlVal xa_mpat_ref_closure_step(auto defs, auto rtab, auto changed);

/// Lowercased head name of a compound pattern, or "" for an atom or a non-symbol head.
[[nodiscard]] AlVal xa_mpat_hn(auto p) {
  if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
    return al_string_downcase(al_str(al_head(p)));
  } else {
    return "";
  }
}

/// True for a `(record ...)` pattern.
[[nodiscard]] AlVal xa_mpat_rec_p(auto p) {
  return al_equal(xa_mpat_hn(p), "record");
}

/// True for a `(: p T)` type pattern.
[[nodiscard]] AlVal xa_mpat_ty_p(auto p) {
  return al_equal(xa_mpat_hn(p), ":");
}

/// Wraps a compiler-generated pure read so the generic checker types it `any` without typing the read itself:
/// probe reads may touch keys or slots a member of the scrutinee type lacks, and binder types come from markers.
[[nodiscard]] AlVal xa_mpat_many(auto e) {
  return al_list(
    al_sym("__xa_uniq"),
    nullptr,
    e,
    nullptr,
    al_list(al_sym("quote"), al_list(al_sym("__xa_many")))
  );
}

/// Builds a 4-slot typing marker `(__xa_uniq nil e nil (quote spec))`.
[[nodiscard]] AlVal xa_mpat_mark(auto e, auto spec) {
  return al_list(al_sym("__xa_uniq"), nullptr, e, nullptr, al_list(al_sym("quote"), spec));
}

/// Splits record pattern items into `(items . open-p)`, rejecting an `&open` that is not the last item.
[[nodiscard]] AlVal xa_mpat_rec_items(auto args, auto acc) {
  if (al_is_null(args)) {
    return al_cons(al_reverse(acc), nullptr);
  } else if (al_is_null(al_is_pair(args))) {
    throw std::runtime_error(al_str("Match error: &open must end a record pattern"));
  } else if (al_truthy(xa_rec_sym_is_p(al_head(args), "&open"))) {
    if (al_is_null(al_tail(args))) {
      return al_cons(al_reverse(acc), true);
    } else {
      throw std::runtime_error(al_str("Match error: &open must end a record pattern"));
    }
  } else {
    return xa_mpat_rec_items(al_tail(args), al_cons(al_head(args), acc));
  }
}

/// Raises the malformed record field diagnostic for field item `it`.
[[nodiscard]] AlVal xa_mpat_bad_field(auto it) {
  throw std::runtime_error(al_str(al_cat("Match error: malformed record field pattern ", al_cat(al_format_sexp(it), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))));
}

/// True for `t` and `nil`, the literal patterns that may never bind.
[[nodiscard]] AlVal xa_mpat_tnil_p(auto x) {
  return al_or(
    al_is_null(x),
    [&]() -> AlVal {
      return al_or(
        al_eq(x, true),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(x),
            [&]() -> AlVal {
              return xa_str_in(al_string_downcase(al_str(x)), "t", "nil");
            }
          );
        }
      );
    }
  );
}

/// Rejects a pun or a defaulted binder that would bind `t` or `nil`.
[[nodiscard]] AlVal xa_mpat_tnil_err(auto it, auto kstr, auto nm) {
  throw std::runtime_error(al_str(al_cat("Match error: record pattern pun ", al_cat(al_format_sexp(it), al_cat(" cannot bind ", al_cat(nm, al_cat("; write (", al_cat(kstr, " name)"))))))));
}

/// Parses the defaulted field `(:k :opt x dflt)`, whose binder slot must be a variable symbol or `_`.
[[nodiscard]] AlVal xa_mpat_parse_dflt(auto it, auto kstr) {
  const auto x = al_nth(int64_t{2}, it);
  if (al_truthy(xa_mpat_tnil_p(x))) {
    return xa_mpat_tnil_err(
      it,
      kstr,
      al_if(al_is_null(x), [&]() { return "nil"; }, [&]() { return al_string_downcase(al_str(x)); })
    );
  } else if (al_is_sym(x)) {
    return al_list(kstr, "dflt", x, al_nth(int64_t{3}, it));
  } else {
    throw std::runtime_error(al_str(al_cat("Match error: record pattern default for ", al_cat(kstr, " needs a binder or _ (a refutable pattern cannot follow a default)"))));
  }
}

/// Parses one record pattern field into `(key mode sub dflt [pun])` with mode "req", "opt" or "dflt"; a pun's
/// sub-pattern is the binder named after the key, flagged so validation can reject a pun naming a variant.
[[nodiscard]] AlVal xa_mpat_parse_field(auto it) {
  if (al_is_null(al_is_pair(it)) || al_is_null(xa_proper_list_p(it))) {
    return xa_mpat_bad_field(it);
  } else {
    const auto k = al_head(it);
    const auto kstr = xa_rec_kw_name(k);
    const auto n = xa_list_len(it);
    if (al_is_null(kstr)) {
      throw std::runtime_error(al_str(al_cat("Match error: record pattern key must be a keyword symbol, got ", al_format_sexp(k))));
    } else if (al_equal(n, int64_t{1})) {
      const auto nm = al_string_downcase(al_sub(kstr, int64_t{1}, al_len(kstr)));
      if (al_truthy(xa_str_in(nm, "t", "nil"))) {
        return xa_mpat_tnil_err(it, kstr, nm);
      } else {
        return al_list(kstr, "req", al_sym(nm), nullptr, true);
      }
    } else if (al_equal(n, int64_t{2}) && al_is_null(xa_rec_sym_is_p(al_nth(int64_t{1}, it), ":opt"))) {
      return al_list(kstr, "req", al_nth(int64_t{1}, it), nullptr);
    } else if (al_equal(n, int64_t{3}) && al_truthy(xa_rec_sym_is_p(al_nth(int64_t{1}, it), ":opt"))) {
      return al_list(kstr, "opt", al_nth(int64_t{2}, it), nullptr);
    } else if (al_equal(n, int64_t{4}) && al_truthy(xa_rec_sym_is_p(al_nth(int64_t{1}, it), ":opt"))) {
      return xa_mpat_parse_dflt(it, kstr);
    } else {
      return xa_mpat_bad_field(it);
    }
  }
}

/// Parses field items in written order, rejecting a repeated key.
[[nodiscard]] AlVal xa_mpat_parse_fields(auto items, auto seen, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto f = xa_mpat_parse_field(al_head(items));
    const auto k = al_head(f);
    if (!(al_is_null(xa_sb_has_p(k, seen)))) {
      throw std::runtime_error(al_str(al_cat("Match error: duplicate record pattern key ", k)));
    } else {
      return xa_mpat_parse_fields(al_tail(items), xa_avl_put(k, true, seen), al_cons(f, acc));
    }
  }
}

/// Parses a record pattern into `(fields open-p)`; fields keep their written order.
[[nodiscard]] AlVal xa_mpat_parse_rec(auto p) {
  const auto ir = xa_mpat_rec_items(al_tail(p), nullptr);
  return al_list(xa_mpat_parse_fields(al_head(ir), nullptr, nullptr), al_tail(ir));
}

/// Validates a type pattern `(: p T)` and returns `(p . T)`.
[[nodiscard]] AlVal xa_mpat_parse_ty(auto p) {
  if (al_truthy(xa_proper_list_p(p)) && al_equal(xa_list_len(p), int64_t{3})) {
    return al_cons(al_nth(int64_t{1}, p), al_nth(int64_t{2}, p));
  } else {
    throw std::runtime_error(al_str(al_cat("Match error: type pattern expects (: pattern type), got ", al_format_sexp(p))));
  }
}

/// Sub-patterns of parsed record fields in written order.
[[nodiscard]] AlVal xa_mpat_field_subs(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_field_subs(al_tail(fs), al_cons(al_nth(int64_t{2}, al_head(fs)), acc));
  }
}

/// True when a parsed field list holds a defaulted field.
[[nodiscard]] AlVal xa_mpat_has_dflt_p(auto fs) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{1}, al_head(fs)), "dflt")) {
    return true;
  } else {
    return xa_mpat_has_dflt_p(al_tail(fs));
  }
}

/// Sub-patterns of a pattern: a record's field patterns (never keys or defaults), a type pattern's inner pattern
/// (never its type), every argument of another compound pattern, and none for literals.
[[nodiscard]] AlVal xa_mpat_kids(auto p) {
  const auto hn = xa_mpat_hn(p);
  if (al_equal(hn, "") || al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
    return nullptr;
  } else if (al_equal(hn, "record")) {
    return xa_mpat_field_subs(al_head(xa_mpat_parse_rec(p)), nullptr);
  } else if (al_equal(hn, ":")) {
    return al_list(al_head(xa_mpat_parse_ty(p)));
  } else if (al_truthy(xa_proper_list_p(al_tail(p)))) {
    return al_tail(p);
  } else {
    return nullptr;
  }
}

/// Pushes `(kid . flag)` frames so the first kid is processed first.
[[nodiscard]] AlVal xa_mpat_push_kids(auto rks, auto flag, auto rem) {
  if (al_is_null(rks)) {
    return rem;
  } else {
    return xa_mpat_push_kids(al_tail(rks), flag, al_cons(al_cons(al_head(rks), flag), rem));
  }
}

/// Validates every record and type pattern inside a pattern: shapes, keys, defaults only on binders and never
/// under an `or`, and no pun or defaulted binder naming a variant. Frames are `(pattern . under-or-p)`.
[[nodiscard]] AlVal xa_mpat_validate_loop(auto stk, auto stbl) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto p = al_head(al_head(stk));
    const auto inor = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto hn = xa_mpat_hn(p);
    if (al_equal(hn, "record")) {
      const auto fs = al_head(xa_mpat_parse_rec(p));
      [[maybe_unused]] const auto _vb = xa_mpat_chk_var_binders(fs, stbl);
      if (al_truthy(inor) && al_truthy(xa_mpat_has_dflt_p(fs))) {
        throw std::runtime_error(al_str("Match error: record pattern defaults are not allowed inside an or pattern"));
      } else {
        return xa_mpat_validate_loop(
          xa_mpat_push_kids(al_reverse(xa_mpat_field_subs(fs, nullptr)), inor, rem),
          stbl
        );
      }
    } else if (al_equal(hn, "or")) {
      return xa_mpat_validate_loop(xa_mpat_push_kids(al_reverse(xa_mpat_kids(p)), true, rem), stbl);
    } else {
      return xa_mpat_validate_loop(xa_mpat_push_kids(al_reverse(xa_mpat_kids(p)), inor, rem), stbl);
    }
  }
}

/// Rejects a pun or a defaulted binder whose name is a variant: as a pattern symbol it would test the variant
/// instead of binding the field.
[[nodiscard]] AlVal xa_mpat_chk_var_binders(auto fs, auto stbl) {
  if (al_is_null(fs)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto f = al_head(fs);
    return al_and(
      al_or(
        al_nth(int64_t{4}, f),
        [&]() -> AlVal {
          return al_equal(al_nth(int64_t{1}, f), "dflt");
        }
      ),
      [&]() -> AlVal {
        return (al_is_sym(al_nth(int64_t{2}, f)) &&
          (!(al_is_null(al_nth(int64_t{2}, f)))) &&
          al_is_pair(xa_sb_get_val(
            al_cat("__data_var:", al_string_downcase(al_str(al_nth(int64_t{2}, f)))),
            stbl
          )));
      }
    );
  }())) {
    const auto f = al_head(fs);
    if (al_truthy(al_nth(int64_t{4}, f))) {
      throw std::runtime_error(al_str(al_cat("Match error: record pattern pun (", al_cat(al_head(f), al_cat(") names a variant; write (", al_cat(al_head(f), " name)"))))));
    } else {
      throw std::runtime_error(al_str(al_cat("Match error: record pattern default for ", al_cat(al_head(f), " needs a binder or _ (a variant is not a binder)"))));
    }
  } else {
    return xa_mpat_chk_var_binders(al_tail(fs), stbl);
  }
}

/// Explicit-stack scan for a record pattern (`want-rec`) or for any record or type pattern; never parses, so it
/// is safe on malformed input.
[[nodiscard]] AlVal xa_mpat_has_loop(auto stk, auto want_rec) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    const auto hn = xa_mpat_hn(p);
    if (al_equal(hn, "record")) {
      return true;
    } else if (al_equal(hn, ":")) {
      if (al_truthy(want_rec)) {
        return xa_mpat_has_loop(
          al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_nth(int64_t{1}, p), rem); }, [&]() { return rem; }),
          want_rec
        );
      } else {
        return true;
      }
    } else if (al_equal(hn, "") || al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xa_mpat_has_loop(rem, want_rec);
    } else if (al_truthy(xa_proper_list_p(al_tail(p)))) {
      return xa_mpat_has_loop(xa_rev_prepend(al_tail(p), rem), want_rec);
    } else {
      return xa_mpat_has_loop(rem, want_rec);
    }
  }
}

/// True when a pattern contains a record or type pattern at any depth.
[[nodiscard]] AlVal xa_mpat_rich_p(auto p) {
  return xa_mpat_has_loop(al_list(p), nullptr);
}

/// True when a pattern contains a record pattern at any depth.
[[nodiscard]] AlVal xa_mpat_has_rec_p(auto p) {
  return xa_mpat_has_loop(al_list(p), true);
}

/// Explicit-stack rewrite of a pattern for the existing scanners. Mode "dup" keeps binders (a record becomes a
/// `vec` pattern over its field sub-patterns, a type pattern its inner pattern); mode "mat" replaces every record
/// and type pattern with a refutable literal, so the ADT matrix never counts them as covering.
[[nodiscard]] AlVal xa_mpat_view_eval(auto p, auto mode, auto kstk) {
  const auto hn = xa_mpat_hn(p);
  if (al_equal(hn, "") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_is_null(xa_proper_list_p(p))) {
    return xa_mpat_view_cont(p, mode, kstk);
  } else if (al_equal(mode, "mat") && (al_equal(hn, "record") || al_equal(hn, ":"))) {
    return xa_mpat_view_cont(al_list(al_sym("quote"), al_sym("__xa_rich")), mode, kstk);
  } else if (al_equal(hn, ":")) {
    return xa_mpat_view_eval(al_head(xa_mpat_parse_ty(p)), mode, kstk);
  } else if (al_equal(hn, "record")) {
    return xa_mpat_view_list(
      al_sym("vec"),
      xa_mpat_field_subs(al_head(xa_mpat_parse_rec(p)), nullptr),
      mode,
      kstk
    );
  } else {
    return xa_mpat_view_list(al_head(p), al_tail(p), mode, kstk);
  }
}

/// Starts the rewrite of the items of a compound pattern headed by `hd`.
[[nodiscard]] AlVal xa_mpat_view_list(auto hd, auto items, auto mode, auto kstk) {
  if (al_is_null(items)) {
    return xa_mpat_view_cont(al_list(hd), mode, kstk);
  } else {
    return xa_mpat_view_eval(
      al_head(items),
      mode,
      al_cons(al_list(al_list(hd), al_tail(items)), kstk)
    );
  }
}

/// Continuation of `xa-mpat-view-eval`, rebuilding each compound pattern once its items are rewritten.
[[nodiscard]] AlVal xa_mpat_view_cont(auto val, auto mode, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto ndone = al_cons(val, al_nth(int64_t{0}, fr));
    const auto todo = al_nth(int64_t{1}, fr);
    if (al_is_pair(todo)) {
      return xa_mpat_view_eval(
        al_head(todo),
        mode,
        al_cons(al_list(ndone, al_tail(todo)), al_tail(kstk))
      );
    } else {
      return xa_mpat_view_cont(al_reverse(ndone), mode, al_tail(kstk));
    }
  }
}

/// Rewrites the pattern of every split clause `(pat hasg guard body)` into its legacy view.
[[nodiscard]] AlVal xa_mpat_view_scls(auto scls, auto mode, auto acc) {
  if (al_is_null(scls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(scls);
    return xa_mpat_view_scls(
      al_tail(scls),
      mode,
      al_cons(al_cons(xa_mpat_view_eval(al_head(cl), mode, nullptr), al_tail(cl)), acc)
    );
  }
}

/// Binder symbols of a pattern in a stable order (first `or` alternative), read from its binder-preserving view.
[[nodiscard]] AlVal xa_mpat_binders(auto p, auto allow_adt, auto stbl) {
  const auto vw = xa_mpat_view_eval(p, "dup", nullptr);
  return xa_mac_strs_to_syms(
    al_reverse(xa_mac_avl_vals_stk(
      al_list(xa_mac_pat_flat_vars_loop(al_list(vw), allow_adt, stbl, nullptr)),
      nullptr
    )),
    nullptr
  );
}

/// Rebuilds a record field item around a rewritten sub-pattern `s`.
[[nodiscard]] AlVal xa_mpat_field_item(auto f, auto s) {
  const auto k = al_sym(al_head(f));
  const auto mode = al_nth(int64_t{1}, f);
  if (al_equal(mode, "req")) {
    return al_list(k, s);
  } else if (al_equal(mode, "opt")) {
    return al_list(k, al_sym(":opt"), s);
  } else {
    return al_list(k, al_sym(":opt"), s, al_nth(int64_t{3}, f));
  }
}

/// Rebuilds record field items from parsed fields and rewritten sub-patterns (same order).
[[nodiscard]] AlVal xa_mpat_field_items(auto fs, auto subs, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_field_items(
      al_tail(fs),
      al_tail(subs),
      al_cons(xa_mpat_field_item(al_head(fs), al_head(subs)), acc)
    );
  }
}

/// Splits a compound pattern into `(data . kids)`: data is `("gen" hd)`, `(":" hd T)` or `("rec" hd fields open)`.
[[nodiscard]] AlVal xa_mpat_decompose(auto p) {
  const auto hn = xa_mpat_hn(p);
  if (al_equal(hn, ":")) {
    const auto pt = xa_mpat_parse_ty(p);
    return al_cons(al_list(":", al_head(p), al_tail(pt)), al_list(al_head(pt)));
  } else if (al_equal(hn, "record")) {
    const auto pr = xa_mpat_parse_rec(p);
    return al_cons(al_list("rec", al_head(p), al_head(pr), al_nth(int64_t{1}, pr)), xa_mpat_field_subs(al_head(pr), nullptr));
  } else {
    return al_cons(al_list("gen", al_head(p)), al_tail(p));
  }
}

/// Inverse of `xa-mpat-decompose` over rewritten kids.
[[nodiscard]] AlVal xa_mpat_recompose(auto data, auto kids) {
  const auto kind = al_head(data);
  if (al_equal(kind, ":")) {
    return al_list(al_nth(int64_t{1}, data), al_head(kids), al_nth(int64_t{2}, data));
  } else if (al_equal(kind, "rec")) {
    const auto items = xa_mpat_field_items(al_nth(int64_t{2}, data), kids, nullptr);
    return al_cons(al_nth(int64_t{1}, data), al_if(al_truthy(al_nth(int64_t{3}, data)), [&]() { return xa_append_fast(items, al_list(al_sym("&open"))); }, [&]() { return items; }));
  } else {
    return al_cons(al_nth(int64_t{1}, data), kids);
  }
}

/// Prepends every alternative of one child to one partial reversed kid list.
[[nodiscard]] AlVal xa_mpat_cross_one(auto part, auto alts, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    return xa_mpat_cross_one(part, al_tail(alts), al_cons(al_cons(al_head(alts), part), acc));
  }
}

/// Cartesian step: extends every partial kid list with every alternative of the next child (capped at 128).
[[nodiscard]] AlVal xa_mpat_cross(auto parts, auto alts, auto acc) {
  if (xa_list_len(acc) > int64_t{128}) {
    throw std::runtime_error(al_str("Match error: or-pattern expansion exceeds 128 branches"));
  } else if (al_is_null(parts)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_cross(al_tail(parts), alts, xa_mpat_cross_one(al_head(parts), alts, acc));
  }
}

/// Recomposes every partial kid list into a full pattern.
[[nodiscard]] AlVal xa_mpat_recompose_all(auto data, auto parts, auto acc) {
  if (al_is_null(parts)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_recompose_all(
      data,
      al_tail(parts),
      al_cons(xa_mpat_recompose(data, al_reverse(al_head(parts))), acc)
    );
  }
}

/// Explicit-stack expansion of a pattern into its `or`-free alternatives, descending only into sub-pattern
/// positions (never types, keys or defaults).
[[nodiscard]] AlVal xa_mpat_alts_eval(auto p, auto kstk) {
  const auto hn = xa_mpat_hn(p);
  if (al_equal(hn, "") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_is_null(xa_proper_list_p(p))) {
    return xa_mpat_alts_cont(al_list(p), kstk);
  } else if (al_equal(hn, "or")) {
    if (al_is_null(al_tail(p))) {
      return xa_mpat_alts_cont(nullptr, kstk);
    } else {
      return xa_mpat_alts_eval(
        al_nth(int64_t{1}, p),
        al_cons(al_list("or", nullptr, al_tail(al_tail(p))), kstk)
      );
    }
  } else {
    const auto dk = xa_mpat_decompose(p);
    if (al_is_null(al_tail(dk))) {
      return xa_mpat_alts_cont(al_list(p), kstk);
    } else {
      return xa_mpat_alts_eval(
        al_head(al_tail(dk)),
        al_cons(al_list("cmp", al_head(dk), al_list(nullptr), al_tail(al_tail(dk))), kstk)
      );
    }
  }
}

/// Continuation of `xa-mpat-alts-eval` combining child alternatives.
[[nodiscard]] AlVal xa_mpat_alts_cont(auto val, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    if (al_equal(al_head(fr), "or")) {
      const auto acc = xa_append_fast(al_nth(int64_t{1}, fr), val);
      const auto todo = al_nth(int64_t{2}, fr);
      if (xa_list_len(acc) > int64_t{128}) {
        throw std::runtime_error(al_str("Match error: or-pattern expansion exceeds 128 branches"));
      } else if (al_is_null(todo)) {
        return xa_mpat_alts_cont(acc, rem);
      } else {
        return xa_mpat_alts_eval(al_head(todo), al_cons(al_list("or", acc, al_tail(todo)), rem));
      }
    } else {
      const auto parts = xa_mpat_cross(al_nth(int64_t{2}, fr), val, nullptr);
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        return xa_mpat_alts_cont(xa_mpat_recompose_all(al_nth(int64_t{1}, fr), parts, nullptr), rem);
      } else {
        return xa_mpat_alts_eval(
          al_head(todo),
          al_cons(al_list("cmp", al_nth(int64_t{1}, fr), parts, al_tail(todo)), rem)
        );
      }
    }
  }
}

/// Raises the no-runtime-test diagnostic for a raw type (a type parameter, an unknown name, `values`, ...).
[[nodiscard]] AlVal xa_mpat_untestable(auto rt) {
  throw std::runtime_error(al_str(al_cat("Match error: type pattern cannot test ", al_format_sexp(rt))));
}

/// Shadow-proof 61-bit fixnum test, the `i64` spelling of `xa-inline-type-guard-base`.
[[nodiscard]] AlVal xa_mpat_fix_test(auto v) {
  return al_list(
    al_sym("and"),
    al_list(al_sym("__xa_b_numberp"), v),
    al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), v)),
    al_list(al_sym("__xa_b_>="), v, int64_t{-1152921504606846976LL}),
    al_list(al_sym("__xa_b_<="), v, int64_t{1152921504606846975LL})
  );
}

/// Test for a builtin type name (bare containers test their kind only); nil when `nm` is not a builtin. `bool` is
/// strict everywhere: exactly `t` or `nil`.
[[nodiscard]] AlVal xa_mpat_tt_prim(auto nm, auto v) {
  if (al_equal(nm, "any")) {
    return true;
  } else if (al_truthy(xa_str_in(nm, "i64", "fixnum"))) {
    return xa_mpat_fix_test(v);
  } else if (al_truthy(xa_str_in(nm, "int", "integer"))) {
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_b_numberp"), v),
      al_list(al_sym("__xa_b_not"), al_list(al_sym("__xa_b_f64p"), v))
    );
  } else if (al_truthy(xa_str_in(nm, "num", "number"))) {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_numberp"), v),
      al_list(al_sym("__xa_b_f64p"), v)
    );
  } else if (al_truthy(xa_str_in(nm, "f64", "float"))) {
    return al_list(al_sym("__xa_b_f64p"), v);
  } else if (al_truthy(xa_str_in(nm, "str", "string"))) {
    return al_list(al_sym("__xa_b_stringp"), v);
  } else if (al_truthy(xa_str_in(nm, "sym", "symbol"))) {
    return al_list(al_sym("__xa_b_symbolp"), v);
  } else if (al_truthy(xa_str_in(nm, "bool", "boolean"))) {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_eq"), v, al_list(al_sym("quote"), true)),
      al_list(al_sym("__xa_b_null"), v)
    );
  } else if (al_equal(nm, "nil")) {
    return al_list(al_sym("__xa_b_null"), v);
  } else if (al_equal(nm, "list")) {
    return al_list(
      al_sym("or"),
      al_list(al_sym("__xa_b_null"), v),
      al_list(al_sym("__xa_b_pairp"), v)
    );
  } else if (al_equal(nm, "pair")) {
    return al_list(al_sym("__xa_b_pairp"), v);
  } else if (al_truthy(xa_str_in(nm, "vec", "vector", "tuple"))) {
    return al_list(al_sym("__xa_b_vecp"), v);
  } else if (al_equal(nm, "map")) {
    return al_list(al_sym("__xa_b_mapp"), v);
  } else if (al_truthy(xa_str_in(nm, "fn", "function"))) {
    return al_list(al_sym("__xa_b_functionp"), v);
  } else if (al_truthy(xa_str_in(
    nm,
    "slice",
    "strbuf",
    "ext-bytes",
    "mut-bytes",
    "pid",
    "future",
    "pvec",
    "i64-vec",
    "f64-vec",
    "f32-vec",
    "i32-vec",
    "u8-vec"
  ))) {
    return xa_inline_type_guard_base(v, nm, nullptr);
  } else {
    return nullptr;
  }
}

/// A list of `n` wildcard patterns.
[[nodiscard]] AlVal xa_mpat_wilds(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_mpat_wilds((n - int64_t{1}), al_cons(al_sym("_"), acc));
  }
}

/// Disjunction of the header tests of every variant of a data type record `drec` over symbol `v`.
[[nodiscard]] AlVal xa_mpat_tt_variants(auto vmeta, auto v, auto stbl, auto gid, auto acc) {
  if (al_is_null(vmeta)) {
    return al_cons(xa_mac_mk_or(al_reverse(acc)), gid);
  } else {
    const auto ent = al_head(vmeta);
    const auto vs = al_sym(al_head(ent));
    const auto nf = xa_list_len(al_nth(int64_t{2}, ent));
    const auto tr = xa_mac_pt_eval(
      al_if(al_equal(nf, int64_t{0}), [&]() { return vs; }, [&]() { return al_cons(vs, xa_mpat_wilds(nf, nullptr)); }),
      v,
      true,
      nullptr,
      stbl,
      gid
    );
    return xa_mpat_tt_variants(al_tail(vmeta), v, stbl, al_tail(tr), al_cons(al_head(tr), acc));
  }
}

/// Header test of a nominal named `nm` (data type: any variant; struct: its header, including raw unboxed
/// structs), or nil when `nm` names neither.
[[nodiscard]] AlVal xa_mpat_tt_nominal(auto nm, auto v, auto stbl, auto gid) {
  const auto drec = xa_sb_get_val(al_cat("__data_type:", nm), stbl);
  const auto shit = xa_avl_get(nm, stbl);
  if (al_is_pair(drec)) {
    return xa_mpat_tt_variants(al_nth(int64_t{2}, drec), v, stbl, gid, nullptr);
  } else if ((!al_is_null(shit)) &&
    al_is_pair(al_tail(shit)) &&
    al_is_sym(al_head(al_tail(shit))) &&
    al_is_int(al_tail(al_tail(shit)))) {
    return xa_mac_pt_eval(
      al_cons(al_sym(nm), xa_mpat_wilds(al_tail(al_tail(shit)), nullptr)),
      v,
      nullptr,
      nullptr,
      stbl,
      gid
    );
  } else {
    return nullptr;
  }
}

/// Test of a type name: a declared nominal shadows only `num` / `number`; otherwise builtins first.
[[nodiscard]] AlVal xa_mpat_tt_name(auto rt, auto v, auto stbl, auto gid) {
  const auto nm = al_string_downcase(al_str(rt));
  const auto nom = al_if((al_is_null(xa_builtin_type_name_p(nm)) || al_truthy(xa_num_prim_name_p(nm))), [&]() { return xa_mpat_tt_nominal(nm, v, stbl, gid); }, [&]() { return nullptr; });
  if (!al_is_null(nom)) {
    return nom;
  } else {
    const auto pt = xa_mpat_tt_prim(nm, v);
    if (al_is_null(pt)) {
      return xa_mpat_untestable(rt);
    } else {
      return al_cons(pt, gid);
    }
  }
}

/// True for an inline refinement spec `(Base binder pred ...)` over a builtin base.
[[nodiscard]] AlVal xa_mpat_refine_form_p(auto rt) {
  return al_and(
    xa_proper_list_p(rt),
    [&]() -> AlVal {
      return al_and(
        (xa_list_len(rt) >= int64_t{3}),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(rt)),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_nth(int64_t{1}, rt)),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_is_null(al_nth(int64_t{1}, rt)))),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_nth(int64_t{2}, rt)),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto s = al_string_downcase(al_str(al_head(rt)));
                            return al_and(
                              al_is_null(xa_ref_param_head_p(s)),
                              [&]() -> AlVal {
                                return al_or(xa_builtin_type_name_p(s), [&]() -> AlVal { return xa_num_prim_name_p(s); });
                              }
                            );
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

/// Starts the record type test over symbol `v`: `(and (mapp v) (let* (probes) (and field-tests... count)))`.
[[nodiscard]] AlVal xa_mpat_tt_rec_start(auto rt, auto v, auto stbl, auto gid, auto kstk) {
  const auto pr = xa_rec_parse(rt);
  const auto fr = al_list(
    "rec",
    v,
    al_nth(int64_t{0}, pr),
    nullptr,
    nullptr,
    int64_t{0},
    nullptr,
    (!(al_truthy(al_nth(int64_t{1}, pr)))),
    nullptr
  );
  return xa_mpat_tt_rec_next(fr, stbl, gid, kstk);
}

/// Emits the probes of the next record field and evaluates its type test, or finishes the record test.
[[nodiscard]] AlVal xa_mpat_tt_rec_next(auto fr, auto stbl, auto gid, auto kstk) {
  const auto v = al_nth(int64_t{1}, fr);
  const auto fields = al_nth(int64_t{2}, fr);
  if (al_is_null(fields)) {
    return xa_mpat_tt_cont(xa_mpat_tt_rec_done(fr), stbl, gid, kstk);
  } else {
    const auto f = al_head(fields);
    const auto qk = al_list(al_sym("quote"), al_sym(al_head(f)));
    const auto g1 = xa_mac_gensym(gid);
    const auto g2 = xa_mac_gensym(al_tail(g1));
    const auto r = al_head(g1);
    const auto h = al_head(g2);
    const auto bnds = al_cons(al_list(
      h,
      al_list(al_sym("if"), r, true, xa_mpat_many(al_list(al_sym("__xa_b_map-has"), v, qk)))
    ), al_cons(al_list(r, xa_mpat_many(al_list(al_sym("__xa_b_map-get"), v, qk))), al_nth(int64_t{4}, fr)));
    const auto nfr = al_list(
      "rec",
      v,
      al_tail(fields),
      al_nth(int64_t{3}, fr),
      bnds,
      al_nth(int64_t{5}, fr),
      al_nth(int64_t{6}, fr),
      al_nth(int64_t{7}, fr),
      al_list(r, h, al_nth(int64_t{1}, f))
    );
    return xa_mpat_tt_eval(al_nth(int64_t{2}, f), r, stbl, al_tail(g2), al_cons(nfr, kstk));
  }
}

/// Closes a record test frame into its final expression.
[[nodiscard]] AlVal xa_mpat_tt_rec_done(auto fr) {
  const auto v = al_nth(int64_t{1}, fr);
  const auto conj = al_nth(int64_t{3}, fr);
  const auto cnt = xa_mpat_count_expr(al_nth(int64_t{5}, fr), al_nth(int64_t{6}, fr));
  const auto conj2 = al_if(al_truthy(al_nth(int64_t{7}, fr)), [&]() { return al_cons(al_list(al_sym("__xa_b_fx="), xa_mpat_many(al_list(al_sym("__xa_b_map-len"), v)), cnt), conj); }, [&]() { return conj; });
  const auto body = xa_mac_mk_and(al_reverse(conj2));
  if (al_is_null(al_nth(int64_t{4}, fr)) && al_eq(body, true)) {
    return al_list(al_sym("__xa_b_mapp"), v);
  } else {
    return al_list(
      al_sym("and"),
      al_list(al_sym("__xa_b_mapp"), v),
      al_list(al_sym("let*"), al_reverse(al_nth(int64_t{4}, fr)), body)
    );
  }
}

/// Expected `map-len` of a closed record: `nreq` plus one for each presence flag in `hs` that holds.
[[nodiscard]] AlVal xa_mpat_count_expr(auto nreq, auto hs) {
  if (al_is_null(hs)) {
    return nreq;
  } else {
    return xa_mpat_count_expr(
      al_list(
        al_sym("__xa_b_fx+"),
        nreq,
        al_list(al_sym("if"), al_head(hs), int64_t{1}, int64_t{0})
      ),
      al_tail(hs)
    );
  }
}

/// Explicit-stack builder of the runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
[[nodiscard]] AlVal xa_mpat_tt_eval(auto rt, auto v, auto stbl, auto gid, auto kstk) {
  if (al_is_null(rt)) {
    return xa_mpat_tt_cont(al_list(al_sym("__xa_b_null"), v), stbl, gid, kstk);
  } else if (al_is_sym(rt) && al_truthy(xa_trdyn_name_p(al_string_downcase(al_str(rt))))) {
    return xa_trdyn_pat_untestable(al_string_downcase(al_str(rt)));
  } else if (al_is_pair(rt) &&
    al_is_sym(al_head(rt)) &&
    al_truthy(xa_trdyn_name_p(al_string_downcase(al_str(al_head(rt)))))) {
    return xa_trdyn_pat_untestable(al_string_downcase(al_str(al_head(rt))));
  } else if (!(al_is_null(xa_nt_step_name(rt, stbl)))) {
    return xa_mpat_tt_cont(
      xa_nt_rep_test(v, al_head(xa_nt_rep(xa_nt_step_name(rt, stbl), stbl)), stbl),
      stbl,
      gid,
      kstk
    );
  } else if (al_is_sym(rt)) {
    const auto r = xa_mpat_tt_name(rt, v, stbl, gid);
    return xa_mpat_tt_cont(al_head(r), stbl, al_tail(r), kstk);
  } else if (al_is_pair(rt) && al_is_sym(al_head(rt)) && (!al_is_null(al_head(rt)))) {
    const auto hs = al_string_downcase(al_str(al_head(rt)));
    if (al_equal(hs, "quote")) {
      return xa_mpat_tt_cont(xa_sym_guard_ast(v, xa_sym_type_quote_name(rt)), stbl, gid, kstk);
    } else if (al_equal(hs, "or")) {
      if (al_is_null(al_tail(rt))) {
        return xa_mpat_tt_cont(nullptr, stbl, gid, kstk);
      } else {
        return xa_mpat_tt_eval(
          al_nth(int64_t{1}, rt),
          v,
          stbl,
          gid,
          al_cons(al_list("or", nullptr, al_tail(al_tail(rt)), v), kstk)
        );
      }
    } else if (al_equal(hs, "?")) {
      if (al_is_pair(al_tail(rt))) {
        return xa_mpat_tt_eval(al_nth(int64_t{1}, rt), v, stbl, gid, al_cons(al_list("opt", v), kstk));
      } else {
        return xa_mpat_untestable(rt);
      }
    } else if (al_truthy(xa_rec_type_p(rt))) {
      return xa_mpat_tt_rec_start(rt, v, stbl, gid, kstk);
    } else if (al_equal(hs, "__xa_refined")) {
      return xa_mpat_tt_eval(al_nth(int64_t{1}, rt), v, stbl, gid, kstk);
    } else if (al_equal(hs, "struct") &&
      al_is_pair(al_tail(rt)) &&
      al_is_sym(al_nth(int64_t{1}, rt)) &&
      al_is_null(al_tail(al_tail(rt)))) {
      return xa_mpat_tt_eval(al_nth(int64_t{1}, rt), v, stbl, gid, kstk);
    } else if (!al_is_null(xa_vecn_parse(rt))) {
      const auto vk = al_nth(int64_t{0}, xa_vecn_parse(rt));
      return xa_mpat_tt_cont(
        al_if(al_equal(vk, "vec"), [&]() { return al_list(al_sym("__xa_b_vecp"), v); }, [&]() { return xa_mpat_tt_prim(vk, v); }),
        stbl,
        gid,
        kstk
      );
    } else if (al_truthy(xa_type_is_unique_p(rt))) {
      return xa_mpat_tt_eval(al_sym(xa_type_unique_base(rt)), v, stbl, gid, kstk);
    } else if (al_truthy(xa_mpat_refine_form_p(rt))) {
      return xa_mpat_tt_eval(al_head(rt), v, stbl, gid, kstk);
    } else if (al_truthy(xa_str_in(
      hs,
      "vec",
      "vector",
      "list",
      "map",
      "pvec",
      "pair",
      "tuple",
      "pid",
      "future",
      "fn",
      "function"
    ))) {
      return xa_mpat_tt_cont(xa_mpat_tt_prim(hs, v), stbl, gid, kstk);
    } else {
      const auto nom = xa_mpat_tt_nominal(hs, v, stbl, gid);
      if (al_is_null(nom)) {
        return xa_mpat_untestable(rt);
      } else {
        return xa_mpat_tt_cont(al_head(nom), stbl, al_tail(nom), kstk);
      }
    }
  } else {
    return xa_mpat_untestable(rt);
  }
}

/// Continuation of `xa-mpat-tt-eval`: `or` disjunctions, `?` wrappers and record field conjuncts.
[[nodiscard]] AlVal xa_mpat_tt_cont(auto val, auto stbl, auto gid, auto kstk) {
  if (al_is_null(kstk)) {
    return al_cons(val, gid);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, "or")) {
      const auto done = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mpat_tt_cont(xa_mac_mk_or(al_reverse(done)), stbl, gid, rem);
      } else {
        return xa_mpat_tt_eval(
          al_head(todo),
          al_nth(int64_t{3}, fr),
          stbl,
          gid,
          al_cons(al_list("or", done, al_tail(todo), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (al_equal(kind, "opt")) {
      return xa_mpat_tt_cont(
        al_if(al_eq(val, true), [&]() { return true; }, [&]() { return al_list(al_sym("or"), al_list(al_sym("__xa_b_null"), al_nth(int64_t{1}, fr)), val); }),
        stbl,
        gid,
        rem
      );
    } else {
      const auto cur = al_nth(int64_t{8}, fr);
      const auto h = al_nth(int64_t{1}, cur);
      const auto req = al_nth(int64_t{2}, cur);
      const auto conj = [&]() -> AlVal {
        if (al_truthy(req)) {
          return al_cons(al_if(al_eq(val, true), [&]() { return h; }, [&]() { return al_list(al_sym("and"), h, val); }), al_nth(int64_t{3}, fr));
        } else if (al_eq(val, true)) {
          return al_nth(int64_t{3}, fr);
        } else {
          return al_cons(al_list(al_sym("if"), h, val, true), al_nth(int64_t{3}, fr));
        }
      }();
      const auto nreq = al_if(al_truthy(req), [&]() { return (al_nth(int64_t{5}, fr) + int64_t{1}); }, [&]() { return al_nth(int64_t{5}, fr); });
      const auto hs = al_if(al_truthy(req), [&]() { return al_nth(int64_t{6}, fr); }, [&]() { return al_cons(h, al_nth(int64_t{6}, fr)); });
      const auto nfr = al_list(
        "rec",
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        conj,
        al_nth(int64_t{4}, fr),
        nreq,
        hs,
        al_nth(int64_t{7}, fr),
        nullptr
      );
      return xa_mpat_tt_rec_next(nfr, stbl, gid, rem);
    }
  }
}

/// Runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`.
[[nodiscard]] AlVal xa_mpat_type_test(auto rt, auto v, auto stbl, auto gid) {
  return xa_mpat_tt_eval(rt, v, stbl, gid, nullptr);
}

/// True for the wildcard symbol `_`.
[[nodiscard]] AlVal xa_mpat_wild_p(auto p) {
  return (al_is_sym(p) && (!al_is_null(p)) && al_equal(al_str(p), "_"));
}

/// Field descriptor marker: the static type of field `kstr` of the map described by `msdx` in `mode`, narrowed by `rsum`.
[[nodiscard]] AlVal xa_mpat_fsdx(auto msdx, auto kstr, auto mode, auto pri, auto rsum) {
  return xa_mpat_mark(nullptr, al_list(al_sym("__xa_mfld"), msdx, al_sym(kstr), mode, pri, rsum));
}

/// Pushes `(0 kid v sdx nil)` items for slot reads of kids (skipping wildcards), binding each read to a temporary;
/// `rd` builds the runtime read of slot `i` and `sd` its descriptor. Returns `(stk steps gid)`.
[[nodiscard]] AlVal xa_mpat_pc_slots(auto kids, auto i, auto v, auto sdx, auto rds, auto sds, auto stk, auto steps, auto gid) {
  if (al_is_null(kids)) {
    return al_list(stk, steps, gid);
  } else {
    const auto k = al_head(kids);
    if (al_truthy(xa_mpat_wild_p(k))) {
      return xa_mpat_pc_slots(
        al_tail(kids),
        (i + int64_t{1}),
        v,
        sdx,
        al_tail(rds),
        al_tail(sds),
        stk,
        steps,
        gid
      );
    } else {
      const auto gp = xa_mac_gensym(gid);
      const auto tmp = al_head(gp);
      return xa_mpat_pc_slots(
        al_tail(kids),
        (i + int64_t{1}),
        v,
        sdx,
        al_tail(rds),
        al_tail(sds),
        al_cons(al_list(int64_t{0}, k, tmp, al_head(sds), nullptr), stk),
        al_cons(al_list(al_sym("b"), tmp, xa_mpat_many(al_head(rds))), steps),
        al_tail(gp)
      );
    }
  }
}

/// Slot reads `(vec-ref v i)` for i from `i0` over `n` kids, plus their descriptors over `sdx`.
[[nodiscard]] AlVal xa_mpat_vref_reads(auto n, auto i, auto v, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_mpat_vref_reads(
      (n - int64_t{1}),
      (i + int64_t{1}),
      v,
      al_cons(al_list(al_sym("__xa_b_vec-ref"), v, i), acc)
    );
  }
}

/// Descriptors of variant field reads: `(let ((vs <sdx narrowed to D>)) <typed field read>)` per field.
[[nodiscard]] AlVal xa_mpat_var_sds(auto n, auto i, auto vs, auto nsdx, auto vname, auto stbl, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xa_mpat_var_sds(
      (n - int64_t{1}),
      (i + int64_t{1}),
      vs,
      nsdx,
      vname,
      stbl,
      al_cons(al_list(
        al_sym("let"),
        al_list(al_list(vs, nsdx)),
        xa_mac_adt_fld_proj(vs, i, vname, stbl)
      ), acc)
    );
  }
}

/// Reverses kid items so the first kid is processed first.
[[nodiscard]] AlVal xa_mpat_rev_items(auto stk0, auto stk) {
  if (al_is_null(stk0)) {
    return stk;
  } else {
    return xa_mpat_rev_items(al_tail(stk0), al_cons(al_head(stk0), stk));
  }
}

/// Compiles a struct or variant pattern: header test, then one temporary per non-wildcard field. The fields read a
/// value narrowed by a marker naming the variant (or the struct) and the priors `apri` of a top-level position, so the
/// checker decides its admissibility as it does a typed match's variant or struct arm (a vector forging the header, a
/// newtype over the nominal); a struct's fields then read that narrowed value.
[[nodiscard]] AlVal xa_mpat_pc_nominal(auto p, auto v, auto sdx, auto apri, auto rem, auto steps, auto gid, auto ctx) {
  const auto stbl = al_nth(int64_t{3}, ctx);
  const auto hn = xa_mpat_hn(p);
  const auto args = al_tail(p);
  const auto shit = xa_avl_get(hn, stbl);
  const auto vrec = al_if(al_is_null(shit), [&]() { return xa_sb_get_val(al_cat("__data_var:", hn), stbl); }, [&]() { return nullptr; });
  const auto nf = [&]() -> AlVal {
    if (!al_is_null(shit)) {
      return al_tail(al_tail(shit));
    } else if (al_is_pair(vrec)) {
      return xa_list_len(al_nth(int64_t{3}, vrec));
    } else {
      return int64_t{-1};
    }
  }();
  if ((nf < int64_t{0}) || (!(al_equal(nf, xa_list_len(args))))) {
    [[maybe_unused]] const auto _e = xa_mac_pt_eval(p, v, true, nullptr, stbl, gid);
    return al_list(rem, steps, gid);
  } else {
    const auto hr = xa_mac_pt_eval(
      al_cons(al_head(p), xa_mpat_wilds(nf, nullptr)),
      v,
      true,
      nullptr,
      stbl,
      gid
    );
    const auto steps1 = al_if(al_eq(al_head(hr), true), [&]() { return steps; }, [&]() { return al_cons(al_list(true, al_head(hr)), steps); });
    const auto gp = xa_mac_gensym(al_tail(hr));
    const auto rds = xa_mpat_vref_reads(nf, int64_t{1}, v, nullptr);
    const auto sds = [&]() -> AlVal {
      if (al_is_null(shit)) {
        return xa_mpat_var_sds(
          nf,
          int64_t{1},
          al_head(gp),
          xa_mpat_mark(
            sdx,
            al_list(
              al_sym("__xa_mty"),
              al_sym(al_nth(int64_t{0}, vrec)),
              nullptr,
              al_sym("variant"),
              al_sym(hn),
              apri
            )
          ),
          hn,
          stbl,
          nullptr
        );
      } else {
        return xa_mpat_vref_reads(
          nf,
          int64_t{1},
          xa_mpat_mark(
            sdx,
            al_list(al_sym("__xa_mty"), al_sym(hn), nullptr, al_sym("struct"), al_sym(hn), apri)
          ),
          nullptr
        );
      }
    }();
    const auto r = xa_mpat_pc_slots(args, int64_t{1}, v, sdx, rds, sds, nullptr, steps1, al_tail(gp));
    return al_list(
      xa_mpat_rev_items(al_nth(int64_t{0}, r), rem),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

/// True when `nm` (lowercased) names a declared struct or ADT nominal in `stbl`.
[[nodiscard]] AlVal xa_mpat_nom_in_stbl_p(auto nm, auto stbl) {
  const auto shit = xa_avl_get(nm, stbl);
  return (al_is_pair(xa_sb_get_val(al_cat("__data_type:", nm), stbl)) ||
    ((!al_is_null(shit)) &&
      al_is_pair(al_tail(shit)) &&
      al_is_sym(al_head(al_tail(shit))) &&
      al_is_int(al_tail(al_tail(shit)))));
}

/// Explicit-stack check: true when every raw type on `stk` has a runtime guard that provably rejects `nil`
/// (excludes `any`, `nil`, `bool`, `sym`, `list`, `?`, enclosing function type parameters and unknown names).
[[nodiscard]] AlVal xa_mpat_rawt_nonnil_loop(auto stk, auto stbl, auto tps) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto rt = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(rt)) {
      return nullptr;
    } else if (al_is_sym(rt)) {
      const auto nm = al_string_downcase(al_str(rt));
      if ((al_is_null(tps) || al_is_null(xa_sb_has_p(nm, tps))) &&
        (al_truthy(xa_str_in(
            nm,
            "i64",
            "fixnum",
            "int",
            "integer",
            "num",
            "number",
            "f64",
            "float",
            "str",
            "string",
            "pair",
            "vec",
            "vector",
            "tuple",
            "pvec",
            "map",
            "fn",
            "function",
            "slice",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "future",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
          )) ||
          al_truthy(xa_mpat_nom_in_stbl_p(nm, stbl)))) {
        return xa_mpat_rawt_nonnil_loop(rem, stbl, tps);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(rt) &&
      al_truthy(xa_proper_list_p(rt)) &&
      al_is_sym(al_head(rt)) &&
      (!al_is_null(al_head(rt)))) {
      const auto hs = al_string_downcase(al_str(al_head(rt)));
      if ((!al_is_null(tps)) && (!(al_is_null(xa_sb_has_p(hs, tps))))) {
        return nullptr;
      } else if (al_truthy(xa_rec_type_p(rt))) {
        return xa_mpat_rawt_nonnil_loop(rem, stbl, tps);
      } else if (al_equal(hs, "__xa_refined")) {
        if (al_is_pair(al_tail(rt))) {
          return xa_mpat_rawt_nonnil_loop(al_cons(al_nth(int64_t{1}, rt), rem), stbl, tps);
        } else {
          return nullptr;
        }
      } else if (al_equal(hs, "struct")) {
        if (al_is_pair(al_tail(rt)) && al_is_sym(al_nth(int64_t{1}, rt))) {
          return xa_mpat_rawt_nonnil_loop(al_cons(al_nth(int64_t{1}, rt), rem), stbl, tps);
        } else {
          return nullptr;
        }
      } else if (al_equal(hs, "or")) {
        if (al_is_pair(al_tail(rt))) {
          return xa_mpat_rawt_nonnil_loop(xa_append_fast(al_tail(rt), rem), stbl, tps);
        } else {
          return nullptr;
        }
      } else if (al_truthy(xa_str_in(
        hs,
        "vec",
        "vector",
        "map",
        "pvec",
        "pair",
        "tuple",
        "pid",
        "future",
        "fn",
        "function",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "!vec",
        "!map",
        "!i64-vec",
        "!f64-vec",
        "!f32-vec",
        "!i32-vec",
        "!u8-vec",
        "&vec",
        "&map",
        "&i64-vec",
        "&f64-vec",
        "&f32-vec",
        "&i32-vec",
        "&u8-vec"
      ))) {
        return xa_mpat_rawt_nonnil_loop(rem, stbl, tps);
      } else if (al_truthy(xa_mpat_refine_form_p(rt))) {
        return xa_mpat_rawt_nonnil_loop(al_cons(al_head(rt), rem), stbl, tps);
      } else if (al_truthy(xa_mpat_nom_in_stbl_p(hs, stbl))) {
        return xa_mpat_rawt_nonnil_loop(rem, stbl, tps);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// True when every runtime value passing raw type `rt`'s guard is provably non-`nil`.
[[nodiscard]] AlVal xa_mpat_rawt_nonnil_p(auto rt, auto stbl) {
  return xa_mpat_rawt_nonnil_loop(al_list(rt), stbl, xa_sb_get_val("__fn_tparams", stbl));
}

/// True when `or`-free pattern `p` can never match runtime value `nil`, allowing a `"req"` record field to skip its
/// `map-has` presence test without changing absent vs present-`nil` behavior.
[[nodiscard]] AlVal xa_mpat_rejects_nil_p(auto p, auto allow_adt, auto stbl) {
  if (al_is_null(p)) {
    return nullptr;
  } else if (al_eq(p, true) || al_is_str(p) || al_is_int(p) || al_is_f64(p)) {
    return true;
  } else if (al_is_sym(p)) {
    const auto s = al_string_downcase(al_str(p));
    return al_or(
      al_equal(s, "t"),
      [&]() -> AlVal {
        return al_and(
          allow_adt,
          [&]() -> AlVal {
            return ((!(al_truthy(xa_str_in(s, "nil", "_")))) &&
              al_is_pair(xa_sb_get_val(al_cat("__data_var:", s), stbl)));
          }
        );
      }
    );
  } else if (al_is_pair(p)) {
    const auto hn = xa_mpat_hn(p);
    if (al_equal(hn, "quote")) {
      return (al_is_pair(al_tail(p)) && (!(al_is_null(al_nth(int64_t{1}, p)))));
    } else if (al_equal(hn, "__xa_vec_lit") || al_truthy(xa_str_in(hn, "cons", "vec", "record"))) {
      return true;
    } else if (al_equal(hn, "list")) {
      return al_is_pair(al_tail(p));
    } else if (al_equal(hn, ":")) {
      if (al_truthy(xa_proper_list_p(p)) && al_equal(xa_list_len(p), int64_t{3})) {
        if (al_truthy(xa_mpat_rawt_nonnil_p(al_nth(int64_t{2}, p), stbl))) {
          return true;
        } else {
          return xa_mpat_rejects_nil_p(al_nth(int64_t{1}, p), allow_adt, stbl);
        }
      } else {
        return nullptr;
      }
    } else {
      return xa_mpat_nom_in_stbl_p(hn, stbl);
    }
  } else {
    return nullptr;
  }
}

/// Safe non-throwing parser of a `(record ...)` parameter raw type into `((kstr req rawT) ...)` for static field
/// non-nil and presence proofs, returning `nil` on any non-record or malformed shape.
[[nodiscard]] AlVal xa_mpat_srt_fields_loop(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else if (!al_is_pair(items)) {
    return nullptr;
  } else if (al_truthy(xa_rec_sym_is_p(al_head(items), "&open"))) {
    if (al_is_null(al_tail(items)) ||
      (al_is_null(al_tail(al_tail(items))) && al_is_sym(al_nth(int64_t{1}, items)))) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto it = al_head(items);
    if (al_is_pair(it) && al_truthy(xa_proper_list_p(it))) {
      const auto kstr = xa_rec_kw_name(al_head(it));
      const auto n = xa_list_len(it);
      if (al_is_null(kstr)) {
        return nullptr;
      } else if (al_equal(n, int64_t{2})) {
        return xa_mpat_srt_fields_loop(
          al_tail(items),
          al_cons(al_list(kstr, true, al_nth(int64_t{1}, it)), acc)
        );
      } else if (al_equal(n, int64_t{3}) && al_truthy(xa_rec_sym_is_p(al_nth(int64_t{1}, it), ":opt"))) {
        return xa_mpat_srt_fields_loop(
          al_tail(items),
          al_cons(al_list(kstr, nullptr, al_nth(int64_t{2}, it)), acc)
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Parses `srt` when it is a `(record ...)` / `(!record ...)` / `(&record ...)` type into `(ok . fields)`, else nil.
[[nodiscard]] AlVal xa_mpat_srt_rec(auto srt) {
  if (al_truthy(xa_rec_type_p(srt)) && al_truthy(xa_proper_list_p(srt))) {
    const auto fs = xa_mpat_srt_fields_loop(al_tail(srt), nullptr);
    if ((!al_is_null(fs)) ||
      al_is_null(al_tail(srt)) ||
      al_truthy(xa_rec_sym_is_p(al_head(al_tail(srt)), "&open"))) {
      return al_cons(true, fs);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Decides presence-check kind for one record field: `'always` (statically present), `'skip` (sub-pattern rejects nil),
/// `'rk` (`rk` itself is non-nil iff present), `'none` (unneeded), or `'has` (needs `map-has` when `rk` is nil).
[[nodiscard]] AlVal xa_mpat_field_hkind(auto f, auto closed, auto top, auto ctx) {
  const auto kstr = al_head(f);
  const auto mode = al_nth(int64_t{1}, f);
  const auto rinfo = al_if(al_truthy(top), [&]() { return al_nth(int64_t{4}, ctx); }, [&]() { return nullptr; });
  const auto rf = al_if((al_is_pair(rinfo) && (!al_is_null(al_tail(rinfo)))), [&]() { return xa_rec_field_of(al_tail(rinfo), kstr); }, [&]() { return nullptr; });
  const auto fnn = al_and(
    (!al_is_null(rf)),
    [&]() -> AlVal {
      return xa_mpat_rawt_nonnil_p(al_nth(int64_t{2}, rf), al_nth(int64_t{3}, ctx));
    }
  );
  const auto freq = al_and(fnn, [&]() -> AlVal { return al_nth(int64_t{1}, rf); });
  if (al_equal(mode, "req")) {
    if (al_truthy(freq)) {
      return al_sym("always");
    } else if (al_truthy(xa_mpat_rejects_nil_p(
      al_nth(int64_t{2}, f),
      al_nth(int64_t{2}, ctx),
      al_nth(int64_t{3}, ctx)
    ))) {
      return al_sym("skip");
    } else if (al_truthy(fnn)) {
      return al_sym("rk");
    } else {
      return al_sym("has");
    }
  } else if (al_equal(mode, "opt")) {
    if (!al_truthy(closed)) {
      return al_sym("none");
    } else if (al_truthy(freq)) {
      return al_sym("always");
    } else if (al_truthy(fnn)) {
      return al_sym("rk");
    } else {
      return al_sym("has");
    }
  } else {
    if (al_truthy(fnn)) {
      return al_sym("rk");
    } else {
      return al_sym("has");
    }
  }
}

/// Allocates presence-flag work for a record pattern's fields; returns `(items hks nreq gid)` with items in order.
[[nodiscard]] AlVal xa_mpat_pc_fields(auto fs, auto m, auto msdx, auto top, auto closed, auto rsum, auto ctx, auto items, auto hks, auto nreq, auto gid) {
  if (al_is_null(fs)) {
    return al_list(al_reverse(items), hks, nreq, gid);
  } else {
    const auto f = al_head(fs);
    const auto kstr = al_head(f);
    const auto mode = al_nth(int64_t{1}, f);
    const auto fcache = al_if(al_truthy(top), [&]() { return al_nth(int64_t{5}, ctx); }, [&]() { return nullptr; });
    const auto cached = al_if(al_is_null(fcache), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(kstr, fcache); });
    const auto g1 = al_if(al_is_null(cached), [&]() { return xa_mac_gensym(gid); }, [&]() { return al_cons(cached, gid); });
    const auto rk = al_head(g1);
    const auto hkd = xa_mpat_field_hkind(f, closed, top, ctx);
    const auto g2 = al_if(al_eq(hkd, al_sym("has")), [&]() { return xa_mac_gensym(al_tail(g1)); }, [&]() { return al_cons(nullptr, al_tail(g1)); });
    const auto h = al_head(g2);
    const auto defer_p = ((!al_truthy(closed)) && al_equal(mode, "dflt") && al_is_null(cached));
    const auto hks1 = [&]() -> AlVal {
      if (al_truthy(closed) && (!(al_equal(mode, "req")))) {
        if (al_eq(hkd, al_sym("has"))) {
          return al_cons(h, hks);
        } else if (al_eq(hkd, al_sym("rk"))) {
          return al_cons(rk, hks);
        } else {
          return hks;
        }
      } else {
        return hks;
      }
    }();
    const auto nreq1 = al_if((al_equal(mode, "req") || (al_truthy(closed) && al_eq(hkd, al_sym("always")))), [&]() { return (nreq + int64_t{1}); }, [&]() { return nreq; });
    return xa_mpat_pc_fields(
      al_tail(fs),
      m,
      msdx,
      top,
      closed,
      rsum,
      ctx,
      al_cons(al_list(int64_t{1}, f, m, msdx, rk, h, top, cached, hkd, defer_p, rsum), items),
      hks1,
      nreq1,
      al_tail(g2)
    );
  }
}

/// Compiles a record pattern over temporary `v`: optional `mapp` (elided when statically or previously proven), then
/// per-field probe items and the closed count test.
[[nodiscard]] AlVal xa_mpat_pc_record(auto p, auto v, auto sdx, auto top, auto rem, auto steps, auto gid, auto ctx) {
  const auto pr = xa_mpat_parse_rec(p);
  const auto closed = (!(al_truthy(al_nth(int64_t{1}, pr))));
  const auto rsum = xa_mpat_summary(p, al_nth(int64_t{2}, ctx), al_nth(int64_t{3}, ctx));
  const auto sm = al_if(al_truthy(top), [&]() { return al_nth(int64_t{6}, ctx); }, [&]() { return nullptr; });
  const auto steps1 = [&]() -> AlVal {
    if (al_eq(sm, true)) {
      return steps;
    } else if (al_is_sym(sm) && (!al_is_null(sm))) {
      return al_cons(al_list(true, sm), steps);
    } else {
      return al_cons(al_list(true, al_list(al_sym("__xa_b_mapp"), v)), steps);
    }
  }();
  const auto fr = xa_mpat_pc_fields(
    al_nth(int64_t{0}, pr),
    v,
    sdx,
    top,
    closed,
    rsum,
    ctx,
    nullptr,
    nullptr,
    int64_t{0},
    gid
  );
  const auto tail = al_if(al_truthy(closed), [&]() { return al_cons(al_list(int64_t{2}, v, al_nth(int64_t{2}, fr), al_reverse(al_nth(int64_t{1}, fr))), rem); }, [&]() { return rem; });
  return al_list(
    xa_mpat_rev_items(al_reverse(al_nth(int64_t{0}, fr)), tail),
    steps1,
    al_nth(int64_t{3}, fr)
  );
}

/// Compiles one record field probe: reuses cached reads, skips redundant `map-has` when sound, and defers `&open`
/// defaulted field probes to Phase 2 so failing arms never touch them.
[[nodiscard]] AlVal xa_mpat_pc_field(auto it, auto rem, auto steps, auto dflts, auto gid, auto ctx) {
  const auto f = al_nth(int64_t{1}, it);
  const auto m = al_nth(int64_t{2}, it);
  const auto msdx = al_nth(int64_t{3}, it);
  const auto rk = al_nth(int64_t{4}, it);
  const auto hk = al_nth(int64_t{5}, it);
  const auto pri = al_if(al_truthy(al_nth(int64_t{6}, it)), [&]() { return al_nth(int64_t{1}, ctx); }, [&]() { return nullptr; });
  const auto cached = al_nth(int64_t{7}, it);
  const auto hkd = al_nth(int64_t{8}, it);
  const auto defer_p = al_nth(int64_t{9}, it);
  const auto rsum = al_nth(int64_t{10}, it);
  const auto kstr = al_head(f);
  const auto mode = al_nth(int64_t{1}, f);
  const auto qk = al_list(al_sym("quote"), al_sym(kstr));
  if (al_truthy(defer_p)) {
    return al_list(
      rem,
      steps,
      al_cons(al_list(
        al_nth(int64_t{2}, f),
        rk,
        hk,
        al_nth(int64_t{3}, f),
        xa_mpat_fsdx(msdx, kstr, al_sym("dflt"), pri, rsum),
        msdx,
        kstr,
        pri,
        m,
        qk,
        hkd,
        rsum
      ), dflts),
      gid
    );
  } else {
    const auto s1 = al_if((!al_is_null(cached)), [&]() { return steps; }, [&]() { return al_cons(al_list(al_sym("b"), rk, xa_mpat_many(al_list(al_sym("__xa_b_map-get"), m, qk))), steps); });
    const auto s2 = [&]() -> AlVal {
      if (al_eq(hkd, al_sym("has"))) {
        return al_cons(al_list(
          al_sym("b"),
          hk,
          al_list(al_sym("if"), rk, true, xa_mpat_many(al_list(al_sym("__xa_b_map-has"), m, qk)))
        ), s1);
      } else {
        return s1;
      }
    }();
    const auto pres = [&]() -> AlVal {
      if (al_eq(hkd, al_sym("has"))) {
        return hk;
      } else if (al_eq(hkd, al_sym("rk"))) {
        return rk;
      } else {
        return nullptr;
      }
    }();
    if (al_equal(mode, "req")) {
      return al_list(
        al_cons(al_list(
          int64_t{0},
          al_nth(int64_t{2}, f),
          rk,
          xa_mpat_fsdx(msdx, kstr, al_sym("req"), pri, rsum),
          nullptr
        ), rem),
        al_if(al_is_null(pres), [&]() { return s2; }, [&]() { return al_cons(al_list(true, pres), s2); }),
        dflts,
        gid
      );
    } else if (al_equal(mode, "opt")) {
      return al_list(
        al_cons(al_list(
          int64_t{0},
          al_nth(int64_t{2}, f),
          rk,
          xa_mpat_fsdx(msdx, kstr, al_sym("opt"), pri, rsum),
          nullptr
        ), rem),
        s2,
        dflts,
        gid
      );
    } else {
      return al_list(
        rem,
        s2,
        al_cons(al_list(
          al_nth(int64_t{2}, f),
          rk,
          pres,
          al_nth(int64_t{3}, f),
          xa_mpat_fsdx(msdx, kstr, al_sym("dflt"), pri, rsum),
          msdx,
          kstr,
          pri,
          nullptr,
          nullptr,
          nullptr,
          rsum
        ), dflts),
        gid
      );
    }
  }
}

/// Compiles one pattern item; returns `(stk steps outs gid)`.
[[nodiscard]] AlVal xa_mpat_pc_pat(auto it, auto rem, auto steps, auto outs, auto gid, auto ctx) {
  const auto p = al_nth(int64_t{1}, it);
  const auto v = al_nth(int64_t{2}, it);
  const auto sdx = al_nth(int64_t{3}, it);
  const auto top = al_nth(int64_t{4}, it);
  const auto allow_adt = al_nth(int64_t{2}, ctx);
  const auto stbl = al_nth(int64_t{3}, ctx);
  const auto hn = xa_mpat_hn(p);
  if (al_truthy(xa_mac_pat_var_sym_p(p, allow_adt, stbl))) {
    return al_list(rem, steps, al_cons(al_list(p, v, sdx), outs), gid);
  } else if (al_truthy(xa_mpat_wild_p(p))) {
    return al_list(rem, steps, outs, gid);
  } else if (al_equal(hn, "") || al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
    const auto tr = xa_mac_pt_eval(p, v, allow_adt, nullptr, stbl, gid);
    return al_list(
      rem,
      al_if(al_eq(al_head(tr), true), [&]() { return steps; }, [&]() { return al_cons(al_list(true, al_head(tr)), steps); }),
      outs,
      al_tail(tr)
    );
  } else if (al_equal(hn, "list")) {
    return al_list(
      al_cons(al_list(int64_t{0}, xa_mac_desugar_list(al_tail(p)), v, sdx, top), rem),
      steps,
      outs,
      gid
    );
  } else if (al_equal(hn, "cons")) {
    if (!(al_equal(xa_list_len(al_tail(p)), int64_t{2}))) {
      throw std::runtime_error(al_str("match: cons pattern expects 2 args"));
    } else {
      const auto r = xa_mpat_pc_slots(
        al_tail(p),
        int64_t{0},
        v,
        sdx,
        al_list(al_list(al_sym("__xa_b_car"), v), al_list(al_sym("__xa_b_cdr"), v)),
        al_list(al_list(al_sym("__xa_b_car"), sdx), al_list(al_sym("__xa_b_cdr"), sdx)),
        nullptr,
        al_cons(al_list(true, al_list(al_sym("__xa_b_pairp"), v)), steps),
        gid
      );
      return al_list(
        xa_mpat_rev_items(al_nth(int64_t{0}, r), rem),
        al_nth(int64_t{1}, r),
        outs,
        al_nth(int64_t{2}, r)
      );
    }
  } else if (al_equal(hn, "vec")) {
    const auto k = xa_list_len(al_tail(p));
    const auto tst = al_list(
      al_sym("and"),
      al_list(al_sym("__xa_b_vecp"), v),
      al_list(al_sym("__xa_b_fx="), xa_mpat_many(al_list(al_sym("__xa_b_vec-len"), v)), k)
    );
    const auto r = xa_mpat_pc_slots(
      al_tail(p),
      int64_t{0},
      v,
      sdx,
      xa_mpat_vref_reads(k, int64_t{0}, v, nullptr),
      xa_mpat_vref_reads(k, int64_t{0}, sdx, nullptr),
      nullptr,
      al_cons(al_list(true, tst), steps),
      gid
    );
    return al_list(
      xa_mpat_rev_items(al_nth(int64_t{0}, r), rem),
      al_nth(int64_t{1}, r),
      outs,
      al_nth(int64_t{2}, r)
    );
  } else if (al_equal(hn, "record")) {
    const auto r = xa_mpat_pc_record(p, v, sdx, top, rem, steps, gid, ctx);
    return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), outs, al_nth(int64_t{2}, r));
  } else if (al_equal(hn, ":")) {
    const auto pt = xa_mpat_parse_ty(p);
    const auto pri = al_if(al_truthy(top), [&]() { return al_nth(int64_t{1}, ctx); }, [&]() { return nullptr; });
    const auto tsdx = xa_mpat_mark(sdx, al_list(al_sym("__xa_mty"), al_tail(pt), pri));
    const auto tr = xa_mpat_type_test(al_tail(pt), v, stbl, gid);
    const auto chk = al_list(true, xa_mpat_mark(true, al_list(al_sym("__xa_mchk"), tsdx)));
    return al_list(
      al_cons(al_list(int64_t{0}, al_head(pt), v, tsdx, nullptr), rem),
      al_if(al_eq(al_head(tr), true), [&]() { return al_cons(chk, steps); }, [&]() { return al_cons(al_list(true, al_head(tr)), al_cons(chk, steps)); }),
      outs,
      al_tail(tr)
    );
  } else if (al_equal(hn, "or")) {
    throw std::runtime_error(al_str("Match error: internal: or pattern reached the probe compiler"));
  } else {
    const auto r = xa_mpat_pc_nominal(
      p,
      v,
      sdx,
      al_if(al_truthy(top), [&]() { return al_nth(int64_t{1}, ctx); }, [&]() { return nullptr; }),
      rem,
      steps,
      gid,
      ctx
    );
    return al_list(al_nth(int64_t{0}, r), al_nth(int64_t{1}, r), outs, al_nth(int64_t{2}, r));
  }
}

/// Explicit-stack probe compiler over work items; returns `(steps dflts outs gid)` (steps and dflts newest first).
[[nodiscard]] AlVal xa_mpat_pc_loop(auto stk, auto steps, auto dflts, auto outs, auto gid, auto ctx) {
  if (al_is_null(stk)) {
    return al_list(steps, dflts, outs, gid);
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto kind = al_head(it);
    if (al_equal(kind, int64_t{0})) {
      const auto r = xa_mpat_pc_pat(it, rem, steps, outs, gid, ctx);
      return xa_mpat_pc_loop(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        dflts,
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        ctx
      );
    } else if (al_equal(kind, int64_t{1})) {
      const auto r = xa_mpat_pc_field(it, rem, steps, dflts, gid, ctx);
      return xa_mpat_pc_loop(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        outs,
        al_nth(int64_t{3}, r),
        ctx
      );
    } else {
      const auto tst = al_list(
        al_sym("__xa_b_fx="),
        xa_mpat_many(al_list(al_sym("__xa_b_map-len"), al_nth(int64_t{1}, it))),
        xa_mpat_count_expr(al_nth(int64_t{2}, it), al_nth(int64_t{3}, it))
      );
      return xa_mpat_pc_loop(rem, al_cons(al_list(true, tst), steps), dflts, outs, gid, ctx);
    }
  }
}

/// Phase 2: binds every defaulted field in written order (emitting deferred `&open` probes first, then
/// `(if present value default)` with the default expanded and wrapped for the checker); returns `(binds outs gid)`.
[[nodiscard]] AlVal xa_mpat_pc_dflts(auto ds, auto binds, auto outs, auto gid, auto stbl) {
  if (al_is_null(ds)) {
    return al_list(al_reverse(binds), outs, gid);
  } else {
    const auto d = al_head(ds);
    const auto x = al_nth(int64_t{0}, d);
    const auto rk = al_nth(int64_t{1}, d);
    const auto pres0 = al_nth(int64_t{2}, d);
    const auto dm = al_nth(int64_t{8}, d);
    const auto dqk = al_nth(int64_t{9}, d);
    const auto dhkd = al_nth(int64_t{10}, d);
    const auto b1 = al_if(al_is_null(dm), [&]() { return binds; }, [&]() { return al_cons(al_list(rk, xa_mpat_many(al_list(al_sym("__xa_b_map-get"), dm, dqk))), binds); });
    const auto b2 = [&]() -> AlVal {
      if ((!al_is_null(dm)) && al_eq(dhkd, al_sym("has"))) {
        return al_cons(al_list(
          pres0,
          al_list(
            al_sym("if"),
            rk,
            true,
            xa_mpat_many(al_list(al_sym("__xa_b_map-has"), dm, dqk))
          )
        ), b1);
      } else {
        return b1;
      }
    }();
    const auto ptest = al_if(((!al_is_null(dm)) && al_eq(dhkd, al_sym("rk"))), [&]() { return rk; }, [&]() { return pres0; });
    const auto rw = xa_mac_rw_eval(al_nth(int64_t{3}, d), nullptr, stbl, gid);
    const auto wrapped = xa_mpat_mark(
      al_head(rw),
      al_list(
        al_sym("__xa_mdflt"),
        al_nth(int64_t{5}, d),
        al_sym(al_nth(int64_t{6}, d)),
        al_nth(int64_t{7}, d),
        al_nth(int64_t{11}, d)
      )
    );
    const auto gp = xa_mac_gensym(al_tail(rw));
    const auto tmp = al_head(gp);
    return xa_mpat_pc_dflts(
      al_tail(ds),
      al_cons(al_list(tmp, al_list(al_sym("if"), ptest, rk, wrapped)), b2),
      al_if(al_truthy(xa_mpat_wild_p(x)), [&]() { return outs; }, [&]() { return al_cons(al_list(x, tmp, al_nth(int64_t{4}, d)), outs); }),
      al_tail(gp),
      stbl
    );
  }
}

/// Compiles an `or`-free pattern against root `g`; returns `(steps p2binds outs gid)`.
[[nodiscard]] AlVal xa_mpat_probe(auto pat, auto g, auto ctx, auto gid) {
  const auto r = xa_mpat_pc_loop(
    al_list(al_list(int64_t{0}, pat, g, g, true)),
    nullptr,
    nullptr,
    nullptr,
    gid,
    ctx
  );
  const auto d = xa_mpat_pc_dflts(
    al_reverse(al_nth(int64_t{1}, r)),
    nullptr,
    al_nth(int64_t{2}, r),
    al_nth(int64_t{3}, r),
    al_nth(int64_t{3}, ctx)
  );
  return al_list(
    al_nth(int64_t{0}, r),
    al_nth(int64_t{0}, d),
    al_nth(int64_t{1}, d),
    al_nth(int64_t{2}, d)
  );
}

/// Folds newest-first steps around `acc`: temporaries become `let`s, tests `(and e acc)` when `fail` is `nil`
/// (avoiding `t`/`nil` materialization in truthiness probes) or `(if e acc fail)` otherwise.
[[nodiscard]] AlVal xa_mpat_fold(auto steps, auto acc, auto fail) {
  if (al_is_null(steps)) {
    return acc;
  } else if (al_eq(al_head(al_head(steps)), al_sym("b"))) {
    return xa_mpat_fold(
      al_tail(steps),
      al_list(
        al_sym("let"),
        al_list(al_list(al_nth(int64_t{1}, al_head(steps)), al_nth(int64_t{2}, al_head(steps)))),
        acc
      ),
      fail
    );
  } else {
    const auto e = al_nth(int64_t{1}, al_head(steps));
    return xa_mpat_fold(
      al_tail(steps),
      [&]() -> AlVal {
        if (al_eq(e, true)) {
          return acc;
        } else if (al_is_null(fail) && al_eq(acc, true)) {
          return e;
        } else if (al_is_null(fail)) {
          return al_list(al_sym("and"), e, acc);
        } else {
          return al_list(al_sym("if"), e, acc, fail);
        }
      }(),
      fail
    );
  }
}

/// `(tmp sdx)` an alternative recorded for binder `x`, matched case-insensitively.
[[nodiscard]] AlVal xa_mpat_out_of(auto x, auto outs) {
  if (al_is_null(outs)) {
    throw std::runtime_error(al_str(al_cat("Match error: or-pattern alternatives must bind identical variables, missing ", al_str(x))));
  } else if (al_equal(al_string_downcase(al_str(al_head(al_head(outs)))), al_string_downcase(al_str(x)))) {
    return al_tail(al_head(outs));
  } else {
    return xa_mpat_out_of(x, al_tail(outs));
  }
}

/// Temporaries (and descriptors) of every binder in `vnames` order: returns `(tmps . sdxs)`.
[[nodiscard]] AlVal xa_mpat_outs_for(auto vnames, auto outs, auto tmps, auto sdxs) {
  if (al_is_null(vnames)) {
    return al_cons(al_reverse(tmps), al_reverse(sdxs));
  } else {
    const auto o = xa_mpat_out_of(al_head(vnames), outs);
    return xa_mpat_outs_for(
      al_tail(vnames),
      outs,
      al_cons(al_head(o), tmps),
      al_cons(al_nth(int64_t{1}, o), sdxs)
    );
  }
}

/// Success and failure results of an alternative's probe for `nv` binders.
[[nodiscard]] AlVal xa_mpat_succ(auto nv, auto tmps) {
  if (al_equal(nv, int64_t{0})) {
    return true;
  } else if (nv <= int64_t{7}) {
    return al_cons(al_sym("values"), al_cons(al_list(al_sym("quote"), true), tmps));
  } else {
    return al_cons(al_sym("__xa_b_vec"), al_cons(al_list(al_sym("quote"), true), tmps));
  }
}

/// Failure result matching `xa-mpat-succ`.
[[nodiscard]] AlVal xa_mpat_fail(auto nv) {
  if ((nv > int64_t{0}) && (nv <= int64_t{7})) {
    return al_cons(al_sym("values"), xa_mac_mk_nils((nv + int64_t{1}), nullptr));
  } else {
    return nullptr;
  }
}

/// Compiles every alternative into its probe expression; returns `(codes sdx-lists gid)` in order.
[[nodiscard]] AlVal xa_mpat_alt_codes(auto alts, auto vnames, auto nv, auto ctx, auto gid, auto codes, auto sdxl) {
  if (al_is_null(alts)) {
    return al_list(al_reverse(codes), al_reverse(sdxl), gid);
  } else {
    const auto pr = xa_mpat_probe(al_head(alts), al_nth(int64_t{0}, ctx), ctx, gid);
    const auto ts = xa_mpat_outs_for(vnames, al_nth(int64_t{2}, pr), nullptr, nullptr);
    const auto succ = xa_mpat_succ(nv, al_head(ts));
    const auto body = al_if(al_is_null(al_nth(int64_t{1}, pr)), [&]() { return succ; }, [&]() { return al_list(al_sym("let*"), al_nth(int64_t{1}, pr), succ); });
    const auto code = xa_mpat_fold(al_nth(int64_t{0}, pr), body, xa_mpat_fail(nv));
    return xa_mpat_alt_codes(
      al_tail(alts),
      vnames,
      nv,
      ctx,
      al_nth(int64_t{3}, pr),
      al_cons(code, codes),
      al_cons(al_tail(ts), sdxl)
    );
  }
}

/// Fresh gensyms, `n` of them; returns `(syms . gid)`.
[[nodiscard]] AlVal xa_mpat_gensyms(auto n, auto gid, auto acc) {
  if (n <= int64_t{0}) {
    return al_cons(al_reverse(acc), gid);
  } else {
    const auto gp = xa_mac_gensym(gid);
    return xa_mpat_gensyms((n - int64_t{1}), al_tail(gp), al_cons(al_head(gp), acc));
  }
}

/// Chains alternative probes (reversed list) so the first that matches supplies the binder values.
[[nodiscard]] AlVal xa_mpat_chain_alts(auto rcodes, auto nv, auto acc, auto gid) {
  if (al_is_null(rcodes)) {
    return al_cons(acc, gid);
  } else {
    const auto c = al_head(rcodes);
    if (al_equal(nv, int64_t{0})) {
      return xa_mpat_chain_alts(al_tail(rcodes), nv, al_list(al_sym("if"), c, true, acc), gid);
    } else if (nv <= int64_t{7}) {
      const auto gs = xa_mpat_gensyms((nv + int64_t{1}), gid, nullptr);
      const auto ok = al_head(al_head(gs));
      const auto ss = al_tail(al_head(gs));
      return xa_mpat_chain_alts(
        al_tail(rcodes),
        nv,
        al_list(
          al_sym("mv-let"),
          al_head(gs),
          c,
          al_list(
            al_sym("if"),
            ok,
            al_cons(al_sym("values"), al_cons(al_list(al_sym("quote"), true), ss)),
            acc
          )
        ),
        al_tail(gs)
      );
    } else {
      const auto gp = xa_mac_gensym(gid);
      return xa_mpat_chain_alts(
        al_tail(rcodes),
        nv,
        al_list(
          al_sym("let"),
          al_list(al_list(al_head(gp), c)),
          al_list(al_sym("if"), al_head(gp), al_head(gp), acc)
        ),
        al_tail(gp)
      );
    }
  }
}

/// The i-th descriptor of every alternative, de-duplicated, as an `__xa_msrc` spec.
[[nodiscard]] AlVal xa_mpat_msrc(auto sdxl, auto i, auto acc) {
  if (al_is_null(sdxl)) {
    return al_cons(al_sym("__xa_msrc"), al_reverse(acc));
  } else {
    const auto d = al_nth(i, al_head(sdxl));
    return xa_mpat_msrc(
      al_tail(sdxl),
      i,
      al_if(al_truthy(xa_mpat_member_equal_p(d, acc)), [&]() { return acc; }, [&]() { return al_cons(d, acc); })
    );
  }
}

/// True when `x` is `equal` to an element of `xs`.
[[nodiscard]] AlVal xa_mpat_member_equal_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(x, al_head(xs))) {
    return true;
  } else {
    return xa_mpat_member_equal_p(x, al_tail(xs));
  }
}

/// Binder bindings at the arm site: each binder reads its slot through an `__xa_msrc` typing marker.
[[nodiscard]] AlVal xa_mpat_site_binds(auto vnames, auto slots, auto sdxl, auto i, auto acc) {
  if (al_is_null(vnames)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_site_binds(
      al_tail(vnames),
      al_tail(slots),
      sdxl,
      (i + int64_t{1}),
      al_cons(al_list(al_head(vnames), xa_mpat_mark(al_head(slots), xa_mpat_msrc(sdxl, i, nullptr))), acc)
    );
  }
}

/// Slot reads of a packed binder vector `pk` (slot 0 is the success flag).
[[nodiscard]] AlVal xa_mpat_pk_slots(auto n, auto pk, auto i, auto acc) {
  if (i > n) {
    return al_reverse(acc);
  } else {
    return xa_mpat_pk_slots(
      n,
      pk,
      (i + int64_t{1}),
      al_cons(al_list(al_sym("__xa_b_vec-ref"), pk, i), acc)
    );
  }
}

/// Symbols occurring in an expression (explicit stack), added to an AVL set.
[[nodiscard]] AlVal xa_mpat_syms_in(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    return xa_mpat_syms_in(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      acc
    );
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    return xa_mpat_syms_in(al_tail(stk), xa_avl_put(al_str(al_head(stk)), true, acc));
  } else {
    return xa_mpat_syms_in(al_tail(stk), acc);
  }
}

/// Keeps the temporaries (newest-first steps) that binders need, transitively; returns binds in order.
[[nodiscard]] AlVal xa_mpat_needed_binds(auto steps, auto need, auto acc) {
  if (al_is_null(steps)) {
    return acc;
  } else if (al_eq(al_head(al_head(steps)), al_sym("b")) &&
    al_truthy(xa_sb_has_p(al_str(al_nth(int64_t{1}, al_head(steps))), need))) {
    return xa_mpat_needed_binds(
      al_tail(steps),
      xa_mpat_syms_in(al_list(al_nth(int64_t{2}, al_head(steps))), need),
      al_cons(al_list(al_nth(int64_t{1}, al_head(steps)), al_nth(int64_t{2}, al_head(steps))), acc)
    );
  } else {
    return xa_mpat_needed_binds(al_tail(steps), need, acc);
  }
}

/// Wraps `e` in `let*` over `bnds` when there are any.
[[nodiscard]] AlVal xa_mpat_let_star_(auto bnds, auto e) {
  if (al_is_null(bnds)) {
    return e;
  } else {
    return al_list(al_sym("let*"), bnds, e);
  }
}

/// Record-free single-alternative arm: a pure test, then the binders re-read their positions (pure projections)
/// inside the accepted branch, exactly like an ordinary pattern arm.
[[nodiscard]] AlVal xa_mpat_simple_arm(auto alt, auto vnames, auto hasg, auto guard, auto body, auto next, auto ctx, auto gid) {
  const auto pr = xa_mpat_probe(alt, al_nth(int64_t{0}, ctx), ctx, gid);
  const auto ts = xa_mpat_outs_for(vnames, al_nth(int64_t{2}, pr), nullptr, nullptr);
  const auto tst = xa_mpat_fold(al_nth(int64_t{0}, pr), true, nullptr);
  const auto need = xa_mpat_syms_in(al_head(ts), nullptr);
  const auto pb = xa_mpat_needed_binds(al_nth(int64_t{0}, pr), need, nullptr);
  const auto sb = xa_mpat_site_binds(vnames, al_head(ts), al_list(al_tail(ts)), int64_t{0}, nullptr);
  const auto bnds = xa_append_fast(pb, sb);
  const auto gb = xa_mpat_let_star_(bnds, guard);
  const auto tb = xa_mpat_let_star_(bnds, body);
  return al_cons([&]() -> AlVal {
    if (al_eq(tst, true) && al_is_null(hasg)) {
      return tb;
    } else if (al_eq(tst, true)) {
      return al_list(al_sym("if"), gb, tb, next);
    } else if (al_is_null(hasg)) {
      return al_list(al_sym("if"), tst, tb, next);
    } else {
      return al_list(al_sym("if"), al_list(al_sym("if"), tst, gb, nullptr), tb, next);
    }
  }(), al_nth(int64_t{3}, pr));
}

/// True when `e` is a tiny fallback expression safe to repeat across up to 4 test arms without code bloat.
[[nodiscard]] AlVal xa_mpat_trivial_fail_p(auto e) {
  return ((!al_is_pair(e)) || al_equal(e, al_list(al_sym("__xa_b_error"), "Match failure")));
}

/// Number of non-trivial `'t` test steps in `steps`.
[[nodiscard]] AlVal xa_mpat_count_tests(auto steps, auto acc) {
  if (al_is_null(steps)) {
    return acc;
  } else if (al_eq(al_head(al_head(steps)), true) &&
    (!(al_eq(al_nth(int64_t{1}, al_head(steps)), true)))) {
    return xa_mpat_count_tests(al_tail(steps), (acc + int64_t{1}));
  } else {
    return xa_mpat_count_tests(al_tail(steps), acc);
  }
}

/// True when AST `e` has at most `lim` cons/atom nodes (explicit-stack bounded counter for avoiding fallback bloat).
[[nodiscard]] AlVal xa_mpat_small_expr_loop(auto stk, auto n, auto lim) {
  if (n > lim) {
    return nullptr;
  } else if (al_is_null(stk)) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_mpat_small_expr_loop(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      (n + int64_t{1}),
      lim
    );
  } else {
    return xa_mpat_small_expr_loop(al_tail(stk), (n + int64_t{1}), lim);
  }
}

/// True when `e` fits within `lim` AST nodes.
[[nodiscard]] AlVal xa_mpat_small_expr_p(auto e, auto lim) {
  return xa_mpat_small_expr_loop(al_list(e), int64_t{0}, lim);
}

/// Single-alternative record arm with no guard and a trivial fallback: folds probe tests directly around Phase-2
/// defaults and binder bindings without `mv-let` / `values` scaffolding.
[[nodiscard]] AlVal xa_mpat_direct_rec_arm(auto alt, auto vnames, auto body, auto next, auto ctx, auto gid) {
  const auto pr = xa_mpat_probe(alt, al_nth(int64_t{0}, ctx), ctx, gid);
  const auto ts = xa_mpat_outs_for(vnames, al_nth(int64_t{2}, pr), nullptr, nullptr);
  if (xa_mpat_count_tests(al_nth(int64_t{0}, pr), int64_t{0}) <= int64_t{4}) {
    const auto sb = xa_mpat_site_binds(vnames, al_head(ts), al_list(al_tail(ts)), int64_t{0}, nullptr);
    const auto arm_body = xa_mpat_let_star_(xa_append_fast(al_nth(int64_t{1}, pr), sb), body);
    return al_cons(xa_mpat_fold(al_nth(int64_t{0}, pr), arm_body, next), al_nth(int64_t{3}, pr));
  } else {
    const auto nv = xa_list_len(vnames);
    const auto succ = xa_mpat_succ(nv, al_head(ts));
    const auto pbody = al_if(al_is_null(al_nth(int64_t{1}, pr)), [&]() { return succ; }, [&]() { return al_list(al_sym("let*"), al_nth(int64_t{1}, pr), succ); });
    const auto code = xa_mpat_fold(al_nth(int64_t{0}, pr), pbody, xa_mpat_fail(nv));
    const auto sdxl = al_list(al_tail(ts));
    return xa_mpat_mv_wrap(
      code,
      sdxl,
      vnames,
      nv,
      nullptr,
      nullptr,
      body,
      next,
      al_nth(int64_t{3}, pr)
    );
  }
}

/// Wraps a compiled multi-value or packed-vector probe `code` into the arm dispatch expression.
[[nodiscard]] AlVal xa_mpat_mv_wrap(auto code, auto sdxl, auto vnames, auto nv, auto hasg, auto guard, auto body, auto next, auto gid) {
  if (al_equal(nv, int64_t{0})) {
    return al_cons(al_list(
      al_sym("if"),
      al_if(al_truthy(hasg), [&]() { return al_list(al_sym("if"), code, guard, nullptr); }, [&]() { return code; }),
      body,
      next
    ), gid);
  } else if (nv <= int64_t{7}) {
    const auto gs = xa_mpat_gensyms((nv + int64_t{1}), gid, nullptr);
    const auto ok = al_head(al_head(gs));
    const auto binds = xa_mpat_site_binds(vnames, al_tail(al_head(gs)), sdxl, int64_t{0}, nullptr);
    return al_cons(al_list(
      al_sym("mv-let"),
      al_head(gs),
      code,
      xa_mac_or_selected_arm(ok, binds, hasg, guard, body, next)
    ), al_tail(gs));
  } else {
    const auto gp = xa_mac_gensym(gid);
    const auto pk = al_head(gp);
    const auto binds = xa_mpat_site_binds(
      vnames,
      xa_mpat_pk_slots(nv, pk, int64_t{1}, nullptr),
      sdxl,
      int64_t{0},
      nullptr
    );
    return al_cons(al_list(
      al_sym("let"),
      al_list(al_list(pk, code)),
      xa_mac_or_selected_arm(pk, binds, hasg, guard, body, next)
    ), al_tail(gp));
  }
}

/// Compiles one arm whose pattern holds record or type patterns. `ctx` is `(g priors allow-adt stbl rinfo fcache sm)`.
[[nodiscard]] AlVal xa_mpat_rich_arm(auto pat, auto hasg, auto guard, auto body, auto next, auto ctx, auto gid) {
  const auto allow_adt = al_nth(int64_t{2}, ctx);
  const auto stbl = al_nth(int64_t{3}, ctx);
  [[maybe_unused]] const auto _v = xa_mpat_validate_loop(al_list(al_cons(pat, nullptr)), stbl);
  const auto vnames = xa_mpat_binders(pat, allow_adt, stbl);
  const auto nv = xa_list_len(vnames);
  const auto alts = xa_mpat_alts_eval(pat, nullptr);
  if (al_is_null(alts)) {
    return al_cons(next, gid);
  } else if (al_is_null(al_tail(alts)) && al_is_null(xa_mpat_has_rec_p(pat))) {
    return xa_mpat_simple_arm(al_head(alts), vnames, hasg, guard, body, next, ctx, gid);
  } else if (al_is_null(al_tail(alts)) &&
    al_is_null(hasg) &&
    (nv > int64_t{0}) &&
    al_truthy(xa_mpat_trivial_fail_p(next))) {
    return xa_mpat_direct_rec_arm(al_head(alts), vnames, body, next, ctx, gid);
  } else {
    return xa_mpat_mv_arm(alts, vnames, nv, hasg, guard, body, next, ctx, gid);
  }
}

/// Arm with records or several alternatives: one probe expression yields the success flag and binder values
/// (`mv-let` up to 7 binders, a packed vector beyond), so nothing is re-probed and no default runs twice.
[[nodiscard]] AlVal xa_mpat_mv_arm(auto alts, auto vnames, auto nv, auto hasg, auto guard, auto body, auto next, auto ctx, auto gid) {
  const auto ac = xa_mpat_alt_codes(alts, vnames, nv, ctx, gid, nullptr, nullptr);
  const auto rc = al_reverse(al_nth(int64_t{0}, ac));
  const auto ch = xa_mpat_chain_alts(al_tail(rc), nv, al_head(rc), al_nth(int64_t{2}, ac));
  return xa_mpat_mv_wrap(
    al_head(ch),
    al_nth(int64_t{1}, ac),
    vnames,
    nv,
    hasg,
    guard,
    body,
    next,
    al_tail(ch)
  );
}

/// True for an irrefutable sub-pattern: a binder or `_`.
[[nodiscard]] AlVal xa_mpat_irref_p(auto p, auto allow_adt, auto stbl) {
  return al_or(
    xa_mpat_wild_p(p),
    [&]() -> AlVal {
      return xa_mac_pat_var_sym_p(p, allow_adt, stbl);
    }
  );
}

/// True when every pattern of `ps` is irrefutable.
[[nodiscard]] AlVal xa_mpat_all_irref_p(auto ps, auto allow_adt, auto stbl) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xa_mpat_irref_p(al_head(ps), allow_adt, stbl))) {
    return xa_mpat_all_irref_p(al_tail(ps), allow_adt, stbl);
  } else {
    return nullptr;
  }
}

/// Summary of a literal or quoted atom pattern.
[[nodiscard]] AlVal xa_mpat_sum_atom(auto p) {
  if (al_is_null(p)) {
    return al_list("nil");
  } else if (al_eq(p, true)) {
    return al_list("t");
  } else if (al_is_str(p)) {
    return al_list("lit", "str");
  } else if (al_is_f64(p)) {
    return al_list("lit", "f64");
  } else if (al_is_int(p)) {
    return al_list("lit", (al_truthy(xa_fixnum_fits(p)) ? "fix" : "big"));
  } else if (al_is_sym(p) && al_truthy(xa_str_in(al_string_downcase(al_str(p)), "nil"))) {
    return al_list("nil");
  } else if (al_is_sym(p) && al_truthy(xa_str_in(al_string_downcase(al_str(p)), "t"))) {
    return al_list("t");
  } else if (al_equal(xa_mpat_hn(p), "quote")) {
    const auto qv = al_nth(int64_t{1}, p);
    if (al_is_null(qv)) {
      return al_list("nil");
    } else if (al_eq(qv, true)) {
      return al_list("t");
    } else if (al_is_sym(qv)) {
      return al_list("sym", al_str(qv));
    } else if (al_is_str(qv)) {
      return al_list("lit", "str");
    } else if (al_is_f64(qv)) {
      return al_list("lit", "f64");
    } else if (al_is_int(qv)) {
      return al_list("lit", (al_truthy(xa_fixnum_fits(qv)) ? "fix" : "big"));
    } else {
      return al_list("lit", "other");
    }
  } else {
    return al_list("lit", "other");
  }
}

/// Summary of a struct or variant pattern (`args` nil for a nullary variant symbol).
[[nodiscard]] AlVal xa_mpat_sum_nominal(auto hn, auto args, auto allow_adt, auto stbl) {
  const auto shit = xa_avl_get(hn, stbl);
  const auto vrec = xa_sb_get_val(al_cat("__data_var:", hn), stbl);
  if (!al_is_null(shit)) {
    return al_list("struct", hn, xa_mpat_all_irref_p(args, allow_adt, stbl));
  } else if (al_is_pair(vrec)) {
    return al_list("var", al_nth(int64_t{0}, vrec), hn, xa_mpat_all_irref_p(args, allow_adt, stbl));
  } else {
    return al_list("other");
  }
}

/// Explicit-stack summary builder (records and `or` recurse through frames).
[[nodiscard]] AlVal xa_mpat_sum_eval(auto p, auto allow_adt, auto stbl, auto kstk) {
  const auto hn = xa_mpat_hn(p);
  if (al_truthy(xa_mpat_irref_p(p, allow_adt, stbl))) {
    return xa_mpat_sum_cont(al_list("w"), allow_adt, stbl, kstk);
  } else if (al_is_sym(p) &&
    (!al_is_null(p)) &&
    (!(al_eq(p, true))) &&
    al_is_pair(xa_sb_get_val(al_cat("__data_var:", al_string_downcase(al_str(p))), stbl)) &&
    al_is_null(xa_str_in(al_string_downcase(al_str(p)), "t", "nil"))) {
    return xa_mpat_sum_cont(
      xa_mpat_sum_nominal(al_string_downcase(al_str(p)), nullptr, allow_adt, stbl),
      allow_adt,
      stbl,
      kstk
    );
  } else if (al_equal(hn, "") || al_equal(hn, "quote")) {
    return xa_mpat_sum_cont(xa_mpat_sum_atom(p), allow_adt, stbl, kstk);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    return xa_mpat_sum_cont(al_list("lit", "vec"), allow_adt, stbl, kstk);
  } else if (al_is_null(xa_proper_list_p(p))) {
    return xa_mpat_sum_cont(al_list("other"), allow_adt, stbl, kstk);
  } else if (al_equal(hn, "list")) {
    return xa_mpat_sum_cont(
      al_if(al_is_null(al_tail(p)), [&]() { return al_list("nil"); }, [&]() { return al_list("pair", nullptr); }),
      allow_adt,
      stbl,
      kstk
    );
  } else if (al_equal(hn, "cons")) {
    return xa_mpat_sum_cont(
      al_list("pair", xa_mpat_all_irref_p(al_tail(p), allow_adt, stbl)),
      allow_adt,
      stbl,
      kstk
    );
  } else if (al_equal(hn, "vec")) {
    return xa_mpat_sum_cont(al_list("vec"), allow_adt, stbl, kstk);
  } else if (al_equal(hn, ":")) {
    const auto pt = xa_mpat_parse_ty(p);
    return xa_mpat_sum_cont(
      al_list("ty", al_tail(pt), xa_mpat_irref_p(al_head(pt), allow_adt, stbl)),
      allow_adt,
      stbl,
      kstk
    );
  } else if (al_equal(hn, "record")) {
    const auto pr = xa_mpat_parse_rec(p);
    if (al_is_null(al_head(pr))) {
      return xa_mpat_sum_cont(
        al_list("rec", (!(al_truthy(al_nth(int64_t{1}, pr)))), nullptr),
        allow_adt,
        stbl,
        kstk
      );
    } else {
      return xa_mpat_sum_eval(
        al_nth(int64_t{2}, al_head(al_head(pr))),
        allow_adt,
        stbl,
        al_cons(al_list("rec", (!(al_truthy(al_nth(int64_t{1}, pr)))), nullptr, al_head(pr)), kstk)
      );
    }
  } else if (al_equal(hn, "or")) {
    if (al_is_null(al_tail(p))) {
      return xa_mpat_sum_cont(al_list("or", nullptr), allow_adt, stbl, kstk);
    } else {
      return xa_mpat_sum_eval(
        al_nth(int64_t{1}, p),
        allow_adt,
        stbl,
        al_cons(al_list("or", nullptr, al_tail(al_tail(p))), kstk)
      );
    }
  } else {
    return xa_mpat_sum_cont(
      xa_mpat_sum_nominal(hn, al_tail(p), allow_adt, stbl),
      allow_adt,
      stbl,
      kstk
    );
  }
}

/// Continuation of `xa-mpat-sum-eval`.
[[nodiscard]] AlVal xa_mpat_sum_cont(auto val, auto allow_adt, auto stbl, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    if (al_equal(al_head(fr), "or")) {
      const auto done = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mpat_sum_cont(al_list("or", al_reverse(done)), allow_adt, stbl, rem);
      } else {
        return xa_mpat_sum_eval(
          al_head(todo),
          allow_adt,
          stbl,
          al_cons(al_list("or", done, al_tail(todo)), rem)
        );
      }
    } else {
      const auto f = al_head(al_nth(int64_t{3}, fr));
      const auto done = al_cons(al_list(al_head(f), al_nth(int64_t{1}, f), val), al_nth(int64_t{2}, fr));
      const auto todo = al_tail(al_nth(int64_t{3}, fr));
      if (al_is_null(todo)) {
        return xa_mpat_sum_cont(
          al_list("rec", al_nth(int64_t{1}, fr), al_reverse(done)),
          allow_adt,
          stbl,
          rem
        );
      } else {
        return xa_mpat_sum_eval(
          al_nth(int64_t{2}, al_head(todo)),
          allow_adt,
          stbl,
          al_cons(al_list("rec", al_nth(int64_t{1}, fr), done, todo), rem)
        );
      }
    }
  }
}

/// Summary of a top-level arm pattern.
[[nodiscard]] AlVal xa_mpat_summary(auto p, auto allow_adt, auto stbl) {
  return xa_mpat_sum_eval(p, allow_adt, stbl, nullptr);
}

/// Data type of a top-level variant summary (a variant, or an `or` of variants of one data type), else nil.
[[nodiscard]] AlVal xa_mpat_sum_data(auto s) {
  return xa_mpat_sum_data_loop(al_list(s), nullptr);
}

/// Worklist of `xa-mpat-sum-data`: every leaf must be a variant summary of the same data type.
[[nodiscard]] AlVal xa_mpat_sum_data_loop(auto stk, auto d) {
  if (al_is_null(stk)) {
    return d;
  } else if (al_equal(al_head(al_head(stk)), "var")) {
    if (al_is_null(d) || al_equal(d, al_nth(int64_t{1}, al_head(stk)))) {
      return xa_mpat_sum_data_loop(al_tail(stk), al_nth(int64_t{1}, al_head(stk)));
    } else {
      return nullptr;
    }
  } else if (al_equal(al_head(al_head(stk)), "or") && al_is_pair(al_nth(int64_t{1}, al_head(stk)))) {
    return xa_mpat_sum_data_loop(xa_append_fast(al_nth(int64_t{1}, al_head(stk)), al_tail(stk)), d);
  } else {
    return nullptr;
  }
}

/// Distinct data types of top-level variant summaries.
[[nodiscard]] AlVal xa_mpat_sum_datas(auto sums, auto acc) {
  if (al_is_null(sums)) {
    return al_reverse(acc);
  } else {
    const auto d = xa_mpat_sum_data(al_head(sums));
    return xa_mpat_sum_datas(
      al_tail(sums),
      al_if((al_is_null(d) || al_truthy(xa_mpat_member_equal_p(d, acc))), [&]() { return acc; }, [&]() { return al_cons(d, acc); })
    );
  }
}

/// Matrix-view clauses whose top-level summary is a variant arm of data type `d`.
[[nodiscard]] AlVal xa_mpat_data_scls(auto mscls, auto sums, auto d, auto acc) {
  if (al_is_null(mscls)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_data_scls(
      al_tail(mscls),
      al_tail(sums),
      d,
      al_if(al_equal(xa_mpat_sum_data(al_head(sums)), d), [&]() { return al_cons(al_head(mscls), acc); }, [&]() { return acc; })
    );
  }
}

/// Variants of `vmeta` that the unguarded variant arms `dscls` do not cover (Maranget matrix per variant).
[[nodiscard]] AlVal xa_mpat_missing_vars(auto vmeta, auto drec, auto dscls, auto stbl, auto acc) {
  if (al_is_null(vmeta)) {
    return al_reverse(acc);
  } else {
    const auto vent = al_head(vmeta);
    const auto vn = al_head(vent);
    const auto rows = xa_mac_adt_ung_vrows(dscls, vn, nullptr);
    const auto raw = al_tail(al_assoc(vn, al_nth(int64_t{5}, drec)));
    const auto types = xa_mac_mat_field_domains(
      al_nth(int64_t{3}, vent),
      raw,
      al_nth(int64_t{4}, drec),
      nullptr,
      nullptr
    );
    const auto ok = al_and(
      (!al_is_null(rows)),
      [&]() -> AlVal {
        return xa_mac_mat_exhaust_loop(al_list(al_cons(rows, types)), stbl);
      }
    );
    return xa_mpat_missing_vars(
      al_tail(vmeta),
      drec,
      dscls,
      stbl,
      al_if(al_truthy(ok), [&]() { return acc; }, [&]() { return al_cons(vn, acc); })
    );
  }
}

/// Variant names of a data type record.
[[nodiscard]] AlVal xa_mpat_vnames(auto vmeta, auto acc) {
  if (al_is_null(vmeta)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_vnames(al_tail(vmeta), al_cons(al_head(al_head(vmeta)), acc));
  }
}

/// Per data type of the arms: `(data (variants ...) (uncovered-by-variant-arms ...))`.
[[nodiscard]] AlVal xa_mpat_adt_info(auto datas, auto mscls, auto sums, auto stbl, auto acc) {
  if (al_is_null(datas)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(datas);
    const auto drec = xa_sb_get_val(al_cat("__data_type:", d), stbl);
    const auto vmeta = al_if(al_is_pair(drec), [&]() { return al_nth(int64_t{2}, drec); }, [&]() { return nullptr; });
    const auto dscls = xa_mpat_data_scls(mscls, sums, d, nullptr);
    return xa_mpat_adt_info(
      al_tail(datas),
      mscls,
      sums,
      stbl,
      al_cons(al_list(
        d,
        xa_mpat_vnames(vmeta, nullptr),
        xa_mpat_missing_vars(vmeta, drec, dscls, stbl, nullptr)
      ), acc)
    );
  }
}

/// True for the synthetic wildcard `__xa_msyn` that `if-match` / `when-match` place in their fallback arm.
[[nodiscard]] AlVal xa_mpat_syn_p(auto p) {
  return (al_is_sym(p) && (!al_is_null(p)) && al_equal(al_str(p), "__xa_msyn"));
}

/// Data type of a top-level variant pattern (a variant, a nullary variant symbol or an `or` of them), else nil.
[[nodiscard]] AlVal xa_mpat_top_data(auto p, auto stbl) {
  const auto hn = [&]() -> AlVal {
    if (al_is_sym(p) && (!al_is_null(p)) && (!(al_eq(p, true)))) {
      return al_string_downcase(al_str(p));
    } else if (al_truthy(xa_mpat_rec_p(p))) {
      return "";
    } else {
      return xa_mpat_hn(p);
    }
  }();
  if (al_equal(hn, "or")) {
    if (al_is_pair(al_tail(p))) {
      return xa_mpat_top_data(al_nth(int64_t{1}, p), stbl);
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "")) {
    return nullptr;
  } else {
    const auto vrec = xa_sb_get_val(al_cat("__data_var:", hn), stbl);
    if (al_is_pair(vrec)) {
      return al_nth(int64_t{0}, vrec);
    } else {
      return nullptr;
    }
  }
}

/// Top-level alternatives of a clause pattern: the leaves of nested top-level `or` patterns, else the pattern.
[[nodiscard]] AlVal xa_mpat_top_alts(auto stk, auto acc, auto n) {
  if (al_is_null(stk) || (n > int64_t{4096})) {
    return al_reverse(acc);
  } else if (al_equal(xa_mpat_hn(al_head(stk)), "or") &&
    al_truthy(xa_proper_list_p(al_tail(al_head(stk))))) {
    return xa_mpat_top_alts(
      xa_append_fast(al_tail(al_head(stk)), al_tail(stk)),
      acc,
      (n + int64_t{1})
    );
  } else {
    return xa_mpat_top_alts(al_tail(stk), al_cons(al_head(stk), acc), (n + int64_t{1}));
  }
}

/// Scans split clauses for the typed-match triggers; returns `(rich-any rich-top nil-arm datas)`.
[[nodiscard]] AlVal xa_mpat_scan_scls(auto scls, auto stbl, auto rich, auto top, auto nilp, auto datas) {
  if (al_is_null(scls)) {
    return al_list(rich, top, nilp, datas);
  } else {
    const auto p = al_head(al_head(scls));
    return xa_mpat_scan_alts(
      al_tail(scls),
      stbl,
      al_or(rich, [&]() -> AlVal { return xa_mpat_rich_p(p); }),
      top,
      nilp,
      datas,
      xa_mpat_top_alts(al_list(p), nullptr, int64_t{0})
    );
  }
}

/// Folds the top-level alternatives of one clause into the scan state, then continues with the next clause.
[[nodiscard]] AlVal xa_mpat_scan_alts(auto scls, auto stbl, auto rich, auto top, auto nilp, auto datas, auto alts) {
  if (al_is_null(alts)) {
    return xa_mpat_scan_scls(scls, stbl, rich, top, nilp, datas);
  } else {
    const auto p = al_head(alts);
    const auto d = xa_mpat_top_data(p, stbl);
    return xa_mpat_scan_alts(
      scls,
      stbl,
      rich,
      al_or(
        top,
        [&]() -> AlVal {
          return al_or(xa_mpat_rec_p(p), [&]() -> AlVal { return xa_mpat_ty_p(p); });
        }
      ),
      al_or(
        nilp,
        [&]() -> AlVal {
          return (al_is_null(p) || (al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), "nil")));
        }
      ),
      al_if((al_is_null(d) || al_truthy(xa_mpat_member_equal_p(d, datas))), [&]() { return datas; }, [&]() { return al_cons(d, datas); }),
      al_tail(alts)
    );
  }
}

/// Classifies a match: "typed" (a top-level record or type arm, a `nil` arm beside variants, variants of two
/// data types, or variants plus a nested record or type pattern), "rich" (only nested ones), or nil (unchanged).
[[nodiscard]] AlVal xa_mpat_match_kind(auto scls, auto stbl) {
  const auto sc = xa_mpat_scan_scls(scls, stbl, nullptr, nullptr, nullptr, nullptr);
  const auto rich = al_nth(int64_t{0}, sc);
  const auto datas = al_nth(int64_t{3}, sc);
  if (al_truthy(al_nth(int64_t{1}, sc))) {
    return "typed";
  } else if (al_truthy(al_nth(int64_t{2}, sc)) && (!al_is_null(datas))) {
    return "typed";
  } else if (al_is_pair(datas) && al_is_pair(al_tail(datas))) {
    return "typed";
  } else if (al_truthy(rich) && (!al_is_null(datas))) {
    return "typed";
  } else if (al_truthy(rich)) {
    return "rich";
  } else {
    return nullptr;
  }
}

/// Replaces a final synthetic `__xa_msyn` clause head with `_` in raw clauses (for the unchanged expansion).
[[nodiscard]] AlVal xa_mpat_desyn_clauses(auto clauses, auto acc) {
  if (al_is_null(clauses)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(clauses)) &&
    al_is_pair(al_head(clauses)) &&
    al_truthy(xa_mpat_syn_p(al_head(al_head(clauses))))) {
    return al_reverse(al_cons(al_cons(al_sym("_"), al_tail(al_head(clauses))), acc));
  } else {
    return xa_mpat_desyn_clauses(al_tail(clauses), al_cons(al_head(clauses), acc));
  }
}

/// Untyped chain over reversed split clauses: rich arms through the probe compiler, others as before.
[[nodiscard]] AlVal xa_mpat_rich_loop(auto rscls, auto g, auto allow_adt, auto stbl, auto rinfo, auto fcache, auto sm, auto gid, auto acc) {
  if (al_is_null(rscls)) {
    return al_cons(acc, gid);
  } else {
    const auto scl = al_head(rscls);
    const auto pat = al_nth(int64_t{0}, scl);
    const auto body = xa_mac_mk_progn(al_nth(int64_t{3}, scl));
    const auto mr = [&]() -> AlVal {
      if (al_truthy(xa_mpat_rich_p(pat))) {
        return xa_mpat_rich_arm(
          pat,
          al_nth(int64_t{1}, scl),
          al_nth(int64_t{2}, scl),
          body,
          acc,
          al_list(g, nullptr, allow_adt, stbl, rinfo, fcache, sm),
          gid
        );
      } else {
        return xa_mac_match_clause_one(
          pat,
          al_nth(int64_t{1}, scl),
          al_nth(int64_t{2}, scl),
          body,
          g,
          allow_adt,
          stbl,
          gid,
          acc
        );
      }
    }();
    [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(al_head(mr), stbl);
    return xa_mpat_rich_loop(
      al_tail(rscls),
      g,
      allow_adt,
      stbl,
      rinfo,
      fcache,
      sm,
      al_tail(mr),
      al_head(mr)
    );
  }
}

/// Summaries of the unguarded arms before each arm (priors), per arm in order (order-independent shared-tail list).
[[nodiscard]] AlVal xa_mpat_priors(auto scls, auto sums, auto acc, auto out) {
  if (al_is_null(scls)) {
    return al_reverse(out);
  } else {
    return xa_mpat_priors(
      al_tail(scls),
      al_tail(sums),
      al_if(al_truthy(al_nth(int64_t{1}, al_head(scls))), [&]() { return acc; }, [&]() { return al_cons(al_head(sums), acc); }),
      al_cons(acc, out)
    );
  }
}

/// One arm of a typed match. Variant arms read their fields from a gensym narrowed to their data type; a final
/// binder arm binds the residual; record and type arms go through the probe compiler.
[[nodiscard]] AlVal xa_mpat_typed_arm(auto scl, auto sum, auto pri, auto g, auto allow_adt, auto stbl, auto rinfo, auto fcache, auto sm, auto gid, auto next) {
  const auto pat = al_nth(int64_t{0}, scl);
  const auto hasg = al_nth(int64_t{1}, scl);
  const auto guard = al_nth(int64_t{2}, scl);
  const auto body = xa_mac_mk_progn(al_nth(int64_t{3}, scl));
  const auto d = xa_mpat_sum_data(sum);
  if (al_truthy(xa_mpat_rich_p(pat))) {
    return xa_mpat_rich_arm(
      pat,
      hasg,
      guard,
      body,
      next,
      al_list(g, pri, allow_adt, stbl, rinfo, fcache, sm),
      gid
    );
  } else if (!al_is_null(d)) {
    const auto gp = xa_mac_gensym(gid);
    const auto vn = al_head(gp);
    const auto mr = xa_mac_match_clause_one(pat, hasg, guard, body, vn, true, stbl, al_tail(gp), next);
    return al_cons(al_list(
      al_sym("let"),
      al_list(
        al_list(
          vn,
          xa_mpat_mark(g, al_list(al_sym("__xa_mty"), al_sym(d), nullptr, al_sym("variant")))
        )
      ),
      al_head(mr)
    ), al_tail(mr));
  } else if (al_truthy(xa_mac_pat_var_sym_p(pat, allow_adt, stbl))) {
    const auto b = al_list(al_list(pat, xa_mpat_mark(g, al_list(al_sym("__xa_mty"), al_sym("any"), pri))));
    return al_cons([&]() -> AlVal {
      if (al_truthy(hasg)) {
        return al_list(
          al_sym("if"),
          al_list(al_sym("let"), b, guard),
          al_list(al_sym("let"), b, body),
          next
        );
      } else {
        return al_list(al_sym("let"), b, body);
      }
    }(), gid);
  } else {
    return xa_mac_match_clause_one(pat, hasg, guard, body, g, allow_adt, stbl, gid, next);
  }
}

/// Typed chain over reversed clauses with their summaries and priors (all reversed).
[[nodiscard]] AlVal xa_mpat_typed_loop(auto rscls, auto rsums, auto rpris, auto g, auto allow_adt, auto stbl, auto rinfo, auto fcache, auto sm, auto gid, auto acc) {
  if (al_is_null(rscls)) {
    return al_cons(acc, gid);
  } else {
    const auto mr = xa_mpat_typed_arm(
      al_head(rscls),
      al_head(rsums),
      al_head(rpris),
      g,
      allow_adt,
      stbl,
      rinfo,
      fcache,
      sm,
      gid,
      acc
    );
    [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(al_head(mr), stbl);
    return xa_mpat_typed_loop(
      al_tail(rscls),
      al_tail(rsums),
      al_tail(rpris),
      g,
      allow_adt,
      stbl,
      rinfo,
      fcache,
      sm,
      al_tail(mr),
      al_head(mr)
    );
  }
}

/// Records the field keys of one record pattern into `(fset cnts order)` for multi-arm hoisting.
[[nodiscard]] AlVal xa_mpat_count_rec_fields(auto fs, auto first_p, auto fset, auto cnts, auto order) {
  if (al_is_null(fs)) {
    return al_list(fset, cnts, order);
  } else {
    const auto k = al_head(al_head(fs));
    const auto prev = xa_sb_get_val(k, cnts);
    const auto nc = al_if(al_is_null(prev), [&]() { return int64_t{1}; }, [&]() { return (prev + int64_t{1}); });
    const auto norder = al_if(al_is_null(prev), [&]() { return al_cons(k, order); }, [&]() { return order; });
    const auto nfset = al_if(al_truthy(first_p), [&]() { return xa_avl_put(k, true, fset); }, [&]() { return fset; });
    return xa_mpat_count_rec_fields(al_tail(fs), first_p, nfset, xa_avl_put(k, nc, cnts), norder);
  }
}

/// Counts top-level field-key occurrences across a consecutive run of `(record ...)` clauses (forward order).
[[nodiscard]] AlVal xa_mpat_run_key_stats(auto scls, auto first_p, auto fset, auto cnts, auto order) {
  if (al_is_null(scls)) {
    return al_list(fset, cnts, al_reverse(order));
  } else {
    const auto fs = al_head(xa_mpat_parse_rec(al_nth(int64_t{0}, al_head(scls))));
    const auto st = xa_mpat_count_rec_fields(fs, first_p, fset, cnts, order);
    return xa_mpat_run_key_stats(
      al_tail(scls),
      nullptr,
      al_nth(int64_t{0}, st),
      al_nth(int64_t{1}, st),
      al_nth(int64_t{2}, st)
    );
  }
}

/// Picks up to `lim` repeated keys to hoist: any key probed in >= 2 arms and in the first arm (or >= 3 arms).
[[nodiscard]] AlVal xa_mpat_select_hoist(auto order, auto fset, auto cnts, auto lim, auto acc) {
  if (al_is_null(order) || (lim <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(order);
    const auto c = xa_sb_get_val(k, cnts);
    if ((c >= int64_t{2}) && (al_truthy(xa_sb_has_p(k, fset)) || (c >= int64_t{3}))) {
      return xa_mpat_select_hoist(al_tail(order), fset, cnts, (lim - int64_t{1}), al_cons(k, acc));
    } else {
      return xa_mpat_select_hoist(al_tail(order), fset, cnts, lim, acc);
    }
  }
}

/// Allocates hoisted `map-get` temporaries for `keys`; returns `(fcache binds gid)` with binds in forward order.
[[nodiscard]] AlVal xa_mpat_alloc_fcache(auto keys, auto g, auto mok, auto gid, auto fcache, auto binds) {
  if (al_is_null(keys)) {
    return al_list(fcache, al_reverse(binds), gid);
  } else {
    const auto k = al_head(keys);
    const auto gp = xa_mac_gensym(gid);
    const auto ck = al_head(gp);
    const auto rd = xa_mpat_many(al_list(al_sym("__xa_b_map-get"), g, al_list(al_sym("quote"), al_sym(k))));
    const auto rhs = al_if(al_is_null(mok), [&]() { return rd; }, [&]() { return al_list(al_sym("if"), mok, rd, nullptr); });
    return xa_mpat_alloc_fcache(
      al_tail(keys),
      g,
      mok,
      al_tail(gp),
      xa_avl_put(k, ck, fcache),
      al_cons(al_list(ck, rhs), binds)
    );
  }
}

/// Splits forward clauses/summaries/priors into chunks: `('rec-run rscls rsums rpris fwd-scls)` for >= 2 consecutive
/// top-level `(record ...)` arms, or `('one scl sum pri)` otherwise; returns chunks in reversed order.
[[nodiscard]] AlVal xa_mpat_chunk_arms(auto scls, auto sums, auto pris, auto r_scls, auto r_sums, auto r_pris, auto acc) {
  if (al_is_null(scls)) {
    return xa_mpat_flush_run(r_scls, r_sums, r_pris, acc);
  } else if (al_truthy(xa_mpat_rec_p(al_nth(int64_t{0}, al_head(scls))))) {
    return xa_mpat_chunk_arms(
      al_tail(scls),
      al_if(al_is_null(sums), [&]() { return nullptr; }, [&]() { return al_tail(sums); }),
      al_if(al_is_null(pris), [&]() { return nullptr; }, [&]() { return al_tail(pris); }),
      al_cons(al_head(scls), r_scls),
      al_if(al_is_null(sums), [&]() { return nullptr; }, [&]() { return al_cons(al_head(sums), r_sums); }),
      al_if(al_is_null(pris), [&]() { return nullptr; }, [&]() { return al_cons(al_head(pris), r_pris); }),
      acc
    );
  } else {
    const auto acc1 = xa_mpat_flush_run(r_scls, r_sums, r_pris, acc);
    return xa_mpat_chunk_arms(
      al_tail(scls),
      al_if(al_is_null(sums), [&]() { return nullptr; }, [&]() { return al_tail(sums); }),
      al_if(al_is_null(pris), [&]() { return nullptr; }, [&]() { return al_tail(pris); }),
      nullptr,
      nullptr,
      nullptr,
      al_cons(al_list(
        al_sym("one"),
        al_head(scls),
        al_if(al_is_null(sums), [&]() { return nullptr; }, [&]() { return al_head(sums); }),
        al_if(al_is_null(pris), [&]() { return nullptr; }, [&]() { return al_head(pris); })
      ), acc1)
    );
  }
}

/// Flushes an accumulated reversed record run onto `acc` (a 1-arm run stays `'one`, >= 2 becomes `'rec-run`).
[[nodiscard]] AlVal xa_mpat_flush_run(auto r_scls, auto r_sums, auto r_pris, auto acc) {
  if (al_is_null(r_scls)) {
    return acc;
  } else if (al_is_null(al_tail(r_scls))) {
    return al_cons(al_list(
      al_sym("one"),
      al_head(r_scls),
      al_if(al_is_null(r_sums), [&]() { return nullptr; }, [&]() { return al_head(r_sums); }),
      al_if(al_is_null(r_pris), [&]() { return nullptr; }, [&]() { return al_head(r_pris); })
    ), acc);
  } else {
    return al_cons(al_list(al_sym("rec-run"), r_scls, r_sums, r_pris, al_reverse(r_scls)), acc);
  }
}

/// Compiles one consecutive record-arm run with one hoisted `mapp` test and one hoisted `map-get` per repeated key.
[[nodiscard]] AlVal xa_mpat_compile_rec_run(auto ch, auto g, auto allow_adt, auto stbl, auto rinfo, auto typed_p, auto gid, auto acc) {
  const auto rscls = al_nth(int64_t{1}, ch);
  const auto rsums = al_nth(int64_t{2}, ch);
  const auto rpris = al_nth(int64_t{3}, ch);
  const auto st = xa_mpat_run_key_stats(al_nth(int64_t{4}, ch), true, nullptr, nullptr, nullptr);
  const auto hkeys = xa_mpat_select_hoist(
    al_nth(int64_t{2}, st),
    al_nth(int64_t{0}, st),
    al_nth(int64_t{1}, st),
    int64_t{8},
    nullptr
  );
  const auto known_rec = (!al_is_null(rinfo));
  const auto small_acc = al_and(
    (!al_truthy(known_rec)),
    [&]() -> AlVal {
      return xa_mpat_small_expr_p(acc, int64_t{24});
    }
  );
  const auto mgp = al_if((al_truthy(known_rec) || al_truthy(small_acc)), [&]() { return al_cons(nullptr, gid); }, [&]() { return xa_mac_gensym(gid); });
  const auto mok = al_head(mgp);
  const auto fc = xa_mpat_alloc_fcache(hkeys, g, mok, al_tail(mgp), nullptr, nullptr);
  const auto sm = al_if(al_is_null(mok), [&]() { return true; }, [&]() { return mok; });
  const auto inner = [&]() -> AlVal {
    if (al_truthy(typed_p)) {
      return xa_mpat_typed_loop(
        rscls,
        rsums,
        rpris,
        g,
        allow_adt,
        stbl,
        rinfo,
        al_nth(int64_t{0}, fc),
        sm,
        al_nth(int64_t{2}, fc),
        acc
      );
    } else {
      return xa_mpat_rich_loop(
        rscls,
        g,
        allow_adt,
        stbl,
        rinfo,
        al_nth(int64_t{0}, fc),
        sm,
        al_nth(int64_t{2}, fc),
        acc
      );
    }
  }();
  const auto wrapped = [&]() -> AlVal {
    if (al_truthy(known_rec)) {
      return xa_mpat_let_star_(al_nth(int64_t{1}, fc), al_head(inner));
    } else if (al_truthy(small_acc)) {
      return al_list(
        al_sym("if"),
        al_list(al_sym("__xa_b_mapp"), g),
        xa_mpat_let_star_(al_nth(int64_t{1}, fc), al_head(inner)),
        acc
      );
    } else {
      return al_list(
        al_sym("let*"),
        al_cons(al_list(mok, al_list(al_sym("__xa_b_mapp"), g)), al_nth(int64_t{1}, fc)),
        al_head(inner)
      );
    }
  }();
  [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(wrapped, stbl);
  return al_cons(wrapped, al_tail(inner));
}

/// Compiles reversed arm chunks bottom-up, sharing `mapp` and repeated field probes across consecutive record arms.
[[nodiscard]] AlVal xa_mpat_compile_chunks(auto rchunks, auto g, auto allow_adt, auto stbl, auto rinfo, auto typed_p, auto gid, auto acc) {
  if (al_is_null(rchunks)) {
    return al_cons(acc, gid);
  } else {
    const auto ch = al_head(rchunks);
    const auto sm = al_if((!al_is_null(rinfo)), [&]() { return true; }, [&]() { return nullptr; });
    const auto mr = [&]() -> AlVal {
      if (al_eq(al_head(ch), al_sym("rec-run"))) {
        return xa_mpat_compile_rec_run(ch, g, allow_adt, stbl, rinfo, typed_p, gid, acc);
      } else {
        const auto r1 = [&]() -> AlVal {
          if (al_truthy(typed_p)) {
            return xa_mpat_typed_arm(
              al_nth(int64_t{1}, ch),
              al_nth(int64_t{2}, ch),
              al_nth(int64_t{3}, ch),
              g,
              allow_adt,
              stbl,
              rinfo,
              nullptr,
              sm,
              gid,
              acc
            );
          } else {
            const auto scl = al_nth(int64_t{1}, ch);
            const auto pat = al_nth(int64_t{0}, scl);
            const auto body = xa_mac_mk_progn(al_nth(int64_t{3}, scl));
            if (al_truthy(xa_mpat_rich_p(pat))) {
              return xa_mpat_rich_arm(
                pat,
                al_nth(int64_t{1}, scl),
                al_nth(int64_t{2}, scl),
                body,
                acc,
                al_list(g, nullptr, allow_adt, stbl, rinfo, nullptr, sm),
                gid
              );
            } else {
              return xa_mac_match_clause_one(
                pat,
                al_nth(int64_t{1}, scl),
                al_nth(int64_t{2}, scl),
                body,
                g,
                allow_adt,
                stbl,
                gid,
                acc
              );
            }
          }
        }();
        [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(al_head(r1), stbl);
        return r1;
      }
    }();
    return xa_mpat_compile_chunks(
      al_tail(rchunks),
      g,
      allow_adt,
      stbl,
      rinfo,
      typed_p,
      al_tail(mr),
      al_head(mr)
    );
  }
}

/// Summaries of every clause.
[[nodiscard]] AlVal xa_mpat_summaries(auto scls, auto allow_adt, auto stbl, auto acc) {
  if (al_is_null(scls)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_summaries(
      al_tail(scls),
      allow_adt,
      stbl,
      al_cons(xa_mpat_summary(al_head(al_head(scls)), allow_adt, stbl), acc)
    );
  }
}

/// `(pat summary guarded-p synthetic-p)` per arm for the `__xa_mexh` marker.
[[nodiscard]] AlVal xa_mpat_mexh_arms(auto scls, auto sums, auto synidx, auto i, auto acc) {
  if (al_is_null(scls)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_mexh_arms(
      al_tail(scls),
      al_tail(sums),
      synidx,
      (i + int64_t{1}),
      al_cons(al_list(
        al_head(al_head(scls)),
        al_head(sums),
        al_nth(int64_t{1}, al_head(scls)),
        al_equal(i, synidx)
      ), acc)
    );
  }
}

/// Index of a final synthetic arm, or -1; and the clauses with its head replaced by `_`.
[[nodiscard]] AlVal xa_mpat_syn_split(auto scls) {
  const auto n = xa_list_len(scls);
  if ((n > int64_t{0}) && al_truthy(xa_mpat_syn_p(al_head(al_nth((n - int64_t{1}), scls))))) {
    return al_cons((n - int64_t{1}), xa_mpat_desyn_clauses(scls, nullptr));
  } else {
    return al_cons(int64_t{-1}, scls);
  }
}

/// Expands a typed or rich match (`kind` from `xa-mpat-match-kind`) over split clauses.
[[nodiscard]] AlVal xa_mpat_expand_match(auto scrut, auto scls0, auto stbl0, auto gid0, auto kind) {
  const auto ss = xa_mpat_syn_split(scls0);
  const auto scls = al_tail(ss);
  [[maybe_unused]] const auto _v = xa_mpat_validate_all(scls, stbl0);
  const auto view = xa_mpat_view_scls(scls, "dup", nullptr);
  const auto adt = xa_mac_adt_detect(view, stbl0);
  const auto allow_adt = al_or((!al_is_null(adt)), [&]() -> AlVal { return xa_mac_has_any_adt_p(view, stbl0); });
  [[maybe_unused]] const auto _dup = xa_mac_check_clause_dups(view, allow_adt, stbl0);
  const auto gp = xa_mac_gensym(gid0);
  const auto g = al_head(gp);
  const auto srt = xa_mac_scrut_rawt(scrut, stbl0);
  const auto rinfo = xa_mpat_srt_rec(srt);
  const auto stbl = al_if(al_is_null(srt), [&]() { return stbl0; }, [&]() { return xa_avl_put(al_cat(" ?mvty:", al_str(g)), srt, stbl0); });
  if (al_equal(kind, "rich")) {
    const auto rchunks = xa_mpat_chunk_arms(scls, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
    const auto cr = xa_mpat_compile_chunks(
      rchunks,
      g,
      allow_adt,
      stbl,
      rinfo,
      nullptr,
      al_tail(gp),
      nullptr
    );
    return al_cons(al_list(al_sym("let"), al_list(al_list(g, scrut)), al_head(cr)), al_tail(cr));
  } else {
    const auto sums = xa_mpat_summaries(scls, allow_adt, stbl, nullptr);
    const auto pris = xa_mpat_priors(scls, sums, nullptr, nullptr);
    const auto rchunks = xa_mpat_chunk_arms(scls, sums, pris, nullptr, nullptr, nullptr, nullptr);
    const auto cr = xa_mpat_compile_chunks(
      rchunks,
      g,
      allow_adt,
      stbl,
      rinfo,
      true,
      al_tail(gp),
      al_list(al_sym("__xa_b_error"), "Match failure")
    );
    const auto mscls = xa_mpat_view_scls(scls, "mat", nullptr);
    const auto info = xa_mpat_adt_info(xa_mpat_sum_datas(sums, nullptr), mscls, sums, stbl, nullptr);
    const auto spec = al_list(
      al_sym("__xa_mexh"),
      g,
      xa_mpat_mexh_arms(scls, sums, al_head(ss), int64_t{0}, nullptr),
      info
    );
    return al_cons(al_list(al_sym("let"), al_list(al_list(g, scrut)), xa_mpat_mark(al_head(cr), spec)), al_tail(cr));
  }
}

/// Validates the record and type patterns of every clause.
[[nodiscard]] AlVal xa_mpat_validate_all(auto scls, auto stbl) {
  if (al_is_null(scls)) {
    return true;
  } else {
    [[maybe_unused]] const auto _v = xa_mpat_validate_loop(al_list(al_cons(al_head(al_head(scls)), nullptr)), stbl);
    return xa_mpat_validate_all(al_tail(scls), stbl);
  }
}

/// True for the name of one of the four binding forms (the frontend scan sets its macro-expansion flag for them).
[[nodiscard]] AlVal xa_mpat_bform_name_p(auto s) {
  return xa_str_in(s, "if-some", "when-some", "if-match", "when-match");
}

/// True for a symbol usable as a binder: not `nil`, `t`, `_`, a keyword or empty.
[[nodiscard]] AlVal xa_mpat_var_ok_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(x)),
        [&]() -> AlVal {
          return al_and(
            (!(al_eq(x, true))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto s = al_str(x);
                return ((al_len(s) > int64_t{0}) &&
                  (!(al_equal(al_at_c<0>(s), int64_t{58}))) &&
                  al_is_null(xa_str_in(al_string_downcase(s), "nil", "t", "_")));
              }();
            }
          );
        }
      );
    }
  );
}

/// True for a binding entry `(x e)` or `((x T) e)`.
[[nodiscard]] AlVal xa_mpat_bnd_ok_p(auto b) {
  return al_and(
    al_is_pair(b),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(b),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(b), int64_t{2}),
            [&]() -> AlVal {
              return al_or(
                xa_mpat_var_ok_p(al_head(b)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_head(b)),
                    [&]() -> AlVal {
                      return al_and(
                        xa_proper_list_p(al_head(b)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_list_len(al_head(b)), int64_t{2}),
                            [&]() -> AlVal {
                              return xa_mpat_var_ok_p(al_head(al_head(b)));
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

/// True when every entry of a binding list is well formed.
[[nodiscard]] AlVal xa_mpat_bnds_ok_p(auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_is_null(al_is_pair(bs))) {
    return nullptr;
  } else if (al_truthy(xa_mpat_bnd_ok_p(al_head(bs)))) {
    return xa_mpat_bnds_ok_p(al_tail(bs));
  } else {
    return nullptr;
  }
}

/// Normalizes the binding spec of `if-some` / `when-some` into a binding list, or raises the shape diagnostic.
[[nodiscard]] AlVal xa_mpat_some_bnds(auto nm, auto spec) {
  if (al_is_pair(spec) && al_is_sym(al_head(spec)) && al_truthy(xa_mpat_bnd_ok_p(spec))) {
    return al_list(spec);
  } else if (al_is_pair(spec) && al_is_pair(al_head(spec)) && al_truthy(xa_mpat_bnds_ok_p(spec))) {
    return spec;
  } else {
    throw std::runtime_error(al_str(al_cat(nm, ": expected (var expr) or ((var expr) ...) with valid variable symbols")));
  }
}

/// Binder of entry `b` as written (`x` or `(x T)`) bound to `e` in a `let` binding.
[[nodiscard]] AlVal xa_mpat_bnd_as(auto b, auto e) {
  return al_list(al_head(b), e);
}

/// `let` bindings of entries `bs` to gensyms `gs`: every binder reads its gensym through an `__xa_nn` (non-nil)
/// marker, which both the generic checker and Pass B's local inferencer type as the non-`nil` part.
[[nodiscard]] AlVal xa_mpat_some_binds(auto bs, auto gs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_some_binds(
      al_tail(bs),
      al_tail(gs),
      al_cons(xa_mpat_bnd_as(al_head(bs), xa_mpat_mark(al_head(gs), al_list(al_sym("__xa_nn")))), acc)
    );
  }
}

/// The `let*` chain of gensyms: g1 = e1, gi = (if (null g{i-1}) nil (let (<b1..b{i-1}>) ei)).
[[nodiscard]] AlVal xa_mpat_some_chain(auto bs, auto gs, auto done, auto dgs, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    const auto g = al_head(gs);
    const auto init = [&]() -> AlVal {
      if (al_is_null(done)) {
        return al_nth(int64_t{1}, b);
      } else {
        return al_list(
          al_sym("if"),
          al_list(al_sym("__xa_b_null"), al_head(dgs)),
          nullptr,
          al_list(
            al_sym("let*"),
            xa_mpat_some_binds(al_reverse(done), al_reverse(dgs), nullptr),
            al_nth(int64_t{1}, b)
          )
        );
      }
    }();
    return xa_mpat_some_chain(
      al_tail(bs),
      al_tail(gs),
      al_cons(b, done),
      al_cons(g, dgs),
      al_cons(al_list(g, init), acc)
    );
  }
}

/// Expands `if-some` (and `when-some` via `then`): one `else`, typed binders at every placement.
[[nodiscard]] AlVal xa_mpat_if_some(auto nm, auto spec, auto then, auto else_, auto gid) {
  const auto bs = xa_mpat_some_bnds(nm, spec);
  const auto gsr = xa_mpat_gensyms(xa_list_len(bs), gid, nullptr);
  const auto gs = al_head(gsr);
  const auto chain = xa_mpat_some_chain(bs, gs, nullptr, nullptr, nullptr);
  const auto last = al_nth((xa_list_len(gs) - int64_t{1}), gs);
  return al_cons(al_list(
    al_sym("let*"),
    chain,
    al_list(
      al_sym("if"),
      al_list(al_sym("__xa_b_null"), last),
      else_,
      al_list(al_sym("let*"), xa_mpat_some_binds(bs, gs, nullptr), then)
    )
  ), al_tail(gsr));
}

/// Rewrites one of the four binding forms into core forms (`let*` / `if` / `match`); returns `(form . gid)`.
[[nodiscard]] AlVal xa_mpat_binding_form(auto hn, auto args, auto gid) {
  const auto n = xa_chk_plen(args, int64_t{0});
  if (al_equal(hn, "if-some")) {
    if (n < int64_t{2}) {
      throw std::runtime_error(al_str("if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"));
    } else if (n > int64_t{3}) {
      throw std::runtime_error(al_str("if-some: expected at most 1 else expression"));
    } else {
      return xa_mpat_if_some(
        "if-some",
        al_head(args),
        al_nth(int64_t{1}, args),
        al_if(al_equal(n, int64_t{3}), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
        gid
      );
    }
  } else if (al_equal(hn, "when-some")) {
    if (n < int64_t{2}) {
      throw std::runtime_error(al_str("when-some: expected (var expr) or ((var expr) ...) with valid variable symbols"));
    } else {
      return xa_mpat_if_some(
        "when-some",
        al_head(args),
        xa_mac_mk_progn(al_tail(args)),
        nullptr,
        gid
      );
    }
  } else if (al_equal(hn, "if-match")) {
    if ((n < int64_t{3}) || (n > int64_t{4})) {
      throw std::runtime_error(al_str("if-match: expected (if-match pattern expr then [else])"));
    } else {
      return al_cons(al_list(
        al_sym("match"),
        al_nth(int64_t{1}, args),
        al_list(al_head(args), al_nth(int64_t{2}, args)),
        al_list(
          al_sym("__xa_msyn"),
          al_if(al_equal(n, int64_t{4}), [&]() { return al_nth(int64_t{3}, args); }, [&]() { return nullptr; })
        )
      ), gid);
    }
  } else {
    if (n < int64_t{3}) {
      throw std::runtime_error(al_str("when-match: expected (when-match pattern expr body ...)"));
    } else {
      return al_cons(al_list(
        al_sym("match"),
        al_nth(int64_t{1}, args),
        al_list(al_head(args), xa_mac_mk_progn(al_tail(al_tail(args)))),
        al_list(al_sym("__xa_msyn"), nullptr)
      ), gid);
    }
  }
}

/// True when a pattern holds a type or a record pattern (so it may carry slots).
[[nodiscard]] AlVal xa_mpat_pslots_p(auto p) {
  return xa_mpat_rich_p(p);
}

/// Pushes record field items as `(item . "f")` frames, first item on top.
[[nodiscard]] AlVal xa_mpat_push_items(auto ritems, auto rem) {
  if (al_is_null(ritems)) {
    return rem;
  } else {
    return xa_mpat_push_items(al_tail(ritems), al_cons(al_cons(al_head(ritems), "f"), rem));
  }
}

/// Slot of one record field item: a default `("D" e)` (also pushing its binder sub-pattern in full mode), a pun
/// `("B" sym)` in full mode, or nil after pushing the field's sub-pattern; returns `(slot . stk)`.
[[nodiscard]] AlVal xa_mpat_pslot_item(auto it, auto rem, auto full) {
  if (al_is_null(xa_proper_list_p(it))) {
    return al_cons(nullptr, rem);
  } else if (al_equal(xa_list_len(it), int64_t{4})) {
    return al_cons(al_list("D", al_nth(int64_t{3}, it)), al_if(al_truthy(full), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, it), "p"), rem); }, [&]() { return rem; }));
  } else if (al_equal(xa_list_len(it), int64_t{3})) {
    return al_cons(nullptr, al_cons(al_cons(al_nth(int64_t{2}, it), "p"), rem));
  } else if (al_equal(xa_list_len(it), int64_t{2})) {
    return al_cons(nullptr, al_cons(al_cons(al_nth(int64_t{1}, it), "p"), rem));
  } else if (al_truthy(full) &&
    al_equal(xa_list_len(it), int64_t{1}) &&
    al_truthy(xa_rec_kw_name(al_head(it)))) {
    return al_cons(al_list(
      "B",
      al_sym(al_sub(xa_rec_kw_name(al_head(it)), int64_t{1}, al_len(xa_rec_kw_name(al_head(it)))))
    ), rem);
  } else {
    return al_cons(nullptr, rem);
  }
}

/// Explicit-stack pre-order collection of the type and default slots of a pattern; in `full` mode every maximal
/// record-and-type-free sub-pattern is a `("P" p)` slot (not descended) and every pun a `("B" sym)` slot.
[[nodiscard]] AlVal xa_mpat_pslots_loop(auto stk, auto acc, auto full) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_equal(al_tail(top), "f")) {
      const auto r = xa_mpat_pslot_item(al_head(top), rem, full);
      return xa_mpat_pslots_loop(
        al_tail(r),
        al_if(al_is_null(al_head(r)), [&]() { return acc; }, [&]() { return al_cons(al_head(r), acc); }),
        full
      );
    } else {
      const auto p = al_head(top);
      const auto hn = xa_mpat_hn(p);
      if (al_truthy(full) && al_is_null(xa_mpat_rich_p(p))) {
        return xa_mpat_pslots_loop(rem, al_cons(al_list("P", p), acc), full);
      } else if (al_equal(hn, "") ||
        al_equal(hn, "quote") ||
        al_equal(hn, "__xa_vec_lit") ||
        al_is_null(xa_proper_list_p(p))) {
        return xa_mpat_pslots_loop(rem, acc, full);
      } else if (al_equal(hn, ":")) {
        if (al_equal(xa_list_len(p), int64_t{3})) {
          return xa_mpat_pslots_loop(
            al_cons(al_cons(al_nth(int64_t{1}, p), "p"), rem),
            al_cons(al_list("T", al_nth(int64_t{2}, p)), acc),
            full
          );
        } else {
          return xa_mpat_pslots_loop(rem, acc, full);
        }
      } else if (al_equal(hn, "record")) {
        return xa_mpat_pslots_loop(xa_mpat_push_items(al_reverse(al_tail(p)), rem), acc, full);
      } else {
        return xa_mpat_pslots_loop(xa_mpat_push_kids(al_reverse(al_tail(p)), "p", rem), acc, full);
      }
    }
  }
}

/// Type and default slots of a pattern, pre-order.
[[nodiscard]] AlVal xa_mpat_pslots(auto p) {
  return xa_mpat_pslots_loop(al_list(al_cons(p, "p")), nullptr, nullptr);
}

/// Full slots of a pattern (types, defaults, puns and maximal plain sub-patterns), pre-order.
[[nodiscard]] AlVal xa_mpat_pslots_full(auto p) {
  return xa_mpat_pslots_loop(al_list(al_cons(p, "p")), nullptr, true);
}

/// Rebuilds a record field item, taking a new default (and its binder sub-pattern in full mode) or a pun slot in full
/// mode from `vals`, or rebuilding its sub-pattern; returns `(item . vals)`.
[[nodiscard]] AlVal xa_mpat_pfill_item(auto it, auto vals, auto full) {
  if (al_is_null(xa_proper_list_p(it))) {
    return al_cons(it, vals);
  } else if (al_equal(xa_list_len(it), int64_t{4})) {
    if (al_truthy(full)) {
      const auto r = xa_mpat_pfill_eval(al_nth(int64_t{2}, it), al_tail(vals), nullptr, full);
      return al_cons(al_list(al_nth(int64_t{0}, it), al_nth(int64_t{1}, it), al_head(r), al_head(vals)), al_tail(r));
    } else {
      return al_cons(al_list(
        al_nth(int64_t{0}, it),
        al_nth(int64_t{1}, it),
        al_nth(int64_t{2}, it),
        al_head(vals)
      ), al_tail(vals));
    }
  } else if (al_equal(xa_list_len(it), int64_t{3})) {
    const auto r = xa_mpat_pfill_eval(al_nth(int64_t{2}, it), vals, nullptr, full);
    return al_cons(al_list(al_nth(int64_t{0}, it), al_nth(int64_t{1}, it), al_head(r)), al_tail(r));
  } else if (al_equal(xa_list_len(it), int64_t{2})) {
    const auto r = xa_mpat_pfill_eval(al_nth(int64_t{1}, it), vals, nullptr, full);
    return al_cons(al_list(al_nth(int64_t{0}, it), al_head(r)), al_tail(r));
  } else if (al_truthy(full) &&
    al_equal(xa_list_len(it), int64_t{1}) &&
    al_truthy(xa_rec_kw_name(al_head(it)))) {
    return al_cons(it, al_tail(vals));
  } else {
    return al_cons(it, vals);
  }
}

/// Rebuilds record items in order; returns `(items . vals)`.
[[nodiscard]] AlVal xa_mpat_pfill_items(auto items, auto vals, auto acc, auto full) {
  if (al_is_null(items)) {
    return al_cons(al_reverse(acc), vals);
  } else {
    const auto r = xa_mpat_pfill_item(al_head(items), vals, full);
    return xa_mpat_pfill_items(al_tail(items), al_tail(r), al_cons(al_head(r), acc), full);
  }
}

/// Explicit-stack pattern rebuild consuming new slot values in pre-order; returns `(pattern . vals)`.
[[nodiscard]] AlVal xa_mpat_pfill_eval(auto p, auto vals, auto kstk, auto full) {
  const auto hn = xa_mpat_hn(p);
  if (al_truthy(full) && al_is_null(xa_mpat_rich_p(p))) {
    return xa_mpat_pfill_cont(al_head(vals), al_tail(vals), kstk, full);
  } else if (al_equal(hn, "") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_is_null(xa_proper_list_p(p))) {
    return xa_mpat_pfill_cont(p, vals, kstk, full);
  } else if (al_equal(hn, ":")) {
    if (al_equal(xa_list_len(p), int64_t{3})) {
      return xa_mpat_pfill_eval(
        al_nth(int64_t{1}, p),
        al_tail(vals),
        al_cons(al_list(":", al_head(p), al_head(vals)), kstk),
        full
      );
    } else {
      return xa_mpat_pfill_cont(p, vals, kstk, full);
    }
  } else if (al_equal(hn, "record")) {
    const auto r = xa_mpat_pfill_items(al_tail(p), vals, nullptr, full);
    return xa_mpat_pfill_cont(al_cons(al_head(p), al_head(r)), al_tail(r), kstk, full);
  } else if (al_is_null(al_tail(p))) {
    return xa_mpat_pfill_cont(p, vals, kstk, full);
  } else {
    return xa_mpat_pfill_eval(
      al_nth(int64_t{1}, p),
      vals,
      al_cons(al_list("l", al_list(al_head(p)), al_tail(al_tail(p))), kstk),
      full
    );
  }
}

/// Continuation of `xa-mpat-pfill-eval`.
[[nodiscard]] AlVal xa_mpat_pfill_cont(auto val, auto vals, auto kstk, auto full) {
  if (al_is_null(kstk)) {
    return al_cons(val, vals);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    if (al_equal(al_head(fr), ":")) {
      return xa_mpat_pfill_cont(
        al_list(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        vals,
        rem,
        full
      );
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_pair(todo)) {
        return xa_mpat_pfill_eval(
          al_head(todo),
          vals,
          al_cons(al_list("l", ndone, al_tail(todo)), rem),
          full
        );
      } else {
        return xa_mpat_pfill_cont(al_reverse(ndone), vals, rem, full);
      }
    }
  }
}

/// Rebuilds pattern `p` with new slot values `vals` (same order as `xa-mpat-pslots`).
[[nodiscard]] AlVal xa_mpat_pfill(auto p, auto vals) {
  return al_head(xa_mpat_pfill_eval(p, vals, nullptr, nullptr));
}

/// Rebuilds pattern `p` with new full-slot values (same order as `xa-mpat-pslots-full`).
[[nodiscard]] AlVal xa_mpat_pfill_full(auto p, auto vals) {
  return al_head(xa_mpat_pfill_eval(p, vals, nullptr, true));
}

/// Default expressions of a pattern's record fields (pre-order), for walkers that only need the expressions.
[[nodiscard]] AlVal xa_mpat_dflt_exprs(auto p) {
  if (al_is_null(xa_mpat_pslots_p(p))) {
    return nullptr;
  } else {
    return xa_mpat_dflt_exprs_loop(xa_mpat_pslots(p), nullptr);
  }
}

/// Keeps the values of `("D" e)` slots.
[[nodiscard]] AlVal xa_mpat_dflt_exprs_loop(auto slots, auto acc) {
  if (al_is_null(slots)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(al_head(slots)), "D")) {
    return xa_mpat_dflt_exprs_loop(
      al_tail(slots),
      al_cons(al_nth(int64_t{1}, al_head(slots)), acc)
    );
  } else {
    return xa_mpat_dflt_exprs_loop(al_tail(slots), acc);
  }
}

/// Values of slots, without their tags.
[[nodiscard]] AlVal xa_mpat_slot_vals(auto slots, auto acc) {
  if (al_is_null(slots)) {
    return al_reverse(acc);
  } else {
    return xa_mpat_slot_vals(al_tail(slots), al_cons(al_nth(int64_t{1}, al_head(slots)), acc));
  }
}

/// Refined-alias marking for `xa-ref-desugar`: wraps the type of every type pattern that names a refined alias in
/// `(__xa_refined T)`, since refined aliases are erased to their base type before the checker sees the pattern.
[[nodiscard]] AlVal xa_mpat_ref_mark_slots(auto slots, auto rtab, auto acc) {
  if (al_is_null(slots)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(slots);
    const auto v = al_nth(int64_t{1}, s);
    return xa_mpat_ref_mark_slots(
      al_tail(slots),
      rtab,
      al_cons(al_if((al_equal(al_head(s), "T") && al_truthy(xa_mpat_names_refined_p(al_list(v), rtab))), [&]() { return al_list(al_sym("__xa_refined"), v, al_format_sexp(v)); }, [&]() { return v; }), acc)
    );
  }
}

/// True when a raw type mentions a refined alias name of `rtab` (outside quotes).
[[nodiscard]] AlVal xa_mpat_names_refined_p(auto stk, auto rtab) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    (!(al_is_null(xa_avl_get(al_string_downcase(al_str(al_head(stk))), rtab))))) {
    return true;
  } else if (al_is_pair(al_head(stk)) && al_equal(xa_mpat_hn(al_head(stk)), "quote")) {
    return xa_mpat_names_refined_p(al_tail(stk), rtab);
  } else if (al_is_pair(al_head(stk))) {
    return xa_mpat_names_refined_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      rtab
    );
  } else {
    return xa_mpat_names_refined_p(al_tail(stk), rtab);
  }
}

/// Marks refined-alias pattern types in the clauses of every `match` in `forms` (explicit-stack tree rebuild).
[[nodiscard]] AlVal xa_mpat_ref_mark_eval(auto e, auto rtab, auto kstk) {
  if (al_is_null(al_is_pair(e))) {
    return xa_mpat_ref_mark_cont(e, rtab, kstk);
  } else if (al_equal(xa_mpat_hn(e), "quote")) {
    return xa_mpat_ref_mark_cont(e, rtab, kstk);
  } else if (al_equal(xa_mpat_hn(e), "match") &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xa_proper_list_p(e))) {
    return xa_mpat_ref_mark_eval(
      al_cons(al_sym("__xa_mrm_match"), al_cons(al_nth(int64_t{1}, e), xa_mpat_ref_mark_cls(al_tail(al_tail(e)), rtab, nullptr))),
      rtab,
      kstk
    );
  } else if (al_truthy(xa_str_in(xa_mpat_hn(e), "if-match", "when-match")) &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xa_proper_list_p(e))) {
    const auto p = al_nth(int64_t{1}, e);
    return xa_mpat_ref_mark_eval(
      al_cons((al_equal(xa_mpat_hn(e), "if-match") ? al_sym("__xa_mrm_if_match") : al_sym("__xa_mrm_when_match")), al_cons(al_if(al_truthy(xa_mpat_pslots_p(p)), [&]() { return xa_mpat_pfill(p, xa_mpat_ref_mark_slots(xa_mpat_pslots(p), rtab, nullptr)); }, [&]() { return p; }), al_tail(al_tail(e)))),
      rtab,
      kstk
    );
  } else {
    return xa_mpat_ref_mark_eval(al_head(e), rtab, al_cons(al_list(nullptr, al_tail(e)), kstk));
  }
}

/// Continuation of `xa-mpat-ref-mark-eval`; restores the `match` head after its clauses were marked.
[[nodiscard]] AlVal xa_mpat_ref_mark_cont(auto val, auto rtab, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto ndone = al_cons(val, al_nth(int64_t{0}, fr));
    const auto todo = al_nth(int64_t{1}, fr);
    if (al_is_pair(todo)) {
      return xa_mpat_ref_mark_eval(
        al_head(todo),
        rtab,
        al_cons(al_list(ndone, al_tail(todo)), al_tail(kstk))
      );
    } else {
      const auto r = xa_rev_prepend(ndone, todo);
      return xa_mpat_ref_mark_cont(xa_mpat_ref_unsentinel(r), rtab, al_tail(kstk));
    }
  }
}

/// Restores the head a marking sentinel stands for.
[[nodiscard]] AlVal xa_mpat_ref_unsentinel(auto r) {
  if (al_eq(al_head(r), al_sym("__xa_mrm_match"))) {
    return al_cons(al_sym("match"), al_tail(r));
  } else if (al_eq(al_head(r), al_sym("__xa_mrm_if_match"))) {
    return al_cons(al_sym("if-match"), al_tail(r));
  } else if (al_eq(al_head(r), al_sym("__xa_mrm_when_match"))) {
    return al_cons(al_sym("when-match"), al_tail(r));
  } else {
    return r;
  }
}

/// Marks the patterns of match clauses.
[[nodiscard]] AlVal xa_mpat_ref_mark_cls(auto cls, auto rtab, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return xa_rev_prepend(acc, cls);
  } else if (al_is_pair(al_head(cls)) && al_truthy(xa_mpat_pslots_p(al_head(al_head(cls))))) {
    const auto p = al_head(al_head(cls));
    return xa_mpat_ref_mark_cls(
      al_tail(cls),
      rtab,
      al_cons(al_cons(xa_mpat_pfill(p, xa_mpat_ref_mark_slots(xa_mpat_pslots(p), rtab, nullptr)), al_tail(al_head(cls))), acc)
    );
  } else {
    return xa_mpat_ref_mark_cls(al_tail(cls), rtab, al_cons(al_head(cls), acc));
  }
}

/// Entry point used by `xa-ref-desugar` when the unit declares refined aliases; aliases whose bodies mention a
/// refined alias (`(type PosRec (record (:x Pos)))`) count as refined too.
[[nodiscard]] AlVal xa_mpat_ref_mark(auto forms, auto rtab) {
  if (al_is_null(rtab)) {
    return forms;
  } else {
    return xa_mpat_ref_mark_eval(
      forms,
      xa_mpat_ref_closure(xa_mpat_alias_defs(forms, nullptr, int64_t{0}), rtab, int64_t{0}),
      nullptr
    );
  }
}

/// `(name . target)` of every plain or generic `(type Name Target)` / `(type (Name a ...) Target)` alias at top level
/// or in a module body.
[[nodiscard]] AlVal xa_mpat_alias_defs(auto stk, auto acc, auto n) {
  if (al_is_null(stk) || (n > int64_t{1000000})) {
    return acc;
  } else {
    const auto f = al_head(stk);
    if (al_is_pair(f) &&
      al_equal(xa_mpat_hn(f), "type") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f))) &&
      al_truthy([&]() -> AlVal {
        const auto nm = xa_def_hdr_name(al_nth(int64_t{1}, f));
        return (al_is_sym(nm) && (!al_is_null(nm)));
      }())) {
      return xa_mpat_alias_defs(
        al_tail(stk),
        al_cons(al_cons(al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f)))), al_nth(int64_t{2}, f)), acc),
        (n + int64_t{1})
      );
    } else if (al_is_pair(f) && al_equal(xa_mpat_hn(f), "module") && al_truthy(xa_proper_list_p(f))) {
      return xa_mpat_alias_defs(xa_append_fast(al_tail(f), al_tail(stk)), acc, (n + int64_t{1}));
    } else {
      return xa_mpat_alias_defs(al_tail(stk), acc, (n + int64_t{1}));
    }
  }
}

/// Fixpoint: adds every alias whose target mentions a refined name until nothing changes.
[[nodiscard]] AlVal xa_mpat_ref_closure(auto defs, auto rtab, auto n) {
  const auto r = xa_mpat_ref_closure_step(defs, rtab, nullptr);
  if (al_is_null(al_tail(r)) || (n > int64_t{256})) {
    return al_head(r);
  } else {
    return xa_mpat_ref_closure(defs, al_head(r), (n + int64_t{1}));
  }
}

/// One closure pass; returns `(rtab . changed-p)`.
[[nodiscard]] AlVal xa_mpat_ref_closure_step(auto defs, auto rtab, auto changed) {
  if (al_is_null(defs)) {
    return al_cons(rtab, changed);
  } else if (al_is_null(xa_avl_get(al_head(al_head(defs)), rtab)) &&
    al_truthy(xa_mpat_names_refined_p(al_list(al_tail(al_head(defs))), rtab))) {
    return xa_mpat_ref_closure_step(
      al_tail(defs),
      xa_avl_put(al_head(al_head(defs)), true, rtab),
      true
    );
  } else {
    return xa_mpat_ref_closure_step(al_tail(defs), rtab, changed);
  }
}

