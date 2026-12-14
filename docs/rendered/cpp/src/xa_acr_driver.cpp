// [Alien pure view (cpp) | 85 fns, 0 structs | 10 effectful]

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
template <typename... Args> inline std::string al_cat(const Args&... args) {
  std::string out;
  (out.append(al_str(args)), ...);
  return out;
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }

[[nodiscard]] AlVal xa_acr_validate_manifest_with_stock(auto man, auto stock_raw);
[[nodiscard]] AlVal xa_acr_st_expect_cfg_err_jt(auto label, auto fn_name, auto ir, auto jm);

/// Construct a checked P0 optional runtime manifest record bundling trusted forms, signatures,
/// bridges, handwritten assembly stubs, static data IR, declared data labels, and relocations.
[[nodiscard]] AlVal xa_acr_mk_manifest(auto name, auto rt_forms, auto expected_sigs, auto bridge_map, auto extra_asm_ir, auto asm_roots, auto extra_data_ir, auto data_labels, auto reloc_targets) {
  return al_list(
    name,
    rt_forms,
    expected_sigs,
    bridge_map,
    extra_asm_ir,
    asm_roots,
    extra_data_ir,
    data_labels,
    reloc_targets
  );
}

/// Return the manifest identifier string.
[[nodiscard]] AlVal xa_acr_man_name(auto m) {
  return al_nth(int64_t{0}, m);
}

/// Return the manifest's trusted Alien-S v2 (data ...) and (routine ...) forms.
[[nodiscard]] AlVal xa_acr_man_rt_forms(auto m) {
  return al_nth(int64_t{1}, m);
}

/// Return the manifest's exact-signature allowlist entries: ((name param-types ret-types) ...).
[[nodiscard]] AlVal xa_acr_man_expected_sigs(auto m) {
  return al_nth(int64_t{2}, m);
}

/// Return the manifest's user-to-runtime bridge entries: ((user-fn rt-target arity) ...).
[[nodiscard]] AlVal xa_acr_man_bridge_map(auto m) {
  return al_nth(int64_t{3}, m);
}

/// Return the manifest's forward x86-64 handwritten ASM IR list.
[[nodiscard]] AlVal xa_acr_man_extra_asm_ir(auto m) {
  return al_nth(int64_t{4}, m);
}

/// Return the manifest's declared handwritten ASM root entries: ((label param-types ret-types) ...).
[[nodiscard]] AlVal xa_acr_man_asm_roots(auto m) {
  return al_nth(int64_t{5}, m);
}

/// Return the manifest's forward x86-64 static .data IR list.
[[nodiscard]] AlVal xa_acr_man_extra_data_ir(auto m) {
  return al_nth(int64_t{6}, m);
}

/// Return the manifest's declared static .data label list.
[[nodiscard]] AlVal xa_acr_man_data_labels(auto m) {
  return al_nth(int64_t{7}, m);
}

/// Return the manifest's declared quad-label relocation target list.
[[nodiscard]] AlVal xa_acr_man_reloc_targets(auto m) {
  return al_nth(int64_t{8}, m);
}

/// Return (cons t val) for an internal validation success result.
[[nodiscard]] AlVal xa_acr_ok(auto v) {
  return al_cons(true, v);
}

/// Return (cons nil msg) for an internal fail-closed validation error.
[[nodiscard]] AlVal xa_acr_err(auto msg) {
  return al_cons(nullptr, msg);
}

/// True iff a validation result succeeded.
[[nodiscard]] AlVal xa_acr_ok_p(auto r) {
  return (al_is_pair(r) && (!al_is_null(al_head(r))));
}

/// Extract parameter type strings from parsed Alien-S v2 parameter descriptors ((nm ty nil) ...).
[[nodiscard]] AlVal xa_acr_param_types(auto params, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    return xa_acr_param_types(al_tail(params), al_cons(al_nth(int64_t{1}, al_head(params)), acc));
  }
}

/// True iff every element of a type-name list equals "val".
[[nodiscard]] AlVal xa_acr_all_val_types_p(auto tys) {
  if (al_is_null(tys)) {
    return true;
  } else if (!(al_equal(al_head(tys), "val"))) {
    return nullptr;
  } else {
    return xa_acr_all_val_types_p(al_tail(tys));
  }
}

/// Collect (entry ...) alias strings from parsed Alien-S v2 routine attrs.
[[nodiscard]] AlVal xa_acr_collect_entry_aliases(auto attrs, auto acc) {
  if (al_is_null(attrs)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(attrs);
    if (al_is_pair(a) && al_equal(al_head(a), "entry")) {
      return xa_acr_collect_entry_aliases(al_tail(attrs), xa_rev_prepend(al_tail(a), acc));
    } else {
      return xa_acr_collect_entry_aliases(al_tail(attrs), acc);
    }
  }
}

/// Merge all key-value pairs from map src into map dst (tail-recursive over src keys).
[[nodiscard]] AlVal xa_acr_merge_map_keys(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    const auto k = al_head(ks);
    const auto hit = xa_sb_get(k, src);
    return xa_acr_merge_map_keys(
      al_tail(ks),
      src,
      al_if(al_is_null(hit), [&]() { return dst; }, [&]() { return xa_sb_put(k, al_tail(hit), dst); })
    );
  }
}

/// Merge map src onto map dst, overwriting matching keys.
[[nodiscard]] AlVal xa_acr_merge_map(auto src, auto dst) {
  return xa_acr_merge_map_keys(al_map_keys(src), src, dst);
}

/// Collect label names from stock AIR (data ...) records into a membership map.
[[nodiscard]] AlVal xa_acr_collect_air_data_names(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xa_acr_collect_air_data_names(
      al_tail(items),
      xa_sb_put(al_nth(int64_t{0}, al_head(items)), true, acc)
    );
  }
}

/// Build the complete set of stock .data and AIR (data ...) labels to prevent collisions.
// local
[[nodiscard]] AlVal xa_acr_stock_data_names_from(auto items) {
  return xa_acr_collect_air_data_names(
    items,
    xa_air_m4b_collect_data_lbls(xa_air_m4b_rt_data_opts(nullptr, nullptr), AlMap{})
  );
}

/// Index trusted stock symbols once and pass the same snapshot to validation and runtime lowering.
/// Returns (validation-result . stock-raw), so no caller can supply a competing stock symbol set.
[[nodiscard]] AlVal xa_acr_prepare_manifest(auto man) {
  const auto stock_raw = xa_air_rt_full_raw_and_lbl_map();
  return al_cons(xa_acr_validate_manifest_with_stock(man, stock_raw), stock_raw);
}

/// Validate a standalone optional runtime manifest using the compiler's bundled stock runtime.
[[nodiscard]] AlVal xa_acr_validate_manifest(auto man) {
  return al_head(xa_acr_prepare_manifest(man));
}

/// Index expected signature allowlist ((name ptypes rtypes) ...) into a map; fail closed on duplicates.
[[nodiscard]] AlVal xa_acr_index_expected_sigs(auto xs, auto seen) {
  if (al_is_null(xs)) {
    return xa_acr_ok(seen);
  } else {
    const auto it = al_head(xs);
    if (!(al_is_pair(it) &&
      al_truthy(xa_air_proper_list_p(it)) &&
      (xa_list_len(it) == int64_t{3}) &&
      al_is_str(al_nth(int64_t{0}, it)))) {
      return xa_acr_err("acr-manifest: malformed expected-sigs entry");
    } else {
      const auto nm = al_nth(int64_t{0}, it);
      if (!(al_is_null(xa_sb_get(nm, seen)))) {
        return xa_acr_err(al_cat("acr-manifest: duplicate expected signature for ", nm));
      } else {
        return xa_acr_index_expected_sigs(
          al_tail(xs),
          xa_sb_put(nm, al_cons(al_nth(int64_t{1}, it), al_nth(int64_t{2}, it)), seen)
        );
      }
    }
  }
}

/// Scan normalized x86-64 IR instructions for (label name) [opcode 0] and (quad-label name) [opcode 47].
/// Returns (cons label-map reloc-list) or (xa-acr-err ...) on duplicate label definitions.
[[nodiscard]] AlVal xa_acr_scan_asm_ir(auto insts, auto lbls, auto relocs) {
  if (al_is_null(insts)) {
    return xa_acr_ok(al_cons(lbls, al_reverse(relocs)));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if (al_is_int(op) && (op == int64_t{0})) {
      const auto nm = al_nth(int64_t{1}, ins);
      if (!al_is_str(nm)) {
        return xa_acr_err("acr-manifest: non-string label in IR");
      } else if (!(al_is_null(xa_sb_get(nm, lbls)))) {
        return xa_acr_err(al_cat("acr-manifest: duplicate IR label ", nm));
      } else {
        return xa_acr_scan_asm_ir(al_tail(insts), xa_sb_put(nm, true, lbls), relocs);
      }
    } else if (al_is_int(op) && (op == int64_t{47})) {
      const auto tgt = al_nth(int64_t{1}, ins);
      if (!al_is_str(tgt)) {
        return xa_acr_err("acr-manifest: non-string quad-label target in IR");
      } else {
        return xa_acr_scan_asm_ir(al_tail(insts), lbls, al_cons(tgt, relocs));
      }
    } else {
      return xa_acr_scan_asm_ir(al_tail(insts), lbls, relocs);
    }
  }
}

