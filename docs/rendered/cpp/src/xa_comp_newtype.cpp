// [Alien pure view (cpp) | 179 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_nt_nested_roots(auto forms, auto acc);
[[nodiscard]] AlVal xa_nt_head_cand(auto f);
[[nodiscard]] AlVal xa_nt_chk_nested(auto cur, auto stk);
[[nodiscard]] AlVal xa_nt_ds_list(auto forms, auto als, auto acc);
[[nodiscard]] AlVal xa_nt_ds_body(auto forms, auto als, auto acc);
[[nodiscard]] AlVal xa_nt_desugar_form(auto f);
[[nodiscard]] AlVal xa_nt_nested_err();
[[nodiscard]] AlVal xa_nt_carrier_p(auto f);
[[nodiscard]] AlVal xa_nt_meta_tparams(auto ps, auto acc);
[[nodiscard]] AlVal xa_nt_resolve_chain_next(auto nx, auto base, auto tps, auto tbl, auto seen);
[[nodiscard]] AlVal xa_nt_affine_raw_p(auto raw);
[[nodiscard]] AlVal xa_nt_collect_bodies(auto forms, auto tbl);
[[nodiscard]] AlVal xa_nt_imported_names(auto st, auto ms);
[[nodiscard]] AlVal xa_nt_drop_names(auto ns, auto local, auto acc);
[[nodiscard]] AlVal xa_nt_helper_seed(auto ns, auto st, auto hm);
[[nodiscard]] AlVal xa_nt_helper_names(auto n, auto st);
[[nodiscard]] AlVal xa_nt_chk_helper_redefs(auto forms, auto st, auto pend, auto own, auto hm, auto defs, auto instd);
[[nodiscard]] AlVal xa_nt_chk_helper_hits(auto ds, auto hm);
[[nodiscard]] AlVal xa_nt_helper_clash(auto h, auto n);
[[nodiscard]] AlVal xa_nt_rep(auto n, auto tbl);
[[nodiscard]] AlVal xa_nt_strip_nil(auto par);
[[nodiscard]] AlVal xa_nt_fn_plain_tps(auto fn, auto st);
[[nodiscard]] AlVal xa_nt_members_inner(auto c);
[[nodiscard]] AlVal xa_nt_cls_overlap_p(auto a, auto b);
[[nodiscard]] AlVal xa_nt_disp(auto c);
[[nodiscard]] AlVal xa_nt_list_has_nt_p(auto xs);
[[nodiscard]] AlVal xa_nt_disp_list(auto ms, auto acc);
[[nodiscard]] AlVal xa_nt_ident(auto c);
[[nodiscard]] AlVal xa_nt_known_p(auto c);
[[nodiscard]] AlVal xa_nt_eq_err(auto op, auto d1, auto d2);
[[nodiscard]] AlVal xa_nt_case_lit(auto cls, auto opt_p);
[[nodiscard]] AlVal xa_nt_lit_kind(auto k, auto opt_p);
[[nodiscard]] AlVal xa_nt_lit_kind_list(auto ks, auto opt_p);
[[nodiscard]] AlVal xa_nt_gref_step(auto da, auto dk, auto subst, auto st, auto rem);
[[nodiscard]] AlVal xa_nt_gref_zip_g(auto name, auto as, auto ks, auto idx, auto st, auto rem);
[[nodiscard]] AlVal xa_nt_gref_rec_pairs(auto da, auto dk, auto subst, auto rem);
[[nodiscard]] AlVal xa_nt_gref_unknown_fields(auto fs, auto rem);
[[nodiscard]] AlVal xa_nt_gref_elems(auto da, auto dk, auto subst, auto rem);
[[nodiscard]] AlVal xa_nt_gref_app_p(auto d, auto name);
[[nodiscard]] AlVal xa_nt_gref_seq_pairs(auto sa, auto sk, auto rem);
[[nodiscard]] AlVal xa_nt_gref_to_each(auto a, auto ks, auto rem);
[[nodiscard]] AlVal xa_nt_gref_zip(auto as, auto ks, auto rem);
[[nodiscard]] AlVal xa_nt_gchk_refined_in(auto ta, auto tk, auto st, auto subst);
[[nodiscard]] AlVal xa_nt_gcode_list(auto ts, auto dyn, auto st, auto acc);
[[nodiscard]] AlVal xa_nt_gchk_apply(auto ft, auto lt, auto state, auto dyn);
[[nodiscard]] AlVal xa_nt_gchk_refined_els(auto els, auto exps, auto state, auto dyn);
[[nodiscard]] AlVal xa_nt_gchk_refined_all(auto ta, auto exps, auto state, auto dyn);
[[nodiscard]] AlVal xa_nt_geq_code(auto t0, auto dyn, auto st);
[[nodiscard]] AlVal xa_nt_strip_struct_pfx(auto s, auto acc);
[[nodiscard]] AlVal xa_nt_amp_base(auto raw);
[[nodiscard]] AlVal xa_nt_rw_types(auto ts, auto stbl, auto acc);
[[nodiscard]] AlVal xa_nt_typed_bind_p(auto b);
[[nodiscard]] AlVal xa_nt_rw_expr(auto e, auto stbl);
[[nodiscard]] AlVal xa_nt_rw_variants(auto vs, auto stbl, auto acc);
[[nodiscard]] AlVal xa_nt_rw_vfields(auto fs, auto stbl, auto acc);
[[nodiscard]] AlVal xa_nt_rw_list(auto xs, auto stbl, auto acc);
[[nodiscard]] AlVal xa_nt_rw_top_variants(auto vs, auto stbl, auto tpset, auto acc);
[[nodiscard]] AlVal xa_nt_rw_forms(auto forms, auto stbl);

/// Raises a newtype declaration diagnostic with the exact `Macro expansion error:` prefix the old macro produced.
[[nodiscard]] AlVal xa_nt_err(auto msg) {
  throw std::runtime_error(al_str(al_cat("Macro expansion error: newtype: ", msg)));
}

/// Lowercased name of a form's head symbol, or nil when the form is not a symbol-headed list.
[[nodiscard]] AlVal xa_nt_head_name(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
    return al_string_downcase(al_str(al_head(f)));
  } else {
    return nullptr;
  }
}

/// True when `hn` spells the newtype declaration head in a scope whose `macros` aliases are `als`.
[[nodiscard]] AlVal xa_nt_head_p(auto hn, auto als) {
  if (al_is_null(hn)) {
    return nullptr;
  } else if (al_equal(hn, "newtype")) {
    return true;
  } else if (al_equal(hn, "macros/newtype")) {
    return true;
  } else if ((al_len(hn) > int64_t{8}) && al_string_eq_at(hn, (al_len(hn) - int64_t{8}), "/newtype")) {
    return (!(al_is_null(al_member(al_sub(hn, int64_t{0}, (al_len(hn) - int64_t{8})), als))));
  } else {
    return nullptr;
  }
}

/// True when a head name could be a newtype declaration in any scope (the cheap fast-path test).
[[nodiscard]] AlVal xa_nt_head_any_p(auto hn) {
  return al_and(
    (!al_is_null(hn)),
    [&]() -> AlVal {
      return al_or(
        al_equal(hn, "newtype"),
        [&]() -> AlVal {
          return ((al_len(hn) > int64_t{8}) && al_string_eq_at(hn, (al_len(hn) - int64_t{8}), "/newtype"));
        }
      );
    }
  );
}

/// Aliases `m` that `(import macros :as m)` forms in one scope bind.
[[nodiscard]] AlVal xa_nt_import_aliases(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto al = [&]() -> AlVal {
      if (al_equal(xa_nt_head_name(f), "import") &&
        al_equal(xa_list_len(f), int64_t{4}) &&
        al_is_sym(al_nth(int64_t{1}, f)) &&
        al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, f))), "macros") &&
        al_is_sym(al_nth(int64_t{2}, f)) &&
        al_equal(al_string_downcase(al_str(al_nth(int64_t{2}, f))), ":as") &&
        al_is_sym(al_nth(int64_t{3}, f))) {
        return al_string_downcase(al_str(al_nth(int64_t{3}, f)));
      } else {
        return nullptr;
      }
    }();
    return xa_nt_import_aliases(
      al_tail(forms),
      al_if(al_is_null(al), [&]() { return acc; }, [&]() { return al_cons(al, acc); })
    );
  }
}

/// True when some form of one scope's list is headed like a newtype declaration.
[[nodiscard]] AlVal xa_nt_any_top_p(auto forms) {
  if (al_is_null(al_is_pair(forms))) {
    return nullptr;
  } else if (al_truthy(xa_nt_head_any_p(xa_nt_head_cand(al_head(forms))))) {
    return true;
  } else {
    return xa_nt_any_top_p(al_tail(forms));
  }
}

/// True when some form of the list, or of a directly nested module body, is headed like a newtype declaration.
[[nodiscard]] AlVal xa_nt_any_p(auto forms) {
  if (al_is_null(al_is_pair(forms))) {
    return nullptr;
  } else if (al_truthy(xa_nt_head_any_p(xa_nt_head_cand(al_head(forms))))) {
    return true;
  } else if (al_equal(xa_nt_head_cand(al_head(forms)), "module") &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_truthy(xa_nt_any_top_p(al_tail(al_tail(al_head(forms)))))) {
    return true;
  } else {
    return xa_nt_any_p(al_tail(forms));
  }
}

/// Desugars every newtype declaration at top level and in module bodies; returns `forms` itself when none occurs.
/// A declaration nested anywhere else raises message 9.
[[nodiscard]] AlVal xa_nt_desugar_forms(auto forms) {
  [[maybe_unused]] const auto _n = xa_nt_chk_nested(xa_nt_nested_roots(forms, nullptr), nullptr);
  if (al_is_null(xa_nt_any_p(forms))) {
    return forms;
  } else {
    return xa_nt_ds_list(forms, xa_nt_import_aliases(forms, nullptr), nullptr);
  }
}

/// Sub-forms of the declaration positions (top level and module bodies) that may not hold a newtype declaration.
[[nodiscard]] AlVal xa_nt_nested_roots(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else if (al_equal(xa_nt_head_cand(al_head(forms)), "module") &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_truthy(xa_asm_proper_list_p(al_head(forms)))) {
    return xa_nt_nested_roots(
      xa_rev_prepend(al_tail(al_tail(al_head(forms))), al_tail(forms)),
      acc
    );
  } else if (al_truthy(xa_nt_head_any_p(xa_nt_head_cand(al_head(forms))))) {
    return xa_nt_nested_roots(al_tail(forms), acc);
  } else if (al_is_pair(al_head(forms)) && al_truthy(xa_asm_proper_list_p(al_head(forms)))) {
    return xa_nt_nested_roots(al_tail(forms), xa_rev_prepend(al_tail(al_head(forms)), acc));
  } else {
    return xa_nt_nested_roots(al_tail(forms), acc);
  }
}

/// Pushes the bodies of `case` clauses (never their literal keys) onto `stk`.
[[nodiscard]] AlVal xa_nt_case_bodies(auto cls, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else if (al_is_pair(al_head(cls)) && al_truthy(xa_asm_proper_list_p(al_head(cls)))) {
    return xa_nt_case_bodies(al_tail(cls), xa_rev_prepend(al_tail(al_head(cls)), stk));
  } else {
    return xa_nt_case_bodies(al_tail(cls), stk);
  }
}

/// Downcased head name of a symbol-headed form when its byte length could spell a head the declaration walks test
/// (`case`, `quote`, `module`, `newtype`, `quasiquote` or `<alias>/newtype`), else nil, so most forms skip the downcase.
[[nodiscard]] AlVal xa_nt_head_cand(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
    const auto s = al_str(al_head(f));
    const auto n = al_len(s);
    if (((n >= int64_t{4}) && (n <= int64_t{7})) ||
      al_equal(n, int64_t{10}) ||
      ((n > int64_t{8}) && al_equal(al_at(s, (n - int64_t{8})), int64_t{47}))) {
      return al_string_downcase(s);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Raises message 9 on a `newtype`-headed form below declaration position (quoted data skipped), walking proper-list
/// tails `cur` with a stack of pending tails so a nested list costs one cons instead of one per element.
[[nodiscard]] AlVal xa_nt_chk_nested(auto cur, auto stk) {
  if (!al_is_pair(cur)) {
    if (al_is_null(stk)) {
      return true;
    } else {
      return xa_nt_chk_nested(al_head(stk), al_tail(stk));
    }
  } else if (!al_is_pair(al_head(cur))) {
    return xa_nt_chk_nested(al_tail(cur), stk);
  } else {
    const auto e = al_head(cur);
    const auto hn = xa_nt_head_cand(e);
    const auto stk2 = al_if(al_is_null(al_tail(cur)), [&]() { return stk; }, [&]() { return al_cons(al_tail(cur), stk); });
    if (al_truthy(xa_str_in(hn, "quote", "quasiquote"))) {
      return xa_nt_chk_nested(al_tail(cur), stk);
    } else if (al_equal(hn, "case") && al_is_pair(al_tail(e)) && al_truthy(xa_asm_proper_list_p(e))) {
      return xa_nt_chk_nested(
        al_cons(al_nth(int64_t{1}, e), xa_nt_case_bodies(al_tail(al_tail(e)), nullptr)),
        stk2
      );
    } else if (al_truthy(xa_nt_head_any_p(hn)) &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e)))) {
      return xa_nt_nested_err();
    } else if (al_truthy(xa_asm_proper_list_p(e))) {
      return xa_nt_chk_nested(e, stk2);
    } else {
      return xa_nt_chk_nested(al_tail(cur), stk);
    }
  }
}

/// Rewrites one scope's form list, recursing into directly nested module bodies.
[[nodiscard]] AlVal xa_nt_ds_list(auto forms, auto als, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return xa_rev_prepend(acc, forms);
  } else {
    const auto f = al_head(forms);
    const auto hn = xa_nt_head_name(f);
    const auto nf = [&]() -> AlVal {
      if (al_truthy(xa_nt_head_p(hn, als))) {
        return xa_nt_desugar_form(f);
      } else if (al_equal(hn, "module") &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xa_nt_any_top_p(al_tail(al_tail(f))))) {
        return al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), xa_nt_ds_body(
          al_tail(al_tail(f)),
          xa_nt_import_aliases(al_tail(al_tail(f)), nullptr),
          nullptr
        )));
      } else {
        return f;
      }
    }();
    return xa_nt_ds_list(al_tail(forms), als, al_cons(nf, acc));
  }
}

/// Rewrites one module body's form list (modules do not nest).
[[nodiscard]] AlVal xa_nt_ds_body(auto forms, auto als, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return xa_rev_prepend(acc, forms);
  } else {
    const auto f = al_head(forms);
    return xa_nt_ds_body(
      al_tail(forms),
      als,
      al_cons(al_if(al_truthy(xa_nt_head_p(xa_nt_head_name(f), als)), [&]() { return xa_nt_desugar_form(f); }, [&]() { return f; }), acc)
    );
  }
}

/// Old macro `valid-sym-p`: a non-nil symbol that is not a keyword, `!`-name, quote head or reserved prefix.
[[nodiscard]] AlVal xa_nt_valid_sym_p(auto s) {
  if (al_is_null(al_is_sym(s)) || al_is_null(s) || al_eq(s, true)) {
    return nullptr;
  } else {
    const auto low = al_string_downcase(al_str(s));
    const auto n = al_len(low);
    if (al_equal(n, int64_t{0})) {
      return nullptr;
    } else if (al_truthy(xa_str_in(
      low,
      "nil",
      "t",
      "&rest",
      "quote",
      "quasiquote",
      "unquote",
      "unquote-splicing"
    ))) {
      return nullptr;
    } else if (al_equal(al_at_c<0>(low), int64_t{58})) {
      return nullptr;
    } else if (al_equal(al_at_c<0>(low), int64_t{33})) {
      return nullptr;
    } else if (al_string_eq_at(low, int64_t{0}, "__xa_")) {
      return nullptr;
    } else if (al_string_eq_at(low, int64_t{0}, "__xam_")) {
      return nullptr;
    } else if (al_string_eq_at(low, int64_t{0}, "xa-std-")) {
      return nullptr;
    } else {
      return true;
    }
  }
}

/// Old macro `valid-binder-p`: a valid symbol with no module qualifier.
[[nodiscard]] AlVal xa_nt_valid_binder_p(auto s) {
  return al_and(
    xa_nt_valid_sym_p(s),
    [&]() -> AlVal {
      return (al_string_find(al_str(s), "/", int64_t{0}) < int64_t{0});
    }
  );
}

/// Old macro `valid-type-ident-p`: a binder that is a bar-quoted name or not a builtin type or form name.
[[nodiscard]] AlVal xa_nt_valid_type_ident_p(auto s) {
  return al_and(
    xa_nt_valid_binder_p(s),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto low = al_string_downcase(al_str(s));
        return ((al_string_find(low, "|", int64_t{0}) >= int64_t{0}) ||
          (al_string_find("|any|t|nil|_|?|or|tuple|future|i64|int|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|data|type|module|import|", al_cat("|", al_cat(low, "|")), int64_t{0}) < int64_t{0}));
      }();
    }
  );
}

