// [Alien pure view (cpp) | 173 fns, 0 structs | 0 effectful]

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) + AlVal(b); }
}
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}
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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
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

[[nodiscard]] AlVal xan_t12_merge_names(auto ns, auto acc);
[[nodiscard]] AlVal xan_t12_case_add_cov(auto ks, auto cov);
[[nodiscard]] AlVal xan_t12_narrow_sym_eq_loop(auto v, auto nm, auto polarity, auto ests, auto acc);
[[nodiscard]] AlVal xan_t12_len_tvars(auto tys, auto tp_set, auto acc);
[[nodiscard]] AlVal xan_t12_first_member(auto xs, auto ys);
[[nodiscard]] AlVal xan_t12_bind_len_loop(auto lvs, auto bind);
[[nodiscard]] AlVal xan_t12_call_float_check(auto nv, auto ptypes, auto args, auto tp_set, auto denv, auto fname);
[[nodiscard]] AlVal xan_t12_pred_free_bad(auto stk, auto binder);
[[nodiscard]] AlVal xan_t12_subst_let_binds(auto bs, auto binder, auto subj, auto is_star, auto shad, auto acc);
[[nodiscard]] AlVal xan_t12_subst_pred_list(auto preds, auto binder, auto subj, auto acc);
[[nodiscard]] AlVal xan_t12_wrap_symset_field(auto ef);
[[nodiscard]] AlVal xan_t12_ref_k_p(auto k);
[[nodiscard]] AlVal xan_t12_kind_has_inv_p(auto k, auto smap, auto dmap);
[[nodiscard]] AlVal xan_t12_defuns_collect_inv_adts(auto defuns, auto dmap, auto acc);
[[nodiscard]] AlVal xan_t12_walk_eff_expr(auto e, auto bnd, auto sopmap, auto vmap, auto inv_adts, auto inv_fns, auto fname);
[[nodiscard]] AlVal xan_t12_bad_binder_p(auto b, auto tmap, auto amap, auto own);
[[nodiscard]] AlVal xan_t14_fspec_ftys(auto fs, auto acc);
[[nodiscard]] AlVal xan_t14_inv_types(auto smap, auto dmap);
[[nodiscard]] AlVal xan_t14_kind_inv_in_p(auto stk, auto inv_set);
[[nodiscard]] AlVal xan_t14_slots_inv_p(auto ks, auto inv_set);
[[nodiscard]] AlVal xan_t14_utd_inv_loop(auto aks, auto aids, auto evs, auto pkinds, auto inv_set, auto what);

/// Recognize any one-argument (quote X) form in type position so a non-symbol datum such as '3 or '(a b) is
/// diagnosed as a bad singleton symbol type instead of falling through to the generic invalid-type message.
/// Wave-T12 resource bounds. A closed symbol union is sorted by insertion and a refinement's predicates each
/// become a contract clause, so both are quadratic in the pipeline downstream: cap them so a pathological
/// annotation fails closed with a clear message instead of running the verifier out of time.
[[nodiscard]] AlVal xan_t12_max_union_arms() {
  return int64_t{512};
}

/// Longest chain of refinement aliases that may be closed over, matching the depth cap alien-lean and
/// alien-opt already apply to alias chains.
[[nodiscard]] AlVal xan_t12_max_ref_depth() {
  return int64_t{32};
}

/// Most predicates one refinement may declare, each of which becomes its own implicit contract clause.
[[nodiscard]] AlVal xan_t12_max_ref_preds() {
  return int64_t{64};
}

[[nodiscard]] AlVal xan_t12_quoted_p(auto x) {
  return al_and(
    al_is_pair(x),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(x),
        [&]() -> AlVal {
          return (al_eq(al_head(x), al_sym("quote")) && (xan_proper_list_len(al_tail(x)) == int64_t{1}));
        }
      );
    }
  );
}

/// A singleton symbol literal type 'ok: a quoted real symbol with a non-empty name, never nil, t, a list, a
/// string or a number, matching the Wave-T12 grammar lock.
[[nodiscard]] AlVal xan_t12_symlit_p(auto x) {
  return al_and(
    xan_t12_quoted_p(x),
    [&]() -> AlVal {
      return al_and(
        xan_name_sym_p(al_head(al_tail(x))),
        [&]() -> AlVal {
          return (al_len(al_str(al_head(al_tail(x)))) > int64_t{0});
        }
      );
    }
  );
}

/// Member name of a singleton symbol literal type, case-folded exactly as the reader interns symbols.
[[nodiscard]] AlVal xan_t12_symlit_name(auto x) {
  return al_string_downcase(al_str(al_head(al_tail(x))));
}

/// True when at least one arm of a union is a quoted form, which switches the union onto the singleton-symbol path.
[[nodiscard]] AlVal xan_t12_any_quoted_p(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xan_t12_quoted_p(al_head(xs)))) {
    return true;
  } else {
    return xan_t12_any_quoted_p(al_tail(xs));
  }
}

/// True when every quoted arm of a union is a well-formed singleton symbol literal; non-quoted arms pass through.
[[nodiscard]] AlVal xan_t12_quoted_arms_ok_p(auto xs) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_truthy(xan_t12_quoted_p(al_head(xs))) && (!al_truthy(xan_t12_symlit_p(al_head(xs))))) {
    return nullptr;
  } else {
    return xan_t12_quoted_arms_ok_p(al_tail(xs));
  }
}

/// Collect the sorted de-duplicated member names of a type's singleton symbol arms, failing closed on a repeat so
/// a union can never silently drop an arm.
[[nodiscard]] AlVal xan_t12_symlit_names(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_cons(true, acc);
  } else if (xan_proper_list_len(acc) > xan_t12_max_union_arms()) {
    return al_cons(nullptr, al_cat("Singleton symbol union exceeds the ", al_str(xan_t12_max_union_arms()), " arm cap"));
  } else if (!al_truthy(xan_t12_symlit_p(al_head(xs)))) {
    return xan_t12_symlit_names(al_tail(xs), acc);
  } else {
    const auto nm = xan_t12_symlit_name(al_head(xs));
    if (al_truthy(al_member(nm, acc))) {
      return al_cons(nullptr, al_cat("Duplicate singleton symbol union arm '", nm, "'"));
    } else {
      return xan_t12_symlit_names(al_tail(xs), xan_insert_str_sorted(nm, acc));
    }
  }
}

/// Drop the singleton symbol arms of a union so the pre-existing ordinary member validator sees only ordinary types.
[[nodiscard]] AlVal xan_t12_drop_quoted(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xan_t12_drop_quoted(
      al_tail(xs),
      al_if(al_truthy(xan_t12_quoted_p(al_head(xs))), [&]() { return acc; }, [&]() { return al_cons(al_head(xs), acc); })
    );
  }
}

/// Gate the singleton symbol arms of a (or ...) type: every quoted arm must be a real symbol literal, the arms
/// must be pairwise distinct, and they are only admitted where the caller discharges the membership fact
/// (parameter, return, field and alias positions, never nested inside a container).
[[nodiscard]] AlVal xan_t12_or_symlits_ok_p(auto xs, auto allow_symlit) {
  if (!al_truthy(xan_t12_any_quoted_p(xs))) {
    return true;
  } else {
    return al_and(
      (!al_is_null(allow_symlit)),
      [&]() -> AlVal {
        return al_and(
          xan_t12_quoted_arms_ok_p(xs),
          [&]() -> AlVal {
            return (!(al_is_null(al_head(xan_t12_symlit_names(xs, nullptr)))));
          }
        );
      }
    );
  }
}

/// True for a type expression that is exactly a CLOSED singleton symbol union: 'ok, or an (or ...) whose arms are
/// all singleton symbol literals. Only a closed union carries a membership fact and drives case exhaustiveness.
[[nodiscard]] AlVal xan_t12_closed_symset_type_p(auto ty) {
  if (al_truthy(xan_t12_symlit_p(ty))) {
    return true;
  } else if (al_is_pair(ty) &&
    al_truthy(xan_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "or") &&
    (xan_proper_list_len(al_tail(ty)) >= int64_t{2})) {
    return al_and(
      xan_t12_quoted_arms_ok_p(al_tail(ty)),
      [&]() -> AlVal {
        return (al_is_null(xan_t12_drop_quoted(al_tail(ty), nullptr)) &&
          (!(al_is_null(al_head(xan_t12_symlit_names(al_tail(ty), nullptr))))));
      }
    );
  } else {
    return nullptr;
  }
}

/// Sorted de-duplicated member names of a closed singleton symbol type, or nil when the type is not one.
[[nodiscard]] AlVal xan_t12_closed_symset_names(auto ty) {
  if (al_truthy(xan_t12_symlit_p(ty))) {
    return al_list(xan_t12_symlit_name(ty));
  } else if (al_truthy(xan_t12_closed_symset_type_p(ty))) {
    const auto r = xan_t12_symlit_names(al_tail(ty), nullptr);
    if (al_is_null(al_head(r))) {
      return nullptr;
    } else {
      return al_tail(r);
    }
  } else {
    return nullptr;
  }
}

/// Build the internal singleton-symbol-union kind from an already sorted de-duplicated member-name list.
[[nodiscard]] AlVal xan_t12_symset_kind(auto names) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    return al_cons(al_sym("symset"), names);
  }
}

/// True for a singleton-symbol-union semantic kind: declared `(symset "a" ...)` or inferred/narrowed `(symset-inf "a" ...)`.
[[nodiscard]] AlVal xan_t12_symset_k_p(auto k) {
  return (al_is_pair(k) &&
    (al_eq(al_head(k), al_sym("symset")) || al_eq(al_head(k), al_sym("symset-inf"))) &&
    al_is_pair(al_tail(k)) &&
    al_is_str(al_head(al_tail(k))));
}

/// True when a singleton-symbol-union kind comes from inference or flow narrowing rather than a declared annotation.
[[nodiscard]] AlVal xan_t12_symset_inf_p(auto k) {
  return (al_is_pair(k) &&
    al_eq(al_head(k), al_sym("symset-inf")) &&
    al_is_pair(al_tail(k)) &&
    al_is_str(al_head(al_tail(k))));
}

/// A singleton-symbol-union value is exactly a symbol at runtime, so every runtime value-shape query views one as
/// a plain sym; the closed membership refinement rides on the implicit requires fact, never on the runtime shape.
[[nodiscard]] AlVal xan_t12_sym_view(auto k) {
  if (al_truthy(xan_t12_symset_k_p(k))) {
    return al_sym("sym");
  } else {
    return k;
  }
}

/// Semantic kind of a quoted symbol literal VALUE: an inferred singleton set holding that symbol, so a literal
/// flows into a declared singleton or closed-union type while staying open under a catch-all `case`.
[[nodiscard]] AlVal xan_t12_sym_lit_kind(auto qv) {
  if (al_truthy(xan_name_sym_p(qv))) {
    return al_cons(al_sym("symset-inf"), al_list(al_string_downcase(al_str(qv))));
  } else {
    return al_sym("sym");
  }
}

/// True when every member of one sorted name list also appears in the other, the only direction along which a
/// singleton symbol union flows into another.
[[nodiscard]] AlVal xan_t12_names_subset_p(auto as, auto bs) {
  if (al_is_null(as)) {
    return true;
  } else if (al_truthy(al_member(al_head(as), bs))) {
    return xan_t12_names_subset_p(al_tail(as), bs);
  } else {
    return nullptr;
  }
}

/// Collect the member names of every symset kind in a flattened union member list, merged and sorted.
[[nodiscard]] AlVal xan_t12_collect_symset_names(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_truthy(xan_t12_symset_k_p(al_head(ks)))) {
    return xan_t12_collect_symset_names(
      al_tail(ks),
      xan_t12_merge_names(al_tail(al_head(ks)), acc)
    );
  } else {
    return xan_t12_collect_symset_names(al_tail(ks), acc);
  }
}

/// Fold one sorted name list into another, keeping the result sorted and de-duplicated.
[[nodiscard]] AlVal xan_t12_merge_names(auto ns, auto acc) {
  if (al_is_null(ns)) {
    return acc;
  } else {
    return xan_t12_merge_names(al_tail(ns), xan_insert_str_sorted(al_head(ns), acc));
  }
}

/// Drop every symset member from a flattened union member list, preserving the order of the ordinary members.
[[nodiscard]] AlVal xan_t12_drop_symsets(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xan_t12_drop_symsets(
      al_tail(ks),
      al_if(al_truthy(xan_t12_symset_k_p(al_head(ks))), [&]() { return acc; }, [&]() { return al_cons(al_head(ks), acc); })
    );
  }
}

/// Merge every singleton-symbol member of a flattened union into ONE symset kind, so a closed union collapses to a
/// single symset and a mixed union such as (or 'ok str) keeps exactly one symset member beside its ordinary ones.
[[nodiscard]] AlVal xan_t12_merge_symsets(auto ks) {
  const auto names = xan_t12_collect_symset_names(ks, nullptr);
  if (al_is_null(names)) {
    return ks;
  } else {
    return al_cons(al_cons(al_sym("symset"), names), xan_t12_drop_symsets(ks, nullptr));
  }
}

/// Build the eq test one union arm contributes to a subject's membership fact.
[[nodiscard]] AlVal xan_t12_sym_eq(auto subj, auto nm) {
  return al_list(al_sym("eq"), subj, al_list(al_sym("quote"), al_sym(nm)));
}

/// Build the per-arm eq tests of a closed union's membership fact, in sorted member order.
[[nodiscard]] AlVal xan_t12_sym_eqs(auto subj, auto names, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xan_t12_sym_eqs(
      subj,
      al_tail(names),
      al_cons(xan_t12_sym_eq(subj, al_head(names)), acc)
    );
  }
}

/// Build the membership fact a closed singleton symbol type asserts about a subject term: a single eq test, or the
/// disjunction of the eq tests of the union's arms. This is the whole proof content of feature #4.
[[nodiscard]] AlVal xan_t12_symset_fact(auto subj, auto names) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_is_null(al_tail(names))) {
    return xan_t12_sym_eq(subj, al_head(names));
  } else {
    return al_cons(al_sym("or"), xan_t12_sym_eqs(subj, names, nullptr));
  }
}

/// Membership fact contributed by one declared type when it is a closed singleton symbol type, else nil.
[[nodiscard]] AlVal xan_t12_symset_type_fact(auto ty, auto subj) {
  const auto ns = xan_t12_closed_symset_names(ty);
  if (al_is_null(ns)) {
    return nullptr;
  } else {
    return xan_t12_symset_fact(subj, ns);
  }
}

/// Collect, in parameter order, the membership facts a pure function's singleton symbol parameter types assume,
/// mirroring the literal length index: the entry guard establishes them, so assuming them is sound.
[[nodiscard]] AlVal xan_t12_symset_param_facts(auto names, auto types, auto acc) {
  if (al_is_null(names) || al_is_null(types)) {
    return al_reverse(acc);
  } else {
    const auto f = xan_t12_symset_type_fact(al_head(types), al_head(names));
    return xan_t12_symset_param_facts(
      al_tail(names),
      al_tail(types),
      al_if(al_is_null(f), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
    );
  }
}

/// Build the membership obligation a singleton symbol return type adds, so the result is PROVEN to be a member of
/// the declared union rather than assumed.
[[nodiscard]] AlVal xan_t12_symset_ret_ens(auto ty) {
  const auto f = xan_t12_symset_type_fact(ty, al_sym("result"));
  if (al_is_null(f)) {
    return nullptr;
  } else {
    return al_list(f);
  }
}

/// True for a case clause head that is the catch-all marker t or else, which always satisfies coverage.
[[nodiscard]] AlVal xan_t12_case_default_p(auto keys) {
  return (al_eq(keys, al_sym("else")) || al_eq(keys, true));
}

/// Normalize one case clause head into its list of literal key datums, matching the reader's key-list form.
[[nodiscard]] AlVal xan_t12_case_key_list(auto keys) {
  if (al_is_pair(keys)) {
    return keys;
  } else if (al_is_null(keys)) {
    return nullptr;
  } else {
    return al_list(keys);
  }
}

/// True when any clause of a case is the t/else catch-all.
[[nodiscard]] AlVal xan_t12_case_has_default_p(auto cls) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else if (al_is_pair(al_head(cls)) && al_truthy(xan_t12_case_default_p(al_head(al_head(cls))))) {
    return true;
  } else {
    return xan_t12_case_has_default_p(al_tail(cls));
  }
}