/// Register and validate (entry ...) aliases for one optional routine against stock and seen sets.
[[nodiscard]] AlVal xa_acr_val_aliases(auto aliases, auto arity, auto stock_rt, auto stock_data, auto opt_lbls, auto seen_syms) {
  if (al_is_null(aliases)) {
    return xa_acr_ok(al_cons(opt_lbls, seen_syms));
  } else {
    const auto al = al_head(aliases);
    if (!al_is_str(al)) {
      return xa_acr_err("acr-manifest: non-string entry alias");
    } else if (!(al_is_null(xa_sb_get(al, stock_rt)))) {
      return xa_acr_err(al_cat("acr-manifest: entry alias collides with stock routine ", al));
    } else if (!(al_is_null(xa_sb_get(al, stock_data)))) {
      return xa_acr_err(al_cat("acr-manifest: entry alias collides with stock data ", al));
    } else if (!(al_is_null(xa_sb_get(al, seen_syms)))) {
      return xa_acr_err(al_cat("acr-manifest: duplicate symbol/alias ", al));
    } else {
      return xa_acr_val_aliases(
        al_tail(aliases),
        arity,
        stock_rt,
        stock_data,
        xa_sb_put(al, al_list(al, nullptr, arity), opt_lbls),
        xa_sb_put(al, true, seen_syms)
      );
    }
  }
}

/// Validate trusted Alien-S v2 (data ...) and (routine ...) forms against stock symbols and expected-sigs.
[[nodiscard]] AlVal xa_acr_val_rt_forms(auto forms, auto exp_sigs, auto stock_rt, auto stock_data, auto data_rev, auto rforms_rev, auto opt_sigs, auto opt_lbls, auto seen_syms, auto matched_sigs, auto rt_ptypes) {
  if (al_is_null(forms)) {
    return xa_acr_ok(
      al_list(
        al_reverse(data_rev),
        al_reverse(rforms_rev),
        opt_sigs,
        opt_lbls,
        seen_syms,
        matched_sigs,
        rt_ptypes
      )
    );
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_truthy(xa_air_proper_list_p(f)))) {
      return xa_acr_err("acr-manifest: malformed form in rt-forms");
    } else {
      const auto kw = xa_air_rt_kw_str(al_head(f));
      if (al_equal(kw, "data")) {
        const auto dr = xa_air_parse_data(f);
        if (al_truthy(xa_air_err_p(dr))) {
          return xa_acr_err(al_cat("acr-manifest: invalid data form: ", al_tail(dr)));
        } else {
          const auto drec = al_tail(dr);
          const auto dnm = al_nth(int64_t{0}, drec);
          if (!(al_is_null(xa_sb_get(dnm, stock_rt)))) {
            return xa_acr_err(al_cat("acr-manifest: AIR data collides with stock routine ", dnm));
          } else if (!(al_is_null(xa_sb_get(dnm, stock_data)))) {
            return xa_acr_err(al_cat("acr-manifest: AIR data collides with stock data ", dnm));
          } else if (!(al_is_null(xa_sb_get(dnm, seen_syms)))) {
            return xa_acr_err(al_cat("acr-manifest: duplicate AIR data symbol ", dnm));
          } else {
            return xa_acr_val_rt_forms(
              al_tail(forms),
              exp_sigs,
              stock_rt,
              stock_data,
              al_cons(drec, data_rev),
              rforms_rev,
              opt_sigs,
              opt_lbls,
              xa_sb_put(dnm, true, seen_syms),
              matched_sigs,
              rt_ptypes
            );
          }
        }
      } else if (al_equal(kw, "routine")) {
        const auto hdr = xa_air_rt_parse_routine_hdr(f);
        const auto nm = al_nth(int64_t{0}, hdr);
        const auto params = al_nth(int64_t{1}, hdr);
        const auto rets = al_nth(int64_t{2}, hdr);
        const auto attrs = al_nth(int64_t{3}, hdr);
        const auto ptypes = xa_acr_param_types(params, nullptr);
        const auto arity = xa_list_len(ptypes);
        const auto aliases = xa_acr_collect_entry_aliases(attrs, nullptr);
        const auto ehit = xa_sb_get(nm, exp_sigs);
        if (!(al_is_null(xa_sb_get(nm, stock_rt)))) {
          return xa_acr_err(al_cat("acr-manifest: routine overrides stock symbol ", nm));
        } else if (!(al_is_null(xa_sb_get(nm, stock_data)))) {
          return xa_acr_err(al_cat("acr-manifest: routine collides with stock data ", nm));
        } else if (!(al_is_null(xa_sb_get(nm, seen_syms)))) {
          return xa_acr_err(al_cat("acr-manifest: duplicate routine ", nm));
        } else if (al_is_null(ehit)) {
          return xa_acr_err(al_cat("acr-manifest: routine not in signature allowlist: ", nm));
        } else if ((!(al_equal(ptypes, al_head(al_tail(ehit))))) ||
          (!(al_equal(rets, al_tail(al_tail(ehit)))))) {
          return xa_acr_err(al_cat("acr-manifest: signature mismatch for routine ", nm));
        } else {
          const auto opt_lbls1 = xa_sb_put(nm, al_list(nm, nullptr, arity), opt_lbls);
          const auto seen1 = xa_sb_put(nm, true, seen_syms);
          const auto ar = xa_acr_val_aliases(aliases, arity, stock_rt, stock_data, opt_lbls1, seen1);
          if (!al_truthy(xa_acr_ok_p(ar))) {
            return ar;
          } else {
            return xa_acr_val_rt_forms(
              al_tail(forms),
              exp_sigs,
              stock_rt,
              stock_data,
              data_rev,
              al_cons(f, rforms_rev),
              xa_sb_put(nm, rets, opt_sigs),
              al_head(al_tail(ar)),
              al_tail(al_tail(ar)),
              xa_sb_put(nm, true, matched_sigs),
              xa_sb_put(nm, al_cons(ptypes, rets), rt_ptypes)
            );
          }
        }
      } else {
        return xa_acr_err(al_cat("acr-manifest: unsupported form kind in rt-forms: ", kw));
      }
    }
  }
}

/// Ensure every allowlisted entry in expected-sigs corresponded to an actual routine in rt-forms.
[[nodiscard]] AlVal xa_acr_check_all_sigs_matched(auto ks, auto matched) {
  if (al_is_null(ks)) {
    return xa_acr_ok(true);
  } else if (al_is_null(xa_sb_get(al_head(ks), matched))) {
    return xa_acr_err(al_cat("acr-manifest: expected-sigs routine missing from rt-forms: ", al_head(ks)));
  } else {
    return xa_acr_check_all_sigs_matched(al_tail(ks), matched);
  }
}

/// Ensure no label defined in extra-asm-ir collides with any stock runtime or stock data symbol.
[[nodiscard]] AlVal xa_acr_check_asm_no_stock_coll(auto ks, auto stock_rt, auto stock_data) {
  if (al_is_null(ks)) {
    return xa_acr_ok(true);
  } else if (al_equal(al_head(ks), "_start") || al_equal(al_head(ks), "xa_bss_base")) {
    return xa_acr_err(al_cat("acr-manifest: reserved ELF label ", al_head(ks)));
  } else if (!(al_is_null(xa_sb_get(al_head(ks), stock_rt)))) {
    return xa_acr_err(al_cat("acr-manifest: extra-asm-ir label collides with stock routine ", al_head(ks)));
  } else if (!(al_is_null(xa_sb_get(al_head(ks), stock_data)))) {
    return xa_acr_err(al_cat("acr-manifest: extra-asm-ir label collides with stock data ", al_head(ks)));
  } else {
    return xa_acr_check_asm_no_stock_coll(al_tail(ks), stock_rt, stock_data);
  }
}

/// Add every assembler definition to the combined text/data namespace, not only callable roots.
[[nodiscard]] AlVal xa_acr_join_asm_names(auto ks, auto seen) {
  if (al_is_null(ks)) {
    return xa_acr_ok(seen);
  } else if (!(al_is_null(xa_sb_get(al_head(ks), seen)))) {
    return xa_acr_err(al_cat("acr-manifest: duplicate text/data label ", al_head(ks)));
  } else {
    return xa_acr_join_asm_names(al_tail(ks), xa_sb_put(al_head(ks), true, seen));
  }
}

