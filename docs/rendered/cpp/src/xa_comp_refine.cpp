// [Alien pure view (cpp) | 246 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_ref_fv_add_head(auto h, auto bsym, auto sc, auto hs);
[[nodiscard]] AlVal xa_ref_fv_push_binder(auto e, auto sc, auto tn, auto rem);
[[nodiscard]] AlVal xa_ref_fv_push_lam_refs(auto e, auto nsc, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_fv_push_lam_ret(auto rawret, auto sc, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_fv_push_spec(auto texpr, auto sc, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_ctr_elems(auto u, auto tn);
[[nodiscard]] AlVal xa_ref_fv_push_leaves(auto ts, auto sc, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_rec_leaves(auto stk, auto acc);
[[nodiscard]] AlVal xa_ref_fv_push_bnd_specs(auto bs, auto sc, auto seq, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_fv_push_var_specs(auto vs, auto sc, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_fv_push_param_refs(auto ps, auto sc, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_fv_push_pat_code(auto pat, auto sc, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_fv_push_clauses(auto cls, auto sc, auto mode, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_recv_after_p(auto c0);
[[nodiscard]] AlVal xa_ref_clause_binds(auto pat, auto tn, auto sc);
[[nodiscard]] AlVal xa_ref_fv_pat_names(auto stk, auto tn, auto sc);
[[nodiscard]] AlVal xa_ref_pat_var_p(auto x, auto tn);
[[nodiscard]] AlVal xa_ref_put_vars(auto vs, auto acc);
[[nodiscard]] AlVal xa_ref_alias_parts_decl(auto ts, auto to, auto rtab, auto tn, auto acc, auto n);
[[nodiscard]] AlVal xa_ref_recal_tgt(auto rawt, auto ratab, auto tpset);
[[nodiscard]] AlVal xa_ref_ratab(auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_ctr_alias_part(auto rawt, auto to, auto rtab, auto tn, auto tpset);
[[nodiscard]] AlVal xa_ref_alias_parts(auto ts, auto to, auto rtab, auto tn, auto tpset, auto acc);
[[nodiscard]] AlVal xa_ref_hy_chk_ret(auto rawret, auto locals, auto rtab, auto tn, auto tpset, auto ctx);
[[nodiscard]] AlVal xa_ref_slot_specs(auto slots, auto idx, auto acc);
[[nodiscard]] AlVal xa_ref_hy_walk(auto stk, auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_hy_chk_node(auto x, auto hs, auto env, auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_tp_chk_node(auto x, auto hs, auto tps, auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_tp_ret_head(auto rawret, auto tn, auto tps);
[[nodiscard]] AlVal xa_ref_tp_chk_specs(auto ps, auto tps, auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_tp_chk_bnds(auto bs, auto tps, auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_tp_chk_type(auto texpr, auto tps, auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_tp_chk_leaves(auto ts, auto tps, auto rtab, auto tn);
[[nodiscard]] AlVal xa_ref_typed_bnd_p(auto b);
[[nodiscard]] AlVal xa_ref_typed_var_p(auto v);
[[nodiscard]] AlVal xa_ref_hy_chk_let_bnds(auto bs, auto hs, auto locals, auto rtab, auto tn, auto tps);
[[nodiscard]] AlVal xa_ref_hy_chk_seq_bnds(auto bs, auto locals, auto rtab, auto tn, auto tps);
[[nodiscard]] AlVal xa_ref_hy_chk_vars(auto vs, auto hs, auto locals, auto rtab, auto tn, auto tps);
[[nodiscard]] AlVal xa_ref_hy_chk_lam(auto x, auto locs, auto rtab, auto tn, auto tps);
[[nodiscard]] AlVal xa_ref_tp_names(auto ps, auto tps);
[[nodiscard]] AlVal xa_ref_hy_push(auto x, auto hs, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_decl(auto f, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_decls(auto ms, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_bnd_specs(auto bs, auto env, auto seq, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_var_specs(auto vs, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_lam(auto x, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_def(auto x, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_body(auto body, auto env, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_trait(auto ms, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_sig(auto m, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_ctrs(auto cs, auto env, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_ret(auto rawret, auto env, auto tn, auto lam, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_spec(auto texpr, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_recal_name(auto u, auto env, auto tn);
[[nodiscard]] AlVal xa_ref_ctral_name(auto u, auto env, auto tn);
[[nodiscard]] AlVal xa_ref_hy_push_recal(auto todo, auto seen, auto env, auto tn, auto stk, auto n);
[[nodiscard]] AlVal xa_ref_hy_push_leaves(auto ts, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_specs(auto ps, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_fields(auto fs, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_vars(auto vs, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_tail(auto k, auto x);
[[nodiscard]] AlVal xa_ref_hy_push_inits(auto bs, auto env, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_seq(auto bs, auto env, auto body, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_pat_code(auto pat, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_hy_push_cls(auto cls, auto env, auto tn, auto stk);
[[nodiscard]] AlVal xa_ref_unwrap_opt(auto rawt, auto depth);
[[nodiscard]] AlVal xa_ref_ret_pred_form_p(auto p0, auto tnames, auto tpset);
[[nodiscard]] AlVal xa_ref_rw_ret_spec(auto rawret, auto rtab, auto tnames, auto tpset, auto ctx);
[[nodiscard]] AlVal xa_ref_values_ret_p(auto rawret);
[[nodiscard]] AlVal xa_ref_struct_grouped_p(auto f, auto tnames, auto tpset);
[[nodiscard]] AlVal xa_ref_field_texpr_p(auto texpr, auto tnames, auto tpset);
[[nodiscard]] AlVal xa_ref_lam_form_p(auto x);
[[nodiscard]] AlVal xa_ref_lam_decls(auto ms, auto rtab, auto tnames, auto tps, auto acc);
[[nodiscard]] AlVal xa_ref_qq_eval(auto x, auto qd, auto vl, auto rtab, auto tnames, auto tps, auto kstk);
[[nodiscard]] AlVal xa_ref_lam_cont(auto val, auto rtab, auto tnames, auto kstk);
[[nodiscard]] AlVal xa_ref_def_head_p(auto hn);
[[nodiscard]] AlVal xa_ref_lam_strip_loop(auto ps, auto acc);
[[nodiscard]] AlVal xa_ref_def_refined_p(auto f);
[[nodiscard]] AlVal xa_ref_members_refined_p(auto ms);
[[nodiscard]] AlVal xa_ref_node_refined_p(auto x, auto hk);
[[nodiscard]] AlVal xa_ref_bnds_refined_p(auto bs);
[[nodiscard]] AlVal xa_ref_rec_alias_seed(auto forms, auto acc);
[[nodiscard]] AlVal xa_ref_rec_alias_fix(auto forms, auto set, auto n);
[[nodiscard]] AlVal xa_ref_rec_alias_step(auto forms, auto set, auto added);
[[nodiscard]] AlVal xa_ref_rec_cyc_walk(auto todo, auto start, auto seen, auto ratab, auto ctab, auto tnames, auto n);
[[nodiscard]] AlVal xa_ref_rec_chain_hit_p(auto nm, auto start, auto ratab, auto n);
[[nodiscard]] AlVal xa_ref_rec_self_hit(auto ts, auto rset, auto tn, auto tps);
[[nodiscard]] AlVal xa_ref_rw_members(auto f, auto rtab, auto tnames, auto ctps, auto acc);
[[nodiscard]] AlVal xa_ref_rw_trait(auto f, auto rtab, auto tnames, auto ctps);
[[nodiscard]] AlVal xa_ref_rw_trait_ms(auto ms, auto rtab, auto tnames, auto ctps, auto acc);
[[nodiscard]] AlVal xa_ref_rw_trait_def(auto f, auto rtab, auto tnames, auto ctps);
[[nodiscard]] AlVal xa_ref_rw_trait_sig(auto m, auto rtab, auto tnames, auto ctps);
[[nodiscard]] AlVal xa_ref_trait_params(auto ps, auto rtab, auto tnames, auto tpset, auto ctx, auto pacc, auto racc);
[[nodiscard]] AlVal xa_ref_trait_ret(auto rawret, auto rtab, auto tnames, auto tpset, auto ctx);
[[nodiscard]] AlVal xa_ref_refined_names_loop(auto forms, auto tnames, auto acc);
[[nodiscard]] AlVal xa_ref_lower_lvs(auto lvs, auto tnames, auto acc);
[[nodiscard]] AlVal xa_ref_lower_rec(auto typ, auto rtab, auto tnames, auto tps);
[[nodiscard]] AlVal xa_ref_lower_rec_core(auto typ, auto rtab, auto tnames, auto tps);
[[nodiscard]] AlVal xa_ref_lower_rec_list(auto xs, auto rtab, auto tnames, auto tps, auto acc);
[[nodiscard]] AlVal xa_ref_lower_rec_items(auto items, auto rtab, auto tnames, auto tps, auto acc);
[[nodiscard]] AlVal xa_ref_chk_exported_loop(auto names, auto rtab, auto pm);
[[nodiscard]] AlVal xa_ref_exported_err(auto nm, auto hit);
[[nodiscard]] AlVal xa_ref_chk_exported_recs(auto forms, auto rtab, auto tn, auto pm);
[[nodiscard]] AlVal xa_ref_ctr_alias_form_p(auto f, auto rtab);
[[nodiscard]] AlVal xa_ref_rec_reach(auto todo, auto seen, auto rtab, auto tn, auto tps, auto acc, auto n);
[[nodiscard]] AlVal xa_ref_priv_hit(auto stk, auto pm);
[[nodiscard]] AlVal xa_ref_desugar_if(auto forms, auto ifm);
[[nodiscard]] AlVal xa_ref_field_tail_ok_p(auto tl);
[[nodiscard]] AlVal xa_ref_lower_assert_cont(auto val, auto check_p, auto kstk);
[[nodiscard]] AlVal xa_ref_lower_check(auto node, auto check_p);

/// Lowercased print name of a symbol, the spelling every declaration table in the compiler is keyed by.
[[nodiscard]] AlVal xa_ref_low(auto x) {
  return al_string_downcase(al_str(x));
}

/// `xa-ref-low` for a candidate binder of any shape: a non-symbol can never match a declaration name.
[[nodiscard]] AlVal xa_ref_low2(auto x) {
  if (al_is_sym(x)) {
    return xa_ref_low(x);
  } else {
    return "";
  }
}

/// True when `s` starts with `pfx`, used for the generated `<struct>-with-<field>` updater exemption.
[[nodiscard]] AlVal xa_ref_prefix_p(auto s, auto pfx) {
  return ((al_len(s) >= al_len(pfx)) && al_string_eq_at(s, int64_t{0}, pfx));
}

/// True when `x` can bind a refinement predicate: a plain non-reserved symbol, never a keyword, number,
/// effect token, qualified name or list.
[[nodiscard]] AlVal xa_ref_binder_sym_p(auto x) {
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
                const auto s = xa_ref_low(x);
                return ((al_len(s) > int64_t{0}) &&
                  (!(al_equal(al_at_c<0>(s), int64_t{33}))) &&
                  (!(al_equal(s, "_"))) &&
                  (!(al_equal(s, "nil"))) &&
                  (al_string_find(s, "/", int64_t{0}) < int64_t{0}));
              }();
            }
          );
        }
      );
    }
  );
}

/// Binds a refinement predicate's binder to the value it constrains with a `let` instead of renaming the binder
/// inside the predicate. That is capture-avoiding in both directions: a binding inside the predicate that
/// shadows the binder keeps its own meaning, and a predicate that mentions the target name reads the target it
/// always meant, so no rename can turn a predicate into a tautology.
[[nodiscard]] AlVal xa_ref_bind_pred(auto pred, auto bsym, auto to) {
  if (al_is_null(pred)) {
    return nullptr;
  } else {
    return al_list(al_sym("let"), al_list(al_list(bsym, to)), pred);
  }
}

/// Conjoins an alias predicate with an inline one, dropping either side when it is absent.
[[nodiscard]] AlVal xa_ref_conj(auto a, auto b) {
  if (al_is_null(a)) {
    return b;
  } else if (al_is_null(b)) {
    return a;
  } else {
    return al_list(al_sym("and"), a, b);
  }
}

/// True when `hd` heads a type expression rather than a predicate call, so `(map k (vec k))` is never read as a
/// refinement of `map` and `(> p 0)` always is.
[[nodiscard]] AlVal xa_ref_type_head_p(auto hd, auto tnames) {
  return al_and(
    al_is_sym(hd),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = xa_ref_low(hd);
        return al_or(
          xa_builtin_type_name_p(s),
          [&]() -> AlVal {
            return al_or(
              xa_numeric_type_name_p(s),
              [&]() -> AlVal {
                return (!(al_is_null(xa_sb_has_p(s, tnames))));
              }
            );
          }
        );
      }();
    }
  );
}

/// True when every element of `ps` is a call-shaped predicate form, the locked refinement grammar for the
/// predicates of a refinement spec (several predicates mean their conjunction).
[[nodiscard]] AlVal xa_ref_preds_shape_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_asm_proper_list_p(al_head(ps))) &&
    al_is_sym(al_head(al_head(ps)))) {
    return xa_ref_preds_shape_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// Names a type head that takes type arguments or structure, so it can never be the base of a refinement spec;
/// `(map k (vec k))` and `(fn (a) bool)` stay type applications; Wave-T18 borrow heads (`&vec`, `&strbuf` ...) too.
[[nodiscard]] AlVal xa_ref_param_head_p(auto s) {
  return al_or(
    xa_bor_head_p(s),
    [&]() -> AlVal {
      return xa_str_in(
        s,
        "fn",
        "function",
        "values",
        "struct",
        "data",
        "type",
        "module",
        "import",
        "?",
        "tuple",
        "or",
        "opt",
        "map",
        "vec",
        "vector",
        "pvec",
        "list",
        "pair",
        "future",
        "pid",
        "t",
        "nil",
        "_",
        "any",
        "record",
        "!record"
      );
    }
  );
}

/// True when `hd` can be the base of a refinement spec: a symbol naming an atomic type, a 0-arity declared type
/// or another refinement alias, per the locked Wave-T12 refinement grammar (never a compound type expression).
[[nodiscard]] AlVal xa_ref_base_ok_p(auto hd, auto tnames) {
  return al_and(
    al_is_sym(hd),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(hd)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = xa_ref_low(hd);
            return al_and(
              (al_len(s) > int64_t{0}),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(al_at_c<0>(s), int64_t{33}))),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(xa_ref_param_head_p(s)),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto ar = xa_sb_get_val(s, tnames);
                          return (al_is_null(ar) || al_equal(ar, int64_t{0}));
                        }();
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

/// True when the base of a refinement spec provably takes no type arguments: an atomic builtin or numeric
/// type, or a type this unit declares with arity 0. Such a base can never head a type application, so a
/// binder that merely shares a declared type's name (`(type Port (i64 p ...))`, whose own folded name is the
/// binder, or a binder named after a sibling struct) is still a binder, not a type argument.
[[nodiscard]] AlVal xa_ref_base_atomic_p(auto hd, auto tnames) {
  return al_and(
    al_is_sym(hd),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = xa_ref_low(hd);
        return al_or(
          xa_builtin_type_name_p(s),
          [&]() -> AlVal {
            return al_or(
              xa_numeric_type_name_p(s),
              [&]() -> AlVal {
                return al_equal(xa_sb_get_val(s, tnames), int64_t{0});
              }
            );
          }
        );
      }();
    }
  );
}

/// Classifies a type expression: 2 for a well-formed refinement spec `(Base binder pred ...)`, 1 for an attempt
/// whose binder is unusable (rejected by the caller), 0 for a plain or parameterized type. A generic type parameter
/// of the scope (`tpset`) is no refinement base, exactly as in alien-eval: it names neither an atomic type nor an alias.
[[nodiscard]] AlVal xa_ref_spec_kind(auto texpr, auto tnames, auto tpset) {
  if (al_is_null(al_is_pair(texpr)) ||
    al_is_null(xa_asm_proper_list_p(texpr)) ||
    (xa_list_len(texpr) < int64_t{3})) {
    return int64_t{0};
  } else {
    const auto b = al_nth(int64_t{1}, texpr);
    const auto ps = al_tail(al_tail(texpr));
    const auto atomic = xa_ref_base_atomic_p(al_head(texpr), tnames);
    if (al_is_null(xa_ref_base_ok_p(al_head(texpr), tnames))) {
      return int64_t{0};
    } else if (!(al_is_null(xa_sb_has_p(xa_ref_low2(al_head(texpr)), tpset)))) {
      return int64_t{0};
    } else if (al_is_null(xa_ref_preds_shape_p(ps))) {
      return int64_t{0};
    } else if (!(al_is_null(xa_sb_has_p(xa_ref_low2(b), tpset)))) {
      return int64_t{0};
    } else if (al_is_null(atomic) && (!(al_is_null(xa_sb_has_p(xa_ref_low2(b), tnames))))) {
      return int64_t{0};
    } else if (al_is_null(atomic) && al_is_sym(b) && al_truthy(xa_ref_type_head_p(b, tnames))) {
      return int64_t{0};
    } else if (al_is_null(xa_ref_binder_sym_p(b))) {
      return int64_t{1};
    } else {
      return int64_t{2};
    }
  }
}

/// Rejects a refinement spec whose binder is not a plain variable symbol, keeping a malformed alias or field
/// from silently compiling as an unconstrained type.
[[nodiscard]] AlVal xa_ref_chk_spec(auto kind, auto texpr, auto ctx) {
  if (al_equal(kind, int64_t{1})) {
    throw std::runtime_error(al_str(al_cat("Type error: refinement binder must be a variable symbol in ", al_cat(ctx, al_cat(": ", al_format_sexp(texpr))))));
  } else {
    return true;
  }
}

/// Collects every declared struct, ADT and type-alias name of the unit with its arity, the vocabulary that keeps
/// a refinement spec apart from a parameterized type application.
[[nodiscard]] AlVal xa_ref_collect_tnames(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xa_str_in(xa_ref_low(al_head(f)), "type", "struct", "defstruct", "data"))) {
      const auto h = xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error");
      return xa_ref_collect_tnames(
        al_tail(forms),
        xa_avl_put(al_nth(int64_t{0}, h), al_nth(int64_t{1}, h), acc)
      );
    } else {
      return xa_ref_collect_tnames(al_tail(forms), acc);
    }
  }
}

/// Type parameters of a `(type (Name a) ...)` header as a lookup set, so a generic alias body never reads its own
/// parameter as a refinement binder.
[[nodiscard]] AlVal xa_ref_hdr_tpset(auto hdr) {
  return xa_str_list_to_avl(al_nth(int64_t{2}, xa_parse_type_hdr(hdr, "Type error")), nullptr);
}

/// Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
/// the check never turns a pathological but legal predicate into a compile error.
[[nodiscard]] AlVal xa_ref_fv_lim() {
  return int64_t{2048};
}

/// Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
/// their expression positions are scanned (a `case` key and a `match` pattern are data, never references).
[[nodiscard]] AlVal xa_ref_fv_binder_head_p(auto s) {
  return xa_str_in(
    s,
    "let",
    "let*",
    "lambda",
    "par-let",
    "bind",
    "mv-let",
    "if-some",
    "when-some",
    "if-match",
    "when-match",
    "case",
    "match",
    "recv-match",
    "cond"
  );
}

/// Heads whose sub-expression the free-variable scan skips: `quote` and a vector literal, whose data are not
/// expressions at all (a `quasiquote` template is data too, but its holes are code: `xa-ref-qq-code`). Every other form,
/// a binding form the scan does not model included, has all of its arguments scanned as expressions, so an unmodelled
/// binder fails closed as a free name instead of hiding a real free variable (a skipped `case` or `match` arm let
/// `(case p ((0) t) (t (= p y)))` read the use site's `y`).
[[nodiscard]] AlVal xa_ref_fv_opaque_head_p(auto s) {
  return xa_str_in(s, "quote", "__xa_vec_lit");
}

/// True for a well-formed `(quasiquote T)` form, the one shape the expander lowers as a template.
[[nodiscard]] AlVal xa_ref_qq_form_p(auto x) {
  return (al_is_pair(x) &&
    al_equal(xa_ref_low2(al_head(x)), "quasiquote") &&
    al_is_pair(al_tail(x)) &&
    al_is_null(al_tail(al_tail(x))));
}

/// True for a well-formed `,` or `,@` hole, `(unquote E)` or `(unquote-splicing E)`, of a quasiquote template.
[[nodiscard]] AlVal xa_ref_qq_hole_p(auto x) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        xa_str_in(xa_ref_low2(al_head(x)), "unquote", "unquote-splicing"),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(x)) && al_is_null(al_tail(al_tail(x))));
        }
      );
    }
  );
}

/// The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, found with the nesting depth the
/// expander tracks (`xa-chk-push-qq-unq-raw`), or nil for a malformed form. Every other part of `T` is data, never a
/// reference, a call or a `lambda`: scanning `` `(a b) `` as code read the literal `b` as a free variable.
[[nodiscard]] AlVal xa_ref_qq_code(auto x) {
  if (al_truthy(xa_ref_qq_form_p(x))) {
    return xa_chk_push_qq_unq_raw(al_list(al_cons(al_nth(int64_t{1}, x), int64_t{0})), nullptr);
  } else {
    return nullptr;
  }
}

/// Names that are values in their own right rather than references: `t`, `nil`, a keyword, an effect token.
[[nodiscard]] AlVal xa_ref_fv_literal_sym_p(auto x) {
  return al_or(
    al_is_null(x),
    [&]() -> AlVal {
      return al_or(
        al_eq(x, true),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = xa_ref_low(x);
            return (al_equal(s, "t") ||
              al_equal(s, "nil") ||
              al_equal(s, "_") ||
              ((al_len(s) > int64_t{0}) &&
                (al_equal(al_at_c<0>(s), int64_t{58}) || al_equal(al_at_c<0>(s), int64_t{33}))));
          }();
        }
      );
    }
  );
}

/// Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
[[nodiscard]] AlVal xa_ref_fv_bnd_name(auto b) {
  if (al_is_sym(b)) {
    return b;
  } else if (al_is_null(al_is_pair(b))) {
    return nullptr;
  } else if (al_is_sym(al_head(b))) {
    return al_head(b);
  } else if (al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))) {
    return al_head(al_head(b));
  } else {
    return nullptr;
  }
}

/// Adds every name a binding or parameter list introduces to the scope set.
[[nodiscard]] AlVal xa_ref_fv_add_names(auto bs, auto sc) {
  if (al_is_null(al_is_pair(bs))) {
    return sc;
  } else {
    const auto nm = xa_ref_fv_bnd_name(al_head(bs));
    return xa_ref_fv_add_names(
      al_tail(bs),
      al_if(al_is_sym(nm), [&]() { return xa_avl_put(xa_ref_low(nm), true, sc); }, [&]() { return sc; })
    );
  }
}

/// Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
[[nodiscard]] AlVal xa_ref_fv_push_inits(auto bs, auto sc, auto stk) {
  if (al_is_null(al_is_pair(bs))) {
    return stk;
  } else {
    const auto b = al_head(bs);
    return xa_ref_fv_push_inits(
      al_tail(bs),
      sc,
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), sc), stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names
/// earlier bindings introduce and no later one. Extending the scope with all of them upfront would let a
/// later binding back-shadow a free name in an earlier initializer, so `(let* ((a y) (y 1)) (= p a))` read
/// the use site's `y` while the scan called it bound.
[[nodiscard]] AlVal xa_ref_fv_push_inits_seq(auto bs, auto sc, auto stk) {
  if (al_is_null(al_is_pair(bs))) {
    return stk;
  } else {
    const auto b = al_head(bs);
    const auto nm = xa_ref_fv_bnd_name(b);
    const auto nstk = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), sc), stk); }, [&]() { return stk; });
    return xa_ref_fv_push_inits_seq(
      al_tail(bs),
      al_if(al_is_sym(nm), [&]() { return xa_avl_put(xa_ref_low(nm), true, sc); }, [&]() { return sc; }),
      nstk
    );
  }
}

/// Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
/// tokens are types rather than expressions.
[[nodiscard]] AlVal xa_ref_fv_lam_body(auto e) {
  const auto rest = al_tail(al_tail(e));
  if (al_is_pair(rest) && al_is_sym(al_head(rest)) && al_equal(xa_ref_low(al_head(rest)), "->")) {
    return al_tail(al_tail(rest));
  } else {
    return rest;
  }
}

/// Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
/// inside the predicate and a call head (a function name) may appear. A refined alias is expanded at every
/// use site, so a free name would silently capture whatever the use site happens to bind under that name
/// (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns
/// the set `hs` extended with every free call head; a nil `ctx` only collects heads and rejects nothing, and a `t`
/// `ctx` collects every free value name too (`xa-ref-free-refs`). `tn` is the unit's declared type names plus its
/// ADT variants under `__data_var:`.
[[nodiscard]] AlVal xa_ref_fv_scan(auto stk, auto bsym, auto ctx, auto hs, auto tn, auto n) {
  if (al_is_null(stk)) {
    return hs;
  } else if (n > xa_ref_fv_lim()) {
    return hs;
  } else {
    const auto it = al_head(stk);
    const auto e = al_head(it);
    const auto sc = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_truthy(xa_ref_fv_literal_sym_p(e))) {
      return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + int64_t{1}));
    } else if (al_is_sym(e) &&
      (al_is_null(ctx) ||
        al_equal(xa_ref_low(e), xa_ref_low(bsym)) ||
        (!(al_is_null(xa_sb_has_p(xa_ref_low(e), sc)))))) {
      return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + int64_t{1}));
    } else if (al_is_sym(e) && al_eq(ctx, true)) {
      return xa_ref_fv_scan(
        rem,
        bsym,
        ctx,
        xa_avl_put(xa_ref_low(e), true, hs),
        tn,
        (n + int64_t{1})
      );
    } else if (al_is_sym(e)) {
      throw std::runtime_error(al_str(al_cat("Type error: refinement predicate in ", al_cat(ctx, al_cat(" references free variable ", al_cat(al_str(e), al_cat("; only the binder ", al_cat(al_str(bsym), " and function names may appear"))))))));
    } else if (al_is_null(al_is_pair(e))) {
      return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + int64_t{1}));
    } else if (al_is_null(xa_asm_proper_list_p(e))) {
      return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + int64_t{1}));
    } else if (al_is_null(al_is_sym(al_head(e)))) {
      return xa_ref_fv_scan(xa_nt_gref_push_pol(e, sc, rem), bsym, ctx, hs, tn, (n + int64_t{1}));
    } else if (al_truthy(xa_ref_fv_opaque_head_p(xa_ref_low(al_head(e))))) {
      return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + int64_t{1}));
    } else if (al_equal(xa_ref_low(al_head(e)), "quasiquote")) {
      return xa_ref_fv_scan(
        xa_nt_gref_push_pol(xa_ref_qq_code(e), sc, rem),
        bsym,
        ctx,
        hs,
        tn,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_ref_fv_binder_head_p(xa_ref_low(al_head(e))))) {
      return xa_ref_fv_scan(
        xa_ref_fv_push_binder(e, sc, tn, rem),
        bsym,
        ctx,
        hs,
        tn,
        (n + int64_t{1})
      );
    } else {
      return xa_ref_fv_scan(
        xa_nt_gref_push_pol(al_tail(e), sc, rem),
        bsym,
        ctx,
        xa_ref_fv_add_head(al_head(e), bsym, sc, hs),
        tn,
        (n + int64_t{1})
      );
    }
  }
}

/// Records call head `h` in the head set unless it names the binder, a name bound inside the predicate or a core
/// special form, which no local binding can shadow (`(let ((or f)) (or a b))` still means the special form).
[[nodiscard]] AlVal xa_ref_fv_add_head(auto h, auto bsym, auto sc, auto hs) {
  const auto s = xa_ref_low(h);
  if (al_equal(s, xa_ref_low(bsym)) ||
    (!(al_is_null(xa_sb_has_p(s, sc)))) ||
    al_truthy(xa_chk_shape_special_p(s))) {
    return hs;
  } else {
    return xa_avl_put(s, true, hs);
  }
}

/// Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
/// inline refinement spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: the
/// lambda pass checks each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use
/// site's `y` (`xa-ref-fv-push-bnd-specs`).
[[nodiscard]] AlVal xa_ref_fv_push_binder(auto e, auto sc, auto tn, auto rem) {
  const auto hs = xa_ref_low(al_head(e));
  const auto bs = xa_nth_safe(int64_t{1}, e);
  const auto nsc = xa_ref_fv_add_names(bs, sc);
  if (al_equal(hs, "lambda")) {
    return xa_ref_fv_push_lam_refs(
      e,
      nsc,
      tn,
      xa_nt_gref_push_pol(xa_ref_fv_lam_body(e), nsc, rem)
    );
  } else if (al_equal(hs, "let") || al_equal(hs, "par-let")) {
    return xa_ref_fv_push_bnd_specs(
      bs,
      sc,
      nullptr,
      tn,
      xa_ref_fv_push_inits(bs, sc, xa_nt_gref_push_pol(al_tail(al_tail(e)), nsc, rem))
    );
  } else if (al_equal(hs, "let*")) {
    return xa_ref_fv_push_bnd_specs(
      bs,
      sc,
      true,
      tn,
      xa_ref_fv_push_inits_seq(bs, sc, xa_nt_gref_push_pol(al_tail(al_tail(e)), nsc, rem))
    );
  } else if (al_equal(hs, "if-some") || al_equal(hs, "when-some")) {
    const auto sbs = al_if((al_is_pair(bs) && al_is_sym(al_head(bs))), [&]() { return al_list(bs); }, [&]() { return bs; });
    const auto snsc = xa_ref_fv_add_names(sbs, sc);
    const auto rest = al_tail(al_tail(e));
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-some")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-some") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xa_ref_fv_push_bnd_specs(
      sbs,
      sc,
      true,
      tn,
      xa_ref_fv_push_inits_seq(
        sbs,
        sc,
        xa_nt_gref_push_pol(then_es, snsc, xa_nt_gref_push_pol(else_es, sc, rem))
      )
    );
  } else if (al_equal(hs, "if-match") || al_equal(hs, "when-match")) {
    const auto pat = xa_nth_safe(int64_t{1}, e);
    const auto scrut = xa_nth_safe(int64_t{2}, e);
    const auto rest = xa_ref_tail(int64_t{3}, e);
    const auto psc = xa_ref_clause_binds(pat, tn, sc);
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-match")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-match") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xa_ref_fv_push_pat_code(
      pat,
      sc,
      tn,
      al_cons(al_cons(scrut, sc), xa_nt_gref_push_pol(then_es, psc, xa_nt_gref_push_pol(else_es, sc, rem)))
    );
  } else if (al_equal(hs, "bind") || al_equal(hs, "mv-let")) {
    return xa_ref_fv_push_var_specs(
      bs,
      nsc,
      tn,
      al_cons(al_cons(xa_nth_safe(int64_t{2}, e), sc), xa_nt_gref_push_pol(al_tail(al_tail(al_tail(e))), nsc, rem))
    );
  } else if (al_equal(hs, "cond")) {
    return xa_ref_fv_push_clauses(al_tail(e), sc, int64_t{0}, tn, rem);
  } else if (al_equal(hs, "case")) {
    return al_cons(al_cons(bs, sc), xa_ref_fv_push_clauses(al_tail(al_tail(e)), sc, int64_t{1}, tn, rem));
  } else if (al_equal(hs, "recv-match")) {
    return xa_ref_fv_push_clauses(al_tail(e), sc, int64_t{2}, tn, rem);
  } else {
    return al_cons(al_cons(bs, sc), xa_ref_fv_push_clauses(al_tail(al_tail(e)), sc, int64_t{2}, tn, rem));
  }
}