/// Reject every case key that can never match a symbol-kinded scrutinee. A quoted key is the two-element LIST
/// (quote s) at runtime (case keys are unevaluated datums), so it never equals a symbol: it is named explicitly so
/// the author writes the bare key instead of getting a vacuously unreachable arm.
[[nodiscard]] AlVal xan_t12_case_check_keys(auto ks, auto names) {
  if (!al_is_pair(ks)) {
    return al_cons(true, nullptr);
  } else if (al_truthy(xan_t12_quoted_p(al_head(ks)))) {
    return al_cons(nullptr, al_cat("Quoted-symbol case key ", al_str(al_head(ks)), " can never match a symbol scrutinee (case keys are literal datums, so it is the list (quote ", al_str(al_head(al_tail(al_head(ks)))), ")); write the bare key (", al_str(al_head(al_tail(al_head(ks)))), " ...)"));
  } else if (!al_is_sym(al_head(ks))) {
    return al_cons(nullptr, al_cat("Case key ", al_str(al_head(ks)), " can never match a symbol scrutinee"));
  } else if ((!al_is_null(names)) &&
    (!(al_truthy(al_member(al_string_downcase(al_str(al_head(ks))), names))))) {
    return al_cons(nullptr, al_cat("Unreachable case arm: key '", al_str(al_head(ks)), "' is not a member of the closed symbol union of the scrutinee"));
  } else {
    return xan_t12_case_check_keys(al_tail(ks), names);
  }
}

/// Validate every non-default clause of a case over a symbol-kinded scrutinee and accumulate the covered members.
[[nodiscard]] AlVal xan_t12_case_scan_clauses(auto cls, auto names, auto cov) {
  if (!al_is_pair(cls)) {
    return al_cons(true, cov);
  } else {
    const auto cl = al_head(cls);
    if ((!al_is_pair(cl)) || al_truthy(xan_t12_case_default_p(al_head(cl)))) {
      return xan_t12_case_scan_clauses(al_tail(cls), names, cov);
    } else {
      return xan_let_ok(
        (_k(xan_t12_case_check_keys(xan_t12_case_key_list(al_head(cl)), names)))(),
        xan_t12_case_scan_clauses(
          al_tail(cls),
          names,
          xan_t12_case_add_cov(xan_t12_case_key_list(al_head(cl)), cov)
        )
      );
    }
  }
}

/// Record the union members one clause's key list covers.
[[nodiscard]] AlVal xan_t12_case_add_cov(auto ks, auto cov) {
  if (!al_is_pair(ks)) {
    return cov;
  } else {
    return xan_t12_case_add_cov(
      al_tail(ks),
      al_if(al_is_sym(al_head(ks)), [&]() { return al_cons(al_string_downcase(al_str(al_head(ks))), cov); }, [&]() { return cov; })
    );
  }
}

/// Name the first member of a closed union no arm covers, or nil when the case is exhaustive.
[[nodiscard]] AlVal xan_t12_case_missing(auto names, auto cov) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_truthy(al_member(al_head(names), cov))) {
    return xan_t12_case_missing(al_tail(names), cov);
  } else {
    return al_head(names);
  }
}

/// Enforce feature #4's case rules on a scrutinee of symbol kind: declared 2+ member unions keep the
/// unreachable-arm check even under a `t`/`else` catch-all, while inferred/narrowed unions (`symset-inf`) and
/// lone singletons stay open under a catch-all (still rejecting quoted keys and enforcing coverage without one).
[[nodiscard]] AlVal xan_t12_case_symset_check(auto cls, auto sk) {
  const auto k = xan_strip_utd(sk);
  if (al_truthy(xan_t12_symset_k_p(k))) {
    const auto hasdef = xan_t12_case_has_default_p(cls);
    const auto isopen = al_and(
      hasdef,
      [&]() -> AlVal {
        return al_or(
          xan_t12_symset_inf_p(k),
          [&]() -> AlVal {
            return (!al_is_pair(al_tail(al_tail(k))));
          }
        );
      }
    );
    const auto chk_names = al_if(al_truthy(isopen), [&]() { return nullptr; }, [&]() { return al_tail(k); });
    return xan_let_ok(
      (cv(xan_t12_case_scan_clauses(cls, chk_names, nullptr)))(),
      [&]() -> AlVal {
        const auto miss = al_if(al_truthy(hasdef), [&]() { return nullptr; }, [&]() { return xan_t12_case_missing(al_tail(k), cv); });
        if (al_is_null(miss)) {
          return al_cons(true, nullptr);
        } else {
          return al_cons(nullptr, al_cat("Non-exhaustive case over closed symbol union: no arm covers '", miss, "' and there is no t/else arm"));
        }
      }()
    );
  } else if (al_eq(k, al_sym("sym"))) {
    return xan_t12_case_scan_clauses(cls, nullptr, nullptr);
  } else {
    return al_cons(true, nullptr);
  }
}

/// Drop one symbol name from a sorted symset member list, used by false-branch `(eq x 'nm)` narrowing.
[[nodiscard]] AlVal xan_t12_drop_sym_name(auto ms, auto nm, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ms), nm)) {
    return xan_t12_drop_sym_name(al_tail(ms), nm, acc);
  } else {
    return xan_t12_drop_sym_name(al_tail(ms), nm, al_cons(al_head(ms), acc));
  }
}

/// Narrow one symbol-kinded variable binding under `(eq v 'nm)` / `(equal v 'nm)` and branch polarity.
[[nodiscard]] AlVal xan_t12_narrow_sym_kind(auto k, auto nm, auto polarity) {
  const auto utd = xan_utd_p(k);
  const auto bk = xan_strip_utd(k);
  const auto isopt = (al_is_pair(bk) && al_eq(al_head(bk), al_sym("opt")));
  const auto in = al_if(al_truthy(isopt), [&]() { return al_tail(bk); }, [&]() { return bk; });
  if (al_truthy(xan_t12_symset_k_p(in))) {
    const auto ms = al_tail(in);
    if (al_truthy(polarity)) {
      if (al_truthy(al_member(nm, ms))) {
        const auto nk = al_list(al_sym("symset-inf"), nm);
        if (al_truthy(utd)) {
          return al_cons(al_sym("utd"), nk);
        } else {
          return nk;
        }
      } else {
        return k;
      }
    } else {
      const auto rest = xan_t12_drop_sym_name(ms, nm, nullptr);
      if (al_is_null(rest)) {
        return k;
      } else {
        const auto nk0 = al_cons(al_sym("symset-inf"), rest);
        const auto nk1 = al_if(al_truthy(isopt), [&]() { return al_cons(al_sym("opt"), nk0); }, [&]() { return nk0; });
        if (al_truthy(utd)) {
          return al_cons(al_sym("utd"), nk1);
        } else {
          return nk1;
        }
      }
    }
  } else if (al_truthy(polarity) && al_eq(in, al_sym("sym"))) {
    const auto nk = al_list(al_sym("symset-inf"), nm);
    if (al_truthy(utd)) {
      return al_cons(al_sym("utd"), nk);
    } else {
      return nk;
    }
  } else {
    return k;
  }
}

/// Narrow a local variable in `(env . state)` pairs through an `(eq v 's)` / `(equal 's v)` test.
[[nodiscard]] AlVal xan_t12_narrow_sym_eq_ests(auto a, auto b, auto polarity, auto ests, auto acc) {
  const auto v = [&]() -> AlVal {
    if (al_is_sym(a) && al_truthy(xan_t12_symlit_p(b))) {
      return a;
    } else if (al_is_sym(b) && al_truthy(xan_t12_symlit_p(a))) {
      return b;
    } else {
      return nullptr;
    }
  }();
  const auto nm = [&]() -> AlVal {
    if (al_is_sym(a) && al_truthy(xan_t12_symlit_p(b))) {
      return xan_t12_symlit_name(b);
    } else if (al_is_sym(b) && al_truthy(xan_t12_symlit_p(a))) {
      return xan_t12_symlit_name(a);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(v) || al_is_null(nm)) {
    return ests;
  } else {
    return xan_t12_narrow_sym_eq_loop(v, nm, polarity, ests, acc);
  }
}

/// Worker rewriting `v`'s kind in each `(env . state)` pair.
[[nodiscard]] AlVal xan_t12_narrow_sym_eq_loop(auto v, auto nm, auto polarity, auto ests, auto acc) {
  if (al_is_null(ests)) {
    return al_reverse(acc);
  } else {
    const auto es = al_head(ests);
    const auto env = al_head(es);
    const auto st = al_tail(es);
    if (!(al_has(env, v))) {
      return xan_t12_narrow_sym_eq_loop(v, nm, polarity, al_tail(ests), al_cons(es, acc));
    } else {
      const auto bk = al_get(env, v);
      const auto nk = xan_t12_narrow_sym_kind(al_tail(bk), nm, polarity);
      return xan_t12_narrow_sym_eq_loop(
        v,
        nm,
        polarity,
        al_tail(ests),
        al_cons(al_cons(al_put(env, v, al_cons(al_head(bk), nk)), st), acc)
      );
    }
  }
}

/// Every implicit entry assumption a pure function's parameter types contribute, in declaration order: the
/// Wave-T9B literal length indexes first, then the Wave-T12 singleton symbol memberships.
[[nodiscard]] AlVal xan_t12_implicit_param_facts(auto names, auto types) {
  return xan_append_fast(
    xan_tylen_param_facts(names, types, nullptr),
    xan_t12_symset_param_facts(names, types, nullptr)
  );
}

/// Every implicit return obligation a function's return type contributes, so each is PROVEN, never assumed.
[[nodiscard]] AlVal xan_t12_implicit_ret_ens(auto ty) {
  return xan_append_fast(xan_tylen_ret_ens(ty), xan_t12_symset_ret_ens(ty));
}

/// Term kinds the kernel compares structurally must never distinguish a closed singleton symbol union or refined
/// ADT type argument from the runtime kind it refines: the refinement lives in path hypotheses, never in a term's
/// runtime kind, so refined and unrefined values stay congruent in the SMT term table.
[[nodiscard]] AlVal xan_t12_term_kind_view(auto k) {
  if (al_truthy(xan_t12_symset_k_p(k))) {
    return al_sym("sym");
  } else if (al_truthy(xan_t12_ref_k_p(k))) {
    return xan_t12_term_kind_view(al_head(al_tail(k)));
  } else if (!al_is_pair(k)) {
    return k;
  } else {
    return al_cons(xan_t12_term_kind_view(al_head(k)), xan_t12_term_kind_view(al_tail(k)));
  }
}

/// A length slot the verifier admits in a validated type: today's literal index, or a Wave-T12 length VARIABLE
/// bound by the enclosing generic def/def- header. A free symbol is rejected, so no length is ever unanchored.
[[nodiscard]] AlVal xan_t12_tylen_slot_p(auto x, auto tp_set) {
  return al_or(
    xan_tylen_lit_p(x),
    [&]() -> AlVal {
      return al_or(
        al_and(
          xan_name_sym_p(x),
          [&]() -> AlVal {
            return ((!al_is_null(tp_set)) && al_has(tp_set, x));
          }
        ),
        [&]() -> AlVal {
          return xan_t21c_lin_slot_p(x, tp_set);
        }
      );
    }
  );
}

/// Length slot as seen when canonicalizing an ALREADY VALIDATED type into a kind, where the binding scope is no
/// longer available: the length never enters the kind, so admitting any bound name here loses nothing.
[[nodiscard]] AlVal xan_t12_tylen_slot_k_p(auto x) {
  return al_or(
    xan_tylen_lit_p(x),
    [&]() -> AlVal {
      return al_or(xan_name_sym_p(x), [&]() -> AlVal { return xan_t21c_lin_shape_p(x); });
    }
  );
}

/// The top-level length index expression of a length-indexed vector type, or nil when the type carries none.
[[nodiscard]] AlVal xan_t12_tylen_index(auto ty) {
  if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return nullptr;
  } else {
    const auto bs = xan_unbang_type_str(al_head(ty));
    const auto n = xan_proper_list_len(al_tail(ty));
    if (al_equal(bs, "vec") && (n == int64_t{2})) {
      return al_nth(int64_t{2}, ty);
    } else if (al_truthy(xan_packed_vec_base_p(bs)) && (n == int64_t{1})) {
      return al_head(al_tail(ty));
    } else {
      return nullptr;
    }
  }
}

/// True when a type's top-level length index is a literal, which keeps today's exact Wave-T9B behaviour and
/// today's exact error messages (including the hard float-lane rejection).
[[nodiscard]] AlVal xan_t12_tylen_literal_index_p(auto ty) {
  return xan_tylen_lit_p(xan_t12_tylen_index(ty));
}

/// The length VARIABLE a type's top-level index names, or nil when the index is literal, absent or unbound.
[[nodiscard]] AlVal xan_t12_tylen_var(auto ty, auto tp_set) {
  const auto ix = xan_t12_tylen_index(ty);
  if (al_truthy(xan_name_sym_p(ix)) && (!al_is_null(tp_set)) && al_has(tp_set, ix)) {
    return ix;
  } else {
    return nullptr;
  }
}

/// The length builtin modelling a length-indexed type's base, or nil for the unmodelled float lanes.
[[nodiscard]] AlVal xan_t12_tylen_op(auto ty) {
  if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    return xan_tylen_len_op(xan_unbang_type_str(al_head(ty)));
  } else {
    return nullptr;
  }
}

/// Drop the top-level length index from a type so the remaining positions can be scanned for ordinary type
/// parameter uses; this is how a header symbol used as BOTH a length and an element type is caught.
[[nodiscard]] AlVal xan_t12_strip_len_index(auto ty) {
  if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return ty;
  } else {
    const auto bs = xan_unbang_type_str(al_head(ty));
    const auto n = xan_proper_list_len(al_tail(ty));
    if (al_equal(bs, "vec") && (n == int64_t{2})) {
      return al_list(al_head(ty), al_head(al_tail(ty)));
    } else if (al_truthy(xan_packed_vec_base_p(bs)) && (n == int64_t{1})) {
      return al_list(al_head(ty));
    } else {
      return ty;
    }
  }
}

/// Collect every bound type parameter a type expression mentions, with an explicit stack so deep types are safe.
[[nodiscard]] AlVal xan_t12_tvars_loop(auto stk, auto tps, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e) && (!(al_is_null(al_member(e, tps))))) {
      return xan_t12_tvars_loop(rem, tps, al_cons(e, acc));
    } else if (al_is_pair(e)) {
      return xan_t12_tvars_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), tps, acc);
    } else {
      return xan_t12_tvars_loop(rem, tps, acc);
    }
  }
}

/// Collect the type parameters a signature uses in ordinary (non length-slot) positions.
[[nodiscard]] AlVal xan_t12_elem_tvars(auto tys, auto tps, auto acc) {
  if (al_is_null(tys)) {
    return acc;
  } else {
    return xan_t12_elem_tvars(
      al_tail(tys),
      tps,
      xan_t12_tvars_loop(al_list(xan_t12_strip_len_index(al_head(tys))), tps, acc)
    );
  }
}

/// Name the first header parameter used BOTH as a vector length index and as an ordinary type parameter, which
/// the Wave-T12 grammar forbids outright, or nil when the signature is clean.
[[nodiscard]] AlVal xan_t12_vlen_tvar_conflict(auto tys, auto tps, auto tp_set) {
  return xan_t12_first_member(
    xan_t12_len_tvars(tys, tp_set, nullptr),
    xan_t12_elem_tvars(tys, tps, nullptr)
  );
}

/// Collect the type parameters a signature uses as top-level vector length indexes.
[[nodiscard]] AlVal xan_t12_len_tvars(auto tys, auto tp_set, auto acc) {
  if (al_is_null(tys)) {
    return acc;
  } else {
    return xan_t12_len_tvars(
      al_tail(tys),
      tp_set,
      xan_t21c_type_len_vars(al_head(tys), tp_set, acc)
    );
  }
}

/// First element of one list that also occurs in the other, or nil when the two are disjoint.
[[nodiscard]] AlVal xan_t12_first_member(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (!(al_is_null(al_member(al_head(xs), ys)))) {
    return al_head(xs);
  } else {
    return xan_t12_first_member(al_tail(xs), ys);
  }
}