/// Validate declared handwritten ASM roots against normalized extra-asm-ir labels and stock symbols.
[[nodiscard]] AlVal xa_acr_val_asm_roots(auto roots, auto asm_lbls, auto stock_rt, auto stock_data, auto opt_sigs, auto opt_lbls, auto seen_syms) {
  if (al_is_null(roots)) {
    return xa_acr_ok(al_list(opt_sigs, opt_lbls, seen_syms));
  } else {
    const auto it = al_head(roots);
    if (!(al_is_pair(it) &&
      al_truthy(xa_air_proper_list_p(it)) &&
      (xa_list_len(it) == int64_t{3}) &&
      al_is_str(al_nth(int64_t{0}, it)) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{1}, it))) &&
      al_truthy(xa_air_proper_list_p(al_nth(int64_t{2}, it))))) {
      return xa_acr_err("acr-manifest: malformed asm-roots entry");
    } else {
      const auto nm = al_nth(int64_t{0}, it);
      const auto arity = xa_list_len(al_nth(int64_t{1}, it));
      const auto rets = al_nth(int64_t{2}, it);
      if (!(al_is_null(xa_sb_get(nm, stock_rt)))) {
        return xa_acr_err(al_cat("acr-manifest: asm root collides with stock routine ", nm));
      } else if (!(al_is_null(xa_sb_get(nm, stock_data)))) {
        return xa_acr_err(al_cat("acr-manifest: asm root collides with stock data ", nm));
      } else if (!(al_is_null(xa_sb_get(nm, seen_syms)))) {
        return xa_acr_err(al_cat("acr-manifest: duplicate asm root ", nm));
      } else if (al_is_null(xa_sb_get(nm, asm_lbls))) {
        return xa_acr_err(al_cat("acr-manifest: asm root not defined in extra-asm-ir: ", nm));
      } else {
        return xa_acr_val_asm_roots(
          al_tail(roots),
          asm_lbls,
          stock_rt,
          stock_data,
          xa_sb_put(nm, rets, opt_sigs),
          xa_sb_put(nm, al_list(nm, nullptr, arity), opt_lbls),
          xa_sb_put(nm, true, seen_syms)
        );
      }
    }
  }
}

/// Validate declared static .data labels against extra-data-ir definitions and stock symbols.
[[nodiscard]] AlVal xa_acr_val_data_labels(auto dlbls, auto ir_lbls, auto stock_rt, auto stock_data, auto seen_syms, auto decl_map) {
  if (al_is_null(dlbls)) {
    return xa_acr_ok(al_cons(seen_syms, decl_map));
  } else {
    const auto nm = al_head(dlbls);
    if (!al_is_str(nm)) {
      return xa_acr_err("acr-manifest: non-string entry in data-labels");
    } else if (al_equal(nm, "_start") || al_equal(nm, "xa_bss_base")) {
      return xa_acr_err(al_cat("acr-manifest: reserved ELF label ", nm));
    } else if (!(al_is_null(xa_sb_get(nm, stock_rt)))) {
      return xa_acr_err(al_cat("acr-manifest: data label collides with stock routine ", nm));
    } else if (!(al_is_null(xa_sb_get(nm, stock_data)))) {
      return xa_acr_err(al_cat("acr-manifest: data label collides with stock data ", nm));
    } else if (!(al_is_null(xa_sb_get(nm, seen_syms)))) {
      return xa_acr_err(al_cat("acr-manifest: duplicate data label ", nm));
    } else if (al_is_null(xa_sb_get(nm, ir_lbls))) {
      return xa_acr_err(al_cat("acr-manifest: declared data label missing from extra-data-ir: ", nm));
    } else {
      return xa_acr_val_data_labels(
        al_tail(dlbls),
        ir_lbls,
        stock_rt,
        stock_data,
        xa_sb_put(nm, true, seen_syms),
        xa_sb_put(nm, true, decl_map)
      );
    }
  }
}

/// Ensure every (label ...) emitted in extra-data-ir is explicitly listed in data-labels.
[[nodiscard]] AlVal xa_acr_check_no_undeclared_data_lbls(auto ks, auto decl_map) {
  if (al_is_null(ks)) {
    return xa_acr_ok(true);
  } else if (al_is_null(xa_sb_get(al_head(ks), decl_map))) {
    return xa_acr_err(al_cat("acr-manifest: undeclared label in extra-data-ir: ", al_head(ks)));
  } else {
    return xa_acr_check_no_undeclared_data_lbls(al_tail(ks), decl_map);
  }
}

/// Build a membership map of declared relocation targets and verify each resolves to a known optional symbol.
[[nodiscard]] AlVal xa_acr_val_reloc_targets(auto targets, auto known_syms, auto acc) {
  if (al_is_null(targets)) {
    return xa_acr_ok(acc);
  } else {
    const auto tgt = al_head(targets);
    if (!al_is_str(tgt)) {
      return xa_acr_err("acr-manifest: non-string relocation target");
    } else if (al_is_null(xa_sb_get(tgt, known_syms))) {
      return xa_acr_err(al_cat("acr-manifest: unresolved relocation target ", tgt));
    } else {
      return xa_acr_val_reloc_targets(al_tail(targets), known_syms, xa_sb_put(tgt, true, acc));
    }
  }
}

/// Ensure every (quad-label ...) found in extra-data-ir is declared in reloc-targets and resolves.
[[nodiscard]] AlVal xa_acr_check_ir_relocs(auto ir_relocs, auto decl_relocs, auto known_syms) {
  if (al_is_null(ir_relocs)) {
    return xa_acr_ok(true);
  } else {
    const auto tgt = al_head(ir_relocs);
    if (al_is_null(xa_sb_get(tgt, decl_relocs))) {
      return xa_acr_err(al_cat("acr-manifest: undeclared quad-label relocation in extra-data-ir: ", tgt));
    } else if (al_is_null(xa_sb_get(tgt, known_syms))) {
      return xa_acr_err(al_cat("acr-manifest: unresolved quad-label target in extra-data-ir: ", tgt));
    } else {
      return xa_acr_check_ir_relocs(al_tail(ir_relocs), decl_relocs, known_syms);
    }
  }
}

/// Validate bridge-map entries ((user-fn rt-target arity) ...) against optional routines only.
[[nodiscard]] AlVal xa_acr_val_bridge_map(auto bmap, auto rt_ptypes, auto seen_users) {
  if (al_is_null(bmap)) {
    return xa_acr_ok(seen_users);
  } else {
    const auto it = al_head(bmap);
    if (!(al_is_pair(it) &&
      al_truthy(xa_air_proper_list_p(it)) &&
      (xa_list_len(it) == int64_t{3}) &&
      al_is_str(al_nth(int64_t{0}, it)) &&
      al_is_str(al_nth(int64_t{1}, it)) &&
      al_is_int(al_nth(int64_t{2}, it)))) {
      return xa_acr_err("acr-manifest: malformed bridge-map entry");
    } else {
      const auto ufn = al_nth(int64_t{0}, it);
      const auto rtgt = al_nth(int64_t{1}, it);
      const auto arity = al_nth(int64_t{2}, it);
      const auto rhit = xa_sb_get(rtgt, rt_ptypes);
      if (!(al_is_null(xa_sb_get(ufn, seen_users)))) {
        return xa_acr_err(al_cat("acr-manifest: duplicate bridge user function ", ufn));
      } else if (al_is_null(rhit)) {
        return xa_acr_err(al_cat("acr-manifest: bridge target is not an optional routine: ", rtgt));
      } else if (!(xa_list_len(al_head(al_tail(rhit))) == arity)) {
        return xa_acr_err(al_cat("acr-manifest: bridge arity mismatch for ", ufn));
      } else if (!al_truthy(xa_acr_all_val_types_p(al_head(al_tail(rhit))))) {
        return xa_acr_err(al_cat("acr-manifest: bridge target must take val parameters: ", rtgt));
      } else if (!(al_equal(al_tail(al_tail(rhit)), al_list("val")))) {
        return xa_acr_err(al_cat("acr-manifest: bridge target must return (val): ", rtgt));
      } else {
        return xa_acr_val_bridge_map(al_tail(bmap), rt_ptypes, xa_sb_put(ufn, it, seen_users));
      }
    }
  }
}

