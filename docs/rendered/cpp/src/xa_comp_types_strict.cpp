// [Alien pure view (cpp) | 126 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_gtyp_absorb_opaque_loop(auto stk, auto subst, auto gid, auto n);
[[nodiscard]] AlVal xa_gtyp_pid_noms(auto keys, auto st0);
[[nodiscard]] AlVal xa_gtyp_pid_fix(auto decls, auto tbl);
[[nodiscard]] AlVal xa_gtyp_pid_pass(auto decls, auto tbl, auto moved, auto pend);
[[nodiscard]] AlVal xa_gtyp_fn_noms(auto keys, auto st0);
[[nodiscard]] AlVal xa_gtyp_fn_fix(auto decls, auto tbl);
[[nodiscard]] AlVal xa_gtyp_fn_pass(auto decls, auto tbl, auto moved, auto pend);
[[nodiscard]] AlVal xa_gtyp_any_fn_p(auto ts, auto subst);
[[nodiscard]] AlVal xa_gtyp_type_has_fn_p(auto t0, auto subst);
[[nodiscard]] AlVal xa_gtyp_nt_noms(auto keys, auto st0);
[[nodiscard]] AlVal xa_gtyp_nt_fix(auto decls, auto tbl, auto st0);
[[nodiscard]] AlVal xa_gtyp_nt_pass(auto decls, auto tbl, auto st0, auto moved, auto pend);
[[nodiscard]] AlVal xa_gtyp_any_nt_p(auto ts, auto st0);
[[nodiscard]] AlVal xa_gtyp_type_has_nt_p(auto t0, auto st0, auto subst);
[[nodiscard]] AlVal xa_gtyp_any_typed_pid_p(auto ts, auto subst);
[[nodiscard]] AlVal xa_gtyp_strict_pid_rebind_loop(auto stk, auto dyn, auto n, auto chg);
[[nodiscard]] AlVal xa_gtyp_strict_pid_bare_erasure_loop(auto stk, auto dyn, auto n);
[[nodiscard]] AlVal xa_gtyp_type_has_bare_pid_p(auto t0, auto subst);
[[nodiscard]] AlVal xa_gtyp_type_has_typed_pid_p(auto t0, auto subst);
[[nodiscard]] AlVal xa_gtyp_strict_pid_merge2(auto d1, auto d2, auto fb, auto dyn, auto strict_p);
[[nodiscard]] AlVal xa_gtyp_apply_args_opt(auto ft, auto rem_vals, auto rem_orig, auto env, auto state, auto dyn, auto spread_p);
[[nodiscard]] AlVal xa_gtyp_proper_list_tail_ok_p(auto t0, auto subst, auto strict_p, auto n);
[[nodiscard]] AlVal xa_gtyp_any_tp_p(auto ts, auto subst);
[[nodiscard]] AlVal xa_gtyp_close_or_join(auto ts, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_adt_const_slot(auto vars, auto idx, auto tmap, auto st0, auto state, auto dyn1);
[[nodiscard]] AlVal xa_gtyp_hlist_elem(auto lits, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_pair_spine(auto t0, auto subst, auto acc);
[[nodiscard]] AlVal xa_gtyp_pair_elems(auto t0, auto state, auto subst);
[[nodiscard]] AlVal xa_gtrec_common_type_loop(auto fields, auto subst, auto acc);
[[nodiscard]] AlVal xa_gtyp_eval_vecref_or(auto hn, auto ms, auto t0, auto idx, auto args_orig, auto arg_vals, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eval_vecref_or_loop(auto hn, auto ms, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto acc);
[[nodiscard]] AlVal xa_gtyp_eval_vecset_or_loop(auto hn, auto ms, auto args_orig, auto arg_vals, auto state, auto dyn, auto acc);

/// Binds every unbound unification variable inside expected type `t2` to a fresh unforgeable opaque rigid type
/// `("tp" (nil . "#ap:<gid>"))` rather than gradual `any`, so a `--strict-types` `apply` mismatch on a rigid or
/// heterogeneous argument never erases the callee's return type into `any` and never collides with user names.
[[nodiscard]] AlVal xa_gtyp_absorb_opaque_deep(auto t2, auto dyn) {
  return xa_gtyp_absorb_opaque_loop(al_list(t2), al_head(dyn), al_tail(dyn), int64_t{0});
}

/// Worker of `xa-gtyp-absorb-opaque-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
[[nodiscard]] AlVal xa_gtyp_absorb_opaque_loop(auto stk, auto subst, auto gid, auto n) {
  if (al_is_null(stk)) {
    return al_cons(subst, gid);
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk(n, (int64_t{4} * xa_gtyp_size_lim()));
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(t0))) {
      return xa_gtyp_absorb_opaque_loop(rem, subst, gid, (n + int64_t{1}));
    } else if (al_equal(al_head(t0), "uv")) {
      return xa_gtyp_absorb_opaque_loop(
        rem,
        xa_avl_put(
          xa_gtyp_uv_key(al_nth(int64_t{1}, t0)),
          al_list("tp", al_cons(nullptr, al_cat("#ap:", al_str(gid)))),
          subst
        ),
        (gid + int64_t{1}),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      return xa_gtyp_absorb_opaque_loop(
        xa_rev_prepend(
          al_nth(int64_t{2}, t0),
          al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; })
        ),
        subst,
        gid,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_gtyp_absorb_opaque_loop(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        subst,
        gid,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_absorb_opaque_loop(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst,
        gid,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_absorb_opaque_loop(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        subst,
        gid,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_absorb_opaque_loop(
        al_cons(al_nth(int64_t{1}, t0), rem),
        subst,
        gid,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_absorb_opaque_loop(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        gid,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_absorb_opaque_loop(
        al_cons(al_nth(int64_t{2}, t0), rem),
        subst,
        gid,
        (n + int64_t{1})
      );
    } else {
      return xa_gtyp_absorb_opaque_loop(rem, subst, gid, (n + int64_t{1}));
    }
  }
}

/// Formats a rigid `"tp"` identifier: user names are strings, while derived opaque identifiers are `(root . path)` pairs
/// rendered in angle brackets (`<a#0>`, `<#ap:2>`) so diagnostics never visually alias user type-parameter names.
[[nodiscard]] AlVal xa_gtyp_tp_fmt_name(auto nm) {
  if (al_is_str(nm)) {
    return nm;
  } else if (al_is_pair(nm)) {
    return al_cat("<", al_cat(al_if(al_is_str(al_head(nm)), [&]() { return al_cat(al_head(nm), al_tail(nm)); }, [&]() { return al_tail(nm); }), ">"));
  } else {
    return "?";
  }
}

/// Extracts the root user type-parameter name from a rigid `"tp"` identifier (`("a" . "#0#v")` -> `"a"`, `"a"` -> `"a"`),
/// so effect-carrying marks in `" ?efftp"` apply to values unpacked from a refined rigid type parameter.
[[nodiscard]] AlVal xa_gtyp_tp_root_name(auto nm) {
  if (al_is_pair(nm)) {
    if (al_is_str(al_head(nm))) {
      return al_head(nm);
    } else {
      return "";
    }
  } else if (al_is_str(nm)) {
    return nm;
  } else {
    return "";
  }
}

/// True when `t0` names a user struct or ADT in `" ?pidnoms"` whose declared fields transitively carry a typed `(pid M)`.
[[nodiscard]] AlVal xa_gtyp_nom_pid_p(auto t0, auto subst) {
  const auto tbl = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?pidnoms"); });
  return al_and(
    (!al_is_null(tbl)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto nm = xa_gtyp_claim_nom_name(t0);
        return ((!al_is_null(nm)) && (!(al_is_null(al_get(tbl, nm)))));
      }();
    }
  );
}

/// `st0` with its typed-pid nominal table (`xa-gtyp-pid-noms` over `keys`) stored under `" ?pidnoms"` when non-empty.
[[nodiscard]] AlVal xa_gtyp_with_pid_noms(auto keys, auto st0) {
  const auto tbl = xa_gtyp_pid_noms(keys, st0);
  if (al_is_null(tbl)) {
    return st0;
  } else {
    return al_put(st0, " ?pidnoms", tbl);
  }
}

/// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a typed `(pid M)`.
[[nodiscard]] AlVal xa_gtyp_pid_noms(auto keys, auto st0) {
  const auto decls = xa_gtyp_claim_decls(keys, st0, nullptr);
  if (al_is_null(decls)) {
    return nullptr;
  } else {
    return xa_gtyp_pid_fix(decls, nullptr);
  }
}

/// Fixpoint loop of `xa-gtyp-pid-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
[[nodiscard]] AlVal xa_gtyp_pid_fix(auto decls, auto tbl) {
  const auto r = xa_gtyp_pid_pass(decls, tbl, nullptr, nullptr);
  if (al_truthy(al_nth(int64_t{0}, r))) {
    return xa_gtyp_pid_fix(al_nth(int64_t{2}, r), al_nth(int64_t{1}, r));
  } else {
    return tbl;
  }
}

/// One pass of `xa-gtyp-pid-fix`, returning `(moved-p tbl pending)`.
[[nodiscard]] AlVal xa_gtyp_pid_pass(auto decls, auto tbl, auto moved, auto pend) {
  if (al_is_null(decls)) {
    return al_list(moved, tbl, pend);
  } else {
    const auto d = al_head(decls);
    const auto s0 = xa_avl_put(" ?pidnoms", tbl, nullptr);
    if (al_truthy(xa_gtyp_any_typed_pid_p(al_tail(d), s0))) {
      return xa_gtyp_pid_pass(al_tail(decls), xa_avl_put(al_head(d), true, tbl), true, pend);
    } else {
      return xa_gtyp_pid_pass(al_tail(decls), tbl, moved, al_cons(d, pend));
    }
  }
}

/// True when `t0` names a user struct or ADT in `" ?fnnoms"` whose declared fields transitively carry a function type.
[[nodiscard]] AlVal xa_gtyp_nom_fn_p(auto t0, auto subst) {
  const auto tbl = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?fnnoms"); });
  return al_and(
    (!al_is_null(tbl)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto nm = xa_gtyp_claim_nom_name(t0);
        return ((!al_is_null(nm)) && (!(al_is_null(al_get(tbl, nm)))));
      }();
    }
  );
}

/// `st0` with its function-carrying nominal table (`xa-gtyp-fn-noms` over `keys`) stored under `" ?fnnoms"` when non-empty.
[[nodiscard]] AlVal xa_gtyp_with_fn_noms(auto keys, auto st0) {
  const auto tbl = xa_gtyp_fn_noms(keys, st0);
  if (al_is_null(tbl)) {
    return st0;
  } else {
    return al_put(st0, " ?fnnoms", tbl);
  }
}

/// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a `fn` type.
[[nodiscard]] AlVal xa_gtyp_fn_noms(auto keys, auto st0) {
  const auto decls = xa_gtyp_claim_decls(keys, st0, nullptr);
  if (al_is_null(decls)) {
    return nullptr;
  } else {
    return xa_gtyp_fn_fix(decls, nullptr);
  }
}

/// Fixpoint loop of `xa-gtyp-fn-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
[[nodiscard]] AlVal xa_gtyp_fn_fix(auto decls, auto tbl) {
  const auto r = xa_gtyp_fn_pass(decls, tbl, nullptr, nullptr);
  if (al_truthy(al_nth(int64_t{0}, r))) {
    return xa_gtyp_fn_fix(al_nth(int64_t{2}, r), al_nth(int64_t{1}, r));
  } else {
    return tbl;
  }
}

/// One pass of `xa-gtyp-fn-fix`, returning `(moved-p tbl pending)`.
[[nodiscard]] AlVal xa_gtyp_fn_pass(auto decls, auto tbl, auto moved, auto pend) {
  if (al_is_null(decls)) {
    return al_list(moved, tbl, pend);
  } else {
    const auto d = al_head(decls);
    const auto s0 = xa_avl_put(" ?fnnoms", tbl, nullptr);
    if (al_truthy(xa_gtyp_any_fn_p(al_tail(d), s0))) {
      return xa_gtyp_fn_pass(al_tail(decls), xa_avl_put(al_head(d), true, tbl), true, pend);
    } else {
      return xa_gtyp_fn_pass(al_tail(decls), tbl, moved, al_cons(d, pend));
    }
  }
}

/// True when any type term in `ts` contains a function type (directly or inside a nominal's fields).
[[nodiscard]] AlVal xa_gtyp_any_fn_p(auto ts, auto subst) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_type_has_fn_p(al_head(ts), subst))) {
    return true;
  } else {
    return xa_gtyp_any_fn_p(al_tail(ts), subst);
  }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is a function type or a nominal carrying one.
[[nodiscard]] AlVal xa_gtyp_type_has_fn_loop(auto stk, auto subst) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_null(d)) {
      return xa_gtyp_type_has_fn_loop(rem, subst);
    } else if (al_is_str(d)) {
      if (al_truthy(xa_gtyp_nom_fn_p(d, subst))) {
        return true;
      } else {
        return xa_gtyp_type_has_fn_loop(rem, subst);
      }
    } else if (!al_is_pair(d)) {
      return xa_gtyp_type_has_fn_loop(rem, subst);
    } else if (al_equal(al_head(d), "fn")) {
      return true;
    } else if (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) {
      if (al_truthy(xa_gtyp_nom_fn_p(d, subst))) {
        return true;
      } else {
        const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, d), rem);
        const auto lits = xa_nth_safe(int64_t{3}, d);
        const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
        return xa_gtyp_type_has_fn_loop(s2, subst);
      }
    } else if (al_equal(al_head(d), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, d);
      return xa_gtyp_type_has_fn_loop(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst
      );
    } else if (al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_fn_loop(al_cons(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_type_has_fn_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      return xa_gtyp_type_has_fn_loop(al_cons(al_nth(int64_t{2}, d), rem), subst);
    } else if (al_equal(al_head(d), "u") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_fn_loop(
        al_cons(al_nth(int64_t{1}, d), al_cons(al_nth(int64_t{2}, d), rem)),
        subst
      );
    } else if (al_equal(al_head(d), "values") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_fn_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else {
      return xa_gtyp_type_has_fn_loop(rem, subst);
    }
  }
}

/// True iff type term `t0` contains a `fn` type directly or inside a container or user nominal's declared fields.
[[nodiscard]] AlVal xa_gtyp_type_has_fn_p(auto t0, auto subst) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_is_null(d)) {
    return nullptr;
  } else if (al_is_str(d)) {
    return xa_gtyp_nom_fn_p(d, subst);
  } else if (!al_is_pair(d)) {
    return nullptr;
  } else {
    return xa_gtyp_type_has_fn_loop(al_list(d), subst);
  }
}

/// True when `t0` names a user struct or ADT in `" ?ntnoms"` whose declared fields transitively carry a newtype.
[[nodiscard]] AlVal xa_gtyp_nom_nt_p(auto t0, auto st0) {
  const auto tbl = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?ntnoms", st0); });
  return al_and(
    (!al_is_null(tbl)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto nm = xa_gtyp_claim_nom_name(t0);
        return ((!al_is_null(nm)) && (!(al_is_null(al_get(tbl, nm)))));
      }();
    }
  );
}

/// `st0` with its newtype-carrying nominal table (`xa-gtyp-nt-noms` over `keys`) stored under `" ?ntnoms"` when non-empty.
[[nodiscard]] AlVal xa_gtyp_with_nt_noms(auto keys, auto st0) {
  if (al_is_null(xa_nte_needed_p(st0))) {
    return st0;
  } else {
    const auto tbl = xa_gtyp_nt_noms(keys, st0);
    if (al_is_null(tbl)) {
      return st0;
    } else {
      return al_put(st0, " ?ntnoms", tbl);
    }
  }
}

/// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a nominal newtype.
[[nodiscard]] AlVal xa_gtyp_nt_noms(auto keys, auto st0) {
  const auto decls = xa_gtyp_claim_decls(keys, st0, nullptr);
  if (al_is_null(decls)) {
    return nullptr;
  } else {
    return xa_gtyp_nt_fix(decls, nullptr, st0);
  }
}

/// Fixpoint loop of `xa-gtyp-nt-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
[[nodiscard]] AlVal xa_gtyp_nt_fix(auto decls, auto tbl, auto st0) {
  const auto r = xa_gtyp_nt_pass(decls, tbl, st0, nullptr, nullptr);
  if (al_truthy(al_nth(int64_t{0}, r))) {
    return xa_gtyp_nt_fix(al_nth(int64_t{2}, r), al_nth(int64_t{1}, r), st0);
  } else {
    return tbl;
  }
}

/// One pass of `xa-gtyp-nt-fix`, returning `(moved-p tbl pending)`.
[[nodiscard]] AlVal xa_gtyp_nt_pass(auto decls, auto tbl, auto st0, auto moved, auto pend) {
  if (al_is_null(decls)) {
    return al_list(moved, tbl, pend);
  } else {
    const auto d = al_head(decls);
    const auto st1 = al_if(al_is_null(tbl), [&]() { return st0; }, [&]() { return al_put(st0, " ?ntnoms", tbl); });
    if (al_truthy(xa_gtyp_any_nt_p(al_tail(d), st1))) {
      return xa_gtyp_nt_pass(al_tail(decls), xa_avl_put(al_head(d), true, tbl), st0, true, pend);
    } else {
      return xa_gtyp_nt_pass(al_tail(decls), tbl, st0, moved, al_cons(d, pend));
    }
  }
}

/// True when any type term in `ts` contains a nominal newtype (directly or inside a nominal's declared fields).
[[nodiscard]] AlVal xa_gtyp_any_nt_p(auto ts, auto st0) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_type_has_nt_p(al_head(ts), st0, nullptr))) {
    return true;
  } else {
    return xa_gtyp_any_nt_p(al_tail(ts), st0);
  }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is an erased newtype (`nt:` code,
/// generic newtype application, or a user nominal whose declared fields transitively carry a newtype).
[[nodiscard]] AlVal xa_gtyp_type_has_nt_loop(auto stk, auto st0, auto subst) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_null(d)) {
      return xa_gtyp_type_has_nt_loop(rem, st0, subst);
    } else if (al_is_str(d)) {
      if (al_truthy(xa_nt_code_p(d)) || al_truthy(xa_gtyp_nom_nt_p(d, st0))) {
        return true;
      } else {
        return xa_gtyp_type_has_nt_loop(rem, st0, subst);
      }
    } else if (!al_is_pair(d)) {
      return xa_gtyp_type_has_nt_loop(rem, st0, subst);
    } else if (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) {
      if ((al_is_str(al_nth(int64_t{1}, d)) && (!(al_is_null(xa_nt_rep(al_nth(int64_t{1}, d), st0))))) ||
        al_truthy(xa_gtyp_nom_nt_p(d, st0))) {
        return true;
      } else {
        const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, d), rem);
        const auto lits = xa_nth_safe(int64_t{3}, d);
        const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
        return xa_gtyp_type_has_nt_loop(s2, st0, subst);
      }
    } else if (al_equal(al_head(d), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, d);
      return xa_gtyp_type_has_nt_loop(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        st0,
        subst
      );
    } else if (al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_nt_loop(al_cons(al_nth(int64_t{1}, d), rem), st0, subst);
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_type_has_nt_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), st0, subst);
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      return xa_gtyp_type_has_nt_loop(al_cons(al_nth(int64_t{2}, d), rem), st0, subst);
    } else if (al_equal(al_head(d), "u") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_nt_loop(
        al_cons(al_nth(int64_t{1}, d), al_cons(al_nth(int64_t{2}, d), rem)),
        st0,
        subst
      );
    } else if (al_equal(al_head(d), "fn") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_nt_loop(
        al_cons(al_nth(int64_t{2}, d), xa_rev_prepend(al_nth(int64_t{1}, d), rem)),
        st0,
        subst
      );
    } else if (al_equal(al_head(d), "values") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_nt_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), st0, subst);
    } else {
      return xa_gtyp_type_has_nt_loop(rem, st0, subst);
    }
  }
}