/// Collect, in declaration order, the (name . len-op) pairs of the parameters a length variable indexes on a base
/// whose length the verifier models; float lanes are skipped because no fact about them could ever be discharged.
[[nodiscard]] AlVal xan_t12_vlen_anchors(auto names, auto types, auto nv, auto tp_set, auto acc) {
  if (al_is_null(names) || al_is_null(types)) {
    return al_reverse(acc);
  } else {
    const auto v = xan_t12_tylen_var(al_head(types), tp_set);
    const auto op = xan_t12_tylen_op(al_head(types));
    return xan_t12_vlen_anchors(
      al_tail(names),
      al_tail(types),
      nv,
      tp_set,
      al_if(((!al_is_null(v)) && al_eq(v, nv) && (!al_is_null(op))), [&]() { return al_cons(al_cons(al_head(names), op), acc); }, [&]() { return acc; })
    );
  }
}

/// Build the entry length-equality preconditions one length variable contributes: every later indexed parameter
/// must have the same modelled length as the anchor. Only the RELATION is assumed, never an absolute length,
/// which is exactly what the compiler's runtime entry guard establishes.
[[nodiscard]] AlVal xan_t12_vlen_eqs(auto anchor, auto rest, auto acc) {
  if (al_is_null(rest)) {
    return al_reverse(acc);
  } else {
    return xan_t12_vlen_eqs(
      anchor,
      al_tail(rest),
      al_cons(al_list(
        al_sym("="),
        al_list(al_tail(al_head(rest)), al_head(al_head(rest))),
        al_list(al_tail(anchor), al_head(anchor))
      ), acc)
    );
  }
}

/// Build the implicit requires and ensures one length variable of a signature contributes, failing closed when the
/// variable reaches the return type with no modelled anchor parameter to discharge it against.
[[nodiscard]] AlVal xan_t12_vlen_one(auto names, auto types, auto ret_ty, auto nv, auto tp_set, auto ctx) {
  const auto anchors = xan_t12_vlen_anchors(names, types, nv, tp_set, nullptr);
  const auto ret_v = xan_t12_tylen_var(ret_ty, tp_set);
  const auto ret_op = xan_t12_tylen_op(ret_ty);
  const auto ret_has = ((!al_is_null(ret_v)) && al_eq(ret_v, nv));
  if (al_truthy(ret_has) && al_is_null(anchors)) {
    return al_cons(nullptr, al_cat("Length variable '", al_str(nv), "' appears in the return type of ", ctx, " with no modelled anchor parameter to discharge it"));
  } else if (al_truthy(ret_has) && al_is_null(ret_op)) {
    return al_cons(nullptr, al_cat("Length variable '", al_str(nv), "' appears in the return type of ", ctx, " on an unmodelled float lane, where no length obligation can be discharged"));
  } else {
    return al_cons(true, al_cons(xan_t12_vlen_eqs(al_head(anchors), al_tail(anchors), nullptr), [&]() -> AlVal {
      if (al_truthy(ret_has) && (!al_is_null(ret_op))) {
        return al_list(
          al_list(
            al_sym("="),
            al_list(ret_op, al_sym("result")),
            al_list(al_tail(al_head(anchors)), al_head(al_head(anchors)))
          )
        );
      } else {
        return nullptr;
      }
    }()));
  }
}

/// Fold the implicit length contracts of every length variable of a signature into one (requires . ensures) pair.
[[nodiscard]] AlVal xan_t12_vlen_fold(auto names, auto types, auto ret_ty, auto tps, auto tp_set, auto ctx, auto reqs, auto ens) {
  if (al_is_null(tps)) {
    return al_cons(true, al_cons(al_reverse(reqs), al_reverse(ens)));
  } else {
    return xan_let_ok(
      (r(xan_t12_vlen_one(names, types, ret_ty, al_head(tps), tp_set, ctx)))(),
      xan_t12_vlen_fold(
        names,
        types,
        ret_ty,
        al_tail(tps),
        tp_set,
        ctx,
        xan_rev_append(al_head(r), reqs),
        xan_rev_append(al_tail(r), ens)
      )
    );
  }
}

/// Whole-signature entry point for feature #5: reject a header symbol used as both a length index and an element
/// type, then return the implicit length preconditions and the implicit length return obligation.
[[nodiscard]] AlVal xan_t12_vlen_sig_facts(auto names, auto types, auto ret_ty, auto tps, auto ctx) {
  if (al_truthy(xan_t21c_sig_has_compound_p(types, ret_ty))) {
    return xan_t21c_vlen_sig_facts(names, types, ret_ty, tps, xan_mod_bind_syms(tps, AlMap{}), ctx);
  } else if (al_is_null(tps)) {
    return al_cons(true, al_cons(nullptr, nullptr));
  } else {
    const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
    const auto all_tys = al_if(al_is_null(ret_ty), [&]() { return types; }, [&]() { return al_append(types, al_list(ret_ty)); });
    const auto bad = xan_t12_vlen_tvar_conflict(all_tys, tps, tp_set);
    if (!al_is_null(bad)) {
      return al_cons(nullptr, al_cat("Type parameter '", al_str(bad), "' of ", ctx, " is used as both a vector length index and an element type"));
    } else {
      return xan_t12_vlen_fold(names, types, ret_ty, tps, tp_set, ctx, nullptr, nullptr);
    }
  }
}

/// Bind every length-only type parameter of a callee to a placeholder kind so signature instantiation resolves
/// each formal: a length carries no value kind, and its agreement is enforced by the implicit entry precondition
/// plus the static call-site length check, never by kind inference.
[[nodiscard]] AlVal xan_t12_bind_length_tps(auto ptypes, auto ret_ty, auto tps, auto bind) {
  const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
  return xan_t12_bind_len_loop(
    xan_t12_len_tvars(
      al_if(al_is_null(ret_ty), [&]() { return ptypes; }, [&]() { return al_append(ptypes, al_list(ret_ty)); }),
      tp_set,
      nullptr
    ),
    bind
  );
}

/// Seed one placeholder binding per length variable that unification left unconstrained.
[[nodiscard]] AlVal xan_t12_bind_len_loop(auto lvs, auto bind) {
  if (al_is_null(lvs)) {
    return bind;
  } else {
    return xan_t12_bind_len_loop(
      al_tail(lvs),
      al_if(al_has(bind, al_head(lvs)), [&]() { return bind; }, [&]() { return al_put(bind, al_head(lvs), al_sym("int")); })
    );
  }
}

/// Static length descriptor of one caller parameter: a literal length taken from its declared type, or a rigid
/// length variable the caller's own header binds. Anything else stays UNKNOWN and is simply left to the ordinary
/// proof obligation, so an unknown never makes a call pass vacuously.
[[nodiscard]] AlVal xan_t12_caller_descrs(auto names, auto types, auto tp_set, auto acc) {
  if (al_is_null(names) || al_is_null(types)) {
    return acc;
  } else {
    const auto ix = xan_t12_tylen_index(al_head(types));
    const auto d = [&]() -> AlVal {
      if (al_truthy(xan_tylen_lit_p(ix))) {
        return al_cons(al_sym("lit"), ix);
      } else if (al_truthy(xan_name_sym_p(ix)) && (!al_is_null(tp_set)) && al_has(tp_set, ix)) {
        return al_cons(al_sym("rigid"), ix);
      } else {
        return nullptr;
      }
    }();
    return xan_t12_caller_descrs(
      al_tail(names),
      al_tail(types),
      tp_set,
      al_if(al_is_null(d), [&]() { return acc; }, [&]() { return al_put(acc, al_head(names), d); })
    );
  }
}

/// Render a static length descriptor for a call-site mismatch message.
[[nodiscard]] AlVal xan_t12_descr_str(auto d) {
  if (al_eq(al_head(d), al_sym("lit"))) {
    return al_str(al_tail(d));
  } else {
    return al_cat("rigid ", al_str(al_tail(d)));
  }
}

/// Collect the known static descriptors a call site binds to one callee length variable, in argument order.
[[nodiscard]] AlVal xan_t12_call_descrs(auto ptypes, auto args, auto nv, auto tp_set, auto denv, auto acc) {
  if (al_is_null(ptypes) || al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto v = xan_t12_tylen_var(al_head(ptypes), tp_set);
    const auto d = al_if((al_is_sym(al_head(args)) && (!al_is_null(denv)) && al_has(denv, al_head(args))), [&]() { return al_get(denv, al_head(args)); }, [&]() { return nullptr; });
    return xan_t12_call_descrs(
      al_tail(ptypes),
      al_tail(args),
      nv,
      tp_set,
      denv,
      al_if(((!al_is_null(v)) && al_eq(v, nv) && (!al_is_null(d))), [&]() { return al_cons(d, acc); }, [&]() { return acc; })
    );
  }
}

/// Reject a call that would instantiate one length variable two different ways; equality is transitive, so
/// comparing consecutive descriptors is enough to force the whole list to agree.
[[nodiscard]] AlVal xan_t12_descrs_agree(auto ds, auto nv, auto fname) {
  if (al_is_null(ds) || al_is_null(al_tail(ds))) {
    return al_cons(true, nullptr);
  } else if (al_equal(al_head(ds), al_head(al_tail(ds)))) {
    return xan_t12_descrs_agree(al_tail(ds), nv, fname);
  } else {
    return al_cons(nullptr, al_cat("Call to ", al_str(fname), " instantiates length variable '", al_str(nv), "' two different ways: ", xan_t12_descr_str(al_head(ds)), " and ", xan_t12_descr_str(al_head(al_tail(ds)))));
  }
}

/// Check every length variable one call instantiates.
[[nodiscard]] AlVal xan_t12_call_check_tps(auto tps, auto ptypes, auto args, auto tp_set, auto denv, auto fname) {
  if (al_is_null(tps)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (_u(xan_t12_call_float_check(al_head(tps), ptypes, args, tp_set, denv, fname)))(_r(
        xan_t12_descrs_agree(
          xan_t12_call_descrs(ptypes, args, al_head(tps), tp_set, denv, nullptr),
          al_head(tps),
          fname
        )
      )),
      xan_t12_call_check_tps(al_tail(tps), ptypes, args, tp_set, denv, fname)
    );
  }
}

/// Count, for one callee length variable, how many argument positions it binds, how many of those sit on a base
/// whose length the verifier models, and how many arguments have no statically known length descriptor.
[[nodiscard]] AlVal xan_t12_call_lane_stats(auto ptypes, auto args, auto nv, auto tp_set, auto denv, auto total, auto modelled, auto unknown) {
  if (al_is_null(ptypes) || al_is_null(args)) {
    return std::vector<AlVal>{total, modelled, unknown};
  } else {
    const auto v = xan_t12_tylen_var(al_head(ptypes), tp_set);
    if (al_is_null(v) || (!(al_eq(v, nv)))) {
      return xan_t12_call_lane_stats(
        al_tail(ptypes),
        al_tail(args),
        nv,
        tp_set,
        denv,
        total,
        modelled,
        unknown
      );
    } else {
      return xan_t12_call_lane_stats(
        al_tail(ptypes),
        al_tail(args),
        nv,
        tp_set,
        denv,
        al_fx_add(total, int64_t{1}),
        al_if(al_is_null(xan_t12_tylen_op(al_head(ptypes))), [&]() { return modelled; }, [&]() { return al_fx_add(modelled, int64_t{1}); }),
        al_if((al_is_sym(al_head(args)) && (!al_is_null(denv)) && al_has(denv, al_head(args))), [&]() { return unknown; }, [&]() { return al_fx_add(unknown, int64_t{1}); })
      );
    }
  }
}

/// A length variable carried ONLY by unmodelled float lanes contributes no implicit precondition, so no proof
/// obligation would catch a disagreement the static descriptors cannot see. Such a call therefore fails closed
/// unless every argument bound to that variable has a statically known length.
[[nodiscard]] AlVal xan_t12_call_float_check(auto nv, auto ptypes, auto args, auto tp_set, auto denv, auto fname) {
  const auto st = xan_t12_call_lane_stats(
    ptypes,
    args,
    nv,
    tp_set,
    denv,
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  if ((al_at_c<0>(st) >= int64_t{2}) &&
    (al_at_c<1>(st) == int64_t{0}) &&
    (al_at_c<2>(st) > int64_t{0})) {
    return al_cons(nullptr, al_cat("Call to ", al_str(fname), " binds length variable '", al_str(nv), "' only to unmodelled float lanes, where no length obligation exists, and cannot tell the", " argument lengths apart statically"));
  } else {
    return al_cons(true, nullptr);
  }
}

/// Last element of a non-empty proper list, which is a let binding's right-hand side under every spelling.
[[nodiscard]] AlVal xan_t12_last_of(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xan_t12_last_of(al_tail(xs));
  }
}

/// Right-hand sides of a let binding list, which are still scanned for calls under the OUTER environment.
[[nodiscard]] AlVal xan_t12_let_rhss(auto bnds, auto acc) {
  if (!al_is_pair(bnds)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bnds);
    return xan_t12_let_rhss(
      al_tail(bnds),
      al_if((al_is_pair(b) && al_truthy(xan_proper_list_p(b)) && (xan_proper_list_len(b) >= int64_t{2})), [&]() { return al_cons(xan_t12_last_of(b), acc); }, [&]() { return acc; })
    );
  }
}