/// Validate against stock labels and data indexed from the compiler's own bundled runtime.
// local
[[nodiscard]] AlVal xa_acr_validate_manifest_with_stock(auto man, auto stock_raw) {
  if (!(al_is_pair(man) &&
    al_truthy(xa_air_proper_list_p(man)) &&
    (xa_list_len(man) == int64_t{9}) &&
    al_is_str(xa_acr_man_name(man)))) {
    return xa_acr_err("acr-manifest: malformed manifest record");
  } else {
    const auto esr = xa_acr_index_expected_sigs(xa_acr_man_expected_sigs(man), AlMap{});
    if (!al_truthy(xa_acr_ok_p(esr))) {
      return esr;
    } else {
      const auto exp_sigs = al_tail(esr);
      const auto stock_rt = xa_sb_put("_start", true, xa_sb_put("xa_bss_base", true, al_nth(int64_t{3}, stock_raw)));
      const auto stock_data = xa_acr_stock_data_names_from(al_nth(int64_t{0}, stock_raw));
      const auto rtr = xa_acr_val_rt_forms(
        xa_acr_man_rt_forms(man),
        exp_sigs,
        stock_rt,
        stock_data,
        nullptr,
        nullptr,
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{},
        AlMap{}
      );
      if (!al_truthy(xa_acr_ok_p(rtr))) {
        return rtr;
      } else {
        const auto rtv = al_tail(rtr);
        const auto opt_data = al_nth(int64_t{0}, rtv);
        const auto opt_rforms = al_nth(int64_t{1}, rtv);
        const auto opt_sigs0 = al_nth(int64_t{2}, rtv);
        const auto opt_lbls0 = al_nth(int64_t{3}, rtv);
        const auto seen0 = al_nth(int64_t{4}, rtv);
        const auto matched_sigs = al_nth(int64_t{5}, rtv);
        const auto rt_ptypes = al_nth(int64_t{6}, rtv);
        const auto msr = xa_acr_check_all_sigs_matched(al_map_keys(exp_sigs), matched_sigs);
        if (!al_truthy(xa_acr_ok_p(msr))) {
          return msr;
        } else {
          const auto asm_norm = xa_norm_insts(xa_acr_man_extra_asm_ir(man));
          const auto asr = xa_acr_scan_asm_ir(asm_norm, AlMap{}, nullptr);
          if (!al_truthy(xa_acr_ok_p(asr))) {
            return asr;
          } else {
            const auto asm_lbls = al_head(al_tail(asr));
            const auto asm_names = al_map_keys(asm_lbls);
            const auto acr = xa_acr_check_asm_no_stock_coll(asm_names, stock_rt, stock_data);
            const auto asj = xa_acr_join_asm_names(asm_names, seen0);
            if (!(al_truthy(xa_acr_ok_p(acr)) &&
              al_truthy(xa_acr_ok_p(asj)) &&
              al_is_null(al_tail(al_tail(asr))))) {
              if (!al_truthy(xa_acr_ok_p(acr))) {
                return acr;
              } else if (!al_truthy(xa_acr_ok_p(asj))) {
                return asj;
              } else {
                return xa_acr_err("acr-manifest: quad-label outside data");
              }
            } else {
              const auto arr = xa_acr_val_asm_roots(
                xa_acr_man_asm_roots(man),
                asm_lbls,
                stock_rt,
                stock_data,
                opt_sigs0,
                opt_lbls0,
                seen0
              );
              if (!al_truthy(xa_acr_ok_p(arr))) {
                return arr;
              } else {
                const auto arv = al_tail(arr);
                const auto opt_sigs = al_nth(int64_t{0}, arv);
                const auto opt_lbls = al_nth(int64_t{1}, arv);
                const auto seen1 = al_tail(asj);
                const auto data_norm = xa_norm_insts(xa_acr_man_extra_data_ir(man));
                const auto dsr = xa_acr_scan_asm_ir(data_norm, AlMap{}, nullptr);
                if (!al_truthy(xa_acr_ok_p(dsr))) {
                  return dsr;
                } else {
                  const auto ir_dlbls = al_head(al_tail(dsr));
                  const auto ir_relocs = al_tail(al_tail(dsr));
                  const auto dlr = xa_acr_val_data_labels(
                    xa_acr_man_data_labels(man),
                    ir_dlbls,
                    stock_rt,
                    stock_data,
                    seen1,
                    AlMap{}
                  );
                  if (!al_truthy(xa_acr_ok_p(dlr))) {
                    return dlr;
                  } else {
                    const auto seen2 = al_head(al_tail(dlr));
                    const auto decl_dlbls = al_tail(al_tail(dlr));
                    const auto udr = xa_acr_check_no_undeclared_data_lbls(al_map_keys(ir_dlbls), decl_dlbls);
                    if (!al_truthy(xa_acr_ok_p(udr))) {
                      return udr;
                    } else {
                      const auto rtr2 = xa_acr_val_reloc_targets(xa_acr_man_reloc_targets(man), seen2, AlMap{});
                      if (!al_truthy(xa_acr_ok_p(rtr2))) {
                        return rtr2;
                      } else {
                        const auto irr = xa_acr_check_ir_relocs(ir_relocs, al_tail(rtr2), seen2);
                        if (!al_truthy(xa_acr_ok_p(irr))) {
                          return irr;
                        } else {
                          const auto bmr = xa_acr_val_bridge_map(xa_acr_man_bridge_map(man), rt_ptypes, AlMap{});
                          if (!al_truthy(xa_acr_ok_p(bmr))) {
                            return bmr;
                          } else {
                            return xa_acr_ok(al_list(opt_data, opt_rforms, opt_sigs, opt_lbls, asm_norm, data_norm, al_tail(bmr)));
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Index handwritten ASM root signatures into a map (name -> root-entry) for O(1) call-site lookup.
[[nodiscard]] AlVal xa_acr_index_asm_roots(auto roots, auto acc) {
  if (al_is_null(roots)) {
    return acc;
  } else {
    return xa_acr_index_asm_roots(
      al_tail(roots),
      xa_sb_put(al_head(al_head(roots)), al_head(roots), acc)
    );
  }
}

/// Check explicit native ABI argument types, including the exact count.
// local
[[nodiscard]] AlVal xa_acr_asm_args_match(auto args, auto types, auto table) {
  if (al_is_null(args)) {
    return al_is_null(types);
  } else if (al_is_null(types)) {
    return nullptr;
  } else if (al_equal(xa_air_v_op_type(al_head(args), table), al_head(types))) {
    return xa_acr_asm_args_match(al_tail(args), al_tail(types), table);
  } else {
    return nullptr;
  }
}

/// AIR's built-in verifier does not enforce handwritten call.rt signatures.
// local
[[nodiscard]] AlVal xa_acr_asm_signature_ok(auto args, auto rets, auto table, auto roots_m) {
  const auto root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m);
  return al_or(
    al_is_null(root),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{2}, root), rets),
        [&]() -> AlVal {
          return xa_acr_asm_args_match(al_tail(args), al_nth(int64_t{1}, root), table);
        }
      );
    }
  );
}

/// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
[[nodiscard]] AlVal xa_acr_check_asm_insts(auto is, auto i, auto n, auto table, auto roots_m, auto pfx) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(is, i);
    const auto op = xa_air_inst_op(ins);
    if (al_truthy(xa_air_v_any_call_op_p(op)) &&
      (!(al_truthy(xa_acr_asm_signature_ok(
        xa_air_inst_args(ins),
        xa_acr_param_types(xa_air_inst_dsts(ins), nullptr),
        table,
        roots_m
      ))))) {
      throw std::runtime_error(al_str(al_cat(pfx, al_cat(": ASM call signature mismatch: ", xa_air_v_callee_name(xa_air_inst_args(ins))))));
    } else {
      return xa_acr_check_asm_insts(is, al_fx_add(i, int64_t{1}), n, table, roots_m, pfx);
    }
  }
}

/// Tail calls use the enclosing ABI return type instead of lowered destinations.
// local
[[nodiscard]] AlVal xa_acr_check_asm_blocks(auto bs, auto i, auto n, auto table, auto rets, auto roots_m, auto pfx) {
  if (i >= n) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(bs, i);
    const auto is = xa_air_blk_insts(b);
    const auto term = xa_air_blk_term(b);
    const auto op = xa_air_term_op(term);
    (void)(xa_acr_check_asm_insts(is, int64_t{0}, xa_air_v_ninsts(is), table, roots_m, pfx));
    if ((al_equal(op, "tailcall.rt") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      (!(al_truthy(xa_acr_asm_signature_ok(xa_air_term_args(term), rets, table, roots_m))))) {
      throw std::runtime_error(al_str(al_cat(pfx, al_cat(": ASM tailcall signature mismatch: ", xa_air_v_callee_name(xa_air_term_args(term))))));
    } else {
      return xa_acr_check_asm_blocks(bs, al_fx_add(i, int64_t{1}), n, table, rets, roots_m, pfx);
    }
  }
}

/// Walk every lowered optional routine against the indexed handwritten ASM root map with error prefix pfx.
[[nodiscard]] AlVal xa_acr_check_asm_calls_m(auto fs, auto roots_m, auto pfx) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto f = al_head(fs);
    const auto bs = xa_air_fn_blocks(f);
    (void)(xa_acr_check_asm_blocks(
      bs,
      int64_t{0},
      xa_air_v_nblks(bs),
      xa_air_fn_valtbl(f),
      xa_air_fn_rets(f),
      roots_m,
      pfx
    ));
    return xa_acr_check_asm_calls_m(al_tail(fs), roots_m, pfx);
  }
}

/// Check all handwritten call boundaries before emitting native code.
[[nodiscard]] AlVal xa_acr_check_asm_calls(auto fs, auto roots) {
  return xa_acr_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, AlMap{}), "acr-adapter");
}

/// Match one normalized 6-instruction xa-rt-data-bclo record at the head of xs; returns (list clbl flbl tail) or nil.
// local
[[nodiscard]] AlVal xa_acr_data_bclo_at_p(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs)) || al_is_null(al_tail(al_tail(xs)))) {
    return nullptr;
  } else {
    const auto i0 = al_head(xs);
    const auto xs1 = al_tail(xs);
    const auto i1 = al_head(xs1);
    const auto xs2 = al_tail(xs1);
    const auto i2 = al_head(xs2);
    const auto xs3 = al_tail(xs2);
    if (al_is_pair(i0) &&
      (al_head(i0) == int64_t{0}) &&
      al_is_str(al_nth(int64_t{1}, i0)) &&
      al_is_pair(i1) &&
      (al_head(i1) == int64_t{46}) &&
      al_equal(al_nth(int64_t{1}, i1), int64_t{10272}) &&
      al_is_pair(i2) &&
      (al_head(i2) == int64_t{47}) &&
      al_is_str(al_nth(int64_t{1}, i2)) &&
      al_is_pair(xs3) &&
      al_is_pair(al_tail(xs3)) &&
      al_is_pair(al_tail(al_tail(xs3)))) {
      const auto i3 = al_head(xs3);
      const auto xs4 = al_tail(xs3);
      const auto i4 = al_head(xs4);
      const auto xs5 = al_tail(xs4);
      const auto i5 = al_head(xs5);
      if (al_is_pair(i3) &&
        (al_head(i3) == int64_t{46}) &&
        al_is_pair(i4) &&
        (al_head(i4) == int64_t{46}) &&
        al_equal(al_nth(int64_t{1}, i4), int64_t{0}) &&
        al_is_pair(i5) &&
        (al_head(i5) == int64_t{46}) &&
        al_equal(al_nth(int64_t{1}, i5), int64_t{7})) {
        return al_list(al_nth(int64_t{1}, i0), al_nth(int64_t{1}, i2), al_tail(xs5));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Scan normalized static .data IR into (cons bclo-target-map non-bclo-relocs) for optional runtime shaking.
// local
[[nodiscard]] AlVal xa_acr_scan_data_bclos(auto xs, auto bclo_m, auto extra_relocs) {
  if (al_is_null(xs)) {
    return al_cons(bclo_m, extra_relocs);
  } else {
    const auto hit = xa_acr_data_bclo_at_p(xs);
    if (!al_is_null(hit)) {
      return xa_acr_scan_data_bclos(
        al_nth(int64_t{2}, hit),
        xa_sb_put(al_nth(int64_t{0}, hit), al_nth(int64_t{1}, hit), bclo_m),
        extra_relocs
      );
    } else {
      const auto ins = al_head(xs);
      return xa_acr_scan_data_bclos(
        al_tail(xs),
        bclo_m,
        al_if((al_is_pair(ins) && (al_head(ins) == int64_t{47}) && al_is_str(al_nth(int64_t{1}, ins))), [&]() { return al_cons(al_nth(int64_t{1}, ins), extra_relocs); }, [&]() { return extra_relocs; })
      );
    }
  }
}

/// Keep all non-bclo static .data items and only bclo records whose target routine survived tree-shaking.
// local
[[nodiscard]] AlVal xa_acr_shake_data_norm(auto xs, auto visited, auto alias_m0, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto hit = xa_acr_data_bclo_at_p(xs);
    if (!al_is_null(hit)) {
      const auto flbl = al_nth(int64_t{1}, hit);
      const auto canon = xa_sb_get_val(flbl, alias_m0);
      const auto keep = al_or(al_is_null(canon), [&]() -> AlVal { return xa_sb_has_p(canon, visited); });
      if (al_truthy(keep)) {
        const auto xs1 = al_tail(xs);
        const auto xs2 = al_tail(xs1);
        const auto xs3 = al_tail(xs2);
        const auto xs4 = al_tail(xs3);
        const auto xs5 = al_tail(xs4);
        return xa_acr_shake_data_norm(
          al_nth(int64_t{2}, hit),
          visited,
          alias_m0,
          al_cons(al_head(xs5), al_cons(al_head(xs4), al_cons(al_head(xs3), al_cons(al_head(xs2), al_cons(al_head(xs1), al_cons(al_head(xs), acc))))))
        );
      } else {
        return xa_acr_shake_data_norm(al_nth(int64_t{2}, hit), visited, alias_m0, acc);
      }
    } else {
      return xa_acr_shake_data_norm(al_tail(xs), visited, alias_m0, al_cons(al_head(xs), acc));
    }
  }
}

/// Map each bclo label clbl in bclo-m to the canonical optional routine name of its target flbl.
// local
[[nodiscard]] AlVal xa_acr_add_bclo_aliases(auto ks, auto bclo_m, auto alias_m0, auto alias_m) {
  if (al_is_null(ks)) {
    return alias_m;
  } else {
    const auto clbl = al_head(ks);
    const auto flbl = xa_sb_get_val(clbl, bclo_m);
    const auto canon = al_if(al_is_str(flbl), [&]() { return xa_sb_get_val(flbl, alias_m0); }, [&]() { return nullptr; });
    return xa_acr_add_bclo_aliases(
      al_tail(ks),
      bclo_m,
      alias_m0,
      al_if(al_is_null(canon), [&]() { return alias_m; }, [&]() { return xa_sb_put(clbl, canon, alias_m); })
    );
  }
}

/// Map every fn-lbl-map key (e.g. __acr_b_*) whose target routine is in alias-m0 to that canonical routine name.
// local
[[nodiscard]] AlVal xa_acr_add_fnlbl_aliases(auto ks, auto fn_lbl_map, auto alias_m0, auto alias_m) {
  if (al_is_null(ks)) {
    return alias_m;
  } else {
    const auto k = al_head(ks);
    const auto ent = xa_sb_get_val(k, fn_lbl_map);
    const auto rtgt = al_if(al_is_pair(ent), [&]() { return al_nth(int64_t{0}, ent); }, [&]() { return nullptr; });
    const auto canon = al_if(al_is_str(rtgt), [&]() { return xa_sb_get_val(rtgt, alias_m0); }, [&]() { return nullptr; });
    return xa_acr_add_fnlbl_aliases(
      al_tail(ks),
      fn_lbl_map,
      alias_m0,
      al_if(al_is_null(canon), [&]() { return alias_m; }, [&]() { return xa_sb_put(k, canon, alias_m); })
    );
  }
}

/// Collect all string label references from normalized x86-64 handwritten ASM IR (jcc, jmp, call, rip-rel, quad-label).
[[nodiscard]] AlVal xa_acr_scan_x64_asm_refs(auto insts, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return int64_t{-1}; });
    if ((op == int64_t{5}) || (op == int64_t{15}) || (op == int64_t{16})) {
      const auto t2 = al_nth(int64_t{2}, ins);
      return xa_acr_scan_x64_asm_refs(
        al_tail(insts),
        al_if(al_is_str(t2), [&]() { return al_cons(t2, acc); }, [&]() { return acc; })
      );
    } else if ((op == int64_t{7}) || (op == int64_t{9}) || (op == int64_t{17}) || (op == int64_t{47})) {
      const auto t1 = al_nth(int64_t{1}, ins);
      return xa_acr_scan_x64_asm_refs(
        al_tail(insts),
        al_if(al_is_str(t1), [&]() { return al_cons(t1, acc); }, [&]() { return acc; })
      );
    } else {
      return xa_acr_scan_x64_asm_refs(al_tail(insts), acc);
    }
  }
}