/// True iff type term `t0` contains a nominal newtype anywhere inside it (directly or inside a user nominal's
/// declared fields; O(1) nil when the module declares no newtypes).
[[nodiscard]] AlVal xa_gtyp_type_has_nt_p(auto t0, auto st0, auto subst) {
  if (al_is_null(xa_nte_needed_p(st0))) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(t0, subst);
    if (al_is_null(d)) {
      return nullptr;
    } else if (al_is_str(d)) {
      return al_or(xa_nt_code_p(d), [&]() -> AlVal { return xa_gtyp_nom_nt_p(d, st0); });
    } else if (!al_is_pair(d)) {
      return nullptr;
    } else {
      return xa_gtyp_type_has_nt_loop(al_list(d), st0, subst);
    }
  }
}

/// True when any type term in `ts` contains a nominal newtype under substitution `subst`.
[[nodiscard]] AlVal xa_gtyp_any_nt_subst_p(auto ts, auto st0, auto subst) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_type_has_nt_p(al_head(ts), st0, subst))) {
    return true;
  } else {
    return xa_gtyp_any_nt_subst_p(al_tail(ts), st0, subst);
  }
}

/// True under `--strict-types` when either side of an incompatible join carries a nominal newtype, so the join
/// closes to `(or d1 d2)` instead of widening to gradual `any` (`ja`) and silently forging erased newtypes.
[[nodiscard]] AlVal xa_gtyp_strict_nt_split_p(auto d1, auto d2, auto subst) {
  return al_and(
    xa_gtyp_subst_strict_p(subst),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto st0 = xa_sb_get_val(" ?st0", subst);
        return al_and(
          (!al_is_null(st0)),
          [&]() -> AlVal {
            return al_or(
              xa_gtyp_type_has_nt_p(d1, st0, subst),
              [&]() -> AlVal {
                return xa_gtyp_type_has_nt_p(d2, st0, subst);
              }
            );
          }
        );
      }();
    }
  );
}

/// True under `--strict-types` when any slot type in `ts` carries a nominal newtype.
[[nodiscard]] AlVal xa_gtyp_strict_any_nt_p(auto ts, auto subst) {
  return al_and(
    xa_gtyp_subst_strict_p(subst),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto st0 = xa_sb_get_val(" ?st0", subst);
        return al_and(
          (!al_is_null(st0)),
          [&]() -> AlVal {
            return xa_gtyp_any_nt_subst_p(ts, st0, subst);
          }
        );
      }();
    }
  );
}

/// True under `--strict-types` when type `r` carries a typed `(pid M)`, nominal newtype, or function type that
/// container/control-flow lookups must preserve instead of erasing to gradual `any`.
[[nodiscard]] AlVal xa_gtyp_strict_keep_val_p(auto r, auto subst) {
  return al_and(
    xa_gtyp_subst_strict_p(subst),
    [&]() -> AlVal {
      return al_or(
        xa_gtyp_type_has_typed_pid_p(r, subst),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_strict_any_nt_p(al_list(r), subst),
            [&]() -> AlVal {
              return xa_gtyp_type_has_fn_p(r, subst);
            }
          );
        }
      );
    }
  );
}

/// True under `--strict-types` when any type in `ts` carries a typed `(pid M)`, nominal newtype, or function type.
[[nodiscard]] AlVal xa_gtyp_strict_any_keep_p(auto ts, auto subst) {
  return al_and(
    xa_gtyp_subst_strict_p(subst),
    [&]() -> AlVal {
      return al_or(
        xa_gtyp_any_typed_pid_p(ts, subst),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_strict_any_nt_p(ts, subst),
            [&]() -> AlVal {
              return xa_gtyp_any_fn_p(ts, subst);
            }
          );
        }
      );
    }
  );
}

/// Extracts `(keys . vals)` from a list of pair types `("g" "pair" (K V))`, returning nil if any element is not a 2-slot pair.
[[nodiscard]] AlVal xa_gtyp_pair_list_kvs(auto xs, auto subst, auto ks, auto vs) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(ks), al_reverse(vs));
  } else {
    const auto d = xa_gtyp_deref(al_head(xs), subst);
    if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      al_equal(al_nth(int64_t{1}, d), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
      return xa_gtyp_pair_list_kvs(
        al_tail(xs),
        subst,
        al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, d)), ks),
        al_cons(al_nth(int64_t{1}, al_nth(int64_t{2}, d)), vs)
      );
    } else {
      return nullptr;
    }
  }
}

/// Under `--strict-types`, types `(map-from-pairs xs)` on a heterogeneous pair list `("h" "list" lits)` by closing
/// the key and value unions into `(map K V)` instead of erasing to untyped `map`; returns nil when elements are not pairs.
[[nodiscard]] AlVal xa_gtyp_map_from_pairs_hlist(auto lits, auto state, auto dyn) {
  const auto kvs = xa_gtyp_pair_list_kvs(lits, al_head(dyn), nullptr, nullptr);
  if (al_is_null(kvs)) {
    return nullptr;
  } else {
    const auto kr = xa_gtyp_close_or_join(al_head(kvs), state, dyn);
    const auto vr = xa_gtyp_close_or_join(al_tail(kvs), state, al_tail(kr));
    return al_cons(al_list("g", "map", al_list(al_head(kr), al_head(vr))), al_tail(vr));
  }
}

/// Joins two bare type names `d1` and `d2`, closing incompatible newtype joins to `(or d1 d2)` under `--strict-types`.
[[nodiscard]] AlVal xa_gtyp_join_strs_strict(auto d1, auto d2, auto subst) {
  const auto jr = xa_gtyp_join_strs(d1, d2);
  if (al_is_null(jr) && al_truthy(xa_gtyp_strict_nt_split_p(d1, d2, subst))) {
    return xa_gtyp_mk_or_in(al_list(d1, d2), subst);
  } else {
    return xa_gtyp_join_keep_neg(jr, d1, d2, subst);
  }
}

/// Returns the flow-refined kind string of a refined rigid type parameter `("tp" name kind)`, else `nil`.
[[nodiscard]] AlVal xa_gtyp_tp_ref_kind(auto tp) {
  if (al_is_pair(tp) && al_equal(al_head(tp), "tp") && al_is_str(xa_nth_safe(int64_t{2}, tp))) {
    return al_nth(int64_t{2}, tp);
  } else {
    return nullptr;
  }
}

/// Builds an unforgeable derived opaque identifier `(root . path)` (always a pair, never equal to any user type-parameter
/// string) from rigid parameter `tp` and suffix `sfx`.
[[nodiscard]] AlVal xa_gtyp_tp_derive_id(auto tp, auto sfx) {
  const auto nm = al_nth(int64_t{1}, tp);
  if (al_is_pair(nm)) {
    return al_cons(al_head(nm), al_cat(al_tail(nm), sfx));
  } else {
    return al_cons(nm, sfx);
  }
}

/// Builds an opaque rigid element type derived from rigid parameter `tp` and tag `sfx` (e.g. `"#0"`, `"#e"`, `"#v"`),
/// keeping unpacked container elements and call results closed against `send`, `(pid M)`, and concrete forging.
[[nodiscard]] AlVal xa_gtyp_tp_elem(auto tp, auto sfx) {
  return al_list("tp", xa_gtyp_tp_derive_id(tp, sfx));
}

/// Builds a derived opaque container rigid type with flow-refined kind `rk` (e.g. `"vec"`, `"map"`, `"pair"`, `"pvec"`).
[[nodiscard]] AlVal xa_gtyp_tp_derived(auto tp, auto sfx, auto rk) {
  return al_list("tp", xa_gtyp_tp_derive_id(tp, sfx), rk);
}

/// True when refined kind `rk` is a scalar, packed numeric vector, or verified-safe concrete struct/ADT that cannot
/// carry an untyped `(pid M)` or closure payload, so directional upcasting and same-kind joins stay sound.
[[nodiscard]] AlVal xa_gtyp_tp_scalar_ref_p(auto rk) {
  return al_and(
    al_is_str(rk),
    [&]() -> AlVal {
      return al_or(
        xa_str_in(
          rk,
          "nil",
          "i64",
          "int",
          "num",
          "f64",
          "str",
          "sym",
          "slice",
          "strbuf",
          "ext-bytes",
          "mut-bytes",
          "i64-vec",
          "f64-vec",
          "f32-vec",
          "i32-vec",
          "u8-vec"
        ),
        [&]() -> AlVal {
          return xa_typ_is_struct_p(rk);
        }
      );
    }
  );
}

/// True when refined kind `rk` is a polymorphic container or callable (`pair`, `vec`, `map`, `pvec`, `future`, `fn`)
/// whose unpacked elements/results must stay opaque rigid types rather than erasing to gradual `any`.
[[nodiscard]] AlVal xa_gtyp_tp_poly_ref_p(auto rk) {
  return al_and(
    al_is_str(rk),
    [&]() -> AlVal {
      return xa_str_in(rk, "pair", "vec", "map", "pvec", "future", "fn");
    }
  );
}

/// True when `d` is an opaque derived element `("tp" (root . path))` or a polymorphic container/callable-refined rigid
/// parameter `("tp" a kind)`, whose incompatible branch joins must stay closed unions under `--strict-types`.
[[nodiscard]] AlVal xa_gtyp_tp_closed_join_p(auto d) {
  return al_and(
    al_is_pair(d),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(d), "tp"),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_tp_poly_ref_p(xa_gtyp_tp_ref_kind(d)),
            [&]() -> AlVal {
              return al_is_pair(al_nth(int64_t{1}, d));
            }
          );
        }
      );
    }
  );
}

/// Structural container view of a polymorphic refined rigid parameter `tp` against expected type `dk0`: under
/// `--strict-types` (`strict-p`), binds open element variables to unforgeable opaque derived rigid types instead of
/// absorbing `any`; in gradual mode, keeps `any` element slots for box-idiom parity (`"fn"` never upcasts to `(fn ...)`).
[[nodiscard]] AlVal xa_gtyp_tp_poly_view(auto tp, auto dk0, auto strict_p) {
  const auto rk = xa_gtyp_tp_ref_kind(tp);
  if (al_equal(rk, "pair")) {
    if (al_is_pair(dk0) &&
      al_equal(al_head(dk0), "g") &&
      al_equal(al_nth(int64_t{1}, dk0), "pair")) {
      return al_list(
        "g",
        "pair",
        al_if(al_truthy(strict_p), [&]() { return al_list(xa_gtyp_tp_elem(tp, "#0"), xa_gtyp_tp_elem(tp, "#1")); }, [&]() { return al_list(nullptr, nullptr); })
      );
    } else {
      return al_list(
        "g",
        "list",
        al_list(al_if(al_truthy(strict_p), [&]() { return xa_gtyp_tp_elem(tp, "#e"); }, [&]() { return nullptr; }))
      );
    }
  } else if (al_equal(rk, "vec")) {
    return al_list(
      "g",
      "vec",
      al_list(al_if(al_truthy(strict_p), [&]() { return xa_gtyp_tp_elem(tp, "#e"); }, [&]() { return nullptr; }))
    );
  } else if (al_equal(rk, "map")) {
    return al_list(
      "g",
      "map",
      al_if(al_truthy(strict_p), [&]() { return al_list(xa_gtyp_tp_elem(tp, "#k"), xa_gtyp_tp_elem(tp, "#v")); }, [&]() { return al_list(nullptr, nullptr); })
    );
  } else if (al_equal(rk, "pvec")) {
    return al_list(
      "g",
      "pvec",
      al_list(al_if(al_truthy(strict_p), [&]() { return xa_gtyp_tp_elem(tp, "#e"); }, [&]() { return nullptr; }))
    );
  } else if (al_equal(rk, "future")) {
    return al_list(
      "g",
      "future",
      al_list(al_if(al_truthy(strict_p), [&]() { return xa_gtyp_tp_elem(tp, "#v"); }, [&]() { return nullptr; }))
    );
  } else {
    return nullptr;
  }
}

/// Join two function types `d1`/`d2`: rejects unequal arities under `--strict-types`, meets parameters contravariantly,
/// joins effects, and continues on returns.
[[nodiscard]] AlVal xa_gtyp_join_fn(auto d1, auto d2, auto subst, auto kstk, auto dyn, auto n1, auto strict_p) {
  const auto p1 = al_nth(int64_t{1}, d1);
  const auto p2 = al_nth(int64_t{1}, d2);
  if (!(al_equal(xa_list_len(p1), xa_list_len(p2)))) {
    throw std::runtime_error(al_str(al_cat("Strict type error: branches join function types ", al_cat(xa_gtyp_fmt_eval(d1, subst, nullptr), al_cat(" and ", al_cat(xa_gtyp_fmt_eval(d2, subst, nullptr), " with different arities"))))));
  } else {
    const auto je = xa_gtyp_join_eff(xa_gtyp_fn_eff(d1), xa_gtyp_fn_eff(d2));
    const auto mp = xa_gtyp_meet_param_list(p1, p2, dyn, nullptr);
    if (!al_is_null(mp)) {
      return xa_gtyp_join_eval(
        al_nth(int64_t{2}, d1),
        al_nth(int64_t{2}, d2),
        al_cons(al_list(int64_t{2}, al_head(mp), je), kstk),
        al_tail(mp),
        n1,
        strict_p
      );
    } else if (al_truthy(xa_gtyp_subst_strict_p(subst))) {
      throw std::runtime_error(al_str(al_cat("Strict type error: branches join function types ", al_cat(xa_gtyp_fmt_eval(d1, subst, nullptr), al_cat(" and ", al_cat(xa_gtyp_fmt_eval(d2, subst, nullptr), " whose parameter types admit no common argument"))))));
    } else {
      return xa_gtyp_join_cont(xa_gtyp_join_keep_neg("fn", d1, d2, subst), kstk, dyn, n1, strict_p);
    }
  }
}

/// Explicit-stack verifier checking whether a concrete non-generic struct/ADT has only closed, pid-free,
/// function-free, future-free, effect-free field types across nested nominals so compiler-generated `<base>-p` can
/// soundly refine a rigid `("tp" a)` or `("tp" a "vec")` to `("tp" a "struct:<base>")`.
[[nodiscard]] AlVal xa_gtyp_struct_tp_safe_loop(auto stk, auto st0, auto subst, auto seen, auto n) {
  if (al_is_null(stk)) {
    return true;
  } else if (n > xa_gtyp_size_lim()) {
    return nullptr;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_null(t0) || al_equal(t0, "__err__") || al_equal(t0, "__het__")) {
      return nullptr;
    } else if (al_is_str(t0)) {
      if (al_truthy(xa_str_in(
        t0,
        "i64",
        "int",
        "num",
        "f64",
        "bool",
        "str",
        "sym",
        "slice",
        "strbuf",
        "ext-bytes",
        "mut-bytes",
        "nil",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec"
      ))) {
        return xa_gtyp_struct_tp_safe_loop(rem, st0, subst, seen, (n + int64_t{1}));
      } else if (al_truthy(xa_typ_is_struct_p(t0))) {
        const auto nm = al_sub(t0, int64_t{7}, al_len(t0));
        if (al_truthy(xa_sb_has_p(nm, seen))) {
          return xa_gtyp_struct_tp_safe_loop(rem, st0, subst, seen, (n + int64_t{1}));
        } else if (al_truthy(xa_gtyp_nom_claim_p(t0, subst))) {
          return nullptr;
        } else {
          const auto tm = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", nm), st0); });
          if (al_is_null(tm) || (al_nth(int64_t{0}, tm) > int64_t{0})) {
            return nullptr;
          } else {
            const auto raws = al_if(al_truthy(al_nth(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); });
            const auto fts = xa_gtyp_raw_list(raws, nullptr, st0, nullptr);
            return xa_gtyp_struct_tp_safe_loop(
              xa_rev_prepend(fts, rem),
              st0,
              subst,
              xa_sb_put(nm, true, seen),
              (n + int64_t{1})
            );
          }
        }
      } else {
        return nullptr;
      }
    } else if (!al_is_pair(t0)) {
      return nullptr;
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_struct_tp_safe_loop(
        al_cons(al_nth(int64_t{1}, t0), rem),
        st0,
        subst,
        seen,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_gtyp_or_p(t0))) {
      return xa_gtyp_struct_tp_safe_loop(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        st0,
        subst,
        seen,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_gtyp_vn_p(t0))) {
      return xa_gtyp_struct_tp_safe_loop(
        al_cons(al_nth(int64_t{2}, t0), rem),
        st0,
        subst,
        seen,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto nm = al_nth(int64_t{1}, t0);
      const auto as = al_nth(int64_t{2}, t0);
      if (al_truthy(xa_str_in(nm, "pid", "future"))) {
        return nullptr;
      } else if (al_truthy(xa_str_in(nm, "list", "vec", "pvec", "map", "pair", "tuple"))) {
        return xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(as, rem), st0, subst, seen, (n + int64_t{1}));
      } else if (al_truthy(xa_gtyp_nom_claim_p(t0, subst))) {
        return nullptr;
      } else if (al_truthy(xa_sb_has_p(nm, seen))) {
        return xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(as, rem), st0, subst, seen, (n + int64_t{1}));
      } else {
        const auto tm = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", nm), st0); });
        if (al_is_null(tm) ||
          al_truthy(xa_gtyp_tparams_has_eff_p(al_nth(int64_t{1}, tm))) ||
          (xa_list_len(as) < al_nth(int64_t{0}, tm))) {
          return nullptr;
        } else {
          const auto tmap = xa_ta_bind_submap(al_nth(int64_t{1}, tm), as, nullptr);
          const auto raws = al_if(al_truthy(al_nth(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); });
          const auto fts = xa_gtyp_raw_list(raws, tmap, st0, nullptr);
          return xa_gtyp_struct_tp_safe_loop(
            xa_rev_prepend(fts, xa_rev_prepend(as, rem)),
            st0,
            subst,
            xa_sb_put(nm, true, seen),
            (n + int64_t{1})
          );
        }
      }
    } else {
      return nullptr;
    }
  }
}

/// Reports whether compiler-generated `<base>-p` may refine a rigid `("tp" a)` or `("tp" a "vec")` to
/// `("tp" a "struct:<base>")`: `base` must be concrete (non-generic) with no effect claims, pids, closures,
/// futures, `any`, or bare containers anywhere in its transitive layout.
[[nodiscard]] AlVal xa_gtyp_struct_tp_narrow_ok_p(auto base, auto st0, auto subst) {
  return xa_gtyp_struct_tp_safe_loop(
    al_list(al_cat("struct:", base)),
    st0,
    subst,
    nullptr,
    int64_t{0}
  );
}

/// Maps a non-`pid` 1-arg builtin type predicate to the flow-refined kind string stored on `("tp" a kind)`;
/// returns `nil` for `pidp` (keeping `(pid M)` closed against generic erasure). `numberp` tests exact integers
/// (fixnum or BigInt, excluding `f64`), so it refines rigid type parameters to `"int"`; only `fixnump` yields `"i64"`.
[[nodiscard]] AlVal xa_gtyp_tp_pred_kind(auto bn) {
  if (al_equal(bn, "vecp") || al_equal(bn, "__xa_plain_vec_p")) {
    return "vec";
  } else if (al_equal(bn, "pairp")) {
    return "pair";
  } else if (al_equal(bn, "stringp")) {
    return "str";
  } else if (al_equal(bn, "fixnump")) {
    return "i64";
  } else if (al_equal(bn, "integerp")) {
    return "int";
  } else if (al_equal(bn, "numberp")) {
    return "int";
  } else if (al_equal(bn, "f64p")) {
    return "f64";
  } else if (al_equal(bn, "symbolp")) {
    return "sym";
  } else if (al_equal(bn, "slicep")) {
    return "slice";
  } else if (al_equal(bn, "strbufp")) {
    return "strbuf";
  } else if (al_equal(bn, "ext-bytes-p")) {
    return "ext-bytes";
  } else if (al_equal(bn, "mut-bytes-p")) {
    return "mut-bytes";
  } else if (al_equal(bn, "i64-vecp")) {
    return "i64-vec";
  } else if (al_equal(bn, "f64-vecp")) {
    return "f64-vec";
  } else if (al_equal(bn, "f32-vecp")) {
    return "f32-vec";
  } else if (al_equal(bn, "i32-vecp")) {
    return "i32-vec";
  } else if (al_equal(bn, "u8-vecp")) {
    return "u8-vec";
  } else if (al_equal(bn, "pvecp")) {
    return "pvec";
  } else if (al_equal(bn, "mapp")) {
    return "map";
  } else if (al_equal(bn, "functionp")) {
    return "fn";
  } else if (al_equal(bn, "futurep")) {
    return "future";
  } else {
    return nullptr;
  }
}