/// Extend the call-site descriptor environment with let-bound aliases of a parameter, so renaming a vector
/// cannot hide a length disagreement from the static check. Every binding resolves against the OUTER
/// environment, which is exact for `let` and conservative (more UNKNOWN, never less) for `let*`.
[[nodiscard]] AlVal xan_t12_let_denv(auto bnds, auto denv, auto acc) {
  if (!al_is_pair(bnds)) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    return xan_t12_let_denv(
      al_tail(bnds),
      denv,
      [&]() -> AlVal {
        if (al_is_pair(b) &&
          al_truthy(xan_proper_list_p(b)) &&
          (xan_proper_list_len(b) >= int64_t{2}) &&
          al_truthy(xan_name_sym_p(al_head(b))) &&
          al_is_sym(xan_t12_last_of(b)) &&
          (!al_is_null(denv)) &&
          al_has(denv, xan_t12_last_of(b))) {
          return al_put(acc, al_head(b), al_get(denv, xan_t12_last_of(b)));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Check one call form against the callee's length variables.
[[nodiscard]] AlVal xan_t12_check_one_call(auto hd, auto args, auto fnmap, auto denv) {
  const auto d = al_get(fnmap, hd);
  const auto tps = al_at_c<10>(d);
  if (al_is_null(tps)) {
    return al_cons(true, nullptr);
  } else {
    return xan_t12_call_check_tps(
      tps,
      al_at_c<2>(d),
      args,
      xan_mod_bind_syms(tps, AlMap{}),
      denv,
      hd
    );
  }
}

/// Walk a caller's expressions for calls whose length variables the call site would instantiate two different
/// ways. Quoted data is skipped so a datum never looks like a call.
[[nodiscard]] AlVal xan_t12_walk_calls(auto stk, auto fnmap, auto denv) {
  if (al_is_null(stk)) {
    return al_cons(true, nullptr);
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if ((!al_is_pair(e)) || (!al_truthy(xan_proper_list_p(e)))) {
      return xan_t12_walk_calls(rem, fnmap, denv);
    } else if (al_eq(al_head(e), al_sym("quote"))) {
      return xan_t12_walk_calls(rem, fnmap, denv);
    } else if (al_is_sym(al_head(e)) &&
      (al_eq(al_head(e), al_sym("let")) ||
        al_eq(al_head(e), al_sym("let*")) ||
        al_eq(al_head(e), al_sym("par-let"))) &&
      (xan_proper_list_len(e) >= int64_t{2}) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
      return xan_let_ok(
        (_r(xan_t12_walk_calls(xan_t12_let_rhss(al_head(al_tail(e)), nullptr), fnmap, denv)))(_b(
          xan_t12_walk_calls(
            al_tail(al_tail(e)),
            fnmap,
            xan_t12_let_denv(al_head(al_tail(e)), denv, denv)
          )
        )),
        xan_t12_walk_calls(rem, fnmap, denv)
      );
    } else if (al_is_sym(al_head(e)) && (!al_is_null(fnmap)) && al_has(fnmap, al_head(e))) {
      return xan_let_ok(
        (_c(xan_t12_check_one_call(al_head(e), al_tail(e), fnmap, denv)))(),
        xan_t12_walk_calls(xan_append_fast(al_tail(e), rem), fnmap, denv)
      );
    } else {
      return xan_t12_walk_calls(xan_append_fast(e, rem), fnmap, denv);
    }
  }
}

/// Program-wide entry point for the static call-site length-agreement rule of feature #5.
[[nodiscard]] AlVal xan_t12_check_call_vlens(auto defuns, auto fnmap) {
  if (al_is_null(defuns)) {
    return al_cons(true, nullptr);
  } else {
    const auto d = al_head(defuns);
    const auto denv = xan_t12_caller_descrs(
      al_at_c<1>(d),
      al_at_c<2>(d),
      xan_mod_bind_syms(al_at_c<10>(d), AlMap{}),
      AlMap{}
    );
    return xan_let_ok(
      (_b(xan_t12_walk_calls(al_at_c<9>(d), fnmap, denv)))(),
      xan_t12_check_call_vlens(al_tail(defuns), fnmap)
    );
  }
}

/// Type heads that build a container, function or union type: a refinement's Base is never one of them, so this
/// list is what keeps `(pair i64 (vec i64))` from being mistaken for `(Base binder pred)`.
[[nodiscard]] AlVal xan_t12_ctor_head_p(auto s) {
  return al_or(
    al_equal(s, "vec"),
    [&]() -> AlVal {
      return al_or(
        al_equal(s, "vector"),
        [&]() -> AlVal {
          return al_or(
            al_equal(s, "list"),
            [&]() -> AlVal {
              return al_or(
                al_equal(s, "pvec"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(s, "map"),
                    [&]() -> AlVal {
                      return al_or(
                        al_equal(s, "pair"),
                        [&]() -> AlVal {
                          return al_or(
                            al_equal(s, "fn"),
                            [&]() -> AlVal {
                              return al_or(
                                al_equal(s, "function"),
                                [&]() -> AlVal {
                                  return al_or(
                                    al_equal(s, "?"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(s, "or"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(s, "tuple"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(s, "values"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(s, "future"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(s, "pid"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(s, "struct"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(s, "quote"),
                                                                [&]() -> AlVal {
                                                                  return al_or(al_equal(s, "__xan_nom"), [&]() -> AlVal { return xan_packed_vec_base_p(s); });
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
      );
    }
  );
}

/// True when every element of a list is a pair, which is what a refinement's predicate tail must be.
[[nodiscard]] AlVal xan_t12_all_pairs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (!al_is_pair(al_head(xs))) {
    return nullptr;
  } else {
    return xan_t12_all_pairs_p(al_tail(xs));
  }
}

/// Recognize the Wave-T12 refinement shape `(Base binder pred1 pred2 ...)`: a proper list of length >= 3 whose
/// head names an atomic or 0-arity type (never a container head and never a parameterized declared type), whose
/// second element is a fresh binder symbol, and whose tail is one or more predicate pairs.
[[nodiscard]] AlVal xan_t12_refine_shape_p(auto ty, auto tmap) {
  return al_and(
    al_is_pair(ty),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(ty),
        [&]() -> AlVal {
          return al_and(
            (xan_proper_list_len(ty) >= int64_t{3}),
            [&]() -> AlVal {
              return al_and(
                al_is_sym(al_head(ty)),
                [&]() -> AlVal {
                  return al_and(
                    (!al_is_null(al_head(ty))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_eq(al_head(ty), true))),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_truthy(xan_sym_bang_p(al_head(ty)))),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_truthy(xan_t12_ctor_head_p(xan_unbang_type_str(al_head(ty))))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!((!al_is_null(tmap)) &&
                                      al_has(tmap, al_head(ty)) &&
                                      (xan_tmap_arity(tmap, al_head(ty)) > int64_t{0}))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xan_name_sym_p(al_head(al_tail(ty))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!al_truthy(xan_builtin_type_name_p(al_string_downcase(al_str(al_head(al_tail(ty))))))),
                                            [&]() -> AlVal {
                                              return xan_t12_all_pairs_p(al_tail(al_tail(ty)));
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

/// Validate and split one refined alias target into its base type, binder and predicate list, rejecting the
/// parameterized and zero-predicate forms the grammar lock excludes.
[[nodiscard]] AlVal xan_t12_split_refine(auto an, auto tps, auto ty, auto tmap, auto amap) {
  const auto bad = xan_t12_pred_free_bad(al_tail(al_tail(ty)), al_head(al_tail(ty)));
  if (!al_is_null(tps)) {
    return al_cons(nullptr, al_cat("Refinement type alias '", al_str(an), "' cannot take type parameters"));
  } else if (al_is_null(al_tail(al_tail(ty)))) {
    return al_cons(nullptr, al_cat("Refinement type alias '", al_str(an), "' declares no predicate"));
  } else if (xan_proper_list_len(al_tail(al_tail(ty))) > xan_t12_max_ref_preds()) {
    return al_cons(nullptr, al_cat("Refinement type alias '", al_str(an), "' declares more than ", al_str(xan_t12_max_ref_preds()), " predicates"));
  } else if (al_truthy(xan_t12_bad_binder_p(al_head(al_tail(ty)), tmap, amap, an))) {
    return al_cons(nullptr, al_cat("Refinement binder '", al_str(al_head(al_tail(ty))), "' of type alias '", al_str(an), "' shadows a declared type or a builtin operation"));
  } else if (!al_is_null(bad)) {
    return al_cons(nullptr, al_cat("Refinement type alias '", al_str(an), "' uses the free name '", al_str(bad), "' in its predicate; a refinement may only constrain its own binder '", al_str(al_head(al_tail(ty))), "'"));
  } else {
    return al_cons(true, std::vector<AlVal>{al_head(al_tail(ty)), al_tail(al_tail(ty)), al_head(ty)});
  }
}

/// Name the first symbol a predicate list uses as a VALUE (an argument position, never a call head, never inside
/// quoted data) other than its own binder or a name a predicate `let` binds (Wave-T21 Section 5.5, scope-aware via
/// the shared core). Such a name would mean different things at different use sites, so it is refused.
[[nodiscard]] AlVal xan_t12_pred_free_bad(auto stk, auto binder) {
  return xan_t21_pred_free(stk, binder);
}

/// Walk every alias target, splitting the refined ones out into a raw refinement map and rewriting their alias
/// entry to its plain base type, so the pre-existing alias normalizer, cycle detector and size cap still run.
[[nodiscard]] AlVal xan_t12_collect_refines(auto anames, auto tmap, auto amap, auto rawmap) {
  if (al_is_null(anames)) {
    return al_cons(true, al_cons(rawmap, amap));
  } else {
    const auto an = al_head(anames);
    const auto arec = al_get(amap, an);
    const auto tps = al_at_c<0>(arec);
    const auto tgt = al_at_c<1>(arec);
    if (!(al_truthy(xan_t12_refine_shape_p(tgt, tmap)))) {
      return xan_t12_collect_refines(al_tail(anames), tmap, amap, rawmap);
    } else {
      return xan_let_ok(
        (sp(xan_t12_split_refine(an, tps, tgt, tmap, amap)))(),
        xan_t12_collect_refines(
          al_tail(anames),
          tmap,
          al_put(amap, an, std::vector<AlVal>{tps, al_at_c<2>(sp)}),
          al_put(rawmap, an, sp)
        )
      );
    }
  }
}

/// A plain alias whose target is a bare refined alias must INHERIT that refinement, or the predicate would be
/// silently dropped: `(type A Port)` makes `A` an unprotected base type and `(type B (A q ...))` would then
/// conjoin only its own predicate. The synthetic record carries no predicate of its own and chains through its
/// base, so the closure in xan-t12-ref-close supplies the inherited ones.
[[nodiscard]] AlVal xan_t12_inherit_one(auto anames, auto amap, auto rawmap, auto changed) {
  if (al_is_null(anames)) {
    return al_cons(changed, rawmap);
  } else {
    const auto an = al_head(anames);
    const auto arec = al_get(amap, an);
    const auto tgt = al_if(al_is_null(arec), [&]() { return nullptr; }, [&]() { return al_at_c<1>(arec); });
    if (al_has(rawmap, an) ||
      al_is_null(arec) ||
      (!al_is_null(al_at_c<0>(arec))) ||
      (!al_is_sym(tgt)) ||
      (!(al_has(rawmap, tgt)))) {
      return xan_t12_inherit_one(al_tail(anames), amap, rawmap, changed);
    } else {
      return xan_t12_inherit_one(
        al_tail(anames),
        amap,
        al_put(rawmap, an, std::vector<AlVal>{al_sym("__xan_refv"), nullptr, tgt}),
        true
      );
    }
  }
}

/// Repeat the inheritance pass until it reaches a fixpoint, so a chain of plain aliases over a refined one keeps
/// its predicate at every link. One sweep adds at least one record, so the alias count bounds the iteration.
[[nodiscard]] AlVal xan_t12_inherit_refines(auto anames, auto fuel, auto amap, auto rawmap) {
  const auto r = xan_t12_inherit_one(anames, amap, rawmap, nullptr);
  if (al_is_null(al_head(r))) {
    return al_cons(true, al_tail(r));
  } else if (fuel <= int64_t{0}) {
    return al_cons(nullptr, al_cat("Plain alias chain over a refinement type alias is deeper than ", al_str(xan_t12_max_ref_depth()), " links"));
  } else {
    return xan_t12_inherit_refines(anames, al_fx_sub(fuel, int64_t{1}), amap, al_tail(r));
  }
}

/// Does a predicate mention a symbol anywhere outside a quoted datum? Used both to find the binder and to refuse
/// a substitution that would capture a name the predicate already uses.
[[nodiscard]] AlVal xan_t12_pred_mentions_loop(auto stk, auto s) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(e, s)) {
      return true;
    } else if (al_is_pair(e) && al_truthy(xan_proper_list_p(e)) && al_eq(al_head(e), al_sym("quote"))) {
      return xan_t12_pred_mentions_loop(rem, s);
    } else if (al_is_pair(e)) {
      return xan_t12_pred_mentions_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), s);
    } else {
      return xan_t12_pred_mentions_loop(rem, s);
    }
  }
}

/// Rewrite a refinement predicate's binder to the concrete subject, leaving quoted data and shadowed `let`/`let*` scopes untouched.
[[nodiscard]] AlVal xan_t12_subst_pred(auto p, auto binder, auto subj) {
  if (al_eq(p, binder)) {
    return subj;
  } else if (al_is_pair(p) && al_truthy(xan_proper_list_p(p)) && al_eq(al_head(p), al_sym("quote"))) {
    return p;
  } else if (al_is_pair(p) &&
    al_truthy(xan_proper_list_p(p)) &&
    (al_eq(al_head(p), al_sym("let")) || al_eq(al_head(p), al_sym("let*"))) &&
    (xan_proper_list_len(p) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(p))))) {
    const auto is_star = al_eq(al_head(p), al_sym("let*"));
    const auto br = xan_t12_subst_let_binds(al_head(al_tail(p)), binder, subj, is_star, nullptr, nullptr);
    return al_cons(al_head(p), al_cons(al_head(br), al_if(al_truthy(al_tail(br)), [&]() { return al_tail(al_tail(p)); }, [&]() { return xan_t12_subst_pred_list(al_tail(al_tail(p)), binder, subj, nullptr); })));
  } else if (al_is_pair(p)) {
    return al_cons(xan_t12_subst_pred(al_head(p), binder, subj), xan_t12_subst_pred(al_tail(p), binder, subj));
  } else {
    return p;
  }
}

/// Substitute `binder -> subj` across `let` / `let*` initializers while preserving binder names and stopping on `let*` shadowing.
// local
[[nodiscard]] AlVal xan_t12_subst_let_binds(auto bs, auto binder, auto subj, auto is_star, auto shad, auto acc) {
  if (al_is_null(bs)) {
    return al_cons(al_reverse(acc), shad);
  } else {
    const auto b = al_head(bs);
    const auto nb = al_if((al_is_pair(b) && al_is_pair(al_tail(b)) && (!(al_truthy(is_star) && al_truthy(shad)))), [&]() { return al_cons(al_head(b), al_cons(xan_t12_subst_pred(al_nth(int64_t{1}, b), binder, subj), al_tail(al_tail(b)))); }, [&]() { return b; });
    const auto bn = [&]() -> AlVal {
      if (al_is_pair(b) && al_is_sym(al_head(b))) {
        return al_head(b);
      } else if (al_is_pair(b) && al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))) {
        return al_head(al_head(b));
      } else {
        return nullptr;
      }
    }();
    return xan_t12_subst_let_binds(
      al_tail(bs),
      binder,
      subj,
      is_star,
      al_or(shad, [&]() -> AlVal { return al_eq(bn, binder); }),
      al_cons(nb, acc)
    );
  }
}

/// Instantiate every predicate of a refinement on a concrete subject. Substitution is capture-AVOIDING by
/// refusing to capture: when the subject name already occurs in the predicate the contract would silently change
/// meaning, so the whole annotation fails closed instead.
[[nodiscard]] AlVal xan_t12_refine_facts(auto ref, auto subj, auto ctx, auto acc) {
  const auto binder = al_at_c<0>(ref);
  const auto preds = al_at_c<1>(ref);
  if ((!(al_eq(subj, binder))) && al_truthy(xan_t12_pred_mentions_loop(preds, subj))) {
    return al_cons(nullptr, al_cat("Refinement predicate of ", ctx, " already mentions '", al_str(subj), "', so binding it would capture that name (rename the parameter or the predicate)"));
  } else {
    return al_cons(true, xan_t12_subst_pred_list(preds, binder, subj, acc));
  }
}

/// Substitute a refinement's binder across its whole predicate list.
[[nodiscard]] AlVal xan_t12_subst_pred_list(auto preds, auto binder, auto subj, auto acc) {
  if (al_is_null(preds)) {
    return al_reverse(acc);
  } else {
    return xan_t12_subst_pred_list(
      al_tail(preds),
      binder,
      subj,
      al_cons(xan_t12_subst_pred(al_head(preds), binder, subj), acc)
    );
  }
}

/// Close one refined alias over its base chain: a chained alias such as (type PrivPort (Port p (<= p 1023)))
/// carries the CONJUNCTION of the base alias's predicates and its own, both expressed over its own binder. The
/// visiting set rejects a refinement cycle exactly as the alias cycle detector does for ordinary aliases.
[[nodiscard]] AlVal xan_t12_ref_close(auto an, auto rawmap, auto visiting, auto memo, auto depth) {
  if (depth > xan_t12_max_ref_depth()) {
    return al_cons(nullptr, al_cat("Refinement type alias chain deeper than ", al_str(xan_t12_max_ref_depth()), " at '", al_str(an), "'"));
  } else if (al_has(visiting, an)) {
    return al_cons(nullptr, al_cat("Cyclic refinement type alias involving '", al_str(an), "'"));
  } else if (al_has(memo, an)) {
    return al_cons(true, memo);
  } else if (!(al_has(rawmap, an))) {
    return al_cons(true, memo);
  } else {
    const auto rec = al_get(rawmap, an);
    const auto binder = al_at_c<0>(rec);
    const auto preds = al_at_c<1>(rec);
    const auto base = al_at_c<2>(rec);
    if (!(al_has(rawmap, base))) {
      return al_cons(true, al_put(memo, an, std::vector<AlVal>{binder, preds}));
    } else {
      return xan_let_ok(
        (m1(
          xan_t12_ref_close(
            base,
            rawmap,
            al_put(visiting, an, true),
            memo,
            al_fx_add(depth, int64_t{1})
          )
        ))(),
        [&]() -> AlVal {
          const auto brec = al_get(m1, base);
          if (al_is_null(brec)) {
            return al_cons(true, al_put(m1, an, std::vector<AlVal>{binder, preds}));
          } else {
            return xan_let_ok(
              (bf(xan_t12_refine_facts(brec, binder, al_cat("type alias '", al_str(an), "'"), nullptr)))(),
              al_cons(true, al_put(m1, an, std::vector<AlVal>{binder, xan_append_fast(bf, preds)}))
            );
          }
        }()
      );
    }
  }
}

/// Close every refined alias over its base chain and attach the result to the normalized alias record, so the
/// type resolver can find a refinement by alias name without changing any existing signature.
[[nodiscard]] AlVal xan_t12_attach_refines(auto anames, auto rawmap, auto norm_amap, auto memo) {
  if (al_is_null(anames)) {
    return al_cons(true, norm_amap);
  } else {
    const auto an = al_head(anames);
    if (!(al_has(rawmap, an))) {
      return xan_t12_attach_refines(al_tail(anames), rawmap, norm_amap, memo);
    } else {
      return xan_let_ok(
        (m1(xan_t12_ref_close(an, rawmap, AlMap{}, memo, int64_t{0})))(),
        [&]() -> AlVal {
          const auto rec = al_get(m1, an);
          const auto narec = al_get(norm_amap, an);
          if (al_is_null(rec) || al_is_null(narec)) {
            return xan_t12_attach_refines(al_tail(anames), rawmap, norm_amap, m1);
          } else {
            return xan_t12_attach_refines(
              al_tail(anames),
              rawmap,
              al_put(norm_amap, an, std::vector<AlVal>{al_at_c<0>(narec), al_at_c<1>(narec), rec}),
              m1
            );
          }
        }()
      );
    }
  }
}

/// The refinement a raw type expression carries, or nil: today exactly a bare reference to a refined alias.
[[nodiscard]] AlVal xan_t12_type_refine(auto ty, auto norm_amap) {
  if (al_is_sym(ty) && (!al_is_null(norm_amap)) && al_has(norm_amap, ty)) {
    const auto rec = al_get(norm_amap, ty);
    if (al_len(rec) >= int64_t{3}) {
      return al_at_c<2>(rec);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Same as `xan-t12-type-refine`, respecting bound type parameters in `tp-set` so a type parameter shadows an alias.
[[nodiscard]] AlVal xan_t12_type_refine_in(auto ty, auto norm_amap, auto tp_set) {
  if (al_is_sym(ty) && (!al_is_null(tp_set)) && al_has(tp_set, ty)) {
    return nullptr;
  } else {
    return xan_t12_type_refine(ty, norm_amap);
  }
}

/// Does a raw type expression mention a refined alias anywhere at all (skipping bound type parameters in `tp-set`)?
[[nodiscard]] AlVal xan_t12_mentions_refine_loop(auto stk, auto norm_amap, auto tp_set) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e) && (!(al_is_null(xan_t12_type_refine_in(e, norm_amap, tp_set))))) {
      return true;
    } else if (al_is_pair(e)) {
      return xan_t12_mentions_refine_loop(
        al_cons(al_head(e), al_cons(al_tail(e), rem)),
        norm_amap,
        tp_set
      );
    } else {
      return xan_t12_mentions_refine_loop(rem, norm_amap, tp_set);
    }
  }
}

/// True when every argument of a parameterized ADT type expression is either a bare refined alias or completely free
/// of refined aliases, so only direct generic-ADT arguments that the verifier discharges are admitted.
[[nodiscard]] AlVal xan_t12_data_ref_args_ok_p(auto args, auto norm_amap, auto tp_set) {
  if (al_is_null(args)) {
    return true;
  } else if (!al_is_pair(args)) {
    return nullptr;
  } else if ((!(al_is_null(xan_t12_type_refine_in(al_head(args), norm_amap, tp_set)))) ||
    (!(al_truthy(xan_t12_mentions_refine_loop(al_list(al_head(args)), norm_amap, tp_set))))) {
    return xan_t12_data_ref_args_ok_p(al_tail(args), norm_amap, tp_set);
  } else {
    return nullptr;
  }
}

/// True when `ty` is a top-level application of a declared parameterized `data` type whose arguments are each either
/// a bare refined alias or refinement-free, so constructors prove and match binders assume those predicates.
[[nodiscard]] AlVal xan_t12_data_ref_app_p(auto ty, auto tmap, auto norm_amap, auto tp_set) {
  return al_and(
    al_is_pair(ty),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(ty),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(ty)),
            [&]() -> AlVal {
              return al_and(
                xan_tmap_data_p(tmap, al_head(ty)),
                [&]() -> AlVal {
                  return al_and(
                    (xan_tmap_arity(tmap, al_head(ty)) > int64_t{0}),
                    [&]() -> AlVal {
                      return xan_t12_data_ref_args_ok_p(al_tail(ty), norm_amap, tp_set);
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

/// The refinement a nullable `(? Alias)` type expression carries, skipping bound type parameters in `tp-set`.
[[nodiscard]] AlVal xan_t12_opt_type_refine_in(auto ty, auto norm_amap, auto tp_set) {
  if (al_is_pair(ty) &&
    al_truthy(xan_proper_list_p(ty)) &&
    (xan_proper_list_len(ty) == int64_t{2}) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "?")) {
    return xan_t12_type_refine_in(al_head(al_tail(ty)), norm_amap, tp_set);
  } else {
    return nullptr;
  }
}

/// Wrapper preserving the 2-argument signature for callers without `tp-set`.
[[nodiscard]] AlVal xan_t12_opt_type_refine(auto ty, auto norm_amap) {
  return xan_t12_opt_type_refine_in(ty, norm_amap, nullptr);
}

/// Wrap instantiated refinement predicates in a null guard `(or (null subj) ...)` for nullable `(? Alias)`.
[[nodiscard]] AlVal xan_t12_opt_wrap_facts(auto fs, auto subj) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_is_null(al_tail(fs))) {
    return al_list(al_list(al_sym("or"), al_list(al_sym("null"), subj), al_head(fs)));
  } else {
    return al_list(al_list(al_sym("or"), al_list(al_sym("null"), subj), al_cons(al_sym("and"), fs)));
  }
}

/// A refined alias is admitted only where the caller discharges its predicate: the whole type (or nullable
/// `(? Alias)`) of a parameter or def return type, or a direct type argument of a top-level parameterized `data`
/// type there. Anywhere else the predicate would be erased, so it fails closed.
[[nodiscard]] AlVal xan_t12_check_refine_pos_in(auto ty, auto tmap, auto norm_amap, auto tp_set, auto ctx, auto allow_top) {
  const auto top = al_and(
    allow_top,
    [&]() -> AlVal {
      return al_or(
        (!(al_is_null(xan_t12_type_refine_in(ty, norm_amap, tp_set)))),
        [&]() -> AlVal {
          return al_or(
            (!(al_is_null(xan_t12_opt_type_refine_in(ty, norm_amap, tp_set)))),
            [&]() -> AlVal {
              return al_or(
                xan_t12_data_ref_app_p(ty, tmap, norm_amap, tp_set),
                [&]() -> AlVal {
                  return xan_t18_ref_container_app_p(ty, norm_amap, tp_set);
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(top) ||
    (!(al_truthy(xan_t12_mentions_refine_loop(al_list(ty), norm_amap, tp_set))))) {
    return al_cons(true, ty);
  } else {
    return al_cons(nullptr, al_cat("Refinement type alias in ", ctx, " where nothing discharges its predicate: ", al_str(ty)));
  }
}

/// Wrapper preserving the 4-argument signature for callers without `tmap` or `tp-set`.
[[nodiscard]] AlVal xan_t12_check_refine_pos(auto ty, auto norm_amap, auto ctx, auto allow_top) {
  return xan_t12_check_refine_pos_in(ty, nullptr, norm_amap, nullptr, ctx, allow_top);
}

/// Expand one direct argument of a top-level generic `data` type, preserving a bare refined alias as an internal
/// `(__xan_ref base binder pred ...)` node so its invariant survives alias expansion into the ADT kind.
[[nodiscard]] AlVal xan_t12_expand_data_arg(auto arg, auto norm_amap, auto tp_set) {
  const auto ref = xan_t12_type_refine_in(arg, norm_amap, tp_set);
  if (al_is_null(ref)) {
    return xan_expand_type(arg, norm_amap, tp_set);
  } else {
    const auto base = al_at_c<1>(al_get(norm_amap, arg));
    return al_cons(true, al_cons(al_sym("__xan_ref"), al_cons(base, al_cons(al_at_c<0>(ref), al_at_c<1>(ref)))));
  }
}

/// Expand all direct arguments of a top-level generic `data` type while preserving bare refined aliases.
[[nodiscard]] AlVal xan_t12_expand_data_args(auto args, auto norm_amap, auto tp_set, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (ea(xan_t12_expand_data_arg(al_head(args), norm_amap, tp_set)))(),
      xan_t12_expand_data_args(al_tail(args), norm_amap, tp_set, al_cons(ea, acc))
    );
  }
}

/// Expand aliases in a type expression, preserving bare refined aliases placed directly in top-level generic `data`
/// arguments when `allow-top` is true so constructors and match binders can track and discharge their invariants.
[[nodiscard]] AlVal xan_t12_expand_type(auto ty, auto tmap, auto norm_amap, auto tp_set, auto allow_top) {
  if (al_truthy(allow_top) && al_truthy(xan_t12_data_ref_app_p(ty, tmap, norm_amap, tp_set))) {
    return xan_let_ok(
      (eargs(xan_t12_expand_data_args(al_tail(ty), norm_amap, tp_set, nullptr)))(),
      al_cons(true, al_cons(al_head(ty), eargs))
    );
  } else if (al_truthy(allow_top) && al_truthy(xan_t18_ref_container_app_p(ty, norm_amap, tp_set))) {
    return xan_t18_expand_container_type(ty, norm_amap, tp_set);
  } else {
    return xan_expand_type(ty, norm_amap, tp_set);
  }
}

/// Collect the implicit requires a function's refined parameter types contribute (including nullable `(? Alias)`),
/// reading the RAW parameter specs so the alias name, and therefore its predicate, is still visible before alias
/// expansion while respecting bound type parameters in `tp-set`.
[[nodiscard]] AlVal xan_t12_refine_param_facts_in(auto ps, auto norm_amap, auto tp_set, auto ctx, auto acc) {
  if (!al_is_pair(ps)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), "&rest")) {
      return al_cons(true, al_reverse(acc));
    } else if (al_is_pair(p) &&
      al_truthy(xan_proper_list_p(p)) &&
      (xan_proper_list_len(p) >= int64_t{2}) &&
      al_truthy(xan_name_sym_p(al_head(p)))) {
      const auto ref = xan_t12_type_refine_in(al_head(al_tail(p)), norm_amap, tp_set);
      const auto oref = xan_t12_opt_type_refine_in(al_head(al_tail(p)), norm_amap, tp_set);
      if (!al_is_null(ref)) {
        return xan_let_ok(
          (fs(xan_t12_refine_facts(ref, al_head(p), ctx, nullptr)))(),
          xan_t12_refine_param_facts_in(
            al_tail(ps),
            norm_amap,
            tp_set,
            ctx,
            xan_rev_append(fs, acc)
          )
        );
      } else if (!al_is_null(oref)) {
        return xan_let_ok(
          (fs(xan_t12_refine_facts(oref, al_head(p), ctx, nullptr)))(),
          xan_t12_refine_param_facts_in(
            al_tail(ps),
            norm_amap,
            tp_set,
            ctx,
            xan_rev_append(xan_t12_opt_wrap_facts(fs, al_head(p)), acc)
          )
        );
      } else {
        return xan_t12_refine_param_facts_in(al_tail(ps), norm_amap, tp_set, ctx, acc);
      }
    } else {
      return xan_t12_refine_param_facts_in(al_tail(ps), norm_amap, tp_set, ctx, acc);
    }
  }
}

/// Wrapper preserving the 4-argument signature for callers without `tp-set`.
[[nodiscard]] AlVal xan_t12_refine_param_facts(auto ps, auto norm_amap, auto ctx, auto acc) {
  return xan_t12_refine_param_facts_in(ps, norm_amap, nullptr, ctx, acc);
}

/// The implicit ensures a refined def return type (or nullable `(? Alias)`) contributes, skipping bound type
/// parameters in `tp-set`, so the result is PROVEN to satisfy the predicate instead of being assumed to.
[[nodiscard]] AlVal xan_t12_refine_ret_ens_in(auto ty, auto norm_amap, auto tp_set, auto ctx) {
  const auto ref = xan_t12_type_refine_in(ty, norm_amap, tp_set);
  const auto oref = xan_t12_opt_type_refine_in(ty, norm_amap, tp_set);
  if (!al_is_null(ref)) {
    return xan_t12_refine_facts(ref, al_sym("result"), ctx, nullptr);
  } else if (!al_is_null(oref)) {
    return xan_let_ok(
      (fs(xan_t12_refine_facts(oref, al_sym("result"), ctx, nullptr)))(),
      al_cons(true, xan_t12_opt_wrap_facts(fs, al_sym("result")))
    );
  } else {
    return al_cons(true, nullptr);
  }
}

/// Wrapper preserving the 3-argument signature for callers without `tp-set`.
[[nodiscard]] AlVal xan_t12_refine_ret_ens(auto ty, auto norm_amap, auto ctx) {
  return xan_t12_refine_ret_ens_in(ty, norm_amap, nullptr, ctx);
}

/// A raw positional write to a declared struct or ADT value could install a field violating a refinement
/// invariant, so it is named explicitly rather than falling through to the generic unmodelled-op message.
[[nodiscard]] AlVal xan_t12_struct_valued_p(auto a, auto env, auto smap, auto dmap) {
  return al_and(
    al_is_sym(a),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(env)),
        [&]() -> AlVal {
          return al_and(
            al_has(env, a),
            [&]() -> AlVal {
              return xan_t12_kind_has_inv_p(al_tail(al_get(env, a)), smap, dmap);
            }
          );
        }
      );
    }
  );
}

/// Validate a refined field's base type and build its canonical internal form `(__xan_ref base binder pred ...)`.
/// The distinguished head keeps a refined field unambiguous everywhere a field type is inspected.
[[nodiscard]] AlVal xan_t12_mk_refined_field(auto base, auto binder, auto preds, auto tmap, auto amap, auto tp_set, auto ctx) {
  if (al_is_null(preds)) {
    return al_cons(nullptr, al_cat("Refined field in ", ctx, " declares no predicate"));
  } else if (xan_proper_list_len(preds) > xan_t12_max_ref_preds()) {
    return al_cons(nullptr, al_cat("Refined field in ", ctx, " declares more than ", al_str(xan_t12_max_ref_preds()), " predicates"));
  } else if (al_truthy(xan_t12_bad_binder_p(binder, tmap, amap, nullptr))) {
    return al_cons(nullptr, al_cat("Refinement binder '", al_str(binder), "' in ", ctx, " shadows a declared type or a builtin operation"));
  } else if (!(al_is_null(xan_t12_pred_free_bad(preds, binder)))) {
    return al_cons(nullptr, al_cat("Refined field in ", ctx, " uses the free name '", al_str(xan_t12_pred_free_bad(preds, binder)), "' in its predicate; a refinement may only constrain its own binder '", al_str(binder), "'"));
  } else if (!(al_truthy(xan_type_expr_expanded_p(base, tmap, tp_set, tp_set, nullptr)))) {
    return al_cons(nullptr, al_cat("Invalid base type of refined field in ", ctx, ": ", al_str(base)));
  } else if (!(al_truthy(xan_tylen_free_loop(al_list(base), tp_set)))) {
    return al_cons(nullptr, al_cat("Refined field in ", ctx, " may not carry a vector length index: ", al_str(base)));
  } else {
    return al_cons(true, al_cons(al_sym("__xan_ref"), al_cons(base, al_cons(binder, preds))));
  }
}

/// Resolve a struct or ADT field type, keeping any refinement attached so the constructor can PROVE it and the
/// accessor or match binder may ASSUME it. Refined aliases, nullable `(? Alias)`, and inline `(Base binder pred ...)`
/// are admitted; bound type parameters in `tp-set` always shadow same-named aliases.
[[nodiscard]] AlVal xan_t12_resolve_field_type(auto fty, auto tmap, auto norm_amap, auto tp_set, auto ctx) {
  if (al_is_sym(fty) && (!al_is_null(tp_set)) && al_has(tp_set, fty)) {
    return al_cons(true, fty);
  } else {
    const auto ref = xan_t12_type_refine_in(fty, norm_amap, tp_set);
    const auto oref = xan_t12_opt_type_refine_in(fty, norm_amap, tp_set);
    if (!al_is_null(ref)) {
      return xan_t12_mk_refined_field(
        al_at_c<1>(al_get(norm_amap, fty)),
        al_at_c<0>(ref),
        al_at_c<1>(ref),
        tmap,
        norm_amap,
        tp_set,
        ctx
      );
    } else if (!al_is_null(oref)) {
      return xan_t12_mk_refined_field(
        al_list(al_sym("?"), al_at_c<1>(al_get(norm_amap, al_head(al_tail(fty))))),
        al_at_c<0>(oref),
        xan_t12_opt_wrap_facts(al_at_c<1>(oref), al_at_c<0>(oref)),
        tmap,
        norm_amap,
        tp_set,
        ctx
      );
    } else if (al_truthy(xan_t12_refine_shape_p(fty, tmap))) {
      if (!(al_is_null(xan_t12_type_refine_in(al_head(fty), norm_amap, tp_set)))) {
        return al_cons(nullptr, al_cat("Inline refined field in ", ctx, " may not refine another refinement alias; name the chained refinement with (type ...)"));
      } else {
        return xan_let_ok(
          (base(xan_resolve_type_expr(al_head(fty), tmap, norm_amap, tp_set, tp_set, ctx)))(),
          xan_t12_mk_refined_field(
            base,
            al_head(al_tail(fty)),
            al_tail(al_tail(fty)),
            tmap,
            norm_amap,
            tp_set,
            ctx
          )
        );
      }
    } else {
      return xan_let_ok(
        (ef(xan_resolve_type_expr(fty, tmap, norm_amap, tp_set, tp_set, ctx)))(),
        al_cons(true, xan_t12_wrap_symset_field(ef))
      );
    }
  }
}

/// A struct or ADT field whose type is a CLOSED singleton symbol union carries its membership exactly like a
/// feature #6 refinement: the constructor proves it and the accessor hands it downstream (SPEC feature #4).
[[nodiscard]] AlVal xan_t12_wrap_symset_field(auto ef) {
  const auto ns = xan_t12_closed_symset_names(ef);
  if (al_is_null(ns)) {
    return ef;
  } else {
    return al_cons(al_sym("__xan_ref"), al_cons(ef, al_cons(al_sym("__xan_symv"), al_list(xan_t12_symset_fact(al_sym("__xan_symv"), ns)))));
  }
}

/// The (binder preds) refinement a canonical field type carries, or nil for an ordinary field.
[[nodiscard]] AlVal xan_t12_fty_ref(auto fty) {
  if (al_is_pair(fty) &&
    al_truthy(xan_proper_list_p(fty)) &&
    al_eq(al_head(fty), al_sym("__xan_ref")) &&
    (xan_proper_list_len(al_tail(fty)) >= int64_t{3})) {
    return std::vector<AlVal>{al_nth(int64_t{2}, fty), al_tail(al_tail(al_tail(fty)))};
  } else {
    return nullptr;
  }
}

/// Strip the refinement wrapper from a field type, leaving the plain base every ordinary type query wants.
[[nodiscard]] AlVal xan_t12_fty_base(auto fty) {
  if (al_is_null(xan_t12_fty_ref(fty))) {
    return fty;
  } else {
    return al_head(al_tail(fty));
  }
}

/// True for the internal refined type-argument kind `(ref base-k binder pred1 ...)` carried inside generic ADT kinds.
[[nodiscard]] AlVal xan_t12_ref_k_p(auto k) {
  return (al_is_pair(k) &&
    al_eq(al_head(k), al_sym("ref")) &&
    al_is_pair(al_tail(k)) &&
    al_is_pair(al_tail(al_tail(k))));
}

/// Base semantic kind underlying a refined type-argument kind `(ref base-k binder pred1 ...)`.
[[nodiscard]] AlVal xan_t12_ref_k_base(auto k) {
  return al_head(al_tail(k));
}

/// Refinement `(vec binder preds)` carried by a refined type-argument kind.
[[nodiscard]] AlVal xan_t12_ref_k_ref(auto k) {
  return std::vector<AlVal>{al_head(al_tail(al_tail(k))), al_tail(al_tail(al_tail(k)))};
}

/// Build a canonical refined type-argument kind, alpha-normalizing the binder to `__xan_refv` when capture-free so
/// plain aliases over the same refinement share one structural kind.
[[nodiscard]] AlVal xan_t12_ref_k_make(auto base_k, auto binder, auto preds) {
  if ((!(al_eq(binder, al_sym("__xan_refv")))) &&
    al_truthy(xan_t12_pred_mentions_loop(preds, al_sym("__xan_refv")))) {
    return al_cons(al_sym("ref"), al_cons(base_k, al_cons(binder, preds)));
  } else {
    return al_cons(al_sym("ref"), al_cons(base_k, al_cons(al_sym("__xan_refv"), xan_t12_subst_pred_list(preds, binder, al_sym("__xan_refv"), nullptr))));
  }
}

/// True when a semantic kind is or contains any refined type-argument kind `(ref ...)`.
[[nodiscard]] AlVal xan_t12_kind_has_ref_p(auto k) {
  if (al_truthy(xan_t12_ref_k_p(k))) {
    return true;
  } else if (!al_is_pair(k)) {
    return nullptr;
  } else {
    return al_or(
      xan_t12_kind_has_ref_p(al_head(k)),
      [&]() -> AlVal {
        return xan_t12_kind_has_ref_p(al_tail(k));
      }
    );
  }
}

/// True when any kind in a list is or contains a refined type-argument kind `(ref ...)`.
[[nodiscard]] AlVal xan_t12_kinds_have_ref_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xan_t12_kind_has_ref_p(al_head(ks)))) {
    return true;
  } else {
    return xan_t12_kinds_have_ref_p(al_tail(ks));
  }
}

/// True when any ADT type-argument kind carries a refinement or closed singleton symbol union invariant.
[[nodiscard]] AlVal xan_t12_args_have_inv_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xan_t12_ref_k_p(al_head(ks))) || al_truthy(xan_t12_symset_k_p(al_head(ks)))) {
    return true;
  } else {
    return xan_t12_args_have_inv_p(al_tail(ks));
  }
}

/// Extract the `(vec binder preds)` invariant a field carries, from its own `(__xan_ref ...)` wrapper or from a bare
/// generic type parameter bound in `tp-bind` to a refined `(ref ...)` or closed `(symset ...)` kind.
[[nodiscard]] AlVal xan_t12_field_ref(auto fty, auto tp_bind) {
  const auto own = xan_t12_fty_ref(fty);
  if (!al_is_null(own)) {
    return own;
  } else if (al_is_sym(fty) && (!al_is_null(tp_bind)) && al_has(tp_bind, fty)) {
    const auto k = al_get(tp_bind, fty);
    if (al_truthy(xan_t12_ref_k_p(k))) {
      return xan_t12_ref_k_ref(k);
    } else if (al_truthy(xan_t12_symset_k_p(k))) {
      return std::vector<AlVal>{
        al_sym("__xan_symv"),
        al_list(xan_t12_symset_fact(al_sym("__xan_symv"), al_tail(k))),
      };
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Collect per-field refinements for every `(name . type)` spec under `tp-bind` (used by constructor retyping).
[[nodiscard]] AlVal xan_t12_field_refs(auto fspecs, auto tp_bind, auto acc) {
  if (al_is_null(fspecs)) {
    return al_reverse(acc);
  } else {
    return xan_t12_field_refs(
      al_tail(fspecs),
      tp_bind,
      al_cons(xan_t12_field_ref(al_tail(al_head(fspecs)), tp_bind), acc)
    );
  }
}

/// Prove the field invariants a constructor's or updater's arguments must satisfy, including invariants coming from
/// refined or closed-symbol-union type arguments bound in `tp-bind`.
[[nodiscard]] AlVal xan_t12_prove_field_invs_in(auto fspecs, auto tp_bind, auto aids, auto aks, auto st, auto genv, auto ctx) {
  if (al_is_null(fspecs) || al_is_null(aids) || al_is_null(aks)) {
    return al_cons(true, st);
  } else {
    const auto ref = xan_t12_field_ref(al_tail(al_head(fspecs)), tp_bind);
    if (al_is_null(ref)) {
      return xan_t12_prove_field_invs_in(
        al_tail(fspecs),
        tp_bind,
        al_tail(aids),
        al_tail(aks),
        st,
        genv,
        ctx
      );
    } else {
      return xan_let_ok(
        (s1(
          xan_vc_prove_preds_on_st(
            al_at_c<1>(ref),
            al_put(AlMap{}, al_at_c<0>(ref), al_cons(al_head(aids), al_head(aks))),
            xan_st_ev_off(st),
            genv,
            al_cat("field invariant of ", ctx)
          )
        ))(),
        xan_t12_prove_field_invs_in(
          al_tail(fspecs),
          tp_bind,
          al_tail(aids),
          al_tail(aks),
          xan_st_ev_restore(s1, st),
          genv,
          ctx
        )
      );
    }
  }
}

/// Prove declared field invariants on monomorphic struct/updater arguments (no generic `tp-bind`).
[[nodiscard]] AlVal xan_t12_prove_field_invs(auto fspecs, auto aids, auto aks, auto st, auto genv, auto ctx) {
  return xan_t12_prove_field_invs_in(fspecs, nullptr, aids, aks, st, genv, ctx);
}

/// Prove closed-symbol-union membership at a polymorphic call site whose instantiated parameter kind is a `symset`,
/// so an unvalidated value cannot enter a recursive generic callee without establishing membership.
[[nodiscard]] AlVal xan_t12_prove_symset_args(auto aids, auto aks, auto pkinds, auto st, auto genv, auto fname) {
  if (al_is_null(aids) || al_is_null(aks) || al_is_null(pkinds)) {
    return al_cons(true, st);
  } else {
    const auto pk = al_head(pkinds);
    if (!al_truthy(xan_t12_symset_k_p(pk))) {
      return xan_t12_prove_symset_args(al_tail(aids), al_tail(aks), al_tail(pkinds), st, genv, fname);
    } else {
      const auto f = xan_t12_symset_fact(al_sym("__xan_symv"), al_tail(pk));
      return xan_let_ok(
        (s1(
          xan_vc_prove_preds_on_st(
            al_list(f),
            al_put(AlMap{}, al_sym("__xan_symv"), al_cons(al_head(aids), al_head(aks))),
            xan_st_ev_off(st),
            genv,
            al_cat("requires of ", al_str(fname))
          )
        ))(),
        xan_t12_prove_symset_args(
          al_tail(aids),
          al_tail(aks),
          al_tail(pkinds),
          xan_st_ev_restore(s1, st),
          genv,
          fname
        )
      );
    }
  }
}

/// Assume a refined field's invariant on an accessor result, so downstream code may USE it. This is sound only
/// because every constructor of the type proved the same predicate for that field.
[[nodiscard]] AlVal xan_t12_accessor_sts(auto fty, auto gid, auto rk, auto st, auto genv) {
  const auto ref = xan_t12_fty_ref(fty);
  if (al_is_null(ref)) {
    return al_cons(true, al_list(st));
  } else {
    return xan_let_ok(
      (sts(
        xan_vc_assume_preds(
          al_at_c<1>(ref),
          al_put(AlMap{}, al_at_c<0>(ref), al_cons(gid, xan_strip_utd(rk))),
          al_list(xan_st_ev_off(st)),
          genv
        )
      ))(),
      al_cons(true, xan_st_ev_restore_list(sts, st, nullptr))
    );
  }
}

/// Assume one field refinement `(vec binder preds)` on term `fid` across every state in `sts`, enforcing the branch cap.
[[nodiscard]] AlVal xan_t12_assume_ref_on_sts(auto ref, auto fid, auto fk, auto sts, auto genv, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto s = al_head(sts);
    return xan_let_ok(
      (ns(
        xan_vc_assume_preds(
          al_at_c<1>(ref),
          al_put(AlMap{}, al_at_c<0>(ref), al_cons(fid, xan_strip_utd(fk))),
          al_list(xan_st_ev_off(s)),
          genv
        )
      ))(),
      [&]() -> AlVal {
        const auto nacc = xan_rev_append(xan_st_ev_restore_list(ns, s, nullptr), acc);
        if (xan_proper_list_len(nacc) > int64_t{128}) {
          return al_cons(nullptr, "Verification failed: branch explosion limit (128) exceeded");
        } else {
          return xan_t12_assume_ref_on_sts(ref, fid, fk, al_tail(sts), genv, nacc);
        }
      }()
    );
  }
}

/// Assume every non-wildcard matched ADT variant field's declared invariant (and closed symbol-union membership) on the
/// unpacked field term IDs `fids`, mirroring `xan-t12-accessor-sts` for `match` binders on validated ADT values.
[[nodiscard]] AlVal xan_t12_match_field_invs(auto pats, auto fspecs, auto tp_bind, auto fids, auto fks, auto sts, auto genv) {
  if (al_is_null(sts)) {
    return al_cons(true, nullptr);
  } else if (al_is_null(pats) || al_is_null(fspecs) || al_is_null(fids) || al_is_null(fks)) {
    return al_cons(true, sts);
  } else if (al_eq(al_head(pats), al_sym("_"))) {
    return xan_t12_match_field_invs(
      al_tail(pats),
      al_tail(fspecs),
      tp_bind,
      al_tail(fids),
      al_tail(fks),
      sts,
      genv
    );
  } else {
    const auto ref = xan_t12_field_ref(al_tail(al_head(fspecs)), tp_bind);
    if (al_is_null(ref)) {
      return xan_t12_match_field_invs(
        al_tail(pats),
        al_tail(fspecs),
        tp_bind,
        al_tail(fids),
        al_tail(fks),
        sts,
        genv
      );
    } else {
      return xan_let_ok(
        (sts1(xan_t12_assume_ref_on_sts(ref, al_head(fids), al_head(fks), sts, genv, nullptr)))(),
        xan_t12_match_field_invs(
          al_tail(pats),
          al_tail(fspecs),
          tp_bind,
          al_tail(fids),
          al_tail(fks),
          sts1,
          genv
        )
      );
    }
  }
}

/// Record an `utd-arg` path fact for every unvalidated constructor argument so nested `match` patterns on a freshly
/// constructed wrapper never launder an unvalidated inner ADT value into a trusted field invariant.
[[nodiscard]] AlVal xan_t12_add_utd_facts(auto st, auto aids, auto aks) {
  if (al_is_null(aids) || al_is_null(aks)) {
    return st;
  } else if (al_truthy(xan_utd_p(al_head(aks)))) {
    return xan_t12_add_utd_facts(
      xan_st_add_ev_fact(st, al_sym("utd-arg"), al_list(al_head(aids))),
      al_tail(aids),
      al_tail(aks)
    );
  } else {
    return xan_t12_add_utd_facts(st, al_tail(aids), al_tail(aks));
  }
}

/// Scan an event log for an `utd-arg` fact tagging term ID `tid`.
[[nodiscard]] AlVal xan_t12_ev_utd_arg_loop(auto tid, auto evs) {
  if (al_is_null(evs)) {
    return nullptr;
  } else if (al_eq(al_at_c<0>(al_head(evs)), al_sym("utd-arg")) &&
    (al_head(al_at_c<1>(al_head(evs))) == tid)) {
    return true;
  } else {
    return xan_t12_ev_utd_arg_loop(tid, al_tail(evs));
  }
}

/// True when term `tid` was passed as an unvalidated constructor argument on this path.
[[nodiscard]] AlVal xan_t12_ev_utd_arg_p(auto tid, auto st) {
  return xan_t12_ev_utd_arg_loop(tid, xan_st_evs(st));
}

/// True when any field spec of a struct or ADT variant carries a refinement invariant.
[[nodiscard]] AlVal xan_t12_fspecs_refined_p(auto fspecs) {
  if (al_is_null(fspecs)) {
    return nullptr;
  } else if (!al_is_null(xan_t12_fty_ref(al_tail(al_head(fspecs))))) {
    return true;
  } else {
    return xan_t12_fspecs_refined_p(al_tail(fspecs));
  }
}

/// True when any variant of an ADT carries a refined field.
[[nodiscard]] AlVal xan_t12_variants_refined_p(auto vs) {
  if (al_is_null(vs)) {
    return nullptr;
  } else if (al_truthy(xan_t12_fspecs_refined_p(al_tail(al_head(vs))))) {
    return true;
  } else {
    return xan_t12_variants_refined_p(al_tail(vs));
  }
}

/// True when a semantic kind names a declared struct or ADT that carries at least one field invariant, which is
/// exactly when a raw positional write could forge a value no constructor would have been allowed to build.
[[nodiscard]] AlVal xan_t12_kind_has_inv_p(auto k, auto smap, auto dmap) {
  const auto kk = xan_strip_utd(k);
  if (!al_is_pair(kk)) {
    return nullptr;
  } else if (al_eq(al_head(kk), al_sym("struct")) &&
    (!al_is_null(smap)) &&
    al_has(smap, al_head(al_tail(kk)))) {
    return xan_t12_fspecs_refined_p(al_at_c<1>(al_get(smap, al_head(al_tail(kk)))));
  } else if (al_eq(al_head(kk), al_sym("data")) &&
    (!al_is_null(dmap)) &&
    al_has(dmap, al_head(al_tail(kk)))) {
    return al_or(
      xan_t12_variants_refined_p(al_at_c<1>(al_get(dmap, al_head(al_tail(kk))))),
      [&]() -> AlVal {
        return xan_t12_args_have_inv_p(al_tail(al_tail(kk)));
      }
    );
  } else {
    return nullptr;
  }
}

/// True when any argument type expression in `args` is a refined wrapper or closed singleton symbol union.
[[nodiscard]] AlVal xan_t12_ty_args_have_inv_p(auto args) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else if ((!al_is_null(xan_t12_fty_ref(al_head(args)))) ||
    al_truthy(xan_t12_closed_symset_type_p(al_head(args)))) {
    return true;
  } else {
    return xan_t12_ty_args_have_inv_p(al_tail(args));
  }
}

/// Record every generic ADT name in `ty` that is instantiated with a refined or closed-symbol-union type argument.
[[nodiscard]] AlVal xan_t12_ty_collect_inv_adts(auto ty, auto dmap, auto acc) {
  if (al_is_pair(ty) &&
    al_truthy(xan_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(dmap)) &&
    al_has(dmap, al_head(ty)) &&
    al_truthy(xan_t12_ty_args_have_inv_p(al_tail(ty)))) {
    return al_put(acc, al_head(ty), true);
  } else {
    return acc;
  }
}

/// Scan a list of signature types for generic ADTs instantiated with refined or closed-symbol-union type arguments.
[[nodiscard]] AlVal xan_t12_tys_collect_inv_adts(auto tys, auto dmap, auto acc) {
  if (al_is_null(tys)) {
    return acc;
  } else {
    return xan_t12_tys_collect_inv_adts(
      al_tail(tys),
      dmap,
      xan_t12_ty_collect_inv_adts(al_head(tys), dmap, acc)
    );
  }
}

/// Scan a list of `(name . type)` field specs for generic ADTs instantiated with refined or closed-symbol-union args.
[[nodiscard]] AlVal xan_t12_fspecs_collect_inv_adts(auto fspecs, auto dmap, auto acc) {
  if (al_is_null(fspecs)) {
    return acc;
  } else {
    return xan_t12_fspecs_collect_inv_adts(
      al_tail(fspecs),
      dmap,
      xan_t12_ty_collect_inv_adts(xan_t12_fty_base(al_tail(al_head(fspecs))), dmap, acc)
    );
  }
}

/// Scan all struct declarations in `smap` for fields instantiating a generic ADT with invariants.
[[nodiscard]] AlVal xan_t12_smap_collect_inv_adts(auto snames, auto smap, auto dmap, auto acc) {
  if (al_is_null(snames)) {
    return acc;
  } else {
    const auto srec = al_get(smap, al_head(snames));
    return xan_t12_smap_collect_inv_adts(
      al_tail(snames),
      smap,
      dmap,
      al_if(al_is_null(srec), [&]() { return acc; }, [&]() { return xan_t12_fspecs_collect_inv_adts(al_at_c<1>(srec), dmap, acc); })
    );
  }
}

/// Scan all variant field lists of one ADT for fields instantiating a generic ADT with invariants.
[[nodiscard]] AlVal xan_t12_vars_collect_inv_adts(auto vs, auto dmap, auto acc) {
  if (al_is_null(vs)) {
    return acc;
  } else {
    return xan_t12_vars_collect_inv_adts(
      al_tail(vs),
      dmap,
      xan_t12_fspecs_collect_inv_adts(al_tail(al_head(vs)), dmap, acc)
    );
  }
}

/// Scan all `data` declarations in `dmap` for variant fields instantiating a generic ADT with invariants.
[[nodiscard]] AlVal xan_t12_dmap_collect_inv_adts(auto dnames, auto dmap, auto acc) {
  if (al_is_null(dnames)) {
    return acc;
  } else {
    const auto drec = al_get(dmap, al_head(dnames));
    return xan_t12_dmap_collect_inv_adts(
      al_tail(dnames),
      dmap,
      al_if(al_is_null(drec), [&]() { return acc; }, [&]() { return xan_t12_vars_collect_inv_adts(al_at_c<1>(drec), dmap, acc); })
    );
  }
}

/// Collect every generic ADT name whose signature or struct/ADT field uses a refined or closed-symbol-union type
/// argument anywhere in the program, so effectful bodies cannot construct unchecked instances of those generic ADTs.
[[nodiscard]] AlVal xan_t12_collect_inv_adts(auto defuns, auto smap, auto dmap, auto acc) {
  const auto a0 = al_if(al_is_null(smap), [&]() { return acc; }, [&]() { return xan_t12_smap_collect_inv_adts(al_map_keys(smap), smap, dmap, acc); });
  const auto a1 = al_if(al_is_null(dmap), [&]() { return a0; }, [&]() { return xan_t12_dmap_collect_inv_adts(al_map_keys(dmap), dmap, a0); });
  return xan_t12_defuns_collect_inv_adts(defuns, dmap, a1);
}

/// Collect generic ADTs instantiated with invariants across every defun's parameter and return types.
[[nodiscard]] AlVal xan_t12_defuns_collect_inv_adts(auto defuns, auto dmap, auto acc) {
  if (al_is_null(defuns)) {
    return acc;
  } else {
    const auto d = al_head(defuns);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xan_t12_tys_collect_inv_adts(al_at_c<2>(d), dmap, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xan_t12_ty_collect_inv_adts(al_at_c<3>(d), dmap, _x_th_2);
    return xan_t12_defuns_collect_inv_adts(al_tail(defuns), dmap, _x_th_3);
  }
}

/// Does a call head construct or functionally update a value whose type carries a declared or instantiated invariant?
[[nodiscard]] AlVal xan_t12_inv_ctor_p(auto hd, auto sopmap, auto vmap, auto inv_adts) {
  if ((!al_is_null(sopmap)) && al_has(sopmap, hd)) {
    const auto d = al_get(sopmap, hd);
    return al_and(
      (al_eq(al_at_c<0>(d), al_sym("make")) || al_eq(al_at_c<0>(d), al_sym("with"))),
      [&]() -> AlVal {
        return al_or(
          xan_t12_fspecs_refined_p(al_at_c<1>(al_at_c<2>(d))),
          [&]() -> AlVal {
            return ((!al_is_null(inv_adts)) && al_has(inv_adts, al_at_c<1>(d)));
          }
        );
      }
    );
  } else if ((!al_is_null(vmap)) && al_has(vmap, hd)) {
    const auto vrec = al_get(vmap, hd);
    return al_or(
      xan_t12_fspecs_refined_p(al_at_c<2>(vrec)),
      [&]() -> AlVal {
        return ((!al_is_null(inv_adts)) && al_has(inv_adts, al_at_c<0>(vrec)));
      }
    );
  } else {
    return nullptr;
  }
}

/// True when any parameter kind in `ks` carries an invariant: a closed symbol union, a refined kind, or a struct or
/// ADT kind that carries one through its declaration or type arguments (`inv-set` from `xan-t14-inv-types`).
[[nodiscard]] AlVal xan_t12_params_have_inv_p(auto ks, auto inv_set) {
  return xan_t14_kind_inv_in_p(ks, inv_set);
}

/// Collect every typed pure function in `tsigs` whose entry assumes a precondition or invariant-bearing generic ADT
/// parameter, since a non-pure or effect-polymorphic body raises no proof obligations to discharge it.
[[nodiscard]] AlVal xan_t12_collect_inv_fns_loop(auto names, auto tsigs, auto inv_set, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    const auto sig = al_get(tsigs, nm);
    const auto has_inv = al_and(
      (!al_is_null(sig)),
      [&]() -> AlVal {
        return al_or(
          (!al_is_null(al_at_c<3>(sig))),
          [&]() -> AlVal {
            return xan_t12_params_have_inv_p(al_at_c<1>(sig), inv_set);
          }
        );
      }
    );
    return xan_t12_collect_inv_fns_loop(
      al_tail(names),
      tsigs,
      inv_set,
      al_if(al_truthy(has_inv), [&]() { return al_put(acc, nm, true); }, [&]() { return acc; })
    );
  }
}

/// Map every pure function requiring caller-discharged preconditions or invariant-carrying args to `t`; when any
/// declared type carries an invariant, the raw positional writes `vec-set` and `put` join the set, since an
/// effectful body could forge a payload with them.
[[nodiscard]] AlVal xan_t12_collect_inv_fns(auto tsigs, auto inv_set) {
  const auto fns = al_if(al_is_null(tsigs), [&]() { return AlMap{}; }, [&]() { return xan_t12_collect_inv_fns_loop(al_map_keys(tsigs), tsigs, inv_set, AlMap{}); });
  if (al_len(inv_set) == int64_t{0}) {
    return fns;
  } else {
    return al_put(al_put(fns, al_sym("vec-set"), true), al_sym("put"), true);
  }
}

/// Extract parameter variable names from a lambda parameter list (bare, typed, refined, or `&rest`).
[[nodiscard]] AlVal xan_t12_eff_lam_pnames(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else if (al_is_sym(al_head(ps)) && al_truthy(xan_rest_kw_p(al_head(ps)))) {
    return xan_t12_eff_lam_pnames(al_tail(ps), acc);
  } else if (al_truthy(xan_name_sym_p(al_head(ps)))) {
    return xan_t12_eff_lam_pnames(al_tail(ps), al_put(acc, al_head(ps), true));
  } else if (al_is_pair(al_head(ps)) && al_truthy(xan_name_sym_p(al_head(al_head(ps))))) {
    return xan_t12_eff_lam_pnames(al_tail(ps), al_put(acc, al_head(al_head(ps)), true));
  } else {
    return xan_t12_eff_lam_pnames(al_tail(ps), acc);
  }
}

/// Skip optional `-> RetType` and `(!eff)` annotations at the head of a lambda body list.
[[nodiscard]] AlVal xan_t12_eff_lam_body(auto rest) {
  const auto r1 = al_if((al_is_pair(rest) && al_truthy(xan_arrow_sym_p(al_head(rest))) && al_is_pair(al_tail(rest))), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto r2 = al_if((al_is_pair(r1) && al_truthy(xan_cap_form_p(al_head(r1))) && al_is_pair(al_tail(r1))), [&]() { return al_tail(r1); }, [&]() { return r1; });
  return r2;
}

/// Walk a list of expressions inside a non-pure body under lexical binder set `bnd`.
[[nodiscard]] AlVal xan_t12_walk_eff_list(auto xs, auto bnd, auto sopmap, auto vmap, auto inv_adts, auto inv_fns, auto fname) {
  if (!al_is_pair(xs)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (_r(xan_t12_walk_eff_expr(al_head(xs), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
      xan_t12_walk_eff_list(al_tail(xs), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
    );
  }
}

/// Walk `let`/`let*`/`par-let` binding RHSes (skipping type annotations) and return the extended binder map.
[[nodiscard]] AlVal xan_t12_walk_eff_binds(auto bs, auto bnd, auto cur_bnd, auto seq_p, auto sopmap, auto vmap, auto inv_adts, auto inv_fns, auto fname) {
  if (!al_is_pair(bs)) {
    return al_cons(true, cur_bnd);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_truthy(xan_proper_list_p(b)) && (xan_proper_list_len(b) >= int64_t{2}))) {
      return xan_t12_walk_eff_binds(
        al_tail(bs),
        bnd,
        cur_bnd,
        seq_p,
        sopmap,
        vmap,
        inv_adts,
        inv_fns,
        fname
      );
    } else {
      const auto lp = al_if((xan_proper_list_len(b) == int64_t{2}), [&]() { return xan_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
      const auto vnm = [&]() -> AlVal {
        if (!al_is_null(lp)) {
          return al_head(lp);
        } else if (al_truthy(xan_name_sym_p(al_head(b)))) {
          return al_head(b);
        } else {
          return nullptr;
        }
      }();
      const auto rhs = xan_t12_last_of(b);
      const auto eval_bnd = al_if(al_truthy(seq_p), [&]() { return cur_bnd; }, [&]() { return bnd; });
      return xan_let_ok(
        (_r(xan_t12_walk_eff_expr(rhs, eval_bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
        xan_t12_walk_eff_binds(
          al_tail(bs),
          bnd,
          al_if(al_is_null(vnm), [&]() { return cur_bnd; }, [&]() { return al_put(cur_bnd, vnm, true); }),
          seq_p,
          sopmap,
          vmap,
          inv_adts,
          inv_fns,
          fname
        )
      );
    }
  }
}

/// Walk `match` clauses in a non-pure body, skipping constructor heads in patterns while checking guards and bodies.
[[nodiscard]] AlVal xan_t12_walk_eff_match(auto cls, auto bnd, auto sopmap, auto vmap, auto inv_adts, auto inv_fns, auto fname) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sr))) {
      return xan_t12_walk_eff_match(al_tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname);
    } else {
      const auto pvars = xan_pat_var_list(al_at_c<1>(sr), vmap, nullptr);
      const auto bnd1 = xan_mod_bind_syms(pvars, bnd);
      return xan_let_ok(
        (_g(al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xan_t12_walk_eff_expr(al_at_c<3>(sr), bnd1, sopmap, vmap, inv_adts, inv_fns, fname); }, [&]() { return al_cons(true, nullptr); })))(_b(xan_t12_walk_eff_list(al_at_c<4>(sr), bnd1, sopmap, vmap, inv_adts, inv_fns, fname))),
        xan_t12_walk_eff_match(al_tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
      );
    }
  }
}

/// Walk `case` clauses in a non-pure body, skipping literal datum key lists and checking clause bodies.
[[nodiscard]] AlVal xan_t12_walk_eff_case(auto cls, auto bnd, auto sopmap, auto vmap, auto inv_adts, auto inv_fns, auto fname) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    return xan_let_ok(
      (_b(al_if(al_is_pair(cl), [&]() { return xan_t12_walk_eff_list(al_tail(cl), bnd, sopmap, vmap, inv_adts, inv_fns, fname); }, [&]() { return al_cons(true, nullptr); })))(),
      xan_t12_walk_eff_case(al_tail(cls), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
    );
  }
}

/// Walk one expression in a non-pure or effect-polymorphic body, rejecting any unshadowed reference (direct call,
/// `funcall`, `apply`, `#'`, `pmap-vec`, or value use) to an invariant constructor/maker/updater or to a pure
/// function whose preconditions or refined generic-ADT parameters cannot be discharged in a non-pure body.
[[nodiscard]] AlVal xan_t12_walk_eff_expr(auto e, auto bnd, auto sopmap, auto vmap, auto inv_adts, auto inv_fns, auto fname) {
  if (al_is_sym(e)) {
    if ((!al_is_null(bnd)) && al_has(bnd, e)) {
      return al_cons(true, nullptr);
    } else if (al_truthy(xan_t12_inv_ctor_p(e, sopmap, vmap, inv_adts))) {
      return al_cons(nullptr, al_cat("Effectful function '", al_str(fname), "' builds or references '", al_str(e), "', whose type declares a field invariant: an effectful body raises no proof", " obligations, so nothing could establish it (construct the value in a pure function)"));
    } else if ((al_eq(e, al_sym("vec-set")) || al_eq(e, al_sym("put"))) &&
      (!al_is_null(inv_fns)) &&
      al_has(inv_fns, e)) {
      return al_cons(nullptr, al_cat("Effectful function '", al_str(fname), "' uses '", al_str(e), "' in a program whose declared types", " carry field invariants: a raw positional write could forge such a payload (fail closed)"));
    } else if ((!al_is_null(inv_fns)) && al_has(inv_fns, e)) {
      return al_cons(nullptr, al_cat("Effectful function '", al_str(fname), "' calls or references '", al_str(e), "', whose precondition or refined parameter invariant cannot be discharged in a", " non-pure body (call it from a pure function)"));
    } else {
      return al_cons(true, nullptr);
    }
  } else if ((!al_is_pair(e)) || (!al_truthy(xan_proper_list_p(e)))) {
    return al_cons(true, nullptr);
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return al_cons(true, nullptr);
  } else if (al_is_sym(al_head(e)) &&
    (al_eq(al_head(e), al_sym("let")) ||
      al_eq(al_head(e), al_sym("let*")) ||
      al_eq(al_head(e), al_sym("par-let"))) &&
    (xan_proper_list_len(e) >= int64_t{2}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return xan_let_ok(
      (bnd1(
        xan_t12_walk_eff_binds(
          al_head(al_tail(e)),
          bnd,
          bnd,
          al_eq(al_head(e), al_sym("let*")),
          sopmap,
          vmap,
          inv_adts,
          inv_fns,
          fname
        )
      ))(),
      xan_t12_walk_eff_list(al_tail(al_tail(e)), bnd1, sopmap, vmap, inv_adts, inv_fns, fname)
    );
  } else if (al_is_sym(al_head(e)) &&
    (al_eq(al_head(e), al_sym("bind")) || al_eq(al_head(e), al_sym("mv-let"))) &&
    (xan_proper_list_len(e) >= int64_t{4}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return xan_let_ok(
      (_p_2(
        xan_t12_walk_eff_expr(
          al_nth(int64_t{2}, e),
          bnd,
          sopmap,
          vmap,
          inv_adts,
          inv_fns,
          fname
        )
      ))(),
      xan_t12_walk_eff_list(
        al_tail(al_tail(al_tail(e))),
        xan_t12_eff_lam_pnames(al_head(al_tail(e)), bnd),
        sopmap,
        vmap,
        inv_adts,
        inv_fns,
        fname
      )
    );
  } else if (al_is_sym(al_head(e)) &&
    al_eq(al_head(e), al_sym("lambda")) &&
    (xan_proper_list_len(e) >= int64_t{3}) &&
    al_truthy(xan_proper_list_p(al_head(al_tail(e))))) {
    return xan_t12_walk_eff_list(
      xan_t12_eff_lam_body(al_tail(al_tail(e))),
      xan_t12_eff_lam_pnames(al_head(al_tail(e)), bnd),
      sopmap,
      vmap,
      inv_adts,
      inv_fns,
      fname
    );
  } else if (al_is_sym(al_head(e)) &&
    al_eq(al_head(e), al_sym("match")) &&
    (xan_proper_list_len(e) >= int64_t{2})) {
    return xan_let_ok(
      (_s(xan_t12_walk_eff_expr(al_head(al_tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
      xan_t12_walk_eff_match(al_tail(al_tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
    );
  } else if (al_is_sym(al_head(e)) &&
    al_eq(al_head(e), al_sym("case")) &&
    (xan_proper_list_len(e) >= int64_t{2})) {
    return xan_let_ok(
      (_s(xan_t12_walk_eff_expr(al_head(al_tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)))(),
      xan_t12_walk_eff_case(al_tail(al_tail(e)), bnd, sopmap, vmap, inv_adts, inv_fns, fname)
    );
  } else if (al_is_sym(al_head(e)) &&
    al_eq(al_head(e), al_sym("the")) &&
    (xan_proper_list_len(e) == int64_t{3})) {
    return xan_t12_walk_eff_expr(
      al_nth(int64_t{2}, e),
      bnd,
      sopmap,
      vmap,
      inv_adts,
      inv_fns,
      fname
    );
  } else {
    return xan_t12_walk_eff_list(e, bnd, sopmap, vmap, inv_adts, inv_fns, fname);
  }
}

/// Walk all non-pure defuns rejecting unchecked invariant constructions and calls into invariant-assuming pure defs.
[[nodiscard]] AlVal xan_t12_check_eff_ctors_loop(auto defuns, auto sopmap, auto vmap, auto inv_adts, auto inv_fns) {
  if (al_is_null(defuns)) {
    return al_cons(true, nullptr);
  } else {
    const auto d = al_head(defuns);
    if (al_eq(al_at_c<4>(d), al_sym("pure"))) {
      return xan_t12_check_eff_ctors_loop(al_tail(defuns), sopmap, vmap, inv_adts, inv_fns);
    } else {
      return xan_let_ok(
        (_r(
          xan_t12_walk_eff_list(
            al_at_c<9>(d),
            xan_mod_bind_syms(al_at_c<1>(d), AlMap{}),
            sopmap,
            vmap,
            inv_adts,
            inv_fns,
            al_at_c<0>(d)
          )
        ))(),
        xan_t12_check_eff_ctors_loop(al_tail(defuns), sopmap, vmap, inv_adts, inv_fns)
      );
    }
  }
}

/// Program-wide guard: a declared or instantiated invariant may only be established or consumed where the kernel checks it.
[[nodiscard]] AlVal xan_t12_check_eff_ctors_in(auto defuns, auto sopmap, auto vmap, auto smap, auto dmap, auto tsigs) {
  const auto inv_set = xan_t14_inv_types(smap, dmap);
  return xan_t12_check_eff_ctors_loop(
    defuns,
    sopmap,
    vmap,
    xan_t12_collect_inv_adts(defuns, smap, dmap, inv_set),
    xan_t12_collect_inv_fns(tsigs, inv_set)
  );
}

/// Wrapper preserving the 3-argument signature for callers without `smap`, `dmap`, or `tsigs`.
[[nodiscard]] AlVal xan_t12_check_eff_ctors(auto defuns, auto sopmap, auto vmap) {
  return xan_t12_check_eff_ctors_loop(defuns, sopmap, vmap, AlMap{}, AlMap{});
}

/// Does a raw alias target mention any refinement alias name anywhere inside it?
[[nodiscard]] AlVal xan_t12_raw_ref_loop(auto stk, auto rawmap) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e) && (!al_is_null(rawmap)) && al_has(rawmap, e)) {
      return true;
    } else if (al_is_pair(e)) {
      return xan_t12_raw_ref_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), rawmap);
    } else {
      return xan_t12_raw_ref_loop(rem, rawmap);
    }
  }
}

/// An alias target that MENTIONS a refinement without being one would expand to the bare base and erase the
/// predicate at every use of the alias, so it fails closed here beside the existing alias cycle and size checks.
/// A bare alias to a refined alias is not caught: the inheritance pass already gave it its own refinement.
[[nodiscard]] AlVal xan_t12_check_alias_refines(auto anames, auto amap, auto rawmap) {
  if (al_is_null(anames)) {
    return al_cons(true, nullptr);
  } else {
    const auto an = al_head(anames);
    const auto arec = al_get(amap, an);
    const auto tgt = al_if(al_is_null(arec), [&]() { return nullptr; }, [&]() { return al_at_c<1>(arec); });
    if (al_has(rawmap, an) ||
      al_is_null(arec) ||
      (!(al_truthy(xan_t12_raw_ref_loop(al_list(tgt), rawmap))))) {
      return xan_t12_check_alias_refines(al_tail(anames), amap, rawmap);
    } else {
      return al_cons(nullptr, al_cat("Type alias '", al_str(an), "' mentions a refinement type alias where its predicate would be erased: ", al_str(tgt)));
    }
  }
}

/// Reject a refinement binder that shadows a declared nominal struct/ADT name or a builtin operation: the
/// predicate would then read as if it constrained that declaration rather than the refined value. Type aliases
/// (`amap`) are scoped per declaration and do not block binders in other aliases.
[[nodiscard]] AlVal xan_t12_bad_binder_p(auto b, auto tmap, auto amap, auto own) {
  return al_and(
    (!(al_eq(b, own))),
    [&]() -> AlVal {
      return al_or(
        ((!al_is_null(tmap)) && al_has(tmap, b) && (al_is_null(amap) || (!(al_has(amap, b))))),
        [&]() -> AlVal {
          return xan_reserved_op_p(b);
        }
      );
    }
  );
}

/// True when a field type expression stores an invariant: a refinement or closed symbol union at any depth, or a
/// mention of a struct or ADT name already known to carry one.
[[nodiscard]] AlVal xan_t14_ty_inv_p(auto stk, auto inv_set) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ty = al_head(stk);
    if (!al_is_null(xan_t12_fty_ref(ty))) {
      return true;
    } else if (al_truthy(xan_t12_closed_symset_type_p(ty))) {
      return true;
    } else if (al_is_sym(ty)) {
      if ((!al_is_null(ty)) && al_has(inv_set, ty)) {
        return true;
      } else {
        return xan_t14_ty_inv_p(al_tail(stk), inv_set);
      }
    } else if (al_is_pair(ty) &&
      al_truthy(xan_proper_list_p(ty)) &&
      (!(al_eq(al_head(ty), al_sym("quote"))))) {
      return xan_t14_ty_inv_p(xan_rev_append(ty, al_tail(stk)), inv_set);
    } else {
      return xan_t14_ty_inv_p(al_tail(stk), inv_set);
    }
  }
}

/// Field type expressions of every variant of one ADT record.
[[nodiscard]] AlVal xan_t14_variant_ftys(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else {
    return xan_t14_variant_ftys(al_tail(vs), xan_t14_fspec_ftys(al_tail(al_head(vs)), acc));
  }
}

/// Field type expressions of a `(name . type)` field-spec list.
[[nodiscard]] AlVal xan_t14_fspec_ftys(auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    return xan_t14_fspec_ftys(al_tail(fs), al_cons(al_tail(al_head(fs)), acc));
  }
}

/// One fixpoint round: adds every struct or ADT name whose fields carry an invariant; returns (changed . set).
[[nodiscard]] AlVal xan_t14_inv_round(auto names, auto smap, auto dmap, auto set, auto changed) {
  if (al_is_null(names)) {
    return al_cons(changed, set);
  } else {
    const auto nm = al_head(names);
    const auto ftys = [&]() -> AlVal {
      if ((!al_is_null(smap)) && al_has(smap, nm)) {
        return xan_t14_fspec_ftys(al_at_c<1>(al_get(smap, nm)), nullptr);
      } else if ((!al_is_null(dmap)) && al_has(dmap, nm)) {
        return xan_t14_variant_ftys(al_at_c<1>(al_get(dmap, nm)), nullptr);
      } else {
        return nullptr;
      }
    }();
    if (al_has(set, nm) || (!(al_truthy(xan_t14_ty_inv_p(ftys, set))))) {
      return xan_t14_inv_round(al_tail(names), smap, dmap, set, changed);
    } else {
      return xan_t14_inv_round(al_tail(names), smap, dmap, al_put(set, nm, true), true);
    }
  }
}

/// Iterates the round until no name is added; bounded by the number of declarations.
[[nodiscard]] AlVal xan_t14_inv_fix(auto names, auto smap, auto dmap, auto set, auto fuel) {
  const auto r = xan_t14_inv_round(names, smap, dmap, set, nullptr);
  if (al_is_null(al_head(r)) || (fuel <= int64_t{0})) {
    return al_tail(r);
  } else {
    return xan_t14_inv_fix(names, smap, dmap, al_tail(r), al_fx_sub(fuel, int64_t{1}));
  }
}

/// Every declared struct or ADT whose values carry a field invariant directly or through a nested field, so an
/// unchecked value of that type could break an invariant some `match` binder or accessor assumes.
[[nodiscard]] AlVal xan_t14_inv_types(auto smap, auto dmap) {
  const auto names = xan_rev_append(
    al_if(al_is_null(smap), [&]() { return nullptr; }, [&]() { return al_map_keys(smap); }),
    al_if(al_is_null(dmap), [&]() { return nullptr; }, [&]() { return al_map_keys(dmap); })
  );
  return xan_t14_inv_fix(
    names,
    smap,
    dmap,
    AlMap{},
    al_fx_add(int64_t{1}, xan_proper_list_len(names))
  );
}

/// True when a semantic kind carries an invariant anywhere: a refined or closed-union kind, or a struct or ADT kind
/// whose declaration (or any type argument) carries one.
[[nodiscard]] AlVal xan_t14_kind_inv_in_p(auto stk, auto inv_set) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto k = xan_strip_utd(al_head(stk));
    if (al_truthy(xan_t12_ref_k_p(k)) ||
      al_truthy(xan_t12_symset_k_p(k)) ||
      al_truthy(xan_t18_ref_container_kind_p(k))) {
      return true;
    } else if (!(al_is_pair(k) && al_truthy(xan_proper_list_p(k)))) {
      return xan_t14_kind_inv_in_p(al_tail(stk), inv_set);
    } else if ((al_eq(al_head(k), al_sym("struct")) || al_eq(al_head(k), al_sym("data"))) &&
      al_is_pair(al_tail(k)) &&
      al_has(inv_set, al_head(al_tail(k)))) {
      return true;
    } else {
      return xan_t14_kind_inv_in_p(xan_rev_append(al_tail(k), al_tail(stk)), inv_set);
    }
  }
}

/// True when a parameter or field slot stores a struct or ADT whose invariant the receiver assumes; a bare refined or
/// closed-union slot is excluded, since its `requires` is proved at every call site, and container elements stay
/// unvalidated in the receiver anyway.
[[nodiscard]] AlVal xan_t14_slot_inv_p(auto k, auto inv_set) {
  const auto kk = xan_strip_utd(k);
  if (!al_is_pair(kk)) {
    return nullptr;
  } else if (al_truthy(xan_t18_ref_container_kind_p(kk))) {
    return true;
  } else if ((al_eq(al_head(kk), al_sym("struct")) || al_eq(al_head(kk), al_sym("data"))) &&
    al_is_pair(al_tail(kk))) {
    return al_or(
      al_has(inv_set, al_head(al_tail(kk))),
      [&]() -> AlVal {
        return xan_t14_kind_inv_in_p(al_tail(al_tail(kk)), inv_set);
      }
    );
  } else if (al_eq(al_head(kk), al_sym("opt"))) {
    return xan_t14_slot_inv_p(al_tail(kk), inv_set);
  } else if (al_eq(al_head(kk), al_sym("union")) || al_eq(al_head(kk), al_sym("tuple"))) {
    return xan_t14_slots_inv_p(al_tail(kk), inv_set);
  } else {
    return nullptr;
  }
}

/// True when any kind in a member list is an invariant-carrying slot.
[[nodiscard]] AlVal xan_t14_slots_inv_p(auto ks, auto inv_set) {
  if (!al_is_pair(ks)) {
    return nullptr;
  } else if (al_truthy(xan_t14_slot_inv_p(al_head(ks), inv_set))) {
    return true;
  } else {
    return xan_t14_slots_inv_p(al_tail(ks), inv_set);
  }
}

/// True when term `tid` is a `match` binder whose field invariant was assumed from a validated scrutinee.
[[nodiscard]] AlVal xan_t14_ev_inv_ok_p(auto tid, auto evs) {
  if (al_is_null(evs)) {
    return nullptr;
  } else if (al_eq(al_at_c<0>(al_head(evs)), al_sym("inv-ok")) &&
    (al_head(al_at_c<1>(al_head(evs))) == tid)) {
    return true;
  } else {
    return xan_t14_ev_inv_ok_p(tid, al_tail(evs));
  }
}

/// Rejects an unvalidated argument for a slot that stores an invariant-carrying struct or ADT, unless the argument is
/// a `match` binder of a validated scrutinee: the receiver would otherwise assume the invariant of a value nothing
/// checked, laundering a forged payload into a trusted one.
[[nodiscard]] AlVal xan_t14_utd_inv_args(auto aks, auto aids, auto st, auto pkinds, auto smap, auto dmap, auto what) {
  if (!al_truthy(xan_any_utd_p(aks))) {
    return al_cons(true, nullptr);
  } else {
    return xan_t14_utd_inv_loop(
      aks,
      aids,
      xan_st_evs(st),
      pkinds,
      xan_t14_inv_types(smap, dmap),
      what
    );
  }
}

/// Walks argument kinds against slot kinds for `xan-t14-utd-inv-args`.
[[nodiscard]] AlVal xan_t14_utd_inv_loop(auto aks, auto aids, auto evs, auto pkinds, auto inv_set, auto what) {
  if (al_is_null(aks) || al_is_null(pkinds) || al_is_null(aids)) {
    return al_cons(true, nullptr);
  } else if (al_truthy(xan_utd_p(al_head(aks))) &&
    al_truthy(xan_t14_slot_inv_p(al_head(pkinds), inv_set)) &&
    (!(al_truthy(xan_t14_ev_inv_ok_p(al_head(aids), evs))))) {
    return al_cons(nullptr, al_cat("Verification error: unvalidated argument passed to ", what, " where the slot type carries a field invariant nothing checked (fail closed)"));
  } else {
    return xan_t14_utd_inv_loop(al_tail(aks), al_tail(aids), evs, al_tail(pkinds), inv_set, what);
  }
}