/// True when `s` (text after a `!`) reads back as a number literal rather than a symbol.
[[nodiscard]] AlVal xa_nt_numeric_text_p(auto s) {
  const auto n = al_len(s);
  if (al_equal(n, int64_t{0})) {
    return nullptr;
  } else if ((al_at_c<0>(s) >= int64_t{48}) && (al_at_c<0>(s) <= int64_t{57})) {
    return true;
  } else if ((n > int64_t{1}) &&
    (al_equal(al_at_c<0>(s), int64_t{43}) ||
      al_equal(al_at_c<0>(s), int64_t{45}) ||
      al_equal(al_at_c<0>(s), int64_t{46})) &&
    (al_at_c<1>(s) >= int64_t{48}) &&
    (al_at_c<1>(s) <= int64_t{57})) {
    return true;
  } else {
    return nullptr;
  }
}

/// Old macro `valid-type-sym-p`: base symbols including qualified types and `!`-prefixed linear types, never `_`.
[[nodiscard]] AlVal xa_nt_valid_type_sym_p(auto s) {
  return al_and(
    al_is_sym(s),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(s)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto low = al_string_downcase(al_str(s));
            const auto n = al_len(low);
            return al_and(
              (n > int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(low, "_"))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_equal(al_at_c<0>(low), int64_t{47}))),
                      [&]() -> AlVal {
                        return al_and(
                          (!(al_equal(al_at(low, (n - int64_t{1})), int64_t{47}))),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              if (al_equal(al_at_c<0>(low), int64_t{33})) {
                                const auto base = al_sub(low, int64_t{1}, n);
                                return al_and(
                                  (n > int64_t{1}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (!(al_equal(base, "_"))),
                                      [&]() -> AlVal {
                                        return al_and(
                                          (!(al_equal(al_at_c<0>(base), int64_t{47}))),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_is_null(xa_nt_numeric_text_p(base)),
                                              [&]() -> AlVal {
                                                return xa_nt_valid_sym_p(al_sym(base));
                                              }
                                            );
                                          }
                                        );
                                      }
                                    );
                                  }
                                );
                              } else {
                                return xa_nt_valid_sym_p(s);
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
          }();
        }
      );
    }
  );
}

/// Validates header parameters: type identifiers or `!e` effect parameters, unique case-insensitively.
[[nodiscard]] AlVal xa_nt_chk_tparams(auto ps, auto seen) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto tp = al_head(ps);
    const auto en = xa_eff_token_name(tp);
    const auto low = [&]() -> AlVal {
      if (al_is_str(en)) {
        return al_cat("!", en);
      } else if (al_truthy(xa_nt_valid_type_ident_p(tp))) {
        return al_string_downcase(al_str(tp));
      } else {
        return xa_nt_err(al_cat("invalid type parameter ", al_format_sexp(tp)));
      }
    }();
    if (al_truthy(al_member(low, seen))) {
      return xa_nt_err(al_cat("duplicate type parameter ", al_format_sexp(tp)));
    } else {
      return xa_nt_chk_tparams(al_tail(ps), al_cons(low, seen));
    }
  }
}

/// Validates a header as a type identifier or `(Name tp ...)` with at least one unique parameter.
[[nodiscard]] AlVal xa_nt_chk_hdr(auto hdr) {
  if (al_is_sym(hdr)) {
    if (al_truthy(xa_nt_valid_type_ident_p(hdr))) {
      return true;
    } else {
      return xa_nt_err(al_cat("invalid type name ", al_format_sexp(hdr)));
    }
  } else if (al_is_pair(hdr) &&
    al_truthy(xa_asm_proper_list_p(hdr)) &&
    al_truthy(xa_nt_valid_type_ident_p(al_head(hdr)))) {
    if (al_is_pair(al_tail(hdr))) {
      return xa_nt_chk_tparams(al_tail(hdr), al_list(al_string_downcase(al_str(al_head(hdr)))));
    } else {
      return xa_nt_err(al_cat("generic type header expects at least 1 type parameter ", al_format_sexp(hdr)));
    }
  } else {
    return xa_nt_err(al_cat("invalid type header ", al_format_sexp(hdr)));
  }
}

/// Validates a base type with the old macro's rule: a valid type symbol or a proper application of one.
[[nodiscard]] AlVal xa_nt_chk_base(auto base) {
  if (al_truthy(xa_nt_valid_type_sym_p(base)) ||
    (al_is_pair(base) &&
      al_truthy(xa_asm_proper_list_p(base)) &&
      al_truthy(xa_nt_valid_type_sym_p(al_head(base))) &&
      al_is_pair(al_tail(base)))) {
    return true;
  } else {
    return xa_nt_err(al_cat("invalid base type ", al_format_sexp(base)));
  }
}

/// The field name: `val` by default, else one binder other than `p` and `_`.
[[nodiscard]] AlVal xa_nt_chk_field(auto rest) {
  if (al_is_null(rest)) {
    return al_sym("val");
  } else if (al_is_pair(rest) && al_is_null(al_tail(rest))) {
    const auto f = al_head(rest);
    if (al_truthy(xa_nt_valid_binder_p(f)) &&
      (!(al_equal(al_str(f), "_"))) &&
      (!(al_equal(al_string_downcase(al_str(f)), "p")))) {
      return f;
    } else {
      return xa_nt_err(al_cat("invalid field name ", al_format_sexp(f)));
    }
  } else {
    return xa_nt_err("expected (newtype Name BaseType [field-name])");
  }
}

/// Length slot expression of a vector type application (`(vec T N)`, `(vector T N)` or a packed `(f64-vec N)`), else nil.
[[nodiscard]] AlVal xa_nt_len_slot(auto t0) {
  const auto hn0 = xa_nt_head_name(t0);
  const auto hn = al_if((al_is_str(hn0) && (al_len(hn0) > int64_t{1}) && al_equal(al_at_c<0>(hn0), int64_t{33})), [&]() { return al_sub(hn0, int64_t{1}, al_len(hn0)); }, [&]() { return hn0; });
  if (al_is_null(hn)) {
    return nullptr;
  } else if (al_truthy(xa_str_in(hn, "vec", "vector")) && al_equal(xa_list_len(t0), int64_t{3})) {
    return al_nth(int64_t{2}, t0);
  } else if (al_truthy(xa_str_in(hn, "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec")) &&
    al_equal(xa_list_len(t0), int64_t{2})) {
    return al_nth(int64_t{1}, t0);
  } else {
    return nullptr;
  }
}

/// Explicit-stack walk rejecting any symbol inside a vector length expression that names a header parameter (message 17).
[[nodiscard]] AlVal xa_nt_chk_len_expr(auto stk, auto tps) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    if (al_is_sym(e) &&
      (!al_is_null(e)) &&
      al_truthy(al_member(al_string_downcase(al_str(e)), tps))) {
      return xa_nt_err(al_cat("length parameter ", al_cat(al_format_sexp(e), " is not supported in a newtype header")));
    } else if (al_is_pair(e)) {
      return xa_nt_chk_len_expr(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))), tps);
    } else {
      return xa_nt_chk_len_expr(al_tail(stk), tps);
    }
  }
}

/// Explicit-stack walk rejecting a header parameter used as a vector length anywhere in the base (message 17).
[[nodiscard]] AlVal xa_nt_chk_no_len_param(auto stk, auto tps) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto t0 = al_head(stk);
    const auto ls = xa_nt_len_slot(t0);
    [[maybe_unused]] const auto _l = al_if(al_is_null(ls), [&]() { return true; }, [&]() { return xa_nt_chk_len_expr(al_list(ls), tps); });
    if (al_is_pair(t0) && al_truthy(xa_asm_proper_list_p(t0))) {
      return xa_nt_chk_no_len_param(xa_rev_prepend(t0, al_tail(stk)), tps);
    } else {
      return xa_nt_chk_no_len_param(al_tail(stk), tps);
    }
  }
}

/// Lowercased names of a header's plain type parameters.
[[nodiscard]] AlVal xa_nt_hdr_tparams(auto hdr, auto acc) {
  if (al_is_null(al_is_pair(hdr))) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(hdr)) && al_is_null(xa_eff_token_name(al_head(hdr)))) {
    return xa_nt_hdr_tparams(al_tail(hdr), al_cons(al_string_downcase(al_str(al_head(hdr))), acc));
  } else {
    return xa_nt_hdr_tparams(al_tail(hdr), acc);
  }
}

/// Validates one declaration and returns its carrier `(struct Hdr (field (__xa_ntbase Base)))`.
[[nodiscard]] AlVal xa_nt_desugar_form(auto f) {
  if (al_is_null(al_and(
    xa_asm_proper_list_p(f),
    [&]() -> AlVal {
      return (al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f))));
    }
  ))) {
    return xa_nt_err("expected (newtype Name BaseType [field-name])");
  } else {
    const auto hdr = al_nth(int64_t{1}, f);
    const auto base = al_nth(int64_t{2}, f);
    [[maybe_unused]] const auto _h = xa_nt_chk_hdr(hdr);
    [[maybe_unused]] const auto _b = xa_nt_chk_base(base);
    const auto field = xa_nt_chk_field(al_tail(al_tail(al_tail(f))));
    [[maybe_unused]] const auto _l = al_if(al_is_pair(hdr), [&]() { return xa_nt_chk_no_len_param(al_list(base), xa_nt_hdr_tparams(al_tail(hdr), nullptr)); }, [&]() { return true; });
    return al_list(al_sym("struct"), hdr, al_list(field, al_list(al_sym("__xa_ntbase"), base)));
  }
}

/// Declaration arguments the internal-symbol checks read: a carrier's marker is removed, since a carrier is exactly
/// the desugared `newtype` it came from (writing it by hand declares the same newtype).
[[nodiscard]] AlVal xa_nt_decl_args(auto hn, auto args) {
  if (al_truthy(xa_str_in(hn, "struct", "defstruct")) &&
    al_truthy(xa_nt_carrier_p(al_cons(al_sym("struct"), args)))) {
    const auto sp = al_nth(int64_t{1}, args);
    return al_list(
      al_head(args),
      al_cons(al_head(sp), al_cons(al_nth(int64_t{1}, al_nth(int64_t{1}, sp)), al_tail(al_tail(sp))))
    );
  } else {
    return args;
  }
}

/// A unit's `(forms . privmap)` for the XAO compile paths (`.xme` privacy restored first), newtypes desugared.
[[nodiscard]] AlVal xa_nt_unit(auto forms0, auto xme_p) {
  const auto u = al_if(al_truthy(xme_p), [&]() { return xa_mod_xao_privmeta(forms0); }, [&]() { return al_cons(forms0, nullptr); });
  return al_cons(xa_nt_desugar_forms(al_head(u)), al_tail(u));
}

/// Raises message 9 for a newtype declaration reached in expression position.
[[nodiscard]] AlVal xa_nt_nested_err() {
  return xa_nt_err("a newtype declaration is only allowed at top level or directly inside a module");
}

/// True when a field type is the carrier marker `(__xa_ntbase Base)`.
[[nodiscard]] AlVal xa_nt_marker_p(auto t0) {
  return (al_is_pair(t0) &&
    al_is_sym(al_head(t0)) &&
    al_equal(al_str(al_head(t0)), "__xa_ntbase") &&
    al_is_pair(al_tail(t0)) &&
    al_is_null(al_tail(al_tail(t0))));
}

/// A field type with the carrier marker removed (`(__xa_ntbase B)` -> `B`).
[[nodiscard]] AlVal xa_nt_strip_marker(auto t0) {
  if (al_truthy(xa_nt_marker_p(t0))) {
    return al_nth(int64_t{1}, t0);
  } else {
    return t0;
  }
}

/// The single field spec of a carrier struct form, or nil when the form is not a newtype carrier.
[[nodiscard]] AlVal xa_nt_carrier_spec(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_truthy(xa_str_in(al_str(al_head(f)), "struct", "defstruct")) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_is_null(al_tail(al_tail(al_tail(f))))) {
    const auto sp = al_nth(int64_t{2}, f);
    if (al_is_pair(sp) &&
      al_is_sym(al_head(sp)) &&
      al_is_pair(al_tail(sp)) &&
      al_truthy(xa_nt_marker_p(al_nth(int64_t{1}, sp)))) {
      return sp;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when a top-level form is a newtype carrier struct.
[[nodiscard]] AlVal xa_nt_carrier_p(auto f) {
  return (!al_is_null(xa_nt_carrier_spec(f)));
}

/// Validates a carrier's base and field name like the declaration it stands for (its header may be
/// module-qualified by now); returns it.
[[nodiscard]] AlVal xa_nt_chk_carrier(auto f) {
  const auto sp = xa_nt_carrier_spec(f);
  [[maybe_unused]] const auto _b = xa_nt_chk_base(al_nth(int64_t{1}, al_nth(int64_t{1}, sp)));
  [[maybe_unused]] const auto _f = xa_nt_chk_field(al_list(al_head(sp)));
  return f;
}

/// The canonical seven-element record `(__xa_newtype_meta name ntparams tparams base field preds)` of a carrier.
[[nodiscard]] AlVal xa_nt_meta(auto f) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto sp = xa_nt_carrier_spec(f);
  const auto nstr = al_string_downcase(al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; })));
  const auto tps = al_if(al_is_pair(hdr), [&]() { return xa_nt_meta_tparams(al_tail(hdr), nullptr); }, [&]() { return nullptr; });
  const auto pred = al_if(al_is_pair(al_tail(al_tail(sp))), [&]() { return al_list(al_nth(int64_t{2}, sp)); }, [&]() { return nullptr; });
  return al_list(
    al_sym("__xa_newtype_meta"),
    nstr,
    xa_list_len(tps),
    tps,
    al_nth(int64_t{1}, al_nth(int64_t{1}, sp)),
    al_string_downcase(al_str(al_head(sp))),
    pred
  );
}

/// Lowercased parameter names of a header, effect parameters spelled with their `!`.
[[nodiscard]] AlVal xa_nt_meta_tparams(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    const auto en = xa_eff_token_name(al_head(ps));
    return xa_nt_meta_tparams(
      al_tail(ps),
      al_cons(al_if(al_is_str(en), [&]() { return al_cat("!", en); }, [&]() { return al_string_downcase(al_str(al_head(ps))); }), acc)
    );
  }
}

/// True when a form is a well-shaped seven-element newtype record.
[[nodiscard]] AlVal xa_nt_meta_form_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_str(al_head(f)), "__xa_newtype_meta") &&
    al_equal(xa_list_len(f), int64_t{7}) &&
    al_is_str(al_nth(int64_t{1}, f)) &&
    al_is_int(al_nth(int64_t{2}, f)));
}

/// Records every carrier and imported newtype record of `forms` under ` ?ntmeta:<n>` (the record tail).
[[nodiscard]] AlVal xa_nt_collect_metas(auto forms, auto tbl) {
  if (al_is_null(al_is_pair(forms))) {
    return tbl;
  } else {
    const auto f = al_head(forms);
    const auto m = [&]() -> AlVal {
      if (al_truthy(xa_nt_carrier_p(f))) {
        return xa_nt_meta(xa_nt_chk_carrier(f));
      } else if (al_truthy(xa_nt_meta_form_p(f))) {
        return f;
      } else {
        return nullptr;
      }
    }();
    return xa_nt_collect_metas(
      al_tail(forms),
      al_if(al_is_null(m), [&]() { return tbl; }, [&]() { return xa_sb_put(al_cat(" ?ntmeta:", al_nth(int64_t{1}, m)), al_tail(m), tbl); })
    );
  }
}

/// Newtype name an erased-base walk steps into from type `t0`, or nil when `t0` names no newtype.
[[nodiscard]] AlVal xa_nt_step_name(auto t0, auto tbl) {
  const auto s = [&]() -> AlVal {
    if (al_is_sym(t0) && (!al_is_null(t0))) {
      return al_string_downcase(al_str(t0));
    } else if (al_is_pair(t0) && al_is_sym(al_head(t0)) && (!al_is_null(al_head(t0)))) {
      return al_string_downcase(al_str(al_head(t0)));
    } else {
      return nullptr;
    }
  }();
  if (al_is_str(s) && (!(al_is_null(xa_sb_get_val(al_cat(" ?ntmeta:", s), tbl))))) {
    return s;
  } else {
    return nullptr;
  }
}

/// True when raw type `t0` mentions one of the header parameter names `tps`.
[[nodiscard]] AlVal xa_nt_mentions_p(auto stk, auto tps) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(al_member(al_string_downcase(al_str(al_head(stk))), tps))) {
    return true;
  } else if (al_is_pair(al_head(stk)) && al_truthy(xa_asm_proper_list_p(al_head(stk)))) {
    return xa_nt_mentions_p(xa_rev_prepend(al_head(stk), al_tail(stk)), tps);
  } else {
    return xa_nt_mentions_p(al_tail(stk), tps);
  }
}

/// Plain (non-effect) parameter names of a newtype record.
[[nodiscard]] AlVal xa_nt_plain_tps(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else if (al_is_str(al_head(tps)) &&
    (al_len(al_head(tps)) > int64_t{0}) &&
    al_equal(al_at_c<0>(al_head(tps)), int64_t{33})) {
    return xa_nt_plain_tps(al_tail(tps), acc);
  } else {
    return xa_nt_plain_tps(al_tail(tps), al_cons(al_head(tps), acc));
  }
}

/// Formats a cycle path `a -> b -> ... -> a` for message 16.
[[nodiscard]] AlVal xa_nt_fmt_path(auto path, auto acc) {
  if (al_is_null(path)) {
    return acc;
  } else {
    return xa_nt_fmt_path(
      al_tail(path),
      al_if(al_equal(acc, ""), [&]() { return al_head(path); }, [&]() { return al_cat(al_head(path), al_cat(" -> ", acc)); })
    );
  }
}