/// `--strict-types` closure of generic instantiation (rev sol2-r61 MED-2 & rev-1-r57 MED-3): unification binds a type
/// variable on first sight and only checks later arguments gradually against it, so `(pick c (self) p)` with
/// `p : (pid i64)` bound `a` to the bare `pid` of `(self)`, erasing the protocol of the result. When an argument
/// carries a typed pid, every variable whose binding holds a bare `pid` where an argument supplies `(pid M)` (across
/// containers, `fn`, `tuple`/`vec`, `or`, `values`, and `(? ...)`) is rebound to their strict join (the typed protocol
/// wins, as in container and branch joins), and the call is re-checked under the new bindings, so two different
/// protocols meeting through `(self)` are rejected as they are in any other argument order.
[[nodiscard]] AlVal xa_gtyp_strict_pid_fix(auto hn, auto args, auto exps, auto state, auto dyn) {
  if (al_truthy(al_at_c<10>(state)) && al_truthy(xa_gtyp_any_typed_pid_p(args, al_head(dyn)))) {
    const auto rb = xa_gtyp_strict_pid_rebind_loop(
      al_reverse(xa_gtyp_push_pairs(args, exps, nullptr)),
      dyn,
      int64_t{0},
      nullptr
    );
    if (al_is_null(al_head(rb))) {
      return dyn;
    } else {
      const auto dyn1 = al_tail(rb);
      const auto dyn1r = al_cons(xa_avl_put(" ?spid_rechk", true, al_head(dyn1)), al_tail(dyn1));
      const auto r = xa_gtyp_arg_pairs_fit(args, exps, dyn1r, int64_t{0});
      if (al_head(r) < int64_t{0}) {
        return al_cons(xa_avl_put(" ?spid_rechk", nullptr, al_head(al_tail(r))), al_tail(al_tail(r)));
      } else {
        return xa_gtyp_chk_arg_pairs_raise(hn, args, exps, state, dyn1r);
      }
    }
  } else {
    return dyn;
  }
}

/// True when any type term in `ts` contains a typed actor handle `(pid M)` (see `xa-gtyp-type-has-typed-pid-p`).
[[nodiscard]] AlVal xa_gtyp_any_typed_pid_p(auto ts, auto subst) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_type_has_typed_pid_p(al_head(ts), subst))) {
    return true;
  } else {
    return xa_gtyp_any_typed_pid_p(al_tail(ts), subst);
  }
}

/// Follows a unification-variable chain from `tp` to its last variable (the one holding a non-variable binding or
/// none), or nil when `tp` is not a variable.
[[nodiscard]] AlVal xa_gtyp_deref_last_uv(auto tp, auto subst) {
  if (al_is_pair(tp) && al_equal(al_head(tp), "uv")) {
    const auto val = al_get(subst, xa_gtyp_uv_key(al_nth(int64_t{1}, tp)));
    if (al_is_pair(val) && al_equal(al_head(val), "uv")) {
      return xa_gtyp_deref_last_uv(val, subst);
    } else {
      return tp;
    }
  } else {
    return nullptr;
  }
}

/// Pushes `(da . k)` for every union member `k` in `ks` compatible with `da` under `dyn` onto `stk`.
[[nodiscard]] AlVal xa_gtyp_push_or_compat_loop(auto da, auto ks, auto dyn, auto stk) {
  if (al_is_null(ks)) {
    return stk;
  } else {
    const auto k = al_head(ks);
    if (al_truthy(al_head(xa_gtyp_compat_one(da, k, dyn)))) {
      return xa_gtyp_push_or_compat_loop(da, al_tail(ks), dyn, al_cons(al_cons(da, k), stk));
    } else {
      return xa_gtyp_push_or_compat_loop(da, al_tail(ks), dyn, stk);
    }
  }
}

/// Pushes compatible `(d . k)` pairs for every typed-pid-carrying member `d` of union `ds` against union `ks`.
[[nodiscard]] AlVal xa_gtyp_push_or_pairs_loop(auto ds, auto ks, auto dyn, auto stk) {
  if (al_is_null(ds)) {
    return stk;
  } else {
    const auto d = al_head(ds);
    if (al_truthy(xa_gtyp_type_has_typed_pid_p(d, al_head(dyn)))) {
      return xa_gtyp_push_or_pairs_loop(
        al_tail(ds),
        ks,
        dyn,
        xa_gtyp_push_or_compat_loop(d, ks, dyn, stk)
      );
    } else {
      return xa_gtyp_push_or_pairs_loop(al_tail(ds), ks, dyn, stk);
    }
  }
}

/// Explicit-stack walk of `(actual . expected)` argument pairs for `xa-gtyp-strict-pid-fix`: descends through matching
/// `(? T)`, `fn`, `values`, `or`, `tuple`/`vec`/`h`, `list`/`pair` and generic container shapes, and rebinds each type
/// variable of the expected side whose binding holds a bare `pid` while the actual side holds a typed pid to their
/// `xa-gtyp-strict-pid-merge2` join. Returns `(changed . dyn)`; bounded by `xa-gtyp-size-lim` visited pairs.
[[nodiscard]] AlVal xa_gtyp_strict_pid_rebind_loop(auto stk, auto dyn, auto n, auto chg) {
  if (al_is_null(stk) || (n > xa_gtyp_size_lim())) {
    return al_cons(chg, dyn);
  } else {
    const auto pr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto subst = al_head(dyn);
    const auto ta = al_head(pr);
    const auto tk = al_tail(pr);
    const auto da = xa_gtyp_deref(ta, subst);
    if (al_is_null(ta) || al_is_null(tk) || al_is_null(da)) {
      return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + int64_t{1}), chg);
    } else if (al_is_pair(tk) && al_equal(al_head(tk), "uv")) {
      const auto lv = xa_gtyp_deref_last_uv(tk, subst);
      const auto b = xa_gtyp_deref(tk, subst);
      if (al_is_null(b) || al_truthy(xa_gtyp_open_uv_p(b))) {
        return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + int64_t{1}), chg);
      } else if (al_truthy(xa_gtyp_type_has_bare_pid_p(b, subst)) &&
        al_truthy(xa_gtyp_type_has_typed_pid_p(da, subst))) {
        const auto mr = xa_gtyp_strict_pid_merge2(da, b, b, dyn, true);
        if ((!al_is_null(al_head(mr))) &&
          al_truthy(xa_gtyp_type_has_typed_pid_p(al_head(mr), al_head(al_tail(mr))))) {
          return xa_gtyp_strict_pid_rebind_loop(
            rem,
            al_cons(xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, lv)), al_head(mr), al_head(al_tail(mr))), al_tail(al_tail(mr))),
            (n + int64_t{1}),
            true
          );
        } else {
          return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + int64_t{1}), chg);
        }
      } else {
        return xa_gtyp_strict_pid_rebind_loop(al_cons(al_cons(da, b), rem), dyn, (n + int64_t{1}), chg);
      }
    } else if (!al_is_pair(tk)) {
      return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + int64_t{1}), chg);
    } else if (al_equal(al_head(tk), "?")) {
      return xa_gtyp_strict_pid_rebind_loop(
        al_cons(al_cons(al_if((al_is_pair(da) && al_equal(al_head(da), "?")), [&]() { return al_nth(int64_t{1}, da); }, [&]() { return da; }), al_nth(int64_t{1}, tk)), rem),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_truthy(xa_gtyp_or_p(tk))) {
      const auto nstk = al_if(al_truthy(xa_gtyp_or_p(da)), [&]() { return xa_gtyp_push_or_pairs_loop(al_nth(int64_t{1}, da), al_nth(int64_t{1}, tk), dyn, rem); }, [&]() { return xa_gtyp_push_or_compat_loop(da, al_nth(int64_t{1}, tk), dyn, rem); });
      return xa_gtyp_strict_pid_rebind_loop(nstk, dyn, (n + int64_t{1}), chg);
    } else if (!al_is_pair(da)) {
      return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + int64_t{1}), chg);
    } else if (al_truthy(xa_gtyp_or_p(da))) {
      return xa_gtyp_strict_pid_rebind_loop(
        xa_air_opt_kd_add_ref_aliases(al_nth(int64_t{1}, da), tk, rem),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_equal(al_head(tk), "fn") &&
      al_equal(al_head(da), "fn") &&
      al_equal(xa_list_len(al_nth(int64_t{1}, tk)), xa_list_len(al_nth(int64_t{1}, da)))) {
      return xa_gtyp_strict_pid_rebind_loop(
        al_cons(al_cons(al_nth(int64_t{2}, da), al_nth(int64_t{2}, tk)), xa_gtyp_push_pairs(al_nth(int64_t{1}, da), al_nth(int64_t{1}, tk), rem)),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_equal(al_head(tk), "values") &&
      al_equal(al_head(da), "values") &&
      al_equal(xa_list_len(al_nth(int64_t{1}, tk)), xa_list_len(al_nth(int64_t{1}, da)))) {
      return xa_gtyp_strict_pid_rebind_loop(
        xa_gtyp_push_pairs(al_nth(int64_t{1}, da), al_nth(int64_t{1}, tk), rem),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if ((al_equal(al_head(tk), "g") || al_equal(al_head(tk), "m")) &&
      (al_equal(al_head(da), "g") || al_equal(al_head(da), "m")) &&
      al_equal(al_nth(int64_t{1}, tk), al_nth(int64_t{1}, da)) &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tk)), xa_list_len(al_nth(int64_t{2}, da)))) {
      return xa_gtyp_strict_pid_rebind_loop(
        xa_gtyp_push_pairs(al_nth(int64_t{2}, da), al_nth(int64_t{2}, tk), rem),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_equal(al_head(tk), "g") &&
      al_equal(al_nth(int64_t{1}, tk), "tuple") &&
      al_equal(al_head(da), "h") &&
      al_equal(al_nth(int64_t{1}, da), "vec")) {
      const auto lits = xa_nth_safe(int64_t{2}, da);
      const auto es = al_nth(int64_t{2}, tk);
      return xa_gtyp_strict_pid_rebind_loop(
        al_if((al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))), [&]() { return xa_gtyp_push_pairs(lits, es, rem); }, [&]() { return rem; }),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_equal(al_head(tk), "g") &&
      al_equal(al_nth(int64_t{1}, tk), "tuple") &&
      al_equal(al_head(da), "g") &&
      al_equal(al_nth(int64_t{1}, da), "vec")) {
      const auto lits = xa_nth_safe(int64_t{3}, da);
      const auto es = al_nth(int64_t{2}, tk);
      return xa_gtyp_strict_pid_rebind_loop(
        [&]() -> AlVal {
          if (al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))) {
            return xa_gtyp_push_pairs(lits, es, rem);
          } else if (al_is_pair(al_nth(int64_t{2}, da))) {
            return xa_trdyn_push_ms(al_head(al_nth(int64_t{2}, da)), es, rem);
          } else {
            return rem;
          }
        }(),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_equal(al_head(tk), "g") &&
      al_equal(al_nth(int64_t{1}, tk), "vec") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tk)), int64_t{1}) &&
      al_equal(al_head(da), "g") &&
      al_equal(al_nth(int64_t{1}, da), "tuple")) {
      return xa_gtyp_strict_pid_rebind_loop(
        xa_air_opt_kd_add_ref_aliases(
          al_nth(int64_t{2}, da),
          al_head(al_nth(int64_t{2}, tk)),
          rem
        ),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_equal(al_head(tk), "g") &&
      (al_equal(al_nth(int64_t{1}, tk), "vec") || al_equal(al_nth(int64_t{1}, tk), "list")) &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tk)), int64_t{1}) &&
      al_equal(al_head(da), "h") &&
      al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, tk)) &&
      al_is_pair(xa_nth_safe(int64_t{2}, da))) {
      return xa_gtyp_strict_pid_rebind_loop(
        xa_air_opt_kd_add_ref_aliases(
          al_nth(int64_t{2}, da),
          al_head(al_nth(int64_t{2}, tk)),
          rem
        ),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else if (al_equal(al_head(tk), "g") &&
      al_equal(al_nth(int64_t{1}, tk), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tk)), int64_t{1}) &&
      al_equal(al_head(da), "g") &&
      al_equal(al_nth(int64_t{1}, da), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, da)), int64_t{2})) {
      return xa_gtyp_strict_pid_rebind_loop(
        al_cons(al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, da)), al_nth(int64_t{0}, al_nth(int64_t{2}, tk))), al_cons(al_cons(al_nth(int64_t{1}, al_nth(int64_t{2}, da)), tk), rem)),
        dyn,
        (n + int64_t{1}),
        chg
      );
    } else {
      return xa_gtyp_strict_pid_rebind_loop(rem, dyn, (n + int64_t{1}), chg);
    }
  }
}

/// True when non-union `da` (carrying a typed pid) matches at least one member of union `ks` yet every compatible
/// member of `ks` erases a typed pid to bare `pid` (no preserving member such as `(pid M)` itself accepts `da`).
[[nodiscard]] AlVal xa_gtyp_strict_pid_or_erased_p(auto da, auto ks, auto dyn, auto any_hit) {
  if (al_is_null(ks)) {
    return any_hit;
  } else {
    const auto k = al_head(ks);
    if (al_truthy(al_head(xa_gtyp_compat_one(da, k, dyn)))) {
      if (al_truthy(xa_gtyp_strict_pid_bare_erasure_loop(al_list(al_cons(da, k)), dyn, int64_t{0}))) {
        return xa_gtyp_strict_pid_or_erased_p(da, al_tail(ks), dyn, true);
      } else {
        return nullptr;
      }
    } else {
      return xa_gtyp_strict_pid_or_erased_p(da, al_tail(ks), dyn, any_hit);
    }
  }
}

/// Explicit-stack walk detecting `--strict-types` typed-pid erasure into bare `pid` across direct calls, containers,
/// `values`, `tuple`/`vec`/`h`, `or`, and contravariant `fn` parameters (closing `M12`/`M40` generic `(fn (a) a)`
/// closures instantiated on `(self)` as well as higher-order contravariant erasure).
[[nodiscard]] AlVal xa_gtyp_strict_pid_bare_erasure_loop(auto stk, auto dyn, auto n) {
  if (al_is_null(stk) || (n > xa_gtyp_size_lim())) {
    return nullptr;
  } else {
    const auto pr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto subst = al_head(dyn);
    const auto da = xa_gtyp_deref(al_head(pr), subst);
    const auto dk = xa_gtyp_deref(al_tail(pr), subst);
    if (al_is_null(da) || al_is_null(dk)) {
      return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + int64_t{1}));
    } else if (al_equal(dk, "pid") && al_truthy(xa_gtyp_type_has_typed_pid_p(da, subst))) {
      return true;
    } else if (al_is_pair(dk) && al_equal(al_head(dk), "?")) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        al_cons(al_cons(al_if((al_is_pair(da) && al_equal(al_head(da), "?")), [&]() { return al_nth(int64_t{1}, da); }, [&]() { return da; }), al_nth(int64_t{1}, dk)), rem),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_is_pair(da) && al_equal(al_head(da), "?")) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        al_cons(al_cons(al_nth(int64_t{1}, da), dk), rem),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_gtyp_or_p(da))) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        xa_air_opt_kd_add_ref_aliases(al_nth(int64_t{1}, da), dk, rem),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_gtyp_or_p(dk))) {
      if (al_truthy(xa_gtyp_type_has_typed_pid_p(da, subst)) &&
        al_truthy(xa_gtyp_strict_pid_or_erased_p(da, al_nth(int64_t{1}, dk), dyn, nullptr))) {
        return true;
      } else {
        return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + int64_t{1}));
      }
    } else if ((!al_is_pair(da)) || (!al_is_pair(dk))) {
      return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + int64_t{1}));
    } else if (al_equal(al_head(da), "fn") &&
      al_equal(al_head(dk), "fn") &&
      al_equal(xa_list_len(al_nth(int64_t{1}, da)), xa_list_len(al_nth(int64_t{1}, dk)))) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        al_cons(al_cons(al_nth(int64_t{2}, da), al_nth(int64_t{2}, dk)), xa_gtyp_push_pairs(al_nth(int64_t{1}, dk), al_nth(int64_t{1}, da), rem)),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(da), "values") &&
      al_equal(al_head(dk), "values") &&
      al_equal(xa_list_len(al_nth(int64_t{1}, da)), xa_list_len(al_nth(int64_t{1}, dk)))) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        xa_gtyp_push_pairs(al_nth(int64_t{1}, da), al_nth(int64_t{1}, dk), rem),
        dyn,
        (n + int64_t{1})
      );
    } else if ((al_equal(al_head(da), "g") || al_equal(al_head(da), "m")) &&
      (al_equal(al_head(dk), "g") || al_equal(al_head(dk), "m")) &&
      al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, dk)) &&
      al_equal(xa_list_len(al_nth(int64_t{2}, da)), xa_list_len(al_nth(int64_t{2}, dk)))) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        xa_gtyp_push_pairs(al_nth(int64_t{2}, da), al_nth(int64_t{2}, dk), rem),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(dk), "g") &&
      al_equal(al_nth(int64_t{1}, dk), "tuple") &&
      al_equal(al_head(da), "h") &&
      al_equal(al_nth(int64_t{1}, da), "vec")) {
      const auto lits = xa_nth_safe(int64_t{2}, da);
      const auto es = al_nth(int64_t{2}, dk);
      return xa_gtyp_strict_pid_bare_erasure_loop(
        al_if((al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))), [&]() { return xa_gtyp_push_pairs(lits, es, rem); }, [&]() { return rem; }),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(dk), "g") &&
      al_equal(al_nth(int64_t{1}, dk), "tuple") &&
      al_equal(al_head(da), "g") &&
      al_equal(al_nth(int64_t{1}, da), "vec")) {
      const auto lits = xa_nth_safe(int64_t{3}, da);
      const auto es = al_nth(int64_t{2}, dk);
      return xa_gtyp_strict_pid_bare_erasure_loop(
        [&]() -> AlVal {
          if (al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))) {
            return xa_gtyp_push_pairs(lits, es, rem);
          } else if (al_is_pair(al_nth(int64_t{2}, da))) {
            return xa_trdyn_push_ms(al_head(al_nth(int64_t{2}, da)), es, rem);
          } else {
            return rem;
          }
        }(),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(dk), "g") &&
      al_equal(al_nth(int64_t{1}, dk), "vec") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, dk)), int64_t{1}) &&
      al_equal(al_head(da), "g") &&
      al_equal(al_nth(int64_t{1}, da), "tuple")) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        xa_air_opt_kd_add_ref_aliases(
          al_nth(int64_t{2}, da),
          al_head(al_nth(int64_t{2}, dk)),
          rem
        ),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(dk), "g") &&
      (al_equal(al_nth(int64_t{1}, dk), "vec") || al_equal(al_nth(int64_t{1}, dk), "list")) &&
      al_equal(xa_list_len(al_nth(int64_t{2}, dk)), int64_t{1}) &&
      al_equal(al_head(da), "h") &&
      al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, dk)) &&
      al_is_pair(xa_nth_safe(int64_t{2}, da))) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        xa_air_opt_kd_add_ref_aliases(
          al_nth(int64_t{2}, da),
          al_head(al_nth(int64_t{2}, dk)),
          rem
        ),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(dk), "g") &&
      al_equal(al_nth(int64_t{1}, dk), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, dk)), int64_t{1}) &&
      al_equal(al_head(da), "g") &&
      al_equal(al_nth(int64_t{1}, da), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, da)), int64_t{2})) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        al_cons(al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, da)), al_nth(int64_t{0}, al_nth(int64_t{2}, dk))), al_cons(al_cons(al_nth(int64_t{1}, al_nth(int64_t{2}, da)), dk), rem)),
        dyn,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(dk), "g") &&
      al_equal(al_nth(int64_t{1}, dk), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, dk)), int64_t{2}) &&
      al_equal(al_head(da), "g") &&
      al_equal(al_nth(int64_t{1}, da), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, da)), int64_t{1})) {
      return xa_gtyp_strict_pid_bare_erasure_loop(
        al_cons(al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, da)), al_nth(int64_t{0}, al_nth(int64_t{2}, dk))), al_cons(al_cons(da, al_nth(int64_t{1}, al_nth(int64_t{2}, dk))), rem)),
        dyn,
        (n + int64_t{1})
      );
    } else {
      return xa_gtyp_strict_pid_bare_erasure_loop(rem, dyn, (n + int64_t{1}));
    }
  }
}