/// Pushes the inline refinements of a `lambda` nested in an alias predicate: the `(x T pred)` slot of a parameter and
/// every predicate of an inline spec `(Base b pred ...)` on a parameter or on the `->` return, and the predicate of a
/// two-element `(Alias pred)` return (`xa-ref-fv-push-lam-ret`). The lambda pass lowers each into an always-on check run
/// inside the lambda, so each is scanned like its body, a spec binder in scope on top of the lambda's own parameters (a
/// free `y` in `(lambda ((a i64 (= a y))) ...)` read the use site's `y`).
[[nodiscard]] AlVal xa_ref_fv_push_lam_refs(auto e, auto nsc, auto tn, auto stk) {
  const auto sig = xa_split_defun_sig(al_tail(al_tail(e)));
  return xa_ref_fv_push_param_refs(
    xa_nth_safe(int64_t{1}, e),
    nsc,
    tn,
    al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return xa_ref_fv_push_lam_ret(al_nth(int64_t{1}, sig), nsc, tn, stk); }, [&]() { return stk; })
  );
}

/// Pushes the code of a nested `lambda`'s `->` return: the predicate of a two-element `(T pred)` return over a 0-arity
/// declared type or a compound type (a refined container or an inline spec), which the always-on return guard checks
/// with `result` bound (`xa-ref-lam-ret-pred`), under `sc` plus `result`, with the head's own spec; any other return goes
/// through `xa-ref-fv-push-spec`. Read only as a spec, `-> (Port (= result y))` inside a record alias's field spec left
/// `y` unscanned, so every `--check-contracts` tier read the caller's `y`.
[[nodiscard]] AlVal xa_ref_fv_push_lam_ret(auto rawret, auto sc, auto tn, auto stk) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_asm_proper_list_p(rawret)) &&
    al_equal(xa_list_len(rawret), int64_t{2}) &&
    (al_is_pair(al_head(rawret)) ||
      (al_is_sym(al_head(rawret)) &&
        (!al_is_null(al_head(rawret))) &&
        al_equal(xa_sb_get_val(xa_ref_low(al_head(rawret)), tn), int64_t{0}))) &&
    al_truthy(xa_ref_ret_pred_form_p(al_nth(int64_t{1}, rawret), tn, nullptr))) {
    return xa_ref_fv_push_spec(
      al_head(rawret),
      sc,
      tn,
      al_cons(al_cons(al_nth(int64_t{1}, rawret), xa_avl_put("result", true, sc)), stk)
    );
  } else {
    return xa_ref_fv_push_spec(rawret, sc, tn, stk);
  }
}

/// Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
/// desugaring reads it (`xa-ref-type-pred`), under the scope extended with its binder, and those of every field spec
/// of an inline record (`xa-ref-rec-leaves`) or element and key spec of a container (`xa-ref-ctr-elems`), which the
/// record or element check runs under the same scope; any other annotation pushes nothing. Stopping at `(? ...)` hid a
/// lambda parameter `(a (? (i64 q (= q y))))` from the scan, and stopping at a record hid
/// `(let (((r (record (:k (i64 q (= q y))))) p)) t)`.
[[nodiscard]] AlVal xa_ref_fv_push_spec(auto texpr, auto sc, auto tn, auto stk) {
  const auto u = al_head(xa_ref_unwrap_opt(texpr, int64_t{0}));
  if (al_equal(xa_ref_spec_kind(u, tn, nullptr), int64_t{2})) {
    return xa_nt_gref_push_pol(
      al_tail(al_tail(u)),
      xa_avl_put(xa_ref_low(al_nth(int64_t{1}, u)), true, sc),
      stk
    );
  } else if (al_truthy(xa_rec_type_p(u))) {
    return xa_ref_fv_push_leaves(xa_ref_rec_leaves(al_list(u), nullptr), sc, tn, stk);
  } else if (!(al_is_null(xa_ref_ctr_elems(u, tn)))) {
    return xa_ref_fv_push_leaves(xa_ref_ctr_elems(u, tn), sc, tn, stk);
  } else {
    return stk;
  }
}

/// The key and element types of a container annotation `xa-ref-ctr-parts` splits, a nil key type left out, or nil for
/// any other type: the types whose specs an element check runs.
[[nodiscard]] AlVal xa_ref_ctr_elems(auto u, auto tn) {
  const auto parts = xa_ref_ctr_parts(u, tn);
  if (al_is_null(parts)) {
    return nullptr;
  } else if (al_is_null(al_nth(int64_t{1}, parts))) {
    return al_list(al_nth(int64_t{2}, parts));
  } else {
    return al_list(al_nth(int64_t{1}, parts), al_nth(int64_t{2}, parts));
  }
}

/// `xa-ref-fv-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
[[nodiscard]] AlVal xa_ref_fv_push_leaves(auto ts, auto sc, auto tn, auto stk) {
  if (al_is_null(ts)) {
    return stk;
  } else {
    return xa_ref_fv_push_leaves(
      al_tail(ts),
      sc,
      tn,
      xa_ref_fv_push_spec(al_head(ts), sc, tn, stk)
    );
  }
}

/// Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
/// `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead. The record
/// desugaring checks each of them under the scope of the record's own check (`xa-rec-refine-fields`); an `&open` row
/// holds no type, and a record alias is named, not walked, as `xa-ref-alias-part` reads an alias name.
[[nodiscard]] AlVal xa_ref_rec_leaves(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(stk), int64_t{0}));
    if (al_truthy(xa_rec_type_p(u))) {
      return xa_ref_rec_leaves(xa_rec_ref_scan_items(al_tail(u), al_tail(stk)), acc);
    } else {
      return xa_ref_rec_leaves(al_tail(stk), al_cons(u, acc));
    }
  }
}

/// Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
/// `let*` (`seq` t) binding list under the scope its check sees (`xa-ref-rw-let-bnds`, `xa-ref-fold-letstar`): the outer
/// scope and the binder itself, plus every earlier binder of a `let*`.
[[nodiscard]] AlVal xa_ref_fv_push_bnd_specs(auto bs, auto sc, auto seq, auto tn, auto stk) {
  if (al_is_null(al_is_pair(bs))) {
    return stk;
  } else {
    const auto bsc = xa_ref_fv_add_names(al_list(al_head(bs)), sc);
    return xa_ref_fv_push_bnd_specs(
      al_tail(bs),
      al_if(al_truthy(seq), [&]() { return bsc; }, [&]() { return sc; }),
      seq,
      tn,
      al_if(al_truthy(xa_ref_typed_bnd_p(al_head(bs))), [&]() { return xa_ref_fv_push_spec(al_nth(int64_t{1}, al_head(al_head(bs))), bsc, tn, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
/// every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
[[nodiscard]] AlVal xa_ref_fv_push_var_specs(auto vs, auto sc, auto tn, auto stk) {
  if (al_is_null(al_is_pair(vs))) {
    return stk;
  } else if (al_truthy(xa_ref_typed_var_p(al_head(vs)))) {
    return xa_ref_fv_push_var_specs(
      al_tail(vs),
      sc,
      tn,
      xa_ref_fv_push_spec(al_nth(int64_t{1}, al_head(vs)), sc, tn, stk)
    );
  } else {
    return xa_ref_fv_push_var_specs(al_tail(vs), sc, tn, stk);
  }
}

/// Pushes the inline refinements of every `lambda` parameter: the third slot of `(x T pred)` and the predicates of an
/// inline spec in the type slot.
[[nodiscard]] AlVal xa_ref_fv_push_param_refs(auto ps, auto sc, auto tn, auto stk) {
  if (al_is_null(al_is_pair(ps))) {
    return stk;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    const auto p = al_head(ps);
    const auto s1 = xa_ref_fv_push_spec(al_nth(int64_t{1}, p), sc, tn, stk);
    return xa_ref_fv_push_param_refs(
      al_tail(ps),
      sc,
      tn,
      al_if(al_is_pair(al_tail(al_tail(p))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, p), sc), s1); }, [&]() { return s1; })
    );
  } else {
    return xa_ref_fv_push_param_refs(al_tail(ps), sc, tn, stk);
  }
}

/// Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer scope `sc`.
[[nodiscard]] AlVal xa_ref_fv_push_pat_slots(auto slots, auto sc, auto tn, auto stk) {
  if (al_is_null(slots)) {
    return stk;
  } else {
    const auto s = al_head(slots);
    return xa_ref_fv_push_pat_slots(
      al_tail(slots),
      sc,
      tn,
      [&]() -> AlVal {
        if (al_equal(al_head(s), "D")) {
          return al_cons(al_cons(al_nth(int64_t{1}, s), sc), stk);
        } else if (al_equal(al_head(s), "T")) {
          return xa_ref_fv_push_spec(al_nth(int64_t{1}, s), sc, tn, stk);
        } else {
          return stk;
        }
      }()
    );
  }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` under outer scope `sc`.
[[nodiscard]] AlVal xa_ref_fv_push_pat_code(auto pat, auto sc, auto tn, auto stk) {
  if (al_is_null(xa_mpat_pslots_p(pat))) {
    return stk;
  } else {
    return xa_ref_fv_push_pat_slots(xa_mpat_pslots(pat), sc, tn, stk);
  }
}

/// Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping
/// `&open`, keyword keys, `:opt` markers, and default expressions.
[[nodiscard]] AlVal xa_ref_fv_push_rec_items(auto its, auto stk) {
  if (al_is_null(al_is_pair(its))) {
    return stk;
  } else {
    const auto it = al_head(its);
    if (al_is_null(al_is_pair(it)) || al_is_null(xa_asm_proper_list_p(it))) {
      return xa_ref_fv_push_rec_items(al_tail(its), stk);
    } else {
      const auto n = xa_list_len(it);
      if (al_equal(n, int64_t{1}) && al_truthy(xa_rec_kw_name(al_head(it)))) {
        const auto kw = xa_rec_kw_name(al_head(it));
        return xa_ref_fv_push_rec_items(
          al_tail(its),
          al_cons(al_sym(al_sub(kw, int64_t{1}, al_len(kw))), stk)
        );
      } else if (al_equal(n, int64_t{2})) {
        return xa_ref_fv_push_rec_items(al_tail(its), al_cons(al_nth(int64_t{1}, it), stk));
      } else if (al_equal(n, int64_t{3}) || al_equal(n, int64_t{4})) {
        return xa_ref_fv_push_rec_items(al_tail(its), al_cons(al_nth(int64_t{2}, it), stk));
      } else {
        return xa_ref_fv_push_rec_items(al_tail(its), stk);
      }
    }
  }
}

/// Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
/// `match` / `recv-match` (2: pattern default/spec code under `sc`, plus guard and body under the scope extended with
/// the variables the clause pattern binds; an `(:after ms)` clause binds nothing) clauses.
[[nodiscard]] AlVal xa_ref_fv_push_clauses(auto cls, auto sc, auto mode, auto tn, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else if (al_is_null(al_is_pair(al_head(cls)))) {
    return xa_ref_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      tn,
      al_cons(al_cons(al_head(cls), sc), stk)
    );
  } else if (al_equal(mode, int64_t{0})) {
    return xa_ref_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      tn,
      xa_nt_gref_push_pol(
        al_if(al_truthy(xa_case_is_def_head_p(al_head(al_head(cls)))), [&]() { return al_tail(al_head(cls)); }, [&]() { return al_head(cls); }),
        sc,
        stk
      )
    );
  } else if (al_equal(mode, int64_t{1})) {
    return xa_ref_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      tn,
      xa_nt_gref_push_pol(al_tail(al_head(cls)), sc, stk)
    );
  } else if (al_truthy(xa_ref_recv_after_p(al_head(al_head(cls))))) {
    return xa_ref_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      tn,
      xa_nt_gref_push_pol(
        al_tail(al_head(al_head(cls))),
        sc,
        xa_nt_gref_push_pol(al_tail(al_head(cls)), sc, stk)
      )
    );
  } else {
    return xa_ref_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      tn,
      xa_ref_fv_push_pat_code(
        al_head(al_head(cls)),
        sc,
        tn,
        xa_nt_gref_push_pol(
          al_tail(al_head(cls)),
          xa_ref_clause_binds(al_head(al_head(cls)), tn, sc),
          stk
        )
      )
    );
  }
}

/// True for the `(:after ms)` head of a `recv-match` timeout clause, which matches no message and binds nothing.
[[nodiscard]] AlVal xa_ref_recv_after_p(auto c0) {
  return (al_is_pair(c0) && al_is_sym(al_head(c0)) && al_equal(xa_ref_low2(al_head(c0)), ":after"));
}

/// Scope a `match` / `recv-match` clause guard and body see: `sc` plus the variables the clause pattern binds, and
/// nothing more for the bare catch-all `else` (`xa-mac-norm-top-else`).
[[nodiscard]] AlVal xa_ref_clause_binds(auto pat, auto tn, auto sc) {
  if (al_is_sym(pat) && al_equal(xa_ref_low2(pat), "else")) {
    return sc;
  } else {
    return xa_ref_fv_pat_names(al_list(pat), tn, sc);
  }
}

/// Adds the variables a `match` pattern binds to the scope set, modelling `xa-mac-pat-flat-vars-loop`: a quoted or
/// vector-literal datum binds nothing, `record` binds only its field sub-patterns and puns (never keys or defaults),
/// `(: pat T)` binds only `pat` (never `T`), other list patterns bind in their arguments, and a bare symbol binds
/// unless it is `_`, `t`, `nil`, a keyword, a qualified name or an ADT variant.
[[nodiscard]] AlVal xa_ref_fv_pat_names(auto stk, auto tn, auto sc) {
  if (al_is_null(stk)) {
    return sc;
  } else if (al_is_pair(al_head(stk))) {
    const auto p = al_head(stk);
    const auto hn = al_if(al_is_sym(al_head(p)), [&]() { return xa_ref_low(al_head(p)); }, [&]() { return ""; });
    if (al_equal(hn, "") || al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
      return xa_ref_fv_pat_names(al_tail(stk), tn, sc);
    } else if (al_equal(hn, "record")) {
      return xa_ref_fv_pat_names(xa_ref_fv_push_rec_items(al_tail(p), al_tail(stk)), tn, sc);
    } else if (al_equal(hn, ":") &&
      al_truthy(xa_asm_proper_list_p(p)) &&
      al_equal(xa_list_len(p), int64_t{3})) {
      return xa_ref_fv_pat_names(al_cons(al_nth(int64_t{1}, p), al_tail(stk)), tn, sc);
    } else {
      return xa_ref_fv_pat_names(xa_tgx_push_elems(al_tail(p), al_tail(stk)), tn, sc);
    }
  } else if (al_truthy(xa_ref_pat_var_p(al_head(stk), tn))) {
    return xa_ref_fv_pat_names(al_tail(stk), tn, xa_avl_put(xa_ref_low(al_head(stk)), true, sc));
  } else {
    return xa_ref_fv_pat_names(al_tail(stk), tn, sc);
  }
}

/// True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, not a keyword, no qualified constructor
/// name, and no variant of the unit's `data` declarations (`tn` carries those under `__data_var:`, as the macro table does).
[[nodiscard]] AlVal xa_ref_pat_var_p(auto x, auto tn) {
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
                const auto s = xa_ref_low(x);
                return ((!(al_truthy(xa_str_in(s, "_", "t", "nil")))) &&
                  ((al_len(s) == int64_t{0}) || (!(al_equal(al_at_c<0>(s), int64_t{58})))) &&
                  (al_string_find(s, "/", int64_t{0}) < int64_t{0}) &&
                  al_is_null(xa_sb_has_p(al_cat("__data_var:", s), tn)));
              }();
            }
          );
        }
      );
    }
  );
}

/// Runs the free-variable check over every predicate of one refined alias.
[[nodiscard]] AlVal xa_ref_fv_chk_preds(auto ps, auto bsym, auto ctx, auto tn) {
  if (al_is_null(al_is_pair(ps))) {
    return true;
  } else {
    [[maybe_unused]] const auto _r = xa_ref_fv_scan(
      al_list(al_cons(al_head(ps), nullptr)),
      bsym,
      ctx,
      nullptr,
      tn,
      int64_t{0}
    );
    return xa_ref_fv_chk_preds(al_tail(ps), bsym, ctx, tn);
  }
}

/// Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
/// (`xa-ref-rec-leaves`), each spec's predicates against its own binder, under the alias's type parameters `tps`.
[[nodiscard]] AlVal xa_ref_fv_chk_rec(auto ts, auto ctx, auto tn, auto tps) {
  if (al_is_null(ts)) {
    return true;
  } else if (al_equal(xa_ref_spec_kind(al_head(ts), tn, tps), int64_t{2})) {
    [[maybe_unused]] const auto _r = xa_ref_fv_chk_preds(
      al_tail(al_tail(al_head(ts))),
      al_nth(int64_t{1}, al_head(ts)),
      ctx,
      tn
    );
    return xa_ref_fv_chk_rec(al_tail(ts), ctx, tn, tps);
  } else {
    return xa_ref_fv_chk_rec(al_tail(ts), ctx, tn, tps);
  }
}

/// Adds the name of every ADT variant the unit's `data` declarations introduce under `__data_var:<name>`, the key
/// the macro table uses, so the free-variable scan tells a nullary constructor pattern from a pattern variable.
[[nodiscard]] AlVal xa_ref_collect_vars(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xa_ref_collect_vars(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          al_equal(xa_ref_low2(al_head(f)), "data") &&
          al_is_pair(al_tail(f))) {
          return xa_ref_put_vars(al_tail(al_tail(f)), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
[[nodiscard]] AlVal xa_ref_put_vars(auto vs, auto acc) {
  if (al_is_null(al_is_pair(vs))) {
    return acc;
  } else if (al_is_sym(al_head(vs)) && (!al_is_null(al_head(vs)))) {
    return xa_ref_put_vars(
      al_tail(vs),
      xa_avl_put(al_cat("__data_var:", xa_ref_low(al_head(vs))), true, acc)
    );
  } else if (al_is_pair(al_head(vs)) &&
    al_is_sym(al_head(al_head(vs))) &&
    (!al_is_null(al_head(al_head(vs))))) {
    return xa_ref_put_vars(
      al_tail(vs),
      xa_avl_put(al_cat("__data_var:", xa_ref_low(al_head(al_head(vs)))), true, acc)
    );
  } else {
    return xa_ref_put_vars(al_tail(vs), acc);
  }
}

/// Collects the unit's refined `(type Name (Base b pred ...))` aliases into `(table plain-table order)`:
/// each refined alias records `(binder preds base)` and each plain `(type A B)` records its target, so a plain
/// alias of a refined one inherits the refinement. A generic `(type (W a) ...)` alias is left out: its applications
/// `(W i64)` never carry a refinement (alien-eval agrees), and its own target `(type (W E) E)` names its parameter,
/// so recording it read `-> (W i64)` as a two-element `(Alias pred)` return and `(W E)` as the alias `E`. A record
/// alias `(type E (record ...))`, generic or not, is expanded at every use site too, so its field specs take the same
/// free-variable check (`xa-ref-fv-chk-rec`): `(:k (i64 q (= q y)))` read the caller's `y`.
[[nodiscard]] AlVal xa_ref_collect_refs(auto forms, auto tnames, auto tab, auto plains, auto order) {
  if (al_is_null(forms)) {
    return al_list(tab, plains, al_reverse(order));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(xa_ref_low(al_head(f)), "type") &&
      al_truthy(xa_asm_proper_list_p(f)) &&
      al_equal(xa_list_len(f), int64_t{3})) {
      const auto hdr = al_nth(int64_t{1}, f);
      const auto nm = al_nth(int64_t{0}, xa_parse_type_hdr(hdr, "Type error"));
      const auto tgt = al_nth(int64_t{2}, f);
      const auto tps = xa_ref_hdr_tpset(hdr);
      const auto kind = xa_ref_spec_kind(tgt, tnames, tps);
      [[maybe_unused]] const auto _chk = xa_ref_chk_spec(kind, tgt, al_cat("type ", nm));
      [[maybe_unused]] const auto _rfv = al_or(
        al_is_null(xa_rec_type_p(tgt)),
        [&]() -> AlVal {
          return xa_ref_fv_chk_rec(
            xa_ref_rec_leaves(al_list(tgt), nullptr),
            al_cat("type ", nm),
            tnames,
            tps
          );
        }
      );
      if (!al_is_null(tps)) {
        return xa_ref_collect_refs(al_tail(forms), tnames, tab, plains, order);
      } else if (al_equal(kind, int64_t{2})) {
        if (!(al_is_null(xa_sb_has_p(nm, tab)))) {
          throw std::runtime_error(al_str(al_cat("Type error: duplicate type alias ", nm)));
        } else {
          [[maybe_unused]] const auto _fv = xa_ref_fv_chk_preds(
            al_tail(al_tail(tgt)),
            al_nth(int64_t{1}, tgt),
            al_cat("type ", nm),
            tnames
          );
          return xa_ref_collect_refs(
            al_tail(forms),
            tnames,
            xa_avl_put(
              nm,
              al_list(al_nth(int64_t{1}, tgt), al_tail(al_tail(tgt)), al_head(tgt)),
              tab
            ),
            plains,
            al_cons(nm, order)
          );
        }
      } else if (al_is_sym(tgt) && (!al_is_null(tgt))) {
        return xa_ref_collect_refs(
          al_tail(forms),
          tnames,
          tab,
          xa_avl_put(nm, tgt, plains),
          al_cons(nm, order)
        );
      } else {
        return xa_ref_collect_refs(al_tail(forms), tnames, tab, plains, order);
      }
    } else {
      return xa_ref_collect_refs(al_tail(forms), tnames, tab, plains, order);
    }
  }
}

/// Walks an alias chain from `nm`, collecting each level as `(binder . predicates)` from the innermost base
/// outward; a plain alias is followed through, a chain ending at a foreign refined alias (the `" ?foreign"` table of
/// `tab`) takes its serialized levels first, and a repeated name is a cycle and fails closed.
[[nodiscard]] AlVal xa_ref_chain_loop(auto nm, auto tab, auto plains, auto seen, auto acc) {
  if (!(al_is_null(xa_sb_has_p(nm, seen)))) {
    throw std::runtime_error(al_str(al_cat("Type error: cyclic refined type alias ", nm)));
  } else {
    const auto ent = xa_sb_get_val(nm, tab);
    const auto pl = xa_sb_get_val(nm, plains);
    if (!al_is_null(ent)) {
      return xa_ref_chain_loop(
        xa_ref_low(al_nth(int64_t{2}, ent)),
        tab,
        plains,
        xa_avl_put(nm, true, seen),
        al_cons(al_cons(al_nth(int64_t{0}, ent), al_nth(int64_t{1}, ent)), acc)
      );
    } else if (!al_is_null(pl)) {
      return xa_ref_chain_loop(xa_ref_low(pl), tab, plains, xa_avl_put(nm, true, seen), acc);
    } else {
      return xa_append_fast(xa_sb_get_val(nm, xa_sb_get_val(" ?foreign", tab)), acc);
    }
  }
}

/// Resolves one alias to its base-first list of `(binder . predicates)` levels, so a chained alias such as
/// `(type PrivPort (Port p (<= p 1023)))` carries `Port`'s range ahead of its own bound.
[[nodiscard]] AlVal xa_ref_resolve_one(auto nm, auto tab, auto plains) {
  return xa_ref_chain_loop(nm, tab, plains, nullptr, nullptr);
}

/// Builds the resolved refinement table keyed by alias name; a plain alias of a refined one resolves to the
/// same levels, so `(type MyPort Port)` keeps `Port`'s predicate.
[[nodiscard]] AlVal xa_ref_resolve_all(auto names, auto tab, auto plains, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_ref_resolve_all(
      al_tail(names),
      tab,
      plains,
      xa_avl_put(al_head(names), xa_ref_resolve_one(al_head(names), tab, plains), acc)
    );
  }
}

/// Conjoins the predicates of one chain level under a `let` binding its own binder to `to`.
[[nodiscard]] AlVal xa_ref_level_pred(auto lv, auto to) {
  return xa_ref_bind_pred(xa_vecn_conj_list(al_tail(lv)), al_head(lv), to);
}

/// Folds every chain level of a resolved alias into one predicate over `to`.
[[nodiscard]] AlVal xa_ref_levels_pred(auto lvs, auto to, auto acc) {
  if (al_is_null(lvs)) {
    return acc;
  } else {
    return xa_ref_levels_pred(
      al_tail(lvs),
      to,
      xa_ref_conj(acc, xa_ref_level_pred(al_head(lvs), to))
    );
  }
}

/// Predicate of refined alias `nm` over the value `to`, or nil when `nm` carries no refinement.
[[nodiscard]] AlVal xa_ref_alias_pred(auto nm, auto to, auto rtab) {
  const auto lvs = xa_sb_get_val(nm, rtab);
  if (al_is_null(lvs)) {
    return nullptr;
  } else {
    return xa_ref_levels_pred(lvs, to, nullptr);
  }
}

/// `xa-ref-alias-pred` for a type name read where the generic type parameters `tpset` are in scope: a parameter that
/// shares a refined alias's spelling (`(def (id E) ((x E)) -> E x)` beside `(type E (i64 p (even-p p)))`) names the
/// parameter, never the alias, so it contributes no predicate.
[[nodiscard]] AlVal xa_ref_alias_pred_tp(auto nm, auto to, auto rtab, auto tpset) {
  if (!(al_is_null(xa_sb_has_p(nm, tpset)))) {
    return nullptr;
  } else {
    return xa_ref_alias_pred(nm, to, rtab);
  }
}

/// Free call heads of an expanded predicate: the function names its calls reach from the declaration site.
[[nodiscard]] AlVal xa_ref_hy_heads(auto pred, auto tn) {
  return xa_ref_fv_scan(
    al_list(al_cons(pred, nullptr)),
    nullptr,
    nullptr,
    nullptr,
    tn,
    int64_t{0}
  );
}

/// Free names of an expression: every function it calls and every value name it reads without binding it itself, a
/// function passed by value (`(funcall even-p y)`, `(apply1 even-p y)`) included. A binding at the site the expression
/// runs in captures any of them, not only a call head.
[[nodiscard]] AlVal xa_ref_free_refs(auto e, auto tn) {
  return xa_ref_fv_scan(al_list(al_cons(e, nullptr)), nullptr, true, nullptr, tn, int64_t{0});
}

/// Alias-contributed predicate of a binder or return type over `to`: exactly the part `xa-ref-type-pred`,
/// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` expand from a refined alias declared elsewhere, namely a refined alias
/// name, the refined alias base of an inline spec, the inner type of a nullable `(? T)`, that of every field type of an
/// inline record (`xa-ref-alias-parts`), that of every element and key type of a container annotation, every element
/// check of a container alias (`xa-ref-ctr-alias-part`), or (`ret`) the type heading a two-element `(T pred)` return
/// with a predicate-shaped `pred` (`xa-ref-ret-pred-form-p`). A type parameter of `tpset` and any other compound type
/// expand nothing; an inline predicate is written at its own use site and may mean that site's locals on purpose.
/// Skipping records let `(r (record (:port Even)))` beside a parameter `even-p` waive `Even` on an odd port, and skipping
/// containers let `(v (vec Even))` waive it on every element.
[[nodiscard]] AlVal xa_ref_alias_part(auto rawt, auto to, auto rtab, auto tn, auto tpset, auto ret) {
  const auto uw = xa_ref_unwrap_opt(rawt, int64_t{0});
  const auto rt = xa_ref_recal_tgt(rawt, xa_ref_ratab(rtab, tn), tpset);
  if (al_tail(uw) > int64_t{0}) {
    return xa_ref_alias_part(al_head(uw), to, rtab, tn, tpset, nullptr);
  } else if ((!al_is_null(rt)) && al_is_null(xa_rec_type_p(rawt))) {
    return xa_ref_alias_parts_decl(
      xa_ref_rec_leaves(al_list(rt), nullptr),
      to,
      rtab,
      tn,
      nullptr,
      int64_t{0}
    );
  } else if (al_is_sym(rawt) && (!al_is_null(rawt))) {
    return al_or(
      xa_ref_alias_pred_tp(xa_ref_low(rawt), to, rtab, tpset),
      [&]() -> AlVal {
        return xa_ref_ctr_alias_part(rawt, to, rtab, tn, tpset);
      }
    );
  } else if (al_is_null(al_is_pair(rawt))) {
    return nullptr;
  } else if (al_truthy(xa_rec_type_p(rawt))) {
    return xa_ref_alias_parts(
      xa_ref_rec_leaves(al_list(rawt), nullptr),
      to,
      rtab,
      tn,
      tpset,
      nullptr
    );
  } else if (!(al_is_null(xa_ref_ctr_elems(rawt, tn)))) {
    return xa_ref_alias_parts(
      xa_ref_ctr_elems(rawt, tn),
      xa_ref_el_var(),
      rtab,
      tn,
      tpset,
      nullptr
    );
  } else if (al_is_sym(al_head(rawt)) &&
    (!al_is_null(al_head(rawt))) &&
    al_equal(xa_ref_spec_kind(rawt, tn, tpset), int64_t{2})) {
    return xa_ref_alias_pred_tp(xa_ref_low(al_head(rawt)), to, rtab, tpset);
  } else if (al_truthy(ret) &&
    al_truthy(xa_asm_proper_list_p(rawt)) &&
    al_equal(xa_list_len(rawt), int64_t{2}) &&
    al_truthy(xa_ref_ret_pred_form_p(al_nth(int64_t{1}, rawt), tn, tpset))) {
    return xa_ref_alias_part(al_head(rawt), to, rtab, tn, tpset, nullptr);
  } else {
    return nullptr;
  }
}

/// Alias-contributed predicates of a record alias's field types, read in its declaration's scope: an inline spec the
/// declaration wrote contributes its own predicates too (the alias's use site did not write them), through nested
/// records and container key and element types (bounded worklist).
[[nodiscard]] AlVal xa_ref_alias_parts_decl(auto ts, auto to, auto rtab, auto tn, auto acc, auto n) {
  if (al_is_null(ts) || (n > int64_t{512})) {
    return acc;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(ts), int64_t{0}));
    const auto els = al_if(al_is_pair(u), [&]() { return xa_ref_ctr_elems(u, tn); }, [&]() { return nullptr; });
    if (!al_is_null(els)) {
      return xa_ref_alias_parts_decl(
        xa_append_fast(els, al_tail(ts)),
        to,
        rtab,
        tn,
        acc,
        (n + int64_t{1})
      );
    } else if (al_truthy(xa_rec_type_p(u))) {
      return xa_ref_alias_parts_decl(
        xa_append_fast(xa_ref_rec_leaves(al_list(u), nullptr), al_tail(ts)),
        to,
        rtab,
        tn,
        acc,
        (n + int64_t{1})
      );
    } else {
      const auto own = al_if(al_equal(xa_ref_spec_kind(u, tn, nullptr), int64_t{2}), [&]() { return al_cons(al_sym("and"), al_tail(al_tail(u))); }, [&]() { return nullptr; });
      return xa_ref_alias_parts_decl(
        al_tail(ts),
        to,
        rtab,
        tn,
        xa_ref_conj(xa_ref_conj(acc, own), xa_ref_alias_part(u, to, rtab, tn, nullptr, nullptr)),
        (n + int64_t{1})
      );
    }
  }
}

/// Record a record alias `rawt` (plain `Cfg` or applied `(Cfg i64)`) names in `ratab` (`xa-rec-refine-target`), or nil
/// when its head is a generic type parameter of `tpset`, which shadows an alias of the same spelling.
[[nodiscard]] AlVal xa_ref_recal_tgt(auto rawt, auto ratab, auto tpset) {
  const auto h = [&]() -> AlVal {
    if (al_is_sym(rawt) && (!al_is_null(rawt))) {
      return rawt;
    } else if (al_is_pair(rawt) &&
      al_is_sym(al_head(rawt)) &&
      (!al_is_null(al_head(rawt))) &&
      al_is_null(xa_rec_type_p(rawt))) {
      return al_head(rawt);
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(h)) && (!(al_is_null(xa_sb_has_p(xa_ref_low(h), tpset))))) {
    return nullptr;
  } else {
    return xa_rec_refine_target(rawt, ratab);
  }
}

/// The record alias table the desugaring passes along in the refined-alias table or the type-name set.
[[nodiscard]] AlVal xa_ref_ratab(auto rtab, auto tn) {
  const auto a = xa_sb_get_val(" ?recalias", rtab);
  if (al_is_null(a)) {
    return xa_sb_get_val(" ?recalias", tn);
  } else {
    return a;
  }
}

/// Alias-contributed predicate of a container alias name, every element and key check of its declared target, inline
/// element specs included: the declaration is expanded at the use site (`xa-ref-ctr-alias-pred`). nil for a type
/// parameter of `tpset` or any other name.
[[nodiscard]] AlVal xa_ref_ctr_alias_part(auto rawt, auto to, auto rtab, auto tn, auto tpset) {
  if (!(al_is_null(xa_sb_has_p(xa_ref_low(rawt), tpset)))) {
    return nullptr;
  } else {
    return al_tail(xa_ref_ctr_alias_pred(rawt, to, rtab, tn, tpset, al_cat("type ", xa_ref_low(rawt))));
  }
}

/// Conjoined `xa-ref-alias-part` of the field types of an inline record (`xa-ref-rec-leaves`) or of a container's key and
/// element types (a nil key type contributes nothing).
[[nodiscard]] AlVal xa_ref_alias_parts(auto ts, auto to, auto rtab, auto tn, auto tpset, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_ref_alias_parts(
      al_tail(ts),
      to,
      rtab,
      tn,
      tpset,
      xa_ref_conj(acc, xa_ref_alias_part(al_head(ts), to, rtab, tn, tpset, nullptr))
    );
  }
}

/// Rejects an expansion site where a local binding shares the name of a function the alias predicate calls: the
/// synthesized contract or always-on `lambda` guard would call that local instead (a `len` parameter or enclosing
/// `let` turned `(> (len s) 0)` into a call of an integer, and a local `even-p` lambda waived the check outright).
[[nodiscard]] AlVal xa_ref_hy_chk(auto pred, auto locals, auto ctx, auto tn) {
  if (al_is_null(pred) || al_is_null(locals)) {
    return true;
  } else {
    const auto hit = xa_vecn_roles_clash(
      xa_avl_keys_stk(al_list(xa_ref_hy_heads(pred, tn)), nullptr),
      locals
    );
    if (al_is_null(hit)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: refinement predicate expanded in ", al_cat(ctx, al_cat(" calls ", al_cat(hit, ", which a local binding of the same name shadows there; rename that local"))))));
    }
  }
}

/// Hygiene of every refined-alias binder of a parameter or field list against the local set.
[[nodiscard]] AlVal xa_ref_hy_chk_binders(auto ps, auto locals, auto rtab, auto tn, auto tpset, auto ctx) {
  if (al_is_null(al_is_pair(ps))) {
    return true;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps))))) {
    return al_and(
      xa_ref_hy_chk(
        xa_ref_alias_part(
          al_nth(int64_t{1}, al_head(ps)),
          al_head(al_head(ps)),
          rtab,
          tn,
          tpset,
          nullptr
        ),
        locals,
        ctx,
        tn
      ),
      [&]() -> AlVal {
        return xa_ref_hy_chk_binders(al_tail(ps), locals, rtab, tn, tpset, ctx);
      }
    );
  } else {
    return xa_ref_hy_chk_binders(al_tail(ps), locals, rtab, tn, tpset, ctx);
  }
}

