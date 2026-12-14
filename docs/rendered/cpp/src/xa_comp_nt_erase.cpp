// [Alien pure view (cpp) | 69 fns, 0 structs | 1 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_nte_code(auto c, auto st);
[[nodiscard]] AlVal xa_nte_codes(auto xs, auto st, auto acc);
[[nodiscard]] AlVal xa_nte_union(auto hd, auto ms);
[[nodiscard]] AlVal xa_nte_dedupe(auto ms, auto acc);
[[nodiscard]] AlVal xa_nte_ftab_loop(auto ks, auto ft, auto st);
[[nodiscard]] AlVal xa_nte_st0_loop(auto ks, auto st, auto st0);
[[nodiscard]] AlVal xa_nte_kind_of(auto e, auto cx);
[[nodiscard]] AlVal xa_nte_call_kind(auto hn, auto e, auto cx);
[[nodiscard]] AlVal xa_nte_case_cls(auto cls, auto cx, auto acc);
[[nodiscard]] AlVal xa_nte_cond_cls(auto cls, auto cx, auto acc);
[[nodiscard]] AlVal xa_nte_cx_forget(auto cx, auto bs);
[[nodiscard]] AlVal xa_nte_forget_env(auto ns, auto env);
[[nodiscard]] AlVal xa_nte_letstar_binds(auto bs, auto cx, auto acc);
[[nodiscard]] AlVal xa_nte_cx_env_shad(auto cx, auto env, auto shad);
[[nodiscard]] AlVal xa_nte_let(auto e, auto cx);
[[nodiscard]] AlVal xa_nte_let_binds(auto bs, auto cx, auto acc);
[[nodiscard]] AlVal xa_nte_let_env(auto bs, auto env, auto cx);
[[nodiscard]] AlVal xa_nte_list(auto xs, auto cx, auto acc);
[[nodiscard]] AlVal xa_nte_unmark_list(auto xs, auto acc);
[[nodiscard]] AlVal xa_nte_live_ord(auto names, auto funs, auto hm, auto tops, auto exps);
[[nodiscard]] AlVal xa_nte_live_ord_loop(auto names, auto hm, auto refs, auto exps, auto acc);
[[nodiscard]] AlVal xa_nte_drop_refined(auto hm, auto st);
[[nodiscard]] AlVal xa_nte_drop_refined_loop(auto ks, auto hm, auto st);
[[nodiscard]] AlVal xa_nte_finish(auto mod);
[[nodiscard]] AlVal xa_nte_finish_funs(auto names, auto funs);
[[nodiscard]] AlVal xa_nte_lc_name_p(auto s);
[[nodiscard]] AlVal xa_nte_lc_names_p(auto xs);
[[nodiscard]] AlVal xa_nte_clean_p(auto stk);
[[nodiscard]] AlVal xa_nte_has_t21_marker_p(auto items);
[[nodiscard]] AlVal xa_nte_spell_list(auto xs, auto acc);
[[nodiscard]] AlVal xa_nte_rw_items_loop(auto items, auto tbl, auto acc);

/// True when stypes `st` declares at least one newtype, so the module needs erasure.
[[nodiscard]] AlVal xa_nte_needed_p(auto st) {
  return ((!al_is_null(st)) && (!(al_is_null(xa_sb_get_val(" ?nt", st)))));
}

/// Erased base code of newtype `n`, following its resolved raw base (`any` when unknown).
[[nodiscard]] AlVal xa_nte_name_code(auto n, auto st) {
  const auto rep = xa_nt_rep(n, st);
  if (al_is_null(rep)) {
    return int64_t{0};
  } else {
    return xa_nte_code(xa_norm_type_in(al_head(rep), st, true, nullptr, true), st);
  }
}

/// Nullable form of an erased code, mirroring `xa-norm-opt-type-in`.
[[nodiscard]] AlVal xa_nte_opt(auto c) {
  if (al_equal(c, int64_t{0}) || al_equal(c, "bool") || al_equal(c, "list")) {
    return c;
  } else if (al_equal(c, int64_t{1})) {
    return "opt:i64";
  } else if (al_is_str(c) && al_truthy(xa_typ_is_opt_p(c))) {
    return c;
  } else if (al_is_str(c)) {
    return al_cat("opt:", c);
  } else {
    return c;
  }
}

/// Erases one code: nominal strings, their nullable strings and every member of compound descriptors.
[[nodiscard]] AlVal xa_nte_code(auto c, auto st) {
  if (al_truthy(xa_nt_code_p(c))) {
    return xa_nte_name_code(xa_nt_code_name(c), st);
  } else if (al_is_str(c) && (al_len(c) > int64_t{7}) && al_string_eq_at(c, int64_t{0}, "opt:nt:")) {
    return xa_nte_opt(al_head(xa_nte_codes(al_list(al_sub(c, int64_t{4}, al_len(c))), st, nullptr)));
  } else if (al_is_pair(c) && (al_eq(al_head(c), al_sym("or")) || al_eq(al_head(c), al_sym("or-inf")))) {
    return xa_nte_union(al_head(c), xa_nte_codes(al_tail(c), st, nullptr));
  } else if (al_is_pair(c) && al_eq(al_head(c), al_sym("opt"))) {
    return al_cons(al_sym("opt"), al_head(xa_nte_codes(al_list(al_tail(c)), st, nullptr)));
  } else if (al_is_pair(c)) {
    return xa_nte_codes(c, st, nullptr);
  } else {
    return c;
  }
}

/// Erases each code of a list, keeping an improper tail.
[[nodiscard]] AlVal xa_nte_codes(auto xs, auto st, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xa_nte_code(xs, st));
  } else {
    return xa_nte_codes(al_tail(xs), st, al_cons(xa_nte_code(al_head(xs), st), acc));
  }
}

/// Re-normalizes an erased union: duplicates merge, an `any` member widens to `any`, one member stands alone.
[[nodiscard]] AlVal xa_nte_union(auto hd, auto ms) {
  const auto u = xa_nte_dedupe(ms, nullptr);
  if (!(al_is_null(al_member(int64_t{0}, u)))) {
    return int64_t{0};
  } else if (al_is_null(u)) {
    return int64_t{0};
  } else if (al_is_null(al_tail(u))) {
    return al_head(u);
  } else {
    return al_cons(hd, u);
  }
}

/// Members of `ms` without duplicates, in first-occurrence order.
[[nodiscard]] AlVal xa_nte_dedupe(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_truthy(al_member(al_head(ms), acc))) {
    return xa_nte_dedupe(al_tail(ms), acc);
  } else {
    return xa_nte_dedupe(al_tail(ms), al_cons(al_head(ms), acc));
  }
}

/// Erases the codes of every function-type entry `(params . ret)` of a table.
[[nodiscard]] AlVal xa_nte_ftab(auto ft, auto st) {
  if (al_is_null(ft)) {
    return ft;
  } else {
    return xa_nte_ftab_loop(al_map_keys(ft), ft, st);
  }
}