/// Under `--strict-types`, rejects passing a typed `(pid M)` (or a container/closure carrying one) into a non-builtin
/// function or closure parameter of bare `pid` (or contravariantly passing `(fn (pid) ...)` where `(fn ((pid M)) ...)`
/// is expected).
[[nodiscard]] AlVal xa_gtyp_strict_pid_chk_erasure(auto hn, auto args, auto exps, auto state, auto dyn) {
  if (al_is_null(al_at_c<10>(state)) || al_is_null(args) || al_is_null(exps)) {
    return true;
  } else {
    const auto ta = al_head(args);
    const auto tk = al_head(exps);
    if ((!al_is_null(ta)) &&
      (!al_is_null(tk)) &&
      al_truthy(xa_gtyp_strict_pid_bare_erasure_loop(al_list(al_cons(ta, tk)), dyn, int64_t{0}))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(tk, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(ta, al_head(dyn), nullptr))))))))));
    } else {
      return xa_gtyp_strict_pid_chk_erasure(hn, al_tail(args), al_tail(exps), state, dyn);
    }
  }
}

/// Explicit-stack walk testing whether an expected type contains a non-covariant container/nominal (`(pid M)`,
/// `(map K V)`, `(pair A B)`, `(future T)`, or a generic user type with an invariant/contravariant position) or a
/// function type directly or wrapped in `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, or `(values ...)`.
[[nodiscard]] AlVal xa_gtyp_has_inv_container_loop(auto stk, auto subst) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (!al_is_pair(d)) {
      return xa_gtyp_has_inv_container_loop(rem, subst);
    } else if (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) {
      if (al_is_str(al_nth(int64_t{1}, d)) &&
        al_truthy(xa_gtyp_has_noncov_pos_p(
          al_nth(int64_t{1}, d),
          xa_gtyp_inv_mode(al_nth(int64_t{1}, d)),
          int64_t{0},
          xa_list_len(al_nth(int64_t{2}, d)),
          subst
        ))) {
        return true;
      } else {
        return xa_gtyp_has_inv_container_loop(xa_rev_prepend(al_nth(int64_t{2}, d), rem), subst);
      }
    } else if (al_equal(al_head(d), "fn")) {
      return true;
    } else if (al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
      return xa_gtyp_has_inv_container_loop(al_cons(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_has_inv_container_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_equal(al_head(d), "values") && al_is_pair(al_tail(d))) {
      return xa_gtyp_has_inv_container_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else {
      return xa_gtyp_has_inv_container_loop(rem, subst);
    }
  }
}

/// Tests whether expected type `tk` contains an invariant/contravariant container or function parameter.
[[nodiscard]] AlVal xa_gtyp_has_inv_container_p(auto tk, auto subst) {
  return xa_gtyp_has_inv_container_loop(al_list(tk), subst);
}

/// Stably partitions parallel `(args, exps)` so every argument whose expected type contains a non-covariant container
/// precedes the remaining arguments, returning `(reordered-args . reordered-exps)`.
[[nodiscard]] AlVal xa_gtyp_partition_inv_args(auto args, auto exps, auto subst, auto inv_a, auto inv_e, auto rest_a, auto rest_e) {
  if (al_is_null(args) || al_is_null(exps)) {
    return al_cons(xa_rev_prepend(inv_a, xa_append_fast(al_reverse(rest_a), args)), xa_rev_prepend(inv_e, xa_append_fast(al_reverse(rest_e), exps)));
  } else if (al_truthy(xa_gtyp_has_inv_container_p(al_head(exps), subst))) {
    return xa_gtyp_partition_inv_args(
      al_tail(args),
      al_tail(exps),
      subst,
      al_cons(al_head(args), inv_a),
      al_cons(al_head(exps), inv_e),
      rest_a,
      rest_e
    );
  } else {
    return xa_gtyp_partition_inv_args(
      al_tail(args),
      al_tail(exps),
      subst,
      inv_a,
      inv_e,
      al_cons(al_head(args), rest_a),
      al_cons(al_head(exps), rest_e)
    );
  }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is a typed actor handle `("g" "pid" ...)`
/// or a user nominal in `" ?pidnoms"` whose declared fields transitively carry one, descending into heterogeneous
/// literal lists `("h" C lits)` and `"g" "vec"` literal element lists as well.
[[nodiscard]] AlVal xa_gtyp_type_has_typed_pid_loop(auto stk, auto subst) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_null(d)) {
      return xa_gtyp_type_has_typed_pid_loop(rem, subst);
    } else if (al_is_str(d)) {
      if (al_truthy(xa_gtyp_nom_pid_p(d, subst))) {
        return true;
      } else {
        return xa_gtyp_type_has_typed_pid_loop(rem, subst);
      }
    } else if (!al_is_pair(d)) {
      return xa_gtyp_type_has_typed_pid_loop(rem, subst);
    } else if (al_equal(al_head(d), "g") && al_equal(al_nth(int64_t{1}, d), "pid")) {
      return true;
    } else if (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) {
      if (al_truthy(xa_gtyp_nom_pid_p(d, subst))) {
        return true;
      } else {
        const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, d), rem);
        const auto lits = xa_nth_safe(int64_t{3}, d);
        const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
        return xa_gtyp_type_has_typed_pid_loop(s2, subst);
      }
    } else if (al_equal(al_head(d), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, d);
      return xa_gtyp_type_has_typed_pid_loop(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst
      );
    } else if (al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_typed_pid_loop(al_cons(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      return xa_gtyp_type_has_typed_pid_loop(al_cons(al_nth(int64_t{2}, d), rem), subst);
    } else if (al_equal(al_head(d), "u") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_typed_pid_loop(
        al_cons(al_nth(int64_t{1}, d), al_cons(al_nth(int64_t{2}, d), rem)),
        subst
      );
    } else if (al_equal(al_head(d), "fn") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_typed_pid_loop(
        al_cons(al_nth(int64_t{2}, d), xa_rev_prepend(al_nth(int64_t{1}, d), rem)),
        subst
      );
    } else if (al_equal(al_head(d), "values") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else {
      return xa_gtyp_type_has_typed_pid_loop(rem, subst);
    }
  }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is the bare untyped `pid` of `self`,
/// `spawn` and `make-pid` (see `xa-gtyp-type-has-typed-pid-loop`).
[[nodiscard]] AlVal xa_gtyp_type_has_bare_pid_loop(auto stk, auto subst) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_equal(d, "pid")) {
      return true;
    } else if (!al_is_pair(d)) {
      return xa_gtyp_type_has_bare_pid_loop(rem, subst);
    } else if (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) {
      const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, d), rem);
      const auto lits = xa_nth_safe(int64_t{3}, d);
      const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
      return xa_gtyp_type_has_bare_pid_loop(s2, subst);
    } else if (al_equal(al_head(d), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, d);
      return xa_gtyp_type_has_bare_pid_loop(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst
      );
    } else if (al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_bare_pid_loop(al_cons(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      return xa_gtyp_type_has_bare_pid_loop(al_cons(al_nth(int64_t{2}, d), rem), subst);
    } else if (al_equal(al_head(d), "u") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_bare_pid_loop(
        al_cons(al_nth(int64_t{1}, d), al_cons(al_nth(int64_t{2}, d), rem)),
        subst
      );
    } else if (al_equal(al_head(d), "fn") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_bare_pid_loop(
        al_cons(al_nth(int64_t{2}, d), xa_rev_prepend(al_nth(int64_t{1}, d), rem)),
        subst
      );
    } else if (al_equal(al_head(d), "values") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else {
      return xa_gtyp_type_has_bare_pid_loop(rem, subst);
    }
  }
}

/// True iff type term `t0` contains the bare untyped `pid` anywhere inside it.
[[nodiscard]] AlVal xa_gtyp_type_has_bare_pid_p(auto t0, auto subst) {
  return xa_gtyp_type_has_bare_pid_loop(al_list(t0), subst);
}

/// Fast predicate returning true iff type term `t0` contains a typed `(pid M)` anywhere inside it or in a nominal's fields.
[[nodiscard]] AlVal xa_gtyp_type_has_typed_pid_p(auto t0, auto subst) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_is_null(d)) {
    return nullptr;
  } else if (al_is_str(d)) {
    return xa_gtyp_nom_pid_p(d, subst);
  } else if (!al_is_pair(d)) {
    return nullptr;
  } else {
    return xa_gtyp_type_has_typed_pid_loop(al_list(d), subst);
  }
}

/// Explicit-stack walk testing whether any dereferenced node of a type term is a rigid type parameter `("tp" ...)`.
[[nodiscard]] AlVal xa_gtyp_type_has_tp_loop(auto stk, auto subst) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (!al_is_pair(d)) {
      return xa_gtyp_type_has_tp_loop(rem, subst);
    } else if (al_equal(al_head(d), "tp")) {
      return true;
    } else if (al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) {
      const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, d), rem);
      const auto lits = xa_nth_safe(int64_t{3}, d);
      const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
      return xa_gtyp_type_has_tp_loop(s2, subst);
    } else if (al_equal(al_head(d), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, d);
      return xa_gtyp_type_has_tp_loop(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst
      );
    } else if (al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_tp_loop(al_cons(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_type_has_tp_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else if (al_truthy(xa_gtyp_vn_p(d))) {
      return xa_gtyp_type_has_tp_loop(al_cons(al_nth(int64_t{2}, d), rem), subst);
    } else if (al_equal(al_head(d), "u") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_tp_loop(
        al_cons(al_nth(int64_t{1}, d), al_cons(al_nth(int64_t{2}, d), rem)),
        subst
      );
    } else if (al_equal(al_head(d), "fn") && al_is_pair(al_tail(al_tail(d)))) {
      return xa_gtyp_type_has_tp_loop(
        al_cons(al_nth(int64_t{2}, d), xa_rev_prepend(al_nth(int64_t{1}, d), rem)),
        subst
      );
    } else if (al_equal(al_head(d), "values") && al_is_pair(al_tail(d))) {
      return xa_gtyp_type_has_tp_loop(xa_rev_prepend(al_nth(int64_t{1}, d), rem), subst);
    } else {
      return xa_gtyp_type_has_tp_loop(rem, subst);
    }
  }
}

/// True iff type term `t0` contains a rigid type parameter `("tp" ...)` anywhere inside it.
[[nodiscard]] AlVal xa_gtyp_type_has_tp_p(auto t0, auto subst) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (!al_is_pair(d)) {
    return nullptr;
  } else {
    return xa_gtyp_type_has_tp_loop(al_list(d), subst);
  }
}

/// Joins two compatible types `d1` and `d2` after unification, preserving typed `(pid M)` protocols recursively across
/// nested containers under `--strict-types` (`strict-p`) instead of letting bare `pid` overwrite them; falls back to
/// `fb` with bottom slots filled from the partner (`xa-gtyp-bot-keep`) when `strict-p` is off or neither side mentions
/// a typed pid.
[[nodiscard]] AlVal xa_gtyp_strict_pid_merge2(auto d1, auto d2, auto fb, auto dyn, auto strict_p) {
  const auto fb1 = [&]() -> AlVal {
    if (al_equal(fb, d2)) {
      return xa_gtyp_bot_keep(d1, fb, al_head(dyn));
    } else if (al_equal(fb, d1)) {
      return xa_gtyp_bot_keep(d2, fb, al_head(dyn));
    } else {
      return xa_gtyp_bot_keep(d1, xa_gtyp_bot_keep(d2, fb, al_head(dyn)), al_head(dyn));
    }
  }();
  if (al_truthy(strict_p) &&
    (al_truthy(xa_gtyp_type_has_typed_pid_p(d1, al_head(dyn))) ||
      al_truthy(xa_gtyp_type_has_typed_pid_p(d2, al_head(dyn))))) {
    const auto jr = xa_gtyp_join_eval(d1, d2, nullptr, dyn, int64_t{0}, true);
    if (al_is_null(al_head(jr))) {
      return al_cons(fb1, dyn);
    } else {
      return al_cons(xa_gtyp_resolve_eval(al_head(jr), al_head(al_tail(jr)), nullptr), al_tail(jr));
    }
  } else {
    return al_cons(fb1, dyn);
  }
}

/// Tests for the bare untyped `pid` (the type of `self`, `spawn` and `make-pid` results) or its nullable `(? pid)`.
[[nodiscard]] AlVal xa_gtyp_bare_pid_p(auto d) {
  return (al_equal(d, "pid") ||
    (al_is_pair(d) &&
      al_equal(al_head(d), "?") &&
      al_is_pair(al_tail(d)) &&
      al_equal(al_nth(int64_t{1}, d), "pid")));
}

/// True when a join meets a bare `pid` and a typed pid, a closed union of typed pids or a nullable one, in either
/// order: the gradual unification of the two takes whichever side comes last, which can drop the typed protocol.
[[nodiscard]] AlVal xa_gtyp_pid_gradual_pair_p(auto d1, auto d2) {
  return al_or(
    al_and(xa_gtyp_bare_pid_p(d1), [&]() -> AlVal { return xa_gtyp_typed_pids_p(d2); }),
    [&]() -> AlVal {
      return al_and(xa_gtyp_bare_pid_p(d2), [&]() -> AlVal { return xa_gtyp_typed_pids_p(d1); });
    }
  );
}

/// `--strict-types` join of an `xa-gtyp-pid-gradual-pair-p` pair: the typed side, nullable when the bare side is,
/// so a container mixing a typed pid with `(self)` still checks every `send` read back out of it against the protocol.
[[nodiscard]] AlVal xa_gtyp_pid_strict_join(auto d1, auto d2) {
  const auto d1_typed = xa_gtyp_typed_pids_p(d1);
  const auto typed = al_if(al_truthy(d1_typed), [&]() { return d1; }, [&]() { return d2; });
  const auto bare = al_if(al_truthy(d1_typed), [&]() { return d2; }, [&]() { return d1; });
  if (al_is_pair(bare)) {
    return xa_gtyp_mk_opt_k(typed, true);
  } else {
    return typed;
  }
}

/// Resolve a literal slot read `(vec-ref|at target idx)` (`idx >= 1`) against struct/ADT metadata or match-narrowed
/// variant field types, falling back to `xa-gtyp-eval-vecref-prim` for primitive containers.
[[nodiscard]] AlVal xa_gtyp_eval_vecref_slot(auto hn, auto arg0, auto idx, auto t0, auto args_orig, auto arg_vals, auto env, auto st0, auto state, auto dyn) {
  const auto dyn1 = xa_gtyp_chk_arg_pairs(
    hn,
    al_list(al_nth(int64_t{1}, arg_vals)),
    al_list("i64"),
    state,
    dyn
  );
  const auto vhit = al_if((al_is_sym(arg0) && (!al_is_null(al_tail(env)))), [&]() { return xa_avl_get(al_str(arg0), al_tail(env)); }, [&]() { return nullptr; });
  if ((!al_is_null(vhit)) && (idx <= xa_list_len(al_tail(vhit)))) {
    return al_cons(al_nth((idx - int64_t{1}), al_tail(vhit)), dyn1);
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "g")) {
    const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", al_nth(int64_t{1}, t0)), st0);
    if (al_is_null(tm)) {
      return al_cons(nullptr, dyn1);
    } else if (al_is_null(al_nth(int64_t{3}, tm))) {
      const auto rawfields = al_nth(int64_t{2}, tm);
      if (idx <= xa_list_len(rawfields)) {
        const auto tmap = xa_ta_bind_submap(al_nth(int64_t{1}, tm), al_nth(int64_t{2}, t0), nullptr);
        return al_cons(xa_gtyp_raw_eval(al_nth((idx - int64_t{1}), rawfields), tmap, st0, nullptr), dyn1);
      } else {
        return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return "__unk__"; }, [&]() { return nullptr; }), dyn1);
      }
    } else {
      const auto tmap = xa_ta_bind_submap(al_nth(int64_t{1}, tm), al_nth(int64_t{2}, t0), nullptr);
      return xa_gtyp_adt_const_slot(al_nth(int64_t{2}, tm), idx, tmap, st0, state, dyn1);
    }
  } else if (al_is_str(t0) && al_truthy(xa_typ_is_struct_p(t0))) {
    const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", al_sub(t0, int64_t{7}, al_len(t0))), st0);
    if ((!al_is_null(tm)) &&
      al_is_null(al_nth(int64_t{3}, tm)) &&
      (idx <= xa_list_len(al_nth(int64_t{2}, tm)))) {
      return al_cons(xa_gtyp_raw_eval(
        al_nth((idx - int64_t{1}), al_nth(int64_t{2}, tm)),
        xa_gtyp_tm_own_tmap(tm),
        st0,
        nullptr
      ), dyn1);
    } else if ((!al_is_null(tm)) && al_truthy(al_nth(int64_t{3}, tm))) {
      return xa_gtyp_adt_const_slot(
        al_nth(int64_t{2}, tm),
        idx,
        xa_gtyp_tm_own_tmap(tm),
        st0,
        state,
        dyn1
      );
    } else if ((!al_is_null(tm)) && al_truthy(al_at_c<10>(state))) {
      return al_cons("__unk__", dyn1);
    } else {
      return xa_gtyp_nom_at_type(t0, idx, tm, st0, dyn1);
    }
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    return xa_gtyp_eval_vecref_or(
      hn,
      al_nth(int64_t{1}, t0),
      t0,
      idx,
      args_orig,
      arg_vals,
      env,
      state,
      dyn1
    );
  } else {
    return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1));
  }
}

/// Joins a non-empty list of element types via `xa-gtyp-join2-strict` so `append` over typed pids or rigid type
/// parameters preserves their union under `--strict-types` instead of falling back to untyped `("h" "list")`.
[[nodiscard]] AlVal xa_gtyp_append_join_strict(auto xs, auto acc, auto dyn) {
  if (al_is_null(xs)) {
    return al_cons(acc, dyn);
  } else {
    const auto jr = xa_gtyp_join2_strict(acc, al_head(xs), dyn, true);
    if (al_is_null(al_head(jr))) {
      return al_cons(nullptr, al_tail(jr));
    } else {
      return xa_gtyp_append_join_strict(al_tail(xs), al_head(jr), al_tail(jr));
    }
  }
}