/// Hygiene of a definition's refinements: parameter predicates against the parameter names its synthesized
/// `requires` sees, the return predicate against those plus `result`, which its `ensures` binds (a helper named
/// `result` was captured by the return value, waiving the check or trapping "Not callable" on valid data).
[[nodiscard]] AlVal xa_ref_hy_chk_def(auto ps, auto sig, auto rtab, auto tn, auto tpset, auto ctx) {
  const auto locals = xa_ref_fv_add_names(ps, nullptr);
  return al_and(
    xa_ref_hy_chk_binders(ps, locals, rtab, tn, tpset, ctx),
    [&]() -> AlVal {
      return al_or(
        al_is_null(al_nth(int64_t{0}, sig)),
        [&]() -> AlVal {
          return xa_ref_hy_chk_ret(
            al_nth(int64_t{1}, sig),
            xa_avl_put("result", true, locals),
            rtab,
            tn,
            tpset,
            ctx
          );
        }
      );
    }
  );
}

/// Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
/// multi-value `(values T0 T1 ...)` return (`xa-ref-rw-values-slots` checks slot `k` over `result` / `__xa_cr<k>`).
[[nodiscard]] AlVal xa_ref_hy_chk_ret(auto rawret, auto locals, auto rtab, auto tn, auto tpset, auto ctx) {
  if (al_truthy(xa_ref_values_ret_p(rawret))) {
    return xa_ref_hy_chk_binders(
      xa_ref_slot_specs(al_tail(rawret), int64_t{0}, nullptr),
      locals,
      rtab,
      tn,
      tpset,
      ctx
    );
  } else {
    return xa_ref_hy_chk(
      xa_ref_alias_part(rawret, al_sym("result"), rtab, tn, tpset, true),
      locals,
      ctx,
      tn
    );
  }
}

/// The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
[[nodiscard]] AlVal xa_ref_slot_specs(auto slots, auto idx, auto acc) {
  if (al_is_null(al_is_pair(slots))) {
    return al_reverse(acc);
  } else {
    return xa_ref_slot_specs(
      al_tail(slots),
      (idx + int64_t{1}),
      al_cons(al_list(
        al_if(al_equal(idx, int64_t{0}), [&]() { return al_sym("result"); }, [&]() { return al_sym(al_cat("__xa_cr", al_str(idx))); }),
        al_head(slots)
      ), acc)
    );
  }
}

/// Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every
/// field name, and the generated accessor's `ensures` binds `result`.
[[nodiscard]] AlVal xa_ref_hy_chk_fields(auto fs, auto rtab, auto tn, auto tpset, auto ctx) {
  return xa_ref_hy_chk_binders(
    fs,
    xa_avl_put("result", true, xa_ref_fv_add_names(fs, nullptr)),
    rtab,
    tn,
    tpset,
    ctx
  );
}

/// Hygiene of every refined `lambda` of one top-level form, each checked against the binders that actually enclose
/// it plus its own parameters: the locals its always-on guards run under. The form is in declaration position.
[[nodiscard]] AlVal xa_ref_hy_chk_form(auto f, auto rtab, auto tn) {
  return xa_ref_hy_walk(xa_ref_hy_push_decl(f, al_cons(nullptr, nullptr), tn, nullptr), rtab, tn);
}

/// Explicit-stack walk of the code of a top-level form over `(node . (locals . tps))` items: `locals` are the value
/// binders in scope at the node and `tps` the generic type parameters, so every `lambda` reached is checked under its
/// own sets. Every node is an expression: only `xa-ref-hy-push-decl` reads a declaration head. Quoted data and vector
/// literals are skipped and a `quasiquote` template contributes only its holes' code (`xa-ref-qq-code`): a `lambda`
/// written as data in `` `(lambda ((x Even)) ...) `` was checked as code and falsely rejected beside a local `even-p`. A
/// flat set of every binder anywhere in the form rejected a lambda for a `len` bound only in a sibling `let` or another
/// `impl` method.
[[nodiscard]] AlVal xa_ref_hy_walk(auto stk, auto rtab, auto tn) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_is_null(al_is_pair(al_head(al_head(stk))))) {
    return xa_ref_hy_walk(al_tail(stk), rtab, tn);
  } else {
    const auto x = al_head(al_head(stk));
    const auto hs = xa_ref_low2(al_head(x));
    const auto env = al_tail(al_head(stk));
    if (al_truthy(xa_str_in(hs, "quote", "__xa_vec_lit"))) {
      return xa_ref_hy_walk(al_tail(stk), rtab, tn);
    } else if (al_equal(hs, "quasiquote")) {
      return xa_ref_hy_walk(
        xa_air_l_cw_tself_seq_all(xa_ref_qq_code(x), env, al_tail(stk)),
        rtab,
        tn
      );
    } else {
      [[maybe_unused]] const auto _l = xa_ref_hy_chk_node(x, hs, env, rtab, tn);
      return xa_ref_hy_walk(xa_ref_hy_push(x, hs, env, tn, al_tail(stk)), rtab, tn);
    }
  }
}

/// The hygiene checks one walked node owes under its scope `env`: a refined `lambda`'s guards under its binders, and the
/// contract assertion of each refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder under the binders in
/// scope where `xa-ref-lam-fix` places it. A function parameter named `even-p` was called by an `Even` binder's check.
/// Under generic type parameters each such binder's and `lambda`'s types take `xa-ref-tp-chk-node` first.
[[nodiscard]] AlVal xa_ref_hy_chk_node(auto x, auto hs, auto env, auto rtab, auto tn) {
  [[maybe_unused]] const auto _tp = al_if(al_is_null(al_tail(env)), [&]() { return true; }, [&]() { return xa_ref_tp_chk_node(x, hs, al_tail(env), rtab, tn); });
  if (al_equal(hs, "lambda") && al_truthy(xa_ref_lam_form_p(x))) {
    return xa_ref_hy_chk_lam(
      x,
      xa_ref_fv_add_names(xa_nth_safe(int64_t{1}, x), al_head(env)),
      rtab,
      tn,
      al_tail(env)
    );
  } else if (al_truthy(xa_str_in(hs, "let", "par-let"))) {
    return xa_ref_hy_chk_let_bnds(
      xa_nth_safe(int64_t{1}, x),
      hs,
      al_head(env),
      rtab,
      tn,
      al_tail(env)
    );
  } else if (al_equal(hs, "let*")) {
    return xa_ref_hy_chk_seq_bnds(xa_nth_safe(int64_t{1}, x), al_head(env), rtab, tn, al_tail(env));
  } else if (al_truthy(xa_str_in(hs, "if-some", "when-some"))) {
    const auto bs = xa_nth_safe(int64_t{1}, x);
    if (al_is_pair(bs) && al_is_pair(al_head(bs))) {
      return xa_ref_hy_chk_seq_bnds(bs, al_head(env), rtab, tn, al_tail(env));
    } else {
      return true;
    }
  } else if (al_truthy(xa_str_in(hs, "bind", "mv-let"))) {
    return xa_ref_hy_chk_vars(
      xa_nth_safe(int64_t{1}, x),
      hs,
      xa_ref_fv_add_names(xa_nth_safe(int64_t{1}, x), al_head(env)),
      rtab,
      tn,
      al_tail(env)
    );
  } else {
    return true;
  }
}

/// Rejects a typed binder or `lambda` signature whose refinement spec binds a name of the generic type parameters `tps`,
/// with the arity diagnostic of the type application the compiler reads it as (`xa-ref-spec-kind`): a `lambda`'s
/// parameter and return types (the head of a two-element `(T pred)` return) and each typed `let` / `let*` / `par-let`
/// / `if-some` / `when-some` binder and `bind` / `mv-let` variable. alien-eval's declaration walk makes the same check
/// (`xae-t12-sc-chk-node`), and inside a generic record alias's field spec nothing else did until a use expanded it.
[[nodiscard]] AlVal xa_ref_tp_chk_node(auto x, auto hs, auto tps, auto rtab, auto tn) {
  if (al_equal(hs, "lambda") && al_truthy(xa_ref_lam_form_p(x))) {
    const auto sig = xa_split_defun_sig(al_tail(al_tail(x)));
    return al_and(
      xa_ref_tp_chk_specs(xa_nth_safe(int64_t{1}, x), tps, rtab, tn),
      [&]() -> AlVal {
        return al_or(
          al_is_null(al_nth(int64_t{0}, sig)),
          [&]() -> AlVal {
            return xa_ref_tp_chk_type(xa_ref_tp_ret_head(al_nth(int64_t{1}, sig), tn, tps), tps, rtab, tn);
          }
        );
      }
    );
  } else if (al_truthy(xa_str_in(hs, "let", "let*", "par-let"))) {
    return xa_ref_tp_chk_bnds(xa_nth_safe(int64_t{1}, x), tps, rtab, tn);
  } else if (al_truthy(xa_str_in(hs, "if-some", "when-some"))) {
    const auto bs = xa_nth_safe(int64_t{1}, x);
    if (al_is_pair(bs) && al_is_pair(al_head(bs))) {
      return xa_ref_tp_chk_bnds(bs, tps, rtab, tn);
    } else {
      return true;
    }
  } else if (al_truthy(xa_str_in(hs, "bind", "mv-let"))) {
    return xa_ref_tp_chk_specs(xa_nth_safe(int64_t{1}, x), tps, rtab, tn);
  } else {
    return true;
  }
}

/// The type a `lambda` return refines: the head of a two-element `(T pred)` return with a predicate-shaped `pred`, else
/// the return itself.
[[nodiscard]] AlVal xa_ref_tp_ret_head(auto rawret, auto tn, auto tps) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_asm_proper_list_p(rawret)) &&
    al_equal(xa_list_len(rawret), int64_t{2}) &&
    al_truthy(xa_ref_ret_pred_form_p(al_nth(int64_t{1}, rawret), tn, tps))) {
    return al_head(rawret);
  } else {
    return rawret;
  }
}

/// `xa-ref-tp-chk-type` over the type of every `(name T ...)` entry of a parameter or variable list.
[[nodiscard]] AlVal xa_ref_tp_chk_specs(auto ps, auto tps, auto rtab, auto tn) {
  if (al_is_null(al_is_pair(ps))) {
    return true;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    return al_and(
      xa_ref_tp_chk_type(al_nth(int64_t{1}, al_head(ps)), tps, rtab, tn),
      [&]() -> AlVal {
        return xa_ref_tp_chk_specs(al_tail(ps), tps, rtab, tn);
      }
    );
  } else {
    return xa_ref_tp_chk_specs(al_tail(ps), tps, rtab, tn);
  }
}

/// `xa-ref-tp-chk-type` over the type of every typed binding `((name T) init)` of a `let` binding list.
[[nodiscard]] AlVal xa_ref_tp_chk_bnds(auto bs, auto tps, auto rtab, auto tn) {
  if (al_is_null(al_is_pair(bs))) {
    return true;
  } else if (al_truthy(xa_ref_typed_bnd_p(al_head(bs)))) {
    return al_and(
      xa_ref_tp_chk_type(al_nth(int64_t{1}, al_head(al_head(bs))), tps, rtab, tn),
      [&]() -> AlVal {
        return xa_ref_tp_chk_bnds(al_tail(bs), tps, rtab, tn);
      }
    );
  } else {
    return xa_ref_tp_chk_bnds(al_tail(bs), tps, rtab, tn);
  }
}

/// Rejects a type annotation, read through `(? ...)` and the field types of an inline record, that spells a refinement
/// spec `(Base b pred ...)` over a non-parameter base whose binder `b` is in `tps`: "Type error: Type [alias] <base>
/// expects 0 type arguments, got <n>", as the type checks reject it in a generic definition.
[[nodiscard]] AlVal xa_ref_tp_chk_type(auto texpr, auto tps, auto rtab, auto tn) {
  const auto u = al_head(xa_ref_unwrap_opt(texpr, int64_t{0}));
  if (al_truthy(xa_rec_type_p(u))) {
    return xa_ref_tp_chk_leaves(xa_ref_rec_leaves(al_list(u), nullptr), tps, rtab, tn);
  } else if (!(al_is_null(xa_ref_ctr_elems(u, tn)))) {
    return xa_ref_tp_chk_leaves(xa_ref_ctr_elems(u, tn), tps, rtab, tn);
  } else if (al_is_pair(u) &&
    al_truthy(xa_asm_proper_list_p(u)) &&
    (xa_list_len(u) >= int64_t{3}) &&
    al_truthy(xa_ref_base_ok_p(al_head(u), tn)) &&
    al_truthy(xa_ref_base_atomic_p(al_head(u), tn)) &&
    al_is_null(xa_sb_has_p(xa_ref_low2(al_head(u)), tps)) &&
    al_truthy(xa_ref_preds_shape_p(al_tail(al_tail(u)))) &&
    al_is_sym(al_nth(int64_t{1}, u)) &&
    (!(al_is_null(al_nth(int64_t{1}, u)))) &&
    (!(al_is_null(xa_sb_has_p(xa_ref_low(al_nth(int64_t{1}, u)), tps))))) {
    const auto b = xa_ref_low(al_head(u));
    throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat([&]() -> AlVal {
  if (al_truthy(xa_sb_has_p(b, rtab)) ||
    al_truthy(xa_sb_has_p(b, xa_sb_get_val(" ?recalias", rtab)))) {
    return "alias ";
  } else {
    return "";
  }
}(), al_cat(b, al_cat(" expects 0 type arguments, got ", al_str((xa_list_len(u) - int64_t{1}))))))));
  } else {
    return true;
  }
}

/// `xa-ref-tp-chk-type` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
[[nodiscard]] AlVal xa_ref_tp_chk_leaves(auto ts, auto tps, auto rtab, auto tn) {
  if (al_is_null(ts)) {
    return true;
  } else {
    return al_and(
      xa_ref_tp_chk_type(al_head(ts), tps, rtab, tn),
      [&]() -> AlVal {
        return xa_ref_tp_chk_leaves(al_tail(ts), tps, rtab, tn);
      }
    );
  }
}

/// True for a typed binding `((name T) init)`, the shape whose refinement `xa-ref-rw-let-bnds` checks.
[[nodiscard]] AlVal xa_ref_typed_bnd_p(auto b) {
  return al_and(
    al_is_pair(b),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(b),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(b), int64_t{2}),
            [&]() -> AlVal {
              return xa_ref_typed_var_p(al_head(b));
            }
          );
        }
      );
    }
  );
}

/// True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
[[nodiscard]] AlVal xa_ref_typed_var_p(auto v) {
  return al_and(
    al_is_pair(v),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(v),
        [&]() -> AlVal {
          return (al_equal(xa_list_len(v), int64_t{2}) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v))));
        }
      );
    }
  );
}

/// Hygiene of one typed binder `(name T)` of form `hs`: its alias-contributed predicate against `locals`.
[[nodiscard]] AlVal xa_ref_hy_chk_bnd(auto v, auto hs, auto locals, auto rtab, auto tn, auto tps) {
  return xa_ref_hy_chk(
    xa_ref_alias_part(al_nth(int64_t{1}, v), al_head(v), rtab, tn, tps, nullptr),
    locals,
    al_cat(hs, al_cat(" binder ", al_str(al_head(v)))),
    tn
  );
}

/// Hygiene of a parallel `let` / `par-let`: each refined binding is checked inside its own initializer
/// (`xa-ref-rw-let-bnds`), where the outer scope `locals` and the binder itself are bound and no sibling is.
[[nodiscard]] AlVal xa_ref_hy_chk_let_bnds(auto bs, auto hs, auto locals, auto rtab, auto tn, auto tps) {
  if (al_is_null(al_is_pair(bs))) {
    return true;
  } else if (al_truthy(xa_ref_typed_bnd_p(al_head(bs)))) {
    return al_and(
      xa_ref_hy_chk_bnd(
        al_head(al_head(bs)),
        hs,
        xa_avl_put(xa_ref_low(al_head(al_head(al_head(bs)))), true, locals),
        rtab,
        tn,
        tps
      ),
      [&]() -> AlVal {
        return xa_ref_hy_chk_let_bnds(al_tail(bs), hs, locals, rtab, tn, tps);
      }
    );
  } else {
    return xa_ref_hy_chk_let_bnds(al_tail(bs), hs, locals, rtab, tn, tps);
  }
}

/// Hygiene of a `let*`: each refined binding is checked right after it binds (`xa-ref-fold-letstar`), under the outer
/// scope, every earlier binder and itself.
[[nodiscard]] AlVal xa_ref_hy_chk_seq_bnds(auto bs, auto locals, auto rtab, auto tn, auto tps) {
  if (al_is_null(al_is_pair(bs))) {
    return true;
  } else {
    const auto nl = xa_ref_fv_add_names(al_list(al_head(bs)), locals);
    return al_and(
      al_or(
        al_is_null(xa_ref_typed_bnd_p(al_head(bs))),
        [&]() -> AlVal {
          return xa_ref_hy_chk_bnd(al_head(al_head(bs)), "let*", nl, rtab, tn, tps);
        }
      ),
      [&]() -> AlVal {
        return xa_ref_hy_chk_seq_bnds(al_tail(bs), nl, rtab, tn, tps);
      }
    );
  }
}

/// Hygiene of a `bind` / `mv-let` variable list: every refined variable is checked at the head of the body
/// (`xa-ref-rw-bind-vars`), where all of the variables are bound.
[[nodiscard]] AlVal xa_ref_hy_chk_vars(auto vs, auto hs, auto locals, auto rtab, auto tn, auto tps) {
  if (al_is_null(al_is_pair(vs))) {
    return true;
  } else if (al_truthy(xa_ref_typed_var_p(al_head(vs)))) {
    return al_and(
      xa_ref_hy_chk_bnd(al_head(vs), hs, locals, rtab, tn, tps),
      [&]() -> AlVal {
        return xa_ref_hy_chk_vars(al_tail(vs), hs, locals, rtab, tn, tps);
      }
    );
  } else {
    return xa_ref_hy_chk_vars(al_tail(vs), hs, locals, rtab, tn, tps);
  }
}

/// Checks one `lambda`'s refined-alias parameters and return against the binder set its guards run under.
[[nodiscard]] AlVal xa_ref_hy_chk_lam(auto x, auto locs, auto rtab, auto tn, auto tps) {
  const auto sig = xa_split_defun_sig(al_tail(al_tail(x)));
  return al_and(
    xa_ref_hy_chk_binders(xa_nth_safe(int64_t{1}, x), locs, rtab, tn, tps, "lambda"),
    [&]() -> AlVal {
      return al_or(
        al_is_null(al_nth(int64_t{0}, sig)),
        [&]() -> AlVal {
          return xa_ref_hy_chk(
            xa_ref_alias_part(al_nth(int64_t{1}, sig), al_sym("__xa_lrr"), rtab, tn, tps, true),
            locs,
            "lambda",
            tn
          );
        }
      );
    }
  );
}

/// Type-parameter names a definition, `trait`, parameterized `impl`, or generic `struct` / `defstruct` / `data` form
/// opens for everything inside it, added to the enclosing set `tps`: `(def (id E) ...)`, `(trait (C a) ...)`, `(impl ((a
/// Ord)) (Ord (list a)) ...)` and `(struct (Box E) ...)` bind their parameters as types, so a refined alias sharing
/// one's spelling is not what that name means there (a field invariant's `(lambda ((y E)) -> E y)` got the alias guard
/// `(even-p y)`, a type error under `--check-contracts`, and a hygiene rejection beside a field named `even-p`). Only a
/// form in declaration position is such a declaration (`xa-ref-lam-decl`, `xa-ref-hy-push-decl`): `(data (+ 0 Even)
/// ...)` in an expression calls a local `data`, and reading `(+ 0 Even)` as its header made `Even` a type parameter of
/// the call's arguments, erasing every `Even` guard there.
[[nodiscard]] AlVal xa_ref_scope_tps(auto x, auto tps) {
  const auto hs = xa_ref_low2(al_head(x));
  if ((al_truthy(xa_ref_def_head_p(hs)) ||
      al_truthy(xa_str_in(hs, "trait", "struct", "defstruct", "data"))) &&
    al_is_pair(al_tail(x)) &&
    al_is_pair(al_nth(int64_t{1}, x))) {
    return xa_ref_tp_names(al_tail(al_nth(int64_t{1}, x)), tps);
  } else if (al_equal(hs, "impl") && al_truthy(xa_tr_pimpl_form_p(x))) {
    return xa_ref_tp_names(al_nth(int64_t{1}, x), tps);
  } else {
    return tps;
  }
}

/// Adds the lowercased name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`.
[[nodiscard]] AlVal xa_ref_tp_names(auto ps, auto tps) {
  if (al_is_null(al_is_pair(ps))) {
    return tps;
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xa_ref_tp_names(al_tail(ps), xa_avl_put(xa_ref_low(al_head(ps)), true, tps));
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps))))) {
    return xa_ref_tp_names(al_tail(ps), xa_avl_put(xa_ref_low(al_head(al_head(ps))), true, tps));
  } else {
    return xa_ref_tp_names(al_tail(ps), tps);
  }
}

/// The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
[[nodiscard]] AlVal xa_ref_hy_env_add(auto bs, auto env) {
  return al_cons(xa_ref_fv_add_names(bs, al_head(env)), al_tail(env));
}

/// The walker scope `env` with the one lowercase name `s` added to its value binders.
[[nodiscard]] AlVal xa_ref_hy_env_put(auto s, auto env) {
  return al_cons(xa_avl_put(s, true, al_head(env)), al_tail(env));
}

/// Pushes the sub-forms of one expression node with the scope each sees: `let` / `par-let` initializers outside and the
/// body inside the binders, `let*` initializers under the binders before them, each typed binder's inline spec under the
/// binders its check sees (`xa-ref-hy-push-bnd-specs`), `lambda` parts under the binders its lowering wraps them in
/// (`xa-ref-hy-push-lam`), `bind` and `mv-let` bodies and variable specs under their variables, `match` / `recv-match`
/// guards and bodies under their pattern variables, `case` bodies (never its datum keys) and every other sub-form under
/// the node's own scope. A definition, `trait`, `struct` or `data` head here is a call of a local of that name, whose
/// arguments are code: reading it as a declaration dropped `(data (funcall (lambda ((a Even)) -> i64 a) y))`'s argument.
[[nodiscard]] AlVal xa_ref_hy_push(auto x, auto hs, auto env, auto tn, auto stk) {
  if (al_truthy(xa_str_in(hs, "let", "par-let"))) {
    return xa_ref_hy_push_bnd_specs(
      xa_nth_safe(int64_t{1}, x),
      env,
      nullptr,
      tn,
      xa_ref_hy_push_inits(
        xa_nth_safe(int64_t{1}, x),
        env,
        xa_air_l_cw_tself_seq_all(
          xa_ref_tail(int64_t{2}, x),
          xa_ref_hy_env_add(xa_nth_safe(int64_t{1}, x), env),
          stk
        )
      )
    );
  } else if (al_equal(hs, "let*")) {
    return xa_ref_hy_push_bnd_specs(
      xa_nth_safe(int64_t{1}, x),
      env,
      true,
      tn,
      xa_ref_hy_push_seq(xa_nth_safe(int64_t{1}, x), env, xa_ref_tail(int64_t{2}, x), stk)
    );
  } else if (al_truthy(xa_str_in(hs, "if-some", "when-some"))) {
    const auto bs0 = xa_nth_safe(int64_t{1}, x);
    const auto sbs = al_if((al_is_pair(bs0) && al_is_sym(al_head(bs0))), [&]() { return al_list(bs0); }, [&]() { return bs0; });
    const auto rest = xa_ref_tail(int64_t{2}, x);
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-some")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-some") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xa_ref_hy_push_bnd_specs(
      sbs,
      env,
      true,
      tn,
      xa_ref_hy_push_seq(sbs, env, then_es, xa_air_l_cw_tself_seq_all(else_es, env, stk))
    );
  } else if (al_equal(hs, "lambda")) {
    return xa_ref_hy_push_lam(x, env, tn, stk);
  } else if (al_truthy(xa_str_in(hs, "bind", "mv-let"))) {
    const auto benv = xa_ref_hy_env_add(xa_nth_safe(int64_t{1}, x), env);
    return xa_ref_hy_push_var_specs(
      xa_nth_safe(int64_t{1}, x),
      benv,
      tn,
      al_cons(al_cons(xa_nth_safe(int64_t{2}, x), env), xa_air_l_cw_tself_seq_all(xa_ref_tail(int64_t{3}, x), benv, stk))
    );
  } else if (al_truthy(xa_str_in(hs, "if-match", "when-match"))) {
    const auto pat = xa_nth_safe(int64_t{1}, x);
    const auto scrut = xa_nth_safe(int64_t{2}, x);
    const auto rest = xa_ref_tail(int64_t{3}, x);
    const auto penv = al_cons(xa_ref_clause_binds(pat, tn, al_head(env)), al_tail(env));
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-match")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-match") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xa_ref_hy_push_pat_code(
      pat,
      env,
      tn,
      al_cons(al_cons(scrut, env), xa_air_l_cw_tself_seq_all(then_es, penv, xa_air_l_cw_tself_seq_all(else_es, env, stk)))
    );
  } else if (al_equal(hs, "match")) {
    return al_cons(al_cons(xa_nth_safe(int64_t{1}, x), env), xa_ref_hy_push_cls(xa_ref_tail(int64_t{2}, x), env, tn, stk));
  } else if (al_equal(hs, "recv-match")) {
    return xa_ref_hy_push_cls(al_tail(x), env, tn, stk);
  } else if (al_equal(hs, "case")) {
    return al_cons(al_cons(xa_nth_safe(int64_t{1}, x), env), xa_ref_hy_push_inits(xa_ref_tail(int64_t{2}, x), env, stk));
  } else {
    return xa_air_l_cw_tself_seq_all(x, env, stk);
  }
}

/// Pushes the code of one form in declaration position, a top-level form or a member of a top-level `impl` / `trait`
/// body, under the scopes its lowering gives it: a definition's parts (`xa-ref-hy-push-def`), a `trait`'s members under
/// the scopes their carried contracts see (`xa-ref-hy-push-trait`), an `impl`'s members as declarations in turn, a
/// macro's body under its parameters and `struct` / `data` field specs under every field name and `result`, each under
/// the type parameters its header opens (`xa-ref-scope-tps`). Any other form is an expression node.
[[nodiscard]] AlVal xa_ref_hy_push_decl(auto f, auto env, auto tn, auto stk) {
  const auto hs = al_if(al_is_pair(f), [&]() { return xa_ref_low2(al_head(f)); }, [&]() { return ""; });
  if (al_is_null(al_or(
    xa_ref_def_head_p(hs),
    [&]() -> AlVal {
      return xa_str_in(hs, "trait", "impl", "defmacro", "struct", "defstruct", "data");
    }
  ))) {
    return al_cons(al_cons(f, env), stk);
  } else {
    const auto denv = al_cons(al_head(env), xa_ref_scope_tps(f, al_tail(env)));
    if (al_truthy(xa_ref_def_head_p(hs))) {
      return xa_ref_hy_push_def(f, denv, tn, stk);
    } else if (al_equal(hs, "trait")) {
      return xa_ref_hy_push_trait(xa_ref_tail(int64_t{2}, f), denv, tn, stk);
    } else if (al_equal(hs, "impl")) {
      return xa_ref_hy_push_decls(al_tail(f), denv, tn, stk);
    } else if (al_equal(hs, "defmacro")) {
      return xa_air_l_cw_tself_seq_all(
        al_tail(f),
        xa_ref_hy_env_add(xa_nth_safe(int64_t{2}, f), denv),
        stk
      );
    } else if (al_equal(hs, "data")) {
      return xa_ref_hy_push_vars(xa_ref_tail(int64_t{2}, f), denv, tn, stk);
    } else {
      return xa_ref_hy_push_fields(xa_ref_tail(int64_t{2}, f), denv, tn, stk);
    }
  }
}