/// Follows a newtype chain from `n` to its erased raw base, rejecting cycles; a base naming a parameter is `any`.
[[nodiscard]] AlVal xa_nt_resolve_chain(auto n, auto tbl, auto seen) {
  if (al_truthy(al_member(n, seen))) {
    return xa_nt_err(al_cat("cyclic newtype definition ", xa_nt_fmt_path(al_cons(n, seen), "")));
  } else {
    const auto m = xa_sb_get_val(al_cat(" ?ntmeta:", n), tbl);
    const auto tps = al_nth(int64_t{2}, m);
    const auto base = al_nth(int64_t{3}, m);
    const auto nx = xa_nt_step_name(base, tbl);
    if (!al_is_null(nx)) {
      return xa_nt_resolve_chain_next(nx, base, tps, tbl, al_cons(n, seen));
    } else if (al_truthy(xa_nt_affine_raw_p(base))) {
      return base;
    } else if ((!al_is_null(tps)) &&
      al_truthy(xa_nt_mentions_p(al_list(base), xa_nt_plain_tps(tps, nullptr)))) {
      return al_sym("any");
    } else {
      return base;
    }
  }
}

/// Chain step of `xa-nt-resolve-chain`: the next newtype's erased base (cycles detected first); a step through a
/// parameter-mentioning application of a non-affine newtype erases to `any`.
[[nodiscard]] AlVal xa_nt_resolve_chain_next(auto nx, auto base, auto tps, auto tbl, auto seen) {
  const auto r = xa_nt_resolve_chain(nx, tbl, seen);
  if (al_truthy(xa_nt_affine_raw_p(r)) ||
    al_is_null(tps) ||
    al_is_null(xa_nt_mentions_p(al_list(base), xa_nt_plain_tps(tps, nullptr)))) {
    return r;
  } else {
    return al_sym("any");
  }
}

/// Representation class of an erased raw base: `"f"` for `f64`, `"i"` for `i64`, else `"o"`.
[[nodiscard]] AlVal xa_nt_code_rk(auto raw) {
  const auto s = al_if((al_is_sym(raw) && (!al_is_null(raw))), [&]() { return al_string_downcase(al_str(raw)); }, [&]() { return ""; });
  if (al_truthy(xa_str_in(s, "f64", "float"))) {
    return "f";
  } else if (al_truthy(xa_str_in(s, "i64", "fixnum"))) {
    return "i";
  } else {
    return "o";
  }
}

/// True when an erased raw base is an FBIP unique form (`!vec`, `(!vec i64)`), making the newtype affine.
[[nodiscard]] AlVal xa_nt_affine_raw_p(auto raw) {
  const auto h = [&]() -> AlVal {
    if (al_is_sym(raw)) {
      return raw;
    } else if (al_is_pair(raw)) {
      return al_head(raw);
    } else {
      return nullptr;
    }
  }();
  return (al_is_sym(h) &&
    (!al_is_null(h)) &&
    (al_len(al_str(h)) > int64_t{1}) &&
    al_equal(al_at_c<0>(al_str(h)), int64_t{33}));
}

/// Seeds ` ?ntrep:<n>` = `(raw rk affine-p)` for every newtype name in `names`.
[[nodiscard]] AlVal xa_nt_seed_reps(auto names, auto tbl) {
  if (al_is_null(names)) {
    return tbl;
  } else {
    const auto raw = xa_nt_resolve_chain(al_head(names), tbl, nullptr);
    return xa_nt_seed_reps(
      al_tail(names),
      xa_sb_put(
        al_cat(" ?ntrep:", al_head(names)),
        al_list(raw, xa_nt_code_rk(raw), xa_nt_affine_raw_p(raw)),
        tbl
      )
    );
  }
}

/// Newtype names declared or imported by `forms`.
[[nodiscard]] AlVal xa_nt_names(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xa_nt_names(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_truthy(xa_nt_carrier_p(f))) {
          return al_cons(al_nth(int64_t{1}, xa_nt_meta(f)), acc);
        } else if (al_truthy(xa_nt_meta_form_p(f))) {
          return al_cons(al_nth(int64_t{1}, f), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collects every local carrier and imported record of `forms` into the newtype tables of `tbl` (fast no-op).
[[nodiscard]] AlVal xa_nt_collect_bases(auto forms, auto tbl) {
  const auto names = xa_nt_names(forms, nullptr);
  if (al_is_null(names)) {
    return tbl;
  } else {
    const auto t1 = xa_sb_put(" ?nt", true, xa_nt_collect_metas(forms, tbl));
    return xa_nt_seed_reps(names, t1);
  }
}

/// Header, newtype and body collection in one call, the shared entry of the macro and interface front ends.
[[nodiscard]] AlVal xa_nt_collect_all(auto forms, auto stbl, auto alltp) {
  return xa_nt_collect_bodies(
    forms,
    xa_nt_collect_bases(forms, xa_mac_collect_hdrs(forms, stbl, alltp))
  );
}

/// Struct and ADT body collection over forms whose `!N` / `&N` / affine field types are rewritten first, so a field
/// type naming an affine newtype normalizes like its wrapper (and `!UserId` raises message 14).
[[nodiscard]] AlVal xa_nt_collect_bodies(auto forms, auto tbl) {
  return xa_mac_collect_bodies(xa_nt_rw_forms(forms, tbl), tbl);
}

/// Unwraps a module-flattened `(__xa_mod_top owner form)` to its form.
[[nodiscard]] AlVal xa_nt_unwrap_top(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_str(al_head(f)), "__xa_mod_top") &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f)))) {
    return al_nth(int64_t{2}, f);
  } else {
    return f;
  }
}

/// Newtype record forms of an expanded form list (module wrappers unwrapped).
[[nodiscard]] AlVal xa_nt_meta_forms(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else {
    const auto f = xa_nt_unwrap_top(al_head(forms));
    return xa_nt_meta_forms(
      al_tail(forms),
      al_if(al_truthy(xa_nt_meta_form_p(f)), [&]() { return al_cons(f, acc); }, [&]() { return acc; })
    );
  }
}

/// Registers each record's one-field struct view under ` ?typmeta:<n>` (variance, kinds, effect parameters).
[[nodiscard]] AlVal xa_nt_seed_typmeta(auto ms, auto st) {
  if (al_is_null(ms)) {
    return st;
  } else {
    const auto m = al_head(ms);
    const auto ntp = al_nth(int64_t{2}, m);
    const auto tps = al_nth(int64_t{3}, m);
    const auto st1 = xa_sb_put(
      al_cat(" ?typmeta:", al_nth(int64_t{1}, m)),
      al_list(ntp, tps, al_list(al_nth(int64_t{4}, m)), nullptr),
      st
    );
    const auto st2 = al_if(((ntp > int64_t{0}) || (!(al_is_null(al_nth(int64_t{6}, m))))), [&]() { return xa_sb_put(" ?has_gen", true, st1); }, [&]() { return st1; });
    const auto oldall = xa_sb_get_val(" ?all_tparams", st2);
    const auto st3 = [&]() -> AlVal {
      if (al_is_null(tps)) {
        return st2;
      } else {
        return xa_sb_put(
          " ?all_tparams",
          xa_str_list_to_avl(xa_nt_plain_tps(tps, nullptr), oldall),
          st2
        );
      }
    }();
    return xa_nt_seed_typmeta(al_tail(ms), st3);
  }
}

/// Scan pre-pass seeding of stypes from the expanded forms' newtype records (fast no-op without a record or an imported
/// newtype). A definition sharing its name with a generated helper of a local or imported newtype is rejected first,
/// and the imported names stay in ` ?nt_names`, so erasure rewrites their helper calls in a unit with local newtypes too.
[[nodiscard]] AlVal xa_nt_scan_seed(auto forms, auto mod) {
  const auto ms = xa_nt_meta_forms(forms, nullptr);
  const auto tt = xa_cmod_typtbl(mod);
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  const auto imp = xa_nt_imported_names(st, ms);
  if (al_is_null(ms) && al_is_null(imp)) {
    return mod;
  } else if (al_is_null(ms)) {
    [[maybe_unused]] const auto _hr = xa_nt_chk_helper_redefs(
      forms,
      st,
      nullptr,
      nullptr,
      xa_nt_helper_seed(imp, st, nullptr),
      nullptr,
      nullptr
    );
    return mod;
  } else {
    const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
    const auto st1 = xa_nt_collect_bases(ms, st);
    [[maybe_unused]] const auto _hr = xa_nt_chk_helper_redefs(
      forms,
      st1,
      nullptr,
      nullptr,
      xa_nt_helper_seed(imp, st1, nullptr),
      nullptr,
      nullptr
    );
    const auto st2 = xa_sb_put(
      " ?nt_names",
      xa_append_fast(xa_nt_names(ms, nullptr), imp),
      xa_nt_seed_typmeta(ms, st1)
    );
    return xa_cmod_set_typtbl(mod, al_list(ft, st2));
  }
}

/// Newtype names stypes `st` already records (the sibling and imported newtypes the interface pass of a separately
/// compiled unit seeds) that no record of `ms` declares again, so a re-scan never reserves a local newtype's own helpers.
[[nodiscard]] AlVal xa_nt_imported_names(auto st, auto ms) {
  const auto ns = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?nt_names", st); });
  if (al_is_null(al_is_pair(ns))) {
    return nullptr;
  } else {
    return xa_nt_drop_names(ns, xa_nt_names(ms, nullptr), nullptr);
  }
}

/// Names of `ns` that are not members of `local`, in order.
[[nodiscard]] AlVal xa_nt_drop_names(auto ns, auto local, auto acc) {
  if (al_is_null(al_is_pair(ns))) {
    return al_reverse(acc);
  } else if (al_truthy(al_member(al_head(ns), local))) {
    return xa_nt_drop_names(al_tail(ns), local, acc);
  } else {
    return xa_nt_drop_names(al_tail(ns), local, al_cons(al_head(ns), acc));
  }
}

/// Helper map `name -> newtype` of the imported newtypes `ns`: their helpers are as reserved in the unit as local ones.
[[nodiscard]] AlVal xa_nt_helper_seed(auto ns, auto st, auto hm) {
  if (al_is_null(ns)) {
    return hm;
  } else {
    return xa_nt_helper_seed(
      al_tail(ns),
      st,
      xa_air_l_scc_store_eff(xa_nt_helper_names(al_head(ns), st), al_head(ns), hm)
    );
  }
}

/// Generated helper names of newtype `n` in emission order: `make-<n>`, `<n>-p` (not for an affine newtype),
/// `<n>-<field>` and `<n>-with-<field>`, the names `xa-nt-expand-decl` defines and `xa-nte-add-helpers` erases.
[[nodiscard]] AlVal xa_nt_helper_names(auto n, auto st) {
  const auto m = xa_sb_get_val(al_cat(" ?ntmeta:", n), st);
  const auto rep = xa_nt_rep(n, st);
  const auto fld = al_nth(int64_t{4}, m);
  const auto mp = xa_split_mod_prefix(n);
  const auto tl = al_list(al_cat(n, al_cat("-", fld)), al_cat(n, al_cat("-with-", fld)));
  const auto mk = al_cat(al_head(mp), al_cat("make-", al_tail(mp)));
  if (al_is_pair(rep) && al_truthy(al_nth(int64_t{2}, rep))) {
    return al_cons(mk, tl);
  } else {
    return al_cons(mk, al_cons(al_cat(n, "-p"), tl));
  }
}

/// Lowercased name of an expanded top-level `defun` / `defun-local` (module wrapper removed), or nil.
[[nodiscard]] AlVal xa_nt_defun_name(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_truthy(xa_str_in(al_str(al_head(f)), "defun", "defun-local")) &&
    al_is_pair(al_tail(f))) {
    const auto h = xa_def_hdr_name(al_nth(int64_t{1}, f));
    if (al_is_sym(h) && (!al_is_null(h))) {
      return al_string_downcase(al_str(h));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Rejects a unit in which a generated newtype helper shares its name with any other definition (a user `def`, or a
/// struct, ADT or other newtype helper): the checkers would type its calls with that definition while erasure rewrites
/// them to the helper's guard identity. The helpers of a local record directly follow it (`pend`: the names still
/// expected, of newtype `own`); `hm` maps each generated name to its newtype (seeded with the imported newtypes') and
/// `defs` lists every other name, newest first, so the first clashing definition in source order is the one reported
/// (as `alien-eval` reports it). The embedded stdlib block (`instd`) is skipped: a helper may shadow a stdlib name.
[[nodiscard]] AlVal xa_nt_chk_helper_redefs(auto forms, auto st, auto pend, auto own, auto hm, auto defs, auto instd) {
  if (al_is_null(al_is_pair(forms))) {
    if (al_is_null(hm)) {
      return true;
    } else {
      return xa_nt_chk_helper_hits(al_reverse(defs), hm);
    }
  } else {
    const auto f = xa_nt_unwrap_top(al_head(forms));
    const auto dn = al_if(al_truthy(instd), [&]() { return nullptr; }, [&]() { return xa_nt_defun_name(f); });
    if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_std_begin"))) {
      return xa_nt_chk_helper_redefs(al_tail(forms), st, nullptr, nullptr, hm, defs, true);
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_std_end"))) {
      return xa_nt_chk_helper_redefs(al_tail(forms), st, nullptr, nullptr, hm, defs, nullptr);
    } else if (al_truthy(instd)) {
      return xa_nt_chk_helper_redefs(al_tail(forms), st, nullptr, nullptr, hm, defs, true);
    } else if (al_truthy(xa_nt_meta_form_p(f))) {
      return xa_nt_chk_helper_redefs(
        al_tail(forms),
        st,
        xa_nt_helper_names(al_nth(int64_t{1}, f), st),
        al_nth(int64_t{1}, f),
        hm,
        defs,
        nullptr
      );
    } else if (al_is_str(dn) && al_is_pair(pend) && al_equal(dn, al_head(pend))) {
      if (al_truthy(xa_sb_has_p(dn, hm))) {
        return xa_nt_helper_clash(dn, own);
      } else {
        return xa_nt_chk_helper_redefs(
          al_tail(forms),
          st,
          al_tail(pend),
          own,
          xa_sb_put(dn, own, hm),
          defs,
          nullptr
        );
      }
    } else if (al_is_str(dn)) {
      return xa_nt_chk_helper_redefs(
        al_tail(forms),
        st,
        nullptr,
        nullptr,
        hm,
        al_cons(dn, defs),
        nullptr
      );
    } else {
      return xa_nt_chk_helper_redefs(al_tail(forms), st, nullptr, nullptr, hm, defs, nullptr);
    }
  }
}

/// Final step of `xa-nt-chk-helper-redefs`: the first name of `ds` (source order) that is a generated helper raises.
[[nodiscard]] AlVal xa_nt_chk_helper_hits(auto ds, auto hm) {
  if (al_is_null(ds)) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_head(ds), hm))) {
    return xa_nt_helper_clash(al_head(ds), xa_sb_get_val(al_head(ds), hm));
  } else {
    return xa_nt_chk_helper_hits(al_tail(ds), hm);
  }
}

/// Raises the helper collision diagnostic for generated name `h` of newtype `n`.
[[nodiscard]] AlVal xa_nt_helper_clash(auto h, auto n) {
  return xa_nt_err(al_cat("helper ", al_cat(h, al_cat(" of newtype ", al_cat(n, al_cat(" collides with another definition of ", al_cat(h, " in this unit")))))));
}

/// Number of generated helper defuns following a newtype record (three for an affine newtype, which has no `-p`).
[[nodiscard]] AlVal xa_nt_genfn_count(auto f, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto rep = xa_nt_rep(
    al_nth(int64_t{1}, f),
    al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); })
  );
  if (al_is_pair(rep) && al_truthy(al_nth(int64_t{2}, rep))) {
    return int64_t{3};
  } else {
    return int64_t{4};
  }
}

/// ` ?ntrep:<n>` record of a newtype name, or nil.
[[nodiscard]] AlVal xa_nt_rep(auto n, auto tbl) {
  if (al_is_null(tbl) || al_is_null(al_is_str(n))) {
    return nullptr;
  } else {
    return xa_sb_get_val(al_cat(" ?ntrep:", n), tbl);
  }
}

/// Representation test of the erased base on variable `v`: the AIR entry guard for primitives, the declared
/// predicate for a struct or ADT base, `t` when the base erases to `any`.
[[nodiscard]] AlVal xa_nt_rep_test(auto v, auto raw, [[maybe_unused]] auto tbl) {
  const auto code = xa_norm_type_in(raw, nullptr, nullptr, nullptr, nullptr);
  const auto pg = [&]() -> AlVal {
    if (al_equal(code, int64_t{1}) || al_equal(code, "i64")) {
      return al_list(al_sym("__xa_b_fixnump"), v);
    } else if (al_is_str(code)) {
      return xa_air_l_cmod_prim_guard_expr(v, code);
    } else {
      return nullptr;
    }
  }();
  if (!al_is_null(pg)) {
    return pg;
  } else if (al_is_str(code) && al_truthy(xa_typ_is_struct_p(code))) {
    return al_list(al_sym(al_cat(al_sub(code, int64_t{7}, al_len(code)), "-p")), v);
  } else {
    return true;
  }
}