/// Collects element types from `append` operands that are typed lists `("g" "list" (E))`, heterogeneous list literals
/// `("h" "list" lits)`, proper `("g" "pair" ...)` spines, `pairp`/`null`-refined rigid type parameters, or `"nil"`,
/// returning `(elems . t)` when any element carries a typed `(pid M)`, rigid `("tp" ...)`, nominal newtype, or function
/// type under `--strict-types`, else `nil`.
[[nodiscard]] AlVal xa_gtyp_append_strict_elems(auto xs, auto subst, auto acc, auto has_strict) {
  if (al_is_null(xs)) {
    if (al_truthy(has_strict)) {
      return al_cons(al_reverse(acc), true);
    } else {
      return nullptr;
    }
  } else {
    const auto d = xa_gtyp_deref(al_head(xs), subst);
    if (al_equal(d, "nil") || al_equal(d, "__err__") || al_equal(xa_gtyp_tp_ref_kind(d), "nil")) {
      return xa_gtyp_append_strict_elems(al_tail(xs), subst, acc, has_strict);
    } else if (al_equal(xa_gtyp_tp_ref_kind(d), "pair")) {
      return xa_gtyp_append_strict_elems(
        al_tail(xs),
        subst,
        al_cons(xa_gtyp_tp_elem(d, "#e"), acc),
        true
      );
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      al_equal(al_nth(int64_t{1}, d), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{1})) {
      const auto el = al_head(al_nth(int64_t{2}, d));
      return xa_gtyp_append_strict_elems(
        al_tail(xs),
        subst,
        al_cons(el, acc),
        al_or(
          has_strict,
          [&]() -> AlVal {
            return al_or(
              xa_gtyp_strict_keep_val_p(el, subst),
              [&]() -> AlVal {
                return xa_gtyp_type_has_tp_p(el, subst);
              }
            );
          }
        )
      );
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "h") &&
      al_equal(al_nth(int64_t{1}, d), "list") &&
      al_is_pair(xa_nth_safe(int64_t{2}, d))) {
      const auto lits = xa_nth_safe(int64_t{2}, d);
      return xa_gtyp_append_strict_elems(
        al_tail(xs),
        subst,
        xa_rev_prepend(lits, acc),
        al_or(
          has_strict,
          [&]() -> AlVal {
            return al_or(
              xa_gtyp_strict_any_keep_p(lits, subst),
              [&]() -> AlVal {
                return xa_gtyp_any_tp_p(lits, subst);
              }
            );
          }
        )
      );
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      al_equal(al_nth(int64_t{1}, d), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
      const auto sp = xa_gtyp_pair_spine(d, subst, nullptr);
      const auto es = al_head(sp);
      const auto tl = al_tail(sp);
      const auto all = [&]() -> AlVal {
        if (al_equal(tl, "nil")) {
          return es;
        } else if (al_is_pair(tl) &&
          al_equal(al_head(tl), "g") &&
          al_equal(al_nth(int64_t{1}, tl), "list") &&
          al_equal(xa_list_len(al_nth(int64_t{2}, tl)), int64_t{1})) {
          return al_cons(al_head(al_nth(int64_t{2}, tl)), es);
        } else if (al_is_pair(tl) &&
          al_equal(al_head(tl), "h") &&
          al_equal(al_nth(int64_t{1}, tl), "list") &&
          al_is_pair(xa_nth_safe(int64_t{2}, tl))) {
          return xa_append_fast(xa_nth_safe(int64_t{2}, tl), es);
        } else if (al_equal(xa_gtyp_tp_ref_kind(tl), "pair")) {
          return al_cons(xa_gtyp_tp_elem(tl, "#e"), es);
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(all)) {
        return nullptr;
      } else {
        return xa_gtyp_append_strict_elems(
          al_tail(xs),
          subst,
          xa_rev_prepend(all, acc),
          al_or(
            has_strict,
            [&]() -> AlVal {
              return al_or(
                xa_gtyp_strict_any_keep_p(all, subst),
                [&]() -> AlVal {
                  return xa_gtyp_any_tp_p(all, subst);
                }
              );
            }
          )
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Repeats `x` `n` times into a list tail-recursively.
[[nodiscard]] AlVal xa_gtyp_repeat_val(auto n, auto x, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_gtyp_repeat_val((n - int64_t{1}), x, al_cons(x, acc));
  }
}

/// Drops the first `n` elements of `xs` tail-recursively.
[[nodiscard]] AlVal xa_gtyp_drop_n(auto n, auto xs) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_gtyp_drop_n((n - int64_t{1}), al_tail(xs));
  }
}

/// Evaluates a list of AST expressions under `env`/`state`/`dyn`, returning `(types . dyn')`.
[[nodiscard]] AlVal xa_gtyp_eval_exprs(auto xs, auto env, auto state, auto dyn, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(al_reverse(acc), dyn);
  } else {
    const auto er = xa_gtyp_eval(al_head(xs), env, nullptr, state, dyn);
    return xa_gtyp_eval_exprs(al_tail(xs), env, state, al_tail(er), al_cons(al_head(er), acc));
  }
}

/// Peels nested `("g" "pair" (A B))` cells off an `apply` tail argument to recover `rem-n` positional argument types,
/// returning `nil` when the tail structure does not match `rem-n`.
[[nodiscard]] AlVal xa_gtyp_apply_peel_pairs(auto t0, auto rem_n, auto subst, auto acc) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_equal(rem_n, int64_t{0}) && al_equal(d, "nil")) {
    return al_reverse(acc);
  } else if ((rem_n > int64_t{0}) &&
    al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
    return xa_gtyp_apply_peel_pairs(
      al_nth(int64_t{1}, al_nth(int64_t{2}, d)),
      (rem_n - int64_t{1}),
      subst,
      al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, d)), acc)
    );
  } else if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{1})) {
    return xa_append_fast(
      al_reverse(acc),
      xa_gtyp_repeat_val(rem_n, al_head(al_nth(int64_t{2}, d)), nullptr)
    );
  } else {
    return nullptr;
  }
}

/// Explicit-worklist extractor yielding `(elem-type . dyn')` for an `apply` spread tail across lists, heterogeneous
/// lists, proper pair spines, nullable lists, and unions of lists; returns `(nil . dyn')` if any member has unknown elements.
// local
[[nodiscard]] AlVal xa_gtyp_apply_spread_loop(auto stk, auto state, auto dyn, auto acc, auto n) {
  if (al_is_null(stk)) {
    if (al_is_null(acc)) {
      return al_cons(nullptr, dyn);
    } else {
      return xa_gtyp_close_or_join(al_reverse(acc), state, dyn);
    }
  } else if (n <= int64_t{0}) {
    return al_cons(nullptr, dyn);
  } else {
    const auto d = xa_gtyp_deref(al_head(stk), al_head(dyn));
    const auto rem = al_tail(stk);
    if (al_equal(d, "nil")) {
      return xa_gtyp_apply_spread_loop(rem, state, dyn, acc, (n - int64_t{1}));
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      al_equal(al_nth(int64_t{1}, d), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{1})) {
      return xa_gtyp_apply_spread_loop(
        rem,
        state,
        dyn,
        al_cons(al_head(al_nth(int64_t{2}, d)), acc),
        (n - int64_t{1})
      );
    } else if (al_is_pair(d) && al_equal(al_head(d), "h") && al_equal(al_nth(int64_t{1}, d), "list")) {
      const auto r = xa_gtyp_hlist_elem(xa_nth_safe(int64_t{2}, d), state, dyn);
      if (al_is_null(al_head(r))) {
        return al_cons(nullptr, al_tail(r));
      } else {
        return xa_gtyp_apply_spread_loop(
          rem,
          state,
          al_tail(r),
          al_cons(al_head(r), acc),
          (n - int64_t{1})
        );
      }
    } else if (al_is_pair(d) &&
      al_equal(al_head(d), "g") &&
      al_equal(al_nth(int64_t{1}, d), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
      const auto es = xa_gtyp_pair_elems(d, state, al_head(dyn));
      if (al_is_null(al_is_pair(es))) {
        return al_cons(nullptr, dyn);
      } else {
        return xa_gtyp_apply_spread_loop(rem, state, dyn, xa_rev_prepend(es, acc), (n - int64_t{1}));
      }
    } else if (al_is_pair(d) && al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
      return xa_gtyp_apply_spread_loop(
        al_cons(al_nth(int64_t{1}, d), rem),
        state,
        dyn,
        acc,
        (n - int64_t{1})
      );
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_apply_spread_loop(
        xa_rev_prepend(al_nth(int64_t{1}, d), rem),
        state,
        dyn,
        acc,
        (n - int64_t{1})
      );
    } else {
      return al_cons(nullptr, dyn);
    }
  }
}

/// Returns `(list arg-types orig-exprs dyn)` when `rem-vals` has a statically known wrong arity for `want`, else `nil`.
// local
[[nodiscard]] AlVal xa_gtyp_apply_bad_arity(auto want, auto rem_vals, auto rem_orig, auto env, auto state, auto dyn) {
  if (al_is_null(rem_vals)) {
    return nullptr;
  } else {
    const auto sv = xa_air_rt_s_split_last(rem_vals, nullptr);
    const auto pvals = al_head(sv);
    const auto lval = al_tail(sv);
    const auto so = al_if(al_is_pair(rem_orig), [&]() { return xa_air_rt_s_split_last(rem_orig, nullptr); }, [&]() { return al_cons(nullptr, nullptr); });
    const auto porig = al_head(so);
    const auto lorig = al_tail(so);
    const auto npre = xa_list_len(pvals);
    const auto dlval = xa_gtyp_deref(lval, al_head(dyn));
    if (npre > want) {
      return al_list(pvals, porig, dyn);
    } else if (al_is_null(lorig) ||
      al_equal(dlval, "nil") ||
      (al_is_pair(lorig) &&
        al_equal(al_head(lorig), al_sym("quote")) &&
        al_is_pair(al_tail(lorig)) &&
        al_is_null(al_nth(int64_t{1}, lorig)))) {
      if (al_equal(npre, want)) {
        return nullptr;
      } else {
        return al_list(pvals, porig, dyn);
      }
    } else if (al_is_pair(lorig) &&
      al_is_sym(al_head(lorig)) &&
      al_equal(xa_bi_name(al_str(al_head(lorig))), "list") &&
      al_truthy(xa_gtyp_builtin_head_p(al_str(al_head(lorig)), env, state))) {
      const auto telems = al_tail(lorig);
      if (al_equal((npre + xa_list_len(telems)), want)) {
        return nullptr;
      } else {
        const auto er = xa_gtyp_eval_exprs(telems, env, state, dyn, nullptr);
        return al_list(xa_append_fast(pvals, al_head(er)), xa_append_fast(porig, telems), al_tail(er));
      }
    } else if (al_is_pair(dlval) &&
      al_equal(al_head(dlval), "g") &&
      al_equal(al_nth(int64_t{1}, dlval), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, dlval)), int64_t{2})) {
      const auto spn = xa_gtyp_pair_spine(dlval, al_head(dyn), nullptr);
      if (al_equal(al_tail(spn), "nil") && (!(al_equal((npre + xa_list_len(al_head(spn))), want)))) {
        return al_list(xa_append_fast(pvals, al_head(spn)), nullptr, dyn);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// 6-arg entry point of `xa-gtyp-apply-args-opt` with `spread-p = nil` (for `strict-pid` and `vecn` callers).
[[nodiscard]] AlVal xa_gtyp_apply_args(auto ft, auto rem_vals, auto rem_orig, auto env, auto state, auto dyn) {
  return xa_gtyp_apply_args_opt(ft, rem_vals, rem_orig, env, state, dyn, nullptr);
}

/// Reconstructs positional `(arg-types orig-exprs dyn' exact-p)` for `(apply fn prefix... tail)` against callee type
/// `ft` when `tail` is `nil`, a literal `(list ...)`, a typed/heterogeneous/union list (when `spread-p` is set), or a
/// `(pair ...)` chain; falls back to `ft`'s parameter types (`exact-p = nil`) on unknown tail shapes so
/// `xa-gtyp-chk-apply-claims` still binds open vars.
[[nodiscard]] AlVal xa_gtyp_apply_args_opt(auto ft, auto rem_vals, auto rem_orig, auto env, auto state, auto dyn, auto spread_p) {
  const auto fps = al_nth(int64_t{1}, ft);
  if (al_is_null(rem_vals)) {
    return al_list(fps, nullptr, dyn, nullptr);
  } else {
    const auto want = xa_list_len(fps);
    const auto sp = al_at_c<10>(state);
    const auto sv = xa_air_rt_s_split_last(rem_vals, nullptr);
    const auto pvals = al_head(sv);
    const auto lval = al_tail(sv);
    const auto so = al_if(al_is_pair(rem_orig), [&]() { return xa_air_rt_s_split_last(rem_orig, nullptr); }, [&]() { return al_cons(nullptr, nullptr); });
    const auto porig = al_head(so);
    const auto lorig = al_tail(so);
    const auto npre = xa_list_len(pvals);
    const auto dlval = xa_gtyp_deref(lval, al_head(dyn));
    if (al_is_null(lorig) ||
      (al_truthy(sp) && al_truthy(spread_p) && al_equal(dlval, "nil")) ||
      (al_is_pair(lorig) &&
        al_equal(al_head(lorig), al_sym("quote")) &&
        al_is_pair(al_tail(lorig)) &&
        al_is_null(al_nth(int64_t{1}, lorig)))) {
      if (al_truthy(sp) || al_equal(npre, want)) {
        return al_list(pvals, porig, dyn, true);
      } else {
        return al_list(fps, nullptr, dyn, nullptr);
      }
    } else if (al_is_pair(lorig) &&
      al_is_sym(al_head(lorig)) &&
      al_equal(xa_bi_name(al_str(al_head(lorig))), "list") &&
      al_truthy(xa_gtyp_builtin_head_p(al_str(al_head(lorig)), env, state))) {
      const auto telems = al_tail(lorig);
      const auto nt = xa_list_len(telems);
      if (al_truthy(sp) || al_equal((npre + nt), want)) {
        const auto er = xa_gtyp_eval_exprs(telems, env, state, dyn, nullptr);
        return al_list(
          xa_append_fast(pvals, al_head(er)),
          xa_append_fast(porig, telems),
          al_tail(er),
          true
        );
      } else {
        return al_list(fps, nullptr, dyn, nullptr);
      }
    } else if (al_is_pair(dlval) &&
      al_equal(al_head(dlval), "g") &&
      al_equal(al_nth(int64_t{1}, dlval), "list") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, dlval)), int64_t{1}) &&
      (npre <= want)) {
      return al_list(
        xa_append_fast(
          pvals,
          xa_gtyp_repeat_val((want - npre), al_head(al_nth(int64_t{2}, dlval)), nullptr)
        ),
        nullptr,
        dyn,
        true
      );
    } else if (al_is_pair(dlval) &&
      al_equal(al_head(dlval), "g") &&
      al_equal(al_nth(int64_t{1}, dlval), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, dlval)), int64_t{2}) &&
      (npre <= want)) {
      const auto peeled = xa_gtyp_apply_peel_pairs(dlval, (want - npre), al_head(dyn), nullptr);
      if (!al_is_null(peeled)) {
        return al_list(xa_append_fast(pvals, peeled), nullptr, dyn, true);
      } else if (al_truthy(sp) && al_truthy(spread_p)) {
        const auto spn = xa_gtyp_pair_spine(dlval, al_head(dyn), nullptr);
        if (al_equal(al_tail(spn), "nil")) {
          return al_list(xa_append_fast(pvals, al_head(spn)), nullptr, dyn, true);
        } else {
          const auto sr = xa_gtyp_apply_spread_loop(al_list(dlval), state, dyn, nullptr, int64_t{64});
          if (!al_is_null(al_head(sr))) {
            return al_list(
              xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), al_head(sr), nullptr)),
              nullptr,
              al_tail(sr),
              true
            );
          } else if (npre > int64_t{0}) {
            return al_list(xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), nullptr, al_tail(sr), nullptr);
          } else {
            return al_list(fps, nullptr, al_tail(sr), nullptr);
          }
        }
      } else if ((npre > int64_t{0}) && (npre <= want)) {
        return al_list(xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), nullptr, dyn, nullptr);
      } else {
        return al_list(fps, nullptr, dyn, nullptr);
      }
    } else if (al_truthy(sp) &&
      al_truthy(spread_p) &&
      (npre <= want) &&
      ((al_is_pair(dlval) &&
          al_equal(al_head(dlval), "h") &&
          al_equal(al_nth(int64_t{1}, dlval), "list")) ||
        al_truthy(xa_gtyp_or_p(dlval)) ||
        (al_is_pair(dlval) && al_equal(al_head(dlval), "?") && al_is_pair(al_tail(dlval))))) {
      const auto sr = xa_gtyp_apply_spread_loop(al_list(dlval), state, dyn, nullptr, int64_t{64});
      if (!al_is_null(al_head(sr))) {
        return al_list(
          xa_append_fast(pvals, xa_gtyp_repeat_val((want - npre), al_head(sr), nullptr)),
          nullptr,
          al_tail(sr),
          true
        );
      } else if (npre > int64_t{0}) {
        return al_list(xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), nullptr, al_tail(sr), nullptr);
      } else {
        return al_list(fps, nullptr, al_tail(sr), nullptr);
      }
    } else if ((npre > int64_t{0}) && (npre <= want)) {
      return al_list(xa_append_fast(pvals, xa_gtyp_drop_n(npre, fps)), nullptr, dyn, nullptr);
    } else if (al_truthy(sp) && (npre > want)) {
      return al_list(pvals, porig, dyn, true);
    } else {
      return al_list(fps, nullptr, dyn, nullptr);
    }
  }
}

/// True when `(apply f ...)` has no prefix arguments and a spread tail statically known to be empty (`nil`, `'()`,
/// `(list)`, or a `null`-refined type parameter).
[[nodiscard]] AlVal xa_gtyp_apply_known_empty_p(auto rem_vals, auto rem_orig, auto env, auto state, auto subst) {
  if (al_is_pair(rem_vals) && al_is_null(al_tail(rem_vals))) {
    const auto d = xa_gtyp_deref(al_head(rem_vals), subst);
    const auto lo = al_if(al_is_pair(rem_orig), [&]() { return al_head(rem_orig); }, [&]() { return nullptr; });
    return al_or(
      al_equal(d, "nil"),
      [&]() -> AlVal {
        return al_or(
          al_equal(xa_gtyp_tp_ref_kind(d), "nil"),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(rem_orig),
              [&]() -> AlVal {
                return al_or(
                  al_is_null(lo),
                  [&]() -> AlVal {
                    return al_or(
                      (al_is_pair(lo) &&
                        al_equal(al_head(lo), al_sym("quote")) &&
                        al_is_pair(al_tail(lo)) &&
                        al_is_null(al_nth(int64_t{1}, lo))),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(lo),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_sym(al_head(lo)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_equal(xa_bi_name(al_str(al_head(lo))), "list"),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xa_gtyp_builtin_head_p(al_str(al_head(lo)), env, state),
                                      [&]() -> AlVal {
                                        return al_is_null(al_tail(lo));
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
  } else {
    return nullptr;
  }
}

/// True when every member of a union type `ms` is a valid proper-list tail for `apply`/`spawn`/`append`.
[[nodiscard]] AlVal xa_gtyp_proper_list_tail_all_p(auto ms, auto subst, auto strict_p, auto n) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xa_gtyp_proper_list_tail_ok_p(al_head(ms), subst, strict_p, n))) {
    return xa_gtyp_proper_list_tail_all_p(al_tail(ms), subst, strict_p, n);
  } else {
    return nullptr;
  }
}

/// True when `t0` can be a proper list at runtime (`nil`, `list`, `(list T)`, proper `(pair ...)` spine, `?`/union of
/// proper lists, or gradual unknown/`uv`). Rejects non-lists (`i64`, `str`, `vec`, ...) and dotted pairs `(cons 1 2)`.
[[nodiscard]] AlVal xa_gtyp_proper_list_tail_ok_p(auto t0, auto subst, auto strict_p, auto n) {
  if (n <= int64_t{0}) {
    return true;
  } else {
    const auto d = xa_gtyp_deref(t0, subst);
    if (al_is_null(d) ||
      al_equal(d, "__err__") ||
      al_equal(d, "list") ||
      al_equal(d, "nil") ||
      al_equal(d, "pair")) {
      return true;
    } else if (al_is_null(al_is_pair(d))) {
      return nullptr;
    } else if (al_equal(al_head(d), "uv")) {
      return true;
    } else if (al_equal(al_head(d), "h") && al_equal(al_nth(int64_t{1}, d), "list")) {
      return true;
    } else if ((al_equal(al_head(d), "g") || al_equal(al_head(d), "m")) &&
      al_equal(al_nth(int64_t{1}, d), "list")) {
      return true;
    } else if (al_equal(al_head(d), "g") &&
      al_equal(al_nth(int64_t{1}, d), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
      return xa_gtyp_proper_list_tail_ok_p(
        al_nth(int64_t{1}, al_nth(int64_t{2}, d)),
        subst,
        strict_p,
        (n - int64_t{1})
      );
    } else if (al_equal(al_head(d), "?")) {
      return xa_gtyp_proper_list_tail_ok_p(al_nth(int64_t{1}, d), subst, strict_p, (n - int64_t{1}));
    } else if (al_truthy(xa_gtyp_or_p(d))) {
      return xa_gtyp_proper_list_tail_all_p(al_nth(int64_t{1}, d), subst, strict_p, (n - int64_t{1}));
    } else if (al_equal(al_head(d), "tp")) {
      const auto rk = xa_gtyp_tp_ref_kind(d);
      if (al_truthy(strict_p)) {
        return (al_equal(rk, "nil") || al_equal(rk, "list") || al_equal(rk, "pair"));
      } else {
        return (al_is_null(rk) || al_equal(rk, "nil") || al_equal(rk, "list") || al_equal(rk, "pair"));
      }
    } else {
      return nullptr;
    }
  }
}

/// Validates under `--strict-types` that the final spread argument of `apply` or `spawn` can be a proper list at
/// runtime, rejecting non-lists (`i64`, `str`, `vec`) and improper dotted pairs (`(cons 1 2)`).
[[nodiscard]] AlVal xa_gtyp_chk_apply_tail(auto hn, auto rem_vals, auto state, auto subst) {
  if (al_is_null(rem_vals) || al_is_null(al_at_c<10>(state))) {
    return true;
  } else {
    const auto dlval = xa_gtyp_deref(al_tail(xa_air_rt_s_split_last(rem_vals, nullptr)), subst);
    if (al_truthy(xa_gtyp_proper_list_tail_ok_p(dlval, subst, true, int64_t{64}))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": ", al_cat(hn, al_cat(" spread argument must be a typed list under --strict-types, got ", xa_gtyp_fmt_eval(dlval, subst, nullptr))))))));
    }
  }
}

/// Validates that `xa-try`'s argument `ft` is a 0-argument callable (or gradual unknown/unification variable),
/// rejecting non-functions and non-nullary functions so runtime `xa-try expects a 0-arg function` cannot escape.
[[nodiscard]] AlVal xa_gtyp_chk_xatry_thunk(auto ft, auto state, auto subst) {
  const auto d = xa_gtyp_deref(ft, subst);
  if (al_is_null(d) || al_equal(d, "fn") || al_equal(d, "__err__")) {
    return true;
  } else if (al_is_pair(d) && al_equal(al_head(d), "uv")) {
    return true;
  } else if (al_is_pair(d) && al_equal(al_head(d), "tp") && al_equal(xa_gtyp_tp_ref_kind(d), "fn")) {
    return true;
  } else if (al_is_pair(d) && al_equal(al_head(d), "fn")) {
    if (al_is_pair(al_nth(int64_t{1}, d))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": xa-try expects a 0-argument thunk, got ", al_cat(al_str(xa_list_len(al_nth(int64_t{1}, d))), "-arg function"))))));
    } else {
      return true;
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": xa-try expects a 0-argument thunk, got ", xa_gtyp_fmt_eval(d, subst, nullptr))))));
  }
}