/// Collect all string label references from AArch64 handwritten ASM IR (branches, calls, adr, reloc words).
[[nodiscard]] AlVal xa_acr_scan_a64_asm_refs(auto insts, auto acc) {
  if (al_is_null(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("b")) ||
      al_eq(op, al_sym("b-far")) ||
      al_eq(op, al_sym("bl")) ||
      al_eq(op, al_sym("u64-lbl")) ||
      al_eq(op, al_sym("addr"))) {
      const auto t1 = al_nth(int64_t{1}, ins);
      return xa_acr_scan_a64_asm_refs(
        al_tail(insts),
        al_if(al_is_str(t1), [&]() { return al_cons(t1, acc); }, [&]() { return acc; })
      );
    } else if (al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far")) ||
      al_eq(op, al_sym("adr-lbl")) ||
      al_eq(op, al_sym("adr-lbl-add")) ||
      al_eq(op, al_sym("adr-ldr-x"))) {
      const auto t2 = al_nth(int64_t{2}, ins);
      return xa_acr_scan_a64_asm_refs(
        al_tail(insts),
        al_if(al_is_str(t2), [&]() { return al_cons(t2, acc); }, [&]() { return acc; })
      );
    } else if (al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far")) ||
      al_eq(op, al_sym("adr-str-x"))) {
      const auto t3 = al_nth(int64_t{3}, ins);
      return xa_acr_scan_a64_asm_refs(
        al_tail(insts),
        al_if(al_is_str(t3), [&]() { return al_cons(t3, acc); }, [&]() { return acc; })
      );
    } else {
      return xa_acr_scan_a64_asm_refs(al_tail(insts), acc);
    }
  }
}

/// Preserve the original ISA/PAL impl chain, adding only the disabled ACR feature arms.
/// stash-mode: 'open (object/--lib), 'none (closed binary with no recv-match), or 'tracked (closed binary with recv-match).
// local
[[nodiscard]] AlVal xa_acr_feature_target(auto target, auto node_p, auto reactor_p, auto stash_mode) {
  if (al_truthy(node_p) && al_truthy(reactor_p) && al_eq(stash_mode, al_sym("tracked"))) {
    return target;
  } else {
    const auto td = al_if(al_is_str(target), [&]() { return xa_tgt_lookup(target); }, [&]() { return target; });
    const auto chain = xa_air_rt_target_chain(target);
    const auto r0 = [&]() -> AlVal {
      if (al_eq(stash_mode, al_sym("none"))) {
        return al_cons("acr-no-recv-stash", chain);
      } else if (al_eq(stash_mode, al_sym("open"))) {
        return al_cons("acr-open-stash", chain);
      } else {
        return chain;
      }
    }();
    const auto r = al_if(al_truthy(reactor_p), [&]() { return r0; }, [&]() { return al_cons("acr-no-reactor", r0); });
    return al_list(
      al_nth(int64_t{0}, td),
      al_nth(int64_t{1}, td),
      al_nth(int64_t{2}, td),
      al_nth(int64_t{3}, td),
      al_nth(int64_t{4}, td),
      al_nth(int64_t{5}, td),
      al_nth(int64_t{6}, td),
      al_if(al_truthy(node_p), [&]() { return r; }, [&]() { return al_cons("acr-no-node", r); })
    );
  }
}