/// Loop of `xa-nte-ftab` over the table's keys.
[[nodiscard]] AlVal xa_nte_ftab_loop(auto ks, auto ft, auto st) {
  if (al_is_null(ks)) {
    return ft;
  } else {
    const auto e = al_get(ft, al_head(ks));
    return xa_nte_ftab_loop(
      al_tail(ks),
      al_if(al_is_pair(e), [&]() { return al_put(ft, al_head(ks), xa_nte_code(e, st)); }, [&]() { return ft; }),
      st
    );
  }
}

/// Erases the struct and ADT field codes of stypes (`struct:<n>`, `data:<n>`) and marks the module erased.
[[nodiscard]] AlVal xa_nte_st0(auto st) {
  return xa_sb_put(" ?nt_erased", true, xa_nte_st0_loop(al_map_keys(st), st, st));
}

/// Loop of `xa-nte-st0`; codes are read through the unerased table `st0`.
[[nodiscard]] AlVal xa_nte_st0_loop(auto ks, auto st, auto st0) {
  if (al_is_null(ks)) {
    return st;
  } else {
    const auto k = al_head(ks);
    return xa_nte_st0_loop(
      al_tail(ks),
      [&]() -> AlVal {
        if (al_is_str(k) &&
          (al_string_eq_at(k, int64_t{0}, "struct:") || al_string_eq_at(k, int64_t{0}, "data:"))) {
          return al_put(st, k, xa_nte_code(al_get(st, k), st0));
        } else {
          return st;
        }
      }(),
      st0
    );
  }
}

/// Newtype names recorded in stypes.
[[nodiscard]] AlVal xa_nte_names(auto st) {
  const auto ns = xa_sb_get_val(" ?nt_names", st);
  if (al_is_pair(ns)) {
    return ns;
  } else {
    return nullptr;
  }
}

/// Adds the four helpers of newtype `n` to helper map `hm` as `name -> (kind n code raw)`.
[[nodiscard]] AlVal xa_nte_add_helpers(auto n, auto st, auto hm) {
  const auto m = xa_sb_get_val(al_cat(" ?ntmeta:", n), st);
  const auto rep = xa_nt_rep(n, st);
  const auto fld = al_nth(int64_t{4}, m);
  const auto code = xa_nte_name_code(n, st);
  const auto raw = al_head(rep);
  const auto mp = xa_split_mod_prefix(n);
  const auto h1 = al_put(hm, al_cat(al_head(mp), al_cat("make-", al_tail(mp))), al_list(al_sym("mk"), n, code, raw));
  const auto h2 = al_put(h1, al_cat(n, al_cat("-", fld)), al_list(al_sym("acc"), n, code, raw));
  const auto h3 = al_put(h2, al_cat(n, al_cat("-with-", fld)), al_list(al_sym("with"), n, code, raw));
  if (al_truthy(al_nth(int64_t{2}, rep))) {
    return h3;
  } else {
    return al_put(h3, al_cat(n, "-p"), al_list(al_sym("pred"), n, code, raw));
  }
}

/// Helper map of every newtype in stypes.
[[nodiscard]] AlVal xa_nte_helpers(auto ns, auto st, auto hm) {
  if (al_is_null(ns)) {
    return hm;
  } else {
    return xa_nte_helpers(al_tail(ns), st, xa_nte_add_helpers(al_head(ns), st, hm));
  }
}

/// Adds the names a binding list or parameter list binds.
[[nodiscard]] AlVal xa_nte_bind_names(auto bs, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else if (al_is_sym(bs) && (!al_is_null(bs))) {
    return al_put(acc, al_string_downcase(al_str(bs)), true);
  } else if (al_is_null(al_is_pair(bs))) {
    return acc;
  } else if (al_is_sym(al_head(bs)) && (!al_is_null(al_head(bs)))) {
    return xa_nte_bind_names(
      al_tail(bs),
      al_put(acc, al_string_downcase(al_str(al_head(bs))), true)
    );
  } else if (al_is_pair(al_head(bs)) &&
    al_is_sym(al_head(al_head(bs))) &&
    (!al_is_null(al_head(al_head(bs))))) {
    return xa_nte_bind_names(
      al_tail(bs),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(bs)))), true)
    );
  } else {
    return xa_nte_bind_names(al_tail(bs), acc);
  }
}

/// True when expression `e` (already erased) statically has base kind `code` in context `cx`
/// (`(hm ft st pcodes lenv notc)`): literals, typed parameters, guard forms, known builtin and user results.
[[nodiscard]] AlVal xa_nte_known_p(auto e, auto code, auto cx) {
  return (al_equal(code, int64_t{0}) || al_equal(xa_nte_kind_of(e, cx), code));
}

/// Statically known base kind of an erased expression, or nil: fixnum, f64 and string literals (a BigInt literal
/// is not a fixnum), variables of the kind environment, guard forms, and known builtin and user results.
[[nodiscard]] AlVal xa_nte_kind_of(auto e, auto cx) {
  if (al_is_f64(e)) {
    return "f64";
  } else if (al_is_int(e)) {
    if (al_truthy(xa_fixnum_fits(e))) {
      return int64_t{1};
    } else {
      return nullptr;
    }
  } else if (al_is_str(e)) {
    return "str";
  } else if (al_is_sym(e) && (!al_is_null(e))) {
    return xa_sb_get_val(al_string_downcase(al_str(e)), al_nth(int64_t{4}, cx));
  } else if (al_is_null(al_is_pair(e))) {
    return nullptr;
  } else if (al_is_null(al_is_sym(al_head(e)))) {
    return nullptr;
  } else if (al_equal(al_str(al_head(e)), "quote") &&
    al_is_pair(al_tail(e)) &&
    (al_is_int(al_nth(int64_t{1}, e)) ||
      al_is_f64(al_nth(int64_t{1}, e)) ||
      al_is_str(al_nth(int64_t{1}, e)))) {
    return xa_nte_kind_of(al_nth(int64_t{1}, e), cx);
  } else if (al_equal(al_str(al_head(e)), "quote")) {
    return nullptr;
  } else {
    return xa_nte_call_kind(al_string_downcase(al_str(al_head(e))), e, cx);
  }
}

/// Call arm of `xa-nte-kind-of`: a guard identity, a user function or builtin result code.
[[nodiscard]] AlVal xa_nte_call_kind(auto hn, auto e, auto cx) {
  const auto fe = xa_sb_get_val(hn, al_nth(int64_t{1}, cx));
  if (al_equal(hn, "__xa_ntguard")) {
    return al_nth(int64_t{1}, e);
  } else if (al_truthy(xa_sb_has_p(hn, al_nth(int64_t{6}, cx)))) {
    return nullptr;
  } else if (al_is_pair(fe)) {
    if (al_equal(al_tail(fe), int64_t{0})) {
      return nullptr;
    } else {
      return al_tail(fe);
    }
  } else if (!(al_is_null(xa_sb_get_val(hn, al_nth(int64_t{0}, cx))))) {
    return nullptr;
  } else {
    const auto bt = xa_typ_builtin_ret(xa_bi_name(hn), xa_list_len(al_tail(e)));
    if (al_equal(bt, int64_t{0}) || al_is_pair(bt)) {
      return nullptr;
    } else {
      return bt;
    }
  }
}