/// Rejects non-list or improper-pair arguments to `append` under `--strict-types` so `(append xs 42)` cannot be typed
/// as a proper `list` and crash downstream `car`/`cdr` with `Expected pair`.
[[nodiscard]] AlVal xa_gtyp_chk_append_args(auto xs, auto state, auto subst) {
  if (al_is_null(xs) || al_is_null(al_at_c<10>(state))) {
    return true;
  } else {
    const auto d = xa_gtyp_deref(al_head(xs), subst);
    if (al_truthy(xa_gtyp_proper_list_tail_ok_p(d, subst, true, int64_t{64}))) {
      return xa_gtyp_chk_append_args(al_tail(xs), state, subst);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to append expected list, got ", xa_gtyp_fmt_eval(d, subst, nullptr))))));
    }
  }
}

/// True when any dereferenced type in `ts` is gradual `any` (`nil`).
[[nodiscard]] AlVal xa_gtyp_any_nil_p(auto ts, auto subst) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_is_null(xa_gtyp_deref(al_head(ts), subst))) {
    return true;
  } else {
    return xa_gtyp_any_nil_p(al_tail(ts), subst);
  }
}

/// Positional `--strict-types` `apply`/`spawn` check covering both monomorphic and generic callees: exact positional
/// lists run `xa-gtyp-call-fn-type` so concrete and repeated-type-parameter mismatches never get swallowed, while
/// generic callees receiving an `any` element run `xa-gtyp-chk-apply-claims` first so open variables absorb opaque `#ap`.
[[nodiscard]] AlVal xa_gtyp_apply_strict_pos(auto hn, auto ft0, auto rem_vals, auto rem_orig, auto env, auto state, auto dyn) {
  const auto ap = xa_gtyp_apply_args_opt(ft0, rem_vals, rem_orig, env, state, dyn, true);
  if (al_truthy(al_nth(int64_t{3}, ap))) {
    if (al_truthy(xa_gtyp_has_uv_ge_p(al_nth(int64_t{1}, ft0), int64_t{0}, al_head(dyn))) &&
      al_truthy(xa_gtyp_any_nil_p(al_nth(int64_t{0}, ap), al_head(al_nth(int64_t{2}, ap))))) {
      const auto dyn1 = xa_gtyp_chk_apply_claims(
        hn,
        rem_vals,
        rem_orig,
        al_nth(int64_t{1}, ft0),
        env,
        state,
        al_nth(int64_t{2}, ap)
      );
      return xa_gtyp_call_fn_type(
        hn,
        ft0,
        al_nth(int64_t{0}, ap),
        al_nth(int64_t{1}, ap),
        env,
        state,
        dyn1
      );
    } else {
      const auto r0 = xa_gtyp_call_fn_type(
        hn,
        ft0,
        al_nth(int64_t{0}, ap),
        al_nth(int64_t{1}, ap),
        env,
        state,
        al_nth(int64_t{2}, ap)
      );
      const auto dyn1 = xa_gtyp_chk_apply_claims(
        hn,
        rem_vals,
        rem_orig,
        al_nth(int64_t{1}, ft0),
        env,
        state,
        al_tail(r0)
      );
      return al_cons(al_head(r0), dyn1);
    }
  } else {
    const auto dyn1 = xa_gtyp_chk_apply_claims(
      hn,
      rem_vals,
      rem_orig,
      al_nth(int64_t{1}, ft0),
      env,
      state,
      al_nth(int64_t{2}, ap)
    );
    return xa_gtyp_call_fn_type(
      hn,
      ft0,
      al_nth(int64_t{0}, ap),
      al_nth(int64_t{1}, ap),
      env,
      state,
      dyn1
    );
  }
}

/// Check an `apply`-shaped call (`apply` or strict-mode `spawn`) against callee type `ft0`: rejects non-function or
/// `functionp`-refined rigid callables with arguments (in every mode once the instance owes a negative effect
/// obligation, `xa-gtyp-tp-fn-neg-chk`), rejects untyped callables receiving typed `(pid ...)` under
/// `--strict-types`, validates the spread tail is a proper list, reconstructs positional arg types under
/// `--strict-types`, and checks claims/effects.
[[nodiscard]] AlVal xa_gtyp_eval_apply_like(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto ft0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
  if (al_is_pair(ft0) && al_equal(al_head(ft0), "tp")) {
    if (al_equal(xa_gtyp_tp_ref_kind(ft0), "fn")) {
      if (al_truthy(al_at_c<10>(state)) &&
        (!(al_truthy(xa_gtyp_apply_known_empty_p(
          al_tail(arg_vals),
          al_if(al_is_pair(args_orig), [&]() { return al_tail(args_orig); }, [&]() { return nullptr; }),
          env,
          state,
          al_head(dyn)
        ))))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": cannot ", al_cat(hn, al_cat(" functionp-refined type parameter of type ", al_cat(xa_gtyp_fmt_eval(ft0, al_head(dyn), nullptr), " with arguments under --strict-types"))))))));
      } else {
        [[maybe_unused]] const auto _tl = xa_gtyp_chk_apply_tail(hn, al_tail(arg_vals), state, al_head(dyn));
        [[maybe_unused]] const auto _ng = xa_gtyp_tp_fn_neg_chk(hn, ft0, state, al_head(dyn));
        [[maybe_unused]] const auto _sl0 = al_if(al_is_pair(args_orig), [&]() { return xa_gtyp_chk_strict_lam_args(al_list(al_head(args_orig)), nullptr, state, dyn); }, [&]() { return true; });
        return al_cons([&]() -> AlVal {
          if (al_equal(hn, "spawn")) {
            return "pid";
          } else if (al_truthy(al_at_c<10>(state))) {
            return xa_gtyp_tp_elem(ft0, "#r");
          } else {
            return nullptr;
          }
        }(), dyn);
      }
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected function, got ", xa_gtyp_fmt_eval(ft0, al_head(dyn), nullptr))))))));
    }
  } else if (al_truthy(al_at_c<10>(state)) &&
    (al_is_null(ft0) || al_equal(ft0, "fn")) &&
    al_truthy(xa_gtyp_any_typed_pid_p(al_tail(arg_vals), al_head(dyn)))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": cannot ", al_cat(hn, " untyped callable to typed (pid ...) argument under --strict-types"))))));
  } else if (al_is_pair(ft0) && al_equal(al_head(ft0), "fn")) {
    [[maybe_unused]] const auto _tl = xa_gtyp_chk_apply_tail(hn, al_tail(arg_vals), state, al_head(dyn));
    const auto sp = al_at_c<10>(state);
    const auto strict_pid_args = al_and(
      sp,
      [&]() -> AlVal {
        return xa_gtyp_any_typed_pid_p(al_tail(arg_vals), al_head(dyn));
      }
    );
    const auto strict_pid = al_or(
      strict_pid_args,
      [&]() -> AlVal {
        return al_or(
          al_and(
            sp,
            [&]() -> AlVal {
              return xa_gtyp_any_typed_pid_p(al_nth(int64_t{1}, ft0), al_head(dyn));
            }
          ),
          [&]() -> AlVal {
            return al_and(
              sp,
              [&]() -> AlVal {
                return xa_gtyp_type_has_tp_p(al_list("values", al_nth(int64_t{1}, ft0)), al_head(dyn));
              }
            );
          }
        );
      }
    );
    const auto has_vn = xa_vlu_type_has_vn_p(ft0, al_head(dyn));
    const auto is_rest = (al_is_pair(args_orig) &&
      al_is_sym(al_head(args_orig)) &&
      (!al_is_null(al_head(args_orig))) &&
      (!(al_is_null(xa_sb_get(al_cat(" ?rest:", al_str(al_head(args_orig))), al_at_c<3>(state))))));
    const auto strict_pos = al_and(
      sp,
      [&]() -> AlVal {
        return (al_is_null(has_vn) &&
          al_is_null(is_rest) &&
          (!(al_truthy(xa_gtyp_has_uv_ge_p(al_nth(int64_t{1}, ft0), int64_t{0}, al_head(dyn))) &&
            al_truthy(xa_gtyp_any_tp_p(al_tail(arg_vals), al_head(dyn))))));
      }
    );
    [[maybe_unused]] const auto _pe = [&]() -> AlVal {
      if (al_truthy(strict_pid_args) &&
        al_truthy(xa_gtyp_type_has_bare_pid_p(al_list("values", al_nth(int64_t{1}, ft0)), al_head(dyn)))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" cannot pass typed (pid ...) to bare pid function ", xa_gtyp_fmt_eval(ft0, al_head(dyn), nullptr))))))));
      } else {
        return true;
      }
    }();
    [[maybe_unused]] const auto _sl0 = al_if(al_is_pair(args_orig), [&]() { return xa_gtyp_chk_strict_lam_args(al_list(al_head(args_orig)), nullptr, state, dyn); }, [&]() { return true; });
    const auto rem_orig = al_if(al_is_pair(args_orig), [&]() { return al_tail(args_orig); }, [&]() { return nullptr; });
    const auto r = [&]() -> AlVal {
      if (al_truthy(strict_pid)) {
        const auto ap = xa_gtyp_apply_args(ft0, al_tail(arg_vals), rem_orig, env, state, dyn);
        if (al_truthy(al_nth(int64_t{3}, ap))) {
          const auto r0 = xa_gtyp_call_fn_type(
            hn,
            ft0,
            al_nth(int64_t{0}, ap),
            al_nth(int64_t{1}, ap),
            env,
            state,
            al_nth(int64_t{2}, ap)
          );
          const auto dyn1 = xa_gtyp_chk_apply_claims(
            hn,
            al_tail(arg_vals),
            rem_orig,
            al_nth(int64_t{1}, ft0),
            env,
            state,
            al_tail(r0)
          );
          return al_cons(al_head(r0), dyn1);
        } else {
          const auto tl = xa_gtyp_deref(al_tail(xa_air_rt_s_split_last(al_tail(arg_vals), nullptr)), al_head(dyn));
          [[maybe_unused]] const auto _rt = [&]() -> AlVal {
            if (al_truthy(sp) && al_is_pair(tl) && al_equal(al_head(tl), "tp")) {
              throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": ", al_cat(hn, al_cat(" spread argument must be a typed list under --strict-types, got ", xa_gtyp_fmt_eval(tl, al_head(dyn), nullptr))))))));
            } else {
              return true;
            }
          }();
          const auto dyn1 = xa_gtyp_chk_apply_claims(
            hn,
            al_tail(arg_vals),
            rem_orig,
            al_nth(int64_t{1}, ft0),
            env,
            state,
            al_nth(int64_t{2}, ap)
          );
          return xa_gtyp_call_fn_type(
            hn,
            ft0,
            al_nth(int64_t{0}, ap),
            al_nth(int64_t{1}, ap),
            env,
            state,
            dyn1
          );
        }
      } else if (al_truthy(has_vn)) {
        return xa_vlu_apply_vn(hn, ft0, args_orig, arg_vals, env, state, dyn);
      } else if (al_truthy(strict_pos)) {
        return xa_gtyp_apply_strict_pos(hn, ft0, al_tail(arg_vals), rem_orig, env, state, dyn);
      } else {
        const auto bad = [&]() -> AlVal {
          if (al_truthy(sp) && al_is_null(has_vn) && al_is_null(is_rest)) {
            return xa_gtyp_apply_bad_arity(
              xa_list_len(al_nth(int64_t{1}, ft0)),
              al_tail(arg_vals),
              rem_orig,
              env,
              state,
              dyn
            );
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(bad)) {
          return xa_gtyp_call_fn_type(
            hn,
            ft0,
            al_nth(int64_t{0}, bad),
            al_nth(int64_t{1}, bad),
            env,
            state,
            al_nth(int64_t{2}, bad)
          );
        } else {
          const auto dyn1 = xa_gtyp_chk_apply_claims(
            hn,
            al_tail(arg_vals),
            rem_orig,
            al_nth(int64_t{1}, ft0),
            env,
            state,
            dyn
          );
          return xa_gtyp_call_fn_type(hn, ft0, al_nth(int64_t{1}, ft0), nullptr, env, state, dyn1);
        }
      }
    }();
    if (al_equal(hn, "spawn")) {
      return al_cons("pid", al_tail(r));
    } else {
      return r;
    }
  } else if (al_is_null(ft0) ||
    al_equal(ft0, "fn") ||
    al_equal(ft0, "__err__") ||
    (al_is_pair(ft0) && al_equal(al_head(ft0), "uv"))) {
    [[maybe_unused]] const auto _tl = xa_gtyp_chk_apply_tail(hn, al_tail(arg_vals), state, al_head(dyn));
    return nullptr;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected function, got ", xa_gtyp_fmt_eval(ft0, al_head(dyn), nullptr))))))));
  }
}

/// Joins a fold's initial accumulator type `tinit` and step-result type `tret`: preserves typed `(pid M)` protocols
/// (including nested containers) under `--strict-types` instead of letting bare `pid` overwrite them via gradual
/// unification.
[[nodiscard]] AlVal xa_gtyp_strict_fold_acc_join(auto tinit, auto tret, auto dyn, auto strict_p) {
  if (al_equal(tinit, "__err__")) {
    return al_cons(tret, dyn);
  } else if (al_equal(tret, "__err__")) {
    return al_cons(tinit, dyn);
  } else if (al_is_null(tinit) || al_truthy(xa_gtyp_ea_p(tinit)) || al_truthy(xa_gtyp_ja_p(tinit))) {
    return al_cons(xa_gtyp_fold_unk_join(tinit, tret, al_head(dyn)), dyn);
  } else if (al_is_null(tret) || al_truthy(xa_gtyp_ea_p(tret)) || al_truthy(xa_gtyp_ja_p(tret))) {
    return al_cons(xa_gtyp_fold_unk_join(tret, tinit, al_head(dyn)), dyn);
  } else if (al_truthy(xa_gtyp_ja_wash_p(tinit, tret, al_head(dyn)))) {
    return xa_gtyp_join2_strict(tinit, tret, dyn, strict_p);
  } else if (al_truthy(strict_p) && al_truthy(xa_gtyp_pid_gradual_pair_p(tinit, tret))) {
    return al_cons(xa_gtyp_pid_strict_join(tinit, tret), dyn);
  } else {
    const auto ur = xa_gtyp_unify_one(tinit, tret, dyn);
    if (al_truthy(al_head(ur))) {
      const auto dyn5 = al_tail(ur);
      return xa_gtyp_strict_pid_merge2(
        tinit,
        tret,
        xa_gtyp_bot_keep(tinit, tret, al_head(dyn5)),
        dyn5,
        strict_p
      );
    } else {
      const auto ur2 = xa_gtyp_unify_one(tret, tinit, dyn);
      if (al_truthy(al_head(ur2))) {
        const auto dyn5 = al_tail(ur2);
        return xa_gtyp_strict_pid_merge2(
          tret,
          tinit,
          xa_gtyp_bot_keep(tret, tinit, al_head(dyn5)),
          dyn5,
          strict_p
        );
      } else {
        return al_cons(al_list("u", tinit, tret), dyn);
      }
    }
  }
}

/// Summarizes the value type of a dereferenced record `tm` for map-level operations (`map-fold`, `map-merge`):
/// returns `('open . dyn)` for open records, `('empty . dyn)` for empty closed records, `('het . dyn)` for plain
/// non-effect heterogeneous records in gradual mode, or `(val-type . dyn)` (closed union when strict or carrying
/// effects, negative obligations, or typed pids).
[[nodiscard]] AlVal xa_gtyp_rec_val_type(auto tm, auto dyn, auto strict_p) {
  const auto fv = xa_gtrec_flat(tm, al_head(dyn));
  const auto fs = xa_gtrec_f_fields(fv);
  if (al_truthy(xa_gtrec_f_open(fv))) {
    return al_cons(al_sym("open"), dyn);
  } else {
    const auto ftys = xa_gtrec_field_types(fs, nullptr);
    if (al_is_null(ftys)) {
      return al_cons(al_sym("empty"), dyn);
    } else {
      const auto jr = xa_gtyp_join_list(ftys, dyn, strict_p);
      const auto jv = al_head(jr);
      const auto dyn1 = al_tail(jr);
      const auto sub = al_head(dyn1);
      if (al_is_null(jv) || al_equal(jv, "__het__") || al_truthy(xa_gtyp_ja_p(jv))) {
        if (al_truthy(strict_p) ||
          al_truthy(xa_gtyp_type_has_eff_p(ftys)) ||
          al_truthy(xa_gtyp_any_neg_p(ftys, sub)) ||
          al_truthy(xa_gtyp_any_typed_pid_p(ftys, sub))) {
          return al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(ftys, sub, nullptr)), dyn1);
        } else {
          return al_cons(al_sym("het"), dyn1);
        }
      } else {
        return al_cons(jv, dyn1);
      }
    }
  }
}

/// Joins two map key/value slot types `a` and `b` for record/map merging: closes heterogeneous joins to `(or a b)`
/// when `strict-p` or when either slot carries effects, negative obligations, or typed pids; returns `('wide . dyn)`
/// only in plain gradual mode.
[[nodiscard]] AlVal xa_gtyp_merge_slot_closed(auto a, auto b, auto dyn, auto strict_p) {
  const auto jr = xa_gtyp_join2_strict(a, b, dyn, true);
  const auto jv = al_head(jr);
  const auto dyn1 = al_tail(jr);
  const auto sub = al_head(dyn1);
  if (!(al_is_null(jv) || al_equal(jv, "__het__") || al_truthy(xa_gtyp_ja_p(jv)))) {
    return al_cons(jv, dyn1);
  } else {
    const auto pair_ls = al_list(a, b);
    if (al_truthy(strict_p) ||
      al_truthy(xa_gtyp_type_has_eff_p(pair_ls)) ||
      al_truthy(xa_gtyp_any_neg_p(pair_ls, sub)) ||
      al_truthy(xa_gtyp_any_typed_pid_p(pair_ls, sub))) {
      return al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(pair_ls, sub, nullptr)), dyn1);
    } else {
      return al_cons(al_sym("wide"), dyn1);
    }
  }
}