/// Detect any visited routine from the reactor manifest, including UDP, Unix, signals and probe hooks.
// local
[[nodiscard]] AlVal xa_acr_reached_reactor_p(auto sigs, auto visited) {
  return al_and(
    al_is_pair(sigs),
    [&]() -> AlVal {
      return al_or(
        xa_sb_has_p(al_head(al_head(sigs)), visited),
        [&]() -> AlVal {
          return xa_acr_reached_reactor_p(al_tail(sigs), visited);
        }
      );
    }
  );
}

/// Stock node builtin labels may also be roots (e.g. address-taken aliases).
// local
[[nodiscard]] AlVal xa_acr_stock_node_ref_p(auto refs) {
  return al_and(
    al_is_pair(refs),
    [&]() -> AlVal {
      return al_or(
        al_equal(al_head(refs), "rt_b_node_listen"),
        [&]() -> AlVal {
          return al_or(
            al_equal(al_head(refs), "rt_b_node_connect"),
            [&]() -> AlVal {
              return al_or(
                al_equal(al_head(refs), "rt_clo_node_listen"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(al_head(refs), "rt_clo_node_connect"),
                    [&]() -> AlVal {
                      return xa_acr_stock_node_ref_p(al_tail(refs));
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

/// Return true iff refs contains string name nm.
[[nodiscard]] AlVal xa_acr_refs_has_p(auto nm, auto refs) {
  return al_and(
    al_is_pair(refs),
    [&]() -> AlVal {
      return al_or(
        al_equal(al_head(refs), nm),
        [&]() -> AlVal {
          return xa_acr_refs_has_p(nm, al_tail(refs));
        }
      );
    }
  );
}

/// Remove stock rt_b_recv_stash_{put,take} from refs when a closed ACR executable links its own TC+122968 wrappers.
[[nodiscard]] AlVal xa_acr_drop_stash_refs(auto refs, auto acc) {
  if (al_is_null(refs)) {
    return al_reverse(acc);
  } else {
    const auto x = al_head(refs);
    return xa_acr_drop_stash_refs(
      al_tail(refs),
      al_if((al_equal(x, "rt_b_recv_stash_put") || al_equal(x, "rt_b_recv_stash_take")), [&]() { return acc; }, [&]() { return al_cons(x, acc); })
    );
  }
}

/// Add rt_acr_recv_stash_{put,take} to optional roots whenever user code references stock rt_b_recv_stash_{put,take}.
[[nodiscard]] AlVal xa_acr_add_stash_opt_refs(auto u_refs, auto opt_refs) {
  const auto r1 = al_if(al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs)), [&]() { return al_cons("rt_acr_recv_stash_put", opt_refs); }, [&]() { return opt_refs; });
  if (al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs))) {
    return al_cons("rt_acr_recv_stash_take", r1);
  } else {
    return r1;
  }
}

/// Recognize any node routine or remote registration endpoint, even without a node builtin root.
// local
[[nodiscard]] AlVal xa_acr_reached_node_p(auto names) {
  return al_and(
    al_is_pair(names),
    [&]() -> AlVal {
      return al_or(
        xa_acr_p_starts_with_p(al_head(names), "rt_acr_node_"),
        [&]() -> AlVal {
          return al_or(
            al_equal(al_head(names), "rt_acr_rmon_add"),
            [&]() -> AlVal {
              return al_or(
                al_equal(al_head(names), "rt_acr_rwatch_attach"),
                [&]() -> AlVal {
                  return xa_acr_reached_node_p(al_tail(names));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Probe the closed call graph without passive scheduler/actor hooks. Re-enable features reached by any
/// independent root, then rescan for their newly exposed dependencies. Each feature can only be added.
// local
[[nodiscard]] AlVal xa_acr_feature_reach(auto roots, auto aliases, auto bodies, auto target, auto node_p, auto reactor_p, auto stash_mode) {
  const auto td = xa_acr_feature_target(target, node_p, reactor_p, stash_mode);
  const auto seen = xa_air_rt_raw_worklist(roots, AlMap{}, aliases, bodies, td, AlMap{});
  const auto node1 = al_or(node_p, [&]() -> AlVal { return xa_acr_reached_node_p(al_map_keys(seen)); });
  const auto reactor1 = al_or(
    reactor_p,
    [&]() -> AlVal {
      return al_or(
        node1,
        [&]() -> AlVal {
          return xa_acr_reached_reactor_p(xa_acr_reactor_expected_sigs(), seen);
        }
      );
    }
  );
  if (al_equal(node1, node_p) && al_equal(reactor1, reactor_p)) {
    return al_cons(seen, td);
  } else {
    return xa_acr_feature_reach(roots, aliases, bodies, target, node1, reactor1, stash_mode);
  }
}

/// Index reactor syscall stubs as graph leaves, so unused assembly does not escape AIR pruning.
// local
[[nodiscard]] AlVal xa_acr_reactor_asm_leaves(auto roots, auto m) {
  if (al_is_null(roots)) {
    return m;
  } else {
    const auto nm = al_head(al_head(roots));
    return xa_acr_reactor_asm_leaves(al_tail(roots), xa_sb_put(nm, nm, m));
  }
}

/// Add the optional reactor syscall labels to the assembly leaf map.
// local
[[nodiscard]] AlVal xa_acr_optional_asm_leaves(auto m) {
  return xa_acr_reactor_asm_leaves(xa_acr_reactor_asm_roots(true), m);
}

/// Omit unreferenced syscall stub bodies. The x86-64 sigreturn failure label is local to its stub.
// local
[[nodiscard]] AlVal xa_acr_prune_asm_leaves(auto ir, auto lbl_op, auto leaves, auto visited, auto keep, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(ir);
    const auto label = al_if(al_equal(al_head(ins), lbl_op), [&]() { return al_nth(int64_t{1}, ins); }, [&]() { return nullptr; });
    const auto keep1 = [&]() -> AlVal {
      if (al_is_null(label) || al_equal(label, "rt_acr_signal_return_failed")) {
        return keep;
      } else if (al_truthy(xa_sb_has_p(label, leaves))) {
        return xa_sb_has_p(label, visited);
      } else {
        return true;
      }
    }();
    return xa_acr_prune_asm_leaves(
      al_tail(ir),
      lbl_op,
      leaves,
      visited,
      keep1,
      al_if(al_truthy(keep1), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
    );
  }
}

/// Closed ELF images retain only reachable optional syscall stubs.
[[nodiscard]] AlVal xa_acr_shake_asm(auto ir, auto lbl_op, auto shaken) {
  return xa_acr_prune_asm_leaves(
    ir,
    lbl_op,
    xa_acr_optional_asm_leaves(AlMap{}),
    al_nth(int64_t{2}, shaken),
    true,
    nullptr
  );
}

/// Pre-shake optional ACR routines and builtin closure records from lowered AIR, ASM and relocations.
/// Return (kept-rforms kept-data-norm visited optional-target); stock lowering keeps its original target.
[[nodiscard]] AlVal xa_acr_shake_opt_bundle(auto opt_rforms, auto data_norm, auto asm_refs, auto user_refs, auto fn_lbl_map, auto target) {
  const auto ds = xa_acr_scan_data_bclos(data_norm, AlMap{}, nullptr);
  const auto bclo_m = al_head(ds);
  const auto extra_relocs = al_tail(ds);
  const auto maps = xa_air_rt_raw_build_maps_and_lbls(
    opt_rforms,
    AlMap{},
    AlMap{},
    AlMap{},
    nullptr,
    AlMap{}
  );
  const auto body_m = al_nth(int64_t{0}, maps);
  const auto alias_m0 = al_nth(int64_t{1}, maps);
  const auto alias_m1 = xa_acr_add_bclo_aliases(al_map_keys(bclo_m), bclo_m, alias_m0, alias_m0);
  const auto alias_m = xa_acr_optional_asm_leaves(xa_acr_add_fnlbl_aliases(al_map_keys(fn_lbl_map), fn_lbl_map, alias_m0, alias_m1));
  const auto wl0 = xa_rev_prepend(asm_refs, xa_rev_prepend(extra_relocs, user_refs));
  const auto node_p = al_or(al_is_pair(target), [&]() -> AlVal { return xa_acr_stock_node_ref_p(wl0); });
  const auto stash_mode = [&]() -> AlVal {
    if (al_is_pair(target)) {
      return al_sym("open");
    } else if (al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_put", wl0)) ||
      al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_take", wl0))) {
      return al_sym("tracked");
    } else {
      return al_sym("none");
    }
  }();
  const auto reach = xa_acr_feature_reach(wl0, alias_m, body_m, target, node_p, node_p, stash_mode);
  const auto visited = al_head(reach);
  const auto kept_rforms = xa_air_rt_raw_filter_forms(opt_rforms, visited, nullptr);
  const auto kept_data = xa_acr_shake_data_norm(data_norm, visited, alias_m0, nullptr);
  return al_list(kept_rforms, kept_data, visited, al_tail(reach));
}

/// Handwritten x86-64 leaf stub rt_acr_probe_stub(a: i64 in rdi, b: i64 in rsi) -> (a * 3) + b + 7.
[[nodiscard]] AlVal xa_acr_p0_stub_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_probe_stub"),
    mov_rr(int64_t{0}, int64_t{7}),
    add_rr(int64_t{0}, int64_t{7}),
    add_rr(int64_t{0}, int64_t{7}),
    add_rr(int64_t{0}, int64_t{6}),
    add_ri(int64_t{0}, int64_t{7}),
    ret()
  ));
}

/// Private P0 static .data IR with scalar word, mutable state, data-to-data relocs, and data-to-code reloc.
[[nodiscard]] AlVal xa_acr_p0_data_ir() {
  return al_reverse(xa_asm(
    nullptr,
    align8(),
    label("acr_probe_magic"),
    quad_data(int64_t{322420463}),
    label("acr_probe_state"),
    quad_data(int64_t{100}),
    label("acr_probe_table"),
    quad_label("acr_probe_magic"),
    quad_label("acr_probe_state"),
    quad_label("rt_acr_probe_stub")
  ));
}

/// Trusted bundled Alien-S v2 P0 fixture forms proving live lowering, AIR data, static relocs, and ASM dispatch.
[[nodiscard]] AlVal xa_acr_p0_rt_forms() {
  return sexp(
    sexp(
      al_sym("data"),
      "acr_d_probe_bytes",
      "raw",
      sexp(int64_t{66}, int64_t{69}, int64_t{65}, int64_t{77}, int64_t{48})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_probe_helper",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tbl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_probe_table")),
          sexp(
            al_sym("magic_p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tbl")), int64_t{0})
          ),
          sexp(
            al_sym("state_p"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tbl")), int64_t{8})
          ),
          sexp(
            al_sym("stub_p"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tbl")),
              int64_t{16}
            )
          ),
          sexp(al_sym("stub_sym"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_acr_probe_stub")),
          sexp(
            al_sym("magic"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("magic_p")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("old_s"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("state_p")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("bp"),
            al_sym("i64"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_probe_bytes"))
          ),
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
            )
          ),
          sexp(
            al_sym("b4"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{4})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("magic"), int64_t{322420463}),
            sexp(al_sym("!="), al_sym("stub_p"), al_sym("stub_sym")),
            sexp(al_sym("!="), al_sym("b0"), int64_t{66}),
            sexp(al_sym("!="), al_sym("b4"), int64_t{48})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("state_p")),
          int64_t{0},
          sexp(al_sym("+"), al_sym("old_s"), al_sym("x"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("stub_res"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_probe_stub", al_sym("x"), al_sym("old_s"))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("stub_res"), al_sym("old_s")), al_sym("x"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_probe_entry",
      sexp(sexp(al_sym("arg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), sexp(al_sym("entry"), "rt_acr_probe_alias")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("raw_x"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("arg")), int64_t{3})
          ),
          sexp(
            al_sym("res"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_probe_helper", al_sym("raw_x"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("res"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_probe_read_state",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_probe_state")),
          sexp(
            al_sym("v"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("v"), int64_t{3}))
        )
      )
    )
  );
}

/// Exact-signature allowlist matching xa-acr-p0-rt-forms.
[[nodiscard]] AlVal xa_acr_p0_expected_sigs() {
  return al_list(
    al_list("rt_acr_probe_helper", al_list("i64"), al_list("i64")),
    al_list("rt_acr_probe_entry", al_list("val"), al_list("val")),
    al_list("rt_acr_probe_read_state", nullptr, al_list("val"))
  );
}

/// Construct the checked P0 synthetic fixture manifest.
[[nodiscard]] AlVal xa_acr_p0_manifest() {
  return xa_acr_mk_manifest(
    "xa_acr_p0_probe",
    xa_acr_p0_rt_forms(),
    xa_acr_p0_expected_sigs(),
    al_list(
      al_list("acr-probe-step", "rt_acr_probe_entry", int64_t{1}),
      al_list("acr-probe-state", "rt_acr_probe_read_state", int64_t{0})
    ),
    xa_acr_p0_stub_ir(),
    al_list(al_list("rt_acr_probe_stub", al_list("i64", "i64"), al_list("i64"))),
    xa_acr_p0_data_ir(),
    al_list("acr_probe_magic", "acr_probe_state", "acr_probe_table"),
    al_list("acr_probe_magic", "acr_probe_state", "rt_acr_probe_stub")
  );
}

/// True iff f is exactly lib/acr_qos.aln's compile-time stamp `(def- qos-build-flag-p () -> bool nil)`;
/// a same-named definition with any other shape (another body, params, or return type) is left alone.
// local
[[nodiscard]] AlVal xa_acr_rt_qos_flag_def_p(auto f) {
  return (al_equal(f, sexp(
      al_sym("def-"),
      al_sym("qos-build-flag-p"),
      nullptr,
      al_sym("->"),
      al_sym("bool"),
      nullptr
    )) ||
    al_equal(f, sexp(
      al_sym("defun-local"),
      al_sym("qos-build-flag-p"),
      nullptr,
      al_sym("->"),
      al_sym("bool"),
      nullptr
    )));
}

/// True iff f is the module-flattened top-level form of lib/acr_qos.aln's compile-time stamp
/// (produced when Tier-1 macro caching or `--expand-macros` lowers `(module acr_qos ...)` ahead of codegen).
// local
[[nodiscard]] AlVal xa_acr_rt_qos_flat_flag_def_p(auto f) {
  return (al_equal(f, sexp(
      al_sym("defun-local"),
      al_sym("acr_qos/qos-build-flag-p"),
      nullptr,
      al_sym("->"),
      al_sym("bool"),
      nullptr
    )) ||
    al_equal(f, sexp(
      al_sym("def-"),
      al_sym("acr_qos/qos-build-flag-p"),
      nullptr,
      al_sym("->"),
      al_sym("bool"),
      nullptr
    )));
}

/// Replace the stamp definition inside one module body; returns (cons hit-count new-body).
// local
[[nodiscard]] AlVal xa_acr_rt_qos_stamp_body(auto body, auto acc, auto hits) {
  if (al_is_null(body)) {
    return al_cons(hits, al_reverse(acc));
  } else if (al_truthy(xa_acr_rt_qos_flag_def_p(al_head(body)))) {
    return xa_acr_rt_qos_stamp_body(
      al_tail(body),
      al_cons(al_list(
        al_head(al_head(body)),
        al_sym("qos-build-flag-p"),
        nullptr,
        al_sym("->"),
        al_sym("bool"),
        true
      ), acc),
      (hits + int64_t{1})
    );
  } else {
    return xa_acr_rt_qos_stamp_body(al_tail(body), al_cons(al_head(body), acc), hits);
  }
}

/// True iff f is the `(module acr_qos ...)` form.
// local
[[nodiscard]] AlVal xa_acr_rt_qos_module_p(auto f) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("module")) &&
    al_is_pair(al_tail(f)) &&
    al_eq(al_nth(int64_t{1}, f), al_sym("acr_qos")));
}

/// Walk top-level forms, stamping the flag inside `(module acr_qos ...)` or its flattened top-level lowering;
/// returns (cons hit-count forms).
// local
[[nodiscard]] AlVal xa_acr_rt_qos_stamp_loop(auto forms, auto acc, auto hits) {
  if (al_is_null(forms)) {
    return al_cons(hits, al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    if (al_truthy(xa_acr_rt_qos_module_p(f))) {
      const auto r = xa_acr_rt_qos_stamp_body(al_tail(al_tail(f)), nullptr, int64_t{0});
      return xa_acr_rt_qos_stamp_loop(
        al_tail(forms),
        al_cons(al_cons(al_sym("module"), al_cons(al_sym("acr_qos"), al_tail(r))), acc),
        (hits + al_head(r))
      );
    } else if (al_truthy(xa_acr_rt_qos_flat_flag_def_p(f))) {
      return xa_acr_rt_qos_stamp_loop(
        al_tail(forms),
        al_cons(al_list(
          al_head(f),
          al_sym("acr_qos/qos-build-flag-p"),
          nullptr,
          al_sym("->"),
          al_sym("bool"),
          true
        ), acc),
        (hits + int64_t{1})
      );
    } else {
      return xa_acr_rt_qos_stamp_loop(al_tail(forms), al_cons(f, acc), hits);
    }
  }
}

/// Stamp `--acr-rt-qos` into user forms: lib/acr_qos.aln's `qos-build-flag-p` becomes t. Programs
/// that do not import acr_qos compile byte-identically to the stock ACR entry.
[[nodiscard]] AlVal xa_acr_rt_qos_stamp_forms(auto forms) {
  return al_tail(xa_acr_rt_qos_stamp_loop(forms, nullptr, int64_t{0}));
}

/// `--acr-rt-qos` variant of xa-acr-compile-elf-packed (x86-64, -O1, preemptive).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_elf_rt_qos_packed(auto forms) {
  return xa_acr_compile_elf_packed(xa_acr_rt_qos_stamp_forms(forms));
}

/// `--acr-rt-qos` variant of xa-acr-compile-elf-o2-packed (x86-64, -O2, preemptive).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_elf_o2_rt_qos_packed(auto forms) {
  return xa_acr_compile_elf_o2_packed(xa_acr_rt_qos_stamp_forms(forms));
}

/// `--acr-rt-qos` variant of xa-acr-compile-elf-coop-packed (x86-64, -O1, cooperative).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_elf_coop_rt_qos_packed(auto forms) {
  return xa_acr_compile_elf_coop_packed(xa_acr_rt_qos_stamp_forms(forms));
}

/// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-packed (AArch64, -O1, preemptive).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_elf_rt_qos_packed(auto forms) {
  return xa_acr_compile_a64_elf_packed(xa_acr_rt_qos_stamp_forms(forms));
}

/// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-o2-packed (AArch64, -O2, preemptive).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_elf_o2_rt_qos_packed(auto forms) {
  return xa_acr_compile_a64_elf_o2_packed(xa_acr_rt_qos_stamp_forms(forms));
}

/// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-coop-packed (AArch64, -O1, cooperative).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_elf_coop_rt_qos_packed(auto forms) {
  return xa_acr_compile_a64_elf_coop_packed(xa_acr_rt_qos_stamp_forms(forms));
}

/// Run xa-acr-verify-post-ra-cfg-norm with explicit TC-addressing mode r15-p and assert acr-cfg fails closed.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_st_expect_cfg_err_mode(auto label, auto fn_name, auto ir, auto r15_p) {
  const auto r = al_try([=]() -> AlVal {
    return xa_acr_verify_post_ra_cfg_norm(fn_name, xa_norm_insts(ir), nullptr, r15_p);
  });
  if (al_eq(al_at_c<0>(r), al_sym("err")) &&
    al_truthy(xa_acr_p_starts_with_p(al_at_c<1>(r), "acr-cfg:"))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("acr-pass-selftest FAILED (expected acr-cfg reject for ", al_cat(label, al_cat("): ", al_format_sexp(r))))));
  }
}

/// Run xa-acr-verify-post-ra-cfg on a mutant IR list and assert that acr-cfg fails closed.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_st_expect_cfg_err(auto label, auto fn_name, auto ir) {
  return xa_acr_st_expect_cfg_err_jt(label, fn_name, ir, nullptr);
}

/// Run xa-acr-verify-post-ra-cfg-opts with jump-table map jm on a mutant IR list and assert that acr-cfg fails closed.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_st_expect_cfg_err_jt(auto label, auto fn_name, auto ir, auto jm) {
  const auto r = al_try([=]() -> AlVal {
    return xa_acr_verify_post_ra_cfg_opts(fn_name, ir, jm);
  });
  if (al_eq(al_at_c<0>(r), al_sym("err")) &&
    al_truthy(xa_acr_p_starts_with_p(al_at_c<1>(r), "acr-cfg:"))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("acr-pass-selftest FAILED (expected acr-cfg reject for ", al_cat(label, al_cat("): ", al_format_sexp(r))))));
  }
}

/// Assert that condition cond-p holds, otherwise abort selftest with msg.
// local
[[nodiscard]] AlVal xa_acr_st_assert(auto cond_p, auto msg) {
  if (al_truthy(cond_p)) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("acr-pass-selftest FAILED: ", msg)));
  }
}