/// Guard identity for an erased helper operand: the operand itself when its kind is known, else a let-bound
/// representation test raising the AIR entry-guard error.
[[nodiscard]] AlVal xa_nte_guard_expr(auto e, auto code, auto raw, auto cx) {
  if (al_truthy(xa_nte_known_p(e, code, cx))) {
    return e;
  } else {
    const auto g = al_sym("__xa_ntg");
    return al_list(
      al_sym("__xa_ntguard"),
      code,
      al_list(
        al_sym("let"),
        al_list(al_list(g, e)),
        al_list(
          al_sym("if"),
          xa_nt_rep_test(g, raw, al_nth(int64_t{2}, cx)),
          g,
          sexp(al_sym("__xa_b_error"), "Runtime type error\n")
        )
      )
    );
  }
}

/// Rewrites one helper call (exact arity) into its guard identity, or nil to keep the call.
[[nodiscard]] AlVal xa_nte_call(auto h, auto args, auto cx) {
  const auto kind = al_nth(int64_t{0}, h);
  const auto code = al_nth(int64_t{2}, h);
  const auto raw = al_nth(int64_t{3}, h);
  const auto n = xa_list_len(args);
  if (al_eq(kind, al_sym("mk")) && al_equal(n, int64_t{1})) {
    return xa_nte_guard_expr(al_head(args), code, raw, cx);
  } else if (al_eq(kind, al_sym("acc")) && al_equal(n, int64_t{1})) {
    return xa_nte_guard_expr(al_head(args), code, raw, cx);
  } else if (al_eq(kind, al_sym("with")) && al_equal(n, int64_t{2})) {
    const auto u = xa_nte_guard_expr(al_head(args), code, raw, cx);
    const auto v = xa_nte_guard_expr(al_nth(int64_t{1}, args), code, raw, cx);
    if (al_is_sym(u) || al_is_int(u) || al_is_str(u)) {
      return v;
    } else {
      return al_list(al_sym("let"), al_list(al_list(al_sym("__xa_ntu0"), u)), v);
    }
  } else if (al_eq(kind, al_sym("pred")) && al_equal(n, int64_t{1})) {
    const auto a = al_head(args);
    if (al_is_sym(a) && (!al_is_null(a))) {
      return xa_nt_rep_test(a, raw, al_nth(int64_t{2}, cx));
    } else {
      return al_list(
        al_sym("let"),
        al_list(al_list(al_sym("__xa_ntg"), a)),
        xa_nt_rep_test(al_sym("__xa_ntg"), raw, al_nth(int64_t{2}, cx))
      );
    }
  } else {
    return nullptr;
  }
}

/// Erases one expression: casts vanish, unshadowed helper calls become guard identities, quoted data, vector literals,
/// and `case` datum keys are kept verbatim, and `cond` clauses are erased element by element.
[[nodiscard]] AlVal xa_nte_expr(auto e, auto cx) {
  if (al_is_null(al_is_pair(e))) {
    return e;
  } else if (al_is_null(al_is_sym(al_head(e)))) {
    return xa_nte_list(e, cx, nullptr);
  } else if (al_is_null(al_head(e))) {
    return xa_nte_list(e, cx, nullptr);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return e;
    } else if (al_truthy(xa_nt_cast_head_p(hn)) &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e)))) {
      return xa_nte_expr(al_nth(int64_t{2}, e), cx);
    } else if (al_equal(hn, "case") && al_is_pair(al_tail(e))) {
      return al_cons(al_head(e), al_cons(al_head(xa_nte_list(al_list(al_nth(int64_t{1}, e)), cx, nullptr)), xa_nte_case_cls(al_tail(al_tail(e)), cx, nullptr)));
    } else if (al_equal(hn, "cond")) {
      return al_cons(al_head(e), xa_nte_cond_cls(al_tail(e), cx, nullptr));
    } else if (al_equal(hn, "let") &&
      al_is_pair(al_tail(e)) &&
      al_truthy(xa_asm_proper_list_p(al_nth(int64_t{1}, e)))) {
      return xa_nte_let(e, cx);
    } else if (al_equal(hn, "let*") &&
      al_is_pair(al_tail(e)) &&
      al_truthy(xa_asm_proper_list_p(al_nth(int64_t{1}, e)))) {
      const auto r = xa_nte_letstar_binds(al_nth(int64_t{1}, e), cx, nullptr);
      return al_cons(al_head(e), al_cons(al_head(r), xa_nte_list(al_tail(al_tail(e)), al_tail(r), nullptr)));
    } else if (al_truthy(xa_str_in(hn, "lambda", "fn-lambda")) && al_is_pair(al_tail(e))) {
      return al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), xa_nte_list(al_tail(al_tail(e)), xa_nte_cx_forget(cx, al_nth(int64_t{1}, e)), nullptr)));
    } else if (al_truthy(xa_str_in(hn, "mv-let", "bind", "multiple-value-bind")) &&
      al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e)))) {
      return al_cons(al_head(e), al_cons(al_nth(int64_t{1}, e), al_cons(al_head(xa_nte_list(al_list(al_nth(int64_t{2}, e)), cx, nullptr)), xa_nte_list(
        al_tail(al_tail(al_tail(e))),
        xa_nte_cx_forget(cx, al_nth(int64_t{1}, e)),
        nullptr
      ))));
    } else {
      const auto h = xa_sb_get_val(hn, al_nth(int64_t{0}, cx));
      const auto args = xa_nte_list(al_tail(e), cx, nullptr);
      const auto r = al_if((al_is_pair(h) && al_is_null(xa_sb_has_p(hn, al_nth(int64_t{6}, cx)))), [&]() { return xa_nte_call(h, args, cx); }, [&]() { return nullptr; });
      if (al_is_null(r)) {
        return al_cons(al_head(e), args);
      } else {
        return r;
      }
    }
  }
}

/// Erases `case` clause bodies while keeping each clause's datum key head verbatim.
[[nodiscard]] AlVal xa_nte_case_cls(auto cls, auto cx, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xa_rev_prepend(acc, cls);
  } else if (al_is_pair(al_head(cls)) && al_truthy(xa_asm_proper_list_p(al_head(cls)))) {
    return xa_nte_case_cls(
      al_tail(cls),
      cx,
      al_cons(al_cons(al_head(al_head(cls)), xa_nte_list(al_tail(al_head(cls)), cx, nullptr)), acc)
    );
  } else {
    return xa_nte_case_cls(al_tail(cls), cx, al_cons(al_head(cls), acc));
  }
}

/// Erases each test and body expression of `cond` clauses without treating the clause pair as a call.
[[nodiscard]] AlVal xa_nte_cond_cls(auto cls, auto cx, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(cls))) {
    return xa_rev_prepend(acc, cls);
  } else if (al_is_pair(al_head(cls)) && al_truthy(xa_asm_proper_list_p(al_head(cls)))) {
    return xa_nte_cond_cls(al_tail(cls), cx, al_cons(xa_nte_list(al_head(cls), cx, nullptr), acc));
  } else {
    return xa_nte_cond_cls(al_tail(cls), cx, al_cons(al_head(cls), acc));
  }
}