/// Raw struct slot read `(refop __xa_sv idx)`, wrapped back into the nominal type when field spec `sp` of a raw
/// struct names a newtype, so accessors, updaters and `match` projections agree with the nominal field type.
[[nodiscard]] AlVal xa_nt_raw_read(auto refop, auto idx, auto sp, auto stbl) {
  const auto rd = al_list(refop, al_sym("__xa_sv"), idx);
  const auto ft = al_if((al_is_pair(sp) && al_is_pair(al_tail(sp))), [&]() { return al_nth(int64_t{1}, sp); }, [&]() { return nullptr; });
  if (al_is_sym(refop) &&
    al_truthy(xa_str_in(al_str(refop), "__xa_raw_f64_ref", "__xa_raw_i64_ref")) &&
    (!al_is_null(ft)) &&
    (!(al_is_null(xa_nt_step_name(ft, stbl))))) {
    return al_list(al_sym("__xa_ntwrap"), al_list(al_sym("quote"), ft), rd);
  } else {
    return rd;
  }
}

/// Generic header parameters as `(Name a ...)` symbols for helper headers, or nil for a plain header.
[[nodiscard]] AlVal xa_nt_tpsyms(auto hdr) {
  if (al_is_pair(hdr)) {
    return al_tail(hdr);
  } else {
    return nullptr;
  }
}

/// Constructor `make-<n>`: wraps its (possibly refined) parameter into the nominal type with a cast.
[[nodiscard]] AlVal xa_nt_mk_fn(auto nstr, auto hdr, auto sp) {
  const auto mp = xa_split_mod_prefix(nstr);
  const auto mksym = al_sym(al_cat(al_head(mp), al_cat("make-", al_tail(mp))));
  const auto par = xa_ref_mk_param(
    al_list(
      al_head(sp),
      al_nth(int64_t{1}, al_nth(int64_t{1}, sp)),
      xa_nth_safe(int64_t{2}, sp)
    )
  );
  return xa_mac_gen_defun(
    mksym,
    xa_nt_tpsyms(hdr),
    al_list(xa_nt_strip_nil(par)),
    hdr,
    al_list(al_sym("__xa_ntwrap"), al_list(al_sym("quote"), hdr), al_head(sp))
  );
}

/// Drops a trailing nil predicate slot from a three-element parameter spec.
[[nodiscard]] AlVal xa_nt_strip_nil(auto par) {
  if (al_is_pair(par) &&
    al_equal(xa_list_len(par), int64_t{3}) &&
    al_is_null(al_nth(int64_t{2}, par))) {
    return al_list(al_head(par), al_nth(int64_t{1}, par));
  } else {
    return par;
  }
}

/// Accessor `<n>-<field>`: unwraps to the base, ensuring a refinement on `result`.
[[nodiscard]] AlVal xa_nt_acc_fn(auto nstr, auto hdr, auto sp) {
  const auto fstr = al_string_downcase(al_str(al_head(sp)));
  const auto accsym = al_sym(al_cat(nstr, al_cat("-", fstr)));
  const auto base = al_nth(int64_t{1}, al_nth(int64_t{1}, sp));
  const auto fsp = al_if(al_is_pair(al_tail(al_tail(sp))), [&]() { return al_list(al_head(sp), base, al_nth(int64_t{2}, sp)); }, [&]() { return al_list(al_head(sp), base); });
  return xa_mac_gen_defun_pure(
    accsym,
    xa_nt_tpsyms(hdr),
    al_list(al_list(al_sym("__xa_sv"), hdr)),
    xa_ref_acc_ret(fsp),
    al_list(al_sym("__xa_ntunwrap"), al_list(al_sym("quote"), base), al_sym("__xa_sv"))
  );
}

/// Updater `<n>-with-<field>`: rewraps the replacement value, checking its refinement like the constructor.
[[nodiscard]] AlVal xa_nt_with_fn(auto nstr, auto hdr, auto sp) {
  const auto fstr = al_string_downcase(al_str(al_head(sp)));
  const auto updsym = al_sym(al_cat(nstr, al_cat("-with-", fstr)));
  const auto base = al_nth(int64_t{1}, al_nth(int64_t{1}, sp));
  const auto fsp = al_if(al_is_pair(al_tail(al_tail(sp))), [&]() { return al_list(al_head(sp), base, al_nth(int64_t{2}, sp)); }, [&]() { return al_list(al_head(sp), base); });
  return xa_mac_gen_defun(
    updsym,
    xa_nt_tpsyms(hdr),
    al_list(al_list(al_sym("__xa_sv"), hdr), xa_ref_upd_param(fsp, al_sym("__xa_snv"))),
    hdr,
    al_list(al_sym("__xa_ntwrap"), al_list(al_sym("quote"), hdr), al_sym("__xa_snv"))
  );
}

/// Predicate `<n>-p`: the representation test of the erased base only, never the refinement.
[[nodiscard]] AlVal xa_nt_pred_fn(auto nstr, auto raw, auto tbl) {
  return al_list(
    al_sym("defun"),
    al_sym(al_cat(nstr, "-p")),
    al_list(al_sym("v")),
    al_sym("->"),
    al_sym("bool"),
    xa_nt_rep_test(al_sym("v"), raw, tbl)
  );
}

/// Expands one carrier into its record and helpers, consed onto `acc` in expansion order (affine: no `-p`).
[[nodiscard]] AlVal xa_nt_expand_decl(auto form, auto stbl, auto acc) {
  const auto hdr = al_nth(int64_t{1}, form);
  const auto sp = xa_nt_carrier_spec(form);
  const auto meta = xa_nt_meta(form);
  const auto nstr = al_nth(int64_t{1}, meta);
  const auto rep = xa_nt_rep(nstr, stbl);
  const auto raw = al_if(al_is_null(rep), [&]() { return al_sym("any"); }, [&]() { return al_head(rep); });
  const auto a1 = al_cons(xa_nt_rw_expr(xa_nt_mk_fn(nstr, hdr, sp), stbl), al_cons(meta, acc));
  const auto a2 = al_if((al_is_pair(rep) && al_truthy(al_nth(int64_t{2}, rep))), [&]() { return a1; }, [&]() { return al_cons(xa_nt_pred_fn(nstr, raw, stbl), a1); });
  return al_cons(xa_nt_rw_expr(xa_nt_with_fn(nstr, hdr, sp), stbl), al_cons(xa_nt_rw_expr(xa_nt_acc_fn(nstr, hdr, sp), stbl), a2));
}

/// Nominal code `"nt:<n>:<rk>"` of a declared newtype name, or nil when `s` names none in `tbl`.
[[nodiscard]] AlVal xa_nt_code(auto s, auto tbl) {
  const auto rep = xa_nt_rep(s, tbl);
  if (al_is_null(rep)) {
    return nullptr;
  } else {
    return al_cat("nt:", al_cat(s, al_cat(":", al_nth(int64_t{1}, rep))));
  }
}

/// Nominal code of a raw type head (symbol or application), or nil.
[[nodiscard]] AlVal xa_nt_code_of_raw(auto typ, auto tbl) {
  if (al_is_null(tbl)) {
    return nullptr;
  } else if (al_is_null(xa_sb_has_p(" ?nt", tbl))) {
    return nullptr;
  } else if (al_is_sym(typ) && (!al_is_null(typ))) {
    return xa_nt_code(al_string_downcase(al_str(typ)), tbl);
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ)) && (!al_is_null(al_head(typ)))) {
    return xa_nt_code(al_string_downcase(al_str(al_head(typ))), tbl);
  } else {
    return nullptr;
  }
}

/// Code a newtype-headed raw type normalizes to: the nominal code, or the erased base once the module is erased.
[[nodiscard]] AlVal xa_nt_norm_code(auto typ, auto tbl) {
  if (al_truthy(xa_sb_has_p(" ?nt_erased", tbl))) {
    return xa_nte_name_code(
      al_string_downcase(al_str(al_if(al_is_pair(typ), [&]() { return al_head(typ); }, [&]() { return typ; }))),
      tbl
    );
  } else {
    return xa_nt_code_of_raw(typ, tbl);
  }
}

/// True for a nominal newtype code string.
[[nodiscard]] AlVal xa_nt_code_p(auto c) {
  return (al_is_str(c) && (al_len(c) > int64_t{5}) && al_string_eq_at(c, int64_t{0}, "nt:"));
}

/// Newtype name inside a nominal code.
[[nodiscard]] AlVal xa_nt_code_name(auto c) {
  const auto e = (al_len(c) - int64_t{2});
  return al_sub(c, int64_t{3}, e);
}

/// Representation class letter of a nominal code.
[[nodiscard]] AlVal xa_nt_code_cls(auto c) {
  return al_sub(c, (al_len(c) - int64_t{1}), al_len(c));
}

/// True for the two internal casts.
[[nodiscard]] AlVal xa_nt_cast_head_p(auto hn) {
  return (al_equal(hn, "__xa_ntwrap") || al_equal(hn, "__xa_ntunwrap"));
}

/// Raw type quoted in a cast's first argument.
[[nodiscard]] AlVal xa_nt_cast_type(auto args) {
  const auto a = al_head(args);
  if (al_is_pair(a) && al_is_sym(al_head(a)) && al_equal(al_str(al_head(a)), "quote")) {
    return al_nth(int64_t{1}, a);
  } else {
    return a;
  }
}

/// Nominal (or base) code a cast evaluates to, normalized through stypes `st` in the scope of the enclosing generated
/// helper `fn`: its own header parameters erase to `any` even where a declared nullary type shares one's name.
[[nodiscard]] AlVal xa_nt_cast_code(auto args, auto st, auto fn) {
  const auto tps = xa_nt_fn_plain_tps(fn, st);
  return xa_norm_type_in(
    xa_nt_cast_type(args),
    st,
    true,
    al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xa_str_list_to_avl(tps, nullptr); }),
    true
  );
}

/// Plain (non-effect) explicit header parameters of function `fn` (` ?gfntp:<fn>`), or nil.
[[nodiscard]] AlVal xa_nt_fn_plain_tps(auto fn, auto st) {
  if (al_is_null(st) || al_is_null(al_is_str(fn))) {
    return nullptr;
  } else {
    return xa_nt_plain_tps(xa_sb_get_val(al_cat(" ?gfntp:", fn), st), nullptr);
  }
}

/// Canonical disjointness class of a mono code: `"*"` overlaps every class (a nullable `"opt:..."` code included, as it
/// holds `nil` and its base); the generic checker's `"tuple"` is a `vec`, and a singleton symbol keeps its own class,
/// which `sym` contains (`xa-nt-cls-overlap-p`).
[[nodiscard]] AlVal xa_nt_code_cls_of(auto c) {
  if (al_equal(c, int64_t{1})) {
    return "i";
  } else if (al_equal(c, int64_t{0}) || al_is_null(al_is_str(c))) {
    return "*";
  } else if (al_equal(c, "f64")) {
    return "f";
  } else if (al_truthy(xa_str_in(c, "int", "num", "number")) || al_truthy(xa_typ_is_opt_p(c))) {
    return "*";
  } else if (al_truthy(xa_str_in(c, "sym", "bool"))) {
    return "sym";
  } else if (al_truthy(xa_str_in(c, "list", "pair"))) {
    return "pair";
  } else if (al_truthy(xa_str_in(c, "vec", "pvec", "tuple")) ||
    al_truthy(xa_typ_is_struct_p(c)) ||
    al_string_eq_at(c, int64_t{0}, "tup:") ||
    al_string_eq_at(c, int64_t{0}, "vecn:")) {
    return "vec";
  } else if (al_truthy(xa_typ_rec_code_p(c))) {
    return "map";
  } else {
    return c;
  }
}

/// Disjointness class of one mono member, reading a nominal code through its erased base.
[[nodiscard]] AlVal xa_nt_member_cls(auto c, auto st) {
  if (al_truthy(xa_nt_code_p(c))) {
    const auto rep = xa_nt_rep(xa_nt_code_name(c), st);
    if (al_is_null(rep)) {
      return "*";
    } else {
      return xa_nt_code_cls_of(xa_norm_type_in(al_head(rep), nullptr, nullptr, nullptr, nullptr));
    }
  } else {
    return xa_nt_code_cls_of(c);
  }
}

/// Members of a mono code (flattening `(or ...)` and `(opt ...)`, adding `"nil"` for nullable forms).
[[nodiscard]] AlVal xa_nt_members(auto c) {
  if (al_is_pair(c) && (al_eq(al_head(c), al_sym("or")) || al_eq(al_head(c), al_sym("or-inf")))) {
    return al_tail(c);
  } else if (al_is_pair(c) && al_eq(al_head(c), al_sym("opt"))) {
    return al_cons("nil", xa_nt_members_inner(al_tail(c)));
  } else if (al_truthy(xa_typ_is_opt_p(c))) {
    return al_list("nil", xa_typ_opt_inner(c));
  } else {
    return al_list(c);
  }
}

/// Members of the inner code of a nullable descriptor.
[[nodiscard]] AlVal xa_nt_members_inner(auto c) {
  if (al_is_pair(c) && (al_eq(al_head(c), al_sym("or")) || al_eq(al_head(c), al_sym("or-inf")))) {
    return al_tail(c);
  } else {
    return al_list(c);
  }
}

/// First member of `ms` (other than nominal code `self`) whose class overlaps class `cls`, or nil.
[[nodiscard]] AlVal xa_nt_overlap(auto ms, auto self, auto cls, auto st) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_equal(al_head(ms), self)) {
    return xa_nt_overlap(al_tail(ms), self, cls, st);
  } else if (al_equal(al_head(ms), "nil")) {
    if (al_truthy(xa_str_in(cls, "sym", "pair", "*"))) {
      return "nil";
    } else {
      return xa_nt_overlap(al_tail(ms), self, cls, st);
    }
  } else {
    const auto mc = xa_nt_member_cls(al_head(ms), st);
    if (al_truthy(xa_nt_cls_overlap_p(mc, cls))) {
      return al_head(ms);
    } else {
      return xa_nt_overlap(al_tail(ms), self, cls, st);
    }
  }
}