/// Merges a closed record `rec-t` with a typed or inferred map `map-t` (`("g"|"m" "map" (K V))`): returns
/// `(result-type . dyn)`, or `nil` when widening to bare `map` is required.
[[nodiscard]] AlVal xa_gtyp_rec_merge_map(auto rec_t, auto map_t, auto dyn, auto strict_p) {
  const auto rr = xa_gtyp_rec_val_type(rec_t, dyn, strict_p);
  if (al_eq(al_head(rr), al_sym("empty"))) {
    return al_cons(map_t, al_tail(rr));
  } else if (al_eq(al_head(rr), al_sym("open")) || al_eq(al_head(rr), al_sym("het"))) {
    return nullptr;
  } else {
    const auto rv = al_head(rr);
    const auto dyn1 = al_tail(rr);
    const auto mk = al_nth(int64_t{0}, al_nth(int64_t{2}, map_t));
    const auto mv = al_nth(int64_t{1}, al_nth(int64_t{2}, map_t));
    const auto rk = xa_gtyp_merge_slot_closed("sym", mk, dyn1, strict_p);
    if (al_eq(al_head(rk), al_sym("wide"))) {
      return nullptr;
    } else {
      const auto rv2 = xa_gtyp_merge_slot_closed(rv, mv, al_tail(rk), strict_p);
      if (al_eq(al_head(rv2), al_sym("wide"))) {
        return nullptr;
      } else {
        return al_cons(al_list("g", "map", al_list(al_head(rk), al_head(rv2))), al_tail(rv2));
      }
    }
  }
}

/// Widens a variable-index update `(vec-set|put tup idx val)` when `val` does not fit every slot of `tup`: under
/// `--strict-types` (or whenever any slot/value carries positive effects or typed pids), produces
/// `(vec <joined-or-union>)` instead of `(vec any)` so slot types, effects, and `(pid M)` protocols stay sound,
/// while gradual negative-obligation cases keep `xa-gtyp-vecset-widen`.
[[nodiscard]] AlVal xa_gtyp_vecset_tuple_dyn(auto t0, auto ts, auto tval, auto state, auto dyn1) {
  const auto strict_p = al_at_c<10>(state);
  const auto all = al_cons(tval, ts);
  const auto sub = al_head(dyn1);
  const auto must_close = al_or(
    strict_p,
    [&]() -> AlVal {
      return al_or(
        xa_gtyp_any_typed_pid_p(all, sub),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_gtyp_any_neg_p(all, sub)))),
            [&]() -> AlVal {
              return xa_gtyp_type_has_eff_p(all);
            }
          );
        }
      );
    }
  );
  if (!al_truthy(must_close)) {
    return al_cons(xa_gtyp_vecset_widen(t0, tval, al_list("g", "vec", al_list(nullptr)), sub), dyn1);
  } else {
    const auto jr = xa_gtyp_join_list(all, dyn1, strict_p);
    const auto jt = al_head(jr);
    const auto dyn2 = al_tail(jr);
    const auto el = al_if((al_is_null(jt) || al_equal(jt, "__het__") || al_truthy(xa_gtyp_ja_p(jt))), [&]() { return xa_gtyp_mk_or(xa_gtyp_resolve_list(all, al_head(dyn2), nullptr)); }, [&]() { return jt; });
    return al_cons(al_list("g", "vec", al_list(el)), dyn2);
  }
}

/// Types a dynamic-index read of heterogeneous vector literal slots `lits`: closes to a union under `--strict-types`
/// for concrete slots (or whenever any slot carries typed pids, strict newtypes, or positive effects without negative
/// obligations), while keeping gradual `ja` (and `lib/result`'s rigid-`tp` dynamic-index coercion) otherwise.
[[nodiscard]] AlVal xa_gtyp_vecref_het_dyn(auto lits, auto state, auto dyn1) {
  const auto sub = al_head(dyn1);
  if (!al_is_pair(lits)) {
    return al_cons(nullptr, dyn1);
  } else if ((al_truthy(al_at_c<10>(state)) &&
      al_is_null(xa_gtyp_any_tp_p(lits, sub)) &&
      al_is_null(xa_gtyp_any_nil_p(lits, sub))) ||
    al_truthy(xa_gtyp_any_typed_pid_p(lits, sub)) ||
    al_truthy(xa_gtyp_strict_any_nt_p(lits, sub)) ||
    ((!(al_truthy(xa_gtyp_any_neg_p(lits, sub)))) && al_truthy(xa_gtyp_type_has_eff_p(lits)))) {
    const auto jr = xa_gtyp_join_list(lits, dyn1, al_at_c<10>(state));
    const auto jt = al_head(jr);
    const auto dyn2 = al_tail(jr);
    const auto el = al_if((al_is_null(jt) || al_equal(jt, "__het__") || al_truthy(xa_gtyp_ja_p(jt))), [&]() { return xa_gtyp_mk_or(xa_gtyp_resolve_list(lits, al_head(dyn2), nullptr)); }, [&]() { return jt; });
    return al_cons(el, dyn2);
  } else {
    return al_cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(lits, sub, nullptr)), dyn1);
  }
}

/// Types a dynamic-index or slot-0 `(vec-ref|at nom idx)` on a nominal struct/ADT `t0`: slot 0 yields its header
/// type (`sym` for structs, `i64` for ADTs); a dynamic index under `--strict-types` (or when fields carry positive
/// effects without negative obligations, or typed pids) closes to the union of the header and all field types.
[[nodiscard]] AlVal xa_gtyp_vecref_nom_dyn(auto hn, auto t0, auto idx, auto state, auto dyn1) {
  const auto st0 = al_at_c<3>(state);
  const auto nm = [&]() -> AlVal {
    if (al_is_str(t0) && al_truthy(xa_typ_is_struct_p(t0))) {
      return al_sub(t0, int64_t{7}, al_len(t0));
    } else if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      (!(al_truthy(xa_str_in(
        al_nth(int64_t{1}, t0),
        "vec",
        "list",
        "pvec",
        "map",
        "pair",
        "tuple",
        "pid",
        "future"
      )))) &&
      al_is_null(xa_gtrec_name_p(al_nth(int64_t{1}, t0)))) {
      return al_nth(int64_t{1}, t0);
    } else {
      return nullptr;
    }
  }();
  const auto tm = al_if(al_is_null(nm), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", nm), st0); });
  if (al_is_null(tm)) {
    return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1));
  } else {
    const auto hdr_ty = (al_truthy(al_nth(int64_t{3}, tm)) ? "i64" : "sym");
    if (al_is_int(idx) && (!al_is_f64(idx)) && al_equal(idx, int64_t{0})) {
      return al_cons(hdr_ty, dyn1);
    } else {
      const auto tmap = al_if(al_is_pair(t0), [&]() { return xa_ta_bind_submap(al_nth(int64_t{1}, tm), al_nth(int64_t{2}, t0), nullptr); }, [&]() { return xa_gtyp_tm_own_tmap(tm); });
      const auto rawts = al_if(al_truthy(al_nth(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); });
      const auto ftys = xa_gtyp_raw_list(rawts, tmap, st0, nullptr);
      const auto all = al_cons(hdr_ty, ftys);
      const auto sub = al_head(dyn1);
      if (al_truthy(al_at_c<10>(state)) ||
        al_truthy(xa_gtyp_any_typed_pid_p(all, sub)) ||
        ((!(al_truthy(xa_gtyp_any_neg_p(all, sub)))) && al_truthy(xa_gtyp_type_has_eff_p(all)))) {
        return al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(all, sub, nullptr)), dyn1);
      } else {
        return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, xa_gtyp_eval_vecref_prim(t0, dyn1));
      }
    }
  }
}

/// True when any type term in `ts` contains a rigid type parameter `("tp" ...)`.
[[nodiscard]] AlVal xa_gtyp_any_tp_p(auto ts, auto subst) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_type_has_tp_p(al_head(ts), subst))) {
    return true;
  } else {
    return xa_gtyp_any_tp_p(al_tail(ts), subst);
  }
}

/// True when dereferenced `t0` names a user struct or ADT (monomorphic `"struct:..."` or generic `("g" Name ...)`).
[[nodiscard]] AlVal xa_gtyp_nom_struct_or_adt_p(auto t0) {
  return al_or(
    al_and(al_is_str(t0), [&]() -> AlVal { return xa_typ_is_struct_p(t0); }),
    [&]() -> AlVal {
      return (al_is_pair(t0) &&
        al_equal(al_head(t0), "g") &&
        (!(al_truthy(xa_str_in(
          al_nth(int64_t{1}, t0),
          "vec",
          "list",
          "pvec",
          "map",
          "pair",
          "tuple",
          "pid",
          "future"
        )))) &&
        al_is_null(xa_gtrec_name_p(al_nth(int64_t{1}, t0))));
    }
  );
}

/// Joins a non-empty list of types `ts`, closing heterogeneous results to `(or ...)` so neither `--strict-types` nor
/// typed-pid/effect slots decay to `any`.
[[nodiscard]] AlVal xa_gtyp_close_or_join(auto ts, auto state, auto dyn) {
  const auto jr = xa_gtyp_join_list(ts, dyn, al_at_c<10>(state));
  const auto jt = al_head(jr);
  const auto dyn2 = al_tail(jr);
  const auto el = al_if((al_is_null(jt) || al_equal(jt, "__het__") || al_truthy(xa_gtyp_ja_p(jt))), [&]() { return xa_gtyp_mk_or(xa_gtyp_resolve_list(ts, al_head(dyn2), nullptr)); }, [&]() { return jt; });
  return al_cons(el, dyn2);
}

/// Types a constant-index `(vec-ref|at adt idx)` (`idx >= 1`) on an ADT: collects slot `idx` across every variant
/// holding it and returns their union under `--strict-types` or when carrying typed pids/effects/negative obligations.
[[nodiscard]] AlVal xa_gtyp_adt_const_slot(auto vars, auto idx, auto tmap, auto st0, auto state, auto dyn1) {
  const auto nt = xa_gtyp_adt_held_slots(vars, idx, tmap, st0, nullptr);
  if (al_is_null(nt)) {
    return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return "__unk__"; }, [&]() { return nullptr; }), dyn1);
  } else if (al_truthy(al_at_c<10>(state)) ||
    al_truthy(xa_gtyp_type_has_eff_p(nt)) ||
    al_truthy(xa_gtyp_any_typed_pid_p(nt, al_head(dyn1))) ||
    al_truthy(xa_gtyp_any_neg_p(nt, al_head(dyn1)))) {
    return al_cons(al_if(al_is_null(al_tail(nt)), [&]() { return al_head(nt); }, [&]() { return xa_gtyp_mk_or(nt); }), dyn1);
  } else {
    return al_cons(xa_gtyp_adt_slot_type(vars, idx, tmap, st0), dyn1);
  }
}

/// Types a read from a heterogeneous list `("h" "list" lits)`: closes `lits` to a union under `--strict-types` or when
/// any element carries typed pids or positive effects (without negative obligations), else returns gradual `any`.
[[nodiscard]] AlVal xa_gtyp_hlist_elem(auto lits, auto state, auto dyn) {
  const auto sub = al_head(dyn);
  if (al_is_pair(lits) &&
    (al_truthy(al_at_c<10>(state)) ||
      al_truthy(xa_gtyp_any_typed_pid_p(lits, sub)) ||
      ((!(al_truthy(xa_gtyp_any_neg_p(lits, sub)))) && al_truthy(xa_gtyp_type_has_eff_p(lits))))) {
    return xa_gtyp_close_or_join(lits, state, dyn);
  } else {
    return al_cons(nullptr, dyn);
  }
}

/// Walks a `("g" "pair" (A B))` chain tail-recursively, returning `(elems-in-order . terminal-tail)`.
[[nodiscard]] AlVal xa_gtyp_pair_spine(auto t0, auto subst, auto acc) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
    return xa_gtyp_pair_spine(
      al_nth(int64_t{1}, al_nth(int64_t{2}, d)),
      subst,
      al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, d)), acc)
    );
  } else {
    return al_cons(al_reverse(acc), d);
  }
}

/// Walks `idx` steps down a `("g" "pair" ...)` chain for constant-index `nth`/`elt`.
[[nodiscard]] AlVal xa_gtyp_pair_nth_step(auto cur, auto idx, auto state, auto dyn) {
  const auto d = xa_gtyp_deref(cur, al_head(dyn));
  if (al_equal(d, "nil")) {
    return al_cons("nil", dyn);
  } else if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
    if (idx == int64_t{0}) {
      return al_cons(xa_gtyp_resolve_eval(al_nth(int64_t{0}, al_nth(int64_t{2}, d)), al_head(dyn), nullptr), dyn);
    } else {
      return xa_gtyp_pair_nth_step(
        al_nth(int64_t{1}, al_nth(int64_t{2}, d)),
        (idx - int64_t{1}),
        state,
        dyn
      );
    }
  } else if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{1})) {
    return al_cons(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, d)), al_head(dyn), nullptr), dyn);
  } else if (al_is_pair(d) && al_equal(al_head(d), "h") && al_equal(al_nth(int64_t{1}, d), "list")) {
    return xa_gtyp_hlist_elem(xa_nth_safe(int64_t{2}, d), state, dyn);
  } else if (al_equal(xa_gtyp_tp_ref_kind(d), "pair")) {
    return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(d, "#e"); }, [&]() { return nullptr; }), dyn);
  } else {
    return al_cons(nullptr, dyn);
  }
}

/// Collects all element types of a proper `("g" "pair" ...)` spine (`nil` when improper/unknown).
[[nodiscard]] AlVal xa_gtyp_pair_elems(auto t0, auto state, auto subst) {
  const auto sp = xa_gtyp_pair_spine(t0, subst, nullptr);
  const auto es = al_head(sp);
  const auto tl = al_tail(sp);
  if (al_equal(tl, "nil")) {
    return es;
  } else if (al_is_pair(tl) &&
    al_equal(al_head(tl), "g") &&
    al_equal(al_nth(int64_t{1}, tl), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, tl)), int64_t{1})) {
    return xa_append_fast(es, al_list(al_head(al_nth(int64_t{2}, tl))));
  } else if (al_is_pair(tl) &&
    al_equal(al_head(tl), "h") &&
    al_equal(al_nth(int64_t{1}, tl), "list") &&
    al_is_pair(xa_nth_safe(int64_t{2}, tl))) {
    return xa_append_fast(es, xa_nth_safe(int64_t{2}, tl));
  } else if (al_equal(xa_gtyp_tp_ref_kind(tl), "pair")) {
    if (al_truthy(al_at_c<10>(state))) {
      return xa_append_fast(es, al_list(xa_gtyp_tp_elem(tl, "#e")));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Types `(nth idx pair)` and `(elt pair idx)` on a `("g" "pair" ...)` chain: steps exact literal indices and closes
/// dynamic indices to a union under `--strict-types` or when elements carry typed pids/positive effects.
[[nodiscard]] AlVal xa_gtyp_pair_nth(auto idx, auto t0, auto state, auto dyn) {
  if (al_is_int(idx) && (!al_is_f64(idx)) && (idx >= int64_t{0})) {
    return xa_gtyp_pair_nth_step(t0, idx, state, dyn);
  } else {
    const auto all = xa_gtyp_pair_elems(t0, state, al_head(dyn));
    if (al_is_pair(all) &&
      (al_truthy(al_at_c<10>(state)) ||
        al_truthy(xa_gtyp_any_typed_pid_p(all, al_head(dyn))) ||
        ((!(al_truthy(xa_gtyp_any_neg_p(all, al_head(dyn))))) &&
          al_truthy(xa_gtyp_type_has_eff_p(all))))) {
      return xa_gtyp_close_or_join(all, state, dyn);
    } else {
      return al_cons(nullptr, dyn);
    }
  }
}

/// Types `(reverse p)` on a `("g" "pair" ...)` chain: preserves single-element `(pair A nil)` and joins multi-element
/// proper spines into `(list E)` (closing heterogeneous spines under `--strict-types` or typed-pid/effect elements).
[[nodiscard]] AlVal xa_gtyp_reverse_pair(auto t0, auto state, auto dyn) {
  const auto sub = al_head(dyn);
  const auto sp = xa_gtyp_pair_spine(t0, sub, nullptr);
  const auto es = al_head(sp);
  const auto tl = al_tail(sp);
  if (al_equal(tl, "nil") && al_is_pair(es) && al_is_null(al_tail(es))) {
    return al_cons(t0, dyn);
  } else {
    const auto all = xa_gtyp_pair_elems(t0, state, sub);
    if (al_is_null(all)) {
      return al_cons(nullptr, dyn);
    } else {
      const auto jr = xa_gtyp_join_list(all, dyn, al_at_c<10>(state));
      const auto jt = al_head(jr);
      const auto dyn1 = al_tail(jr);
      if (al_equal(jt, "__het__")) {
        if (al_truthy(al_at_c<10>(state)) ||
          al_truthy(xa_gtyp_any_typed_pid_p(all, al_head(dyn1))) ||
          ((!(al_truthy(xa_gtyp_any_neg_p(all, al_head(dyn1))))) &&
            al_truthy(xa_gtyp_type_has_eff_p(all)))) {
          return al_cons(al_list(
            "g",
            "list",
            al_list(xa_gtyp_mk_or(xa_gtyp_resolve_list(all, al_head(dyn1), nullptr)))
          ), dyn1);
        } else {
          return al_cons(xa_gtyp_mk_het_list(all, al_head(dyn1)), dyn1);
        }
      } else if (al_is_null(jt)) {
        return al_cons("list", dyn1);
      } else {
        return al_cons(al_list("g", "list", al_list(jt)), dyn1);
      }
    }
  }
}

/// Extracts the element type of a typed list, proper pair spine, or heterogeneous list for `assoc`/`member`, or `nil`.
[[nodiscard]] AlVal xa_gtyp_seq_list_elem(auto t1, auto state, auto dyn) {
  const auto uw = xa_gtyp_unwrap_opt_loop(t1, al_head(dyn), nullptr);
  const auto d = al_head(uw);
  if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{1})) {
    return al_cons(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, d)), al_head(dyn), nullptr), dyn);
  } else if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{2})) {
    const auto all = xa_gtyp_pair_elems(d, state, al_head(dyn));
    if (al_is_pair(all)) {
      return xa_gtyp_close_or_join(all, state, dyn);
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if (al_is_pair(d) && al_equal(al_head(d), "h") && al_equal(al_nth(int64_t{1}, d), "list")) {
    return xa_gtyp_hlist_elem(xa_nth_safe(int64_t{2}, d), state, dyn);
  } else {
    return al_cons(nullptr, dyn);
  }
}

/// Types `(assoc k xs)` and `(member x xs)` on typed lists/pairs/heterogeneous lists: `assoc` returns `(? E)` under
/// `--strict-types` (or when elements carry typed pids); `member` returns `(list E)` when elements carry typed pids or
/// rigid type parameters (preserving `-> bool` predicate uses of `(member s strs)`), else falls back to gradual `any`.
[[nodiscard]] AlVal xa_gtyp_eval_assoc_member(auto hn, auto t1, auto state, auto dyn) {
  if (al_equal(t1, "nil")) {
    return al_cons("nil", dyn);
  } else if (al_is_pair(t1) && al_equal(al_head(t1), "tp")) {
    if (al_equal(xa_gtyp_tp_ref_kind(t1), "nil")) {
      return al_cons("nil", dyn);
    } else if (al_equal(hn, "assoc")) {
      return xa_gtyp_vecref_neg_chk(
        hn,
        t1,
        nullptr,
        state,
        al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_mk_opt(xa_gtyp_tp_elem(t1, "#0")); }, [&]() { return nullptr; }), dyn)
      );
    } else {
      return xa_gtyp_vecref_neg_chk(
        hn,
        t1,
        nullptr,
        state,
        al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_mk_opt(xa_gtyp_tp_derived(t1, "#m", "pair")); }, [&]() { return nullptr; }), dyn)
      );
    }
  } else {
    const auto er = xa_gtyp_seq_list_elem(t1, state, dyn);
    const auto el = al_head(er);
    const auto dyn1 = al_tail(er);
    const auto sub = al_head(dyn1);
    if (al_is_null(el)) {
      return nullptr;
    } else if (al_equal(hn, "assoc")) {
      if (al_truthy(al_at_c<10>(state)) || al_truthy(xa_gtyp_type_has_typed_pid_p(el, sub))) {
        return al_cons(xa_gtyp_mk_opt(el), dyn1);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_gtyp_type_has_typed_pid_p(el, sub)) ||
      al_truthy(xa_gtyp_strict_keep_val_p(el, sub)) ||
      (al_truthy(al_at_c<10>(state)) && al_truthy(xa_gtyp_type_has_tp_p(el, sub)))) {
      return al_cons(al_list("g", "list", al_list(el)), dyn1);
    } else {
      return nullptr;
    }
  }
}