/// `xa-ref-hy-push-decl` over every element of an `impl` body after its head; an atom tail holds no form.
[[nodiscard]] AlVal xa_ref_hy_push_decls(auto ms, auto env, auto tn, auto stk) {
  if (al_is_pair(ms)) {
    return xa_ref_hy_push_decls(
      al_tail(ms),
      env,
      tn,
      xa_ref_hy_push_decl(al_head(ms), env, tn, stk)
    );
  } else {
    return stk;
  }
}

/// Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
/// `let*` (`seq` t) binding list under the scope its contract assertion sees (`xa-ref-rw-let-bnds`,
/// `xa-ref-fold-letstar`): the outer scope and the binder itself, plus every earlier binder of a `let*`. Left out, a
/// nested `(let (((w Even) q)) w)` in such a spec escaped the hygiene check, and its `even-p` call reached a local
/// `even-p`.
[[nodiscard]] AlVal xa_ref_hy_push_bnd_specs(auto bs, auto env, auto seq, auto tn, auto stk) {
  if (al_is_null(al_is_pair(bs))) {
    return stk;
  } else {
    const auto benv = xa_ref_hy_env_add(al_list(al_head(bs)), env);
    return xa_ref_hy_push_bnd_specs(
      al_tail(bs),
      al_if(al_truthy(seq), [&]() { return benv; }, [&]() { return env; }),
      seq,
      tn,
      al_if(al_truthy(xa_ref_typed_bnd_p(al_head(bs))), [&]() { return xa_ref_hy_push_spec(al_nth(int64_t{1}, al_head(al_head(bs))), benv, tn, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
/// every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
[[nodiscard]] AlVal xa_ref_hy_push_var_specs(auto vs, auto env, auto tn, auto stk) {
  if (al_is_null(al_is_pair(vs))) {
    return stk;
  } else if (al_truthy(xa_ref_typed_var_p(al_head(vs)))) {
    return xa_ref_hy_push_var_specs(
      al_tail(vs),
      env,
      tn,
      xa_ref_hy_push_spec(al_nth(int64_t{1}, al_head(vs)), env, tn, stk)
    );
  } else {
    return xa_ref_hy_push_var_specs(al_tail(vs), env, tn, stk);
  }
}

/// Pushes a `lambda`'s code under the scopes its lowering gives it: inline parameter refinements and the body under its
/// parameters, its return refinement under the parameters plus what the always-on return guard binds. Pushing the
/// whole lambda under its parameters alone let a spec binder `len` or a `result` the guard binds capture a nested
/// refined lambda's alias call in every build.
[[nodiscard]] AlVal xa_ref_hy_push_lam(auto x, auto env, auto tn, auto stk) {
  const auto penv = xa_ref_hy_env_add(xa_nth_safe(int64_t{1}, x), env);
  const auto sig = xa_split_defun_sig(xa_ref_tail(int64_t{2}, x));
  const auto s1 = xa_ref_hy_push_specs(xa_nth_safe(int64_t{1}, x), penv, tn, stk);
  const auto s2 = [&]() -> AlVal {
    if (al_truthy(al_nth(int64_t{0}, sig))) {
      return xa_ref_hy_push_ret(
        al_nth(int64_t{1}, sig),
        xa_ref_hy_env_put("__xa_lrr", penv),
        tn,
        true,
        s1
      );
    } else {
      return s1;
    }
  }();
  return xa_air_l_cw_tself_seq_all(al_nth(int64_t{4}, sig), penv, s2);
}

/// Pushes a definition's code under the scopes its contract lowering gives it: inline parameter refinements, `requires`
/// and `decreases` clauses and the body under the parameters, its `->` return refinement and every leading `ensures`
/// clause under the parameters plus `result`, the return value both are checked against.
[[nodiscard]] AlVal xa_ref_hy_push_def(auto x, auto env, auto tn, auto stk) {
  const auto penv = xa_ref_hy_env_add(xa_nth_safe(int64_t{2}, x), env);
  const auto sig = xa_split_defun_sig(xa_ref_tail(int64_t{3}, x));
  const auto s1 = xa_ref_hy_push_specs(xa_nth_safe(int64_t{2}, x), penv, tn, stk);
  const auto s2 = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return xa_ref_hy_push_ret(al_nth(int64_t{1}, sig), penv, tn, nullptr, s1); }, [&]() { return s1; });
  return xa_ref_hy_push_body(al_nth(int64_t{4}, sig), penv, s2);
}

/// Pushes a definition body: each leading contract clause (never the last form, as `xa-split-defun-contracts` peels
/// them) under `env`, an `ensures` one under `env` plus `result`, then the remaining forms under `env`.
[[nodiscard]] AlVal xa_ref_hy_push_body(auto body, auto env, auto stk) {
  if (al_is_pair(body) &&
    al_is_pair(al_tail(body)) &&
    al_is_pair(al_head(body)) &&
    al_is_sym(al_head(al_head(body))) &&
    al_truthy(xa_str_in(xa_ref_low2(al_head(al_head(body))), "requires", "ensures", "decreases"))) {
    return xa_ref_hy_push_body(
      al_tail(body),
      env,
      xa_air_l_cw_tself_seq_all(
        al_tail(al_head(body)),
        al_if(al_equal(xa_ref_low2(al_head(al_head(body))), "ensures"), [&]() { return xa_ref_hy_env_put("result", env); }, [&]() { return env; }),
        stk
      )
    );
  } else {
    return xa_air_l_cw_tself_seq_all(body, env, stk);
  }
}

/// True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
/// a parameter list and the return arrow, the shape `xa-tr-parse-method` accepts.
[[nodiscard]] AlVal xa_ref_req_method_p(auto m) {
  return (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    (!al_is_null(al_head(m))) &&
    al_is_null(xa_ref_def_head_p(xa_ref_low(al_head(m)))) &&
    al_is_pair(al_tail(m)) &&
    (al_is_null(al_nth(int64_t{1}, m)) || al_is_pair(al_nth(int64_t{1}, m))) &&
    al_is_pair(al_tail(al_tail(m))) &&
    al_equal(xa_ref_low2(al_nth(int64_t{2}, m)), "->") &&
    al_is_pair(al_tail(al_tail(al_tail(m)))));
}

/// Parts of a required trait method `(m ps -> R [!cap] contract ...)` as `(R has-cap cap contracts)`, split as
/// `xa-tr-parse-method` splits them: a bodyless method may end right after its return type or capability clause, which
/// `xa-split-defun-sig` would take for a missing return type or a body.
[[nodiscard]] AlVal xa_ref_sig_parts(auto m) {
  const auto tl = xa_ref_tail(int64_t{4}, m);
  if (al_is_pair(tl) && al_truthy(xa_tr_cap_spec_p(al_head(tl)))) {
    return al_list(al_nth(int64_t{3}, m), true, al_head(tl), al_tail(tl));
  } else {
    return al_list(al_nth(int64_t{3}, m), nullptr, nullptr, tl);
  }
}

/// Pushes the members of a `trait` body after its header and any `:super <spec>` clause: a default `(def m ...)` as a
/// declaration of its own (`xa-ref-hy-push-decl`), a required method's code under the scopes its carried contracts see
/// (`xa-ref-hy-push-sig`). Walking a required method as plain code left its parameters and `result` out of scope, so a
/// `(requires ...)` whose refined lambda's guard calls `len` passed a trait parameter `len` by, which the impl's carried
/// copy then called.
[[nodiscard]] AlVal xa_ref_hy_push_trait(auto ms, auto env, auto tn, auto stk) {
  if (al_is_null(al_is_pair(ms))) {
    return stk;
  } else if (al_equal(xa_ref_low2(al_head(ms)), ":super")) {
    return xa_ref_hy_push_trait(xa_ref_tail(int64_t{2}, ms), env, tn, stk);
  } else if (al_truthy(xa_ref_req_method_p(al_head(ms)))) {
    return xa_ref_hy_push_trait(
      al_tail(ms),
      env,
      tn,
      xa_ref_hy_push_sig(al_head(ms), env, tn, stk)
    );
  } else {
    return xa_ref_hy_push_trait(
      al_tail(ms),
      env,
      tn,
      xa_ref_hy_push_decl(al_head(ms), env, tn, stk)
    );
  }
}

/// Pushes a required trait method's code under the scopes of the impls it is carried onto: inline parameter refinements,
/// `requires` and `decreases` clauses under its parameters, its `->` return refinement and every `ensures` clause under
/// the parameters plus `result`. A required method has no body: every form after its return type and capability clause
/// is a contract clause.
[[nodiscard]] AlVal xa_ref_hy_push_sig(auto m, auto env, auto tn, auto stk) {
  const auto penv = xa_ref_hy_env_add(al_nth(int64_t{1}, m), env);
  const auto sp = xa_ref_sig_parts(m);
  const auto s1 = xa_ref_hy_push_specs(al_nth(int64_t{1}, m), penv, tn, stk);
  return xa_ref_hy_push_ctrs(
    al_nth(int64_t{3}, sp),
    penv,
    xa_ref_hy_push_ret(al_nth(int64_t{0}, sp), penv, tn, nullptr, s1)
  );
}

/// Pushes the contract clauses of a required trait method: an `ensures` clause's predicates under `env` plus `result`, a
/// `requires` or `decreases` clause's under `env`, and any other form as one node under `env`.
[[nodiscard]] AlVal xa_ref_hy_push_ctrs(auto cs, auto env, auto stk) {
  if (al_is_null(al_is_pair(cs))) {
    return stk;
  } else if (al_is_pair(al_head(cs)) && al_equal(xa_ref_low2(al_head(al_head(cs))), "ensures")) {
    return xa_ref_hy_push_ctrs(
      al_tail(cs),
      env,
      xa_air_l_cw_tself_seq_all(al_tail(al_head(cs)), xa_ref_hy_env_put("result", env), stk)
    );
  } else if (al_is_pair(al_head(cs)) &&
    al_truthy(xa_str_in(xa_ref_low2(al_head(al_head(cs))), "requires", "decreases"))) {
    return xa_ref_hy_push_ctrs(
      al_tail(cs),
      env,
      xa_air_l_cw_tself_seq_all(al_tail(al_head(cs)), env, stk)
    );
  } else {
    return xa_ref_hy_push_ctrs(al_tail(cs), env, al_cons(al_cons(al_head(cs), env), stk));
  }
}

/// Pushes the code of a `->` return annotation: each slot spec of a definition's multi-value `(values T0 T1 ...)` return
/// and an inline spec's predicates read through any nullable `(? ...)` wrapper, an inline record's, record alias's,
/// container's or container alias's element specs (`xa-ref-hy-push-spec`), under `env` plus `result`, which the
/// synthesized `ensures` binds (`lam` nil), or under `env` alone for a lambda, whose guard binds `__xa_lrr`; and both
/// halves of a two-element `(T pred)` return: `pred` under `env` plus `result` and the spec of `T`, which
/// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin. A lambda's `-> (? (i64 q pred))` return was read as a `(T pred)`
/// return, walking its spec as code without its binder, and a one-field `(record (:k T))` was too; a `(map K V)`,
/// `(? (vec E))` or `(vec E N)` return, a `values` slot and the `T` of `-> ((i64 q ...) (> result 0))` were never walked,
/// so a refined `let` nested there called a parameter `even-p` in every build.
[[nodiscard]] AlVal xa_ref_hy_push_ret(auto rawret, auto env, auto tn, auto lam, auto stk) {
  const auto uw = xa_ref_unwrap_opt(rawret, int64_t{0});
  const auto renv = al_if(al_truthy(lam), [&]() { return env; }, [&]() { return xa_ref_hy_env_put("result", env); });
  if (al_is_null(lam) && al_truthy(xa_ref_values_ret_p(rawret))) {
    return xa_ref_hy_push_leaves(al_tail(rawret), renv, tn, stk);
  } else if (al_equal(xa_ref_spec_kind(al_head(uw), tn, al_tail(env)), int64_t{2}) ||
    al_truthy(xa_rec_type_p(al_head(uw))) ||
    (!(al_is_null(xa_ref_recal_name(al_head(uw), env, tn)))) ||
    (!(al_is_null(xa_ref_ctral_name(al_head(uw), env, tn)))) ||
    (!(al_is_null(xa_ref_ctr_elems(al_head(uw), tn))))) {
    return xa_ref_hy_push_spec(al_head(uw), renv, tn, stk);
  } else if (al_equal(al_tail(uw), int64_t{0}) &&
    al_is_pair(rawret) &&
    al_truthy(xa_asm_proper_list_p(rawret)) &&
    al_equal(xa_list_len(rawret), int64_t{2})) {
    return al_cons(al_cons(al_nth(int64_t{1}, rawret), xa_ref_hy_env_put("result", env)), xa_ref_hy_push_spec(al_head(rawret), renv, tn, stk));
  } else {
    return stk;
  }
}

/// Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper
/// as the desugaring reads it, under `env` plus its binder `b`, the `let` the desugaring wraps them in, and those of
/// every field spec of an inline record under `env` (`xa-ref-rec-leaves`), where its record check runs, of the record
/// a record alias names or the container a container alias names (`xa-ref-hy-push-recal`), or of every element and key
/// spec of a container (`xa-ref-ctr-elems`); any other type annotation holds no code and pushes nothing. Stopping at
/// `(? ...)` left a lambda parameter `(a (? (i64 q pred)))`'s predicate, and every refined lambda inside it, out of the
/// check; stopping at a record left a nested `(let (((a Even) p)) ...)` in a typed `let` binder's `(record (:port (i64 p
/// ...)))` free to call a local `even-p`, and stopping at a container alias did the same for its element specs.
[[nodiscard]] AlVal xa_ref_hy_push_spec(auto texpr, auto env, auto tn, auto stk) {
  const auto u = al_head(xa_ref_unwrap_opt(texpr, int64_t{0}));
  if (al_equal(xa_ref_spec_kind(u, tn, al_tail(env)), int64_t{2})) {
    return xa_air_l_cw_tself_seq_all(
      al_tail(al_tail(u)),
      xa_ref_hy_env_put(xa_ref_low(al_nth(int64_t{1}, u)), env),
      stk
    );
  } else if (al_truthy(xa_rec_type_p(u))) {
    return xa_ref_hy_push_leaves(xa_ref_rec_leaves(al_list(u), nullptr), env, tn, stk);
  } else if ((!(al_is_null(xa_ref_recal_name(u, env, tn)))) ||
    (!(al_is_null(xa_ref_ctral_name(u, env, tn))))) {
    return xa_ref_hy_push_recal(al_list(u), nullptr, env, tn, stk, int64_t{0});
  } else if (!(al_is_null(xa_ref_ctr_elems(u, tn)))) {
    return xa_ref_hy_push_leaves(xa_ref_ctr_elems(u, tn), env, tn, stk);
  } else {
    return stk;
  }
}

/// Lowercased name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)`, in the record alias table the
/// desugaring passes along in `tn` (`xa-rec-refine-target`), or nil; a type parameter of the scope names no alias.
[[nodiscard]] AlVal xa_ref_recal_name(auto u, auto env, auto tn) {
  const auto ratab = xa_sb_get_val(" ?recalias", tn);
  const auto h = [&]() -> AlVal {
    if (al_is_sym(u) && (!al_is_null(u))) {
      return u;
    } else if (al_is_pair(u) &&
      al_truthy(xa_asm_proper_list_p(u)) &&
      al_is_sym(al_head(u)) &&
      (!al_is_null(al_head(u))) &&
      al_is_null(xa_rec_type_p(u))) {
      return al_head(u);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(h) ||
    al_is_null(ratab) ||
    (!(al_is_null(xa_sb_has_p(xa_ref_low(h), al_tail(env))))) ||
    al_is_null(xa_rec_refine_target(u, ratab))) {
    return nullptr;
  } else {
    return xa_ref_low(h);
  }
}

/// Lowercased name of the container alias `u` names (`(type Vs (vec ...))`, chained or nullable, a key of the container
/// alias table the desugaring passes along in `tn`), or nil; a type parameter of the scope names no alias.
[[nodiscard]] AlVal xa_ref_ctral_name(auto u, auto env, auto tn) {
  const auto ctab = xa_sb_get_val(" ?ctralias", tn);
  if (al_is_null(ctab) ||
    al_is_null(al_is_sym(u)) ||
    al_is_null(u) ||
    (!(al_is_null(xa_sb_has_p(xa_ref_low(u), al_tail(env))))) ||
    al_is_null(xa_sb_get_val(xa_ref_low(u), ctab))) {
    return nullptr;
  } else {
    return xa_ref_low(u);
  }
}

/// Pushes the spec code of the record a record alias names or the container a container alias names, as
/// `xa-ref-hy-push-spec` pushes an inline record's or container's: a binder typed with the alias has those specs checked
/// at its own site, so each refined `let`, `bind` or `lambda` in them takes the hygiene and type-parameter checks there
/// (`(let (((a Even) p)) ...)` in an alias's field spec called a parameter `even-p` of the definition whose binder the
/// alias typed, in alien-eval). Nested inline records and container key and element types are read in turn
/// (`xa-ref-type-kids`), so a spec inside `(:v (vec (i64 p ...)))` is walked too, and a record or container alias found
/// there is expanded, each once (`seen`, at most 512 steps).
[[nodiscard]] AlVal xa_ref_hy_push_recal(auto todo, auto seen, auto env, auto tn, auto stk, auto n) {
  if (al_is_null(todo) || (n > int64_t{512})) {
    return stk;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(todo), int64_t{0}));
    const auto nm = xa_ref_recal_name(u, env, tn);
    const auto cn = al_if(al_is_null(nm), [&]() { return xa_ref_ctral_name(u, env, tn); }, [&]() { return nullptr; });
    const auto al = al_if(al_is_null(nm), [&]() { return cn; }, [&]() { return nm; });
    if ((!al_is_null(nm)) && al_is_null(xa_sb_has_p(nm, seen))) {
      return xa_ref_hy_push_recal(
        xa_append_fast(
          xa_ref_rec_leaves(
            al_list(xa_rec_refine_target(u, xa_sb_get_val(" ?recalias", tn))),
            nullptr
          ),
          al_tail(todo)
        ),
        xa_avl_put(nm, true, seen),
        env,
        tn,
        stk,
        (n + int64_t{1})
      );
    } else if ((!al_is_null(cn)) && al_is_null(xa_sb_has_p(cn, seen))) {
      return xa_ref_hy_push_recal(
        al_cons(xa_sb_get_val(cn, xa_sb_get_val(" ?ctralias", tn)), al_tail(todo)),
        xa_avl_put(cn, true, seen),
        env,
        tn,
        stk,
        (n + int64_t{1})
      );
    } else if (!al_is_null(al)) {
      return xa_ref_hy_push_recal(al_tail(todo), seen, env, tn, stk, (n + int64_t{1}));
    } else if (al_equal(xa_ref_spec_kind(u, tn, al_tail(env)), int64_t{2})) {
      return xa_ref_hy_push_recal(
        al_tail(todo),
        seen,
        env,
        tn,
        xa_air_l_cw_tself_seq_all(
          al_tail(al_tail(u)),
          xa_ref_hy_env_put(xa_ref_low(al_nth(int64_t{1}, u)), env),
          stk
        ),
        (n + int64_t{1})
      );
    } else {
      return xa_ref_hy_push_recal(
        xa_append_fast(xa_ref_type_kids(u, tn), al_tail(todo)),
        seen,
        env,
        tn,
        stk,
        (n + int64_t{1})
      );
    }
  }
}

/// `xa-ref-hy-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
[[nodiscard]] AlVal xa_ref_hy_push_leaves(auto ts, auto env, auto tn, auto stk) {
  if (al_is_null(ts)) {
    return stk;
  } else {
    return xa_ref_hy_push_leaves(
      al_tail(ts),
      env,
      tn,
      xa_ref_hy_push_spec(al_head(ts), env, tn, stk)
    );
  }
}

/// Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec
/// predicates (`xa-ref-hy-push-spec`) and each `(x T pred)` predicate slot.
[[nodiscard]] AlVal xa_ref_hy_push_specs(auto ps, auto env, auto tn, auto stk) {
  if (al_is_null(al_is_pair(ps))) {
    return stk;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    return xa_ref_hy_push_specs(
      al_tail(ps),
      env,
      tn,
      xa_air_l_cw_tself_seq_all(
        al_tail(al_tail(al_head(ps))),
        env,
        xa_ref_hy_push_spec(al_nth(int64_t{1}, al_head(ps)), env, tn, stk)
      )
    );
  } else {
    return xa_ref_hy_push_specs(al_tail(ps), env, tn, stk);
  }
}

/// Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field
/// name (the constructor's parameters) and `result` (the accessor's `ensures`), on top of `env`.
[[nodiscard]] AlVal xa_ref_hy_push_fields(auto fs, auto env, auto tn, auto stk) {
  return xa_ref_hy_push_specs(
    fs,
    xa_ref_hy_env_put("result", xa_ref_hy_env_add(fs, env)),
    tn,
    stk
  );
}

/// Pushes the field specs of every `data` variant, each variant under its own field names (`xa-ref-hy-push-fields`).
[[nodiscard]] AlVal xa_ref_hy_push_vars(auto vs, auto env, auto tn, auto stk) {
  if (al_is_null(al_is_pair(vs))) {
    return stk;
  } else if (al_is_pair(al_head(vs))) {
    return xa_ref_hy_push_vars(
      al_tail(vs),
      env,
      tn,
      xa_ref_hy_push_fields(al_tail(al_head(vs)), env, tn, stk)
    );
  } else {
    return xa_ref_hy_push_vars(al_tail(vs), env, tn, stk);
  }
}

/// The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
[[nodiscard]] AlVal xa_ref_tail(auto k, auto x) {
  if (al_equal(k, int64_t{0})) {
    return x;
  } else if (al_is_pair(x)) {
    return xa_ref_tail((k - int64_t{1}), al_tail(x));
  } else {
    return nullptr;
  }
}

/// Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
[[nodiscard]] AlVal xa_ref_hy_push_inits(auto bs, auto env, auto stk) {
  if (al_is_null(al_is_pair(bs))) {
    return stk;
  } else if (al_is_pair(al_head(bs))) {
    return xa_ref_hy_push_inits(
      al_tail(bs),
      env,
      xa_air_l_cw_tself_seq_all(al_tail(al_head(bs)), env, stk)
    );
  } else {
    return xa_ref_hy_push_inits(al_tail(bs), env, stk);
  }
}

/// Pushes each `let*` initializer under the binders before it, then the body under all of them.
[[nodiscard]] AlVal xa_ref_hy_push_seq(auto bs, auto env, auto body, auto stk) {
  if (al_is_null(al_is_pair(bs))) {
    return xa_air_l_cw_tself_seq_all(body, env, stk);
  } else {
    return xa_ref_hy_push_seq(
      al_tail(bs),
      xa_ref_hy_env_add(al_list(al_head(bs)), env),
      body,
      al_if(al_is_pair(al_head(bs)), [&]() { return xa_air_l_cw_tself_seq_all(al_tail(al_head(bs)), env, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer hygiene scope `env`.
[[nodiscard]] AlVal xa_ref_hy_push_pat_slots(auto slots, auto env, auto tn, auto stk) {
  if (al_is_null(slots)) {
    return stk;
  } else {
    const auto s = al_head(slots);
    return xa_ref_hy_push_pat_slots(
      al_tail(slots),
      env,
      tn,
      [&]() -> AlVal {
        if (al_equal(al_head(s), "D")) {
          return al_cons(al_cons(al_nth(int64_t{1}, s), env), stk);
        } else if (al_equal(al_head(s), "T")) {
          return xa_ref_hy_push_spec(al_nth(int64_t{1}, s), env, tn, stk);
        } else {
          return stk;
        }
      }()
    );
  }
}

/// Pushes record default expressions and inline type-pattern specs of `pat` under outer hygiene scope `env`.
[[nodiscard]] AlVal xa_ref_hy_push_pat_code(auto pat, auto env, auto tn, auto stk) {
  if (al_is_null(xa_mpat_pslots_p(pat))) {
    return stk;
  } else {
    return xa_ref_hy_push_pat_slots(xa_mpat_pslots(pat), env, tn, stk);
  }
}

/// Pushes `match` / `recv-match` clauses: pattern default/spec code under `env`, guard and body under the variables
/// the pattern binds, and an `(:after ms)` timeout clause under the outer scope.
[[nodiscard]] AlVal xa_ref_hy_push_cls(auto cls, auto env, auto tn, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else if (al_is_null(al_is_pair(al_head(cls)))) {
    return xa_ref_hy_push_cls(al_tail(cls), env, tn, stk);
  } else if (al_truthy(xa_ref_recv_after_p(al_head(al_head(cls))))) {
    return xa_ref_hy_push_cls(
      al_tail(cls),
      env,
      tn,
      xa_air_l_cw_tself_seq_all(al_head(cls), env, stk)
    );
  } else {
    return xa_ref_hy_push_cls(
      al_tail(cls),
      env,
      tn,
      xa_ref_hy_push_pat_code(
        al_head(al_head(cls)),
        env,
        tn,
        xa_air_l_cw_tself_seq_all(
          al_tail(al_head(cls)),
          al_cons(xa_ref_clause_binds(al_head(al_head(cls)), tn, al_head(env)), al_tail(env)),
          stk
        )
      )
    );
  }
}

/// Peels outer nullable `(? ...)` wrappers off `rawt`, returning `(inner . depth)` tail-recursively.
[[nodiscard]] AlVal xa_ref_unwrap_opt(auto rawt, auto depth) {
  if (al_is_pair(rawt) &&
    al_truthy(xa_asm_proper_list_p(rawt)) &&
    al_equal(xa_list_len(rawt), int64_t{2}) &&
    al_is_sym(al_head(rawt)) &&
    al_equal(xa_ref_low(al_head(rawt)), "?")) {
    return xa_ref_unwrap_opt(al_nth(int64_t{1}, rawt), (depth + int64_t{1}));
  } else {
    return al_cons(rawt, depth);
  }
}

/// Re-applies `depth` nullable `(? ...)` type wrappers around `base` tail-recursively.
[[nodiscard]] AlVal xa_ref_rewrap_opt(auto base, auto depth) {
  if (depth <= int64_t{0}) {
    return base;
  } else {
    return xa_ref_rewrap_opt(al_list(al_sym("?"), base), (depth - int64_t{1}));
  }
}

/// Splits a non-nullable type annotation into `(base-type . predicate-for-target)`, handling a refined alias
/// name, an inline refinement spec, an inline spec stacked on a refined alias, and a container annotation or
/// container alias whose element types are refined (`xa-ref-ctr-type-pred`, `xa-ref-ctr-alias-pred`); nil when
/// unrefined. A name in the scope's generic type parameters `tpset` is that parameter, never a refined or container
/// alias of the same spelling.
[[nodiscard]] AlVal xa_ref_type_pred_base(auto rawt, auto to, auto rtab, auto tnames, auto tpset, auto ctx) {
  if (!(al_is_null(xa_ref_recal_tgt(rawt, xa_sb_get_val(" ?recalias", rtab), tpset)))) {
    return xa_rec_refine_pred(
      rawt,
      to,
      rtab,
      tnames,
      tpset,
      ctx,
      xa_sb_get_val(" ?recalias", rtab)
    );
  } else if (al_is_sym(rawt) && (!al_is_null(rawt))) {
    const auto p = xa_ref_alias_pred_tp(xa_ref_low(rawt), to, rtab, tpset);
    if (!al_is_null(p)) {
      return al_cons(rawt, p);
    } else if (!(al_is_null(xa_sb_has_p(xa_ref_low(rawt), tpset)))) {
      return nullptr;
    } else {
      return xa_ref_ctr_alias_pred(rawt, to, rtab, tnames, tpset, ctx);
    }
  } else if (!(al_is_null(xa_ref_ctr_parts(rawt, tnames)))) {
    return xa_ref_ctr_type_pred(rawt, to, rtab, tnames, tpset, ctx);
  } else {
    const auto kind = xa_ref_spec_kind(rawt, tnames, tpset);
    [[maybe_unused]] const auto _chk = xa_ref_chk_spec(kind, rawt, ctx);
    if (!(al_equal(kind, int64_t{2}))) {
      return nullptr;
    } else {
      const auto base = al_head(rawt);
      const auto inner = xa_ref_bind_pred(
        xa_vecn_conj_list(al_tail(al_tail(rawt))),
        al_nth(int64_t{1}, rawt),
        to
      );
      const auto outer = al_if(al_is_sym(base), [&]() { return xa_ref_alias_pred_tp(xa_ref_low(base), to, rtab, tpset); }, [&]() { return nullptr; });
      return al_cons(base, xa_ref_conj(outer, inner));
    }
  }
}

/// Splits a type annotation into `(base-type . predicate-for-target)`, including nullable `(? T)` wrappers
/// whose predicate is guarded by `(if (null to) t <pred>)`; nil when unrefined.
[[nodiscard]] AlVal xa_ref_type_pred(auto rawt, auto to, auto rtab, auto tnames, auto tpset, auto ctx) {
  const auto uw = xa_ref_unwrap_opt(rawt, int64_t{0});
  const auto r = xa_ref_type_pred_base(al_head(uw), to, rtab, tnames, tpset, ctx);
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_tail(uw) > int64_t{0}) {
    return al_cons(xa_ref_rewrap_opt(al_head(r), al_tail(uw)), al_list(al_sym("if"), al_list(al_sym("null"), to), true, al_tail(r)));
  } else {
    return r;
  }
}

/// Rewrites one `(x T)` / `(x T pred)` binder spec so a refined type contributes its predicate to the inline
/// refinement slot; every other shape is kept verbatim for the existing parameter validation.
[[nodiscard]] AlVal xa_ref_rw_binder(auto p, auto rtab, auto tnames, auto tpset, auto ctx) {
  if (al_is_null(al_is_pair(p)) ||
    al_is_null(xa_asm_proper_list_p(p)) ||
    al_is_null(al_is_sym(al_head(p))) ||
    al_is_null(al_is_pair(al_tail(p))) ||
    (xa_list_len(p) > int64_t{3}) ||
    al_truthy(xa_nt_ntu_p(al_nth(int64_t{1}, p))) ||
    al_truthy(xa_nt_ntb_p(al_nth(int64_t{1}, p)))) {
    return p;
  } else {
    const auto nm = al_head(p);
    const auto old = al_if(al_is_pair(al_tail(al_tail(p))), [&]() { return al_nth(int64_t{2}, p); }, [&]() { return nullptr; });
    const auto ntb = xa_nt_marker_p(al_nth(int64_t{1}, p));
    const auto r = xa_ref_type_pred(
      al_if(al_truthy(ntb), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{1}, p)); }, [&]() { return al_nth(int64_t{1}, p); }),
      nm,
      rtab,
      tnames,
      tpset,
      ctx
    );
    if (al_is_null(r)) {
      return p;
    } else if (al_truthy(ntb)) {
      return al_list(nm, al_list(al_sym("__xa_ntbase"), al_head(r)), xa_ref_conj(al_tail(r), old));
    } else {
      return al_list(nm, al_head(r), xa_ref_conj(al_tail(r), old));
    }
  }
}

/// Rewrites every parameter or field spec of a list, keeping an improper tail or `&rest` marker verbatim.
[[nodiscard]] AlVal xa_ref_rw_binders(auto ps, auto rtab, auto tnames, auto tpset, auto ctx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    return xa_rev_prepend(acc, ps);
  } else {
    return xa_ref_rw_binders(
      al_tail(ps),
      rtab,
      tnames,
      tpset,
      ctx,
      al_cons(xa_ref_rw_binder(al_head(ps), rtab, tnames, tpset, ctx), acc)
    );
  }
}

/// Rewrites a `->` return annotation so a refined return type (including nullable `(? Port)` and a container alias)
/// becomes the `(T pred)` refinement the contract lowering already turns into an `ensures` over `result`; a generic
/// type parameter of `tpset` stays as written. A two-element `(T p0)` over a refined `T` conjoins `T`'s predicate only
/// when `p0` can be a predicate (`xa-ref-ret-pred-form-p`).
[[nodiscard]] AlVal xa_ref_rw_ret(auto rawret, auto rtab, auto tnames, auto tpset, auto ctx) {
  if (al_truthy(xa_nt_ntu_p(rawret)) || al_truthy(xa_nt_ntb_p(rawret))) {
    return rawret;
  } else if (al_is_sym(rawret) && (!al_is_null(rawret))) {
    const auto p = al_or(
      xa_ref_alias_pred_tp(xa_ref_low(rawret), al_sym("result"), rtab, tpset),
      [&]() -> AlVal {
        return al_or(
          al_tail(xa_rec_refine_pred(
            rawret,
            al_sym("result"),
            rtab,
            tnames,
            tpset,
            ctx,
            xa_sb_get_val(" ?recalias", rtab)
          )),
          [&]() -> AlVal {
            return al_if((!(al_is_null(xa_sb_has_p(xa_ref_low(rawret), tpset)))), [&]() { return nullptr; }, [&]() { return al_tail(xa_ref_ctr_alias_pred(rawret, al_sym("result"), rtab, tnames, tpset, ctx)); });
          }
        );
      }
    );
    if (al_is_null(p)) {
      return rawret;
    } else {
      return al_list(rawret, p);
    }
  } else if (al_is_pair(rawret) &&
    al_truthy(xa_asm_proper_list_p(rawret)) &&
    al_equal(xa_list_len(rawret), int64_t{2}) &&
    al_truthy(xa_ref_ret_pred_form_p(al_nth(int64_t{1}, rawret), tnames, tpset))) {
    const auto r = xa_ref_type_pred(al_head(rawret), al_sym("result"), rtab, tnames, tpset, ctx);
    if (al_is_null(r)) {
      return xa_ref_rw_ret_spec(rawret, rtab, tnames, tpset, ctx);
    } else {
      return al_list(al_head(r), xa_ref_conj(al_tail(r), al_nth(int64_t{1}, rawret)));
    }
  } else {
    return xa_ref_rw_ret_spec(rawret, rtab, tnames, tpset, ctx);
  }
}

/// True when the second element `p0` of a two-element `(T p0)` return can be its predicate: a call form, or the bare
/// symbol `result` unless a 0-arity type or a type parameter of that name hides it, exactly what alien-eval's
/// `xae-split-ret-refinement-tp` accepts (a parameterized `(Result a e)`, as `lib/result.aln` declares, stands as no
/// type argument, so it hides nothing). Any other atom, and a quoted datum `'foo` (a singleton type, never a
/// predicate), leaves `(Port i64)`, `(Port "hello")`, `(Port x)` or `(Port 'foo)` the type application it spells,
/// which the type checks reject; conjoined, `(and pred i64)` passed as a predicate, so the ill-formed type compiled
/// and ran at every tier while alien-eval, alien-verify and alien-lean refused it.
[[nodiscard]] AlVal xa_ref_ret_pred_form_p(auto p0, auto tnames, auto tpset) {
  return ((al_is_pair(p0) && al_is_null(xa_sym_type_quote_p(p0))) ||
    (al_is_sym(p0) &&
      (!al_is_null(p0)) &&
      al_equal(xa_ref_low(p0), "result") &&
      al_is_null(xa_sb_has_p("result", tpset)) &&
      (!(al_equal(xa_sb_get_val("result", tnames), int64_t{0})))));
}

/// Return-position half of `xa-ref-type-pred`: rewrites an inline refinement spec in a `->` annotation.
[[nodiscard]] AlVal xa_ref_rw_ret_spec(auto rawret, auto rtab, auto tnames, auto tpset, auto ctx) {
  const auto r = xa_ref_type_pred(rawret, al_sym("result"), rtab, tnames, tpset, ctx);
  if (al_is_null(r)) {
    return rawret;
  } else {
    return al_list(al_head(r), al_tail(r));
  }
}

/// Rewrites each slot of a `-> (values T0 T1 ...)` return type into `(base-values . ensures-forms)`, binding
/// slot `idx` to `result` / `__xa_cr<idx>` to match `xa-contract-result-names`.
[[nodiscard]] AlVal xa_ref_rw_values_slots(auto slots, auto idx, auto rtab, auto tnames, auto tpset, auto ctx, auto bacc, auto eacc) {
  if (al_is_null(al_is_pair(slots))) {
    return al_cons(al_cons(al_sym("values"), al_reverse(bacc)), al_reverse(eacc));
  } else {
    const auto rsym = al_if(al_equal(idx, int64_t{0}), [&]() { return al_sym("result"); }, [&]() { return al_sym(al_cat("__xa_cr", al_str(idx))); });
    const auto r = xa_ref_type_pred(al_head(slots), rsym, rtab, tnames, tpset, ctx);
    if (al_is_null(r)) {
      return xa_ref_rw_values_slots(
        al_tail(slots),
        (idx + int64_t{1}),
        rtab,
        tnames,
        tpset,
        ctx,
        al_cons(al_head(slots), bacc),
        eacc
      );
    } else {
      return xa_ref_rw_values_slots(
        al_tail(slots),
        (idx + int64_t{1}),
        rtab,
        tnames,
        tpset,
        ctx,
        al_cons(al_head(r), bacc),
        al_cons(al_list(al_sym("ensures"), al_tail(r)), eacc)
      );
    }
  }
}

/// True when `rawret` is a multi-value `(values T0 ...)` return annotation.
[[nodiscard]] AlVal xa_ref_values_ret_p(auto rawret) {
  return al_and(
    al_is_pair(rawret),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(rawret),
        [&]() -> AlVal {
          return ((xa_list_len(rawret) >= int64_t{2}) &&
            al_is_sym(al_head(rawret)) &&
            al_equal(xa_ref_low(al_head(rawret)), "values"));
        }
      );
    }
  );
}

/// Rewrites one `def` / `def-` / `defun` / `defun-local`: parameter refinements and the return refinement
/// (including `(? Port)` and multi-value `(values Port ...)` slots), leaving capabilities intact, and wraps the body's
/// writes into refined containers with their element checks (`xa-ref-wr-body`). Its generic type parameters are never
/// aliases.
[[nodiscard]] AlVal xa_ref_rw_def(auto f, auto rtab, auto tnames) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto tps = al_if(al_is_pair(hdr), [&]() { return al_nth(int64_t{2}, xa_parse_fn_hdr(hdr, "Function error")); }, [&]() { return nullptr; });
  const auto tpset = xa_str_list_to_avl(tps, nullptr);
  const auto ctx = al_cat(xa_ref_low(al_head(f)), al_cat(" ", al_str(xa_def_hdr_name(hdr))));
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  [[maybe_unused]] const auto _hy = xa_ref_hy_chk_def(al_nth(int64_t{2}, f), sig, rtab, tnames, tpset, ctx);
  const auto nps = xa_ref_rw_binders(al_nth(int64_t{2}, f), rtab, tnames, tpset, ctx, nullptr);
  const auto hasret = al_nth(int64_t{0}, sig);
  const auto rawret = al_if(al_truthy(hasret), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return nullptr; });
  const auto isvals = al_and(hasret, [&]() -> AlVal { return xa_ref_values_ret_p(rawret); });
  const auto vr = [&]() -> AlVal {
    if (al_truthy(isvals)) {
      return xa_ref_rw_values_slots(
        al_tail(rawret),
        int64_t{0},
        rtab,
        tnames,
        tpset,
        ctx,
        nullptr,
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto nret = [&]() -> AlVal {
    if (al_truthy(isvals)) {
      return al_head(vr);
    } else if (al_truthy(hasret)) {
      return xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx);
    } else {
      return nullptr;
    }
  }();
  const auto wbody = xa_ref_wr_body(al_nth(int64_t{4}, sig), al_nth(int64_t{2}, f), rtab, tnames, tpset, ctx);
  const auto body = al_if((al_truthy(isvals) && (!al_is_null(al_tail(vr)))), [&]() { return xa_append_fast(al_tail(vr), wbody); }, [&]() { return wbody; });
  const auto withcap = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(al_nth(int64_t{3}, sig), body); }, [&]() { return body; });
  const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
  return al_cons(al_head(f), al_cons(hdr, al_cons(nps, nrest)));
}