/// True when disjointness classes `a` and `b` overlap: equal, either `"*"`, or `sym` beside a singleton symbol.
[[nodiscard]] AlVal xa_nt_cls_overlap_p(auto a, auto b) {
  return al_or(
    al_equal(a, "*"),
    [&]() -> AlVal {
      return al_or(
        al_equal(b, "*"),
        [&]() -> AlVal {
          return al_or(
            al_equal(a, b),
            [&]() -> AlVal {
              return al_or(
                al_and(al_equal(a, "sym"), [&]() -> AlVal { return xa_sym_lit_p(b); }),
                [&]() -> AlVal {
                  return al_and(al_equal(b, "sym"), [&]() -> AlVal { return xa_sym_lit_p(a); });
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Message 11 check for `(<n>-p e)` given the argument's static code; returns t when admissible. A predicate that is
/// `t` (`xa-mty-nt-test-all-p`: a record, tuple, length-indexed vector, `bool`, nullable, union or parametric base)
/// tells nothing apart, so it overlaps every class and is admitted only against the newtype itself, like `(: x N)`.
[[nodiscard]] AlVal xa_nt_chk_pred_call(auto n, auto targ, auto st) {
  const auto self = xa_nt_code(n, st);
  const auto cls = al_if(al_truthy(xa_mty_nt_test_all_p(xa_nte_name_code(n, st))), [&]() { return "*"; }, [&]() { return xa_nt_member_cls(self, st); });
  const auto bad = al_if(al_equal(targ, int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_nt_overlap(xa_nt_members(targ), self, cls, st); });
  if (al_is_null(bad)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(n, al_cat("-p cannot distinguish ", al_cat(n, al_cat(" from ", al_cat(xa_typ_name(xa_nt_disp(bad)), "; newtypes are erased to their base representation, so test a tagged data type instead"))))))));
  }
}

/// Displayable code: a nominal code prints as its newtype name.
[[nodiscard]] AlVal xa_nt_disp(auto c) {
  if (al_truthy(xa_nt_code_p(c))) {
    return xa_nt_code_name(c);
  } else {
    return c;
  }
}

/// Newtype name when `hn` is a `<n>-p` predicate of a non-affine newtype in `st`, else nil.
[[nodiscard]] AlVal xa_nt_pred_name(auto hn, auto st) {
  if (al_is_str(hn) &&
    (al_len(hn) > int64_t{2}) &&
    al_string_eq_at(hn, (al_len(hn) - int64_t{2}), "-p") &&
    al_truthy(xa_sb_has_p(" ?nt", st))) {
    const auto n = al_sub(hn, int64_t{0}, (al_len(hn) - int64_t{2}));
    const auto rep = xa_nt_rep(n, st);
    if (al_is_pair(rep) && al_is_null(al_nth(int64_t{2}, rep))) {
      return n;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Message 12: a newtype predicate used as a first-class value.
[[nodiscard]] AlVal xa_nt_chk_pred_value(auto hn, auto st) {
  const auto n = xa_nt_pred_name(hn, st);
  if (al_is_null(n)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: newtype predicate ", al_cat(hn, " cannot be used as a value; its answer depends on the static type of its argument"))));
  }
}

/// True when a mono code mentions a nominal newtype code anywhere.
[[nodiscard]] AlVal xa_nt_code_has_nt_p(auto c) {
  if (al_truthy(xa_nt_code_p(c))) {
    return true;
  } else if (al_truthy(xa_typ_is_opt_p(c))) {
    return xa_nt_code_has_nt_p(xa_typ_opt_inner(c));
  } else if (al_is_pair(c)) {
    return xa_nt_list_has_nt_p(al_tail(c));
  } else {
    return nullptr;
  }
}

/// List form of `xa-nt-code-has-nt-p`.
[[nodiscard]] AlVal xa_nt_list_has_nt_p(auto xs) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_nt_code_has_nt_p(xs);
  } else if (al_truthy(xa_nt_code_has_nt_p(al_head(xs)))) {
    return true;
  } else {
    return xa_nt_list_has_nt_p(al_tail(xs));
  }
}

/// True when every member code is a known identity (no `any`, unknown or error member).
[[nodiscard]] AlVal xa_nt_all_known_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_equal(al_head(ms), "nil") || al_truthy(xa_nt_known_p(al_head(ms)))) {
    return xa_nt_all_known_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// True when member code `a` matches any code in `m2` (treating `sym` and singleton `"sym:<name>"` as overlapping).
[[nodiscard]] AlVal xa_nt_member_in_p(auto a, auto m2) {
  if (al_is_null(m2)) {
    return nullptr;
  } else if (al_equal(a, al_head(m2)) || al_truthy(xa_sym_mono_compat_p(a, al_head(m2)))) {
    return true;
  } else {
    return xa_nt_member_in_p(a, al_tail(m2));
  }
}

/// True when the member lists share a member.
[[nodiscard]] AlVal xa_nt_common_p(auto m1, auto m2) {
  if (al_is_null(m1)) {
    return nullptr;
  } else if (al_truthy(xa_nt_member_in_p(al_head(m1), m2))) {
    return true;
  } else {
    return xa_nt_common_p(al_tail(m1), m2);
  }
}

/// Display name of a mono code for messages 13 and 19: nominal codes print as their newtype name.
[[nodiscard]] AlVal xa_nt_code_disp(auto c) {
  const auto n = xa_nt_ident(c);
  if ((!al_is_null(n)) && al_equal(n, c)) {
    return xa_nt_code_name(n);
  } else if (al_is_pair(c) && (al_eq(al_head(c), al_sym("or")) || al_eq(al_head(c), al_sym("or-inf")))) {
    return al_cat("(or", al_cat(xa_nt_disp_list(al_tail(c), ""), ")"));
  } else {
    return xa_typ_name(xa_nt_disp(c));
  }
}

/// Space-prefixed display names of member codes.
[[nodiscard]] AlVal xa_nt_disp_list(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xa_nt_disp_list(al_tail(ms), al_cat(acc, al_cat(" ", xa_nt_code_disp(al_head(ms)))));
  }
}

/// The one nominal identity of a mono code (a bare `nt:` code or its nullable form), else nil.
[[nodiscard]] AlVal xa_nt_ident(auto c) {
  if (al_truthy(xa_nt_code_p(c))) {
    return c;
  } else if (al_truthy(xa_typ_is_opt_p(c)) && al_truthy(xa_nt_code_p(xa_typ_opt_inner(c)))) {
    return xa_typ_opt_inner(c);
  } else if (al_is_pair(c) && al_eq(al_head(c), al_sym("opt"))) {
    return xa_nt_ident(al_tail(c));
  } else {
    return nullptr;
  }
}

/// True when `c` is a known nominal identity (a newtype, struct, ADT or concrete base) other than `any`.
[[nodiscard]] AlVal xa_nt_known_p(auto c) {
  return ((!(al_equal(c, int64_t{0}))) &&
    (al_is_str(c) || al_equal(c, int64_t{1})) &&
    (!(al_truthy(xa_str_in(c, "nil", "__err__")))));
}

/// Message 13 for an equality builtin between two fully known static types with a newtype among them and no
/// member in common (two different identities, `(or UserId str)` against `OrderId`, a newtype against its base).
[[nodiscard]] AlVal xa_nt_chk_eq_call(auto op, auto t1, auto t2) {
  const auto m1 = xa_nt_members(t1);
  const auto m2 = xa_nt_members(t2);
  if ((al_truthy(xa_nt_list_has_nt_p(m1)) || al_truthy(xa_nt_list_has_nt_p(m2))) &&
    al_truthy(xa_nt_all_known_p(m1)) &&
    al_truthy(xa_nt_all_known_p(m2)) &&
    al_is_null(xa_nt_common_p(m1, m2))) {
    return xa_nt_eq_err(op, xa_nt_code_disp(t1), xa_nt_code_disp(t2));
  } else {
    return true;
  }
}

/// Raises message 13 with display names `d1` and `d2`.
[[nodiscard]] AlVal xa_nt_eq_err(auto op, auto d1, auto d2) {
  throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(op, al_cat(" compares ", al_cat(d1, al_cat(" with ", al_cat(d2, "; newtypes are erased to their base representation, so unwrap both sides or compare values of one type"))))))));
}

/// Message 13 for `case` literal keys compared against a newtype scrutinee; returns `v` (the exhaustiveness result
/// the caller threads through) when admissible. A nullable `(? N)` scrutinee may still match `nil`.
[[nodiscard]] AlVal xa_nt_chk_case_mono(auto scrut, auto cls, auto env, auto state, auto v) {
  const auto st = al_nth(int64_t{2}, state);
  if (al_is_null(st) || al_is_null(xa_sb_has_p(" ?nt", st))) {
    return v;
  } else {
    const auto ts = xa_typ_infer_val(scrut, env, state);
    const auto n = xa_nt_ident(ts);
    const auto opt_p = ((!al_is_null(n)) && (!(al_equal(n, ts))));
    const auto lit = al_if(al_is_null(n), [&]() { return nullptr; }, [&]() { return xa_nt_case_lit(cls, opt_p); });
    if (al_is_null(lit)) {
      return v;
    } else {
      return xa_nt_eq_err("case", xa_nt_code_name(n), lit);
    }
  }
}

/// Type name of the first disallowed literal key among `case` clauses, else nil.
[[nodiscard]] AlVal xa_nt_case_lit(auto cls, auto opt_p) {
  if (al_is_null(al_is_pair(cls))) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(cls)))) {
    return xa_nt_case_lit(al_tail(cls), opt_p);
  } else {
    const auto k = xa_nt_lit_kind(al_head(al_head(cls)), opt_p);
    if (al_is_null(k)) {
      return xa_nt_case_lit(al_tail(cls), opt_p);
    } else {
      return k;
    }
  }
}

/// Type name of one key inside a `case` key list `(k1 k2 ...)`: `t` is the literal boolean `t`, not a catch-all.
[[nodiscard]] AlVal xa_nt_lit_kind_elem(auto k, auto opt_p) {
  if (al_is_null(k)) {
    if (al_truthy(opt_p)) {
      return nullptr;
    } else {
      return "nil";
    }
  } else if (al_eq(k, true)) {
    return "bool";
  } else if (al_is_str(k)) {
    return "str";
  } else if (al_is_int(k) && al_is_f64(k)) {
    return "f64";
  } else if (al_is_int(k)) {
    return "i64";
  } else if (al_is_sym(k)) {
    return al_cat("'", al_string_downcase(al_str(k)));
  } else {
    return nullptr;
  }
}

/// Type name of a literal `case` key (or the first disallowed literal of a key list): `i64`, `f64`, `str`, `nil`, `bool`, or `'sym`.
[[nodiscard]] AlVal xa_nt_lit_kind(auto k, auto opt_p) {
  if (al_is_null(k)) {
    if (al_truthy(opt_p)) {
      return nullptr;
    } else {
      return "nil";
    }
  } else if (al_eq(k, true)) {
    return nullptr;
  } else if (al_is_str(k)) {
    return "str";
  } else if (al_is_int(k) && al_is_f64(k)) {
    return "f64";
  } else if (al_is_int(k)) {
    return "i64";
  } else if (al_is_sym(k)) {
    const auto low = al_string_downcase(al_str(k));
    if (al_truthy(xa_str_in(low, "else", "otherwise", "default", "t"))) {
      return nullptr;
    } else {
      return al_cat("'", low);
    }
  } else if (al_is_pair(k) && al_equal(xa_nt_head_name(k), "quote") && al_is_pair(al_tail(k))) {
    return xa_nt_lit_kind_elem(al_nth(int64_t{1}, k), opt_p);
  } else if (al_is_pair(k)) {
    return xa_nt_lit_kind_list(k, opt_p);
  } else {
    return nullptr;
  }
}

/// List form of `xa-nt-lit-kind-elem`.
[[nodiscard]] AlVal xa_nt_lit_kind_list(auto ks, auto opt_p) {
  if (al_is_null(al_is_pair(ks))) {
    return nullptr;
  } else {
    const auto d = xa_nt_lit_kind_elem(al_head(ks), opt_p);
    if (al_is_null(d)) {
      return xa_nt_lit_kind_list(al_tail(ks), opt_p);
    } else {
      return d;
    }
  }
}

/// Collection builtins that never apply to a newtype implicitly (message 19).
[[nodiscard]] AlVal xa_nt_coll_op_p(auto hn) {
  return xa_str_in(
    hn,
    "at",
    "len",
    "put",
    "get",
    "has",
    "del",
    "vec-set",
    "vec-ref",
    "vec-len",
    "sub",
    "slice",
    "map-get",
    "map-put",
    "map-has",
    "map-del",
    "string-length",
    "length",
    "first",
    "rest",
    "car",
    "cdr",
    "nth",
    "vec-push",
    "push"
  );
}

/// Message 19: a collection builtin applied to a value of static newtype type.
[[nodiscard]] AlVal xa_nt_chk_coll_call(auto op, auto targ, auto st) {
  const auto n = xa_nt_ident(targ);
  if ((!al_is_null(n)) && al_equal(n, targ)) {
    const auto nm = xa_nt_code_name(n);
    const auto m = xa_sb_get_val(al_cat(" ?ntmeta:", nm), st);
    throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(op, al_cat(" cannot take newtype ", al_cat(nm, al_cat("; unwrap it with ", al_cat(nm, al_cat("-", al_cat(al_if(al_is_pair(m), [&]() { return al_nth(int64_t{4}, m); }, [&]() { return "val"; }), " first"))))))))));
  } else {
    return true;
  }
}

/// True for the equality builtins message 13 covers.
[[nodiscard]] AlVal xa_nt_eq_op_p(auto hn) {
  return xa_str_in(hn, "equal", "eq", "=", "/=", "__xa_b_equal", "__xa_b_eq", "__xa_b_num_eq");
}

/// True when newtype `n` is refined in `st`: its own record or a newtype it is declared over carries a predicate.
[[nodiscard]] AlVal xa_nt_refined_name_p(auto n, auto st, auto seen) {
  const auto m = xa_sb_get_val(al_cat(" ?ntmeta:", n), st);
  if (al_is_null(al_is_pair(m)) || al_truthy(al_member(n, seen))) {
    return nullptr;
  } else if (!(al_is_null(al_nth(int64_t{5}, m)))) {
    return true;
  } else {
    const auto nx = xa_nt_step_name(al_nth(int64_t{3}, m), st);
    if (al_is_null(nx)) {
      return nullptr;
    } else {
      return xa_nt_refined_name_p(nx, st, al_cons(n, seen));
    }
  }
}

/// Positive effect-claim table seed (`name -> t`, or `acc` when none) of the refined newtypes among the
/// `" ?ntmeta:<n>"` records of `keys` in `st0` whose own record carries a predicate (`xa-gtyp-claim-noms`); a newtype
/// declared over a refined one claims through its base in that table's fixpoint.
[[nodiscard]] AlVal xa_nt_refined_claims(auto keys, auto st0, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto m = al_if((al_is_str(k) && (al_len(k) > int64_t{9}) && al_string_eq_at(k, int64_t{0}, " ?ntmeta:")), [&]() { return al_get(st0, k); }, [&]() { return nullptr; });
    return xa_nt_refined_claims(
      al_tail(keys),
      st0,
      al_if((al_is_pair(m) && (!(al_is_null(al_nth(int64_t{5}, m))))), [&]() { return xa_avl_put(al_sub(k, int64_t{9}, al_len(k)), true, acc); }, [&]() { return acc; })
    );
  }
}

/// Variance of argument `idx` of a `("g"/"m" name args)` term for the refined-flow walks: the immutable builtin
/// containers and records are covariant (`'cov`), a `pid` protocol is invariant (`'inv`), and a user generic (struct,
/// ADT or newtype) reads its field-use variance from `" ?tvar"` (`'cov`, `'contra`, `'inv`, or `'none` for a phantom
/// parameter); a position the table does not cover is invariant.
[[nodiscard]] AlVal xa_nt_gref_var(auto name, auto idx, auto st) {
  if (al_truthy(xa_gtrec_name_p(name)) ||
    al_truthy(xa_str_in(name, "list", "vec", "pvec", "pair", "tuple", "map", "future"))) {
    return al_sym("cov");
  } else if (al_equal(name, "pid")) {
    return al_sym("inv");
  } else {
    const auto tv = xa_sb_get_val(" ?tvar", st);
    const auto vs = al_if(al_is_null(tv), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(name, tv); });
    const auto v = xa_nth_safe(idx, vs);
    if (al_eq(v, al_sym("cov"))) {
      return al_sym("cov");
    } else if (al_eq(v, al_sym("contra"))) {
      return al_sym("contra");
    } else if (al_eq(v, al_sym("none"))) {
      return al_sym("none");
    } else {
      return al_sym("inv");
    }
  }
}

/// Pushes the arguments `args` of a `("g"/"m" name args)` term onto a polarity worklist of `(term . positive-p)` items
/// read in polarity `pos`, by each position's variance: an invariant one both ways, a contravariant one flipped, a
/// phantom one not at all.
[[nodiscard]] AlVal xa_nt_gref_push_g(auto name, auto args, auto idx, auto pos, auto st, auto rem) {
  if (al_is_null(al_is_pair(args))) {
    return rem;
  } else {
    const auto v = xa_nt_gref_var(name, idx, st);
    const auto a = al_head(args);
    return xa_nt_gref_push_g(
      name,
      al_tail(args),
      (idx + int64_t{1}),
      pos,
      st,
      [&]() -> AlVal {
        if (al_eq(v, al_sym("cov"))) {
          return al_cons(al_cons(a, pos), rem);
        } else if (al_eq(v, al_sym("contra"))) {
          return al_cons(al_cons(a, (!al_truthy(pos))), rem);
        } else if (al_eq(v, al_sym("none"))) {
          return rem;
        } else {
          return al_cons(al_cons(a, true), al_cons(al_cons(a, nullptr), rem));
        }
      }()
    );
  }
}

/// Pushes every term of the list `xs` onto a polarity worklist as an item of polarity `pos`.
[[nodiscard]] AlVal xa_nt_gref_push_pol(auto xs, auto pos, auto rem) {
  if (al_is_null(al_is_pair(xs))) {
    return rem;
  } else {
    return xa_nt_gref_push_pol(al_tail(xs), pos, al_cons(al_cons(al_head(xs), pos), rem));
  }
}

/// Refined newtype met at a positive item of the worklist `stk` of `(term . positive-p)` items, or nil. A positive
/// position is one its holder reads a value from (the term itself, `(? T)`, union and `values` members, container
/// elements and record fields, a function result); a function parameter flips the polarity, since the holder supplies
/// that value, and a generic argument follows its variance (`xa-nt-gref-push-g`). Seeded positive, the walk finds where
/// an unknown value would be read as a refined one; seeded negative, where a function inside the term expects one.
[[nodiscard]] AlVal xa_nt_gref_pol(auto stk, auto subst, auto st, auto n) {
  if (al_is_null(stk) || (n > xa_gtyp_size_lim())) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(al_head(stk)), subst);
    const auto pos = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_truthy(pos) &&
      al_truthy(xa_nt_code_p(d)) &&
      al_truthy(xa_nt_refined_name_p(xa_nt_code_name(d), st, nullptr))) {
      return xa_nt_code_name(d);
    } else if (al_is_null(al_is_pair(d))) {
      return xa_nt_gref_pol(rem, subst, st, (n + int64_t{1}));
    } else if (al_truthy(pos) &&
      al_truthy(xa_str_in(al_head(d), "g", "m")) &&
      al_is_str(al_nth(int64_t{1}, d)) &&
      al_truthy(xa_nt_refined_name_p(al_nth(int64_t{1}, d), st, nullptr))) {
      return al_nth(int64_t{1}, d);
    } else if (al_truthy(xa_str_in(al_head(d), "g", "m"))) {
      return xa_nt_gref_pol(
        xa_nt_gref_push_g(
          al_nth(int64_t{1}, d),
          xa_nth_safe(int64_t{2}, d),
          int64_t{0},
          pos,
          st,
          rem
        ),
        subst,
        st,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(d), "fn")) {
      return xa_nt_gref_pol(
        al_cons(al_cons(xa_nth_safe(int64_t{2}, d), pos), xa_nt_gref_push_pol(xa_nth_safe(int64_t{1}, d), (!al_truthy(pos)), rem)),
        subst,
        st,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_str_in(al_head(d), "or", "values"))) {
      return xa_nt_gref_pol(
        xa_nt_gref_push_pol(xa_nth_safe(int64_t{1}, d), pos, rem),
        subst,
        st,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(d), "h")) {
      return xa_nt_gref_pol(
        xa_nt_gref_push_pol(xa_nth_safe(int64_t{2}, d), pos, rem),
        subst,
        st,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_str_in(al_head(d), "?", "u"))) {
      return xa_nt_gref_pol(xa_nt_gref_push_pol(al_tail(d), pos, rem), subst, st, (n + int64_t{1}));
    } else if (al_equal(al_head(d), "vn")) {
      return xa_nt_gref_pol(
        al_cons(al_cons(xa_nth_safe(int64_t{2}, d), pos), rem),
        subst,
        st,
        (n + int64_t{1})
      );
    } else {
      return xa_nt_gref_pol(rem, subst, st, (n + int64_t{1}));
    }
  }
}