/// Context `cx` with the names a binder list binds removed from the kind environment and added to lexical shadows.
[[nodiscard]] AlVal xa_nte_cx_forget(auto cx, auto bs) {
  const auto env = xa_nte_forget_env(al_map_keys(xa_nte_bind_names(bs, AlMap{})), al_nth(int64_t{4}, cx));
  const auto shad = xa_nte_bind_names(bs, al_nth(int64_t{6}, cx));
  return al_list(
    al_nth(int64_t{0}, cx),
    al_nth(int64_t{1}, cx),
    al_nth(int64_t{2}, cx),
    al_nth(int64_t{3}, cx),
    env,
    al_nth(int64_t{5}, cx),
    shad
  );
}

/// Removes every name of `ns` from kind environment `env`.
[[nodiscard]] AlVal xa_nte_forget_env(auto ns, auto env) {
  if (al_is_null(ns) || al_is_null(env)) {
    return env;
  } else {
    return xa_nte_forget_env(al_tail(ns), al_del(env, al_head(ns)));
  }
}

/// Erases `let*` bindings in order, each initializer seeing the kinds and shadows of earlier binders; returns
/// `(bindings . cx)` with the body context.
[[nodiscard]] AlVal xa_nte_letstar_binds(auto bs, auto cx, auto acc) {
  if (al_is_null(al_is_pair(bs))) {
    return al_cons(xa_rev_prepend(acc, bs), cx);
  } else if (al_is_pair(al_head(bs)) && al_truthy(xa_asm_proper_list_p(al_head(bs)))) {
    const auto b = al_cons(al_head(al_head(bs)), xa_nte_list(al_tail(al_head(bs)), cx, nullptr));
    const auto nenv = xa_nte_let_env(al_list(b), al_nth(int64_t{4}, cx), cx);
    const auto nshad = xa_nte_bind_names(al_list(b), al_nth(int64_t{6}, cx));
    return xa_nte_letstar_binds(al_tail(bs), xa_nte_cx_env_shad(cx, nenv, nshad), al_cons(b, acc));
  } else {
    return xa_nte_letstar_binds(al_tail(bs), cx, al_cons(al_head(bs), acc));
  }
}

/// Context `cx` with updated kind environment `env` and lexical shadow set `shad`.
[[nodiscard]] AlVal xa_nte_cx_env_shad(auto cx, auto env, auto shad) {
  return al_list(
    al_nth(int64_t{0}, cx),
    al_nth(int64_t{1}, cx),
    al_nth(int64_t{2}, cx),
    al_nth(int64_t{3}, cx),
    env,
    al_nth(int64_t{5}, cx),
    shad
  );
}

/// Erases a `let`, recording each binder's known base kind and lexical shadow for the body.
[[nodiscard]] AlVal xa_nte_let(auto e, auto cx) {
  const auto bs = xa_nte_let_binds(al_nth(int64_t{1}, e), cx, nullptr);
  const auto lenv = xa_nte_let_env(bs, al_nth(int64_t{4}, cx), cx);
  const auto shad = xa_nte_bind_names(bs, al_nth(int64_t{6}, cx));
  const auto cx2 = al_list(
    al_nth(int64_t{0}, cx),
    al_nth(int64_t{1}, cx),
    al_nth(int64_t{2}, cx),
    al_nth(int64_t{3}, cx),
    lenv,
    al_nth(int64_t{5}, cx),
    shad
  );
  return al_cons(al_head(e), al_cons(bs, xa_nte_list(al_tail(al_tail(e)), cx2, nullptr)));
}

/// Erased binding list of a `let`.
[[nodiscard]] AlVal xa_nte_let_binds(auto bs, auto cx, auto acc) {
  if (al_is_null(bs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(bs)) && al_truthy(xa_asm_proper_list_p(al_head(bs)))) {
    return xa_nte_let_binds(
      al_tail(bs),
      cx,
      al_cons(al_cons(al_head(al_head(bs)), xa_nte_list(al_tail(al_head(bs)), cx, nullptr)), acc)
    );
  } else {
    return xa_nte_let_binds(al_tail(bs), cx, al_cons(al_head(bs), acc));
  }
}

/// Kind environment after a `let`: rebound names are forgotten, then two-element bindings whose erased initializer
/// has a statically known base kind (literal, guard, typed result) are recorded.
[[nodiscard]] AlVal xa_nte_let_env(auto bs, auto env, auto cx) {
  if (al_is_null(bs)) {
    return env;
  } else if (al_is_pair(al_head(bs)) &&
    al_is_sym(al_head(al_head(bs))) &&
    (!al_is_null(al_head(al_head(bs))))) {
    const auto nm = al_string_downcase(al_str(al_head(al_head(bs))));
    const auto init = al_if((al_is_pair(al_tail(al_head(bs))) && al_is_null(al_tail(al_tail(al_head(bs))))), [&]() { return al_nth(int64_t{1}, al_head(bs)); }, [&]() { return nullptr; });
    const auto k0 = al_if((al_is_pair(al_tail(al_head(bs))) && al_is_null(al_tail(al_tail(al_head(bs))))), [&]() { return xa_nte_kind_of(init, cx); }, [&]() { return nullptr; });
    const auto k = al_if(al_equal(k0, int64_t{0}), [&]() { return nullptr; }, [&]() { return k0; });
    return xa_nte_let_env(
      al_tail(bs),
      [&]() -> AlVal {
        if (al_is_null(k)) {
          if (al_is_null(env)) {
            return env;
          } else {
            return al_del(env, nm);
          }
        } else {
          return al_put(al_if(al_is_null(env), [&]() { return AlMap{}; }, [&]() { return env; }), nm, k);
        }
      }(),
      cx
    );
  } else {
    return xa_nte_let_env(al_tail(bs), env, cx);
  }
}

/// Erases each element of a list, keeping an improper tail.
[[nodiscard]] AlVal xa_nte_list(auto xs, auto cx, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_nte_list(al_tail(xs), cx, al_cons(xa_nte_expr(al_head(xs), cx), acc));
  }
}

/// Parameter kind environment `name -> erased code` of one function from its parameter list and erased codes.
[[nodiscard]] AlVal xa_nte_param_env(auto ps, auto codes, auto acc) {
  if (al_is_null(al_is_pair(ps)) || al_is_null(al_is_pair(codes))) {
    return acc;
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(p) && (!al_is_null(p))) {
        return al_string_downcase(al_str(p));
      } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
        return al_string_downcase(al_str(al_head(p)));
      } else {
        return nullptr;
      }
    }();
    return xa_nte_param_env(
      al_tail(ps),
      al_tail(codes),
      al_if((al_is_null(nm) || al_equal(al_head(codes), int64_t{0})), [&]() { return acc; }, [&]() { return al_put(acc, nm, al_head(codes)); })
    );
  }
}