/// Auto-promotes bare-symbol field specs naming a 0-arity declared type, in-scope value type parameter, or
/// nullary builtin value type before refinement hygiene and binder rewriting, preserving improper tails verbatim.
[[nodiscard]] AlVal xa_ref_promote_fields(auto fs, auto tnames, auto tpset, auto acc) {
  if (al_is_null(fs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fs)) {
    return xa_rev_prepend(acc, fs);
  } else {
    const auto sp = al_head(fs);
    const auto bare = (al_is_sym(sp) && (!al_is_null(sp)) && (!(al_eq(sp, true))));
    if (al_is_null(bare)) {
      return xa_ref_promote_fields(al_tail(fs), tnames, tpset, al_cons(sp, acc));
    } else {
      const auto fnm = xa_ref_low(sp);
      const auto ar = xa_sb_get_val(fnm, tnames);
      const auto prom = [&]() -> AlVal {
        if (al_is_int(ar)) {
          return al_equal(ar, int64_t{0});
        } else if ((!(al_is_null(xa_sb_has_p(fnm, tpset)))) &&
          (al_len(fnm) > int64_t{0}) &&
          (!(al_equal(al_at_c<0>(fnm), int64_t{33})))) {
          return true;
        } else {
          return xa_mac_promotable_builtin_p(fnm);
        }
      }();
      return xa_ref_promote_fields(
        al_tail(fs),
        tnames,
        tpset,
        al_cons(al_if(al_truthy(prom), [&]() { return al_list(al_sym(fnm), sp); }, [&]() { return sp; }), acc)
      );
    }
  }
}

/// Rewrites a `struct` / `defstruct` declaration's field specs, giving every refined field the third-element
/// predicate the generated constructor, updater and accessor read. The old grouped field list
/// `(defstruct Rec ((len i64) (name Str)))` is spliced into one spec per field first, as module expansion does, so
/// its refined fields are neither skipped nor left unchecked for hygiene.
[[nodiscard]] AlVal xa_ref_rw_struct(auto f, auto rtab, auto tnames) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto tpset = xa_ref_hdr_tpset(hdr);
  const auto ctx = al_cat("struct ", al_nth(int64_t{0}, xa_parse_type_hdr(hdr, "Struct error")));
  const auto fs0 = al_if(al_truthy(xa_ref_struct_grouped_p(f, tnames, tpset)), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_tail(al_tail(f)); });
  const auto fs = xa_ref_promote_fields(fs0, tnames, tpset, nullptr);
  [[maybe_unused]] const auto _hy = xa_ref_hy_chk_fields(fs, rtab, tnames, tpset, ctx);
  return al_cons(al_head(f), al_cons(hdr, xa_ref_rw_binders(fs, rtab, tnames, tpset, ctx, nullptr)));
}

/// True for the grouped field-list syntax, decided exactly as `xa-mac-struct-fields-in-with` unwraps it, with the
/// unit's declared type names standing in for the struct table: one field element that is not itself a field spec.
[[nodiscard]] AlVal xa_ref_struct_grouped_p(auto f, auto tnames, auto tpset) {
  const auto r2 = al_tail(al_tail(f));
  return al_and(
    al_is_pair(r2),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(r2)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_head(r2)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto f0 = al_head(r2);
                return al_is_null(al_and(
                  al_is_sym(al_head(f0)),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(f0)),
                      [&]() -> AlVal {
                        return al_and(
                          xa_ref_field_tail_ok_p(al_tail(al_tail(f0))),
                          [&]() -> AlVal {
                            return xa_ref_field_texpr_p(al_nth(int64_t{1}, f0), tnames, tpset);
                          }
                        );
                      }
                    );
                  }
                ));
              }();
            }
          );
        }
      );
    }
  );
}

/// `xa-mac-field-texpr-p-in` over the unit's declared type names: a type expression, a symbol-headed list, a
/// qualified name or a declared type name.
[[nodiscard]] AlVal xa_ref_field_texpr_p(auto texpr, auto tnames, auto tpset) {
  if (al_truthy(xa_is_type_expr_loop(
    al_list(al_cons(texpr, nullptr)),
    nullptr,
    nullptr,
    tpset,
    nullptr,
    true
  ))) {
    return true;
  } else if (al_is_pair(texpr) && al_truthy(xa_asm_proper_list_p(texpr)) && al_is_sym(al_head(texpr))) {
    return true;
  } else if (al_is_sym(texpr)) {
    const auto nm = xa_ref_low(texpr);
    return ((al_string_find(nm, "/", int64_t{0}) >= int64_t{0}) ||
      (!(al_is_null(xa_sb_has_p(nm, tnames)))));
  } else {
    return nullptr;
  }
}

/// Rewrites one ADT variant's field specs; a bare variant symbol and an improper variant tail pass through.
[[nodiscard]] AlVal xa_ref_rw_variant(auto v, auto rtab, auto tnames, auto tpset, auto ctx) {
  if (al_is_null(al_is_pair(v))) {
    return v;
  } else {
    const auto fs = xa_ref_promote_fields(al_tail(v), tnames, tpset, nullptr);
    [[maybe_unused]] const auto _hy = xa_ref_hy_chk_fields(fs, rtab, tnames, tpset, ctx);
    return al_cons(al_head(v), xa_ref_rw_binders(fs, rtab, tnames, tpset, ctx, nullptr));
  }
}

/// Rewrites every variant of a `data` declaration.
[[nodiscard]] AlVal xa_ref_rw_vars(auto vs, auto rtab, auto tnames, auto tpset, auto ctx, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(vs))) {
    return xa_rev_prepend(acc, vs);
  } else {
    return xa_ref_rw_vars(
      al_tail(vs),
      rtab,
      tnames,
      tpset,
      ctx,
      al_cons(xa_ref_rw_variant(al_head(vs), rtab, tnames, tpset, ctx), acc)
    );
  }
}

/// Rewrites a `data` declaration's variant field specs so ADT constructors inherit their field invariants.
[[nodiscard]] AlVal xa_ref_rw_data(auto f, auto rtab, auto tnames) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto tpset = xa_ref_hdr_tpset(hdr);
  const auto ctx = al_cat("data ", al_nth(int64_t{0}, xa_parse_type_hdr(hdr, "Data error")));
  return al_cons(al_head(f), al_cons(hdr, xa_ref_rw_vars(al_tail(al_tail(f)), rtab, tnames, tpset, ctx, nullptr)));
}

/// Replaces a refined `(type Name (Base b pred ...))` declaration with the plain `(type Name Base)` alias the
/// existing expander validates and expands; the predicate lives on in the refinement table. A record-valued alias
/// keeps its record with inline field refinements stripped (`xa-rec-strip-ref`); the record alias table holds them.
[[nodiscard]] AlVal xa_ref_rw_type_form(auto f, auto tnames) {
  if (al_is_null(xa_asm_proper_list_p(f)) || (!(al_equal(xa_list_len(f), int64_t{3})))) {
    return f;
  } else {
    const auto hdr = al_nth(int64_t{1}, f);
    const auto tgt = al_nth(int64_t{2}, f);
    const auto tpset = xa_ref_hdr_tpset(hdr);
    const auto kind = xa_ref_spec_kind(tgt, tnames, tpset);
    if (al_equal(kind, int64_t{2})) {
      return al_list(al_head(f), hdr, al_head(tgt));
    } else if (al_truthy(xa_rec_type_p(tgt)) || (!(al_is_null(xa_ref_ctr_parts(tgt, tnames))))) {
      return al_list(al_head(f), hdr, xa_rec_strip_ref(tgt, tnames, tpset));
    } else {
      return f;
    }
  }
}

/// Builds the always-on parameter check a refined `lambda` binder lowers to. A lambda already validates its
/// declared parameter types at run time, so its refinement is checked the same way rather than being skipped.
[[nodiscard]] AlVal xa_ref_lam_guard(auto nm, auto pred) {
  return al_list(
    al_sym("if"),
    pred,
    nullptr,
    al_list(
      al_sym("__xa_b_error"),
      al_cat("Type error: lambda parameter ", al_cat(al_str(nm), " failed refinement check"))
    )
  );
}

/// Collects the guard statements of a refined lambda parameter list and the de-refined parameter list itself,
/// returning `(params . guards)`. `tps` are the generic type parameters enclosing the lambda. The reserved element
/// binder of a generated element-check lambda is kept as is: its predicate is the lambda's whole body already.
[[nodiscard]] AlVal xa_ref_lam_params(auto ps, auto rtab, auto tnames, auto tps, auto pacc, auto gacc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(pacc), al_reverse(gacc));
  } else if (al_is_null(al_is_pair(ps))) {
    return al_cons(xa_rev_prepend(pacc, ps), al_reverse(gacc));
  } else if (al_is_pair(al_head(ps)) && al_eq(al_head(al_head(ps)), xa_ref_el_var())) {
    return xa_ref_lam_params(al_tail(ps), rtab, tnames, tps, al_cons(al_head(ps), pacc), gacc);
  } else {
    const auto p = al_head(ps);
    const auto np = xa_ref_rw_binder(p, rtab, tnames, tps, "lambda");
    if (al_is_null(al_is_pair(np)) ||
      al_is_null(al_is_pair(al_tail(np))) ||
      al_is_null(al_is_pair(al_tail(al_tail(np))))) {
      return xa_ref_lam_params(al_tail(ps), rtab, tnames, tps, al_cons(p, pacc), gacc);
    } else {
      return xa_ref_lam_params(
        al_tail(ps),
        rtab,
        tnames,
        tps,
        al_cons(al_list(al_head(np), al_nth(int64_t{1}, np)), pacc),
        al_cons(xa_ref_lam_guard(al_head(np), al_nth(int64_t{2}, np)), gacc)
      );
    }
  }
}

/// True for a plausible `lambda` parameter list: every entry is a bare symbol or a `(name T [pred])` spec. It
/// keeps a `case` clause keyed on the bare symbol `lambda` from being rewritten as a lambda form.
[[nodiscard]] AlVal xa_ref_lam_plist_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xa_ref_lam_plist_p(al_tail(ps));
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_asm_proper_list_p(al_head(ps))) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps)))) &&
    al_is_pair(al_tail(al_head(ps))) &&
    (xa_list_len(al_head(ps)) <= int64_t{3})) {
    return xa_ref_lam_plist_p(al_tail(ps));
  } else {
    return nullptr;
  }
}

/// True when `x` is a `lambda` form whose parameter list may carry a refined binder. A null parameter list
/// counts: `(lambda () -> Port 0)` carries no refined binder but still declares a refined RETURN, and
/// rejecting the form here left that return unenforced.
[[nodiscard]] AlVal xa_ref_lam_form_p(auto x) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(x)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_ref_low(al_head(x)), "lambda"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(x)),
                [&]() -> AlVal {
                  return al_or(
                    al_is_null(al_nth(int64_t{1}, x)),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_nth(int64_t{1}, x)),
                        [&]() -> AlVal {
                          return xa_ref_lam_plist_p(al_nth(int64_t{1}, x));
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

/// Wraps a refined `lambda` return in its always-on check, mirroring how a lambda already validates its
/// declared return type at run time.
[[nodiscard]] AlVal xa_ref_lam_ret_guard(auto body, auto pred) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("__xa_lrr"), xa_mac_mk_progn(body))),
    al_list(
      al_sym("if"),
      pred,
      al_sym("__xa_lrr"),
      al_list(al_sym("__xa_b_error"), "Type error: lambda return failed refinement check")
    )
  );
}

/// Base type and predicate of a `lambda` return annotation. Besides the inline spec `xa-ref-type-pred`
/// reads, it accepts the two-element `(T pred)` form a `def` return already accepts (`T` a refined alias, a
/// container alias or a refined container), so `-> (Port (>= result 80))` enforces the alias range and the inline
/// bound together instead of dropping both. The inline predicate names its value `result`, exactly as on a `def`, and
/// must be predicate-shaped (`xa-ref-ret-pred-form-p`): `-> (Port "hello")` stays the ill-formed type it spells.
[[nodiscard]] AlVal xa_ref_lam_ret_pred(auto rawret, auto rtab, auto tnames, auto tps) {
  const auto r = xa_ref_type_pred(rawret, al_sym("__xa_lrr"), rtab, tnames, tps, "lambda");
  if (!al_is_null(r)) {
    return r;
  } else if (al_is_null(al_and(
    al_is_pair(rawret),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(rawret),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_list_len(rawret), int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(rawret))),
                [&]() -> AlVal {
                  return xa_ref_ret_pred_form_p(al_nth(int64_t{1}, rawret), tnames, tps);
                }
              );
            }
          );
        }
      );
    }
  ))) {
    return nullptr;
  } else {
    const auto r2 = xa_ref_type_pred(al_head(rawret), al_sym("__xa_lrr"), rtab, tnames, tps, "lambda");
    if (al_is_null(r2)) {
      return nullptr;
    } else {
      return al_cons(al_head(r2), xa_ref_conj(
        al_tail(r2),
        xa_ref_bind_pred(al_nth(int64_t{1}, rawret), al_sym("result"), al_sym("__xa_lrr"))
      ));
    }
  }
}

/// Rewrites one `lambda`: strips refinements off its parameters and its return type and attaches their run-time
/// checks, leaving the capability annotation in place.
[[nodiscard]] AlVal xa_ref_rw_lam(auto x, auto rtab, auto tnames, auto tps) {
  const auto r = xa_ref_lam_params(al_nth(int64_t{1}, x), rtab, tnames, tps, nullptr, nullptr);
  const auto gs = al_tail(r);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(x)));
  const auto rr = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return xa_ref_lam_ret_pred(al_nth(int64_t{1}, sig), rtab, tnames, tps); }, [&]() { return nullptr; });
  if (al_is_null(gs) && al_is_null(rr)) {
    return x;
  } else {
    const auto body0 = al_if(al_is_null(rr), [&]() { return al_nth(int64_t{4}, sig); }, [&]() { return al_list(xa_ref_lam_ret_guard(al_nth(int64_t{4}, sig), al_tail(rr))); });
    const auto body = xa_append_fast(gs, body0);
    const auto withcap = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(al_nth(int64_t{3}, sig), body); }, [&]() { return body; });
    const auto rett = al_if(al_is_null(rr), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return al_head(rr); });
    const auto tail = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return al_cons(al_sym("->"), al_cons(rett, withcap)); }, [&]() { return withcap; });
    return al_cons(al_head(x), al_cons(al_head(r), tail));
  }
}

/// Builds one contract-assertion marker for a refined `let`/`let*`/`bind` binder, lowered to an `if`/`__xa_contract_fail`
/// check under `--check-contracts` and erased to `nil` otherwise.
[[nodiscard]] AlVal xa_ref_mk_assert(auto pred, auto who, auto nm) {
  return al_list(
    al_sym("__xa_contract_assert"),
    pred,
    al_cat("Contract violation: ", al_cat(who, al_cat(" binder ", al_cat(al_str(nm), " failed refinement check"))))
  );
}

/// Rewrites one parallel `let`/`par-let` binding list, checking each refined binding inside its own initializer
/// expression `(let (((nm Base) init)) (__xa_contract_assert ...) nm)` so parallel sibling bindings cannot
/// capture top-level function calls in the refinement predicate. Returns `(rewritten-bnds . changed-p)`.
[[nodiscard]] AlVal xa_ref_rw_let_bnds(auto bnds, auto who, auto rtab, auto tnames, auto tps, auto bacc, auto chg) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_cons(al_reverse(bacc), chg);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_truthy(xa_asm_proper_list_p(b)) &&
      al_equal(xa_list_len(b), int64_t{2}) &&
      al_is_pair(al_head(b)) &&
      al_truthy(xa_asm_proper_list_p(al_head(b))) &&
      al_equal(xa_list_len(al_head(b)), int64_t{2}) &&
      al_is_sym(al_head(al_head(b))) &&
      (!al_is_null(al_head(al_head(b))))) {
      const auto nm = al_head(al_head(b));
      const auto r = xa_ref_type_pred(al_nth(int64_t{1}, al_head(b)), nm, rtab, tnames, tps, who);
      if (al_is_null(r)) {
        return xa_ref_rw_let_bnds(al_tail(bnds), who, rtab, tnames, tps, al_cons(b, bacc), chg);
      } else {
        const auto wrapped = al_list(
          al_sym("let"),
          al_list(al_list(al_list(nm, al_head(r)), al_nth(int64_t{1}, b))),
          xa_ref_mk_assert(al_tail(r), who, nm),
          nm
        );
        return xa_ref_rw_let_bnds(
          al_tail(bnds),
          who,
          rtab,
          tnames,
          tps,
          al_cons(al_list(al_list(nm, al_head(r)), wrapped), bacc),
          true
        );
      }
    } else {
      return xa_ref_rw_let_bnds(al_tail(bnds), who, rtab, tnames, tps, al_cons(b, bacc), chg);
    }
  }
}

/// Wraps sequential `let*` bindings from right to left so each refined binder's assertion runs immediately after
/// its own binding, before any subsequent initializer can read it.
[[nodiscard]] AlVal xa_ref_fold_letstar(auto rbnds, auto body, auto rtab, auto tnames, auto tps) {
  if (al_is_null(rbnds)) {
    return body;
  } else {
    const auto b = al_head(rbnds);
    const auto g = [&]() -> AlVal {
      if (al_is_pair(b) &&
        al_truthy(xa_asm_proper_list_p(b)) &&
        al_equal(xa_list_len(b), int64_t{2}) &&
        al_is_pair(al_head(b)) &&
        al_truthy(xa_asm_proper_list_p(al_head(b))) &&
        al_equal(xa_list_len(al_head(b)), int64_t{2}) &&
        al_is_sym(al_head(al_head(b))) &&
        (!al_is_null(al_head(al_head(b))))) {
        const auto nm = al_head(al_head(b));
        const auto r = xa_ref_type_pred(al_nth(int64_t{1}, al_head(b)), nm, rtab, tnames, tps, "let*");
        if (al_is_null(r)) {
          return nullptr;
        } else {
          return al_cons(al_list(al_list(nm, al_head(r)), al_nth(int64_t{1}, b)), xa_ref_mk_assert(al_tail(r), "let*", nm));
        }
      } else {
        return nullptr;
      }
    }();
    const auto nb = al_if(al_is_null(g), [&]() { return b; }, [&]() { return al_head(g); });
    const auto nbody = al_if(al_is_null(g), [&]() { return al_list(al_cons(al_sym("let"), al_cons(al_list(nb), body))); }, [&]() { return al_list(al_cons(al_sym("let"), al_cons(al_list(nb), al_cons(al_tail(g), body)))); });
    return xa_ref_fold_letstar(al_tail(rbnds), nbody, rtab, tnames, tps);
  }
}

/// Rewrites a `let`, `let*`, or `par-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
[[nodiscard]] AlVal xa_ref_rw_let_form(auto node, auto hn, auto rtab, auto tnames, auto tps) {
  if (al_is_null(xa_asm_proper_list_p(node)) ||
    (xa_list_len(node) < int64_t{3}) ||
    al_is_null(al_is_pair(al_nth(int64_t{1}, node))) ||
    al_is_null(xa_asm_proper_list_p(al_nth(int64_t{1}, node)))) {
    return node;
  } else {
    const auto r = xa_ref_rw_let_bnds(al_nth(int64_t{1}, node), hn, rtab, tnames, tps, nullptr, nullptr);
    if (al_is_null(al_tail(r))) {
      return node;
    } else if (al_equal(hn, "let*")) {
      return al_head(xa_ref_fold_letstar(
        al_reverse(al_nth(int64_t{1}, node)),
        al_tail(al_tail(node)),
        rtab,
        tnames,
        tps
      ));
    } else {
      return al_cons(al_head(node), al_cons(al_head(r), al_tail(al_tail(node))));
    }
  }
}

/// Rewrites a `bind`/`mv-let` binder list, returning `(rewritten-vars . guards)`.
[[nodiscard]] AlVal xa_ref_rw_bind_vars(auto vars, auto who, auto rtab, auto tnames, auto tps, auto vacc, auto gacc) {
  if (al_is_null(al_is_pair(vars))) {
    return al_cons(al_reverse(vacc), al_reverse(gacc));
  } else {
    const auto v = al_head(vars);
    if (al_is_pair(v) &&
      al_truthy(xa_asm_proper_list_p(v)) &&
      al_equal(xa_list_len(v), int64_t{2}) &&
      al_is_sym(al_head(v)) &&
      (!al_is_null(al_head(v)))) {
      const auto nm = al_head(v);
      const auto r = xa_ref_type_pred(al_nth(int64_t{1}, v), nm, rtab, tnames, tps, who);
      if (al_is_null(r)) {
        return xa_ref_rw_bind_vars(al_tail(vars), who, rtab, tnames, tps, al_cons(v, vacc), gacc);
      } else {
        return xa_ref_rw_bind_vars(
          al_tail(vars),
          who,
          rtab,
          tnames,
          tps,
          al_cons(al_list(nm, al_head(r)), vacc),
          al_cons(xa_ref_mk_assert(al_tail(r), who, nm), gacc)
        );
      }
    } else {
      return xa_ref_rw_bind_vars(al_tail(vars), who, rtab, tnames, tps, al_cons(v, vacc), gacc);
    }
  }
}

/// Rewrites a `bind` or `mv-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
[[nodiscard]] AlVal xa_ref_rw_bind_form(auto node, auto hn, auto rtab, auto tnames, auto tps) {
  if (al_is_null(xa_asm_proper_list_p(node)) ||
    (xa_list_len(node) < int64_t{4}) ||
    al_is_null(al_is_pair(al_nth(int64_t{1}, node))) ||
    al_is_null(xa_asm_proper_list_p(al_nth(int64_t{1}, node)))) {
    return node;
  } else {
    const auto r = xa_ref_rw_bind_vars(al_nth(int64_t{1}, node), hn, rtab, tnames, tps, nullptr, nullptr);
    if (al_is_null(al_tail(r))) {
      return node;
    } else {
      return al_cons(al_head(node), al_cons(al_head(r), al_cons(al_nth(int64_t{2}, node), xa_append_fast(al_tail(r), al_tail(al_tail(al_tail(node)))))));
    }
  }
}