/// Refined newtype read at a positive position of term `t0` (an unknown value flowing into `t0` would be read there as a
/// refined one), or nil.
[[nodiscard]] AlVal xa_nt_gref_pos(auto t0, auto subst, auto st) {
  return xa_nt_gref_pol(al_list(al_cons(t0, true)), subst, st, int64_t{0});
}

/// Refined newtype a function held inside term `t0` expects as an argument (once `t0` is widened to `any`, a bare
/// container or a bare `fn`, any value could be passed there), or nil.
[[nodiscard]] AlVal xa_nt_gref_neg(auto t0, auto subst, auto st) {
  return xa_nt_gref_pol(al_list(al_cons(t0, nullptr)), subst, st, int64_t{0});
}

/// True for a bare container or `fn` name, a type that stands for every instance of its shape (its positions unknown).
[[nodiscard]] AlVal xa_nt_gref_bare_name_p(auto d) {
  return al_and(
    al_is_str(d),
    [&]() -> AlVal {
      return xa_str_in(d, "vec", "list", "pvec", "pair", "tuple", "map", "fn", "future");
    }
  );
}

/// True when bare container or `fn` name `da` (an actual standing for every instance, its positions unknown) meets an
/// expected instance `dk` of a shape it may hold: `vec` or `tuple` against `(vec T)`, `(tuple ...)`, `(vec T N)` or a
/// vector literal, a bare `pair` or `list` against `(list T)` or `(pair A B)`, `map` against `(map K V)` or a record,
/// `fn` against a function type.
[[nodiscard]] AlVal xa_nt_gref_bare_p(auto da, auto dk) {
  if (al_truthy(xa_str_in(al_head(dk), "g", "m")) && al_truthy(xa_str_in(da, "pair", "list"))) {
    return xa_str_in(al_nth(int64_t{1}, dk), "pair", "list");
  } else if (al_truthy(xa_str_in(al_head(dk), "g", "m")) && al_truthy(xa_str_in(da, "vec", "tuple"))) {
    return xa_str_in(al_nth(int64_t{1}, dk), "vec", "tuple");
  } else if (al_truthy(xa_str_in(al_head(dk), "g", "m")) && al_equal(da, "map")) {
    return al_or(
      al_equal(al_nth(int64_t{1}, dk), "map"),
      [&]() -> AlVal {
        return xa_gtrec_name_p(al_nth(int64_t{1}, dk));
      }
    );
  } else if (al_truthy(xa_str_in(al_head(dk), "g", "m"))) {
    return al_equal(da, al_nth(int64_t{1}, dk));
  } else if (al_equal(al_head(dk), "fn")) {
    return al_equal(da, "fn");
  } else if (al_equal(al_head(dk), "vn")) {
    return xa_str_in(da, "vec", "tuple");
  } else if (al_equal(al_head(dk), "h")) {
    return al_equal(da, al_nth(int64_t{1}, dk));
  } else {
    return nullptr;
  }
}

/// Refined newtype the flow of actual `da` into expected `dk` exposes at their top, or nil: an unknown actual (`any`,
/// or a bare name standing for every instance of `dk`'s shape) where `dk` reads a refined value, or a known actual
/// widened to `any` or a bare name while a function it holds expects a refined argument.
[[nodiscard]] AlVal xa_nt_gref_leaf(auto da, auto dk, auto subst, auto st) {
  if (al_is_null(da)) {
    if (al_is_null(dk)) {
      return nullptr;
    } else {
      return xa_nt_gref_pos(dk, subst, st);
    }
  } else if (al_is_null(dk)) {
    if (al_is_pair(da)) {
      return xa_nt_gref_neg(da, subst, st);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(da) && al_truthy(xa_nt_gref_bare_name_p(dk))) {
    return xa_nt_gref_neg(da, subst, st);
  } else if (al_is_str(da) && al_is_pair(dk) && al_truthy(xa_nt_gref_bare_p(da, dk))) {
    return xa_nt_gref_pos(dk, subst, st);
  } else {
    return nullptr;
  }
}

/// Refined newtype the flow of actual term `ta` into expected term `tk` lets an unknown value reach, or nil, checked at
/// the top and at every position the two terms share (`xa-nt-gref-step`), so no unknown value reaches a refined newtype
/// through a container element, record field, union member, option or function result, nor through the parameter of a
/// function once the function is widened. Worklist of `(actual . expected)` pairs.
[[nodiscard]] AlVal xa_nt_gref_hole(auto stk, auto subst, auto st, auto n) {
  if (al_is_null(stk) || (n > xa_gtyp_size_lim())) {
    return nullptr;
  } else {
    const auto da = xa_gtyp_deref(al_head(al_head(stk)), subst);
    const auto dk = xa_gtyp_deref(al_tail(al_head(stk)), subst);
    const auto hit = xa_nt_gref_leaf(da, dk, subst, st);
    if (al_is_null(hit)) {
      return xa_nt_gref_hole(
        xa_nt_gref_step(da, dk, subst, st, al_tail(stk)),
        subst,
        st,
        (n + int64_t{1})
      );
    } else {
      return hit;
    }
  }
}

/// Worklist step of `xa-nt-gref-hole` for known terms `da` (actual) and `dk` (expected): pushes the `(actual . expected)`
/// pairs of the positions they share in the direction values flow. A function parameter and a contravariant generic
/// argument flow from the expected side into the actual one, so their pairs are swapped; an actual union meets the
/// expected type with every member, and an expected union every member with the actual (the value may be read as any).
[[nodiscard]] AlVal xa_nt_gref_step(auto da, auto dk, auto subst, auto st, auto rem) {
  if (al_is_null(al_is_pair(dk))) {
    return rem;
  } else if (al_equal(al_head(dk), "?")) {
    return al_cons(al_cons(al_if((al_is_pair(da) && al_equal(al_head(da), "?")), [&]() { return al_nth(int64_t{1}, da); }, [&]() { return da; }), al_nth(int64_t{1}, dk)), rem);
  } else if (al_is_pair(da) && al_equal(al_head(da), "or")) {
    return xa_nt_gref_push_pol(al_nth(int64_t{1}, da), dk, rem);
  } else if (al_equal(al_head(dk), "or")) {
    return xa_nt_gref_to_each(da, al_nth(int64_t{1}, dk), rem);
  } else if (al_is_null(al_is_pair(da))) {
    return rem;
  } else if (al_equal(al_head(da), "?")) {
    return al_cons(al_cons(al_nth(int64_t{1}, da), dk), rem);
  } else if (al_truthy(xa_gtrec_term_p(da)) && al_truthy(xa_gtrec_term_p(dk))) {
    return xa_nt_gref_rec_pairs(da, dk, subst, rem);
  } else if (al_truthy(xa_str_in(al_head(da), "g", "m")) &&
    al_truthy(xa_str_in(al_head(dk), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, dk))) {
    return xa_nt_gref_zip_g(
      al_nth(int64_t{1}, dk),
      xa_nth_safe(int64_t{2}, da),
      xa_nth_safe(int64_t{2}, dk),
      int64_t{0},
      st,
      rem
    );
  } else if (al_equal(al_head(da), "fn") && al_equal(al_head(dk), "fn")) {
    return al_cons(al_cons(xa_nth_safe(int64_t{2}, da), xa_nth_safe(int64_t{2}, dk)), xa_nt_gref_zip(xa_nth_safe(int64_t{1}, dk), xa_nth_safe(int64_t{1}, da), rem));
  } else if (al_equal(al_head(da), "values") && al_equal(al_head(dk), "values")) {
    return xa_nt_gref_zip(al_nth(int64_t{1}, da), al_nth(int64_t{1}, dk), rem);
  } else {
    return xa_nt_gref_elems(da, dk, subst, rem);
  }
}

/// Pushes the argument pairs of two applications of one generic `name` in their flow direction: a covariant argument
/// `(a . k)`, a contravariant one `(k . a)`, an invariant one both ways, a phantom one neither.
[[nodiscard]] AlVal xa_nt_gref_zip_g(auto name, auto as, auto ks, auto idx, auto st, auto rem) {
  if (al_is_null(al_is_pair(as)) || al_is_null(al_is_pair(ks))) {
    return rem;
  } else {
    const auto v = xa_nt_gref_var(name, idx, st);
    return xa_nt_gref_zip_g(
      name,
      al_tail(as),
      al_tail(ks),
      (idx + int64_t{1}),
      st,
      [&]() -> AlVal {
        if (al_eq(v, al_sym("cov"))) {
          return al_cons(al_cons(al_head(as), al_head(ks)), rem);
        } else if (al_eq(v, al_sym("contra"))) {
          return al_cons(al_cons(al_head(ks), al_head(as)), rem);
        } else if (al_eq(v, al_sym("none"))) {
          return rem;
        } else {
          return al_cons(al_cons(al_head(as), al_head(ks)), al_cons(al_cons(al_head(ks), al_head(as)), rem));
        }
      }()
    );
  }
}

/// Field pairs of two record terms by key, over their flattened views: a shared key pairs its two field types, and a
/// key only the expected record has meets `any` when the actual record is open (its other fields are unknown).
[[nodiscard]] AlVal xa_nt_gref_rec_pairs(auto da, auto dk, auto subst, auto rem) {
  const auto fa = xa_gtrec_flat(da, subst);
  const auto fk = xa_gtrec_flat(dk, subst);
  const auto c = xa_gtrec_cmp(
    xa_gtrec_f_fields(fa),
    xa_gtrec_f_fields(fk),
    true,
    nullptr,
    nullptr,
    nullptr
  );
  return xa_obj_wasm_bs(
    al_nth(int64_t{1}, c),
    al_if((al_truthy(al_nth(int64_t{1}, fa)) && al_is_null(al_nth(int64_t{2}, fa))), [&]() { return xa_nt_gref_unknown_fields(al_nth(int64_t{3}, c), rem); }, [&]() { return rem; })
  );
}

/// Pushes `(any . T)` for the type `T` of every record field of `fs`.
[[nodiscard]] AlVal xa_nt_gref_unknown_fields(auto fs, auto rem) {
  if (al_is_null(fs)) {
    return rem;
  } else {
    return xa_nt_gref_unknown_fields(
      al_tail(fs),
      al_cons(al_cons(nullptr, al_nth(int64_t{2}, al_head(fs))), rem)
    );
  }
}

/// Element view of a sequence term: `("hom" T)` for one element type (`(vec T)`, `(list T)`, `(pvec T)`, a
/// length-indexed `("vn" kind T n)`), `("pos" T1 ...)` per position (a tuple, a literal `("h" ctor (T1 ...))`), else nil.
[[nodiscard]] AlVal xa_nt_gref_seq(auto d) {
  if (al_equal(al_head(d), "vn")) {
    return al_list("hom", xa_nth_safe(int64_t{2}, d));
  } else if (al_equal(al_head(d), "h") && al_is_pair(xa_nth_safe(int64_t{2}, d))) {
    return al_cons("pos", al_nth(int64_t{2}, d));
  } else if (al_truthy(xa_str_in(al_head(d), "g", "m")) &&
    al_truthy(xa_str_in(al_nth(int64_t{1}, d), "vec", "list", "pvec")) &&
    al_is_pair(xa_nth_safe(int64_t{2}, d))) {
    return al_list("hom", al_head(al_nth(int64_t{2}, d)));
  } else if (al_truthy(xa_str_in(al_head(d), "g", "m")) &&
    al_equal(al_nth(int64_t{1}, d), "tuple") &&
    al_is_pair(xa_nth_safe(int64_t{2}, d))) {
    return al_cons("pos", al_nth(int64_t{2}, d));
  } else {
    return nullptr;
  }
}

/// Element pairs of two known terms of different shapes the checker lets meet: a pair's head and tail against a list,
/// a list against a pair, sequence elements against sequence elements (`xa-nt-gref-seq`: one element type feeds every
/// slot, slots of equal count pair by position, any other slot meets the one element type), and record fields against
/// the value type of a map, either way round.
[[nodiscard]] AlVal xa_nt_gref_elems(auto da, auto dk, auto subst, auto rem) {
  if (al_truthy(xa_nt_gref_app_p(da, "pair")) && al_truthy(xa_nt_gref_app_p(dk, "list"))) {
    return al_cons(al_cons(al_head(al_nth(int64_t{2}, da)), al_head(al_nth(int64_t{2}, dk))), al_cons(al_cons(xa_nth_safe(int64_t{1}, al_nth(int64_t{2}, da)), dk), rem));
  } else if (al_truthy(xa_nt_gref_app_p(da, "list")) && al_truthy(xa_nt_gref_app_p(dk, "pair"))) {
    return al_cons(al_cons(al_head(al_nth(int64_t{2}, da)), al_head(al_nth(int64_t{2}, dk))), al_cons(al_cons(da, xa_nth_safe(int64_t{1}, al_nth(int64_t{2}, dk))), rem));
  } else if (al_truthy(xa_gtrec_term_p(da)) && al_truthy(xa_nt_gref_app_p(dk, "map"))) {
    return xa_nt_gref_push_pol(
      xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(da, subst)), nullptr),
      xa_nth_safe(int64_t{1}, al_nth(int64_t{2}, dk)),
      rem
    );
  } else if (al_truthy(xa_nt_gref_app_p(da, "map")) && al_truthy(xa_gtrec_term_p(dk))) {
    return xa_nt_gref_to_each(
      xa_nth_safe(int64_t{1}, al_nth(int64_t{2}, da)),
      xa_gtrec_field_types(xa_gtrec_f_fields(xa_gtrec_flat(dk, subst)), nullptr),
      rem
    );
  } else {
    return xa_nt_gref_seq_pairs(xa_nt_gref_seq(da), xa_nt_gref_seq(dk), rem);
  }
}

/// True for a `("g"/"m" name (args ...))` application of builtin container `name` with at least one argument.
[[nodiscard]] AlVal xa_nt_gref_app_p(auto d, auto name) {
  return al_and(
    xa_str_in(al_head(d), "g", "m"),
    [&]() -> AlVal {
      return (al_equal(al_nth(int64_t{1}, d), name) && al_is_pair(xa_nth_safe(int64_t{2}, d)));
    }
  );
}

/// Pairs the element views `sa` (actual) and `sk` (expected) of `xa-nt-gref-elems`.
[[nodiscard]] AlVal xa_nt_gref_seq_pairs(auto sa, auto sk, auto rem) {
  if (al_is_null(sa) || al_is_null(sk)) {
    return rem;
  } else if (al_equal(al_head(sk), "hom")) {
    return xa_nt_gref_push_pol(al_tail(sa), al_nth(int64_t{1}, sk), rem);
  } else if (al_equal(al_head(sa), "hom")) {
    return xa_nt_gref_to_each(al_nth(int64_t{1}, sa), al_tail(sk), rem);
  } else if (al_equal(xa_list_len(al_tail(sa)), xa_list_len(al_tail(sk)))) {
    return xa_nt_gref_zip(al_tail(sa), al_tail(sk), rem);
  } else {
    return rem;
  }
}

/// Pushes `(a . k)` for actual term `a` against every expected term `k` of `ks` onto `rem`.
[[nodiscard]] AlVal xa_nt_gref_to_each(auto a, auto ks, auto rem) {
  if (al_is_null(al_is_pair(ks))) {
    return rem;
  } else {
    return xa_nt_gref_to_each(a, al_tail(ks), al_cons(al_cons(a, al_head(ks)), rem));
  }
}

/// Pushes the pairs of two term lists, position by position, onto `rem`.
[[nodiscard]] AlVal xa_nt_gref_zip(auto as, auto ks, auto rem) {
  if (al_is_null(al_is_pair(as)) || al_is_null(al_is_pair(ks))) {
    return rem;
  } else {
    return xa_nt_gref_zip(
      al_tail(as),
      al_tail(ks),
      al_cons(al_cons(al_head(as), al_head(ks)), rem)
    );
  }
}

/// Message 18 in the generic checker: an actual term `ta` flowing into expected term `tk` lets a value of static type
/// `any` reach a refined newtype (`xa-nt-gref-hole`: directly, at a position the terms share, or through the parameter
/// of a function widened to `any`, a bare `fn` or an `any` parameter); returns t when admissible.
[[nodiscard]] AlVal xa_nt_gchk_refined(auto ta, auto tk, auto state, auto dyn) {
  return xa_nt_gchk_refined_in(ta, tk, al_at_c<3>(state), al_head(dyn));
}

/// `xa-nt-gchk-refined` over symbol table `st` and substitution `subst` (the typed-match analysis holds no state).
[[nodiscard]] AlVal xa_nt_gchk_refined_in(auto ta, auto tk, auto st, auto subst) {
  if (al_is_null(st) || al_is_null(xa_sb_has_p(" ?nt", st))) {
    return true;
  } else {
    const auto n = xa_nt_gref_hole(al_list(al_cons(ta, tk)), subst, st, int64_t{0});
    if (al_is_null(n)) {
      return true;
    } else {
      const auto mp = xa_split_mod_prefix(n);
      throw std::runtime_error(al_str(al_cat("Type error: a value of type any cannot flow into refined newtype ", al_cat(n, al_cat("; construct it with ", al_cat(al_head(mp), al_cat("make-", al_tail(mp))))))));
    }
  }
}

/// `xa-nt-gchk-refined` over argument and parameter term lists.
[[nodiscard]] AlVal xa_nt_gchk_refined_args(auto args, auto exps, auto state, auto dyn) {
  if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(exps))) {
    return true;
  } else {
    [[maybe_unused]] const auto _r = xa_nt_gchk_refined(al_head(args), al_head(exps), state, dyn);
    return xa_nt_gchk_refined_args(al_tail(args), al_tail(exps), state, dyn);
  }
}