/// Erases the bodies of every function in `names` (the record's slot 3 holds its body forms).
[[nodiscard]] AlVal xa_nte_funs(auto names, auto funs, auto hm, auto ft, auto st, auto notc) {
  if (al_is_null(names)) {
    return funs;
  } else {
    const auto frec = xa_sb_get_val(al_head(names), funs);
    if (al_is_null(al_is_pair(frec)) || al_is_null(al_is_pair(al_tail(al_tail(al_tail(frec)))))) {
      return xa_nte_funs(al_tail(names), funs, hm, ft, st, notc);
    } else {
      const auto fe = xa_sb_get_val(al_head(names), ft);
      const auto penv = xa_nte_param_env(
        al_nth(int64_t{2}, frec),
        al_if(al_is_pair(fe), [&]() { return al_head(fe); }, [&]() { return nullptr; }),
        AlMap{}
      );
      const auto shad = xa_nte_bind_names(al_nth(int64_t{2}, frec), AlMap{});
      const auto cx = al_list(hm, ft, st, nullptr, penv, notc, shad);
      const auto nbody = xa_nte_list(al_nth(int64_t{3}, frec), cx, nullptr);
      const auto nrec = al_cons(al_nth(int64_t{0}, frec), al_cons(al_nth(int64_t{1}, frec), al_cons(al_nth(int64_t{2}, frec), al_cons(nbody, al_tail(al_tail(al_tail(al_tail(frec))))))));
      return xa_nte_funs(al_tail(names), al_put(funs, al_head(names), nrec), hm, ft, st, notc);
    }
  }
}

/// Replaces the `__xa_ntguard` markers the rewriting left with their plain guard expressions.
[[nodiscard]] AlVal xa_nte_unmark(auto e) {
  if (al_is_null(al_is_pair(e))) {
    return e;
  } else if (al_is_sym(al_head(e)) && al_equal(al_str(al_head(e)), "quote")) {
    return e;
  } else if (al_is_sym(al_head(e)) && al_equal(al_str(al_head(e)), "__xa_ntguard")) {
    return xa_nte_unmark(al_nth(int64_t{2}, e));
  } else {
    return xa_nte_unmark_list(e, nullptr);
  }
}

/// List loop of `xa-nte-unmark`.
[[nodiscard]] AlVal xa_nte_unmark_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_nte_unmark_list(al_tail(xs), al_cons(xa_nte_unmark(al_head(xs)), acc));
  }
}

/// Erases a module whose stypes declare newtypes: tables, fixed-parameter codes, function bodies and top-level
/// forms; sets ` ?nt_erased`. `ft` and `st` are the tables to erase and store.
[[nodiscard]] AlVal xa_nte_cmod_with(auto mod, auto ft, auto st) {
  const auto hm = xa_nte_helpers(xa_nte_names(st), st, AlMap{});
  const auto notc = (!(al_is_null(xa_nth_safe(int64_t{6}, xa_cmod_cflags(mod)))));
  const auto keep = al_and(xa_cmod_contracts_p(mod), [&]() -> AlVal { return true; });
  const auto hm2 = al_if(al_truthy(keep), [&]() { return xa_nte_drop_refined(hm, st); }, [&]() { return hm; });
  const auto ft1 = xa_nte_ftab(ft, st);
  const auto funs = xa_nte_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), hm2, ft1, st, notc);
  const auto tops = xa_cmod_xcmtops(mod);
  const auto ntops = al_if(al_is_null(tops), [&]() { return tops; }, [&]() { return xa_nte_list(tops, al_list(hm2, ft1, st, nullptr, AlMap{}, notc, AlMap{}), nullptr); });
  const auto pfx = xa_cmod_xcmobjpfx(mod);
  const auto ord = al_if((al_is_str(pfx) && (al_len(pfx) > int64_t{0})), [&]() { return xa_cmod_xcmfunord(mod); }, [&]() { return xa_nte_live_ord(xa_cmod_xcmfunord(mod), funs, hm2, ntops, xa_cmod_xcmexports(mod)); });
  const auto v = al_tail(al_tail(al_tail(mod)));
  const auto fix = xa_cmod_xcmfixparams(mod);
  const auto mod1 = xa_cmod_with_v(
    mod,
    al_put(al_put(al_put(al_put(v, int64_t{0}, funs), int64_t{1}, ord), int64_t{4}, ntops), int64_t{17}, al_if(al_is_null(fix), [&]() { return fix; }, [&]() { return xa_nte_code(fix, st); }))
  );
  return xa_cmod_set_typtbl(mod1, al_list(ft1, xa_nte_st0(st)));
}

/// Adds every symbol name occurring in the forms of proper list `cur` (quoted data skipped) to set `acc`, keeping
/// the pending list tails on `stk` so a nested list costs one cons instead of one per element.
[[nodiscard]] AlVal xa_nte_syms(auto cur, auto stk, auto acc) {
  if (!al_is_pair(cur)) {
    if (al_is_null(stk)) {
      return acc;
    } else {
      return xa_nte_syms(al_head(stk), al_tail(stk), acc);
    }
  } else {
    const auto e = al_head(cur);
    if (al_is_sym(e) && (!al_is_null(e))) {
      return xa_nte_syms(al_tail(cur), stk, al_put(acc, al_string_downcase(al_str(e)), true));
    } else if (al_is_null(al_is_pair(e))) {
      return xa_nte_syms(al_tail(cur), stk, acc);
    } else if (al_is_sym(al_head(e)) && al_equal(al_str(al_head(e)), "quote")) {
      return xa_nte_syms(al_tail(cur), stk, acc);
    } else if (al_truthy(xa_asm_proper_list_p(e))) {
      return xa_nte_syms(
        e,
        al_if(al_is_null(al_tail(cur)), [&]() { return stk; }, [&]() { return al_cons(al_tail(cur), stk); }),
        acc
      );
    } else {
      return xa_nte_syms(al_tail(cur), stk, acc);
    }
  }
}

/// Symbols referenced by the bodies of the non-helper functions of `names`.
[[nodiscard]] AlVal xa_nte_ref_syms(auto names, auto funs, auto hm, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto frec = xa_sb_get_val(al_head(names), funs);
    return xa_nte_ref_syms(
      al_tail(names),
      funs,
      hm,
      al_if((al_truthy(xa_sb_has_p(al_head(names), hm)) || al_is_null(al_is_pair(frec))), [&]() { return acc; }, [&]() { return xa_nte_syms(al_list(al_nth(int64_t{3}, frec)), nullptr, acc); })
    );
  }
}

/// Function order without the erased helpers nothing references any more (exported helpers stay), so an erased
/// program carries no dead wrapper functions.
[[nodiscard]] AlVal xa_nte_live_ord(auto names, auto funs, auto hm, auto tops, auto exps) {
  const auto refs = xa_nte_ref_syms(names, funs, hm, xa_nte_syms(al_list(tops), nullptr, AlMap{}));
  return xa_nte_live_ord_loop(names, hm, refs, exps, nullptr);
}

/// Filter loop of `xa-nte-live-ord`.
[[nodiscard]] AlVal xa_nte_live_ord_loop(auto names, auto hm, auto refs, auto exps, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_sb_has_p(al_head(names), hm)) &&
    al_is_null(xa_sb_has_p(al_head(names), refs)) &&
    al_is_null(al_member(al_head(names), exps))) {
    return xa_nte_live_ord_loop(al_tail(names), hm, refs, exps, acc);
  } else {
    return xa_nte_live_ord_loop(al_tail(names), hm, refs, exps, al_cons(al_head(names), acc));
  }
}

/// Drops the helpers of refined newtypes from the rewrite map, so under `--check-contracts` they stay calls.
[[nodiscard]] AlVal xa_nte_drop_refined(auto hm, auto st) {
  return xa_nte_drop_refined_loop(al_map_keys(hm), hm, st);
}