/// Rewrites refined `if-some`/`when-some` bindings, guarding each non-nil value immediately before binding so `nil`
/// still short-circuits to `else` and later initializers never see an unvalidated value.
[[nodiscard]] AlVal xa_ref_rw_some_bnds(auto bnds, auto who, auto rtab, auto tnames, auto tps, auto bacc, auto chg) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_cons(al_reverse(bacc), chg);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_truthy(xa_asm_proper_list_p(b)) &&
      al_equal(xa_list_len(b), int64_t{2}) &&
      al_is_pair(al_head(b)) &&
      al_truthy(xa_asm_proper_list_p(al_head(b))) &&
      al_equal(xa_list_len(al_head(b)), int64_t{2}) &&
      al_is_sym(al_head(al_head(b))) &&
      (!al_is_null(al_head(al_head(b))))) {
      const auto nm = al_head(al_head(b));
      const auto r = xa_ref_type_pred(al_nth(int64_t{1}, al_head(b)), nm, rtab, tnames, tps, who);
      if (al_is_null(r)) {
        return xa_ref_rw_some_bnds(al_tail(bnds), who, rtab, tnames, tps, al_cons(b, bacc), chg);
      } else {
        const auto wrapped = al_list(
          al_sym("let"),
          al_list(al_list(al_sym("__xa_sv"), al_nth(int64_t{1}, b))),
          al_list(
            al_sym("if"),
            al_list(al_sym("__xa_b_null"), al_sym("__xa_sv")),
            nullptr,
            al_list(
              al_sym("let"),
              al_list(al_list(al_list(nm, al_head(r)), al_sym("__xa_sv"))),
              xa_ref_mk_assert(al_tail(r), who, nm),
              nm
            )
          )
        );
        return xa_ref_rw_some_bnds(
          al_tail(bnds),
          who,
          rtab,
          tnames,
          tps,
          al_cons(al_list(al_list(nm, al_head(r)), wrapped), bacc),
          true
        );
      }
    } else {
      return xa_ref_rw_some_bnds(al_tail(bnds), who, rtab, tnames, tps, al_cons(b, bacc), chg);
    }
  }
}

/// Rewrites an `if-some` or `when-some` form whose multi-binding list carries refined typed binders, leaving others verbatim.
[[nodiscard]] AlVal xa_ref_rw_some_form(auto node, auto hn, auto rtab, auto tnames, auto tps) {
  if (al_is_null(xa_asm_proper_list_p(node)) ||
    (xa_list_len(node) < int64_t{3}) ||
    al_is_null(al_is_pair(al_nth(int64_t{1}, node))) ||
    al_is_null(xa_asm_proper_list_p(al_nth(int64_t{1}, node))) ||
    al_is_null(al_is_pair(al_head(al_nth(int64_t{1}, node))))) {
    return node;
  } else {
    const auto r = xa_ref_rw_some_bnds(al_nth(int64_t{1}, node), hn, rtab, tnames, tps, nullptr, nullptr);
    if (al_is_null(al_tail(r))) {
      return node;
    } else {
      return al_cons(al_head(node), al_cons(al_head(r), al_tail(al_tail(node))));
    }
  }
}

/// Rewrites a rebuilt node when it is a `lambda` or a refined `let`/`let*`/`par-let`/`if-some`/`when-some`/`bind`/`mv-let`,
/// after its own children are done, so guards this pass synthesizes are never walked again. `tps` are the generic type
/// parameters in scope, which a binder's type names as the parameter, never as a refined alias.
[[nodiscard]] AlVal xa_ref_lam_fix(auto node, auto rtab, auto tnames, auto tps) {
  if (al_truthy(xa_ref_lam_form_p(node))) {
    return xa_ref_rw_lam(node, rtab, tnames, tps);
  } else if (al_is_pair(node) && al_is_sym(al_head(node))) {
    const auto hn = xa_ref_low(al_head(node));
    if (al_truthy(xa_str_in(hn, "let", "let*", "par-let"))) {
      return xa_ref_rw_let_form(node, hn, rtab, tnames, tps);
    } else if (al_truthy(xa_str_in(hn, "if-some", "when-some"))) {
      return xa_ref_rw_some_form(node, hn, rtab, tnames, tps);
    } else if (al_truthy(xa_str_in(hn, "bind", "mv-let"))) {
      return xa_ref_rw_bind_form(node, hn, rtab, tnames, tps);
    } else {
      return node;
    }
  } else {
    return node;
  }
}

/// Explicit-stack post-order walk rewriting every `lambda` and refined `let` / `bind` reachable in an expression tree.
/// Quoted data and vector literals are skipped, and a `quasiquote` form is rebuilt by `xa-ref-qq-eval`, which reaches
/// code only through its holes: walking a template as code grafted the always-on guard onto a constant
/// `` `(lambda ((s Str)) -> i64 7) `` or `#((lambda ...))` and rejected a data literal shaped like a malformed spec. Only
/// an element node (`elem`) is ever read as a form, never a list tail: `(f lambda ((x Port)) x)` with a local `lambda`
/// had its tail rewritten as a lambda. `tps` are the generic type parameters in scope, opened by the declarations around
/// the tree (`xa-ref-lam-decl`), so `(lambda ((y E)) ...)` in `(def (id E) ...)` reads `E` as the parameter: reading it
/// as a refined alias `E` guarded a type variable with `even-p` in every build. No node of the tree opens any.
[[nodiscard]] AlVal xa_ref_lam_eval(auto x, auto rtab, auto tnames, auto tps, auto elem, auto kstk) {
  if (al_is_null(al_is_pair(x))) {
    return xa_ref_lam_cont(x, rtab, tnames, kstk);
  } else if (al_truthy(elem) && al_equal(xa_ref_low2(al_head(x)), "quote")) {
    return xa_ref_lam_cont(x, rtab, tnames, kstk);
  } else if (al_truthy(elem) && al_equal(xa_ref_low2(al_head(x)), "__xa_vec_lit")) {
    return xa_ref_lam_cont(x, rtab, tnames, kstk);
  } else if (al_truthy(elem) && al_truthy(xa_ref_qq_form_p(x))) {
    return xa_ref_qq_eval(
      al_nth(int64_t{1}, x),
      int64_t{0},
      nullptr,
      rtab,
      tnames,
      tps,
      al_cons(al_list(int64_t{4}, al_head(x)), kstk)
    );
  } else {
    return xa_ref_lam_eval(
      al_head(x),
      rtab,
      tnames,
      tps,
      true,
      al_cons(al_list(int64_t{0}, al_tail(x), tps, elem), kstk)
    );
  }
}

/// Rewrites one form in declaration position, a top-level form or a member of a top-level `impl` / `trait` body: a
/// generic definition, `trait`, parameterized `impl` or generic `struct` / `data` opens its type parameters for
/// everything inside it (`xa-ref-scope-tps`), and the members of an `impl` / `trait` body are declarations in turn.
[[nodiscard]] AlVal xa_ref_lam_decl(auto f, auto rtab, auto tnames, auto tps) {
  if (al_is_null(al_is_pair(f))) {
    return f;
  } else {
    const auto ntps = xa_ref_scope_tps(f, tps);
    if (al_truthy(xa_str_in(xa_ref_low2(al_head(f)), "impl", "trait"))) {
      return al_cons(al_head(f), xa_ref_lam_decls(al_tail(f), rtab, tnames, ntps, nullptr));
    } else {
      return xa_ref_lam_eval(f, rtab, tnames, ntps, true, nullptr);
    }
  }
}

/// `xa-ref-lam-decl` over every member of an `impl` / `trait` body, an improper tail kept verbatim.
[[nodiscard]] AlVal xa_ref_lam_decls(auto ms, auto rtab, auto tnames, auto tps, auto acc) {
  if (al_is_pair(ms)) {
    return xa_ref_lam_decls(
      al_tail(ms),
      rtab,
      tnames,
      tps,
      al_cons(xa_ref_lam_decl(al_head(ms), rtab, tnames, tps), acc)
    );
  } else {
    return xa_rev_prepend(acc, ms);
  }
}

/// Template half of `xa-ref-lam-eval`: rebuilds a quasiquote template at nesting depth `qd` (0 directly under the
/// outermost backquote) with every `lambda` it holds as data left exactly as written, re-entering code only at a depth-0
/// `,` / `,@` hole. The depth follows `xa-qq-eval`: a nested backquote deepens the template and a hole at a positive
/// depth only shallows it. `vl` marks the rest of a vector literal's element list, whose elements are each a template
/// but whose tail is never itself a hole or a nested form.
[[nodiscard]] AlVal xa_ref_qq_eval(auto x, auto qd, auto vl, auto rtab, auto tnames, auto tps, auto kstk) {
  if (al_is_null(al_is_pair(x))) {
    return xa_ref_lam_cont(x, rtab, tnames, kstk);
  } else if (al_is_null(vl) && al_truthy(xa_ref_qq_hole_p(x))) {
    if (al_equal(qd, int64_t{0})) {
      return xa_ref_lam_eval(
        al_nth(int64_t{1}, x),
        rtab,
        tnames,
        tps,
        true,
        al_cons(al_list(int64_t{4}, al_head(x)), kstk)
      );
    } else {
      return xa_ref_qq_eval(
        al_nth(int64_t{1}, x),
        (qd - int64_t{1}),
        nullptr,
        rtab,
        tnames,
        tps,
        al_cons(al_list(int64_t{4}, al_head(x)), kstk)
      );
    }
  } else if (al_is_null(vl) && al_truthy(xa_ref_qq_form_p(x))) {
    return xa_ref_qq_eval(
      al_nth(int64_t{1}, x),
      (qd + int64_t{1}),
      nullptr,
      rtab,
      tnames,
      tps,
      al_cons(al_list(int64_t{4}, al_head(x)), kstk)
    );
  } else if (al_is_null(vl) && al_equal(xa_ref_low2(al_head(x)), "__xa_vec_lit")) {
    return xa_ref_qq_eval(
      al_tail(x),
      qd,
      true,
      rtab,
      tnames,
      tps,
      al_cons(al_list(int64_t{3}, al_head(x)), kstk)
    );
  } else {
    return xa_ref_qq_eval(
      al_head(x),
      qd,
      nullptr,
      rtab,
      tnames,
      tps,
      al_cons(al_list(int64_t{2}, al_tail(x), qd, vl, tps), kstk)
    );
  }
}

/// Continuation machine of `xa-ref-lam-eval` and `xa-ref-qq-eval` rebuilding each visited cons cell: frame 0 walks a code
/// cell's tail and frame 1 joins it and, for an element cell, rewrites a completed lambda or typed `let` / `bind`, each
/// carrying the type parameters in scope at its cell and whether it is an element; frame 2 walks a template cell's tail
/// and frame 3 joins a template cell untouched; frame 4 rewraps a hole or a nested backquote around its rebuilt operand.
[[nodiscard]] AlVal xa_ref_lam_cont(auto val, auto rtab, auto tnames, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (al_equal(k, int64_t{0})) {
      return xa_ref_lam_eval(
        al_nth(int64_t{1}, fr),
        rtab,
        tnames,
        al_nth(int64_t{2}, fr),
        nullptr,
        al_cons(al_list(int64_t{1}, val, al_nth(int64_t{2}, fr), al_nth(int64_t{3}, fr)), rem)
      );
    } else if (al_equal(k, int64_t{1})) {
      return xa_ref_lam_cont(
        [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{3}, fr))) {
            return xa_ref_lam_fix(
              al_cons(al_nth(int64_t{1}, fr), val),
              rtab,
              tnames,
              al_nth(int64_t{2}, fr)
            );
          } else {
            return al_cons(al_nth(int64_t{1}, fr), val);
          }
        }(),
        rtab,
        tnames,
        rem
      );
    } else if (al_equal(k, int64_t{2})) {
      return xa_ref_qq_eval(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{3}, fr),
        rtab,
        tnames,
        al_nth(int64_t{4}, fr),
        al_cons(al_list(int64_t{3}, val), rem)
      );
    } else if (al_equal(k, int64_t{3})) {
      return xa_ref_lam_cont(al_cons(al_nth(int64_t{1}, fr), val), rtab, tnames, rem);
    } else {
      return xa_ref_lam_cont(al_list(al_nth(int64_t{1}, fr), val), rtab, tnames, rem);
    }
  }
}

/// Rewrites refined `lambda` binders across every top-level form of the unit, each in declaration position.
[[nodiscard]] AlVal xa_ref_rw_lams(auto forms, auto rtab, auto tnames, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    [[maybe_unused]] const auto _hy = xa_ref_hy_chk_form(al_head(forms), rtab, tnames);
    return xa_ref_rw_lams(
      al_tail(forms),
      rtab,
      tnames,
      al_cons(xa_ref_lam_decl(al_head(forms), rtab, tnames, nullptr), acc)
    );
  }
}

/// True for the definition heads whose signature carries refinable parameters and return types.
[[nodiscard]] AlVal xa_ref_def_head_p(auto hn) {
  return xa_str_in(hn, "def", "def-", "defun", "defun-local");
}

/// True when `ty` could be a refinement spec `(Base b pred ...)` (never false-negative: matches every form for which
/// `xa-ref-spec-kind` returns 1 or 2, while rejecting plain compound types like `(map K V)`, `(pair A B)` and `(fn ...)`).
[[nodiscard]] AlVal xa_ref_spec_maybe_p(auto ty) {
  return al_and(
    al_is_pair(ty),
    [&]() -> AlVal {
      return al_and(
        xa_asm_proper_list_p(ty),
        [&]() -> AlVal {
          return al_and(
            (xa_list_len(ty) >= int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(ty)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(ty))),
                    [&]() -> AlVal {
                      return al_and(
                        [&]() -> AlVal {
                          const auto s = xa_ref_low(al_head(ty));
                          return ((al_len(s) > int64_t{0}) &&
                            (!(al_equal(al_at_c<0>(s), int64_t{33}))) &&
                            al_is_null(xa_ref_param_head_p(s)));
                        }(),
                        [&]() -> AlVal {
                          return xa_ref_preds_shape_p(al_tail(al_tail(ty)));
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

/// Explicit-stack check: true when any type on `stk` may hold an inline refinement spec (directly, inside `values`,
/// `?`, `or`, a record field or a container element, or as the compound type heading a two-element `(T pred)` return,
/// `-> ((i64 q (> q 0)) (> result 0))`). Conservatively returns `t` if the node budget is exceeded.
[[nodiscard]] AlVal xa_ref_ty_refined_loop(auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (n > int64_t{4096}) {
    return true;
  } else {
    const auto ty = al_head(stk);
    const auto rem = al_tail(stk);
    if (!(al_is_pair(ty) && al_truthy(xa_asm_proper_list_p(ty)))) {
      return xa_ref_ty_refined_loop(rem, (n + int64_t{1}));
    } else if (al_truthy(xa_ref_spec_maybe_p(ty))) {
      return true;
    } else if (al_is_sym(al_head(ty)) &&
      al_truthy(xa_str_in(xa_ref_low(al_head(ty)), "values", "or", "?"))) {
      return xa_ref_ty_refined_loop(xa_append_fast(al_tail(ty), rem), (n + int64_t{1}));
    } else if (al_truthy(xa_rec_ref_scan_p(ty)) || al_truthy(xa_ref_ctr_scan_p(ty))) {
      return true;
    } else if (al_is_pair(al_head(ty))) {
      return xa_ref_ty_refined_loop(al_cons(al_head(ty), rem), (n + int64_t{1}));
    } else {
      return xa_ref_ty_refined_loop(rem, (n + int64_t{1}));
    }
  }
}

/// True when raw type `ty` may hold an inline refinement spec at any depth.
[[nodiscard]] AlVal xa_ref_ty_refined_p(auto ty) {
  return al_and(
    al_is_pair(ty),
    [&]() -> AlVal {
      return xa_ref_ty_refined_loop(al_list(ty), int64_t{0});
    }
  );
}

/// True when any binder spec of `ps` nests an inline refinement spec, the shallow signal that makes a unit
/// without refined aliases still need the pass.
[[nodiscard]] AlVal xa_ref_binders_refined_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_truthy(xa_ref_ty_refined_p(al_nth(int64_t{1}, al_head(ps))))) {
    return true;
  } else {
    return xa_ref_binders_refined_p(al_tail(ps));
  }
}

/// True when a `lambda` parameter list carries refinement syntax: a nested inline spec on a binder type or an
/// inline predicate written directly on the binder (`(x Port (> x 1023))`, `(x i64 strict)`).
[[nodiscard]] AlVal xa_ref_lam_binders_need_p(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_asm_proper_list_p(al_head(ps))) &&
    al_equal(xa_list_len(al_head(ps)), int64_t{3}) &&
    al_is_sym(al_head(al_head(ps)))) {
    return true;
  } else if (al_truthy(xa_ref_binders_refined_p(al_list(al_head(ps))))) {
    return true;
  } else {
    return xa_ref_lam_binders_need_p(al_tail(ps));
  }
}

/// Shape view of a `lambda` parameter list for the pre-macro check: an inline predicate written directly on a
/// binder (`(x T pred)`) is dropped so the binder is checked like `(x T)`; the refinement pass rewrites the
/// predicate into the lambda's always-on entry check later. Every other entry, and an improper tail, is kept.
[[nodiscard]] AlVal xa_ref_lam_strip_preds(auto ps) {
  return xa_ref_lam_strip_loop(ps, nullptr);
}

/// Worker of `xa-ref-lam-strip-preds`.
[[nodiscard]] AlVal xa_ref_lam_strip_loop(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(ps))) {
    return xa_rev_prepend(acc, ps);
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xa_asm_proper_list_p(al_head(ps))) &&
    al_equal(xa_list_len(al_head(ps)), int64_t{3}) &&
    al_is_sym(al_head(al_head(ps)))) {
    return xa_ref_lam_strip_loop(
      al_tail(ps),
      al_cons(al_list(al_head(al_head(ps)), al_nth(int64_t{1}, al_head(ps))), acc)
    );
  } else {
    return xa_ref_lam_strip_loop(al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// True when any variant of a `data` form nests an inline refined field spec.
[[nodiscard]] AlVal xa_ref_vars_refined_p(auto vs) {
  if (al_is_null(al_is_pair(vs))) {
    return nullptr;
  } else if (al_is_pair(al_head(vs)) && al_truthy(xa_ref_binders_refined_p(al_tail(al_head(vs))))) {
    return true;
  } else {
    return xa_ref_vars_refined_p(al_tail(vs));
  }
}

/// True when a definition's `->` return annotation nests an inline refinement spec (also on a record field).
[[nodiscard]] AlVal xa_ref_ret_refined_p(auto rest) {
  const auto sig = xa_split_defun_sig(rest);
  return al_and(
    al_nth(int64_t{0}, sig),
    [&]() -> AlVal {
      return xa_ref_ty_refined_p(al_nth(int64_t{1}, sig));
    }
  );
}

/// Shallow scan of the unit's top-level declarations for refinement syntax: a refined alias (or an alias whose
/// container elements are refined), struct, ADT, or a refined parameter or return on a definition.
[[nodiscard]] AlVal xa_ref_needs_top_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_null(al_is_pair(f)) ||
      al_is_null(al_is_sym(al_head(f))) ||
      al_is_null(al_is_pair(al_tail(f)))) {
      return xa_ref_needs_top_p(al_tail(forms));
    } else {
      const auto hn = xa_ref_low(al_head(f));
      if (al_equal(hn, "type") &&
        al_truthy(xa_asm_proper_list_p(f)) &&
        al_equal(xa_list_len(f), int64_t{3}) &&
        al_truthy(xa_ref_ty_refined_p(al_nth(int64_t{2}, f)))) {
        return true;
      } else if (al_truthy(xa_str_in(hn, "struct", "defstruct")) &&
        (al_truthy(xa_ref_binders_refined_p(al_tail(al_tail(f)))) ||
          (al_is_pair(al_tail(al_tail(f))) &&
            al_truthy(xa_ref_binders_refined_p(al_nth(int64_t{2}, f)))))) {
        return true;
      } else if (al_equal(hn, "data") && al_truthy(xa_ref_vars_refined_p(al_tail(al_tail(f))))) {
        return true;
      } else if (al_truthy(xa_ref_def_head_p(hn)) && al_truthy(xa_ref_def_refined_p(f))) {
        return true;
      } else if (al_truthy(xa_str_in(hn, "impl", "trait")) &&
        al_truthy(xa_ref_members_refined_p(al_tail(f)))) {
        return true;
      } else {
        return xa_ref_needs_top_p(al_tail(forms));
      }
    }
  }
}

/// True when a definition form carries an inline refinement on a parameter or on its `->` return.
[[nodiscard]] AlVal xa_ref_def_refined_p(auto f) {
  return al_and(
    al_is_pair(al_tail(f)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(al_tail(f))),
        [&]() -> AlVal {
          return al_or(
            xa_ref_binders_refined_p(al_nth(int64_t{2}, f)),
            [&]() -> AlVal {
              return xa_ref_ret_refined_p(al_tail(al_tail(al_tail(f))));
            }
          );
        }
      );
    }
  );
}

/// True when any definition member of a `trait` or `impl` body, or any required trait method, carries an inline
/// refinement. Only the desugaring turns it into the contract and base type the trait lowering compares, so an `impl`
/// whose unit had no other refinement syntax failed "must return i64" on `-> (i64 r (> r 0))` in every compiled build
/// while alien-eval ran it.
[[nodiscard]] AlVal xa_ref_members_refined_p(auto ms) {
  if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else if (al_is_pair(al_head(ms)) &&
    al_is_sym(al_head(al_head(ms))) &&
    al_truthy(xa_ref_def_head_p(xa_ref_low(al_head(al_head(ms))))) &&
    al_truthy(xa_ref_def_refined_p(al_head(ms)))) {
    return true;
  } else if (al_truthy(xa_ref_req_method_p(al_head(ms))) &&
    (al_truthy(xa_ref_binders_refined_p(al_nth(int64_t{1}, al_head(ms)))) ||
      al_truthy(xa_ref_ty_refined_p(al_nth(int64_t{3}, al_head(ms)))))) {
    return true;
  } else {
    return xa_ref_members_refined_p(al_tail(ms));
  }
}

/// True when string `s` contains an ASCII uppercase letter from index `i` onward.
[[nodiscard]] AlVal xa_ref_has_upper_p(auto s, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(s, i);
    return ((c >= int64_t{65}) && (c <= int64_t{90}));
  }())) {
    return true;
  } else {
    return xa_ref_has_upper_p(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Classifies a form head symbol for `xa-ref-lam-refined-p` without allocating on common lowercase symbols:
/// 1 quote/quasiquote, 2 lambda, 3 let/let*/par-let, 4 bind/mv-let, 5 if-some/when-some, 0 other.
[[nodiscard]] AlVal xa_ref_lam_head_kind(auto c) {
  if (al_is_null(c) || (!al_is_sym(c))) {
    return int64_t{0};
  } else if (al_eq(c, al_sym("quote")) || al_eq(c, al_sym("quasiquote"))) {
    return int64_t{1};
  } else if (al_eq(c, al_sym("lambda"))) {
    return int64_t{2};
  } else if (al_eq(c, al_sym("let")) || al_eq(c, al_sym("let*")) || al_eq(c, al_sym("par-let"))) {
    return int64_t{3};
  } else if (al_eq(c, al_sym("bind")) || al_eq(c, al_sym("mv-let"))) {
    return int64_t{4};
  } else if (al_eq(c, al_sym("if-some")) || al_eq(c, al_sym("when-some"))) {
    return int64_t{5};
  } else {
    const auto s = al_str(c);
    const auto n = al_len(s);
    if ((n >= int64_t{3}) && (n <= int64_t{10}) && al_truthy(xa_ref_has_upper_p(s, int64_t{0}, n))) {
      const auto hs = al_string_downcase(s);
      if (al_truthy(xa_str_in(hs, "quote", "quasiquote"))) {
        return int64_t{1};
      } else if (al_equal(hs, "lambda")) {
        return int64_t{2};
      } else if (al_truthy(xa_str_in(hs, "let", "let*", "par-let"))) {
        return int64_t{3};
      } else if (al_truthy(xa_str_in(hs, "bind", "mv-let"))) {
        return int64_t{4};
      } else if (al_truthy(xa_str_in(hs, "if-some", "when-some"))) {
        return int64_t{5};
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{0};
    }
  }
}

/// Pushes every compound element (and improper pair tail) of list spine `xs` onto `rem`, never treating spine tails
/// as form heads.
[[nodiscard]] AlVal xa_ref_lam_push_spine(auto xs, auto rem) {
  if (al_is_null(xs)) {
    return rem;
  } else if (!al_is_pair(xs)) {
    return rem;
  } else if (al_is_pair(al_head(xs))) {
    return xa_ref_lam_push_spine(al_tail(xs), al_cons(al_head(xs), rem));
  } else {
    return xa_ref_lam_push_spine(al_tail(xs), rem);
  }
}

/// True when some `lambda` or typed `let` / `bind` binder ANYWHERE in the unit carries an inline refinement
/// (`xa-ref-node-refined-p`). A unit whose top level declares no refined alias, struct, ADT or definition can still write
/// one there, and only this deeper worklist scan sees it; without it the pass never ran and the refinement was silently
/// dropped, or rejected as a malformed type. The worklist holds element forms only (`xa-ref-lam-push-spine`): every
/// element of a node is pushed on its own, never a list tail, which `(list quasiquote (lambda ...))` made read as a
/// quasiquote. Quoted data and vector literals are skipped and a `quasiquote` contributes only its holes' code
/// (`xa-ref-qq-code`); heads are classified without allocating (`xa-ref-lam-head-kind`).
[[nodiscard]] AlVal xa_ref_lam_refined_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_ref_lam_refined_p(al_tail(stk));
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    const auto hk = xa_ref_lam_head_kind(al_head(x));
    if ((hk == int64_t{1}) && al_equal(xa_ref_low(al_head(x)), "quasiquote")) {
      return xa_ref_lam_refined_p(xa_append_fast(xa_ref_qq_code(x), rem));
    } else if ((hk == int64_t{1}) || al_eq(al_head(x), al_sym("__xa_vec_lit"))) {
      return xa_ref_lam_refined_p(rem);
    } else if (al_truthy(xa_ref_node_refined_p(x, hk))) {
      return true;
    } else {
      const auto rem1 = xa_ref_lam_push_spine(al_tail(x), rem);
      return xa_ref_lam_refined_p(al_if(al_is_pair(al_head(x)), [&]() { return al_cons(al_head(x), rem1); }, [&]() { return rem1; }));
    }
  }
}

/// True when one code node, its head classified by `xa-ref-lam-head-kind` as `hk`, carries an inline refinement the
/// desugaring reads: a `lambda` parameter or `->` return (over a parameter list `xa-ref-lam-form-p` accepts), or a
/// typed binder of a `let` / `let*` / `par-let` binding list or of a `bind` / `mv-let` variable list.
[[nodiscard]] AlVal xa_ref_node_refined_p(auto x, auto hk) {
  if (al_is_null(al_is_pair(al_tail(x)))) {
    return nullptr;
  } else if (hk == int64_t{2}) {
    return al_and(
      al_is_pair(al_tail(al_tail(x))),
      [&]() -> AlVal {
        return al_and(
          xa_ref_lam_plist_p(al_nth(int64_t{1}, x)),
          [&]() -> AlVal {
            return al_or(
              xa_ref_lam_binders_need_p(al_nth(int64_t{1}, x)),
              [&]() -> AlVal {
                return xa_ref_ret_refined_p(al_tail(al_tail(x)));
              }
            );
          }
        );
      }
    );
  } else if (hk == int64_t{3}) {
    return al_and(
      al_is_pair(al_tail(al_tail(x))),
      [&]() -> AlVal {
        return xa_ref_bnds_refined_p(al_nth(int64_t{1}, x));
      }
    );
  } else if (hk == int64_t{4}) {
    return al_and(
      al_is_pair(al_tail(al_tail(x))),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(al_tail(al_tail(x)))),
          [&]() -> AlVal {
            return xa_ref_binders_refined_p(al_nth(int64_t{1}, x));
          }
        );
      }
    );
  } else if (hk == int64_t{5}) {
    return al_and(
      al_is_pair(al_tail(al_tail(x))),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_nth(int64_t{1}, x)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_head(al_nth(int64_t{1}, x))),
              [&]() -> AlVal {
                return xa_ref_bnds_refined_p(al_nth(int64_t{1}, x));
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

/// True when a `let` binding list holds a typed binding `((name T) init)` whose `T` may spell a refinement.
[[nodiscard]] AlVal xa_ref_bnds_refined_p(auto bs) {
  if (al_is_null(al_is_pair(bs))) {
    return nullptr;
  } else if (al_truthy(xa_ref_typed_bnd_p(al_head(bs))) &&
    al_truthy(xa_ref_ty_refined_p(al_nth(int64_t{1}, al_head(al_head(bs)))))) {
    return true;
  } else {
    return xa_ref_bnds_refined_p(al_tail(bs));
  }
}

/// Decides whether a unit uses any refinement syntax at all, so an ordinary program pays one top-level pass
/// and, only when that finds nothing, one read-only tree scan for inline `lambda` refinements.
[[nodiscard]] AlVal xa_ref_needs_p(auto forms) {
  if (al_is_null(xa_ref_needs_top_p(forms))) {
    return xa_ref_lam_refined_p(forms);
  } else {
    return true;
  }
}

/// Rewrites all top-level declarations of the unit under the resolved refinement table.
[[nodiscard]] AlVal xa_ref_rw_top(auto forms, auto rtab, auto tnames, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_null(al_is_pair(f)) ||
      al_is_null(al_is_sym(al_head(f))) ||
      al_is_null(al_is_pair(al_tail(f)))) {
      return xa_ref_rw_top(al_tail(forms), rtab, tnames, al_cons(f, acc));
    } else {
      const auto hn = xa_ref_low(al_head(f));
      if (al_equal(hn, "type")) {
        return xa_ref_rw_top(
          al_tail(forms),
          rtab,
          tnames,
          al_cons(xa_ref_rw_type_form(f, tnames), acc)
        );
      } else if (al_truthy(xa_str_in(hn, "struct", "defstruct"))) {
        return xa_ref_rw_top(
          al_tail(forms),
          rtab,
          tnames,
          al_cons(xa_ref_rw_struct(f, rtab, tnames), acc)
        );
      } else if (al_equal(hn, "data")) {
        return xa_ref_rw_top(
          al_tail(forms),
          rtab,
          tnames,
          al_cons(xa_ref_rw_data(f, rtab, tnames), acc)
        );
      } else if (al_truthy(xa_ref_def_head_p(hn)) && al_is_pair(al_tail(al_tail(f)))) {
        return xa_ref_rw_top(
          al_tail(forms),
          rtab,
          tnames,
          al_cons(xa_ref_rw_def(f, rtab, tnames), acc)
        );
      } else if (al_equal(hn, "impl")) {
        return xa_ref_rw_top(
          al_tail(forms),
          rtab,
          tnames,
          al_cons(xa_ref_rw_members(f, rtab, tnames, xa_ref_scope_tps(f, nullptr), nullptr), acc)
        );
      } else if (al_equal(hn, "trait")) {
        return xa_ref_rw_top(
          al_tail(forms),
          rtab,
          tnames,
          al_cons(xa_ref_rw_trait(f, rtab, tnames, xa_ref_scope_tps(f, nullptr)), acc)
        );
      } else {
        return xa_ref_rw_top(al_tail(forms), rtab, tnames, al_cons(f, acc));
      }
    }
  }
}