/// `xa-nt-gchk-refined` of every actual term of `args` against an `any` parameter (a call to an all-`any` signature).
[[nodiscard]] AlVal xa_nt_gchk_refined_unk(auto args, auto state, auto dyn) {
  if (al_is_null(al_is_pair(args))) {
    return true;
  } else {
    [[maybe_unused]] const auto _r = xa_nt_gchk_refined(al_head(args), nullptr, state, dyn);
    return xa_nt_gchk_refined_unk(al_tail(args), state, dyn);
  }
}

/// Message 12 for a newtype predicate read as a value (a bare symbol not bound locally); returns t otherwise.
[[nodiscard]] AlVal xa_nt_chk_sym_val(auto expr, auto env, auto st) {
  if (al_is_sym(expr) &&
    (!al_is_null(expr)) &&
    al_truthy(xa_sb_has_p(" ?nt", st)) &&
    al_is_null(xa_sb_has_p(al_str(expr), env))) {
    return xa_nt_chk_pred_value(al_string_downcase(al_str(expr)), st);
  } else {
    return true;
  }
}

/// Mono-checker newtype rules for one call: `<n>-p` admissibility, nominal equality and refined flow
/// (arguments and the expected result); a module without newtypes returns t at once.
[[nodiscard]] AlVal xa_nt_chk_mono_call(auto hn, auto args, [[maybe_unused]] auto expr, auto env, [[maybe_unused]] auto exp_, auto state) {
  const auto st = al_nth(int64_t{2}, state);
  if (al_is_null(st) || al_is_null(xa_sb_has_p(" ?nt", st)) || al_truthy(xa_sb_has_p(hn, env))) {
    return true;
  } else {
    const auto pn = xa_nt_pred_name(hn, st);
    const auto fhit = xa_sb_get_val(hn, al_nth(int64_t{1}, state));
    [[maybe_unused]] const auto _p = al_if(((!al_is_null(pn)) && al_is_pair(args) && al_is_null(al_tail(args))), [&]() { return xa_nt_chk_pred_call(pn, xa_typ_infer_val(al_head(args), env, state), st); }, [&]() { return true; });
    [[maybe_unused]] const auto _e = [&]() -> AlVal {
      if (al_truthy(xa_nt_eq_op_p(xa_bi_name(hn))) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_is_null(al_tail(al_tail(args)))) {
        return xa_nt_chk_eq_call(
          xa_bi_name(hn),
          xa_typ_infer_val(al_head(args), env, state),
          xa_typ_infer_val(al_nth(int64_t{1}, args), env, state)
        );
      } else {
        return true;
      }
    }();
    if (al_is_null(fhit) && al_is_pair(args) && al_truthy(xa_nt_coll_op_p(xa_bi_name(hn)))) {
      return xa_nt_chk_coll_call(xa_bi_name(hn), xa_typ_infer_val(al_head(args), env, state), st);
    } else {
      return true;
    }
  }
}

/// Mono view of one dereferenced generic member term: nominal codes, base codes, `"struct:<n>"`, container heads,
/// `0` for unknown, parametric and unification terms.
[[nodiscard]] AlVal xa_nt_gmember_code(auto t0, auto st) {
  if (al_is_null(t0)) {
    return int64_t{0};
  } else if (al_equal(t0, "i64")) {
    return int64_t{1};
  } else if (al_is_str(t0)) {
    return t0;
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_is_str(al_nth(int64_t{1}, t0))) {
    const auto c = xa_nt_code(al_nth(int64_t{1}, t0), st);
    if (!al_is_null(c)) {
      return c;
    } else if (al_truthy(xa_str_in(al_nth(int64_t{1}, t0), "vec", "list", "pvec", "map", "pair", "tuple"))) {
      return al_nth(int64_t{1}, t0);
    } else if (al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, t0)))) {
      return "map";
    } else {
      return al_cat("struct:", al_nth(int64_t{1}, t0));
    }
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
    return "fn";
  } else {
    return int64_t{0};
  }
}

/// Mono union code of a generic term (members of `("or" ...)` and `("?" x)` flattened, `nil` kept).
[[nodiscard]] AlVal xa_nt_gcode(auto t0, auto dyn, auto st) {
  const auto d = xa_gtyp_deref(t0, al_head(dyn));
  if (al_is_pair(d) && al_equal(al_head(d), "?")) {
    return al_cons(al_sym("or"), al_cons("nil", xa_nt_gcode_list(al_list(al_nth(int64_t{1}, d)), dyn, st, nullptr)));
  } else if (al_is_pair(d) && al_equal(al_head(d), "or") && al_is_pair(al_tail(d))) {
    return al_cons(al_sym("or"), xa_nt_gcode_list(al_nth(int64_t{1}, d), dyn, st, nullptr));
  } else {
    return xa_nt_gmember_code(d, st);
  }
}

/// Member codes of a list of generic terms, flattening nested unions.
[[nodiscard]] AlVal xa_nt_gcode_list(auto ts, auto dyn, auto st, auto acc) {
  if (al_is_null(al_is_pair(ts))) {
    return al_reverse(acc);
  } else {
    const auto c = xa_nt_gcode(al_head(ts), dyn, st);
    return xa_nt_gcode_list(
      al_tail(ts),
      dyn,
      st,
      al_if((al_is_pair(c) && al_eq(al_head(c), al_sym("or"))), [&]() { return xa_rev_prepend(al_tail(c), acc); }, [&]() { return al_cons(c, acc); })
    );
  }
}

/// Generic-checker newtype rules for one builtin or user call: nominal equality and `<n>-p` admissibility.
[[nodiscard]] AlVal xa_nt_gchk_call(auto hn, auto argc, auto arg_vals, auto state, auto dyn) {
  const auto st = al_at_c<3>(state);
  if (al_is_null(st) || al_is_null(xa_sb_has_p(" ?nt", st))) {
    return true;
  } else if (al_equal(argc, int64_t{2}) && al_truthy(xa_nt_eq_op_p(hn))) {
    return xa_nt_chk_eq_call(
      hn,
      xa_nt_geq_code(al_head(arg_vals), dyn, st),
      xa_nt_geq_code(al_nth(int64_t{1}, arg_vals), dyn, st)
    );
  } else if (al_equal(argc, int64_t{2}) && (al_equal(hn, "apply") || al_equal(hn, "spawn"))) {
    return xa_nt_gchk_apply(al_head(arg_vals), al_nth(int64_t{1}, arg_vals), state, dyn);
  } else if ((argc > int64_t{0}) &&
    al_truthy(xa_nt_coll_op_p(hn)) &&
    al_is_null(xa_sb_has_p(al_cat(" ?gfn:", hn), st))) {
    return xa_nt_chk_coll_call(hn, xa_nt_gcode(al_head(arg_vals), dyn, st), st);
  } else if (al_equal(argc, int64_t{1}) && (!(al_is_null(xa_nt_pred_name(hn, st))))) {
    const auto c = xa_nt_gcode(al_head(arg_vals), dyn, st);
    return xa_nt_chk_pred_call(
      xa_nt_pred_name(hn, st),
      al_if((al_is_pair(c) && al_truthy(al_member(int64_t{0}, al_tail(c)))), [&]() { return int64_t{0}; }, [&]() { return c; }),
      st
    );
  } else {
    return true;
  }
}

/// Message 18 for `(apply f xs)` and `(spawn f xs)`: an argument list element of unknown type cannot feed a refined
/// newtype parameter of `f`. A heterogeneous list type records its distinct element types, not their positions, so
/// each of them is checked against every parameter; one with no recorded elements holds unknown ones.
[[nodiscard]] AlVal xa_nt_gchk_apply(auto ft, auto lt, auto state, auto dyn) {
  const auto df = xa_gtyp_deref(ft, al_head(dyn));
  const auto dl = xa_gtyp_deref(lt, al_head(dyn));
  const auto els = [&]() -> AlVal {
    if (al_is_pair(dl) &&
      al_equal(al_head(dl), "g") &&
      al_is_pair(al_tail(al_tail(dl))) &&
      al_is_pair(al_nth(int64_t{2}, dl))) {
      return al_list(al_head(al_nth(int64_t{2}, dl)));
    } else if (al_is_pair(dl) && al_equal(al_head(dl), "h") && al_is_pair(xa_nth_safe(int64_t{2}, dl))) {
      return al_nth(int64_t{2}, dl);
    } else {
      return al_list(nullptr);
    }
  }();
  if (al_is_pair(df) && al_equal(al_head(df), "fn") && al_is_pair(al_tail(df))) {
    return xa_nt_gchk_refined_els(els, al_nth(int64_t{1}, df), state, dyn);
  } else {
    return true;
  }
}

/// `xa-nt-gchk-refined-all` of every possible element type of `els` against the parameter types `exps`.
[[nodiscard]] AlVal xa_nt_gchk_refined_els(auto els, auto exps, auto state, auto dyn) {
  if (al_is_null(al_is_pair(els))) {
    return true;
  } else {
    [[maybe_unused]] const auto _r = xa_nt_gchk_refined_all(al_head(els), exps, state, dyn);
    return xa_nt_gchk_refined_els(al_tail(els), exps, state, dyn);
  }
}

/// `xa-nt-gchk-refined` of one actual term against every expected term of a list.
[[nodiscard]] AlVal xa_nt_gchk_refined_all(auto ta, auto exps, auto state, auto dyn) {
  if (al_is_null(al_is_pair(exps))) {
    return true;
  } else {
    [[maybe_unused]] const auto _r = xa_nt_gchk_refined(ta, al_head(exps), state, dyn);
    return xa_nt_gchk_refined_all(ta, al_tail(exps), state, dyn);
  }
}

/// Equality view of a generic term: an applied newtype with ground arguments keeps them (`(id user)` and
/// `(id order)` are different identities), everything else is `xa-nt-gcode`.
[[nodiscard]] AlVal xa_nt_geq_code(auto t0, auto dyn, auto st) {
  const auto d = xa_gtyp_deref(t0, al_head(dyn));
  if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_is_str(al_nth(int64_t{1}, d)) &&
    al_is_pair(al_tail(al_tail(d))) &&
    al_is_pair(al_nth(int64_t{2}, d)) &&
    (!(al_is_null(xa_nt_rep(al_nth(int64_t{1}, d), st))))) {
    const auto f = xa_gtyp_fmt_eval(d, al_head(dyn), nullptr);
    const auto c = xa_nt_code(al_nth(int64_t{1}, d), st);
    if ((al_string_find(f, "?", int64_t{0}) >= int64_t{0}) ||
      (al_string_find(f, "any", int64_t{0}) >= int64_t{0})) {
      return c;
    } else {
      return al_cat("nt:", al_cat(xa_nt_strip_struct_pfx(f, ""), al_sub(c, (al_len(c) - int64_t{2}), al_len(c))));
    }
  } else {
    return xa_nt_gcode(t0, dyn, st);
  }
}

/// Display text with every `struct:` prefix removed.
[[nodiscard]] AlVal xa_nt_strip_struct_pfx(auto s, auto acc) {
  const auto i = al_string_find(s, "struct:", int64_t{0});
  if (i < int64_t{0}) {
    return al_cat(acc, s);
  } else {
    return xa_nt_strip_struct_pfx(
      al_sub(s, (i + int64_t{7}), al_len(s)),
      al_cat(acc, al_sub(s, int64_t{0}, i))
    );
  }
}

/// Generic term of a cast's quoted raw type, in the scope of the enclosing generated helper: its own header
/// parameters read as their rigid skolems even where a declared nullary type shares one's name.
[[nodiscard]] AlVal xa_nt_gcast_term(auto args, auto state) {
  const auto st0 = al_at_c<3>(state);
  const auto tps = xa_nt_fn_plain_tps(al_at_c<0>(state), st0);
  return xa_gtyp_raw_eval(
    xa_nt_cast_type(args),
    al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xa_gtyp_skolem_tmap(tps, nullptr); }),
    st0,
    nullptr
  );
}

/// True for the internal unique wrapper `(__xa_ntu RawNominal BaseBang)`.
[[nodiscard]] AlVal xa_nt_ntu_p(auto t0) {
  return (al_is_pair(t0) &&
    al_is_sym(al_head(t0)) &&
    (!al_is_null(al_head(t0))) &&
    al_equal(al_str(al_head(t0)), "__xa_ntu") &&
    al_is_pair(al_tail(t0)) &&
    al_is_pair(al_tail(al_tail(t0))));
}

/// True for the internal borrow wrapper `(__xa_ntb RawNominal BaseAmp)`.
[[nodiscard]] AlVal xa_nt_ntb_p(auto t0) {
  return (al_is_pair(t0) &&
    al_is_sym(al_head(t0)) &&
    (!al_is_null(al_head(t0))) &&
    al_equal(al_str(al_head(t0)), "__xa_ntb") &&
    al_is_pair(al_tail(t0)) &&
    al_is_pair(al_tail(al_tail(t0))));
}

/// The `&` spelling of an FBIP `!` base (`(!vec i64)` -> `(&vec i64)`, `!strbuf` -> `&strbuf`).
[[nodiscard]] AlVal xa_nt_amp_of(auto b) {
  const auto h = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
  const auto a = al_sym(al_cat("&", al_sub(al_str(h), int64_t{1}, al_len(al_str(h)))));
  if (al_is_pair(b)) {
    return al_cons(a, al_tail(b));
  } else {
    return a;
  }
}

/// Rewrites one newtype reference `raw` (symbol or application of newtype `n`) under prefix `pfx`
/// (`""`, `"!"` or `"&"`), raising messages 14 and 15 for a newtype whose base has no unique form.
[[nodiscard]] AlVal xa_nt_rw_ref(auto n, auto raw, auto pfx, auto stbl) {
  const auto rep = xa_nt_rep(n, stbl);
  const auto aff = al_and(al_is_pair(rep), [&]() -> AlVal { return al_nth(int64_t{2}, rep); });
  if (al_equal(pfx, "!") && al_is_null(aff)) {
    throw std::runtime_error(al_str(al_cat("Type error: !", al_cat(n, al_cat(" is not a unique type: newtype ", al_cat(n, al_cat(" erases to ", al_cat(al_format_sexp(al_head(rep)), ", which has no unique form"))))))));
  } else if (al_equal(pfx, "&")) {
    const auto amp = al_if(al_is_pair(rep), [&]() { return xa_nt_amp_base(al_head(rep)); }, [&]() { return nullptr; });
    if (al_is_null(amp)) {
      throw std::runtime_error(al_str(al_cat("Type error: &", al_cat(n, al_cat(" is not a borrow type: newtype ", al_cat(n, al_cat(" erases to ", al_cat(al_format_sexp(al_head(rep)), ", which has no borrowed form"))))))));
    } else {
      return al_list(al_sym("__xa_ntb"), raw, amp);
    }
  } else if (al_is_null(aff)) {
    return raw;
  } else {
    return al_list(al_sym("__xa_ntu"), raw, al_head(rep));
  }
}

/// The `!` spelling of a plain container base (`f64-vec` -> `!f64-vec`, `(vec str)` -> `(!vec str)`), or nil for a
/// base that is not a symbol or a proper application headed by one.
[[nodiscard]] AlVal xa_nt_bang_of(auto b) {
  if (al_is_sym(b) && (!al_is_null(b))) {
    return al_sym(al_cat("!", al_str(b)));
  } else if (al_is_pair(b) &&
    al_truthy(xa_asm_proper_list_p(b)) &&
    al_is_sym(al_head(b)) &&
    (!al_is_null(al_head(b)))) {
    return al_cons(al_sym(al_cat("!", al_str(al_head(b)))), al_tail(b));
  } else {
    return nullptr;
  }
}

/// The `&` base of a borrowable erased base: the `&` spelling of an affine `!B`, or of a plain `B` whose `!B` is a
/// well-formed unique type (`vec`, `map`, `record`, `strbuf`, a packed vector); nil for a scalar or other base.
[[nodiscard]] AlVal xa_nt_amp_base(auto raw) {
  if (al_truthy(xa_nt_affine_raw_p(raw))) {
    return xa_nt_amp_of(raw);
  } else {
    const auto bang = xa_nt_bang_of(raw);
    if ((!al_is_null(bang)) && al_truthy(xa_bor_valid_bang_p(bang))) {
      return xa_nt_amp_of(bang);
    } else {
      return nullptr;
    }
  }
}

/// Newtype name and prefix of a type head symbol (`Buf`, `!Buf`, `&Buf`), as `(n . pfx)`, or nil.
[[nodiscard]] AlVal xa_nt_head_ref(auto h, auto stbl) {
  if (al_is_sym(h) && (!al_is_null(h))) {
    const auto s = al_string_downcase(al_str(h));
    const auto c0 = al_if((al_len(s) > int64_t{1}), [&]() { return al_at_c<0>(s); }, [&]() { return int64_t{0}; });
    const auto pfx = [&]() -> AlVal {
      if (al_equal(c0, int64_t{33})) {
        return "!";
      } else if (al_equal(c0, int64_t{38})) {
        return "&";
      } else {
        return "";
      }
    }();
    const auto n = al_if(al_equal(pfx, ""), [&]() { return s; }, [&]() { return al_sub(s, int64_t{1}, al_len(s)); });
    if (al_is_null(xa_nt_rep(n, stbl))) {
      return nullptr;
    } else {
      return al_cons(n, pfx);
    }
  } else {
    return nullptr;
  }
}