/// Loop of `xa-nte-drop-refined`.
[[nodiscard]] AlVal xa_nte_drop_refined_loop(auto ks, auto hm, auto st) {
  if (al_is_null(ks)) {
    return hm;
  } else {
    const auto h = al_get(hm, al_head(ks));
    const auto m = xa_sb_get_val(al_cat(" ?ntmeta:", al_nth(int64_t{1}, h)), st);
    return xa_nte_drop_refined_loop(
      al_tail(ks),
      [&]() -> AlVal {
        if (al_is_pair(m) &&
          (!(al_is_null(al_nth(int64_t{5}, m)))) &&
          (!(al_eq(al_nth(int64_t{0}, h), al_sym("pred"))))) {
          return al_del(hm, al_head(ks));
        } else {
          return hm;
        }
      }(),
      st
    );
  }
}

/// Erases `mod` once (idempotent through ` ?nt_erased`); a module without newtypes is returned unchanged.
[[nodiscard]] AlVal xa_nte_cmod(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_is_null(xa_nte_needed_p(st)) || al_truthy(xa_sb_has_p(" ?nt_erased", st))) {
    return mod;
  } else {
    return xa_nte_finish(xa_nte_cmod_with(mod, al_head(tt), st));
  }
}

/// Removes the internal guard markers from the erased module's function bodies and top-level forms.
[[nodiscard]] AlVal xa_nte_finish(auto mod) {
  const auto funs = xa_nte_finish_funs(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod));
  const auto tops = xa_cmod_xcmtops(mod);
  const auto v = al_tail(al_tail(al_tail(mod)));
  return xa_cmod_with_v(
    mod,
    al_put(al_put(v, int64_t{0}, funs), int64_t{4}, al_if(al_is_null(tops), [&]() { return tops; }, [&]() { return xa_nte_unmark_list(tops, nullptr); }))
  );
}

/// Loop of `xa-nte-finish` over function records.
[[nodiscard]] AlVal xa_nte_finish_funs(auto names, auto funs) {
  if (al_is_null(names)) {
    return funs;
  } else {
    const auto frec = xa_sb_get_val(al_head(names), funs);
    return xa_nte_finish_funs(
      al_tail(names),
      al_if((al_is_pair(frec) && al_is_pair(al_tail(al_tail(al_tail(frec))))), [&]() { return al_put(funs, al_head(names), al_cons(al_nth(int64_t{0}, frec), al_cons(al_nth(int64_t{1}, frec), al_cons(al_nth(int64_t{2}, frec), al_cons(xa_nte_unmark_list(al_nth(int64_t{3}, frec), nullptr), al_tail(al_tail(al_tail(al_tail(frec))))))))); }, [&]() { return funs; })
    );
  }
}

/// True when a code tree still holds a nominal code.
[[nodiscard]] AlVal xa_nte_code_left_p(auto c) {
  return xa_nt_code_has_nt_p(c);
}

/// First function-type entry of `ks` that still holds a nominal code, or nil.
[[nodiscard]] AlVal xa_nte_ft_left(auto ks, auto ft) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xa_nte_code_left_p(al_get(ft, al_head(ks))))) {
    return al_head(ks);
  } else {
    return xa_nte_ft_left(al_tail(ks), ft);
  }
}

/// True when a form of proper list `cur` still holds a cast (quoted data skipped); pending list tails wait on `stk`,
/// so the walk conses once per nested list and converts each head symbol to a string once.
[[nodiscard]] AlVal xa_nte_cast_left_p(auto cur, auto stk) {
  if (!al_is_pair(cur)) {
    if (al_is_null(stk)) {
      return nullptr;
    } else {
      return xa_nte_cast_left_p(al_head(stk), al_tail(stk));
    }
  } else if (al_is_null(al_is_pair(al_head(cur)))) {
    return xa_nte_cast_left_p(al_tail(cur), stk);
  } else {
    const auto e = al_head(cur);
    const auto hs = al_if((al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_str(al_head(e)); }, [&]() { return nullptr; });
    if (al_equal(hs, "quote")) {
      return xa_nte_cast_left_p(al_tail(cur), stk);
    } else if (al_truthy(hs) && al_truthy(xa_nt_cast_head_p(hs))) {
      return true;
    } else if (al_truthy(xa_asm_proper_list_p(e))) {
      return xa_nte_cast_left_p(
        e,
        al_if(al_is_null(al_tail(cur)), [&]() { return stk; }, [&]() { return al_cons(al_tail(cur), stk); })
      );
    } else {
      return xa_nte_cast_left_p(al_tail(cur), stk);
    }
  }
}

/// First function of `names` whose body still holds a cast, or nil.
[[nodiscard]] AlVal xa_nte_fn_cast_left(auto names, auto funs) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto frec = xa_sb_get_val(al_head(names), funs);
    return al_and(
      al_is_pair(frec),
      [&]() -> AlVal {
        return xa_nte_cast_left_p(al_list(al_nth(int64_t{3}, frec)), nullptr);
      }
    );
  }())) {
    return al_head(names);
  } else {
    return xa_nte_fn_cast_left(al_tail(names), funs);
  }
}

/// Fails the build when a module with newtypes reaches a representation consumer unerased, or when any nominal
/// code or cast survived erasure.
[[nodiscard]] AlVal xa_nte_assert_done(auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  const auto ft = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(tt); });
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_is_null(xa_nte_needed_p(st))) {
    return mod;
  } else if (al_is_null(xa_sb_has_p(" ?nt_erased", st))) {
    throw std::runtime_error(al_str("Internal error: newtype erasure did not run"));
  } else {
    const auto fl = al_if(al_is_null(ft), [&]() { return nullptr; }, [&]() { return xa_nte_ft_left(al_map_keys(ft), ft); });
    const auto cl = xa_nte_fn_cast_left(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod));
    if (!al_is_null(fl)) {
      throw std::runtime_error(al_str(al_cat("Internal error: newtype code nt:", al_cat(fl, " survived erasure"))));
    } else if (!al_is_null(cl)) {
      throw std::runtime_error(al_str(al_cat("Internal error: newtype code nt:", al_cat(cl, " survived erasure"))));
    } else {
      return mod;
    }
  }
}