/// Scans a worklist of element forms for a symbol naming a refined alias, skipping quoted data, vector literals, the
/// template part of a `quasiquote` (only its holes are code, `xa-ref-qq-code`) and the level's own binder, whose name may
/// legitimately coincide with a declared alias (`(type P (i64 p (>= p 1)))` folds both to `p`). Each element of a node
/// is pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
[[nodiscard]] AlVal xa_ref_names_alias_loop(auto stk, auto rtab, auto skip) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk))) {
    const auto x = al_head(stk);
    const auto hs = xa_ref_low2(al_head(x));
    if (al_truthy(xa_str_in(hs, "quote", "__xa_vec_lit"))) {
      return xa_ref_names_alias_loop(al_tail(stk), rtab, skip);
    } else if (al_equal(hs, "quasiquote")) {
      return xa_ref_names_alias_loop(xa_append_fast(xa_ref_qq_code(x), al_tail(stk)), rtab, skip);
    } else {
      return xa_ref_names_alias_loop(xa_tgx_push_elems(x, al_tail(stk)), rtab, skip);
    }
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_is_null(al_equal(xa_ref_low(al_head(stk)), skip)) &&
    (!(al_is_null(xa_sb_has_p(xa_ref_low(al_head(stk)), rtab))))) {
    return xa_ref_low(al_head(stk));
  } else {
    return xa_ref_names_alias_loop(al_tail(stk), rtab, skip);
  }
}

/// Scans one resolved alias level by level, so each level's predicates are checked with that level's own
/// binder exempted; returns the offending alias name or nil.
[[nodiscard]] AlVal xa_ref_self_hit_lvs(auto lvs, auto fset) {
  if (al_is_null(lvs)) {
    return nullptr;
  } else {
    const auto hit = xa_ref_names_alias_loop(al_tail(al_head(lvs)), fset, xa_ref_low(al_head(al_head(lvs))));
    if (al_is_null(hit)) {
      return xa_ref_self_hit_lvs(al_tail(lvs), fset);
    } else {
      return hit;
    }
  }
}

/// Rejects a refinement predicate that names a refined alias or a record alias (`fset`, the unit's refined and plain
/// aliases plus `xa-ref-rec-alias-set`). Such a predicate is only meaningful as an annotation inside the predicate
/// itself (a `lambda` binder, say), and expanding it would re-enter the very alias being expanded, so it fails closed
/// instead of growing without bound: `(type Bad (i64 q (let (((r RecA) ...)) t)))` beside a record alias `RecA` naming
/// `Bad` overflowed alien-eval's stack under `--check-contracts`. `rtab` holds each alias's resolved levels.
[[nodiscard]] AlVal xa_ref_chk_no_self(auto names, auto rtab, auto fset) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto nm = al_head(names);
    const auto lvs = xa_sb_get_val(nm, rtab);
    const auto hit = xa_ref_self_hit_lvs(lvs, fset);
    if (al_is_null(hit)) {
      return xa_ref_chk_no_self(al_tail(names), rtab, fset);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: refinement predicate of ", al_cat(nm, al_cat(" may not name the refined type alias ", hit)))));
    }
  }
}

/// True for a record alias declaration `(type Name (record ...))`, generic `(type (Name a) ...)` included.
[[nodiscard]] AlVal xa_ref_rec_alias_form_p(auto f) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(f)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_ref_low2(al_head(f)), "type"),
            [&]() -> AlVal {
              return al_and(
                xa_asm_proper_list_p(f),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_list_len(f), int64_t{3}),
                    [&]() -> AlVal {
                      return xa_rec_type_p(al_nth(int64_t{2}, f));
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

/// Lowercased name a `type` header declares, plain `Name` or generic `(Name a ...)`, or "" for any other shape.
[[nodiscard]] AlVal xa_ref_type_form_name(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    return xa_ref_low(hdr);
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    return xa_ref_low(al_head(hdr));
  } else {
    return "";
  }
}

/// Lowercased names of the record aliases a unit sees, the names whose use expands a record's field contracts: every
/// `(type Name (record ...))`, generic or not, the record aliases `extra` imported from other units, and to a fixed
/// point every alias whose target is one of them (`(type Cfg2 Cfg)`). nil when there is none.
[[nodiscard]] AlVal xa_ref_rec_alias_set(auto forms, auto extra) {
  const auto seed = xa_str_list_to_avl(extra, xa_ref_rec_alias_seed(forms, nullptr));
  if (al_is_null(seed)) {
    return nullptr;
  } else {
    return xa_ref_rec_alias_fix(forms, seed, int64_t{0});
  }
}

/// The names of the record alias declarations among `forms` added to `acc`.
[[nodiscard]] AlVal xa_ref_rec_alias_seed(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else if (al_truthy(xa_ref_rec_alias_form_p(al_head(forms)))) {
    return xa_ref_rec_alias_seed(
      al_tail(forms),
      xa_avl_put(xa_ref_type_form_name(al_nth(int64_t{1}, al_head(forms))), true, acc)
    );
  } else {
    return xa_ref_rec_alias_seed(al_tail(forms), acc);
  }
}

/// Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes, one per chain link).
[[nodiscard]] AlVal xa_ref_rec_alias_fix(auto forms, auto set, auto n) {
  const auto r = xa_ref_rec_alias_step(forms, set, int64_t{0});
  if (al_equal(al_tail(r), int64_t{0}) || (n > int64_t{64})) {
    return al_head(r);
  } else {
    return xa_ref_rec_alias_fix(forms, al_head(r), (n + int64_t{1}));
  }
}

/// One pass of `xa-ref-rec-alias-fix` as `(set . added-count)`.
[[nodiscard]] AlVal xa_ref_rec_alias_step(auto forms, auto set, auto added) {
  if (al_is_null(forms)) {
    return al_cons(set, added);
  } else {
    const auto f = al_head(forms);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_equal(xa_ref_low2(al_head(f)), "type") &&
        al_truthy(xa_asm_proper_list_p(f)) &&
        al_equal(xa_list_len(f), int64_t{3}) &&
        al_is_sym(al_nth(int64_t{2}, f)) &&
        (!(al_is_null(al_nth(int64_t{2}, f)))) &&
        (!(al_is_null(xa_sb_has_p(xa_ref_low(al_nth(int64_t{2}, f)), set))))) {
        return xa_ref_type_form_name(al_nth(int64_t{1}, f));
      } else {
        return "";
      }
    }();
    if (al_equal(nm, "") || (!(al_is_null(xa_sb_has_p(nm, set))))) {
      return xa_ref_rec_alias_step(al_tail(forms), set, added);
    } else {
      return xa_ref_rec_alias_step(al_tail(forms), xa_avl_put(nm, true, set), (added + int64_t{1}));
    }
  }
}

/// Rejects a record alias whose field types reach the alias again (`(type L (record (:v i64) (:next :opt (? L))))`,
/// directly or through another record, container or plain alias), in declaration order, with the type-alias expander's
/// own message. The expander runs after this pass, so the record contracts expanded such an alias at its first use
/// without bound and the compiler died with a stack overflow; alien-eval reports the cycle at the declaration.
[[nodiscard]] AlVal xa_ref_chk_rec_cycles(auto forms, auto ratab, auto ctab, auto tnames) {
  if (al_is_null(forms) || al_is_null(ratab)) {
    return true;
  } else if (al_truthy(xa_ref_rec_alias_form_p(al_head(forms))) &&
    al_truthy(xa_ref_rec_cyc_walk(
      al_list(al_nth(int64_t{2}, al_head(forms))),
      xa_ref_type_form_name(al_nth(int64_t{1}, al_head(forms))),
      nullptr,
      ratab,
      ctab,
      tnames,
      int64_t{0}
    ))) {
    throw std::runtime_error(al_str(al_cat("Type error: cyclic type alias ", xa_ref_type_form_name(al_nth(int64_t{1}, al_head(forms))))));
  } else {
    return xa_ref_chk_rec_cycles(al_tail(forms), ratab, ctab, tnames);
  }
}

/// True when a type position on the worklist reaches the record alias `start`: through `(? ...)`, the field types of a
/// record (`xa-ref-rec-leaves`), the key and element types of a container (`xa-ref-ctr-elems`), the target of a record,
/// container or parameterized record alias, each alias followed once (`seen`, at most 4096 steps). Predicates are code,
/// never followed (`xa-ref-chk-rec-self` bans a record alias there).
[[nodiscard]] AlVal xa_ref_rec_cyc_walk(auto todo, auto start, auto seen, auto ratab, auto ctab, auto tnames, auto n) {
  if (al_is_null(todo) || (n > int64_t{4096})) {
    return nullptr;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(todo), int64_t{0}));
    const auto h = [&]() -> AlVal {
      if (al_is_sym(u) && (!al_is_null(u))) {
        return xa_ref_low(u);
      } else if (al_is_pair(u) &&
        al_truthy(xa_asm_proper_list_p(u)) &&
        al_is_sym(al_head(u)) &&
        (!al_is_null(al_head(u))) &&
        al_is_null(xa_rec_type_p(u))) {
        return xa_ref_low(al_head(u));
      } else {
        return nullptr;
      }
    }();
    const auto rest = al_tail(todo);
    if ((!al_is_null(h)) &&
      (al_equal(h, start) || al_truthy(xa_ref_rec_chain_hit_p(h, start, ratab, int64_t{0})))) {
      return true;
    } else if (al_truthy(xa_rec_type_p(u))) {
      return xa_ref_rec_cyc_walk(
        xa_append_fast(xa_ref_rec_leaves(al_list(u), nullptr), rest),
        start,
        seen,
        ratab,
        ctab,
        tnames,
        (n + int64_t{1})
      );
    } else if (!(al_is_null(xa_ref_ctr_elems(u, tnames)))) {
      return xa_ref_rec_cyc_walk(
        xa_append_fast(xa_ref_ctr_elems(u, tnames), rest),
        start,
        seen,
        ratab,
        ctab,
        tnames,
        (n + int64_t{1})
      );
    } else if (al_is_null(h) || (!(al_is_null(xa_sb_has_p(h, seen))))) {
      return xa_ref_rec_cyc_walk(rest, start, seen, ratab, ctab, tnames, (n + int64_t{1}));
    } else {
      const auto rt = xa_rec_refine_target(u, ratab);
      const auto ct = al_if(al_is_sym(u), [&]() { return xa_sb_get_val(h, ctab); }, [&]() { return nullptr; });
      const auto nxt = [&]() -> AlVal {
        if (!al_is_null(rt)) {
          return al_list(rt);
        } else if (!al_is_null(ct)) {
          return al_list(ct);
        } else {
          return nullptr;
        }
      }();
      return xa_ref_rec_cyc_walk(
        xa_append_fast(nxt, rest),
        start,
        xa_avl_put(h, true, seen),
        ratab,
        ctab,
        tnames,
        (n + int64_t{1})
      );
    }
  }
}

/// True when the plain alias chain from `nm` (`(type L2 L)`, at most 16 hops) passes through the alias `start`.
[[nodiscard]] AlVal xa_ref_rec_chain_hit_p(auto nm, auto start, auto ratab, auto n) {
  const auto e = xa_sb_get_val(nm, ratab);
  if ((n > int64_t{16}) || al_is_null(e) || al_is_null(al_is_sym(e))) {
    return nullptr;
  } else if (al_equal(xa_ref_low(e), start)) {
    return true;
  } else {
    return xa_ref_rec_chain_hit_p(xa_ref_low(e), start, ratab, (n + int64_t{1}));
  }
}

/// Rejects a record alias whose field spec predicates name a record alias (`rset`), itself included: each use expands
/// those specs, so `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` re-entered `L` and overflowed
/// alien-eval's stack under `--check-contracts`. A refined alias stays nameable there (`(let (((z Even) p)) t)` checks
/// `Even`), and a refined alias's predicate may name neither kind (`xa-ref-chk-no-self`), so no cycle runs through one.
/// The specs are read through container key and element types and nested records too (`xa-ref-spec-leaves`): `(:v (vec
/// (i64 p (let (((r L) ...)) t))))` slipped past, and `rset` carries every container alias that reaches a record alias.
[[nodiscard]] AlVal xa_ref_chk_rec_self(auto forms, auto rset, auto tn) {
  if (al_is_null(forms) || al_is_null(rset)) {
    return true;
  } else if (al_truthy(xa_ref_rec_alias_form_p(al_head(forms)))) {
    const auto f = al_head(forms);
    const auto hit = xa_ref_rec_self_hit(
      xa_ref_spec_leaves(al_list(al_nth(int64_t{2}, f)), tn, nullptr),
      rset,
      tn,
      xa_ref_hdr_tpset(al_nth(int64_t{1}, f))
    );
    if (al_is_null(hit)) {
      return xa_ref_chk_rec_self(al_tail(forms), rset, tn);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: refinement predicate of ", al_cat(xa_ref_type_form_name(al_nth(int64_t{1}, f)), al_cat(" may not name the refined type alias ", hit)))));
    }
  } else {
    return xa_ref_chk_rec_self(al_tail(forms), rset, tn);
  }
}

/// First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
/// binder exempted (`xa-ref-names-alias-loop`), or nil.
[[nodiscard]] AlVal xa_ref_rec_self_hit(auto ts, auto rset, auto tn, auto tps) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_equal(xa_ref_spec_kind(al_head(ts), tn, tps), int64_t{2})) {
    const auto hit = xa_ref_names_alias_loop(
      al_tail(al_tail(al_head(ts))),
      rset,
      xa_ref_low(al_nth(int64_t{1}, al_head(ts)))
    );
    if (al_is_null(hit)) {
      return xa_ref_rec_self_hit(al_tail(ts), rset, tn, tps);
    } else {
      return hit;
    }
  } else {
    return xa_ref_rec_self_hit(al_tail(ts), rset, tn, tps);
  }
}

/// Rewrites one `impl` member definition. Parameter refinements are desugared exactly as on a
/// top-level definition. A refined RETURN becomes a leading `ensures` instead of the `(T pred)` return slot:
/// the slot changes the member's declared return type, which both the trait/impl signature comparison and
/// the type-alias expander read verbatim (`-> Port` would turn into the type application `(Port pred)`),
/// while an `ensures` leaves the declared type byte-identical and reaches the same contract lowering. So
/// `(impl (HasPort Svc) (def get-port ((x Svc)) -> Port ...))` enforces `Port` under `--check-contracts`
/// exactly as the same definition does at top level. `ctps` holds the type parameters of the enclosing
/// parameterized impl, which a member's `(x a)` names as surely as its own generic header. Writes into refined
/// containers in the body get their element checks (`xa-ref-wr-body`).
[[nodiscard]] AlVal xa_ref_rw_member_def(auto f, auto rtab, auto tnames, auto ctps) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto tps = al_if(al_is_pair(hdr), [&]() { return al_nth(int64_t{2}, xa_parse_fn_hdr(hdr, "Function error")); }, [&]() { return nullptr; });
  const auto tpset = xa_str_list_to_avl(tps, ctps);
  const auto ctx = al_cat(xa_ref_low(al_head(f)), al_cat(" ", al_str(xa_def_hdr_name(hdr))));
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  [[maybe_unused]] const auto _hy = xa_ref_hy_chk_def(al_nth(int64_t{2}, f), sig, rtab, tnames, tpset, ctx);
  const auto nps = xa_ref_rw_binders(al_nth(int64_t{2}, f), rtab, tnames, tpset, ctx, nullptr);
  const auto hasret = al_nth(int64_t{0}, sig);
  const auto rawret = al_if(al_truthy(hasret), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return nullptr; });
  const auto isvals = al_and(hasret, [&]() -> AlVal { return xa_ref_values_ret_p(rawret); });
  const auto vr = [&]() -> AlVal {
    if (al_truthy(isvals)) {
      return xa_ref_rw_values_slots(
        al_tail(rawret),
        int64_t{0},
        rtab,
        tnames,
        tpset,
        ctx,
        nullptr,
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto nr = al_if((al_truthy(hasret) && al_is_null(isvals)), [&]() { return xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx); }, [&]() { return nullptr; });
  const auto refined = al_and(
    hasret,
    [&]() -> AlVal {
      return al_and(
        al_is_null(isvals),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_equal(nr, rawret)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(nr),
                [&]() -> AlVal {
                  return al_and(
                    xa_asm_proper_list_p(nr),
                    [&]() -> AlVal {
                      return al_equal(xa_list_len(nr), int64_t{2});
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
  const auto wbody = xa_ref_wr_body(al_nth(int64_t{4}, sig), al_nth(int64_t{2}, f), rtab, tnames, tpset, ctx);
  const auto body = [&]() -> AlVal {
    if (al_truthy(isvals) && (!al_is_null(al_tail(vr)))) {
      return xa_append_fast(al_tail(vr), wbody);
    } else if (al_truthy(refined)) {
      return al_cons(al_list(al_sym("ensures"), al_nth(int64_t{1}, nr)), wbody);
    } else {
      return wbody;
    }
  }();
  const auto withcap = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(al_nth(int64_t{3}, sig), body); }, [&]() { return body; });
  const auto nret = [&]() -> AlVal {
    if (al_truthy(isvals)) {
      return al_head(vr);
    } else if (al_truthy(refined)) {
      return al_head(nr);
    } else {
      return rawret;
    }
  }();
  const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(nret, withcap)); }, [&]() { return withcap; });
  return al_cons(al_head(f), al_cons(hdr, al_cons(nps, nrest)));
}

/// Rewrites the member definitions of an `impl` body, so an `impl` method carries the same synthesized contracts a
/// top-level definition does, parameters and return alike.
[[nodiscard]] AlVal xa_ref_rw_members(auto f, auto rtab, auto tnames, auto ctps, auto acc) {
  if (al_is_null(f)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(f);
    return xa_ref_rw_members(
      al_tail(f),
      rtab,
      tnames,
      ctps,
      al_cons([&]() -> AlVal {
        if (al_is_pair(m) &&
          al_is_sym(al_head(m)) &&
          al_truthy(xa_ref_def_head_p(xa_ref_low(al_head(m)))) &&
          al_is_pair(al_tail(m)) &&
          al_is_pair(al_tail(al_tail(m)))) {
          return xa_ref_rw_member_def(m, rtab, tnames, ctps);
        } else {
          return m;
        }
      }(), acc)
    );
  }
}

/// Rewrites a `trait` for its lowering, which reads two-element `(x T)` parameters only: in a default `(def m ...)` and
/// a required `(m ((x T) ...) -> R ...)` method alike, each refined parameter keeps its base type and its refinement
/// becomes a `(requires pred)` clause, and a refined return its base type plus an `(ensures pred)` clause, ahead of the
/// method's own contracts. The lowering carries those clauses onto every impl of the method, overriding or inheriting,
/// and compares each impl signature with the base types: a required method kept its refinements in the signature (an
/// impl typed `i64` failed "must have type (i64 p (> p 0))", a refined alias `Even` was silently dropped), and a default
/// method's refined parameter became the three-element entry the trait parser rejects.
[[nodiscard]] AlVal xa_ref_rw_trait(auto f, auto rtab, auto tnames, auto ctps) {
  return al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), xa_ref_rw_trait_ms(xa_ref_tail(int64_t{2}, f), rtab, tnames, ctps, nullptr)));
}

/// Rewrites each member of a trait body (`xa-ref-rw-trait`); a `:super <spec>` clause and any other entry stay verbatim.
[[nodiscard]] AlVal xa_ref_rw_trait_ms(auto ms, auto rtab, auto tnames, auto ctps, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return xa_rev_prepend(acc, ms);
  } else if (al_equal(xa_ref_low2(al_head(ms)), ":super") && al_is_pair(al_tail(ms))) {
    return xa_ref_rw_trait_ms(
      al_tail(al_tail(ms)),
      rtab,
      tnames,
      ctps,
      al_cons(al_nth(int64_t{1}, ms), al_cons(al_head(ms), acc))
    );
  } else if (al_is_pair(al_head(ms)) &&
    al_is_sym(al_head(al_head(ms))) &&
    al_truthy(xa_ref_def_head_p(xa_ref_low(al_head(al_head(ms))))) &&
    al_is_pair(al_tail(al_head(ms))) &&
    al_is_pair(al_tail(al_tail(al_head(ms))))) {
    return xa_ref_rw_trait_ms(
      al_tail(ms),
      rtab,
      tnames,
      ctps,
      al_cons(xa_ref_rw_trait_def(al_head(ms), rtab, tnames, ctps), acc)
    );
  } else if (al_truthy(xa_ref_req_method_p(al_head(ms)))) {
    return xa_ref_rw_trait_ms(
      al_tail(ms),
      rtab,
      tnames,
      ctps,
      al_cons(xa_ref_rw_trait_sig(al_head(ms), rtab, tnames, ctps), acc)
    );
  } else {
    return xa_ref_rw_trait_ms(al_tail(ms), rtab, tnames, ctps, al_cons(al_head(ms), acc));
  }
}

/// One default `(def m ((x T) ...) -> R [!cap] body ...)` of a trait with its refinements lowered into leading contract
/// clauses, which the trait parser reads as the method's own contracts (`xa-ref-rw-trait`).
[[nodiscard]] AlVal xa_ref_rw_trait_def(auto f, auto rtab, auto tnames, auto ctps) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto tps = al_if(al_is_pair(hdr), [&]() { return al_nth(int64_t{2}, xa_parse_fn_hdr(hdr, "Function error")); }, [&]() { return nullptr; });
  const auto tpset = xa_str_list_to_avl(tps, ctps);
  const auto ctx = al_cat(xa_ref_low(al_head(f)), al_cat(" ", al_str(xa_def_hdr_name(hdr))));
  const auto sig = xa_split_defun_sig(xa_ref_tail(int64_t{3}, f));
  [[maybe_unused]] const auto _hy = xa_ref_hy_chk_def(al_nth(int64_t{2}, f), sig, rtab, tnames, tpset, ctx);
  const auto pr = xa_ref_trait_params(al_nth(int64_t{2}, f), rtab, tnames, tpset, ctx, nullptr, nullptr);
  const auto rr = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return xa_ref_trait_ret(al_nth(int64_t{1}, sig), rtab, tnames, tpset, ctx); }, [&]() { return nullptr; });
  const auto body = xa_append_fast(al_tail(pr), xa_append_fast(al_tail(rr), al_nth(int64_t{4}, sig)));
  const auto withcap = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(al_nth(int64_t{3}, sig), body); }, [&]() { return body; });
  const auto nrest = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return al_cons(al_sym("->"), al_cons(al_if(al_is_null(rr), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return al_head(rr); }), withcap)); }, [&]() { return withcap; });
  return al_cons(al_head(f), al_cons(hdr, al_cons(al_head(pr), nrest)));
}

/// One required `(m ((x T) ...) -> R [!cap] contract ...)` method of a trait with its refinements lowered into contract
/// clauses ahead of its own (`xa-ref-rw-trait`), after the hygiene check those clauses need: in every impl they are
/// carried onto, the trait's parameters are in scope of each `requires` and `result` too of each `ensures`.
[[nodiscard]] AlVal xa_ref_rw_trait_sig(auto m, auto rtab, auto tnames, auto ctps) {
  const auto ctx = al_cat("method ", xa_ref_low(al_head(m)));
  const auto sp = xa_ref_sig_parts(m);
  [[maybe_unused]] const auto _hy = xa_ref_hy_chk_def(
    al_nth(int64_t{1}, m),
    al_list(true, al_nth(int64_t{0}, sp)),
    rtab,
    tnames,
    ctps,
    ctx
  );
  const auto pr = xa_ref_trait_params(al_nth(int64_t{1}, m), rtab, tnames, ctps, ctx, nullptr, nullptr);
  const auto rr = xa_ref_trait_ret(al_nth(int64_t{0}, sp), rtab, tnames, ctps, ctx);
  const auto ctrs = xa_append_fast(al_tail(pr), xa_append_fast(al_tail(rr), al_nth(int64_t{3}, sp)));
  const auto tail = al_if(al_truthy(al_nth(int64_t{1}, sp)), [&]() { return al_cons(al_nth(int64_t{2}, sp), ctrs); }, [&]() { return ctrs; });
  return al_cons(al_head(m), al_cons(al_head(pr), al_cons(al_nth(int64_t{2}, m), al_cons(al_if(al_is_null(rr), [&]() { return al_nth(int64_t{0}, sp); }, [&]() { return al_head(rr); }), tail))));
}

/// The parameters of a trait method with every refined two-element `(x T)` entry at its base type, consed onto one
/// `(requires pred)` clause per refined entry in order; any other entry stays verbatim for the trait parser.
[[nodiscard]] AlVal xa_ref_trait_params(auto ps, auto rtab, auto tnames, auto tpset, auto ctx, auto pacc, auto racc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_cons(xa_rev_prepend(pacc, ps), al_reverse(racc));
  } else {
    const auto p = al_head(ps);
    const auto r = [&]() -> AlVal {
      if (al_is_pair(p) &&
        al_truthy(xa_asm_proper_list_p(p)) &&
        al_is_sym(al_head(p)) &&
        (!al_is_null(al_head(p))) &&
        al_is_pair(al_tail(p)) &&
        al_is_null(al_tail(al_tail(p)))) {
        return xa_ref_type_pred(al_nth(int64_t{1}, p), al_head(p), rtab, tnames, tpset, ctx);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(r)) {
      return xa_ref_trait_params(al_tail(ps), rtab, tnames, tpset, ctx, al_cons(p, pacc), racc);
    } else {
      return xa_ref_trait_params(
        al_tail(ps),
        rtab,
        tnames,
        tpset,
        ctx,
        al_cons(al_list(al_head(p), al_head(r)), pacc),
        al_cons(al_list(al_sym("requires"), al_tail(r)), racc)
      );
    }
  }
}

/// Base type and `(ensures pred)` clauses of a refined trait method return, exactly as `xa-ref-rw-ret` rewrites it (a
/// refined alias, an inline spec, a nullable `(? T)`, or a two-element `(Alias pred)` over a refined alias) and as
/// `xa-ref-rw-values-slots` rewrites each slot of a multi-value `(values T0 T1 ...)` return, or nil when it carries none:
/// a plain two-element `(T pred)` return stays in the signature, where the trait lowering compares it as written.
[[nodiscard]] AlVal xa_ref_trait_ret(auto rawret, auto rtab, auto tnames, auto tpset, auto ctx) {
  if (al_truthy(xa_ref_values_ret_p(rawret))) {
    const auto vr = xa_ref_rw_values_slots(
      al_tail(rawret),
      int64_t{0},
      rtab,
      tnames,
      tpset,
      ctx,
      nullptr,
      nullptr
    );
    if (al_is_null(al_tail(vr))) {
      return nullptr;
    } else {
      return vr;
    }
  } else {
    const auto nr = xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx);
    if (al_is_null(al_equal(nr, rawret)) &&
      al_is_pair(nr) &&
      al_truthy(xa_asm_proper_list_p(nr)) &&
      al_equal(xa_list_len(nr), int64_t{2})) {
      return al_cons(al_head(nr), al_list(al_list(al_sym("ensures"), al_nth(int64_t{1}, nr))));
    } else {
      return nullptr;
    }
  }
}

/// Lowercased names of the unit's own REFINED `(type Name (Base b pred ...))` aliases, read from the RAW
/// forms. The desugaring rewrites each into a plain `(type Name Base)`, so the interface writer has no other
/// way to tell a published refined alias apart from a plain one.
[[nodiscard]] AlVal xa_ref_refined_names(auto forms) {
  return xa_ref_refined_names_loop(forms, xa_ref_collect_tnames(forms, nullptr), nullptr);
}

/// Worker of `xa-ref-refined-names` with the unit's declared type names resolved once.
[[nodiscard]] AlVal xa_ref_refined_names_loop(auto forms, auto tnames, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(xa_ref_low(al_head(f)), "type") &&
      al_truthy(xa_asm_proper_list_p(f)) &&
      al_equal(xa_list_len(f), int64_t{3}) &&
      al_equal(xa_ref_spec_kind(al_nth(int64_t{2}, f), tnames, xa_ref_hdr_tpset(al_nth(int64_t{1}, f))), int64_t{2})) {
      return xa_ref_refined_names_loop(
        al_tail(forms),
        tnames,
        al_cons(al_string_downcase(al_nth(int64_t{0}, xa_parse_type_hdr(al_nth(int64_t{1}, f), "Type error"))), acc)
      );
    } else {
      return xa_ref_refined_names_loop(al_tail(forms), tnames, acc);
    }
  }
}

/// Desugars every refinement type alias, refined parameter, return and struct/ADT field of a unit into the
/// inline refinement slots the rest of the pipeline already lowers, before type-alias expansion and therefore
/// before contract lowering. Idempotent: a desugared unit declares no refined alias and is returned unchanged.
[[nodiscard]] AlVal xa_ref_desugar(auto forms) {
  return xa_ref_desugar_if(forms, nullptr);
}

/// Lowers every refined `lambda` nested in an alias predicate once, up front, so each expansion carries the checks
/// the lambda pass gives any other lambda. The guards a refined `lambda` binder synthesizes are never walked again,
/// so such an inner refinement went unchecked at -O1 and reached the -O2 pre-checks as a malformed parameter.
[[nodiscard]] AlVal xa_ref_lower_lams(auto names, auto src, auto tnames, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_ref_lower_lams(
      al_tail(names),
      src,
      tnames,
      xa_avl_put(
        al_head(names),
        xa_ref_lower_lvs(xa_sb_get_val(al_head(names), src), tnames, nullptr),
        acc
      )
    );
  }
}

/// `xa-ref-lower-lams` over the `(binder . predicates)` levels of one resolved alias.
[[nodiscard]] AlVal xa_ref_lower_lvs(auto lvs, auto tnames, auto acc) {
  if (al_is_null(lvs)) {
    return al_reverse(acc);
  } else {
    return xa_ref_lower_lvs(
      al_tail(lvs),
      tnames,
      al_cons(al_cons(al_head(al_head(lvs)), xa_ref_lam_eval(al_tail(al_head(lvs)), nullptr, tnames, nullptr, nullptr, nullptr)), acc)
    );
  }
}