/// Rewrites one raw type: affine and prefixed newtype references become internal wrappers; other applications
/// are rewritten argument by argument.
[[nodiscard]] AlVal xa_nt_rw_type(auto t0, auto stbl) {
  if (al_truthy(xa_nt_marker_p(t0))) {
    return t0;
  } else if (al_truthy(xa_nt_ntu_p(t0)) || al_truthy(xa_nt_ntb_p(t0))) {
    return t0;
  } else if (al_is_sym(t0)) {
    const auto r = xa_nt_head_ref(t0, stbl);
    if (al_is_null(r)) {
      return t0;
    } else {
      return xa_nt_rw_ref(
        al_head(r),
        al_if(al_equal(al_tail(r), ""), [&]() { return t0; }, [&]() { return al_sym(al_head(r)); }),
        al_tail(r),
        stbl
      );
    }
  } else if (al_is_pair(t0) && al_truthy(xa_asm_proper_list_p(t0))) {
    const auto r = xa_nt_head_ref(al_head(t0), stbl);
    if (al_is_null(r)) {
      return xa_nt_rw_types(t0, stbl, nullptr);
    } else {
      return xa_nt_rw_ref(
        al_head(r),
        al_if(al_equal(al_tail(r), ""), [&]() { return t0; }, [&]() { return al_cons(al_sym(al_head(r)), al_tail(t0)); }),
        al_tail(r),
        stbl
      );
    }
  } else {
    return t0;
  }
}

/// Type-rewrites each element of a type application.
[[nodiscard]] AlVal xa_nt_rw_types(auto ts, auto stbl, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    return xa_nt_rw_types(al_tail(ts), stbl, al_cons(xa_nt_rw_type(al_head(ts), stbl), acc));
  }
}

/// Rewrites the type slot of each `(name T ...)` parameter or field spec of a list.
[[nodiscard]] AlVal xa_nt_rw_params(auto ps, auto stbl, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    return xa_rev_prepend(acc, ps);
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps)))) {
    const auto p = al_head(ps);
    return xa_nt_rw_params(
      al_tail(ps),
      stbl,
      al_cons(al_cons(al_head(p), al_cons(xa_nt_rw_type(al_nth(int64_t{1}, p), stbl), al_tail(al_tail(p)))), acc)
    );
  } else {
    return xa_nt_rw_params(al_tail(ps), stbl, al_cons(al_head(ps), acc));
  }
}

/// Rewrites a definition tail `[-> T] body...`: the return type, then the body expressions.
[[nodiscard]] AlVal xa_nt_rw_tail(auto rest, auto stbl) {
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_str(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest))) {
    return al_cons(al_head(rest), al_cons(xa_nt_rw_type(al_nth(int64_t{1}, rest), stbl), xa_nt_rw_list(al_tail(al_tail(rest)), stbl, nullptr)));
  } else {
    return xa_nt_rw_list(rest, stbl, nullptr);
  }
}

/// Rewrites the typed bindings `((x T) e)` (and the legacy `(x T e)` spelling) of a `let` / `let*` and the
/// initializers of all bindings, so an affine `((b Buf) e)` binder becomes `(__xa_ntu ...)` and is tracked as unique.
[[nodiscard]] AlVal xa_nt_rw_binds(auto bs, auto stbl, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(bs))) {
    return xa_rev_prepend(acc, bs);
  } else if (al_truthy(xa_nt_typed_bind_p(al_head(bs)))) {
    const auto b = al_head(bs);
    const auto lhs = al_head(b);
    return xa_nt_rw_binds(
      al_tail(bs),
      stbl,
      al_cons(al_cons(al_cons(al_head(lhs), al_cons(xa_nt_rw_type(al_nth(int64_t{1}, lhs), stbl), xa_nt_rw_list(al_tail(al_tail(lhs)), stbl, nullptr))), xa_nt_rw_list(al_tail(b), stbl, nullptr)), acc)
    );
  } else if (al_is_pair(al_head(bs)) &&
    al_truthy(xa_asm_proper_list_p(al_head(bs))) &&
    al_equal(xa_list_len(al_head(bs)), int64_t{3})) {
    const auto b = al_head(bs);
    return xa_nt_rw_binds(
      al_tail(bs),
      stbl,
      al_cons(al_list(
        al_head(b),
        xa_nt_rw_type(al_nth(int64_t{1}, b), stbl),
        xa_nt_rw_expr(al_nth(int64_t{2}, b), stbl)
      ), acc)
    );
  } else if (al_is_pair(al_head(bs))) {
    return xa_nt_rw_binds(
      al_tail(bs),
      stbl,
      al_cons(xa_nt_rw_list(al_head(bs), stbl, nullptr), acc)
    );
  } else {
    return xa_nt_rw_binds(al_tail(bs), stbl, al_cons(al_head(bs), acc));
  }
}

/// True for a typed `let` / `let*` / `par-let` binding `((name T ...) e)`: a proper 2-element list whose binder is `(symbol T ...)`.
[[nodiscard]] AlVal xa_nt_typed_bind_p(auto b) {
  return al_and(
    al_is_pair(b),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(b),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(b), int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_head(b)),
                [&]() -> AlVal {
                  return al_and(
                    xa_asm_proper_list_p(al_head(b)),
                    [&]() -> AlVal {
                      return ((xa_list_len(al_head(b)) >= int64_t{2}) &&
                        al_is_sym(al_head(al_head(b))) &&
                        (!al_is_null(al_head(al_head(b)))));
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

/// Rewrites one form: definitions, lambdas, typed bindings (`let`/`let*`/`par-let`/`bind`/`mv-let`) and struct/ADT fields get their type slots rewritten.
[[nodiscard]] AlVal xa_nt_rw_expr(auto e, auto stbl) {
  const auto hn = xa_nt_head_name(e);
  if (al_is_null(al_is_pair(e))) {
    return e;
  } else if (al_truthy(xa_str_in(hn, "quote", "quasiquote"))) {
    return e;
  } else if (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_tail(al_tail(e)))) {
    return al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), al_cons(xa_nt_rw_params(al_nth(int64_t{2}, e), stbl, nullptr), xa_nt_rw_tail(al_tail(al_tail(al_tail(e))), stbl))));
  } else if (al_equal(hn, "lambda") &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xa_asm_proper_list_p(al_nth(int64_t{1}, e)))) {
    return al_cons(al_head(e), al_cons(xa_nt_rw_params(al_nth(int64_t{1}, e), stbl, nullptr), xa_nt_rw_tail(al_tail(al_tail(e)), stbl)));
  } else if (al_truthy(xa_str_in(hn, "let", "let*", "par-let")) && al_is_pair(al_tail(e))) {
    return al_cons(al_head(e), al_cons(xa_nt_rw_binds(al_nth(int64_t{1}, e), stbl, nullptr), xa_nt_rw_list(al_tail(al_tail(e)), stbl, nullptr)));
  } else if (al_truthy(xa_str_in(hn, "bind", "mv-let")) && al_is_pair(al_tail(e))) {
    return al_cons(al_head(e), al_cons(xa_nt_rw_params(al_nth(int64_t{1}, e), stbl, nullptr), xa_nt_rw_list(al_tail(al_tail(e)), stbl, nullptr)));
  } else if (al_truthy(xa_str_in(hn, "struct", "defstruct")) &&
    al_is_pair(al_tail(e)) &&
    al_is_null(xa_nt_carrier_p(e))) {
    return al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), xa_nt_rw_params(al_tail(al_tail(e)), stbl, nullptr)));
  } else if (al_truthy(xa_str_in(hn, "data", "defdata")) &&
    al_is_pair(al_tail(e)) &&
    al_truthy(xa_asm_proper_list_p(e))) {
    return al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), xa_nt_rw_variants(al_tail(al_tail(e)), stbl, nullptr)));
  } else {
    return xa_nt_rw_list(e, stbl, nullptr);
  }
}

/// Rewrites the field types of ADT variants `(V f (g T) ...)` (bare or typed field specs, like struct fields).
[[nodiscard]] AlVal xa_nt_rw_variants(auto vs, auto stbl, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(vs)) && al_truthy(xa_asm_proper_list_p(al_head(vs)))) {
    return xa_nt_rw_variants(
      al_tail(vs),
      stbl,
      al_cons(al_cons(al_head(al_head(vs)), xa_nt_rw_vfields(al_tail(al_head(vs)), stbl, nullptr)), acc)
    );
  } else {
    return xa_nt_rw_variants(al_tail(vs), stbl, al_cons(al_head(vs), acc));
  }
}

/// Variant field entries: typed `(f T)` entries like struct fields, and positional `!N` / `&N` type symbols.
[[nodiscard]] AlVal xa_nt_rw_vfields(auto fs, auto stbl, auto acc) {
  if (al_is_null(al_is_pair(fs))) {
    return xa_rev_prepend(acc, fs);
  } else if (al_is_sym(al_head(fs)) &&
    (!al_is_null(al_head(fs))) &&
    (al_len(al_str(al_head(fs))) > int64_t{1}) &&
    (al_equal(al_at_c<0>(al_str(al_head(fs))), int64_t{33}) ||
      al_equal(al_at_c<0>(al_str(al_head(fs))), int64_t{38}))) {
    return xa_nt_rw_vfields(al_tail(fs), stbl, al_cons(xa_nt_rw_type(al_head(fs), stbl), acc));
  } else {
    return xa_nt_rw_vfields(
      al_tail(fs),
      stbl,
      al_cons(al_head(xa_nt_rw_params(al_list(al_head(fs)), stbl, nullptr)), acc)
    );
  }
}

/// Rewrites each form of a list, keeping an improper tail.
[[nodiscard]] AlVal xa_nt_rw_list(auto xs, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_nt_rw_list(al_tail(xs), stbl, al_cons(xa_nt_rw_expr(al_head(xs), stbl), acc));
  }
}

/// Rewrites top-level forms for newtype `!N`/`&N`/affine-`N` wrappers, auto-promoting bare 0-arity type
/// fields on top-level non-carrier `struct`/`defstruct` and `data` declarations before rewriting their types.
[[nodiscard]] AlVal xa_nt_rw_top_list(auto forms, auto stbl, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(forms))) {
    return xa_rev_prepend(acc, forms);
  } else {
    const auto e = al_head(forms);
    const auto hn = xa_nt_head_name(e);
    const auto ne = [&]() -> AlVal {
      if (al_truthy(xa_str_in(hn, "struct", "defstruct")) &&
        al_is_pair(al_tail(e)) &&
        al_truthy(xa_asm_proper_list_p(e)) &&
        al_is_null(xa_nt_carrier_p(e))) {
        const auto tpset = xa_str_list_to_avl(
          al_nth(int64_t{2}, xa_parse_type_hdr(al_nth(int64_t{1}, e), "Struct error")),
          nullptr
        );
        const auto fs = xa_mac_rewrite_fields_type_promote(
          xa_mac_struct_fields_in_with(e, stbl, tpset),
          stbl,
          tpset,
          nullptr
        );
        return al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), xa_nt_rw_params(fs, stbl, nullptr)));
      } else if (al_truthy(xa_str_in(hn, "data", "defdata")) &&
        al_is_pair(al_tail(e)) &&
        al_truthy(xa_asm_proper_list_p(e))) {
        const auto tpset = xa_str_list_to_avl(
          al_nth(int64_t{2}, xa_parse_type_hdr(al_nth(int64_t{1}, e), "Data error")),
          nullptr
        );
        return al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), xa_nt_rw_top_variants(al_tail(al_tail(e)), stbl, tpset, nullptr)));
      } else {
        return xa_nt_rw_expr(e, stbl);
      }
    }();
    return xa_nt_rw_top_list(al_tail(forms), stbl, al_cons(ne, acc));
  }
}

/// Rewrites top-level ADT variants, auto-promoting bare 0-arity type fields before newtype type rewriting.
[[nodiscard]] AlVal xa_nt_rw_top_variants(auto vs, auto stbl, auto tpset, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(vs))) {
    return xa_rev_prepend(acc, vs);
  } else if (al_is_pair(al_head(vs)) && al_truthy(xa_asm_proper_list_p(al_head(vs)))) {
    const auto fs = xa_mac_rewrite_fields_type_promote(al_tail(al_head(vs)), stbl, tpset, nullptr);
    return xa_nt_rw_top_variants(
      al_tail(vs),
      stbl,
      tpset,
      al_cons(al_cons(al_head(al_head(vs)), xa_nt_rw_vfields(fs, stbl, nullptr)), acc)
    );
  } else {
    return xa_nt_rw_top_variants(al_tail(vs), stbl, tpset, al_cons(al_head(vs), acc));
  }
}

/// Rewrites `!N`, `&N` and bare affine `N` in every type slot after newtype collection (fast no-op without newtypes).
[[nodiscard]] AlVal xa_nt_rw_forms(auto forms, auto stbl) {
  if (al_is_null(xa_sb_has_p(" ?nt", stbl))) {
    return forms;
  } else {
    return xa_nt_rw_top_list(forms, stbl, nullptr);
  }
}

/// Newtype name when `hn` is the field accessor of a borrowable newtype (an affine base, or a plain base with a
/// borrowed form) in stypes `st`, else nil.
[[nodiscard]] AlVal xa_nt_affine_acc_name(auto hn, auto ns, auto st) {
  if (al_is_null(ns)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto n = al_head(ns);
    const auto m = xa_sb_get_val(al_cat(" ?ntmeta:", n), st);
    const auto rep = xa_nt_rep(n, st);
    return al_and(
      al_is_pair(rep),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(m),
          [&]() -> AlVal {
            return al_and(
              al_equal(hn, al_cat(n, al_cat("-", al_nth(int64_t{4}, m)))),
              [&]() -> AlVal {
                return al_or(
                  al_nth(int64_t{2}, rep),
                  [&]() -> AlVal {
                    return (!al_is_null(xa_nt_amp_base(al_head(rep))));
                  }
                );
              }
            );
          }
        );
      }
    );
  }())) {
    return al_head(ns);
  } else {
    return xa_nt_affine_acc_name(hn, al_tail(ns), st);
  }
}

/// True when `a` is one borrowable newtype field accessor call `(<n>-<field> x)` with exactly one operand and
/// its head is not lexically shadowed in `vars`.
[[nodiscard]] AlVal xa_nt_proj_step_p(auto a, auto st, auto vars) {
  return al_and(
    al_is_pair(a),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(a)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(al_head(a))),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(a)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(al_tail(a))),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto s = al_str(al_head(a));
                        const auto low = al_string_downcase(s);
                        return (al_is_null(xa_sb_has_p(s, vars)) &&
                          al_is_null(xa_sb_has_p(low, vars)) &&
                          (!(al_is_null(xa_nt_affine_acc_name(low, xa_sb_get_val(" ?nt_names", st), st)))));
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

/// Variable projected by a chain of unshadowed borrowable newtype field accessors (`(names-val (hi-val h))` -> `h`),
/// or nil.
[[nodiscard]] AlVal xa_nt_proj_root(auto a, auto st, auto vars) {
  if (al_is_null(xa_nt_proj_step_p(a, st, vars))) {
    return nullptr;
  } else if (al_is_sym(al_nth(int64_t{1}, a)) && (!(al_is_null(al_nth(int64_t{1}, a))))) {
    return al_nth(int64_t{1}, a);
  } else {
    return xa_nt_proj_root(al_nth(int64_t{1}, a), st, vars);
  }
}

/// True when `a` is a chain of unshadowed borrowable newtype field accessors over one variable: in a borrow position
/// (a read-only builtin operand) it projects that variable in borrow mode instead of consuming it.
[[nodiscard]] AlVal xa_nt_proj_call_p(auto a, auto st, auto vars) {
  return (!(al_is_null(xa_nt_proj_root(a, st, vars))));
}

/// Read-only builtin operands with unshadowed borrow-projecting accessor calls replaced by the variable they project.
[[nodiscard]] AlVal xa_nt_unproj_args(auto args, auto st, auto vars, auto acc) {
  if (al_is_null(st) || al_is_null(xa_sb_has_p(" ?nt", st))) {
    return args;
  } else if (al_is_null(al_is_pair(args))) {
    return xa_rev_prepend(acc, args);
  } else if (al_truthy(xa_nt_proj_call_p(al_head(args), st, vars))) {
    return xa_nt_unproj_args(
      al_tail(args),
      st,
      vars,
      al_cons(xa_nt_proj_root(al_head(args), st, vars), acc)
    );
  } else {
    return xa_nt_unproj_args(al_tail(args), st, vars, al_cons(al_head(args), acc));
  }
}

/// Module qualification of a `!`- or `&`-prefixed type symbol: the name after the prefix is qualified like any type
/// name (`!buf` -> `!bufs/buf` for an imported newtype), while builtin `!vec` / `&vec` forms are kept.
[[nodiscard]] AlVal xa_nt_mod_rw_prefixed(auto texpr, auto tpset, auto env) {
  const auto s = al_str(texpr);
  const auto rest = al_sub(s, int64_t{1}, al_len(s));
  const auto q = [&]() -> AlVal {
    if (al_truthy(xa_type_fbip_base_p(al_string_downcase(rest))) ||
      al_equal(al_string_downcase(rest), "record")) {
      return nullptr;
    } else {
      return xa_mod_rw_sym(al_sym(rest), tpset, true, env);
    }
  }();
  if (al_is_null(q) || al_equal(al_str(q), rest)) {
    return texpr;
  } else {
    return al_sym(al_cat(al_sub(s, int64_t{0}, int64_t{1}), al_str(q)));
  }
}