/// Shared frontend tail: with no newtype, today's `-O2` precheck, transforms and type pass byte for byte; with one,
/// nominal checks and erasure first, then a rebuilt `-O2` table, the `-O2` steps on the erased module and the
/// final type pass. Returns `(module . deferred-check)` like `xa-air-prep-cmod-tail`.
// effects: (!jit !try)
[[nodiscard]] AlVal xa_nte_stage(auto mod1c, auto mres0, auto o2, auto pre_done, auto defer_gtyp) {
  const auto tt = xa_cmod_typtbl(mod1c);
  const auto st = al_if(al_is_null(tt), [&]() { return nullptr; }, [&]() { return al_head(al_tail(tt)); });
  if (al_is_null(xa_nte_needed_p(st))) {
    const auto mod1pre = al_if(al_truthy(o2), [&]() { return xa_o2_precheck_mod_with(mod1c, mres0); }, [&]() { return mod1c; });
    const auto mod1t0 = al_if(al_truthy(o2), [&]() { return al_nth(int64_t{0}, xa_o2_transform_mod_mres_opts(mod1pre, mres0, pre_done)); }, [&]() { return mod1pre; });
    const auto mod1t = al_if(al_eq(o2, al_sym("size")), [&]() { return xa_cmod_set_o2(mod1t0, al_cons(al_sym("size"), al_tail(xa_cmod_xcmo2(mod1t0)))); }, [&]() { return mod1t0; });
    return xa_infer_types_mod_core(mod1t, (!al_truthy(pre_done)), true, defer_gtyp);
  } else {
    const auto notc = (!(al_is_null(xa_nth_safe(int64_t{6}, xa_cmod_cflags(mod1c)))));
    const auto mode = al_if(al_truthy(notc), [&]() { return xa_nte_cmod(mod1c); }, [&]() { return al_head(xa_infer_types_mod_core(mod1c, (!al_truthy(pre_done)), nullptr, nullptr)); });
    [[maybe_unused]] const auto _d = xa_nte_assert_done(mode);
    const auto mres1 = al_if(al_truthy(o2), [&]() { return xa_o2_mres_build(xa_cmod_xcmfunord(mode), xa_cmod_xcmfuns(mode), nullptr); }, [&]() { return nullptr; });
    const auto mod1pre = al_if(al_truthy(o2), [&]() { return xa_o2_precheck_mod_with(mode, mres1); }, [&]() { return mode; });
    const auto mod1t0 = al_if(al_truthy(o2), [&]() { return al_nth(int64_t{0}, xa_o2_transform_mod_mres_opts(mod1pre, mres1, true)); }, [&]() { return mod1pre; });
    const auto mod1t = al_if(al_eq(o2, al_sym("size")), [&]() { return xa_cmod_set_o2(mod1t0, al_cons(al_sym("size"), al_tail(xa_cmod_xcmo2(mod1t0)))); }, [&]() { return mod1t0; });
    const auto tr = xa_infer_types_mod_core(mod1t, nullptr, true, nullptr);
    return al_cons(xa_nte_assert_done(al_head(tr)), al_tail(tr));
  }
}

/// Validates a seven-element `(__xa_newtype_meta name ntparams tparams base field preds)` record.
[[nodiscard]] AlVal xa_nte_valid_meta_p(auto m) {
  return al_and(
    al_is_pair(m),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(m),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(m), int64_t{7}),
            [&]() -> AlVal {
              return al_and(
                xa_nte_lc_name_p(al_nth(int64_t{1}, m)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_int(al_nth(int64_t{2}, m)),
                    [&]() -> AlVal {
                      return al_and(
                        (al_nth(int64_t{2}, m) >= int64_t{0}),
                        [&]() -> AlVal {
                          return al_and(
                            xa_asm_proper_list_p(al_nth(int64_t{3}, m)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_list_len(al_nth(int64_t{3}, m)), al_nth(int64_t{2}, m)),
                                [&]() -> AlVal {
                                  return al_and(
                                    xa_nte_lc_names_p(al_nth(int64_t{3}, m)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_or(
                                          al_is_sym(al_nth(int64_t{4}, m)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_is_pair(al_nth(int64_t{4}, m)),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xa_asm_proper_list_p(al_nth(int64_t{4}, m)),
                                                  [&]() -> AlVal {
                                                    return al_is_sym(al_head(al_nth(int64_t{4}, m)));
                                                  }
                                                );
                                              }
                                            );
                                          }
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_is_null(al_nth(int64_t{4}, m)))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xa_nte_clean_p(al_list(al_nth(int64_t{4}, m))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xa_nte_lc_name_p(al_nth(int64_t{5}, m)),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_asm_proper_list_p(al_nth(int64_t{6}, m)),
                                                        [&]() -> AlVal {
                                                          return xa_nte_clean_p(al_list(al_nth(int64_t{6}, m)));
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

/// True for a non-empty lowercase name string.
[[nodiscard]] AlVal xa_nte_lc_name_p(auto s) {
  return (al_is_str(s) && (al_len(s) > int64_t{0}) && al_equal(al_string_downcase(s), s));
}

/// True when every element is a non-empty lowercase name string.
[[nodiscard]] AlVal xa_nte_lc_names_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(xa_nte_lc_name_p(al_head(xs)))) {
    return xa_nte_lc_names_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// True when a published form tree holds no internal `__xa_` symbol and no non-data atom.
[[nodiscard]] AlVal xa_nte_clean_p(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_nte_clean_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_string_eq_at(al_string_downcase(al_str(al_head(stk))), int64_t{0}, "__xa_")) {
    return nullptr;
  } else if (al_is_null(al_head(stk)) ||
    al_is_sym(al_head(stk)) ||
    al_is_int(al_head(stk)) ||
    al_is_str(al_head(stk))) {
    return xa_nte_clean_p(al_tail(stk));
  } else {
    return nullptr;
  }
}

/// Lowercased newtype names of the records among `metas` (raw meta forms).
[[nodiscard]] AlVal xa_nte_meta_names(auto metas, auto acc) {
  if (al_is_null(al_is_pair(metas))) {
    return acc;
  } else if (al_truthy(xa_nt_meta_form_p(al_head(metas)))) {
    return xa_nte_meta_names(al_tail(metas), al_cons(al_nth(int64_t{1}, al_head(metas)), acc));
  } else {
    return xa_nte_meta_names(al_tail(metas), acc);
  }
}

/// Lowercased symbol name with one leading `!` (unique) or `&` (borrow) sigil stripped, matching the linker's
/// `xal-t21a-strip-sigil`, so `&Buf` and `!Buf` mention newtype `buf`.
[[nodiscard]] AlVal xa_nte_strip_sigil(auto s) {
  if ((al_len(s) > int64_t{1}) &&
    (al_equal(al_sub(s, int64_t{0}, int64_t{1}), "!") ||
      al_equal(al_sub(s, int64_t{0}, int64_t{1}), "&"))) {
    return al_sub(s, int64_t{1}, al_len(s));
  } else {
    return s;
  }
}

/// True when a form tree mentions one of the newtype names `ns` as a symbol, bare or behind a `!` / `&` sigil (quoted
/// data included: signature stubs carry types only).
[[nodiscard]] AlVal xa_nte_mentions_p(auto stk, auto ns) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_truthy(al_member(xa_nte_strip_sigil(al_string_downcase(al_str(al_head(stk)))), ns))) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_nte_mentions_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      ns
    );
  } else {
    return xa_nte_mentions_p(al_tail(stk), ns);
  }
}

/// True when an interface needs the `(__xa_xif_feat "t21")` marker: it publishes a newtype record or a signature
/// that mentions a newtype (local or imported).
[[nodiscard]] AlVal xa_nte_iface_t21_p(auto pub_metas, auto defs, auto ns) {
  return al_or(
    (!(al_is_null(xa_nte_meta_names(pub_metas, nullptr)))),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(ns)),
        [&]() -> AlVal {
          return xa_nte_mentions_p(al_list(defs, pub_metas), ns);
        }
      );
    }
  );
}

/// True when one interface item is a Wave-T21 record: a newtype record, or a signature mentioning a newtype of `ns`.
[[nodiscard]] AlVal xa_nte_item_t21_p(auto it, auto ns) {
  if (al_truthy(xa_xif_item_kind_p(it, "xif-meta"))) {
    return al_or(
      xa_nt_meta_form_p(al_nth(int64_t{1}, it)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(ns)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_nth(int64_t{1}, it)),
              [&]() -> AlVal {
                return xa_nte_mentions_p(al_list(al_tail(al_nth(int64_t{1}, it))), ns);
              }
            );
          }
        );
      }
    );
  } else if (al_truthy(xa_xif_item_kind_p(it, "xif-sig"))) {
    return al_and(
      (!al_is_null(ns)),
      [&]() -> AlVal {
        return xa_nte_mentions_p(al_list(al_nth(int64_t{3}, it)), ns);
      }
    );
  } else {
    return nullptr;
  }
}