/// Verify inline 2-instruction x86-64 preemption fast-path acceptance (GS + tc-r15) and fail-closed mutation rejection.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_st_inline_poll_cases() {
  const auto gs_b = xa_acr_inline_dec_bytes_gs();
  const auto r15_b = xa_acr_inline_dec_bytes_r15();
  const auto bad_off_b = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{746801253}),
    al_bytes_byte(int64_t{37}),
    al_bytes_u32(int64_t{122888}),
    al_bytes_byte(int64_t{1})
  ));
  const auto bad_imm_b = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{746801253}),
    al_bytes_byte(int64_t{37}),
    al_bytes_u32(int64_t{122880}),
    al_bytes_byte(int64_t{0})
  ));
  const auto loop_src = al_list(
    al_list(int64_t{0}, "xfn_ip_ok"),
    al_list(int64_t{9}, "rt_acr_poll"),
    al_list(int64_t{0}, ".Lhdr"),
    al_list(int64_t{9}, "rt_acr_poll"),
    al_list(int64_t{12}, int64_t{7}, int64_t{8}),
    al_list(int64_t{10}, int64_t{7}, int64_t{0}),
    al_list(int64_t{5}, "ne", ".Lhdr"),
    al_list(int64_t{21})
  );
  const auto gs_ir = xa_acr_inline_poll_x64(loop_src, "ip_ok", nullptr);
  const auto r15_ir = xa_acr_inline_poll_x64(loop_src, "ip_ok_r15", true);
  const auto gs_v = xa_acr_verify_post_ra_cfg_norm("ip_ok", gs_ir, nullptr, nullptr);
  const auto r15_v = xa_acr_verify_post_ra_cfg_norm("ip_ok_r15", r15_ir, nullptr, true);
  (void)(xa_acr_st_assert(al_eq(al_head(gs_v), true), "valid GS inline poll loop rejected"));
  (void)(xa_acr_st_assert(al_eq(al_head(r15_v), true), "valid tc-r15 inline poll loop rejected"));
  (void)(xa_acr_st_expect_cfg_err_mode(
    "inline-r15-loop-in-gs-mode",
    "ip_r15_gs",
    r15_ir,
    nullptr
  ));
  (void)(xa_acr_st_expect_cfg_err_mode("inline-gs-loop-in-r15-mode", "ip_gs_r15", gs_ir, true));
  (void)(xa_acr_st_expect_cfg_err_mode(
    "inline-r15-tail-in-gs-mode",
    "ip_r15_t_gs",
    al_list(
      al_list(int64_t{0}, "xfn_ip_rg"),
      al_list(int64_t{48}, r15_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_0")
    ),
    nullptr
  ));
  (void)(xa_acr_st_expect_cfg_err_mode(
    "inline-gs-tail-in-r15-mode",
    "ip_gs_t_r15",
    al_list(
      al_list(int64_t{0}, "xfn_ip_gr"),
      al_list(int64_t{48}, gs_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_0")
    ),
    true
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-missing-dec",
    "ip_no_dec",
    al_list(
      al_list(int64_t{0}, "xfn_ip_nd"),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-wrong-off",
    "ip_bad_off",
    al_list(
      al_list(int64_t{0}, "xfn_ip_bo"),
      al_list(int64_t{48}, bad_off_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-wrong-imm",
    "ip_bad_imm",
    al_list(
      al_list(int64_t{0}, "xfn_ip_bi"),
      al_list(int64_t{48}, bad_imm_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-wrong-cc",
    "ip_bad_cc",
    al_list(
      al_list(int64_t{0}, "xfn_ip_cc"),
      al_list(int64_t{48}, gs_b),
      al_list(int64_t{5}, "l", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-wrong-callee",
    "ip_bad_callee",
    al_list(
      al_list(int64_t{0}, "xfn_ip_cal"),
      al_list(int64_t{48}, gs_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_self"),
      al_list(int64_t{7}, ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-missing-resume-jmp",
    "ip_no_jmp",
    al_list(
      al_list(int64_t{0}, "xfn_ip_nj"),
      al_list(int64_t{48}, gs_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{21})
    )
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-wrong-resume-target",
    "ip_bad_res",
    al_list(
      al_list(int64_t{0}, "xfn_ip_br"),
      al_list(int64_t{48}, gs_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_other"),
      al_list(int64_t{0}, ".Lacr_other"),
      al_list(int64_t{21})
    )
  ));
  (void)(xa_acr_st_expect_cfg_err(
    "inline-dup-cold-lbl",
    "ip_dup_cold",
    al_list(
      al_list(int64_t{0}, "xfn_ip_dc"),
      al_list(int64_t{48}, gs_b),
      al_list(int64_t{5}, "le", ".Lacr_p_0"),
      al_list(int64_t{0}, ".Lacr_pr_0"),
      al_list(int64_t{7}, "xfn_other"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_0"),
      al_list(int64_t{0}, ".Lacr_p_0"),
      al_list(int64_t{21})
    )
  ));
  return xa_acr_st_expect_cfg_err(
    "inline-loop-bad-cc",
    "ip_loop_cc",
    al_list(
      al_list(int64_t{0}, "xfn_ip_lc"),
      al_list(int64_t{9}, "rt_acr_poll"),
      al_list(int64_t{0}, ".Lhdr"),
      al_list(int64_t{48}, gs_b),
      al_list(int64_t{5}, "l", ".Lacr_p_1"),
      al_list(int64_t{0}, ".Lacr_pr_1"),
      al_list(int64_t{12}, int64_t{7}, int64_t{8}),
      al_list(int64_t{5}, "ne", ".Lhdr"),
      al_list(int64_t{21}),
      al_list(int64_t{0}, ".Lacr_p_1"),
      al_list(int64_t{9}, "rt_acr_poll_slow"),
      al_list(int64_t{7}, ".Lacr_pr_1")
    )
  );
}