/// The record alias table with the field spec predicates of every record lowered up front, as `xa-ref-lower-lams` lowers
/// a refined alias's, a generic alias's under its own type parameters. The lambda pass synthesizes a `let`, `bind` or
/// `lambda` binder's record check from this table and never walks that check again, so `(let (((z Even) p)) t)` or a
/// refined `lambda` in a record alias's field spec waived `Even` on such a binder. The definition contracts read the
/// table as written: the lambda pass walks them afterwards. A record alias's predicates name no record alias and no
/// container alias that reaches one (`xa-ref-chk-rec-self`), so `rtab1`, the lowered refined aliases with the lowered
/// container alias table (`xa-ref-lower-ctab`), is all they need: lowered without the container table, a field spec's
/// `(let (((v Evens) ...)) t)` checked no element of `v`.
[[nodiscard]] AlVal xa_ref_lower_ratab(auto ks, auto ratab, auto rtab1, auto tnames, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto e = xa_sb_get_val(al_head(ks), ratab);
    return xa_ref_lower_ratab(
      al_tail(ks),
      ratab,
      rtab1,
      tnames,
      xa_avl_put(
        al_head(ks),
        [&]() -> AlVal {
          if (al_truthy(xa_rec_type_p(e))) {
            return xa_ref_lower_rec(e, rtab1, tnames, nullptr);
          } else if (al_truthy(xa_rec_palias_p(e)) && al_truthy(xa_rec_type_p(al_nth(int64_t{2}, e)))) {
            return al_list(
              al_nth(int64_t{0}, e),
              al_nth(int64_t{1}, e),
              xa_ref_lower_rec(
                al_nth(int64_t{2}, e),
                rtab1,
                tnames,
                xa_str_list_to_avl(al_nth(int64_t{1}, e), nullptr)
              )
            );
          } else {
            return e;
          }
        }(),
        acc
      )
    );
  }
}

/// A record or container type with every refinement spec among its field and element types, at any depth and under
/// `(? ...)`, lowered by the lambda pass under the spec's own scope; every other type is kept as it is (`xa-rec-strip-ref`
/// shape).
[[nodiscard]] AlVal xa_ref_lower_rec(auto typ, auto rtab, auto tnames, auto tps) {
  const auto uw = xa_ref_unwrap_opt(typ, int64_t{0});
  return xa_ref_rewrap_opt(xa_ref_lower_rec_core(al_head(uw), rtab, tnames, tps), al_tail(uw));
}

/// `xa-ref-lower-rec` of a type with its `(? ...)` wrappers already peeled: a record's field types and a container's
/// type arguments are lowered in turn, so a spec inside `(:v (vec (i64 p (let (((z Even) p)) t))))` is lowered too
/// (left as written, a `let` or `lambda` binder typed with such a record alias waived `Even`).
[[nodiscard]] AlVal xa_ref_lower_rec_core(auto typ, auto rtab, auto tnames, auto tps) {
  if (al_truthy(xa_rec_type_p(typ))) {
    return al_cons(al_head(typ), xa_ref_lower_rec_items(al_tail(typ), rtab, tnames, tps, nullptr));
  } else if (!(al_is_null(xa_ref_ctr_parts(typ, tnames)))) {
    return al_cons(al_head(typ), xa_ref_lower_rec_list(al_tail(typ), rtab, tnames, tps, nullptr));
  } else if (al_equal(xa_ref_spec_kind(typ, tnames, tps), int64_t{2})) {
    return al_cons(al_head(typ), al_cons(al_nth(int64_t{1}, typ), xa_ref_lam_eval(al_tail(al_tail(typ)), rtab, tnames, tps, nullptr, nullptr)));
  } else {
    return typ;
  }
}

/// `xa-ref-lower-rec` over each type argument of a container annotation (a length index is kept as it is).
[[nodiscard]] AlVal xa_ref_lower_rec_list(auto xs, auto rtab, auto tnames, auto tps, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_ref_lower_rec_list(
      al_tail(xs),
      rtab,
      tnames,
      tps,
      al_cons(xa_ref_lower_rec(al_head(xs), rtab, tnames, tps), acc)
    );
  }
}

/// Lowers the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
[[nodiscard]] AlVal xa_ref_lower_rec_items(auto items, auto rtab, auto tnames, auto tps, auto acc) {
  if (al_is_null(al_is_pair(items))) {
    return xa_rev_prepend(acc, items);
  } else if (al_truthy(xa_rec_sym_is_p(al_head(items), "&open"))) {
    return xa_rev_prepend(acc, items);
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_asm_proper_list_p(al_head(items))) &&
    al_equal(xa_list_len(al_head(items)), int64_t{2})) {
    return xa_ref_lower_rec_items(
      al_tail(items),
      rtab,
      tnames,
      tps,
      al_cons(al_list(
        al_head(al_head(items)),
        xa_ref_lower_rec(al_nth(int64_t{1}, al_head(items)), rtab, tnames, tps)
      ), acc)
    );
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xa_asm_proper_list_p(al_head(items))) &&
    al_equal(xa_list_len(al_head(items)), int64_t{3})) {
    return xa_ref_lower_rec_items(
      al_tail(items),
      rtab,
      tnames,
      tps,
      al_cons(al_list(
        al_head(al_head(items)),
        al_nth(int64_t{1}, al_head(items)),
        xa_ref_lower_rec(al_nth(int64_t{2}, al_head(items)), rtab, tnames, tps)
      ), acc)
    );
  } else {
    return xa_ref_lower_rec_items(al_tail(items), rtab, tnames, tps, al_cons(al_head(items), acc));
  }
}

/// Audits the field specs of every record alias declaration under the alias's own scope, as alien-eval walks its
/// declarations (`xae-t12-sc-push-decl`): each refined `let`, `bind` or `lambda` nested in them takes the hygiene and
/// type-parameter checks (`xa-ref-hy-walk`), so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0))) p)) t)))))`
/// fails at its declaration, as the same spec in a generic definition does, and not only where `(R (list i64))` expands
/// it. `tn` carries no record alias table, so a field naming another record alias is left to that alias's own audit.
[[nodiscard]] AlVal xa_ref_chk_rec_decls(auto forms, auto rtab, auto tn) {
  if (al_is_null(forms)) {
    return true;
  } else if (al_truthy(xa_ref_rec_alias_form_p(al_head(forms)))) {
    [[maybe_unused]] const auto _w = xa_ref_hy_walk(
      xa_ref_hy_push_spec(
        al_nth(int64_t{2}, al_head(forms)),
        al_cons(nullptr, xa_ref_hdr_tpset(al_nth(int64_t{1}, al_head(forms)))),
        tn,
        nullptr
      ),
      rtab,
      tn
    );
    return xa_ref_chk_rec_decls(al_tail(forms), rtab, tn);
  } else {
    return xa_ref_chk_rec_decls(al_tail(forms), rtab, tn);
  }
}

/// Rejects an exported refined alias whose predicate reaches a name its module keeps private. The predicate is
/// expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
/// over a `def-` helper `even-p` compiled yet left `geo/Even` unusable everywhere outside `geo`. An exported record or
/// container alias takes the same check over the field and element specs its uses expand (`xa-ref-chk-exported-recs`).
[[nodiscard]] AlVal xa_ref_chk_exported(auto forms, auto names, auto rtab, auto tn) {
  const auto pm = al_nth(int64_t{1}, xa_mod_find_privmeta(forms, nullptr, nullptr, nullptr, nullptr));
  if (al_is_null(pm)) {
    return true;
  } else {
    return al_and(
      xa_ref_chk_exported_loop(names, rtab, pm),
      [&]() -> AlVal {
        return xa_ref_chk_exported_recs(forms, rtab, tn, pm);
      }
    );
  }
}

/// Worker of `xa-ref-chk-exported` over the unit's alias names; a top-level or private alias is exempt.
[[nodiscard]] AlVal xa_ref_chk_exported_loop(auto names, auto rtab, auto pm) {
  if (al_is_null(names)) {
    return true;
  } else {
    const auto nm = al_string_downcase(al_head(names));
    const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
    const auto hit = al_if(((sl < int64_t{0}) || (!(al_is_null(xa_mod_priv_hit(nm, pm))))), [&]() { return nullptr; }, [&]() { return xa_ref_priv_hit(al_list(xa_sb_get_val(al_head(names), rtab)), pm); });
    if (al_is_null(hit)) {
      return xa_ref_chk_exported_loop(al_tail(names), rtab, pm);
    } else {
      return xa_ref_exported_err(nm, hit);
    }
  }
}

/// Raises the diagnostic for exported alias `nm` reaching the private `(name . module)` symbol `hit`.
[[nodiscard]] AlVal xa_ref_exported_err(auto nm, auto hit) {
  const auto pn = al_head(hit);
  const auto psl = xa_mod_last_slash(pn, int64_t{0}, int64_t{-1});
  const auto mem = al_if((psl < int64_t{0}), [&]() { return pn; }, [&]() { return al_sub(pn, (psl + int64_t{1}), al_len(pn)); });
  throw std::runtime_error(al_str(al_cat("Module error: exported refined type alias ", al_cat(nm, al_cat(" calls private symbol ", al_cat(mem, al_cat(" of module ", al_cat(al_tail(hit), al_cat("; export ", al_cat(mem, " or keep the alias private"))))))))));
}

/// Rejects an exported record alias or container alias whose field or element specs reach a name its module keeps private
/// (`xa-ref-rec-reach`), as `xa-ref-chk-exported-loop` rejects a refined alias: every use outside the module expands
/// them, so `(type Cfg (record (:port (i64 p (pos-p p)))))` over a `def-` helper `pos-p` failed "symbol pos-p is not
/// exported" in every single-unit build while `--xao-cache` and alien-eval called the private helper from outside the
/// module, and an exported `(type Evens (vec PrivEven))` or `(:v (vec PrivEven))` field went unaudited.
[[nodiscard]] AlVal xa_ref_chk_exported_recs(auto forms, auto rtab, auto tn, auto pm) {
  if (al_is_null(forms)) {
    return true;
  } else if (al_truthy(xa_ref_rec_alias_form_p(al_head(forms))) ||
    al_truthy(xa_ref_ctr_alias_form_p(al_head(forms), rtab))) {
    const auto f = al_head(forms);
    const auto nm = xa_ref_type_form_name(al_nth(int64_t{1}, f));
    const auto hit = [&]() -> AlVal {
      if ((xa_mod_last_slash(nm, int64_t{0}, int64_t{-1}) < int64_t{0}) ||
        (!(al_is_null(xa_mod_priv_hit(nm, pm))))) {
        return nullptr;
      } else {
        return xa_ref_priv_hit(
          xa_ref_rec_reach(
            al_list(al_nth(int64_t{2}, f)),
            nullptr,
            rtab,
            tn,
            xa_ref_hdr_tpset(al_nth(int64_t{1}, f)),
            nullptr,
            int64_t{0}
          ),
          pm
        );
      }
    }();
    if (al_is_null(hit)) {
      return xa_ref_chk_exported_recs(al_tail(forms), rtab, tn, pm);
    } else {
      return xa_ref_exported_err(nm, hit);
    }
  } else {
    return xa_ref_chk_exported_recs(al_tail(forms), rtab, tn, pm);
  }
}

/// True for a `(type Name T)` declaration of a container alias the table of `rtab` keeps (`xa-ref-collect-ctr-aliases`).
[[nodiscard]] AlVal xa_ref_ctr_alias_form_p(auto f, auto rtab) {
  return al_and(
    al_is_pair(f),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(f)),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_ref_low2(al_head(f)), "type"),
            [&]() -> AlVal {
              return al_and(
                xa_asm_proper_list_p(f),
                [&]() -> AlVal {
                  return (al_equal(xa_list_len(f), int64_t{3}) &&
                    al_is_sym(al_nth(int64_t{1}, f)) &&
                    (!(al_is_null(al_nth(int64_t{1}, f)))) &&
                    (!(al_is_null(xa_sb_get_val(xa_ref_low(al_nth(int64_t{1}, f)), xa_sb_get_val(" ?ctralias", rtab))))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// The code a record or container type's check expands, as a list of predicate trees: the predicates of each refinement
/// spec among its field, key and element types plus the levels of its refined alias base, the levels of each refined
/// alias field type, and those of every record alias (`xa-rec-refine-target`) and container alias a field or element
/// names, each alias expanded once (at most 512 steps); a container's key and element types are read in turn.
[[nodiscard]] AlVal xa_ref_rec_reach(auto todo, auto seen, auto rtab, auto tn, auto tps, auto acc, auto n) {
  if (al_is_null(todo) || (n > int64_t{512})) {
    return acc;
  } else {
    const auto u = al_head(xa_ref_unwrap_opt(al_head(todo), int64_t{0}));
    const auto rt = al_if(al_truthy(xa_rec_type_p(u)), [&]() { return nullptr; }, [&]() { return xa_rec_refine_target(u, xa_sb_get_val(" ?recalias", rtab)); });
    const auto key = xa_ref_low2(al_if(al_is_pair(u), [&]() { return al_head(u); }, [&]() { return u; }));
    const auto ct = al_if(((!al_is_null(rt)) || al_is_null(al_is_sym(u)) || (!(al_is_null(xa_sb_has_p(key, tps))))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(key, xa_sb_get_val(" ?ctralias", rtab)); });
    if (al_truthy(xa_rec_type_p(u)) || (!(al_is_null(xa_ref_ctr_elems(u, tn))))) {
      return xa_ref_rec_reach(
        xa_append_fast(xa_ref_type_kids(u, tn), al_tail(todo)),
        seen,
        rtab,
        tn,
        tps,
        acc,
        (n + int64_t{1})
      );
    } else if (((!al_is_null(rt)) || (!al_is_null(ct))) && (!(al_is_null(xa_sb_has_p(key, seen))))) {
      return xa_ref_rec_reach(al_tail(todo), seen, rtab, tn, tps, acc, (n + int64_t{1}));
    } else if (!al_is_null(rt)) {
      return xa_ref_rec_reach(
        xa_append_fast(xa_ref_rec_leaves(al_list(rt), nullptr), al_tail(todo)),
        xa_avl_put(key, true, seen),
        rtab,
        tn,
        tps,
        acc,
        (n + int64_t{1})
      );
    } else if (!al_is_null(ct)) {
      return xa_ref_rec_reach(
        al_cons(ct, al_tail(todo)),
        xa_avl_put(key, true, seen),
        rtab,
        tn,
        tps,
        acc,
        (n + int64_t{1})
      );
    } else if (al_equal(xa_ref_spec_kind(u, tn, tps), int64_t{2})) {
      return xa_ref_rec_reach(
        al_tail(todo),
        seen,
        rtab,
        tn,
        tps,
        al_cons(al_tail(al_tail(u)), al_cons(xa_sb_get_val(key, rtab), acc)),
        (n + int64_t{1})
      );
    } else if (al_is_sym(u) && (!al_is_null(u))) {
      return xa_ref_rec_reach(
        al_tail(todo),
        seen,
        rtab,
        tn,
        tps,
        al_cons(xa_sb_get_val(key, rtab), acc),
        (n + int64_t{1})
      );
    } else {
      return xa_ref_rec_reach(al_tail(todo), seen, rtab, tn, tps, acc, (n + int64_t{1}));
    }
  }
}

/// First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil.
[[nodiscard]] AlVal xa_ref_priv_hit(auto stk, auto pm) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xa_ref_priv_hit(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), pm);
    } else if (al_is_sym(x) && (!al_is_null(x)) && (!(al_is_null(xa_mod_priv_hit(xa_ref_low(x), pm))))) {
      return xa_mod_priv_hit(xa_ref_low(x), pm);
    } else {
      return xa_ref_priv_hit(al_tail(stk), pm);
    }
  }
}

/// `xa-ref-desugar` seeded with the sibling interface metas `ifm`, so an alias refined in another compilation unit
/// keeps its predicate here; a unit with foreign refinement marks always runs the pass, which also validates them.
/// Top-level forms are rewritten with the plain tables (`xa-ref-rw-top`); the lambda pass then reads the record aliases
/// with their field specs lowered and the record alias table in its type names (`xa-ref-build-tabs`), for the use-site
/// walk of those field specs (`xa-ref-hy-push-recal`).
[[nodiscard]] AlVal xa_ref_desugar_if(auto forms, auto ifm) {
  const auto ft = xa_ref_foreign_tabs(ifm, nullptr, nullptr);
  if (al_is_null(al_head(ft)) && al_is_null(al_tail(ft)) && al_is_null(xa_ref_needs_p(forms))) {
    return forms;
  } else {
    const auto bt = xa_ref_build_tabs(forms, ft, xa_ref_foreign_tnames(ifm, nullptr));
    const auto top = xa_ref_rw_top(forms, al_nth(int64_t{0}, bt), al_nth(int64_t{1}, bt), nullptr);
    return xa_mpat_ref_mark(
      xa_ref_ctr_add_helpers(xa_ref_rw_lams(top, al_nth(int64_t{2}, bt), al_nth(int64_t{3}, bt), nullptr)),
      al_nth(int64_t{0}, bt)
    );
  }
}

/// True for the field-spec tail shapes `xa-mac-validate-fields` accepts: nothing, or exactly one refinement
/// predicate.
[[nodiscard]] AlVal xa_ref_field_tail_ok_p(auto tl) {
  return (al_is_null(tl) || (al_is_pair(tl) && al_is_null(al_tail(tl)) && al_is_pair(al_head(tl))));
}

/// Constructor parameter of one field spec, carrying the field invariant as an inline refinement so the
/// generated `make-<T>` gets a `requires` for every refined field.
[[nodiscard]] AlVal xa_ref_mk_param(auto sp) {
  if (al_is_null((al_is_pair(sp) && al_is_pair(al_tail(sp))))) {
    return xa_mac_field_name(sp);
  } else if (al_is_null(xa_air_v_param_facts(sp))) {
    return al_list(al_head(sp), al_nth(int64_t{1}, sp));
  } else {
    return al_list(al_head(sp), al_nth(int64_t{1}, sp), xa_air_v_param_facts(sp));
  }
}

/// Accessor return annotation of one field spec: a refined field returns `(T pred)`, which the contract lowering
/// turns into an `ensures` over `result`.
[[nodiscard]] AlVal xa_ref_acc_ret(auto sp) {
  const auto p = xa_air_v_param_facts(sp);
  if (al_is_null(p)) {
    return al_nth(int64_t{1}, sp);
  } else {
    return al_list(al_nth(int64_t{1}, sp), xa_ref_bind_pred(p, al_head(sp), al_sym("result")));
  }
}

/// Updater value parameter of one field spec: a refined field gives `<T>-with-<field>` a `requires` on the new
/// value under the updater's own binder name.
[[nodiscard]] AlVal xa_ref_upd_param(auto sp, auto vsym) {
  const auto p = xa_air_v_param_facts(sp);
  if (al_is_null(p)) {
    return al_list(vsym, al_nth(int64_t{1}, sp));
  } else {
    return al_list(vsym, al_nth(int64_t{1}, sp), xa_ref_bind_pred(p, al_head(sp), vsym));
  }
}

/// Declared type name inside a `"struct:<name>"` tag, the spelling the encapsulation diagnostic names.
[[nodiscard]] AlVal xa_ref_type_nm(auto v) {
  if (al_is_str(v) && (al_len(v) >= int64_t{7}) && al_string_eq_at(v, int64_t{0}, "struct:")) {
    return al_sub(v, int64_t{7}, al_len(v));
  } else {
    return v;
  }
}

/// Rejects `vec-set` / `put` into a declared struct or ADT value, sealing the forgery hole that let a write
/// build a value of a declared type that its constructor would never produce. No caller is exempt: the
/// generated updater rebuilds the value through its constructor op instead of storing into it.
[[nodiscard]] AlVal xa_ref_vecset_seal(auto hn, auto name) {
  throw std::runtime_error(al_str(al_cat("Type error: ", al_cat(hn, al_cat(" cannot mutate or forge struct/ADT value of type ", al_cat(name, al_cat("; use constructor or ", al_cat(name, "-with-<field>"))))))));
}

/// Declared struct or ADT name of one closed-union member, or nil when the member names no declared type.
[[nodiscard]] AlVal xa_ref_union_mem_nm(auto m, auto st0) {
  const auto nm = [&]() -> AlVal {
    if (al_is_str(m) && al_truthy(xa_ref_prefix_p(m, "struct:"))) {
      return al_sub(m, int64_t{7}, al_len(m));
    } else if (al_is_pair(m) && al_equal(al_head(m), "g") && al_is_str(al_nth(int64_t{1}, m))) {
      return al_nth(int64_t{1}, m);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(nm) || al_is_null(xa_sb_get_val(al_cat(" ?typmeta:", nm), st0))) {
    return nullptr;
  } else {
    return nm;
  }
}

/// Node budget of the write-seal type walk, so a pathological type code can never make the seal loop.
[[nodiscard]] AlVal xa_ref_seal_lim() {
  return int64_t{4096};
}

/// Direct children of a union-shaped type code: the member list of a closed union `("or" (m ...))`, both
/// sides of the two-sided join `("u" t1 t2)` that `pfold` and friends build, and the inner type of a
/// nullable `("?" t)`. Nil for every other type code, which the struct and ADT paths own.
[[nodiscard]] AlVal xa_ref_union_parts(auto t0) {
  if (al_is_null(al_is_pair(t0))) {
    return nullptr;
  } else if (al_equal(al_head(t0), "or") &&
    al_is_pair(al_tail(t0)) &&
    al_is_pair(al_nth(int64_t{1}, t0))) {
    return al_nth(int64_t{1}, t0);
  } else if (al_equal(al_head(t0), "u") && al_is_pair(al_tail(t0))) {
    return al_tail(t0);
  } else if (al_equal(al_head(t0), "?") && al_is_pair(al_tail(t0))) {
    return al_tail(t0);
  } else {
    return nullptr;
  }
}

/// Seals the first declared struct or ADT reachable through the union wrappers of a written type, opening
/// `("or" ...)`, `("u" t1 t2)` and `("?" ...)` as it goes. A worklist rather than recursion, so a union
/// nested inside a union (a `pfold` accumulator joined with an optional, say) is opened to the same depth.
[[nodiscard]] AlVal xa_ref_vecset_seal_stk(auto stk, auto hn, auto st0, auto n) {
  if (al_is_null(stk)) {
    return true;
  } else if (n > xa_ref_seal_lim()) {
    return true;
  } else {
    const auto m = al_head(stk);
    const auto nm = xa_ref_union_mem_nm(m, st0);
    if (al_is_null(nm)) {
      return xa_ref_vecset_seal_stk(
        xa_append_fast(xa_ref_union_parts(m), al_tail(stk)),
        hn,
        st0,
        (n + int64_t{1})
      );
    } else {
      return xa_ref_vecset_seal(hn, nm);
    }
  }
}

/// Union entry point of the write seal; a non-union type is left to the struct and ADT paths.
[[nodiscard]] AlVal xa_ref_vecset_or_seal(auto hn, auto t0, auto st0) {
  return xa_ref_vecset_seal_stk(xa_ref_union_parts(t0), hn, st0, int64_t{0});
}

/// Resolves one `!e` token of an alias body against the substitution map, returning the effect argument the
/// instantiation bound to it, or the token unchanged when the alias does not parameterize it.
[[nodiscard]] AlVal xa_ta_sub_eff_tok(auto x, auto submap) {
  if (al_is_null(al_is_sym(x))) {
    return x;
  } else {
    const auto hit = xa_avl_get(al_string_downcase(al_str(x)), submap);
    if (al_is_null(hit)) {
      return x;
    } else {
      return al_tail(hit);
    }
  }
}

/// Substitutes effect arguments into every item of an `(!c1 !e ...)` effect list, splicing a list-valued
/// argument in place and dropping `!pure` (the empty effect), which may not appear inside an effect list.
[[nodiscard]] AlVal xa_ta_sub_eff_list(auto xs, auto submap, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    const auto v = xa_ta_sub_eff_tok(al_head(xs), submap);
    if (al_is_null(v)) {
      return xa_ta_sub_eff_list(al_tail(xs), submap, acc);
    } else if (al_is_sym(v) && al_equal(al_string_downcase(al_str(v)), "!pure")) {
      return xa_ta_sub_eff_list(al_tail(xs), submap, acc);
    } else if (al_is_pair(v) && al_truthy(xa_asm_proper_list_p(v))) {
      return xa_ta_sub_eff_list(al_tail(xs), submap, xa_rev_prepend(v, acc));
    } else {
      return xa_ta_sub_eff_list(al_tail(xs), submap, al_cons(v, acc));
    }
  }
}

/// Substitutes the instantiated effect arguments into the `eff` slot of a `(fn (A ...) R eff)` inside a type
/// alias body, so `(type (Handler !e) (fn (i64) i64 !e))` expands to `(fn (i64) i64 !pure)` at `(Handler !pure)`
/// and to `(fn (i64) i64 !io)` at `(Handler !io)`. Without it the alias leaves an out-of-scope `!e` behind,
/// which both rejects legitimate parameters and silently casts an effectful callback to a pure one.
[[nodiscard]] AlVal xa_ta_sub_eff(auto eff, auto submap) {
  if (al_is_null(submap)) {
    return eff;
  } else {
    const auto r = [&]() -> AlVal {
      if (al_is_sym(eff)) {
        return xa_ta_sub_eff_tok(eff, submap);
      } else if (al_is_pair(eff) && al_truthy(xa_asm_proper_list_p(eff))) {
        const auto l = xa_ta_sub_eff_list(eff, submap, nullptr);
        if (al_is_null(l)) {
          return al_sym("!pure");
        } else {
          return l;
        }
      } else {
        return eff;
      }
    }();
    if (al_truthy(xa_fn_eff_syntax_p(r))) {
      return r;
    } else {
      throw std::runtime_error(al_str("Type error: a type alias effect parameter needs an effect argument"));
    }
  }
}

/// Fast pre-scan checking whether an expression tree contains any `__xa_contract_assert` or `__xa_contract_check`
/// marker. The worklist holds element forms only, so a list tail such as the `(quasiquote ...)` of
/// `(list quasiquote (let ...))` is never read as a form and skipped with the marker inside it.
[[nodiscard]] AlVal xa_ref_has_assert_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xa_ref_has_assert_p(al_tail(stk));
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    const auto hd = al_head(x);
    if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("quasiquote"))) {
      return xa_ref_has_assert_p(rem);
    } else if (al_eq(hd, al_sym("__xa_contract_assert")) || al_eq(hd, al_sym("__xa_contract_check"))) {
      return true;
    } else if (al_is_sym(hd) && (!al_is_null(hd)) && (xa_ref_lam_head_kind(hd) == int64_t{1})) {
      return xa_ref_has_assert_p(rem);
    } else {
      const auto rem1 = xa_ref_lam_push_spine(al_tail(x), rem);
      return xa_ref_has_assert_p(al_if(al_is_pair(hd), [&]() { return al_cons(hd, rem1); }, [&]() { return rem1; }));
    }
  }
}

/// Explicit-stack post-order walk lowering every `(__xa_contract_assert pred msg)` marker to an active
/// `(if pred nil (__xa_contract_fail msg))` check when `check-p` is non-nil, or erasing it to `nil` otherwise, and
/// every `__xa_contract_check` write-check marker through `xa-ref-lower-check`. `elem` marks an element form: only one
/// is a quoted datum or a marker, never a list tail.
[[nodiscard]] AlVal xa_ref_lower_assert_ev(auto x, auto check_p, auto elem, auto kstk) {
  if (al_is_null(al_is_pair(x))) {
    return xa_ref_lower_assert_cont(x, check_p, kstk);
  } else if (al_truthy(elem) &&
    al_is_sym(al_head(x)) &&
    al_truthy(xa_str_in(xa_ref_low(al_head(x)), "quote", "quasiquote"))) {
    return xa_ref_lower_assert_cont(x, check_p, kstk);
  } else {
    return xa_ref_lower_assert_ev(
      al_head(x),
      check_p,
      true,
      al_cons(al_list(int64_t{0}, al_tail(x), elem), kstk)
    );
  }
}

/// Continuation machine of `xa-ref-lower-assert-ev`, rewriting completed `__xa_contract_assert` and
/// `__xa_contract_check` element nodes.
[[nodiscard]] AlVal xa_ref_lower_assert_cont(auto val, auto check_p, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    if (al_equal(al_head(fr), int64_t{0})) {
      return xa_ref_lower_assert_ev(
        al_nth(int64_t{1}, fr),
        check_p,
        nullptr,
        al_cons(al_list(int64_t{1}, val, al_nth(int64_t{2}, fr)), rem)
      );
    } else {
      const auto node = al_cons(al_nth(int64_t{1}, fr), val);
      const auto out = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{2}, fr)) &&
          al_is_sym(al_head(node)) &&
          al_equal(al_str(al_head(node)), "__xa_contract_assert") &&
          al_is_pair(al_tail(node)) &&
          al_is_pair(al_tail(al_tail(node)))) {
          if (al_truthy(check_p)) {
            return al_list(
              al_sym("if"),
              al_nth(int64_t{1}, node),
              nullptr,
              al_list(al_sym("__xa_contract_fail"), al_nth(int64_t{2}, node))
            );
          } else {
            return nullptr;
          }
        } else if (al_truthy(al_nth(int64_t{2}, fr)) &&
          al_is_sym(al_head(node)) &&
          al_equal(al_str(al_head(node)), "__xa_contract_check") &&
          al_truthy(xa_asm_proper_list_p(node)) &&
          al_equal(xa_list_len(node), int64_t{5})) {
          return xa_ref_lower_check(node, check_p);
        } else {
          return node;
        }
      }();
      return xa_ref_lower_assert_cont(out, check_p, rem);
    }
  }
}

/// Lowers one `(__xa_contract_check expr var pred msg)` write-check marker: under `--check-contracts` the value is
/// bound once to `var` and returned only when `pred` holds, otherwise the marker erases to `expr` itself.
[[nodiscard]] AlVal xa_ref_lower_check(auto node, auto check_p) {
  if (al_truthy(check_p)) {
    return al_list(
      al_sym("let"),
      al_list(al_list(al_nth(int64_t{2}, node), al_nth(int64_t{1}, node))),
      al_list(
        al_sym("if"),
        al_nth(int64_t{3}, node),
        al_nth(int64_t{2}, node),
        al_list(al_sym("__xa_contract_fail"), al_nth(int64_t{4}, node))
      )
    );
  } else {
    return al_nth(int64_t{1}, node);
  }
}

/// Entry point lowering `__xa_contract_assert` markers inside `x` only when the fast pre-scan finds one.
[[nodiscard]] AlVal xa_ref_lower_asserts(auto x, auto check_p) {
  if (al_truthy(xa_ref_has_assert_p(al_list(x)))) {
    return xa_ref_lower_assert_ev(x, check_p, true, nullptr);
  } else {
    return x;
  }
}

/// `xa-ref-lower-asserts` over each expression of a contract clause list (`requires`, `ensures`, `decreases` and the
/// inline parameter and return refinements folded into them), in order. A refined typed `let` or `bind` inside a
/// contract, or inside an alias predicate a contract carries, leaves its marker there: lowering only the body spliced
/// the bare marker into every `--check-contracts` build ("Unbound variable: __xa_contract_assert").
[[nodiscard]] AlVal xa_ref_lower_assert_list(auto xs, auto check_p, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else {
    return xa_ref_lower_assert_list(
      al_tail(xs),
      check_p,
      al_cons(xa_ref_lower_asserts(al_head(xs), check_p), acc)
    );
  }
}

/// Parses a decimal non-negative integer string `s` starting at `idx`, returning the integer value.
[[nodiscard]] AlVal xa_parse_uint_str(auto s, auto idx, auto acc) {
  if (idx >= al_len(s)) {
    return acc;
  } else {
    const auto c = (al_at_c<0>(al_sub(s, idx, (idx + int64_t{1}))) - int64_t{48});
    if ((c >= int64_t{0}) && (c <= int64_t{9})) {
      return xa_parse_uint_str(s, (idx + int64_t{1}), ((acc * int64_t{10}) + c));
    } else {
      return acc;
    }
  }
}