/// Newtype names published by the newtype records among interface items.
[[nodiscard]] AlVal xa_nte_item_names(auto items, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return acc;
  } else if (al_truthy(xa_xif_item_kind_p(al_head(items), "xif-meta")) &&
    al_truthy(xa_nt_meta_form_p(al_nth(int64_t{1}, al_head(items))))) {
    return xa_nte_item_names(
      al_tail(items),
      al_cons(al_nth(int64_t{1}, al_nth(int64_t{1}, al_head(items))), acc)
    );
  } else {
    return xa_nte_item_names(al_tail(items), acc);
  }
}

/// Group check over interface items: a Wave-T21 record outside any producer group, or inside a group whose
/// `(xif-unit <idx> <t21-p>)` boundary says nil, is rejected. Returns the items with the boundaries dropped.
[[nodiscard]] AlVal xa_nte_chk_groups(auto items, auto ns, auto cur, auto ok, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_xif_item_kind_p(al_head(items), "xif-unit"))) {
    const auto b = al_head(items);
    return xa_nte_chk_groups(
      al_tail(items),
      ns,
      al_if(al_is_pair(al_tail(b)), [&]() { return al_nth(int64_t{1}, b); }, [&]() { return "?"; }),
      (al_is_pair(al_tail(b)) &&
        al_is_pair(al_tail(al_tail(b))) &&
        (!(al_is_null(al_nth(int64_t{2}, b))))),
      acc
    );
  } else if (al_is_null(ok) && al_truthy(xa_nte_item_t21_p(al_head(items), ns))) {
    throw std::runtime_error(al_str(al_cat("cross-unit interface of ", al_cat(al_if(al_is_int(cur), [&]() { return al_str(cur); }, [&]() { return al_str(cur); }), " uses Wave-T21 records without the t21 marker"))));
  } else {
    return xa_nte_chk_groups(al_tail(items), ns, cur, ok, al_cons(al_head(items), acc));
  }
}

/// True when interface items carry at least one producer boundary.
[[nodiscard]] AlVal xa_nte_has_units_p(auto items) {
  if (al_is_null(al_is_pair(items))) {
    return nullptr;
  } else if (al_truthy(xa_xif_item_kind_p(al_head(items), "xif-unit"))) {
    return true;
  } else {
    return xa_nte_has_units_p(al_tail(items));
  }
}

/// Validates and flattens linker-provided interface items: without boundaries a list must hold no Wave-T21 record
/// unless it carries the t21 marker of a direct (single-producer) import; with boundaries every group is checked.
[[nodiscard]] AlVal xa_nte_items(auto items) {
  const auto ns = xa_nte_item_names(items, nullptr);
  if (al_truthy(xa_nte_has_units_p(items))) {
    return xa_nte_chk_groups(items, ns, "?", nullptr, nullptr);
  } else if (al_is_null(ns)) {
    return items;
  } else if (al_truthy(xa_nte_has_t21_marker_p(items))) {
    return items;
  } else {
    return xa_nte_chk_groups(items, ns, "?", nullptr, nullptr);
  }
}

/// True when interface items include the `(__xa_xif_feat "t21")` marker.
[[nodiscard]] AlVal xa_nte_has_t21_marker_p(auto items) {
  if (al_is_null(al_is_pair(items))) {
    return nullptr;
  } else if (al_truthy(xa_xif_item_kind_p(al_head(items), "xif-meta")) &&
    al_is_pair(al_nth(int64_t{1}, al_head(items))) &&
    al_is_sym(al_head(al_nth(int64_t{1}, al_head(items)))) &&
    al_equal(al_str(al_head(al_nth(int64_t{1}, al_head(items)))), "__xa_xif_feat") &&
    al_equal(al_tail(al_nth(int64_t{1}, al_head(items))), al_list("t21"))) {
    return true;
  } else {
    return xa_nte_has_t21_marker_p(al_tail(items));
  }
}

/// User spelling of a published signature: internal `(__xa_ntu N B)` prints as the bare affine `N` and
/// `(__xa_ntb N B)` as `&N`, so XIF1 text never carries internal heads.
[[nodiscard]] AlVal xa_nte_user_spell(auto e) {
  if (al_is_null(al_is_pair(e))) {
    return e;
  } else if (al_truthy(xa_nt_ntu_p(e))) {
    return al_nth(int64_t{1}, e);
  } else if (al_truthy(xa_nt_ntb_p(e))) {
    const auto r = al_nth(int64_t{1}, e);
    if (al_is_pair(r)) {
      return al_cons(al_sym(al_cat("&", al_str(al_head(r)))), al_tail(r));
    } else {
      return al_sym(al_cat("&", al_str(r)));
    }
  } else {
    return xa_nte_spell_list(e, nullptr);
  }
}

/// List loop of `xa-nte-user-spell`, keeping an improper tail.
[[nodiscard]] AlVal xa_nte_spell_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_nte_spell_list(al_tail(xs), al_cons(xa_nte_user_spell(al_head(xs)), acc));
  }
}

/// Ownership reconstruction for imported signatures: every `(xif-sig name arity stub)` stub has its `!N`, `&N` and
/// bare affine `N` types rewritten from the imported newtype records before slot extraction (no-op without one).
[[nodiscard]] AlVal xa_nte_rw_items(auto items, auto ifm) {
  if (al_is_null(xa_nte_meta_names(ifm, nullptr))) {
    return items;
  } else {
    return xa_nte_rw_items_loop(items, xa_nt_collect_bases(ifm, AlMap{}), nullptr);
  }
}

/// Loop of `xa-nte-rw-items`.
[[nodiscard]] AlVal xa_nte_rw_items_loop(auto items, auto tbl, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return al_reverse(acc);
  } else if (al_truthy(xa_xif_item_kind_p(al_head(items), "xif-sig")) &&
    al_is_pair(al_tail(al_tail(al_tail(al_head(items)))))) {
    const auto it = al_head(items);
    return xa_nte_rw_items_loop(
      al_tail(items),
      tbl,
      al_cons(al_list(
        al_head(it),
        al_nth(int64_t{1}, it),
        al_nth(int64_t{2}, it),
        xa_nt_rw_expr(al_nth(int64_t{3}, it), tbl)
      ), acc)
    );
  } else {
    return xa_nte_rw_items_loop(al_tail(items), tbl, al_cons(al_head(items), acc));
  }
}