/// Types a dynamic-index `(vec-get-or tup idx def)` on a tuple: closes all slot types plus `def` to a union under
/// `--strict-types` or when any member carries typed pids/positive effects, preserving gradual fallback otherwise.
[[nodiscard]] AlVal xa_gtyp_tuple_getor_dyn(auto hn, auto t0, auto ts, auto tdef, auto state, auto dyn1) {
  const auto all = al_cons(tdef, ts);
  const auto sub = al_head(dyn1);
  if (al_truthy(al_at_c<10>(state)) ||
    al_truthy(xa_gtyp_any_typed_pid_p(all, sub)) ||
    ((!(al_truthy(xa_gtyp_any_neg_p(all, sub)))) && al_truthy(xa_gtyp_type_has_eff_p(all)))) {
    return xa_gtyp_close_or_join(all, state, dyn1);
  } else {
    [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(hn, al_list(t0, tdef), nullptr, state, sub);
    return al_cons(nullptr, dyn1);
  }
}

/// Result type of `(xa-try thunk)` for evaluated thunk type `ft`: under `--strict-types`, returns the exact
/// disjoint tagged-tuple union `(or (tuple 'ok R) (tuple 'err str))` whenever the thunk has a known return type `R`
/// (or `(tuple 'err str)` for diverging `"__err__"`), so `(at r 1)` cannot erase `R` to gradual `any` while
/// `(if (eq (at r 0) 'ok) (at r 1) ...)` narrows `(at r 1)` cleanly to `R`.
[[nodiscard]] AlVal xa_gtyp_xatry_ret(auto ft, auto state, auto subst) {
  const auto d = xa_gtyp_deref(ft, subst);
  if (al_truthy(al_at_c<10>(state)) && al_is_pair(d) && al_equal(al_head(d), "fn")) {
    const auto r = xa_gtyp_deref(al_nth(int64_t{2}, d), subst);
    if (al_is_null(r)) {
      return "vec";
    } else if (al_equal(r, "__err__")) {
      return al_list("g", "tuple", al_list("sym:err", "str"));
    } else {
      const auto rr = xa_gtyp_resolve_eval(al_nth(int64_t{2}, d), subst, nullptr);
      return xa_gtyp_mk_or(
        al_list(
          al_list("g", "tuple", al_list("sym:ok", rr)),
          al_list("g", "tuple", al_list("sym:err", "str"))
        )
      );
    }
  } else {
    return "vec";
  }
}

/// Continuation handler for `xa-gtyp-cont-at` kind-12 frames (`xa-try`, `catch-return`, `return-val`): runs
/// `xa-gtyp-chk-any-args` and preserves strict results of `xa-try` under `--strict-types`.
[[nodiscard]] AlVal xa_gtyp_cont_at_12(auto val, auto fr, auto rem, auto state, auto dyn) {
  const auto dyn1 = xa_gtyp_chk_any_args(al_at_c<3>(fr), al_list(val), state, dyn);
  const auto rt = al_if(al_equal(al_at_c<3>(fr), "xa-try"), [&]() { return xa_gtyp_xatry_ret(val, state, al_head(dyn1)); }, [&]() { return al_at_c<1>(fr); });
  return xa_gtyp_cont(rt, al_at_c<2>(fr), rem, state, dyn1);
}

/// Types `car`/`cadr` on a heterogeneous list `base` (`("h" "list" lits)`), preserving optional wrapping `optp`.
[[nodiscard]] AlVal xa_gtyp_hlist_car_res(auto base, auto optp, auto state, auto dyn) {
  const auto r = xa_gtyp_hlist_elem(xa_nth_safe(int64_t{2}, base), state, dyn);
  return al_cons(al_if(al_is_null(al_head(r)), [&]() { return nullptr; }, [&]() { return xa_gtyp_opt_res(al_head(r), optp, al_head(al_tail(r))); }), al_tail(r));
}

/// True when `cdr`/`cddr` on heterogeneous list `base` should preserve its element list under `--strict-types`
/// (leaving negative-obligation lists to fail at `cdr` via `xa-gtyp-read-neg-chk`).
[[nodiscard]] AlVal xa_gtyp_hlist_cdr_keep_p(auto base, auto state, auto subst) {
  return al_and(
    al_is_pair(base),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(base), "h"),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_nth(int64_t{1}, base), "list"),
            [&]() -> AlVal {
              return al_and(
                al_at_c<10>(state),
                [&]() -> AlVal {
                  return al_is_null(xa_gtyp_eff_claim_neg_p(base, subst));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
/// protocols (or nominal newtypes, function types, or rigid type parameters under `--strict-types`) to `(or ...)` so
/// widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
[[nodiscard]] AlVal xa_gtrec_common_type_close(auto fields, auto subst) {
  const auto ct = xa_gtrec_common_type_loop(
    al_tail(fields),
    subst,
    xa_gtyp_resolve_eval(al_nth(int64_t{2}, al_head(fields)), subst, nullptr)
  );
  if (!al_is_null(ct)) {
    return ct;
  } else {
    const auto ftys = xa_gtrec_field_types(fields, nullptr);
    if (al_truthy(xa_gtyp_any_typed_pid_p(ftys, subst)) ||
      al_truthy(xa_gtyp_strict_any_keep_p(ftys, subst))) {
      return xa_gtyp_mk_or(xa_gtyp_resolve_list(ftys, subst, nullptr));
    } else {
      return nullptr;
    }
  }
}

/// Worker of `xa-gtrec-common-type-close` checking whether every remaining field resolves to `acc`.
[[nodiscard]] AlVal xa_gtrec_common_type_loop(auto fields, auto subst, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else if (al_equal(xa_gtyp_resolve_eval(al_nth(int64_t{2}, al_head(fields)), subst, nullptr), acc)) {
    return xa_gtrec_common_type_loop(al_tail(fields), subst, acc);
  } else {
    return nullptr;
  }
}

/// Types `(vec-set|put v idx val)` on bare `"vec"` or heterogeneous `("h" "vec" lits)`: preserves closed element unions
/// for literal heterogeneous vectors under `--strict-types` or when slots/value carry typed pids.
[[nodiscard]] AlVal xa_gtyp_vecset_het_arm(auto hn, auto t0, auto t1, auto tval, auto state, auto dyn) {
  const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, al_list(t1), al_list("i64"), state, dyn);
  const auto lits = al_if((al_is_pair(t0) && al_equal(al_head(t0), "h")), [&]() { return xa_nth_safe(int64_t{2}, t0); }, [&]() { return nullptr; });
  const auto sub = al_head(dyn2);
  if (al_is_pair(lits) &&
    (al_truthy(al_at_c<10>(state)) ||
      al_truthy(xa_gtyp_any_typed_pid_p(al_cons(tval, lits), sub)))) {
    return xa_gtyp_vecset_tuple_dyn(t0, lits, tval, state, dyn2);
  } else {
    return al_cons(xa_gtyp_vecset_widen(t0, tval, "vec", sub), dyn2);
  }
}

/// Types `at`/`vec-ref` on a closed union by checking negative-obligation refusal first, then joining each member's element type.
[[nodiscard]] AlVal xa_gtyp_eval_vecref_or(auto hn, auto ms, auto t0, auto idx, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  [[maybe_unused]] const auto _nc = xa_gtyp_vecref_neg_chk(hn, t0, idx, state, al_cons(nullptr, dyn));
  return xa_gtyp_eval_vecref_or_loop(hn, ms, args_orig, arg_vals, env, state, dyn, nullptr);
}

/// Worker of `xa-gtyp-eval-vecref-or`.
[[nodiscard]] AlVal xa_gtyp_eval_vecref_or_loop(auto hn, auto ms, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto acc) {
  if (al_is_null(ms)) {
    return xa_mty_join_all(al_reverse(acc), nullptr, dyn);
  } else {
    const auto r = xa_gtyp_eval_vecref(
      hn,
      args_orig,
      al_cons(al_head(ms), al_tail(arg_vals)),
      env,
      state,
      dyn
    );
    return xa_gtyp_eval_vecref_or_loop(
      hn,
      al_tail(ms),
      args_orig,
      arg_vals,
      env,
      state,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// Types `vec-set`/`put` on a closed union by checking the index and value against every member and joining the results.
[[nodiscard]] AlVal xa_gtyp_eval_vecset_or(auto hn, auto ms, auto args_orig, auto arg_vals, auto state, auto dyn) {
  return xa_gtyp_eval_vecset_or_loop(hn, ms, args_orig, arg_vals, state, dyn, nullptr);
}

/// Worker of `xa-gtyp-eval-vecset-or`.
[[nodiscard]] AlVal xa_gtyp_eval_vecset_or_loop(auto hn, auto ms, auto args_orig, auto arg_vals, auto state, auto dyn, auto acc) {
  if (al_is_null(ms)) {
    return xa_mty_join_all(al_reverse(acc), nullptr, dyn);
  } else {
    const auto r = xa_gtyp_eval_vecset(hn, args_orig, al_cons(al_head(ms), al_tail(arg_vals)), state, dyn);
    return xa_gtyp_eval_vecset_or_loop(
      hn,
      al_tail(ms),
      args_orig,
      arg_vals,
      state,
      al_tail(r),
      al_cons(al_head(r), acc)
    );
  }
}

/// Types `at`/`vec-ref` on a tuple `("g" "tuple" ts)` with constant-index bounds checking or dynamic slot join.
[[nodiscard]] AlVal xa_gtyp_eval_vecref_tuple(auto hn, auto idx, auto ts, auto arg_vals, auto state, auto dyn) {
  const auto dyn1 = xa_gtyp_chk_arg_pairs(
    hn,
    al_list(al_nth(int64_t{1}, arg_vals)),
    al_list("i64"),
    state,
    dyn
  );
  const auto n = xa_list_len(ts);
  if (al_is_int(idx) && (!al_is_f64(idx))) {
    const auto ridx = al_if((idx < int64_t{0}), [&]() { return (n + idx); }, [&]() { return idx; });
    if ((ridx < int64_t{0}) || (ridx >= n)) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": tuple index ", al_cat(al_str(idx), al_cat(" out of bounds for ", al_cat(al_str(n), "-tuple"))))))));
    } else {
      return al_cons(xa_gtyp_resolve_eval(al_nth(ridx, ts), al_head(dyn1), nullptr), dyn1);
    }
  } else {
    const auto jr = xa_gtyp_join_list(ts, dyn1, al_at_c<10>(state));
    if (al_equal(al_head(jr), "__het__") &&
      (al_truthy(al_at_c<10>(state)) ||
        al_truthy(xa_gtyp_type_has_eff_p(ts)) ||
        al_truthy(xa_gtyp_any_neg_p(ts, al_head(al_tail(jr)))) ||
        al_truthy(xa_gtyp_any_typed_pid_p(ts, al_head(al_tail(jr)))))) {
      return al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(ts, al_head(al_tail(jr)), nullptr)), al_tail(jr));
    } else {
      return al_cons(al_if(al_equal(al_head(jr), "__het__"), [&]() { return xa_gtyp_mk_ja(xa_gtyp_resolve_list(ts, al_head(al_tail(jr)), nullptr)); }, [&]() { return al_head(jr); }), al_tail(jr));
    }
  }
}

/// Types `vec-set`/`put` on a tuple `t0 = ("g" "tuple" ts)` with constant-index bounds checking or dynamic slot update.
[[nodiscard]] AlVal xa_gtyp_eval_vecset_tuple(auto hn, auto t0, auto idx, auto t1, auto tval, auto state, auto dyn) {
  const auto dyn1 = xa_gtyp_chk_arg_pairs(hn, al_list(t1), al_list("i64"), state, dyn);
  const auto ts = al_nth(int64_t{2}, t0);
  const auto n = xa_list_len(ts);
  if (al_is_int(idx) && (!al_is_f64(idx))) {
    const auto ridx = al_if((idx < int64_t{0}), [&]() { return (n + idx); }, [&]() { return idx; });
    if ((ridx < int64_t{0}) || (ridx >= n)) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": tuple index ", al_cat(al_str(idx), al_cat(" out of bounds for ", al_cat(al_str(n), "-tuple"))))))));
    } else {
      const auto dyn2 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(tval),
        al_list(xa_gtyp_bot_exp(tval, al_nth(ridx, ts), al_head(dyn1))),
        state,
        dyn1
      );
      return al_cons(xa_gtyp_resolve_eval(
        al_list(
          "g",
          "tuple",
          xa_gtyp_bot_keep_slots(ts, tval, ridx, int64_t{0}, al_head(dyn2), nullptr)
        ),
        al_head(dyn2),
        nullptr
      ), dyn2);
    }
  } else {
    const auto fr = xa_gtyp_fits_all_slots(ts, tval, dyn1);
    if (al_truthy(al_head(fr))) {
      return al_cons(xa_gtyp_resolve_eval(
        al_list(
          "g",
          "tuple",
          xa_gtyp_bot_keep_slots(ts, tval, nullptr, int64_t{0}, al_head(al_tail(fr)), nullptr)
        ),
        al_head(al_tail(fr)),
        nullptr
      ), al_tail(fr));
    } else {
      return xa_gtyp_vecset_tuple_dyn(t0, ts, tval, state, dyn1);
    }
  }
}

/// Extracts the lowercase struct name from `(quote __struct_<name>)`, or nil.
[[nodiscard]] AlVal xa_gtyp_quoted_struct_tag(auto q) {
  if (al_is_pair(q) &&
    al_equal(al_head(q), al_sym("quote")) &&
    al_is_pair(al_tail(q)) &&
    al_is_null(al_tail(al_tail(q))) &&
    al_is_sym(al_nth(int64_t{1}, q))) {
    const auto qs = al_string_downcase(al_str(al_nth(int64_t{1}, q)));
    if ((al_len(qs) >= int64_t{10}) && al_equal(al_sub(qs, int64_t{0}, int64_t{9}), "__struct_")) {
      return al_sub(qs, int64_t{9}, al_len(qs));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extracts the lowercase symbol name from `(quote <sym>)`, or nil.
[[nodiscard]] AlVal xa_gtyp_quoted_sym_tag(auto q) {
  if (al_is_pair(q) &&
    al_equal(al_head(q), al_sym("quote")) &&
    al_is_pair(al_tail(q)) &&
    al_is_null(al_tail(al_tail(q))) &&
    al_is_sym(al_nth(int64_t{1}, q)) &&
    (!(al_is_null(al_nth(int64_t{1}, q))))) {
    return al_string_downcase(al_str(al_nth(int64_t{1}, q)));
  } else {
    return nullptr;
  }
}

/// Extracts `(var-name . is-vecref)` from an unshadowed `(at v 0)` or `(vec-ref v 0)` expression, or nil.
[[nodiscard]] AlVal xa_gtyp_slot0_var(auto e, auto env, auto state) {
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_truthy([&]() -> AlVal {
      const auto bn = xa_bi_name(al_str(al_head(e)));
      return al_and(
        (al_equal(bn, "vec-ref") || al_equal(bn, "at")),
        [&]() -> AlVal {
          return xa_gtyp_unshadowed_bi_p(al_str(al_head(e)), env, state);
        }
      );
    }()) &&
    al_equal(xa_list_len(al_tail(e)), int64_t{2}) &&
    al_is_sym(al_nth(int64_t{1}, e)) &&
    (!(al_is_null(al_nth(int64_t{1}, e)))) &&
    al_equal(al_nth(int64_t{2}, e), int64_t{0})) {
    return al_cons(al_str(al_nth(int64_t{1}, e)), al_equal(xa_bi_name(al_str(al_head(e))), "vec-ref"));
  } else {
    return nullptr;
  }
}

/// True when union member `m` is NOT a tagged tuple whose slot-0 singleton symbol provably differs from `tag`.
[[nodiscard]] AlVal xa_gtyp_tuple_tag_may_p(auto m, auto tag, auto subst) {
  const auto d = xa_gtyp_deref(m, subst);
  if (al_is_pair(d) &&
    al_equal(al_head(d), "g") &&
    al_equal(al_nth(int64_t{1}, d), "tuple") &&
    al_is_pair(al_nth(int64_t{2}, d))) {
    const auto s0 = xa_gtyp_deref(al_head(al_nth(int64_t{2}, d)), subst);
    if (al_truthy(xa_sym_lit_p(s0))) {
      return al_equal(xa_sym_lit_name(s0), tag);
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Filters closed-union members `ms` to those whose slot-0 tag can equal `tag`.
[[nodiscard]] AlVal xa_gtyp_narrow_tuple_tag_ms(auto ms, auto tag, auto subst, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_narrow_tuple_tag_ms(
      al_tail(ms),
      tag,
      subst,
      al_if(al_truthy(xa_gtyp_tuple_tag_may_p(al_head(ms), tag, subst)), [&]() { return al_cons(al_head(ms), acc); }, [&]() { return acc; })
    );
  }
}

/// Narrows a closed-union local in `env` on an unshadowed boxed-struct tag test `(eq (vec-ref v 0) '__struct_<base>)`
/// or tagged-tuple discriminant test `(eq (at|vec-ref v 0) '<sym>)`. Only `vec-ref` narrows structs because `at` also
/// indexes lists and pairs that can carry a struct tag symbol at index 0.
[[nodiscard]] AlVal xa_gtyp_narrow_struct_tag_env(auto c, auto mset, auto env, auto state, auto dyn) {
  if (al_is_pair(c) &&
    al_is_sym(al_head(c)) &&
    al_equal(xa_list_len(al_tail(c)), int64_t{2}) &&
    al_truthy([&]() -> AlVal {
      const auto rhn = al_str(al_head(c));
      return al_and(
        al_equal(xa_bi_name(rhn), "eq"),
        [&]() -> AlVal {
          return xa_gtyp_unshadowed_bi_p(rhn, env, state);
        }
      );
    }())) {
    const auto a = al_nth(int64_t{1}, c);
    const auto b = al_nth(int64_t{2}, c);
    const auto va = xa_gtyp_slot0_var(a, env, state);
    const auto vb = al_if(al_is_null(va), [&]() { return xa_gtyp_slot0_var(b, env, state); }, [&]() { return nullptr; });
    const auto vpr = al_if((!al_is_null(va)), [&]() { return va; }, [&]() { return vb; });
    const auto vn = al_if(al_is_pair(vpr), [&]() { return al_head(vpr); }, [&]() { return nullptr; });
    const auto is_vr = al_if(al_is_pair(vpr), [&]() { return al_tail(vpr); }, [&]() { return nullptr; });
    const auto qexpr = al_if((!al_is_null(va)), [&]() { return b; }, [&]() { return a; });
    const auto stag = al_if(((!al_is_null(vn)) && al_truthy(is_vr)), [&]() { return xa_gtyp_quoted_struct_tag(qexpr); }, [&]() { return nullptr; });
    const auto qsym = al_if((al_is_null(vn) || (!al_is_null(stag))), [&]() { return nullptr; }, [&]() { return xa_gtyp_quoted_sym_tag(qexpr); });
    if (al_is_null(vn) ||
      (al_is_null(stag) && al_is_null(qsym)) ||
      al_truthy(xa_sb_has_p(vn, mset))) {
      return env;
    } else {
      const auto hit = xa_avl_get(vn, al_head(env));
      if (al_is_null(hit)) {
        return env;
      } else {
        const auto cur = xa_gtyp_deref_raw(al_tail(hit), al_head(dyn));
        if (al_is_null(xa_gtyp_or_p(cur))) {
          return env;
        } else if (!al_is_null(stag)) {
          const auto sres = xa_gtyp_narrow_struct_type(stag, cur, true, true, true, al_head(dyn), al_at_c<3>(state));
          if (al_is_null(sres)) {
            return env;
          } else {
            return xa_gtyp_env_put(vn, al_tail(sres), env);
          }
        } else {
          const auto ms = al_nth(int64_t{1}, cur);
          const auto kept = xa_gtyp_narrow_tuple_tag_ms(ms, qsym, al_head(dyn), nullptr);
          if (al_is_pair(kept) && (xa_list_len(kept) < xa_list_len(ms))) {
            return xa_gtyp_env_put(
              vn,
              al_if(al_is_null(al_tail(kept)), [&]() { return al_head(kept); }, [&]() { return xa_gtyp_mk_or(kept); }),
              env
            );
          } else {
            return env;
          }
        }
      }
    }
  } else {
    return env;
  }
}

