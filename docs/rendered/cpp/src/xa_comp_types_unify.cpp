// [Alien pure view (cpp) | 172 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_gtyp_claim_push_pol(auto xs, auto pol, auto rem);
[[nodiscard]] AlVal xa_gtyp_eff_claim_pol_p(auto stk, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_claim_bot_p(auto ts, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_pos_loop(auto stk, auto subst, auto n, auto seen);
[[nodiscard]] AlVal xa_gtyp_absorb_deep_loop(auto stk, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_nom_pol_claim_p(auto t0, auto pos, auto subst);
[[nodiscard]] AlVal xa_gtyp_nom_tbl_claim_p(auto t0, auto key, auto subst);
[[nodiscard]] AlVal xa_gtyp_tp_marked_p(auto nm, auto subst);
[[nodiscard]] AlVal xa_gtyp_tp_nmarked_p(auto nm, auto subst);
[[nodiscard]] AlVal xa_gtyp_claim_noms(auto keys, auto st0);
[[nodiscard]] AlVal xa_gtyp_claim_decls(auto keys, auto st0, auto acc);
[[nodiscard]] AlVal xa_gtyp_claim_tmap(auto tps, auto acc);
[[nodiscard]] AlVal xa_gtyp_claim_fix(auto decls, auto ptbl, auto ntbl, auto tvtbl);
[[nodiscard]] AlVal xa_gtyp_claim_pass(auto decls, auto ptbl, auto ntbl, auto tvtbl, auto moved, auto pend);
[[nodiscard]] AlVal xa_gtyp_inf_ret_tp_out_p(auto nm, auto grhit);
[[nodiscard]] AlVal xa_gtyp_res_tp_out_p(auto nm, auto stk, auto n);
[[nodiscard]] AlVal xa_gtyp_raw_pol_push(auto xs, auto pol, auto rem);
[[nodiscard]] AlVal xa_gtyp_raw_pol_flip(auto pol);
[[nodiscard]] AlVal xa_gtyp_raw_tp_out_p(auto nm, auto stk, auto n);
[[nodiscard]] AlVal xa_gtyp_eff_tp_recheck_if(auto hn, auto frec, auto ghit, auto bound0, auto neg, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eff_tp_drain(auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_eff_tp_drain_loop(auto refs, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_has_uv_ge_deep_p(auto stk, auto min_gid, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_tmap_vals(auto tps, auto tmap, auto acc);
[[nodiscard]] AlVal xa_gtyp_eff_remap_tmap(auto tps, auto tmap, auto uvmap, auto subst, auto acc);
[[nodiscard]] AlVal xa_gtyp_uv_rename(auto t0, auto uvmap, auto subst);
[[nodiscard]] AlVal xa_gtyp_uv_ren_subst(auto stk, auto uvmap, auto subst, auto ren, auto n);
[[nodiscard]] AlVal xa_gtyp_strip_vec_tp_cont(auto val, auto kstk);
[[nodiscard]] AlVal xa_gtyp_strip_het_list(auto h);
[[nodiscard]] AlVal xa_gtyp_unify_loop_n(auto stk, auto subst, auto n0);
[[nodiscard]] AlVal xa_gtyp_unify_uv_t1(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_uv_t2(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_nil_t1(auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_or_t1(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_or_t2(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_strs(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_h_h(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_str_h(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_h_g(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_g_h(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_fn(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_gm_gm(auto t1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_eff_cov(auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_het_slots(auto ls1, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_lit_slots(auto ls1, auto ls2, auto t2, auto rem, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_rigid_raw_p(auto r, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_sink_bad_p(auto a, auto e, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_sinks_bad_p(auto as, auto es, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_sink_loop(auto stk, auto subst, auto n, auto seen);
[[nodiscard]] AlVal xa_gtyp_unify_or_some(auto t1, auto ms, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_or_some_plain(auto t1, auto ms, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_or_all(auto ss, auto ms, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_unify_or_every(auto ss, auto tk, auto subst, auto n);
[[nodiscard]] AlVal xa_gtyp_init_dyn(auto st0, auto wlim, auto w);
[[nodiscard]] AlVal xa_gtyp_with_fn(auto fn, auto dyn);
[[nodiscard]] AlVal xa_gtyp_subst_strict_p(auto subst);
[[nodiscard]] AlVal xa_gtyp_inv_mode(auto name);
[[nodiscard]] AlVal xa_gtyp_inv_mode_at(auto name, auto mode, auto idx, auto subst);
[[nodiscard]] AlVal xa_gtyp_push_g_args(auto name, auto mode, auto as, auto bs, auto subst, auto idx, auto rem);
[[nodiscard]] AlVal xa_gtyp_inv_recheck_push(auto name, auto mode, auto as, auto bs, auto subst, auto rem);
[[nodiscard]] AlVal xa_gtyp_lit_bot_loop(auto stk, auto n);
[[nodiscard]] AlVal xa_gtyp_has_bot_p(auto t0, auto subst);
[[nodiscard]] AlVal xa_gtyp_has_bot_loop(auto stk, auto subst, auto n, auto seen);
[[nodiscard]] AlVal xa_gtyp_bot_fill(auto a, auto e, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_narrow(auto a, auto e, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_fill_ev(auto a, auto e, auto subst, auto kstk, auto n, auto cm);
[[nodiscard]] AlVal xa_gtyp_bot_fill_cont(auto val, auto subst, auto kstk, auto n, auto cm);
[[nodiscard]] AlVal xa_gtyp_bot_fill_align(auto de, auto da, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_fill_same_head(auto de, auto da, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_fill_or_member(auto de, auto ms, auto subst, auto found);
[[nodiscard]] AlVal xa_gtyp_bot_fill_alits(auto de, auto da);
[[nodiscard]] AlVal xa_gtyp_bot_fill_hlits(auto de, auto da);
[[nodiscard]] AlVal xa_gtyp_bot_keep(auto ta, auto tk, auto subst);
[[nodiscard]] AlVal xa_gtyp_uv_chain_end(auto tp, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_rebind_p(auto r, auto to, auto tb, auto subst);
[[nodiscard]] AlVal xa_gtyp_bot_rebind_push(auto pr, auto t1, auto t2, auto subst, auto rem);
[[nodiscard]] AlVal xa_gtyp_het_vec_slots_p(auto h);
[[nodiscard]] AlVal xa_gtyp_join_eff(auto e1, auto e2);
[[nodiscard]] AlVal xa_gtyp_list_pair_shapes_p(auto dl, auto dp);
[[nodiscard]] AlVal xa_gtyp_meet_pair_fit(auto dp, auto dl, auto dyn);
[[nodiscard]] AlVal xa_gtyp_join_vn_one(auto dv, auto dother, auto subst);

/// Sub-effecting check: returns `t` when actual effect `eff1` is permitted by expected effect `eff2`
/// (an unconstrained `nil` actual effect cannot satisfy an explicit monomorphic effect bound).
[[nodiscard]] AlVal xa_gtyp_eff_sub_p(auto eff1, auto eff2) {
  if (al_is_null(eff2)) {
    return true;
  } else if (al_truthy(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, eff2)))) {
    return true;
  } else if (al_is_null(eff1)) {
    return nullptr;
  } else {
    return al_and(
      al_equal((al_nth(int64_t{1}, eff1) & al_nth(int64_t{1}, eff2)), al_nth(int64_t{1}, eff1)),
      [&]() -> AlVal {
        return xa_gtyp_evars_subset_p(al_nth(int64_t{2}, eff1), al_nth(int64_t{2}, eff2));
      }
    );
  }
}

/// True when an effect record pins a DEFINITE effect (a capability set, `!pure` or a rigid effect variable) rather
/// than `!dyn`, which already admits every effect, or an instantiated call-site placeholder still to be bound.
[[nodiscard]] AlVal xa_gtyp_eff_definite_p(auto ef) {
  return (al_is_pair(ef) &&
    al_equal(al_head(ef), "eff") &&
    al_equal((al_nth(int64_t{1}, ef) & int64_t{256}), int64_t{0}) &&
    al_is_null(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, ef))));
}

/// True when type `t0` (bound unification variables followed through `subst`) makes a definite effect claim in a
/// POSITIVE position: a nominal effect argument (`(Router !pure)`) or a function type's effect (`(fn (i64) i64 !e)`)
/// that is `xa-gtyp-eff-definite-p`, wherever the holder reads a value of the type (the type itself, a function's
/// effect and result, a container's elements) or receives one back through a callback (a parameter of a parameter).
/// A user nominal whose declared fields make such a claim (`xa-gtyp-nom-claim-p`) and a type parameter a generic
/// re-check marks (`xa-gtyp-tp-marked-p`, or `xa-gtyp-tp-nmarked-p` in the negative reading) claim too. A function's own parameters are negative: they only constrain
/// what the holder passes in. Effects are erased at runtime, so no value of unknown type may be cast to such a type:
/// a `(Router !pure)` forged from `any` would let an effect-tracked call through it run its real effect uncharged.
[[nodiscard]] AlVal xa_gtyp_eff_claim_p(auto stk, auto subst, auto n) {
  return xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(stk, true, nullptr), subst, n);
}

/// Pushes each type of `xs` onto worklist `rem` as a `(type . positive-p)` item of polarity `pol`.
[[nodiscard]] AlVal xa_gtyp_claim_push_pol(auto xs, auto pol, auto rem) {
  if (al_is_null(al_is_pair(xs))) {
    return rem;
  } else {
    return xa_gtyp_claim_push_pol(al_tail(xs), pol, al_cons(al_cons(al_head(xs), pol), rem));
  }
}

/// Pushes each type argument of a `("g"/"m" name args)` term onto `xa-gtyp-eff-claim-pol-p`'s worklist using
/// that parameter's computed variance (`'strict` pushes both polarities, `'contra` flips `pos`).
[[nodiscard]] AlVal xa_gtyp_claim_push_g(auto name, auto args, auto pos, auto idx, auto subst, auto rem) {
  if (al_is_null(al_is_pair(args))) {
    return rem;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, xa_gtyp_inv_mode(name), idx, subst);
    const auto a = al_head(args);
    const auto rem1 = [&]() -> AlVal {
      if (al_eq(m, al_sym("strict"))) {
        return al_cons(al_cons(a, true), al_cons(al_cons(a, nullptr), rem));
      } else if (al_eq(m, al_sym("contra"))) {
        return al_cons(al_cons(a, (!al_truthy(pos))), rem);
      } else {
        return al_cons(al_cons(a, pos), rem);
      }
    }();
    return xa_gtyp_claim_push_g(name, al_tail(args), pos, (idx + int64_t{1}), subst, rem1);
  }
}

/// Worker of `xa-gtyp-eff-claim-p` over `(type . positive-p)` items; a function type's parameters flip polarity,
/// parameterized containers/nominals apply each argument position's computed variance (`xa-gtyp-claim-push-g`), and a
/// user nominal claims through the table of its item's polarity (`xa-gtyp-nom-pol-claim-p`).
[[nodiscard]] AlVal xa_gtyp_eff_claim_pol_p(auto stk, auto subst, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto it = al_head(stk);
    const auto t0 = xa_gtyp_deref(al_head(it), subst);
    const auto pos = al_tail(it);
    const auto rem = al_tail(stk);
    if (n > (int64_t{4} * xa_gtyp_size_lim())) {
      return true;
    } else if (al_is_null(al_is_pair(t0))) {
      if (al_is_str(t0) && al_truthy(xa_gtyp_nom_pol_claim_p(t0, pos, subst))) {
        return true;
      } else {
        return xa_gtyp_eff_claim_pol_p(rem, subst, (n + int64_t{1}));
      }
    } else if (al_equal(al_head(t0), "eff")) {
      if (al_truthy(pos) && al_truthy(xa_gtyp_eff_definite_p(t0))) {
        return true;
      } else {
        return xa_gtyp_eff_claim_pol_p(rem, subst, (n + int64_t{1}));
      }
    } else if (al_equal(al_head(t0), "fn")) {
      if (al_truthy(pos) && al_truthy(xa_gtyp_eff_definite_p(xa_gtyp_fn_eff(t0)))) {
        return true;
      } else {
        return xa_gtyp_eff_claim_pol_p(
          al_cons(al_cons(al_nth(int64_t{2}, t0), pos), xa_gtyp_claim_push_pol(al_nth(int64_t{1}, t0), (!al_truthy(pos)), rem)),
          subst,
          (n + int64_t{1})
        );
      }
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      if (al_truthy(xa_gtyp_nom_pol_claim_p(t0, pos, subst))) {
        return true;
      } else {
        const auto lits = xa_nth_safe(int64_t{3}, t0);
        return xa_gtyp_eff_claim_pol_p(
          xa_gtyp_claim_push_g(
            al_nth(int64_t{1}, t0),
            al_nth(int64_t{2}, t0),
            pos,
            int64_t{0},
            subst,
            al_if(al_is_pair(lits), [&]() { return xa_gtyp_claim_push_pol(lits, pos, rem); }, [&]() { return rem; })
          ),
          subst,
          (n + int64_t{1})
        );
      }
    } else if (al_equal(al_head(t0), "tp")) {
      if (al_truthy(al_if(al_truthy(pos), [&]() { return xa_gtyp_tp_marked_p(al_nth(int64_t{1}, t0), subst); }, [&]() { return xa_gtyp_tp_nmarked_p(al_nth(int64_t{1}, t0), subst); }))) {
        return true;
      } else {
        return xa_gtyp_eff_claim_pol_p(rem, subst, (n + int64_t{1}));
      }
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_eff_claim_pol_p(
        xa_gtyp_claim_push_pol(
          xa_gtyp_het_obl(t0),
          pos,
          al_if(al_is_pair(lits), [&]() { return xa_gtyp_claim_push_pol(lits, pos, rem); }, [&]() { return rem; })
        ),
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_eff_claim_pol_p(
        xa_gtyp_claim_push_pol(al_nth(int64_t{1}, t0), pos, rem),
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_eff_claim_pol_p(
        al_cons(al_cons(al_nth(int64_t{1}, t0), pos), rem),
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_eff_claim_pol_p(
        al_cons(al_cons(al_nth(int64_t{1}, t0), pos), al_cons(al_cons(al_nth(int64_t{2}, t0), pos), rem)),
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_eff_claim_pol_p(
        al_cons(al_cons(al_nth(int64_t{2}, t0), pos), rem),
        subst,
        (n + int64_t{1})
      );
    } else {
      return xa_gtyp_eff_claim_pol_p(rem, subst, (n + int64_t{1}));
    }
  }
}

/// True when an unknown actual (`any`, or the bare `fn` / container name standing for every instance) may NOT be
/// cast to expected type `t2` because `t2` makes a definite effect claim (`xa-gtyp-eff-claim-p`).
[[nodiscard]] AlVal xa_gtyp_eff_cast_bad_p(auto t2, auto subst) {
  return al_and(
    (!al_is_null(t2)),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(t2, "__err__"))),
        [&]() -> AlVal {
          return al_or(
            xa_gtyp_claim_bot_p(al_list(t2), subst),
            [&]() -> AlVal {
              return xa_gtrec_cast_bad_p(t2, subst);
            }
          );
        }
      );
    }
  );
}

/// True when a type in `ts` makes a definite effect claim (`xa-gtyp-eff-claim-p`) or holds a bottom slot `"__err__"` in
/// a POSITIVE position (bound unification variables followed): a bottom slot claims its values never exist, which no
/// unknown or wider value satisfies, so every guard keeping a claiming type against `any` must keep bottom out too.
[[nodiscard]] AlVal xa_gtyp_claim_bot_p(auto ts, auto subst) {
  return al_or(
    xa_gtyp_eff_claim_p(ts, subst, int64_t{0}),
    [&]() -> AlVal {
      return xa_gtyp_bot_pos_loop(
        xa_gtyp_claim_push_pol(ts, true, nullptr),
        subst,
        int64_t{0},
        nullptr
      );
    }
  );
}

/// Worker of `xa-gtyp-claim-bot-p` over `(type . positive-p)` items (a function type's parameters flip polarity, the
/// top-level bottom of an item counts only below the root), true on a positive `"__err__"` below the root.
[[nodiscard]] AlVal xa_gtyp_bot_pos_loop(auto stk, auto subst, auto n, auto seen) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto it = al_head(stk);
    const auto raw = al_head(it);
    const auto pos = al_tail(it);
    const auto mk = al_if((al_is_pair(raw) && al_equal(al_head(raw), "uv") && al_is_pair(al_tail(raw))), [&]() { return al_cat(al_str(xa_gtyp_uv_key(al_nth(int64_t{1}, raw))), (al_truthy(pos) ? "+" : "-")); }, [&]() { return nullptr; });
    const auto t0 = al_if(((!al_is_null(mk)) && (!(al_is_null(xa_sb_has_p(mk, seen))))), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(raw, subst); });
    const auto seen_2 = al_if(al_is_null(mk), [&]() { return seen; }, [&]() { return xa_avl_put(mk, true, seen); });
    const auto rem = al_tail(stk);
    if (n > (int64_t{4} * xa_gtyp_size_lim())) {
      return true;
    } else if (al_is_null(al_is_pair(t0))) {
      if (al_truthy(pos) && al_equal(t0, "__err__") && (n > int64_t{0})) {
        return true;
      } else {
        return xa_gtyp_bot_pos_loop(rem, subst, (n + int64_t{1}), seen_2);
      }
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_gtyp_bot_pos_loop(
        al_cons(al_cons(al_nth(int64_t{2}, t0), pos), xa_gtyp_claim_push_pol(al_nth(int64_t{1}, t0), (!al_truthy(pos)), rem)),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      return xa_gtyp_bot_pos_loop(
        xa_gtyp_claim_push_g(
          al_nth(int64_t{1}, t0),
          al_nth(int64_t{2}, t0),
          pos,
          int64_t{0},
          subst,
          al_if(al_is_pair(lits), [&]() { return xa_gtyp_claim_push_pol(lits, pos, rem); }, [&]() { return rem; })
        ),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_bot_pos_loop(
        al_if(al_is_pair(lits), [&]() { return xa_gtyp_claim_push_pol(lits, pos, rem); }, [&]() { return rem; }),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_bot_pos_loop(
        xa_gtyp_claim_push_pol(al_nth(int64_t{1}, t0), pos, rem),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_bot_pos_loop(
        al_cons(al_cons(al_nth(int64_t{1}, t0), pos), rem),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_bot_pos_loop(
        al_cons(al_cons(al_nth(int64_t{1}, t0), pos), al_cons(al_cons(al_nth(int64_t{2}, t0), pos), rem)),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_bot_pos_loop(
        al_cons(al_cons(al_nth(int64_t{2}, t0), pos), rem),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else {
      return xa_gtyp_bot_pos_loop(rem, subst, (n + int64_t{1}), seen_2);
    }
  }
}

/// True when unification variable key `key` is RIGID in `subst`: its binding was fixed by a receiver (it flowed into a
/// type holding bottom), so its bottom slots must stay empty and are never refilled.
[[nodiscard]] AlVal xa_gtyp_rigid_key_p(auto key, auto subst) {
  const auto rs = al_get(subst, " ?rigid");
  return ((!al_is_null(rs)) && (!(al_is_null(xa_sb_has_p(key, rs)))));
}

/// `subst` with unification variable key `key` marked rigid (`xa-gtyp-rigid-key-p`).
[[nodiscard]] AlVal xa_gtyp_rigid_mark(auto key, auto subst) {
  return xa_avl_put(" ?rigid", xa_avl_put(key, true, al_get(subst, " ?rigid")), subst);
}

/// The binding key of the chain end of the raw term `r` when `r` is a bound, non-rigid unification variable whose binding
/// holds bottom (`xa-gtyp-has-bot-p`), else nil: such a FLEXIBLE binding only ever took values in, so a further value
/// refills its bottom slots (`xa-gtyp-bot-fill`).
[[nodiscard]] AlVal xa_gtyp_flex_bot_key(auto r, auto subst) {
  if (al_is_pair(r) &&
    al_equal(al_head(r), "uv") &&
    al_is_pair(al_tail(r)) &&
    (!(al_is_null(al_get(subst, xa_gtyp_uv_key(al_nth(int64_t{1}, r))))))) {
    const auto key = xa_gtyp_uv_key(al_nth(int64_t{1}, xa_gtyp_uv_chain_end(r, subst)));
    if (al_is_null(xa_gtyp_rigid_key_p(key, subst)) &&
      al_truthy(xa_gtyp_has_bot_p(al_get(subst, key), subst))) {
      return key;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when an invariant or contravariant argument of `("g"/"m" name args)` claims in either polarity, so a branch join or bare `let` annotation must keep that contract.
[[nodiscard]] AlVal xa_gtyp_eff_erase_args_bad_p(auto name, auto mode, auto args, auto idx, auto subst) {
  if (al_is_null(al_is_pair(args))) {
    return nullptr;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    if ((al_eq(m, al_sym("strict")) || al_eq(m, al_sym("contra"))) &&
      al_truthy(xa_gtyp_eff_claim_either_p(al_head(args), subst))) {
      return true;
    } else {
      return xa_gtyp_eff_erase_args_bad_p(name, mode, al_tail(args), (idx + int64_t{1}), subst);
    }
  }
}

/// Wrapper testing whether collapsing `t1` (`("g"/"m" name args)` or `("vn" ...)`) to a bare type string discards an
/// invariant or contravariant definite effect claim, or a negative effect obligation its readers would see as `any`
/// (`xa-gtyp-erase-neg-p`, `(list pure-g)` as `list`, `(vec pure-g 1)` as `vec`).
[[nodiscard]] AlVal xa_gtyp_eff_erase_bad_p(auto t1, auto subst) {
  return al_or(
    al_and(
      xa_gtyp_vn_p(t1),
      [&]() -> AlVal {
        return xa_gtyp_eff_claim_neg_p(al_nth(int64_t{2}, t1), subst);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(t1),
        [&]() -> AlVal {
          return al_and(
            (al_equal(al_head(t1), "g") || al_equal(al_head(t1), "m")),
            [&]() -> AlVal {
              return al_or(
                xa_gtyp_eff_erase_args_bad_p(
                  al_nth(int64_t{1}, t1),
                  xa_gtyp_inv_mode(al_nth(int64_t{1}, t1)),
                  al_nth(int64_t{2}, t1),
                  int64_t{0},
                  subst
                ),
                [&]() -> AlVal {
                  return xa_gtyp_erase_neg_p(t1, subst);
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Binds every unbound unification variable inside expected type `t2` to `any` when an unknown actual meets it,
/// as when `(g x)` passes an `any` to the open parameter of `(lambda (y) y)`, or `(pick x r)` of
/// `(def (pick A) ((xs (list A)) (d A)) -> A ...)` an `any` or bare-`list` `x`. A variable that absorbed an unknown
/// value is `any` from then on, exactly as one meeting a heterogeneous slot is: binding it later to `(Router !pure)`
/// (here through `d`) would let every value it types, the unknown one included, pass for a pure router. A variable
/// already bound is left alone, except that a flexible binding holding bottom (`xa-gtyp-flex-bot-key`) has its bottom
/// slots refilled with `any`: `(pick (None) x)` with an unknown `x` is an `(Opt any)`, never an `(Opt __err__)`.
[[nodiscard]] AlVal xa_gtyp_absorb_unk_deep(auto t2, auto subst) {
  return xa_gtyp_absorb_deep_loop(al_list(t2), subst, int64_t{0});
}

/// Worker of `xa-gtyp-absorb-unk-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
[[nodiscard]] AlVal xa_gtyp_absorb_deep_loop(auto stk, auto subst, auto n) {
  if (al_is_null(stk)) {
    return subst;
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk_in(n, (int64_t{4} * xa_gtyp_size_lim()), subst);
    const auto fk = xa_gtyp_flex_bot_key(al_head(stk), subst);
    const auto subst_2 = [&]() -> AlVal {
      if (al_is_null(fk)) {
        return subst;
      } else {
        return xa_avl_put(
          fk,
          xa_gtyp_resolve_eval(
            xa_gtyp_bot_fill(nullptr, al_get(subst, fk), subst),
            subst,
            nullptr
          ),
          subst
        );
      }
    }();
    const auto t0 = xa_gtyp_deref(al_head(stk), subst_2);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(t0))) {
      return xa_gtyp_absorb_deep_loop(rem, subst_2, (n + int64_t{1}));
    } else if (al_equal(al_head(t0), "uv")) {
      return xa_gtyp_absorb_deep_loop(
        rem,
        xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, t0)), nullptr, subst_2),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      return xa_gtyp_absorb_deep_loop(
        xa_rev_prepend(
          al_nth(int64_t{2}, t0),
          al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; })
        ),
        subst_2,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_gtyp_absorb_deep_loop(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        subst_2,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_absorb_deep_loop(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        subst_2,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_absorb_deep_loop(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        subst_2,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_absorb_deep_loop(
        al_cons(al_nth(int64_t{1}, t0), rem),
        subst_2,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_absorb_deep_loop(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst_2,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_absorb_deep_loop(
        al_cons(al_nth(int64_t{2}, t0), rem),
        xa_vlu_tx_absorb_slot(al_nth(int64_t{3}, t0), subst_2),
        (n + int64_t{1})
      );
    } else {
      return xa_gtyp_absorb_deep_loop(rem, subst_2, (n + int64_t{1}));
    }
  }
}

/// Name of the user nominal a resolved term refers to: the `"struct:<name>"` string a struct or ADT evaluates to
/// (`"data:"` / `"adt:"` too), the nominal code `"nt:<name>:<rk>"` of a newtype, or the head of a `("g" name args)`
/// application; else nil.
[[nodiscard]] AlVal xa_gtyp_claim_nom_name(auto t0) {
  if (al_is_str(t0)) {
    const auto n = al_len(t0);
    if ((n > int64_t{7}) && al_string_eq_at(t0, int64_t{0}, "struct:")) {
      return al_sub(t0, int64_t{7}, n);
    } else if ((n > int64_t{5}) && al_string_eq_at(t0, int64_t{0}, "data:")) {
      return al_sub(t0, int64_t{5}, n);
    } else if ((n > int64_t{4}) && al_string_eq_at(t0, int64_t{0}, "adt:")) {
      return al_sub(t0, int64_t{4}, n);
    } else if (al_truthy(xa_nt_code_p(t0))) {
      return xa_nt_code_name(t0);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(t0) &&
    (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) &&
    al_is_str(al_nth(int64_t{1}, t0))) {
    return al_nth(int64_t{1}, t0);
  } else {
    return nullptr;
  }
}

/// True when the user nominal `t0` names is in the effect-claim table `xa-gtyp-init-dyn` seeds into `subst` under
/// `" ?eclaims"` (`xa-gtyp-claim-noms`): one of its declared fields, such as the `r` of
/// `(struct Holder2 (r (Router !pure)))`, makes a definite effect claim no type argument of it covers.
[[nodiscard]] AlVal xa_gtyp_nom_claim_p(auto t0, auto subst) {
  return xa_gtyp_nom_tbl_claim_p(t0, " ?eclaims", subst);
}

/// True when the user nominal `t0` names is in the NEGATIVE effect-claim table (`" ?enclaims"`): a declared field owes
/// an obligation its holder must supply, as `(struct Box (f (fn ((fn (i64) i64 !pure)) i64)))` makes every caller of
/// `f` pass a pure callback, so a Box escaping into `any` would let an index read hand `f` an impure one.
[[nodiscard]] AlVal xa_gtyp_nom_negclaim_p(auto t0, auto subst) {
  return xa_gtyp_nom_tbl_claim_p(t0, " ?enclaims", subst);
}

/// The nominal claim read in polarity `pos`: the positive table for a positive item, the negative table otherwise.
[[nodiscard]] AlVal xa_gtyp_nom_pol_claim_p(auto t0, auto pos, auto subst) {
  if (al_truthy(pos)) {
    return xa_gtyp_nom_claim_p(t0, subst);
  } else {
    return xa_gtyp_nom_negclaim_p(t0, subst);
  }
}

/// True when the user nominal `t0` names is an entry of the claim table stored under `key` in `subst`.
[[nodiscard]] AlVal xa_gtyp_nom_tbl_claim_p(auto t0, auto key, auto subst) {
  const auto tbl = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, key); });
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

/// True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked effect-carrying in `subst`
/// (`" ?efftp"`, seeded by `xa-gtyp-init-dyn` for the generic re-check `xa-gtyp-eff-tp-recheck` runs on claiming calls).
[[nodiscard]] AlVal xa_gtyp_tp_marked_p(auto nm, auto subst) {
  const auto ms = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?efftp"); });
  const auto root = xa_gtyp_tp_root_name(nm);
  return al_and(
    (!al_is_null(ms)),
    [&]() -> AlVal {
      return al_and((!(al_equal(root, ""))), [&]() -> AlVal { return xa_sb_has_p(root, ms); });
    }
  );
}

/// True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked as owing a negative effect
/// obligation (`" ?effntp"`): the re-check of a generic a call instantiates with such a type, as `(launder pure-g)`.
[[nodiscard]] AlVal xa_gtyp_tp_nmarked_p(auto nm, auto subst) {
  const auto ms = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return al_get(subst, " ?effntp"); });
  const auto root = xa_gtyp_tp_root_name(nm);
  return al_and(
    (!al_is_null(ms)),
    [&]() -> AlVal {
      return al_and((!(al_equal(root, ""))), [&]() -> AlVal { return xa_sb_has_p(root, ms); });
    }
  );
}

/// Joins two field-use variances in the lattice `'none < ('cov, 'contra) < 'inv` (`'invt`, invariant for type parameters but effect-transparent, normalizes to `'inv` at the parameter).
[[nodiscard]] AlVal xa_gtyp_var_join(auto v1, auto v2) {
  if (al_eq(v1, al_sym("none"))) {
    return v2;
  } else if (al_eq(v2, al_sym("none"))) {
    return v1;
  } else if (al_eq(v1, v2)) {
    return v1;
  } else {
    return al_sym("inv");
  }
}

/// Composes an enclosing polarity `outer` with a nested parameter variance `inner` (`contra * contra = cov`).
[[nodiscard]] AlVal xa_gtyp_var_compose(auto outer, auto inner) {
  if (al_eq(outer, al_sym("none")) || al_eq(inner, al_sym("none"))) {
    return al_sym("none");
  } else if (al_eq(outer, al_sym("inv")) ||
    al_eq(inner, al_sym("inv")) ||
    al_eq(outer, al_sym("invt")) ||
    al_eq(inner, al_sym("invt"))) {
    return al_sym("inv");
  } else if (al_eq(outer, al_sym("cov"))) {
    return inner;
  } else if (al_eq(inner, al_sym("cov"))) {
    return outer;
  } else {
    return al_sym("cov");
  }
}

/// Builds a list of `n` `'none` entries as the initial variance vector for a generic struct or ADT.
[[nodiscard]] AlVal xa_gtyp_tvar_init_list(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_gtyp_tvar_init_list((n - int64_t{1}), al_cons(al_sym("none"), acc));
  }
}

/// Collects `(name tparams raw-fields)` records for every generic `" ?typmeta:<name>"` in `st0` and seeds
/// `tbl` with all-`'none` variance lists, returning `(decls . tbl)`.
[[nodiscard]] AlVal xa_gtyp_tvar_decls(auto keys, auto st0, auto decls, auto tbl) {
  if (al_is_null(keys)) {
    return al_cons(decls, tbl);
  } else {
    const auto k = al_head(keys);
    if (al_is_str(k) && (al_len(k) > int64_t{10}) && al_string_eq_at(k, int64_t{0}, " ?typmeta:")) {
      const auto tm = al_get(st0, k);
      const auto ntp = al_nth(int64_t{0}, tm);
      if (al_is_int(ntp) && (ntp > int64_t{0})) {
        const auto nm = al_sub(k, int64_t{10}, al_len(k));
        const auto tps = al_nth(int64_t{1}, tm);
        const auto raws = al_if(al_truthy(xa_nth_safe(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); });
        return xa_gtyp_tvar_decls(
          al_tail(keys),
          st0,
          al_cons(al_list(nm, tps, raws), decls),
          xa_avl_put(nm, xa_gtyp_tvar_init_list(xa_list_len(tps), nullptr), tbl)
        );
      } else {
        return xa_gtyp_tvar_decls(al_tail(keys), st0, decls, tbl);
      }
    } else {
      return xa_gtyp_tvar_decls(al_tail(keys), st0, decls, tbl);
    }
  }
}

/// Seeds a per-declaration parameter->variance AVL map from formal names `tps` and their current variances `vs`.
[[nodiscard]] AlVal xa_gtyp_tvar_vmap_seed(auto tps, auto vs, auto acc) {
  if (al_is_null(tps) || al_is_null(vs)) {
    return acc;
  } else {
    return xa_gtyp_tvar_vmap_seed(
      al_tail(tps),
      al_tail(vs),
      xa_avl_put(al_head(tps), al_head(vs), acc)
    );
  }
}

/// Reads back the ordered variance list for `tps` from `vmap`.
[[nodiscard]] AlVal xa_gtyp_tvar_vmap_read(auto tps, auto vmap, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    const auto hit = xa_avl_get(al_head(tps), vmap);
    return xa_gtyp_tvar_vmap_read(
      al_tail(tps),
      vmap,
      al_cons(al_if(al_is_null(hit), [&]() { return al_sym("inv"); }, [&]() { return al_tail(hit); }), acc)
    );
  }
}

/// Pushes each raw type expression in `xs` onto worklist `rem` with polarity `pol` (skipping `'none`).
[[nodiscard]] AlVal xa_gtyp_tvar_push_pol(auto xs, auto pol, auto rem) {
  if (al_is_null(al_is_pair(xs)) || al_eq(pol, al_sym("none"))) {
    return rem;
  } else {
    return xa_gtyp_tvar_push_pol(al_tail(xs), pol, al_cons(al_cons(al_head(xs), pol), rem));
  }
}

/// Pushes arguments `args` of a user generic application using its current parameter variances `vs` composed
/// with `pol`, skipping positions whose composed variance is `'none`.
[[nodiscard]] AlVal xa_gtyp_tvar_push_nom(auto args, auto vs, auto pol, auto rem) {
  if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(vs))) {
    return rem;
  } else {
    const auto p1 = xa_gtyp_var_compose(pol, al_head(vs));
    return xa_gtyp_tvar_push_nom(
      al_tail(args),
      al_tail(vs),
      pol,
      al_if(al_eq(p1, al_sym("none")), [&]() { return rem; }, [&]() { return al_cons(al_cons(al_head(args), p1), rem); })
    );
  }
}

/// Marks every parameter in `tps` as `'inv` (fail-closed fallback on worklist budget exhaustion).
[[nodiscard]] AlVal xa_gtyp_tvar_all_inv(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    return xa_gtyp_tvar_all_inv(al_tail(tps), xa_avl_put(al_head(tps), al_sym("inv"), acc));
  }
}

/// Explicit-stack walk over `(raw-type . polarity)` items updating `vmap` for one generic struct or ADT under
/// the current module variance table `tbl`. Builtin `pid` and mutable `!vec`/`!map` force `'inv`, `fn` params
/// flip polarity, immutable containers preserve polarity, and unknown nominals or budget overflow fail closed.
[[nodiscard]] AlVal xa_gtyp_tvar_walk(auto stk, auto tps, auto tbl, auto vmap, auto n) {
  if (al_is_null(stk)) {
    return vmap;
  } else if (n > (int64_t{4} * xa_gtyp_size_lim())) {
    return xa_gtyp_tvar_all_inv(tps, nullptr);
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto pol = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_null(x) || al_eq(pol, al_sym("none"))) {
      return xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + int64_t{1}));
    } else if (al_is_sym(x)) {
      const auto low = al_string_downcase(al_str(x));
      const auto hit = xa_avl_get(low, vmap);
      return xa_gtyp_tvar_walk(
        rem,
        tps,
        tbl,
        [&]() -> AlVal {
          if (al_is_null(hit)) {
            return vmap;
          } else {
            return xa_avl_put(
              low,
              xa_gtyp_var_join(
                al_tail(hit),
                al_if(al_eq(pol, al_sym("invt")), [&]() { return al_sym("inv"); }, [&]() { return pol; })
              ),
              vmap
            );
          }
        }(),
        (n + int64_t{1})
      );
    } else if (al_is_null(al_is_pair(x))) {
      return xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + int64_t{1}));
    } else if (al_truthy(xa_eff_list_targ_p(x))) {
      return xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(x, pol, rem), tps, tbl, vmap, (n + int64_t{1}));
    } else if (al_truthy(xa_proper_list_p(x)) && al_is_sym(al_head(x))) {
      const auto hs = al_string_downcase(al_str(al_head(x)));
      const auto args = al_tail(x);
      if (al_equal(hs, "fn")) {
        const auto fps = xa_nth_safe(int64_t{0}, args);
        const auto fret = xa_nth_safe(int64_t{1}, args);
        const auto feff = xa_nth_safe(int64_t{2}, args);
        const auto r1 = al_if(al_is_null(feff), [&]() { return rem; }, [&]() { return al_cons(al_cons(feff, al_if(al_eq(pol, al_sym("invt")), [&]() { return al_sym("cov"); }, [&]() { return pol; })), rem); });
        const auto r2 = al_cons(al_cons(fret, pol), r1);
        const auto r3 = al_if(al_truthy(xa_proper_list_p(fps)), [&]() { return xa_gtyp_tvar_push_pol(fps, xa_gtyp_var_compose(pol, al_sym("contra")), r2); }, [&]() { return r2; });
        return xa_gtyp_tvar_walk(r3, tps, tbl, vmap, (n + int64_t{1}));
      } else if (al_truthy(xa_str_in(hs, "pid", "!vec", "!map"))) {
        return xa_gtyp_tvar_walk(
          xa_gtyp_tvar_push_pol(args, al_sym("inv"), rem),
          tps,
          tbl,
          vmap,
          (n + int64_t{1})
        );
      } else if (al_truthy(xa_str_in(hs, "pair", "tuple", "future"))) {
        return xa_gtyp_tvar_walk(
          xa_gtyp_tvar_push_pol(args, al_sym("invt"), rem),
          tps,
          tbl,
          vmap,
          (n + int64_t{1})
        );
      } else if (al_equal(hs, "map")) {
        return xa_gtyp_tvar_walk(
          xa_gtyp_tvar_push_map(args, pol, rem),
          tps,
          tbl,
          vmap,
          (n + int64_t{1})
        );
      } else if (al_truthy(xa_str_in(hs, "vec", "list", "pvec", "?", "or", "values"))) {
        return xa_gtyp_tvar_walk(
          xa_gtyp_tvar_push_pol(args, pol, rem),
          tps,
          tbl,
          vmap,
          (n + int64_t{1})
        );
      } else if (al_truthy(xa_str_in(hs, "record", "!record"))) {
        return xa_gtyp_tvar_walk(
          xa_gtyp_tvar_push_pol(
            xa_rec_raw_field_types(x),
            al_if(al_equal(hs, "record"), [&]() { return pol; }, [&]() { return al_sym("inv"); }),
            rem
          ),
          tps,
          tbl,
          vmap,
          (n + int64_t{1})
        );
      } else if (al_equal(hs, "struct")) {
        return xa_gtyp_tvar_walk(rem, tps, tbl, vmap, (n + int64_t{1}));
      } else {
        const auto hit = xa_avl_get(hs, tbl);
        if ((!al_is_null(hit)) && al_equal(xa_list_len(al_tail(hit)), xa_list_len(args))) {
          return xa_gtyp_tvar_walk(
            xa_gtyp_tvar_push_nom(args, al_tail(hit), pol, rem),
            tps,
            tbl,
            vmap,
            (n + int64_t{1})
          );
        } else {
          return xa_gtyp_tvar_walk(
            xa_gtyp_tvar_push_pol(args, al_sym("inv"), rem),
            tps,
            tbl,
            vmap,
            (n + int64_t{1})
          );
        }
      }
    } else {
      return xa_gtyp_tvar_walk(
        al_cons(al_cons(al_head(x), al_sym("inv")), al_cons(al_cons(al_tail(x), al_sym("inv")), rem)),
        tps,
        tbl,
        vmap,
        (n + int64_t{1})
      );
    }
  }
}

/// One fixpoint pass over all generic struct/ADT declarations `decls`, returning `(changed-p . updated-tbl)`.
[[nodiscard]] AlVal xa_gtyp_tvar_pass(auto decls, auto tbl, auto changed) {
  if (al_is_null(decls)) {
    return al_cons(changed, tbl);
  } else {
    const auto d = al_head(decls);
    const auto nm = al_nth(int64_t{0}, d);
    const auto tps = al_nth(int64_t{1}, d);
    const auto raws = al_nth(int64_t{2}, d);
    const auto old = al_tail(xa_avl_get(nm, tbl));
    const auto vmap0 = xa_gtyp_tvar_vmap_seed(tps, old, nullptr);
    const auto vmap1 = xa_gtyp_tvar_walk(
      xa_gtyp_tvar_push_pol(raws, al_sym("cov"), nullptr),
      tps,
      tbl,
      vmap0,
      int64_t{0}
    );
    const auto cur = xa_gtyp_tvar_vmap_read(tps, vmap1, nullptr);
    if (al_equal(cur, old)) {
      return xa_gtyp_tvar_pass(al_tail(decls), tbl, changed);
    } else {
      return xa_gtyp_tvar_pass(al_tail(decls), xa_avl_put(nm, cur, tbl), true);
    }
  }
}

/// Iterates `xa-gtyp-tvar-pass` to a least fixpoint over the height-2 variance lattice (cycle-safe on recursive
/// and mutually recursive generic structs and ADTs).
[[nodiscard]] AlVal xa_gtyp_tvar_fix(auto decls, auto tbl) {
  const auto r = xa_gtyp_tvar_pass(decls, tbl, nullptr);
  if (al_truthy(al_head(r))) {
    return xa_gtyp_tvar_fix(decls, al_tail(r));
  } else {
    return al_tail(r);
  }
}

/// Computes the field-use variance table (`name -> (v0 v1 ...)`) for all generic structs and ADTs in `st0`,
/// or `nil` when none exist.
[[nodiscard]] AlVal xa_gtyp_tvar_noms(auto keys, auto st0) {
  const auto dt = xa_gtyp_tvar_decls(keys, st0, nullptr, nullptr);
  if (al_is_null(al_head(dt))) {
    return nullptr;
  } else {
    return xa_gtyp_tvar_fix(al_head(dt), al_tail(dt));
  }
}

/// Returns `st0` with its generic struct/ADT field-use variance table stored under `" ?tvar"` when non-empty.
[[nodiscard]] AlVal xa_gtyp_with_tvar_noms(auto keys, auto st0) {
  const auto tbl = xa_gtyp_tvar_noms(keys, st0);
  if (al_is_null(tbl)) {
    return st0;
  } else {
    return al_put(st0, " ?tvar", tbl);
  }
}

/// `st0` with the positive and negative effect-claim tables of its user nominals (`xa-gtyp-claim-noms` over its
/// `keys`) under `" ?eclaims"` and `" ?enclaims"`, each stored when non-empty.
[[nodiscard]] AlVal xa_gtyp_with_claim_noms(auto keys, auto st0) {
  const auto tbls = xa_gtyp_claim_noms(keys, st0);
  const auto st1 = al_if(al_is_null(al_head(tbls)), [&]() { return st0; }, [&]() { return al_put(st0, " ?eclaims", al_head(tbls)); });
  if (al_is_null(al_tail(tbls))) {
    return st1;
  } else {
    return al_put(st1, " ?enclaims", al_tail(tbls));
  }
}

/// Effect-claim tables `(positive . negative)` (each `name -> t`, or nil) of the user nominals recorded in `st0`: a
/// struct or ADT whose declared field types make a definite effect claim by themselves in the positive reading
/// (`xa-gtyp-eff-claim-p`), or owe one in the negative reading (`xa-gtyp-eff-claim-neg-p`, as a field
/// `(fn ((fn (i64) i64 !pure)) i64)` does), with its own type parameters rigid and its effect parameters standing
/// for `!dyn` (its type arguments cover those), directly or through a field of another qualifying nominal; iterated
/// to a joint fixpoint over the finite set of declarations. A refined newtype claims positively from the start
/// (`xa-nt-refined-claims`): its predicate is erased like an effect, so no unknown value may be cast into it, and
/// every nominal, generic instantiation or function type holding one inherits the claim through the same guards.
[[nodiscard]] AlVal xa_gtyp_claim_noms(auto keys, auto st0) {
  const auto decls = xa_gtyp_claim_decls(keys, st0, nullptr);
  const auto tvtbl = xa_sb_get_val(" ?tvar", st0);
  const auto rtbl = al_if(al_truthy(xa_sb_has_p(" ?nt", st0)), [&]() { return xa_nt_refined_claims(keys, st0, nullptr); }, [&]() { return nullptr; });
  if (al_is_null(decls)) {
    return al_cons(rtbl, nullptr);
  } else {
    return xa_gtyp_claim_fix(decls, rtbl, nullptr, tvtbl);
  }
}

/// `(name . field-types)` for every user nominal recorded under `" ?typmeta:<name>"` among `keys` of `st0` (an
/// ADT's variants flattened), its field types evaluated with `xa-gtyp-claim-tmap`.
[[nodiscard]] AlVal xa_gtyp_claim_decls(auto keys, auto st0, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    if (al_is_str(k) && (al_len(k) > int64_t{10}) && al_string_eq_at(k, int64_t{0}, " ?typmeta:")) {
      const auto tm = al_get(st0, k);
      const auto raws = al_if(al_truthy(xa_nth_safe(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); });
      const auto fts = xa_gtyp_raw_list(
        raws,
        xa_gtyp_claim_tmap(al_nth(int64_t{1}, tm), nullptr),
        st0,
        nullptr
      );
      return xa_gtyp_claim_decls(
        al_tail(keys),
        st0,
        al_if(al_is_null(fts), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_sub(k, int64_t{10}, al_len(k)), fts), acc); })
      );
    } else {
      return xa_gtyp_claim_decls(al_tail(keys), st0, acc);
    }
  }
}

/// Type-parameter map of `xa-gtyp-claim-decls`: a type parameter stays a rigid `("tp" name)` and an effect
/// parameter `"!e"` reads as `!dyn`, so only the claims a declaration pins itself count.
[[nodiscard]] AlVal xa_gtyp_claim_tmap(auto tps, auto acc) {
  if (al_is_null(al_is_pair(tps))) {
    return acc;
  } else if (al_is_str(al_head(tps)) &&
    (al_len(al_head(tps)) > int64_t{1}) &&
    al_equal(al_at_c<0>(al_head(tps)), int64_t{33})) {
    return xa_gtyp_claim_tmap(
      al_tail(tps),
      xa_avl_put(al_head(tps), al_list("eff", int64_t{256}, nullptr), acc)
    );
  } else if (al_is_str(al_head(tps))) {
    return xa_gtyp_claim_tmap(
      al_tail(tps),
      xa_avl_put(al_head(tps), al_list("tp", al_head(tps)), acc)
    );
  } else {
    return xa_gtyp_claim_tmap(al_tail(tps), acc);
  }
}

/// Joint fixpoint of `xa-gtyp-claim-noms` over the positive table `ptbl` and the negative table `ntbl`: each pass reads
/// every pending declaration's fields both ways under the current tables, enters it into the table of each reading
/// that claims and keeps it pending until it is in both; a pass that enters nothing ends the iteration (at most two
/// per declaration, as the tables only grow). Returns `(ptbl . ntbl)`.
[[nodiscard]] AlVal xa_gtyp_claim_fix(auto decls, auto ptbl, auto ntbl, auto tvtbl) {
  const auto r = xa_gtyp_claim_pass(decls, ptbl, ntbl, tvtbl, nullptr, nullptr);
  if (al_truthy(al_nth(int64_t{0}, r))) {
    return xa_gtyp_claim_fix(
      al_nth(int64_t{3}, r),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r),
      tvtbl
    );
  } else {
    return al_cons(ptbl, ntbl);
  }
}

/// One pass of `xa-gtyp-claim-fix`, returning `(moved-p ptbl ntbl pending)`.
[[nodiscard]] AlVal xa_gtyp_claim_pass(auto decls, auto ptbl, auto ntbl, auto tvtbl, auto moved, auto pend) {
  if (al_is_null(decls)) {
    return al_list(moved, ptbl, ntbl, pend);
  } else {
    const auto d = al_head(decls);
    const auto nm = al_head(d);
    const auto s0 = xa_avl_put(
      " ?enclaims",
      ntbl,
      xa_avl_put(
        " ?eclaims",
        ptbl,
        al_if(al_is_null(tvtbl), [&]() { return nullptr; }, [&]() { return xa_avl_put(" ?tvar", tvtbl, nullptr); })
      )
    );
    const auto p0 = (!(al_is_null(xa_sb_get_val(nm, ptbl))));
    const auto n0 = (!(al_is_null(xa_sb_get_val(nm, ntbl))));
    const auto p1 = al_or(p0, [&]() -> AlVal { return xa_gtyp_eff_claim_p(al_tail(d), s0, int64_t{0}); });
    const auto n1 = al_or(
      n0,
      [&]() -> AlVal {
        return xa_gtyp_eff_claim_pol_p(
          xa_gtyp_claim_push_pol(al_tail(d), nullptr, nullptr),
          s0,
          int64_t{0}
        );
      }
    );
    const auto moved1 = al_or(
      moved,
      [&]() -> AlVal {
        return al_or(
          al_and(p1, [&]() -> AlVal { return (!al_truthy(p0)); }),
          [&]() -> AlVal {
            return al_and(n1, [&]() -> AlVal { return (!al_truthy(n0)); });
          }
        );
      }
    );
    return xa_gtyp_claim_pass(
      al_tail(decls),
      al_if((al_truthy(p1) && (!al_truthy(p0))), [&]() { return xa_avl_put(nm, true, ptbl); }, [&]() { return ptbl; }),
      al_if((al_truthy(n1) && (!al_truthy(n0))), [&]() { return xa_avl_put(nm, true, ntbl); }, [&]() { return ntbl; }),
      tvtbl,
      moved1,
      al_if((al_truthy(p1) && al_truthy(n1)), [&]() { return pend; }, [&]() { return al_cons(d, pend); })
    );
  }
}

/// Type parameters among `tps` that a generic instantiation `tmap` binds (under `subst`) to a type making a definite
/// effect claim (`neg` nil), or to one owing a negative effect obligation (`neg` t, `xa-gtyp-eff-claim-neg-p`).
[[nodiscard]] AlVal xa_gtyp_eff_tp_bound(auto tps, auto tmap, auto subst, auto acc, auto neg) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    const auto hit = xa_avl_get(al_head(tps), tmap);
    const auto hot = al_and(
      (!al_is_null(hit)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(al_tail(hit))),
          [&]() -> AlVal {
            return al_if(al_truthy(neg), [&]() { return xa_gtyp_eff_claim_neg_p(al_tail(hit), subst); }, [&]() { return xa_gtyp_eff_claim_p(al_list(al_tail(hit)), subst, int64_t{0}); });
          }
        );
      }
    );
    return xa_gtyp_eff_tp_bound(
      al_tail(tps),
      tmap,
      subst,
      al_if(al_truthy(hot), [&]() { return al_cons(al_head(tps), acc); }, [&]() { return acc; }),
      neg
    );
  }
}

/// Type parameters among `tps` through which a value can flow from the generic back to its caller, judged on the
/// generic's raw signature `ghit` (`(params . ret)`): those occurring in the result type, in a parameter of a
/// function-typed parameter, or anywhere inside a user nominal or `pid` (whose variance is not tracked). A generic
/// declaring no result type returns the type inferred for its body, `grhit` from `grtbl` (`xa-gtyp-inf-ret-tp-out-p`).
/// A parameter met only in plain argument positions such as `(xs (list A))` only receives values, so the body, which
/// sees it rigid, can never hand a forged one to code trusting its instantiation.
[[nodiscard]] AlVal xa_gtyp_tp_out_filter(auto tps, auto ghit, auto grhit, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else if (al_is_null(ghit) ||
    al_truthy(xa_gtyp_raw_tp_out_p(
      al_head(tps),
      al_cons(al_cons(al_tail(ghit), al_sym("pos")), xa_gtyp_raw_pol_push(al_head(ghit), al_sym("neg"), nullptr)),
      int64_t{0}
    )) ||
    (al_is_null(al_tail(ghit)) && al_truthy(xa_gtyp_inf_ret_tp_out_p(al_head(tps), grhit)))) {
    return xa_gtyp_tp_out_filter(al_tail(tps), ghit, grhit, al_cons(al_head(tps), acc));
  } else {
    return xa_gtyp_tp_out_filter(al_tail(tps), ghit, grhit, acc);
  }
}

/// True when type parameter `nm` of a generic declaring no result type can flow back through the result inferred for
/// its body, `grhit` (rigid parameters read `("tp" nm)`): it occurs there at a positive or invariant position
/// (`xa-gtyp-res-tp-out-p`), or the inferred result is missing (`any`) or widened (`xa-gtyp-widened-p`), which fails
/// closed. `(def (sneak A) ((x A) (y any)) (mv-let ((r A)) y r))` returns its rigid `A` while declaring nothing.
[[nodiscard]] AlVal xa_gtyp_inf_ret_tp_out_p(auto nm, auto grhit) {
  return al_or(
    al_is_null(grhit),
    [&]() -> AlVal {
      return al_or(
        xa_gtyp_widened_p(grhit),
        [&]() -> AlVal {
          return xa_gtyp_res_tp_out_p(nm, al_list(al_cons(grhit, al_sym("pos"))), int64_t{0});
        }
      );
    }
  );
}

/// `xa-gtyp-raw-tp-out-p` over resolved type terms: true when the rigid parameter `("tp" nm)` occurs at a positive or
/// invariant position of the `(term . polarity)` worklist `stk`. A function type flips the polarity of its parameters,
/// the builtin immutable containers keep it, any other application (a user nominal, `pid`) is invariant, and an
/// unknown form or a budget past 4x `xa-gtyp-size-lim` answers true (fails closed). An unbound variable of an inferred
/// result is generalized at every call (`xa-gtyp-fresh-uvs-eval`), so it never carries the parameter.
[[nodiscard]] AlVal xa_gtyp_res_tp_out_p(auto nm, auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (n > (int64_t{4} * xa_gtyp_size_lim())) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto pol = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(x))) {
      return xa_gtyp_res_tp_out_p(nm, rem, (n + int64_t{1}));
    } else if (al_equal(al_head(x), "tp")) {
      if ((!(al_eq(pol, al_sym("neg")))) &&
        al_equal(xa_gtyp_tp_root_name(al_nth(int64_t{1}, x)), nm)) {
        return true;
      } else {
        return xa_gtyp_res_tp_out_p(nm, rem, (n + int64_t{1}));
      }
    } else if (al_truthy(xa_str_in(al_head(x), "uv", "eff"))) {
      return xa_gtyp_res_tp_out_p(nm, rem, (n + int64_t{1}));
    } else if (al_equal(al_head(x), "fn")) {
      return xa_gtyp_res_tp_out_p(
        nm,
        al_cons(al_cons(al_nth(int64_t{2}, x), pol), xa_gtyp_raw_pol_push(al_nth(int64_t{1}, x), xa_gtyp_raw_pol_flip(pol), rem)),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(x), "g") || al_equal(al_head(x), "m")) {
      const auto lits = xa_nth_safe(int64_t{3}, x);
      const auto p1 = [&]() -> AlVal {
        if (al_truthy(xa_str_in(
          al_nth(int64_t{1}, x),
          "list",
          "vec",
          "pvec",
          "pair",
          "tuple",
          "map",
          "future"
        ))) {
          return pol;
        } else {
          return al_sym("both");
        }
      }();
      return xa_gtyp_res_tp_out_p(
        nm,
        xa_gtyp_raw_pol_push(
          al_nth(int64_t{2}, x),
          p1,
          al_if(al_is_pair(lits), [&]() { return xa_gtyp_raw_pol_push(lits, p1, rem); }, [&]() { return rem; })
        ),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(x), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, x);
      return xa_gtyp_res_tp_out_p(
        nm,
        al_if(al_is_pair(lits), [&]() { return xa_gtyp_raw_pol_push(lits, pol, rem); }, [&]() { return rem; }),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(x), "or") || al_equal(al_head(x), "values")) {
      return xa_gtyp_res_tp_out_p(
        nm,
        xa_gtyp_raw_pol_push(al_nth(int64_t{1}, x), pol, rem),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(x), "?")) {
      return xa_gtyp_res_tp_out_p(
        nm,
        al_cons(al_cons(al_nth(int64_t{1}, x), pol), rem),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(x), "u")) {
      return xa_gtyp_res_tp_out_p(
        nm,
        al_cons(al_cons(al_nth(int64_t{1}, x), pol), al_cons(al_cons(al_nth(int64_t{2}, x), pol), rem)),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(x), "vn")) {
      return xa_gtyp_res_tp_out_p(
        nm,
        al_cons(al_cons(al_nth(int64_t{2}, x), pol), rem),
        (n + int64_t{1})
      );
    } else {
      return true;
    }
  }
}

/// Pushes each raw type of `xs` with polarity `pol` (`'pos`, `'neg` or `'both`) onto `rem`.
[[nodiscard]] AlVal xa_gtyp_raw_pol_push(auto xs, auto pol, auto rem) {
  if (al_is_null(al_is_pair(xs))) {
    return rem;
  } else {
    return xa_gtyp_raw_pol_push(al_tail(xs), pol, al_cons(al_cons(al_head(xs), pol), rem));
  }
}

/// Flips a raw-type polarity across a function parameter (`'both` stays).
[[nodiscard]] AlVal xa_gtyp_raw_pol_flip(auto pol) {
  if (al_eq(pol, al_sym("pos"))) {
    return al_sym("neg");
  } else if (al_eq(pol, al_sym("neg"))) {
    return al_sym("pos");
  } else {
    return al_sym("both");
  }
}

/// True when type parameter `nm` occurs at a positive or invariant position of the `(raw-type . polarity)`
/// worklist `stk`; a budget past 4x `xa-gtyp-size-lim` answers true (fails closed).
[[nodiscard]] AlVal xa_gtyp_raw_tp_out_p(auto nm, auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (n > (int64_t{4} * xa_gtyp_size_lim())) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto pol = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if ((!al_is_null(x)) &&
        (!(al_eq(pol, al_sym("neg")))) &&
        al_equal(al_string_downcase(al_str(x)), nm)) {
        return true;
      } else {
        return xa_gtyp_raw_tp_out_p(nm, rem, (n + int64_t{1}));
      }
    } else if (al_is_null(al_is_pair(x)) || al_is_null(xa_proper_list_p(x))) {
      return xa_gtyp_raw_tp_out_p(nm, rem, (n + int64_t{1}));
    } else if (al_is_sym(al_head(x)) && al_equal(al_string_downcase(al_str(al_head(x))), "fn")) {
      const auto ps = xa_nth_safe(int64_t{1}, x);
      return xa_gtyp_raw_tp_out_p(
        nm,
        al_cons(al_cons(xa_nth_safe(int64_t{2}, x), pol), al_if(al_truthy(xa_proper_list_p(ps)), [&]() { return xa_gtyp_raw_pol_push(ps, xa_gtyp_raw_pol_flip(pol), rem); }, [&]() { return rem; })),
        (n + int64_t{1})
      );
    } else if (al_is_sym(al_head(x)) &&
      al_truthy(xa_str_in(
        al_string_downcase(al_str(al_head(x))),
        "list",
        "vec",
        "pvec",
        "pair",
        "tuple",
        "?",
        "or",
        "values",
        "map",
        "future"
      ))) {
      return xa_gtyp_raw_tp_out_p(nm, xa_gtyp_raw_pol_push(al_tail(x), pol, rem), (n + int64_t{1}));
    } else {
      return xa_gtyp_raw_tp_out_p(nm, xa_gtyp_raw_pol_push(x, al_sym("both"), rem), (n + int64_t{1}));
    }
  }
}

/// True when every type-parameter name in `tps` is in AVL set `done`.
[[nodiscard]] AlVal xa_gtyp_str_list_in_avl_p(auto tps, auto done) {
  if (al_is_null(tps)) {
    return true;
  } else if (al_is_null(done) || al_is_null(xa_sb_has_p(al_head(tps), done))) {
    return nullptr;
  } else {
    return xa_gtyp_str_list_in_avl_p(al_tail(tps), done);
  }
}

/// Re-runs the generic checker over the body `frec` of `fn` with the type parameters in AVL set `tpavl` marked as
/// claiming (`" ?efftp"`, seeded into the substitution by `xa-gtyp-init-dyn`), so a body casting an unknown value into
/// one of them is refused, or with `neg` as owing a negative effect obligation (`" ?effntp"`), so a body letting one
/// escape into `any` is refused. A generic declaring no result type is checked against the result inferred for its body
/// (`grtbl`, its variables renamed apart by `xa-gtyp-fresh-uvs-eval`) unless that result is missing or widened. The set
/// is also kept as `" ?efftp-active:<fn>"` (`" ?effntp-active:<fn>"`), so polymorphic recursion re-checks only when it
/// marks a further parameter (at most `|tps|` nested re-checks per function and reading). Returns the sandbox work clock
/// `w`, advanced by the re-check when `state` has a budget.
[[nodiscard]] AlVal xa_gtyp_eff_tp_recheck(auto fn, auto frec, auto ghit, auto tpavl, auto neg, auto state, auto w) {
  const auto st0a = al_at_c<3>(state);
  const auto funs = al_at_c<1>(state);
  const auto grtbl = al_at_c<5>(state);
  const auto wlim = al_at_c<8>(state);
  const auto st0 = [&]() -> AlVal {
    if (al_truthy(neg)) {
      return xa_sb_put(
        " ?efftp",
        nullptr,
        xa_sb_put(" ?effntp", tpavl, xa_sb_put(al_cat(" ?effntp-active:", fn), tpavl, st0a))
      );
    } else {
      return xa_sb_put(
        " ?effntp",
        nullptr,
        xa_sb_put(" ?efftp", tpavl, xa_sb_put(al_cat(" ?efftp-active:", fn), tpavl, st0a))
      );
    }
  }();
  const auto rawps = al_head(ghit);
  const auto fntps = xa_sb_get_val(al_cat(" ?gfntp:", fn), st0);
  const auto sktmap = xa_gtyp_ret_only_tmap(
    fn,
    rawps,
    st0,
    al_if(al_is_null(fntps), [&]() { return nullptr; }, [&]() { return xa_gtyp_skolem_tmap(fntps, nullptr); })
  );
  const auto ptypes = xa_rest_fix_ptypes(fn, st0, xa_gtyp_raw_list(rawps, sktmap, st0, nullptr));
  const auto dyni = xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w));
  const auto gret = al_if(al_is_null(al_tail(ghit)), [&]() { return xa_sb_get_val(fn, grtbl); }, [&]() { return nullptr; });
  const auto gfr = al_if((al_is_null(gret) || al_truthy(xa_gtyp_widened_p(gret))), [&]() { return nullptr; }, [&]() { return xa_gtyp_fresh_uvs_eval(gret, nullptr, nullptr, nullptr, al_tail(dyni)); });
  const auto ret = [&]() -> AlVal {
    if (!al_is_null(al_tail(ghit))) {
      return xa_gtyp_raw_eval(al_tail(ghit), sktmap, st0, nullptr);
    } else if (al_is_null(gfr)) {
      return nullptr;
    } else {
      return al_nth(int64_t{0}, gfr);
    }
  }();
  const auto env0 = xa_gtyp_env_bind_params(al_nth(int64_t{2}, frec), ptypes, al_cons(nullptr, nullptr));
  const auto msets = xa_sb_get_val(" ?gtyp-msets", st0);
  const auto st = xa_gtyp_make_state(
    fn,
    funs,
    al_at_c<2>(state),
    st0,
    al_if(al_is_null(msets), [&]() { return nullptr; }, [&]() { return al_get(msets, fn); }),
    grtbl,
    nullptr,
    sktmap,
    wlim
  );
  const auto dyn0 = xa_gtyp_chk_loop(
    xa_gtyp_chk_push_seq(al_nth(int64_t{3}, frec), env0, ret, nullptr),
    st,
    al_if(al_is_null(gfr), [&]() { return dyni; }, [&]() { return al_cons(al_head(dyni), al_nth(int64_t{2}, gfr)); })
  );
  const auto dyn = xa_gtyp_eff_tp_drain(st, dyn0);
  if (al_is_null(wlim)) {
    return w;
  } else {
    return al_tail(dyn);
  }
}

/// At an instantiation `tmap` of generic module function `hn` with type parameters `tps`, re-checks the body
/// (`xa-gtyp-eff-tp-recheck`) for the parameters a value can flow back through (`xa-gtyp-tp-out-filter`) that the
/// instantiation binds to a claiming type (`xa-gtyp-eff-tp-bound`), and for every parameter it binds to a type owing a
/// negative effect obligation (a value of it flows into the body, which must not hand it to `any`), each unless all of
/// them are already active for `hn`. A body the module does not hold, as for a generic imported from a separately
/// compiled unit, cannot be re-checked, so such an instantiation is refused (fail closed). Skipped while return types
/// are inferred. Returns `dyn`, its work clock advanced in a sandbox.
[[nodiscard]] AlVal xa_gtyp_eff_tp_chk_call(auto hn, auto tps, auto tmap, auto state, auto dyn) {
  if (al_is_null(tps) || (!al_is_null(al_at_c<6>(state)))) {
    return dyn;
  } else {
    const auto st0 = al_at_c<3>(state);
    const auto ghit = xa_sb_get_val(al_cat(" ?gfn:", hn), st0);
    const auto grhit = al_if((al_is_null(ghit) || (!al_is_null(al_tail(ghit)))), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(hn, al_at_c<5>(state)); });
    const auto bound = [&]() -> AlVal {
      if (al_is_null(ghit)) {
        return nullptr;
      } else {
        return xa_gtyp_eff_tp_bound(
          xa_gtyp_tp_out_filter(tps, ghit, grhit, nullptr),
          tmap,
          al_head(dyn),
          nullptr,
          nullptr
        );
      }
    }();
    const auto nbound = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return xa_gtyp_eff_tp_bound(tps, tmap, al_head(dyn), nullptr, true); });
    const auto funs = al_at_c<1>(state);
    const auto frec = al_if(al_is_null(funs), [&]() { return nullptr; }, [&]() { return al_get(funs, hn); });
    if (al_is_null(bound) && al_is_null(nbound)) {
      return dyn;
    } else if (al_is_null(frec) || al_is_null(al_nth(int64_t{3}, frec))) {
      throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(al_at_c<0>(state), al_cat(": generic ", al_cat(hn, al_cat(" is defined in a separately compiled unit, so its body cannot be re-checked for the ", "effect-carrying instantiation of its type parameters; compile the units together")))))));
    } else {
      return xa_gtyp_eff_tp_recheck_if(
        hn,
        frec,
        ghit,
        nbound,
        true,
        state,
        xa_gtyp_eff_tp_recheck_if(hn, frec, ghit, bound, nullptr, state, dyn)
      );
    }
  }
}

/// Re-checks generic `hn` (`xa-gtyp-eff-tp-recheck`) with its type parameters `bound` marked claiming (`neg` nil) or
/// as owing a negative obligation (`neg` t), unless all of them are already active for `hn` in that reading; a length
/// or row variable instantiated under `xa-gtyp-lr-key` is marked by its own name, the one its body reads. Returns
/// `dyn`, its work clock advanced in a sandbox.
[[nodiscard]] AlVal xa_gtyp_eff_tp_recheck_if(auto hn, auto frec, auto ghit, auto bound0, auto neg, auto state, auto dyn) {
  if (al_is_null(bound0)) {
    return dyn;
  } else {
    const auto bound = xa_gtyp_lr_plain_list(bound0, nullptr);
    const auto prev = xa_sb_get_val(
      al_cat((al_truthy(neg) ? " ?effntp-active:" : " ?efftp-active:"), hn),
      al_at_c<3>(state)
    );
    if (al_truthy(xa_gtyp_str_list_in_avl_p(bound, prev))) {
      return dyn;
    } else {
      const auto w = xa_gtyp_eff_tp_recheck(
        hn,
        frec,
        ghit,
        xa_str_list_to_avl(bound, prev),
        neg,
        state,
        al_tail(dyn)
      );
      if (al_is_null(al_at_c<8>(state))) {
        return dyn;
      } else {
        return al_cons(al_head(dyn), w);
      }
    }
  }
}

/// `dyn` with an instantiation `tmap` of generic `nm` (type parameters `tps`), a direct call or a first-class
/// reference, recorded under `" ?efftp-refs"` in its substitution, so `xa-gtyp-eff-tp-drain` re-checks the body
/// against the bindings the instantiation has once the enclosing body is fully unified: `(funcall sneak r1 r2)`
/// binds `A` only after the reference is typed, and an empty `(vec)` argument may be bound to `(vec (Router !pure))`
/// by a later use.
[[nodiscard]] AlVal xa_gtyp_eff_tp_note_ref(auto nm, auto tps, auto tmap, auto state, auto dyn) {
  if (al_is_null(tps) || (!al_is_null(al_at_c<6>(state)))) {
    return dyn;
  } else {
    const auto s0 = al_head(dyn);
    const auto old = al_if(al_is_null(s0), [&]() { return nullptr; }, [&]() { return al_get(s0, " ?efftp-refs"); });
    return al_cons(xa_avl_put(" ?efftp-refs", al_cons(al_list(nm, tps, tmap), old), s0), al_tail(dyn));
  }
}

/// Re-checks every generic instantiation recorded in `dyn` (`xa-gtyp-eff-tp-note-ref`: direct calls and first-class
/// references) against the bindings it has at the end of the enclosing body.
[[nodiscard]] AlVal xa_gtyp_eff_tp_drain(auto state, auto dyn) {
  const auto refs = al_if(al_is_null(al_head(dyn)), [&]() { return nullptr; }, [&]() { return al_get(al_head(dyn), " ?efftp-refs"); });
  if (al_is_null(refs) || (!al_is_null(al_at_c<6>(state)))) {
    return dyn;
  } else {
    return xa_gtyp_eff_tp_drain_loop(refs, state, dyn);
  }
}

/// Worker of `xa-gtyp-eff-tp-drain`.
[[nodiscard]] AlVal xa_gtyp_eff_tp_drain_loop(auto refs, auto state, auto dyn) {
  if (al_is_null(refs)) {
    return dyn;
  } else {
    const auto r = al_head(refs);
    return xa_gtyp_eff_tp_drain_loop(
      al_tail(refs),
      state,
      xa_gtyp_eff_tp_chk_call(
        al_nth(int64_t{0}, r),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r),
        state,
        dyn
      )
    );
  }
}

/// The recorded generic references among `refs` whose instantiation shares a variable of a `let`-polymorphic
/// binding (an unbound variable with id >= `bgid`, at any depth: `xa-gtyp-has-uv-ge-deep-p`), which
/// `xa-gtyp-bind-val-type` keeps with the binding.
[[nodiscard]] AlVal xa_gtyp_eff_refs_ge(auto refs, auto bgid, auto subst, auto acc) {
  if (al_is_null(refs)) {
    return acc;
  } else {
    const auto r = al_head(refs);
    return xa_gtyp_eff_refs_ge(
      al_tail(refs),
      bgid,
      subst,
      [&]() -> AlVal {
        if (al_truthy(xa_gtyp_has_uv_ge_deep_p(
          xa_gtyp_tmap_vals(al_nth(int64_t{1}, r), al_nth(int64_t{2}, r), nullptr),
          bgid,
          subst,
          int64_t{0}
        ))) {
          return al_cons(r, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// `xa-gtyp-has-uv-ge-p` over every constructor that can hold a variable, the literal element types of `"g"` and
/// `"h"` terms and the element of a length-indexed vector (`(sneak (vec x x) z)` binds `A` to `("vn" "vec" x 2)`)
/// included: true when a term of `stk` holds an unbound variable with id >= `min_gid`. A budget past 4x
/// `xa-gtyp-size-lim` nodes answers true (fails closed).
[[nodiscard]] AlVal xa_gtyp_has_uv_ge_deep_p(auto stk, auto min_gid, auto subst, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (n > (int64_t{4} * xa_gtyp_size_lim())) {
      return true;
    } else if (al_is_null(al_is_pair(t0))) {
      return xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + int64_t{1}));
    } else if (al_equal(al_head(t0), "uv")) {
      if (al_nth(int64_t{1}, t0) >= min_gid) {
        return true;
      } else {
        return xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + int64_t{1}));
      }
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      return xa_gtyp_has_uv_ge_deep_p(
        xa_rev_prepend(
          al_nth(int64_t{2}, t0),
          al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; })
        ),
        min_gid,
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_gtyp_has_uv_ge_deep_p(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        min_gid,
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_has_uv_ge_deep_p(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        min_gid,
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_has_uv_ge_deep_p(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        min_gid,
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_has_uv_ge_deep_p(
        al_cons(al_nth(int64_t{1}, t0), rem),
        min_gid,
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_has_uv_ge_deep_p(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        min_gid,
        subst,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_has_uv_ge_deep_p(
        al_cons(al_nth(int64_t{2}, t0), rem),
        min_gid,
        subst,
        (n + int64_t{1})
      );
    } else {
      return xa_gtyp_has_uv_ge_deep_p(rem, min_gid, subst, (n + int64_t{1}));
    }
  }
}

/// Values of `tmap` for the names `tps`.
[[nodiscard]] AlVal xa_gtyp_tmap_vals(auto tps, auto tmap, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    const auto h = xa_avl_get(al_head(tps), tmap);
    return xa_gtyp_tmap_vals(
      al_tail(tps),
      tmap,
      al_if(al_is_null(h), [&]() { return acc; }, [&]() { return al_cons(al_tail(h), acc); })
    );
  }
}

/// Re-records the generic references `refs` a `let`-polymorphic binding kept for one use of it, renaming their
/// instantiation variables through `uvmap` to the use's fresh copies.
[[nodiscard]] AlVal xa_gtyp_eff_remap_refs(auto refs, auto uvmap, auto subst, auto acc) {
  if (al_is_null(refs)) {
    return acc;
  } else {
    const auto r = al_head(refs);
    const auto tps = al_nth(int64_t{1}, r);
    const auto ntmap = xa_gtyp_eff_remap_tmap(tps, al_nth(int64_t{2}, r), uvmap, subst, nullptr);
    return xa_gtyp_eff_remap_refs(
      al_tail(refs),
      uvmap,
      subst,
      al_cons(al_list(al_nth(int64_t{0}, r), tps, ntmap), acc)
    );
  }
}

/// Renames each type parameter's binding in `tmap` through `uvmap` (keys are printed variable ids) at any depth
/// (`xa-gtyp-uv-rename`): `(sneak (list x) z)` in a `let`-polymorphic lambda binds `A` to `("g" "list" (x))`, whose
/// `x` must become the use's fresh copy too, or the use's bindings never reach the re-check.
[[nodiscard]] AlVal xa_gtyp_eff_remap_tmap(auto tps, auto tmap, auto uvmap, auto subst, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    const auto k = al_head(tps);
    const auto h = xa_avl_get(k, tmap);
    const auto nv = al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return xa_gtyp_uv_rename(al_tail(h), uvmap, subst); });
    return xa_gtyp_eff_remap_tmap(al_tail(tps), tmap, uvmap, subst, xa_avl_put(k, nv, acc));
  }
}

/// Type `t0`, resolved under `subst`, with every unbound unification variable that `uvmap` renames (keys are printed
/// variable ids) replaced by its copy wherever it occurs: the renamings are added to `subst` as bindings of the old
/// variables (`xa-gtyp-uv-ren-subst`), which `xa-gtyp-resolve-eval` then substitutes through every constructor.
[[nodiscard]] AlVal xa_gtyp_uv_rename(auto t0, auto uvmap, auto subst) {
  if (al_is_null(t0)) {
    return nullptr;
  } else {
    return xa_gtyp_resolve_eval(
      t0,
      xa_gtyp_uv_ren_subst(al_list(t0), uvmap, subst, subst, int64_t{0}),
      nullptr
    );
  }
}

/// `ren` (initially `subst`) extended with a binding of each unbound variable reachable from the terms of `stk`
/// under `subst` that `uvmap` renames, to its copy (bounded by 4x `xa-gtyp-size-lim` visited nodes).
[[nodiscard]] AlVal xa_gtyp_uv_ren_subst(auto stk, auto uvmap, auto subst, auto ren, auto n) {
  if (al_is_null(stk)) {
    return ren;
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk(n, (int64_t{4} * xa_gtyp_size_lim()));
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(t0))) {
      return xa_gtyp_uv_ren_subst(rem, uvmap, subst, ren, (n + int64_t{1}));
    } else if (al_equal(al_head(t0), "uv")) {
      const auto uh = xa_avl_get(al_str(al_nth(int64_t{1}, t0)), uvmap);
      return xa_gtyp_uv_ren_subst(
        rem,
        uvmap,
        subst,
        al_if(al_is_null(uh), [&]() { return ren; }, [&]() { return xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, t0)), al_tail(uh), ren); }),
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      return xa_gtyp_uv_ren_subst(
        xa_rev_prepend(
          al_nth(int64_t{2}, t0),
          al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; })
        ),
        uvmap,
        subst,
        ren,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_gtyp_uv_ren_subst(
        al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)),
        uvmap,
        subst,
        ren,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_uv_ren_subst(
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; }),
        uvmap,
        subst,
        ren,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_uv_ren_subst(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        uvmap,
        subst,
        ren,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_uv_ren_subst(
        al_cons(al_nth(int64_t{1}, t0), rem),
        uvmap,
        subst,
        ren,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_uv_ren_subst(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        uvmap,
        subst,
        ren,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_uv_ren_subst(
        al_cons(al_nth(int64_t{2}, t0), rem),
        uvmap,
        subst,
        ren,
        (n + int64_t{1})
      );
    } else {
      return xa_gtyp_uv_ren_subst(rem, uvmap, subst, ren, (n + int64_t{1}));
    }
  }
}

/// Pushes `(src . target_i)` pairs for every expected slot in `ys`, so one actual element type is checked
/// against each slot of a wider expected tuple (`(vec T N)` widening to an N-slot tuple).
[[nodiscard]] AlVal xa_gtyp_push_one_to_all(auto src, auto ys, auto stk) {
  if (al_is_null(ys)) {
    return stk;
  } else {
    return xa_gtyp_push_one_to_all(src, al_tail(ys), al_cons(al_cons(src, al_head(ys)), stk));
  }
}

/// Pushes `(elem_i . target)` pairs for every element of `xs` onto constraint stack `stk` (used for tuple-to-vec checks).
[[nodiscard]] AlVal xa_gtyp_push_all_to_one(auto xs, auto target, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_gtyp_push_all_to_one(al_tail(xs), target, al_cons(al_cons(al_head(xs), target), stk));
  }
}

/// Tests whether a type term is a `vecp`-refined rigid type parameter `("tp" name "vec")`.
[[nodiscard]] AlVal xa_gtyp_vec_tp_p(auto tp) {
  return al_equal(xa_gtyp_tp_ref_kind(tp), "vec");
}

/// Tests if a type requires only the outer vector kind and makes no claim about its elements.
[[nodiscard]] AlVal xa_gtyp_vec_any_p(auto tp, auto subst) {
  return (al_equal(tp, "vec") ||
    (al_is_pair(tp) &&
      al_equal(al_head(tp), "g") &&
      al_equal(al_nth(int64_t{1}, tp), "vec") &&
      al_is_null(xa_gtyp_deref(al_head(al_nth(int64_t{2}, tp)), subst))));
}

/// Reports whether a type term contains any flow-refined rigid parameter `("tp" name kind)` or a
/// heterogeneous list type that records its element types.
[[nodiscard]] AlVal xa_gtyp_has_vec_tp_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(t0)) {
      return xa_gtyp_has_vec_tp_p(rem);
    } else if (!al_is_null(xa_gtyp_tp_ref_kind(t0))) {
      return true;
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto s1 = xa_rev_prepend(al_nth(int64_t{2}, t0), rem);
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      const auto s2 = al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, s1); }, [&]() { return s1; });
      return xa_gtyp_has_vec_tp_p(s2);
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      if (al_is_null(al_is_pair(lits))) {
        return xa_gtyp_has_vec_tp_p(rem);
      } else if (al_equal(al_nth(int64_t{1}, t0), "list")) {
        return true;
      } else {
        return xa_gtyp_has_vec_tp_p(xa_rev_prepend(lits, rem));
      }
    } else if (al_equal(al_head(t0), "values")) {
      return xa_gtyp_has_vec_tp_p(xa_rev_prepend(al_nth(int64_t{1}, t0), rem));
    } else if (al_equal(al_head(t0), "or")) {
      return xa_gtyp_has_vec_tp_p(xa_rev_prepend(al_nth(int64_t{1}, t0), rem));
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_has_vec_tp_p(al_cons(al_nth(int64_t{1}, t0), rem));
    } else if (al_equal(al_head(t0), "fn")) {
      return xa_gtyp_has_vec_tp_p(al_cons(al_nth(int64_t{2}, t0), xa_rev_prepend(al_nth(int64_t{1}, t0), rem)));
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_has_vec_tp_p(al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)));
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_has_vec_tp_p(al_cons(al_nth(int64_t{2}, t0), rem));
    } else {
      return xa_gtyp_has_vec_tp_p(rem);
    }
  }
}

/// Explicit-stack worker replacing every flow-refined `("tp" name kind)` with `("tp" name)` inside a compound type
/// term and dropping the recorded element types of heterogeneous lists, preserving `"fn"` effect annotations, `"?"` /
/// `"values"` flags, and `"g"` / `"h"` vector literal slot lists.
[[nodiscard]] AlVal xa_gtyp_strip_vec_tp_ev(auto t0, auto kstk) {
  if (!al_is_pair(t0)) {
    return xa_gtyp_strip_vec_tp_cont(t0, kstk);
  } else if (!al_is_null(xa_gtyp_tp_ref_kind(t0))) {
    return xa_gtyp_strip_vec_tp_cont(al_list("tp", al_nth(int64_t{1}, t0)), kstk);
  } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
    const auto as = al_nth(int64_t{2}, t0);
    const auto lits = xa_nth_safe(int64_t{3}, t0);
    if (al_is_null(as)) {
      if (al_is_pair(lits)) {
        return xa_gtyp_strip_vec_tp_ev(
          al_head(lits),
          al_cons(al_list(
            int64_t{7},
            al_head(t0),
            al_nth(int64_t{1}, t0),
            nullptr,
            nullptr,
            al_tail(lits)
          ), kstk)
        );
      } else {
        return xa_gtyp_strip_vec_tp_cont(t0, kstk);
      }
    } else {
      return xa_gtyp_strip_vec_tp_ev(
        al_head(as),
        al_cons(al_list(int64_t{0}, al_head(t0), al_nth(int64_t{1}, t0), nullptr, al_tail(as), lits), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "h") && al_equal(al_nth(int64_t{1}, t0), "list")) {
    return xa_gtyp_strip_vec_tp_cont(xa_gtyp_strip_het_list(t0), kstk);
  } else if (al_equal(al_head(t0), "h") && al_is_pair(xa_nth_safe(int64_t{2}, t0))) {
    const auto lits = al_nth(int64_t{2}, t0);
    return xa_gtyp_strip_vec_tp_ev(
      al_head(lits),
      al_cons(al_list(int64_t{8}, al_nth(int64_t{1}, t0), nullptr, al_tail(lits), xa_gtyp_het_obl(t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "values") && al_is_pair(al_nth(int64_t{1}, t0))) {
    const auto ts = al_nth(int64_t{1}, t0);
    const auto expl = xa_nth_safe(int64_t{2}, t0);
    return xa_gtyp_strip_vec_tp_ev(
      al_head(ts),
      al_cons(al_list(int64_t{5}, nullptr, al_tail(ts), expl), kstk)
    );
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    const auto ms = al_nth(int64_t{1}, t0);
    return xa_gtyp_strip_vec_tp_ev(
      al_head(ms),
      al_cons(al_list(int64_t{9}, nullptr, al_tail(ms), xa_nth_safe(int64_t{2}, t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "?")) {
    return xa_gtyp_strip_vec_tp_ev(
      al_nth(int64_t{1}, t0),
      al_cons(al_list(int64_t{6}, xa_nth_safe(int64_t{2}, t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "fn")) {
    const auto ps = al_nth(int64_t{1}, t0);
    const auto rt = al_nth(int64_t{2}, t0);
    const auto feff = xa_gtyp_fn_eff(t0);
    if (al_is_null(ps)) {
      return xa_gtyp_strip_vec_tp_ev(rt, al_cons(al_list(int64_t{2}, nullptr, feff), kstk));
    } else {
      return xa_gtyp_strip_vec_tp_ev(
        al_head(ps),
        al_cons(al_list(int64_t{1}, nullptr, al_tail(ps), rt, feff), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "u")) {
    return xa_gtyp_strip_vec_tp_ev(
      al_nth(int64_t{1}, t0),
      al_cons(al_list(int64_t{3}, al_nth(int64_t{2}, t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "vn")) {
    return xa_gtyp_strip_vec_tp_ev(
      al_nth(int64_t{2}, t0),
      al_cons(al_list(
        int64_t{10},
        al_nth(int64_t{1}, t0),
        al_nth(int64_t{3}, t0),
        xa_nth_safe(int64_t{4}, t0)
      ), kstk)
    );
  } else {
    return xa_gtyp_strip_vec_tp_cont(t0, kstk);
  }
}

/// Continuation dispatcher for `xa-gtyp-strip-vec-tp-ev`.
[[nodiscard]] AlVal xa_gtyp_strip_vec_tp_cont(auto val, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto rest = al_nth(int64_t{4}, fr);
      const auto lits = al_nth(int64_t{5}, fr);
      if (al_is_null(rest)) {
        const auto rargs = al_reverse(ndone);
        if (al_is_pair(lits)) {
          return xa_gtyp_strip_vec_tp_ev(
            al_head(lits),
            al_cons(al_list(
              int64_t{7},
              al_nth(int64_t{1}, fr),
              al_nth(int64_t{2}, fr),
              rargs,
              nullptr,
              al_tail(lits)
            ), rem)
          );
        } else if (!al_is_null(lits)) {
          return xa_gtyp_strip_vec_tp_cont(
            al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), rargs, lits),
            rem
          );
        } else {
          return xa_gtyp_strip_vec_tp_cont(
            al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), rargs),
            rem
          );
        }
      } else {
        return xa_gtyp_strip_vec_tp_ev(
          al_head(rest),
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(rest),
            lits
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_strip_vec_tp_ev(
          al_nth(int64_t{3}, fr),
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem)
        );
      } else {
        return xa_gtyp_strip_vec_tp_ev(
          al_head(rest),
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(rest),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_strip_vec_tp_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        rem
      );
    } else if (al_equal(kind, int64_t{3})) {
      return xa_gtyp_strip_vec_tp_ev(al_nth(int64_t{1}, fr), al_cons(al_list(int64_t{4}, val), rem));
    } else if (al_equal(kind, int64_t{4})) {
      return xa_gtyp_strip_vec_tp_cont(al_list("u", al_nth(int64_t{1}, fr), val), rem);
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      const auto expl = al_nth(int64_t{3}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_strip_vec_tp_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          rem
        );
      } else {
        return xa_gtyp_strip_vec_tp_ev(
          al_head(rest),
          al_cons(al_list(int64_t{5}, ndone, al_tail(rest), expl), rem)
        );
      }
    } else if (al_equal(kind, int64_t{6})) {
      return xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_opt_k(val, al_nth(int64_t{1}, fr)), rem);
    } else if (al_equal(kind, int64_t{7})) {
      const auto ndone = al_cons(val, al_nth(int64_t{4}, fr));
      const auto rest = al_nth(int64_t{5}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_strip_vec_tp_cont(
          al_list(
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            al_reverse(ndone)
          ),
          rem
        );
      } else {
        return xa_gtyp_strip_vec_tp_ev(
          al_head(rest),
          al_cons(al_list(
            int64_t{7},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            ndone,
            al_tail(rest)
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{9})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      const auto inf = al_nth(int64_t{3}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_or_k(al_reverse(ndone), inf), rem);
      } else {
        return xa_gtyp_strip_vec_tp_ev(
          al_head(rest),
          al_cons(al_list(int64_t{9}, ndone, al_tail(rest), inf), rem)
        );
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_gtyp_strip_vec_tp_cont(
        xa_gtyp_mk_vn_k(
          al_nth(int64_t{1}, fr),
          val,
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr)
        ),
        rem
      );
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto rest = al_nth(int64_t{3}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_strip_vec_tp_cont(
          xa_gtyp_mk_h(al_nth(int64_t{1}, fr), al_reverse(ndone), al_nth(int64_t{4}, fr)),
          rem
        );
      } else {
        return xa_gtyp_strip_vec_tp_ev(
          al_head(rest),
          al_cons(al_list(
            int64_t{8},
            al_nth(int64_t{1}, fr),
            ndone,
            al_tail(rest),
            al_nth(int64_t{4}, fr)
          ), rem)
        );
      }
    }
  }
}

/// Strips flow-sensitive predicate refinements from rigid `"tp"` parameters before storing into `subst` or containers,
/// together with the element types a heterogeneous list literal records: a type variable or container slot
/// may later hold other lists, which those element types would not cover. The obligations stay (slot 3).
[[nodiscard]] AlVal xa_gtyp_strip_vec_tp(auto tp) {
  if (!al_is_pair(tp)) {
    return tp;
  } else if (al_equal(al_head(tp), "h") && al_equal(al_nth(int64_t{1}, tp), "list")) {
    if (al_is_null(al_tail(al_tail(tp)))) {
      return tp;
    } else {
      return xa_gtyp_strip_het_list(tp);
    }
  } else if (!al_is_null(xa_gtyp_tp_ref_kind(tp))) {
    return al_list("tp", al_nth(int64_t{1}, tp));
  } else if (al_truthy(xa_gtyp_has_vec_tp_p(al_list(tp)))) {
    return xa_gtyp_strip_vec_tp_ev(tp, nullptr);
  } else {
    return tp;
  }
}

/// Element-less form of a heterogeneous list type `h` for a type-variable or container slot: its recorded element
/// types go, but the obligations it owes stay as slot 3 (`xa-gtyp-het-own-obl`).
[[nodiscard]] AlVal xa_gtyp_strip_het_list(auto h) {
  return xa_gtyp_mk_h("list", nullptr, xa_gtyp_het_own_obl(h, nullptr));
}

/// Explicit-stack HM + gradual + subtyping unifier (`car` = actual, `cdr` = expected) supporting `any`, `"nil"`,
/// nullable `"?"`, `"values"`, `"tuple"`, `"future"`, `"fn"` sub-effecting, `"uv"`, `"tp"`, structs, and `"h"`.
[[nodiscard]] AlVal xa_gtyp_unify_loop(auto stk, auto subst) {
  return xa_gtyp_unify_loop_n(stk, subst, int64_t{0});
}

/// Worker of `xa-gtyp-unify-loop` threading the processed-pair count `n` (bounded by 4x `xa-gtyp-size-lim`); a uv
/// unified with a heterogeneous slot `"__het__"` binds to `any`, so the marker never escapes as a type. Gradual
/// `any`, bare `fn` and bare container names stay compatible with everything except a definite effect claim. A bound
/// uv whose binding has a bottom slot is rebound once a pair puts a type against that slot (`xa-gtyp-bot-rebind-p`), and
/// a heterogeneous vector literal type's recorded slots take in only matching slots (`xa-gtyp-unify-het-slots`).
[[nodiscard]] AlVal xa_gtyp_unify_loop_n(auto stk, auto subst, auto n0) {
  if (al_is_null(stk)) {
    return al_cons(true, subst);
  } else {
    const auto pr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto n = (n0 + int64_t{1});
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk_in(n, (int64_t{4} * xa_gtyp_size_lim()), subst);
    const auto t1 = xa_gtyp_deref(al_head(pr), subst);
    const auto t2 = xa_gtyp_deref(al_tail(pr), subst);
    if (al_eq(t1, al_sym("xa-gtyp-inv-recheck"))) {
      if (al_truthy(xa_gtyp_inv_args_claim_ok_p(
        al_nth(int64_t{0}, t2),
        al_nth(int64_t{1}, t2),
        al_nth(int64_t{2}, t2),
        al_nth(int64_t{3}, t2),
        subst
      ))) {
        return xa_gtyp_unify_loop_n(rem, subst, n);
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_eq(t1, al_sym("xa-gtyp-bot-rebind"))) {
      const auto key = xa_gtyp_uv_key(al_nth(int64_t{1}, t2));
      const auto nb = xa_gtyp_resolve_eval(
        xa_gtyp_bot_narrow(al_nth(int64_t{2}, t2), al_nth(int64_t{3}, t2), subst),
        subst,
        nullptr
      );
      const auto s1 = xa_avl_put(key, nb, subst);
      return xa_gtyp_unify_loop_n(
        rem,
        al_if(al_truthy(xa_gtyp_has_bot_p(nb, s1)), [&]() { return xa_gtyp_rigid_mark(key, s1); }, [&]() { return s1; }),
        n
      );
    } else if ((!(al_equal(t1, "__err__"))) &&
      (!(al_is_pair(t1) && al_equal(al_head(t1), "uv"))) &&
      (!(al_is_null(xa_gtyp_flex_bot_key(al_tail(pr), subst)))) &&
      al_is_null(xa_gtyp_occurs_p(
        al_nth(int64_t{1}, xa_gtyp_uv_chain_end(al_tail(pr), subst)),
        al_list(t1),
        subst
      ))) {
      const auto key = xa_gtyp_flex_bot_key(al_tail(pr), subst);
      const auto nb = xa_gtyp_resolve_eval(xa_gtyp_bot_fill(t1, t2, subst), subst, nullptr);
      return xa_gtyp_unify_loop_n(al_cons(al_cons(t1, nb), rem), xa_avl_put(key, nb, subst), n);
    } else if (al_is_pair(al_tail(pr)) &&
      al_equal(al_head(al_tail(pr)), "uv") &&
      al_truthy(xa_gtyp_rigid_raw_p(al_tail(pr), subst)) &&
      al_truthy(xa_gtyp_bot_sink_bad_p(t1, t2, subst))) {
      return al_cons(nullptr, subst);
    } else if (al_truthy(xa_gtyp_bot_rebind_p(al_head(pr), t2, t1, subst))) {
      return xa_gtyp_unify_loop_n(
        al_cons(al_cons(t1, t2), xa_gtyp_bot_rebind_push(pr, t1, t2, subst, rem)),
        subst,
        n
      );
    } else if (al_eq(t1, al_sym("xa-gtyp-eff-cov"))) {
      return xa_gtyp_unify_eff_cov(t2, rem, subst, n);
    } else if (al_is_null(t1) &&
      (!al_is_null(t2)) &&
      (!(al_is_pair(t2) && al_equal(al_head(t2), "eff"))) &&
      al_truthy(xa_gtyp_eff_cast_bad_p(t2, xa_gtyp_absorb_unk_deep(al_tail(pr), subst)))) {
      return al_cons(nullptr, subst);
    } else if (al_is_null(t2) &&
      al_is_pair(t1) &&
      al_equal(al_head(t1), "eff") &&
      al_is_null(xa_gtyp_evars_has_euv_p(al_nth(int64_t{2}, t1)))) {
      return al_cons(nullptr, subst);
    } else if (al_is_null(t2) && al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst))) {
      return al_cons(nullptr, subst);
    } else if (al_is_null(t1) && al_truthy(xa_gtrec_top_rec_p(t2, subst))) {
      return al_cons(nullptr, subst);
    } else if (al_is_null(t1) &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "uv") &&
      (al_truthy(xa_gtyp_ja_p(xa_gtyp_deref_raw(al_head(pr), subst))) ||
        al_truthy(xa_gtyp_ea_p(xa_gtyp_deref_raw(al_head(pr), subst))))) {
      return xa_gtyp_unify_loop_n(
        rem,
        xa_avl_put(
          xa_gtyp_uv_key(al_nth(int64_t{1}, t2)),
          xa_gtyp_deref_raw(al_head(pr), subst),
          subst
        ),
        n
      );
    } else if (al_is_null(t1) && al_is_pair(t2) && (!(al_equal(al_head(t2), "eff")))) {
      return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(al_tail(pr), subst), n);
    } else if (al_equal(t2, "__err__") && al_is_pair(t1) && al_equal(al_head(t1), "uv")) {
      return xa_gtyp_unify_loop_n(
        rem,
        xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, t1)), "__err__", subst),
        n
      );
    } else if (al_is_null(t1) || al_is_null(t2) || al_equal(t1, "__err__") || al_equal(t2, "__err__")) {
      return xa_gtyp_unify_loop_n(rem, subst, n);
    } else if (al_is_pair(t1) && al_equal(al_head(t1), "uv")) {
      return xa_gtyp_unify_uv_t1(t1, t2, rem, subst, n);
    } else if (al_is_pair(t2) && al_equal(al_head(t2), "uv")) {
      return xa_gtyp_unify_uv_t2(t1, t2, rem, subst, n);
    } else if (al_equal(t1, "nil")) {
      return xa_gtyp_unify_nil_t1(t2, rem, subst, n);
    } else if (al_equal(t2, "nil")) {
      return al_cons(nullptr, subst);
    } else if (al_is_pair(t2) && al_equal(al_head(t2), "?")) {
      if (al_is_pair(t1) && al_equal(al_head(t1), "?")) {
        return xa_gtyp_unify_loop_n(
          al_cons(al_cons(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2)), rem),
          subst,
          n
        );
      } else {
        return xa_gtyp_unify_loop_n(al_cons(al_cons(t1, al_nth(int64_t{1}, t2)), rem), subst, n);
      }
    } else if (al_is_pair(t1) && al_equal(al_head(t1), "?")) {
      return al_cons(nullptr, subst);
    } else if (al_truthy(xa_gtyp_or_p(t1))) {
      return xa_gtyp_unify_or_t1(t1, t2, rem, subst, n);
    } else if (al_truthy(xa_gtyp_or_p(t2))) {
      return xa_gtyp_unify_or_t2(t1, t2, rem, subst, n);
    } else if (al_is_pair(t1) &&
      al_equal(al_head(t1), "eff") &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "eff")) {
      if (al_truthy(xa_gtyp_eff_sub_p(t1, t2)) && al_truthy(xa_gtyp_eff_sub_p(t2, t1))) {
        return xa_gtyp_unify_loop_n(rem, subst, n);
      } else {
        return al_cons(nullptr, subst);
      }
    } else if ((al_is_pair(t1) && al_equal(al_head(t1), "eff")) ||
      (al_is_pair(t2) && al_equal(al_head(t2), "eff"))) {
      return al_cons(nullptr, subst);
    } else if (al_truthy(xa_gtyp_vn_p(t1)) || al_truthy(xa_gtyp_vn_p(t2))) {
      const auto r = xa_gtyp_unify_vn(t1, t2, rem, subst, n);
      if (al_truthy(al_head(r))) {
        return r;
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_is_pair(t1) &&
      al_equal(al_head(t1), "values") &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "values")) {
      if (al_equal(xa_list_len(al_nth(int64_t{1}, t1)), xa_list_len(al_nth(int64_t{1}, t2)))) {
        return xa_gtyp_unify_loop_n(
          xa_gtyp_push_pairs(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2), rem),
          subst,
          n
        );
      } else {
        return al_cons(nullptr, subst);
      }
    } else if ((al_is_pair(t1) && al_equal(al_head(t1), "values")) ||
      (al_is_pair(t2) && al_equal(al_head(t2), "values"))) {
      return al_cons(nullptr, subst);
    } else if (al_truthy(xa_gtrec_term_p(t1)) || al_truthy(xa_gtrec_term_p(t2))) {
      return xa_gtrec_unify(t1, t2, rem, subst, n);
    } else if (al_is_str(t1) && al_is_str(t2)) {
      return xa_gtyp_unify_strs(t1, t2, rem, subst, n);
    } else if (al_is_pair(t1) &&
      al_equal(al_head(t1), "h") &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "h")) {
      return xa_gtyp_unify_h_h(t1, t2, rem, subst, n);
    } else if (al_is_pair(t1) && al_equal(al_head(t1), "h") && al_is_str(t2)) {
      if (al_truthy(xa_gtyp_het_compat_str_p(t1, t2)) &&
        al_is_null(xa_gtyp_eff_claim_neg_p(t1, subst))) {
        return xa_gtyp_unify_loop_n(rem, subst, n);
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_is_str(t1) && al_is_pair(t2) && al_equal(al_head(t2), "h")) {
      return xa_gtyp_unify_str_h(t1, t2, rem, subst, n);
    } else if (al_is_pair(t1) &&
      al_equal(al_head(t1), "h") &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "g")) {
      return xa_gtyp_unify_h_g(t1, t2, rem, subst, n);
    } else if (al_is_pair(t1) &&
      al_equal(al_head(t1), "g") &&
      al_is_pair(t2) &&
      al_equal(al_head(t2), "h")) {
      return xa_gtyp_unify_g_h(t1, t2, rem, subst, n);
    } else if (al_is_pair(t1) &&
      (al_equal(al_head(t1), "g") || al_equal(al_head(t1), "m")) &&
      al_is_str(t2)) {
      if (al_truthy(xa_gtyp_gradual_compat_p(t1, t2)) && al_is_null(xa_gtyp_erase_neg_p(t1, subst))) {
        return xa_gtyp_unify_loop_n(rem, subst, n);
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_is_str(t1) &&
      al_is_pair(t2) &&
      (al_equal(al_head(t2), "g") || al_equal(al_head(t2), "m"))) {
      if (al_truthy(xa_gtyp_gradual_compat_p(t2, t1)) &&
        al_is_null(xa_gtyp_eff_cast_bad_p(t2, subst))) {
        return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n);
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_is_pair(t1) && al_equal(al_head(t1), "u")) {
      return xa_gtyp_unify_loop_n(
        al_cons(al_cons(al_nth(int64_t{1}, t1), t2), al_cons(al_cons(al_nth(int64_t{2}, t1), t2), rem)),
        subst,
        n
      );
    } else if (al_is_pair(t2) && al_equal(al_head(t2), "u")) {
      return xa_gtyp_unify_loop_n(
        al_cons(al_cons(t1, al_nth(int64_t{1}, t2)), al_cons(al_cons(t1, al_nth(int64_t{2}, t2)), rem)),
        subst,
        n
      );
    } else if ((al_is_pair(t1) && al_equal(al_head(t1), "fn")) ||
      (al_is_pair(t2) && al_equal(al_head(t2), "fn"))) {
      return xa_gtyp_unify_fn(t1, t2, rem, subst, n);
    } else if (al_is_pair(t1) &&
      al_is_pair(t2) &&
      al_equal(al_head(t1), "tp") &&
      al_equal(al_head(t2), "tp")) {
      if (al_equal(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2))) {
        return xa_gtyp_unify_loop_n(rem, subst, n);
      } else {
        return al_cons(nullptr, subst);
      }
    } else if (al_is_pair(t1) &&
      al_is_pair(t2) &&
      (al_equal(al_head(t1), "g") || al_equal(al_head(t1), "m")) &&
      (al_equal(al_head(t2), "g") || al_equal(al_head(t2), "m"))) {
      return xa_gtyp_unify_gm_gm(t1, t2, rem, subst, n);
    } else {
      return al_cons(nullptr, subst);
    }
  }
}

/// `unify-loop-n` uv-left arm: binds a free unification variable to `t2`, intercepts `uv == uv`, `__het__` erasure, and
/// the occurs check that would create a cyclic substitution.
// local
[[nodiscard]] AlVal xa_gtyp_unify_uv_t1(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_is_pair(t2) &&
    al_equal(al_head(t2), "uv") &&
    al_equal(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2))) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_equal(t2, "__het__")) {
    return xa_gtyp_unify_loop_n(
      rem,
      xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, t1)), nullptr, subst),
      n
    );
  } else if (al_truthy(xa_gtyp_occurs_p(al_nth(int64_t{1}, t1), al_list(t2), subst))) {
    return al_cons(nullptr, subst);
  } else {
    const auto s1 = xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, t1)), xa_gtyp_strip_vec_tp(t2), subst);
    return xa_gtyp_unify_loop_n(
      rem,
      al_if(al_truthy(xa_gtyp_has_bot_p(t2, subst)), [&]() { return xa_gtyp_rigid_mark(xa_gtyp_uv_key(al_nth(int64_t{1}, t1)), s1); }, [&]() { return s1; }),
      n
    );
  }
}

/// `unify-loop-n` uv-right arm: binds a free unification variable to `t1`, intercepting `__het__` and occurs.
// local
[[nodiscard]] AlVal xa_gtyp_unify_uv_t2(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_equal(t1, "__het__")) {
    return xa_gtyp_unify_loop_n(
      rem,
      xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, t2)), nullptr, subst),
      n
    );
  } else if (al_truthy(xa_gtyp_occurs_p(al_nth(int64_t{1}, t2), al_list(t1), subst))) {
    return al_cons(nullptr, subst);
  } else {
    return xa_gtyp_unify_loop_n(
      rem,
      xa_avl_put(
        xa_gtyp_uv_key(al_nth(int64_t{1}, t2)),
        xa_gtrec_bind_widen(xa_sym_widen_deep(xa_gtyp_strip_vec_tp(t1)), subst),
        subst
      ),
      n
    );
  }
}

/// `unify-loop-n` `nil`-left arm: `nil` accepts `nil`/`bool`/`list`/`(? T)`/`list`-head generic/`(u ...)` union/`(or ...)` carrying nil; fails otherwise.
// local
[[nodiscard]] AlVal xa_gtyp_unify_nil_t1(auto t2, auto rem, auto subst, auto n) {
  if (al_equal(t2, "nil") || al_equal(t2, "bool") || al_equal(t2, "list")) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_is_pair(t2) && al_equal(al_head(t2), "?")) {
    return xa_gtyp_unify_loop_n(rem, xa_vlu_tx_absorb_type(al_nth(int64_t{1}, t2), subst), n);
  } else if (al_is_pair(t2) &&
    (al_equal(al_head(t2), "g") || al_equal(al_head(t2), "h")) &&
    al_equal(al_nth(int64_t{1}, t2), "list")) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_is_pair(t2) && al_equal(al_head(t2), "u")) {
    return xa_gtyp_unify_loop_n(
      al_cons(al_cons("nil", al_nth(int64_t{1}, t2)), al_cons(al_cons("nil", al_nth(int64_t{2}, t2)), rem)),
      subst,
      n
    );
  } else if (al_truthy(xa_gtyp_or_p(t2))) {
    if (al_truthy(xa_gtyp_or_nil_ok_p(al_nth(int64_t{1}, t2)))) {
      return xa_gtyp_unify_loop_n(rem, subst, n);
    } else {
      return al_cons(nullptr, subst);
    }
  } else {
    return al_cons(nullptr, subst);
  }
}

/// `unify-loop-n` `(or ...)`-left arm: unifies each `t1` member against `t2` (member-wise when `t2` is also `(or ...)`).
// local
[[nodiscard]] AlVal xa_gtyp_unify_or_t1(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_truthy(xa_gtyp_or_p(t2))) {
    const auto r = xa_gtyp_unify_or_all(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2), subst, n);
    if (al_truthy(al_head(r))) {
      return xa_gtyp_unify_loop_n(rem, al_tail(r), n);
    } else {
      return al_cons(nullptr, subst);
    }
  } else {
    const auto r = xa_gtyp_unify_or_every(al_nth(int64_t{1}, t1), t2, subst, n);
    if (al_truthy(al_head(r))) {
      return xa_gtyp_unify_loop_n(rem, al_tail(r), n);
    } else {
      return al_cons(nullptr, subst);
    }
  }
}

/// `unify-loop-n` `(or ...)`-right arm: `t1` only needs to match one member of `t2`'s union.
// local
[[nodiscard]] AlVal xa_gtyp_unify_or_t2(auto t1, auto t2, auto rem, auto subst, auto n) {
  const auto r = xa_gtyp_unify_or_some(t1, al_nth(int64_t{1}, t2), subst, n);
  if (al_truthy(al_head(r))) {
    return xa_gtyp_unify_loop_n(rem, al_tail(r), n);
  } else {
    return al_cons(nullptr, subst);
  }
}

/// `unify-loop-n` bare-name/bare-name arm: identical, numeric-widenable, symbol-widenable, or the handful of accepted
/// vec/struct, list/pair relations unify; a bare `vec` never satisfies a struct's own field claims, and a struct owing
/// a negative effect obligation never passes for a bare `vec` (whose reads are `any`).
// local
[[nodiscard]] AlVal xa_gtyp_unify_strs(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_equal(t1, t2)) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_truthy(xa_gtyp_num_widen_ok_p(t1, t2))) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_equal(t1, "i64b") &&
    al_is_null(xa_gtyp_subst_strict_p(subst)) &&
    al_is_null(xa_nt_code_p(t2)) &&
    al_is_null(xa_gtyp_eff_cast_bad_p(t2, subst))) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_truthy(xa_sym_widen_ok_p(t1, t2))) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_equal(t1, "vec") &&
    al_truthy(xa_typ_is_struct_p(t2)) &&
    al_truthy(xa_gtyp_nom_claim_p(t2, subst))) {
    return al_cons(nullptr, subst);
  } else if (al_equal(t2, "vec") &&
    al_truthy(xa_typ_is_struct_p(t1)) &&
    al_truthy(xa_gtyp_nom_negclaim_p(t1, subst))) {
    return al_cons(nullptr, subst);
  } else if ((al_truthy(xa_typ_is_struct_p(t1)) && al_equal(t2, "vec")) ||
    (al_truthy(xa_typ_is_struct_p(t2)) && al_equal(t1, "vec")) ||
    (al_equal(t1, "list") && al_equal(t2, "pair")) ||
    (al_equal(t1, "pair") && al_equal(t2, "list"))) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else {
    return al_cons(nullptr, subst);
  }
}

/// `unify-loop-n` `h`/`h` arm: heterogeneous lists unify slot by slot or element by element; a mismatched head fails.
// local
[[nodiscard]] AlVal xa_gtyp_unify_h_h(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_is_null(al_equal(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2)))) {
    return al_cons(nullptr, subst);
  } else if (al_truthy(xa_gtyp_het_vec_slots_p(t2))) {
    return xa_gtyp_unify_het_slots(xa_nth_safe(int64_t{2}, t1), t2, rem, subst, n);
  } else if (al_is_null(xa_gtyp_het_list_elems_p(t2))) {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  } else if (al_truthy(xa_gtyp_het_list_elems_p(t1))) {
    const auto r = xa_gtyp_unify_or_all(al_nth(int64_t{2}, t1), al_nth(int64_t{2}, t2), subst, n);
    if (al_truthy(al_head(r))) {
      return xa_gtyp_unify_loop_n(rem, al_tail(r), n);
    } else {
      return al_cons(nullptr, subst);
    }
  } else {
    return al_cons(nullptr, subst);
  }
}

/// `unify-loop-n` bare-name / `h` arm: accepts when compatible and fills slot-typed vectors.
// local
[[nodiscard]] AlVal xa_gtyp_unify_str_h(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_is_null(xa_gtyp_het_compat_str_p(t2, t1))) {
    return al_cons(nullptr, subst);
  } else if (al_truthy(xa_gtyp_het_vec_slots_p(t2))) {
    return xa_gtyp_unify_het_slots(nullptr, t2, rem, subst, n);
  } else {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  }
}

/// `unify-loop-n` `h` / `g` arm: vec-literal into tuple pushes per-slot pairs, a monomorphic element covers an
/// `(or A B ...)` destination, and the compatible path checks each literal slot. A literal owing a negative effect
/// obligation never meets an `any` element slot (`(list any)`, `(pair any any)`, `(vec any)`), which would erase it.
// local
[[nodiscard]] AlVal xa_gtyp_unify_h_g(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_equal(al_nth(int64_t{1}, t1), "vec") && al_equal(al_nth(int64_t{1}, t2), "tuple")) {
    const auto lits = xa_nth_safe(int64_t{2}, t1);
    const auto es = al_nth(int64_t{2}, t2);
    if (al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))) {
      return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(lits, es, rem), subst, n);
    } else {
      return al_cons(nullptr, subst);
    }
  } else if (al_truthy(xa_gtyp_het_or_elem_p(t1, t2, subst))) {
    return xa_gtyp_unify_loop_n(
      xa_gtyp_push_all_to_one(al_nth(int64_t{2}, t1), al_head(al_nth(int64_t{2}, t2)), rem),
      subst,
      n
    );
  } else if (al_truthy(xa_gtyp_het_compat_g_p(t1, t2, subst))) {
    if (al_is_pair(xa_nth_safe(int64_t{3}, t2))) {
      return xa_gtyp_unify_lit_slots(
        xa_nth_safe(int64_t{2}, t1),
        al_nth(int64_t{3}, t2),
        t2,
        rem,
        subst,
        n
      );
    } else if (al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst))) {
      return al_cons(nullptr, subst);
    } else {
      return xa_gtyp_unify_loop_n(rem, subst, n);
    }
  } else {
    return al_cons(nullptr, subst);
  }
}

/// `unify-loop-n` `g` / `h` arm: fills slot-typed vectors when the generic shape is compatible.
// local
[[nodiscard]] AlVal xa_gtyp_unify_g_h(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_is_null(xa_gtyp_het_compat_g_p(t2, t1, subst))) {
    return al_cons(nullptr, subst);
  } else if (al_truthy(xa_gtyp_het_vec_slots_p(t2))) {
    return xa_gtyp_unify_het_slots(xa_nth_safe(int64_t{3}, t1), t2, rem, subst, n);
  } else {
    return xa_gtyp_unify_loop_n(rem, subst, n);
  }
}

/// `unify-loop-n` `fn`/`fn` arm (merging the three fn-related dispatch cases): handles bare `fn` on either side
/// (claim-neg check / absorb) and full `(fn ...)`/`(fn ...)` with contravariant param, covariant return, and `!e <= !e'`.
// local
[[nodiscard]] AlVal xa_gtyp_unify_fn(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_is_pair(t1) && al_equal(al_head(t1), "fn") && al_equal(t2, "fn")) {
    if (al_truthy(xa_gtyp_eff_claim_neg_p(t1, subst))) {
      return al_cons(nullptr, subst);
    } else {
      return xa_gtyp_unify_loop_n(rem, subst, n);
    }
  } else if (al_equal(t1, "fn") && al_is_pair(t2) && al_equal(al_head(t2), "fn")) {
    if (al_truthy(xa_gtyp_eff_cast_bad_p(t2, subst))) {
      return al_cons(nullptr, subst);
    } else {
      return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n);
    }
  } else if (al_is_pair(t1) &&
    al_equal(al_head(t1), "fn") &&
    al_is_pair(t2) &&
    al_equal(al_head(t2), "fn")) {
    if (al_equal(xa_list_len(al_nth(int64_t{1}, t1)), xa_list_len(al_nth(int64_t{1}, t2))) &&
      al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(t1), xa_gtyp_fn_eff(t2))) &&
      al_is_null(xa_gtyp_bot_sinks_bad_p(al_nth(int64_t{1}, t2), al_nth(int64_t{1}, t1), subst))) {
      return xa_gtyp_unify_loop_n(
        al_cons(al_cons(al_nth(int64_t{2}, t1), al_nth(int64_t{2}, t2)), xa_gtyp_push_pairs(al_nth(int64_t{1}, t2), al_nth(int64_t{1}, t1), rem)),
        subst,
        n
      );
    } else {
      return al_cons(nullptr, subst);
    }
  } else {
    return al_cons(nullptr, subst);
  }
}

/// `unify-loop-n` `(g/m ...)` on both sides arm: identical nominal heads with per-arg invariance recheck, plus the
/// `vec`/`tuple`, `tuple`/`vec` 1-arg, and `list`/`pair` shape bridges.
// local
[[nodiscard]] AlVal xa_gtyp_unify_gm_gm(auto t1, auto t2, auto rem, auto subst, auto n) {
  if (al_equal(al_nth(int64_t{1}, t1), al_nth(int64_t{1}, t2)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t1)), xa_list_len(al_nth(int64_t{2}, t2)))) {
    const auto mode = xa_gtyp_inv_mode(al_nth(int64_t{1}, t1));
    if (al_truthy(xa_gtyp_inv_args_claim_ok_p(
      al_nth(int64_t{1}, t1),
      mode,
      al_nth(int64_t{2}, t1),
      al_nth(int64_t{2}, t2),
      subst
    ))) {
      if (al_is_pair(xa_nth_safe(int64_t{3}, t2))) {
        return xa_gtyp_unify_lit_slots(
          xa_nth_safe(int64_t{3}, t1),
          al_nth(int64_t{3}, t2),
          t2,
          xa_gtyp_push_g_args(
            al_nth(int64_t{1}, t1),
            mode,
            al_nth(int64_t{2}, t1),
            al_nth(int64_t{2}, t2),
            subst,
            int64_t{0},
            xa_gtyp_inv_recheck_push(
              al_nth(int64_t{1}, t1),
              mode,
              al_nth(int64_t{2}, t1),
              al_nth(int64_t{2}, t2),
              subst,
              rem
            )
          ),
          subst,
          n
        );
      } else {
        return xa_gtyp_unify_loop_n(
          xa_gtyp_push_g_args(
            al_nth(int64_t{1}, t1),
            mode,
            al_nth(int64_t{2}, t1),
            al_nth(int64_t{2}, t2),
            subst,
            int64_t{0},
            xa_gtyp_inv_recheck_push(
              al_nth(int64_t{1}, t1),
              mode,
              al_nth(int64_t{2}, t1),
              al_nth(int64_t{2}, t2),
              subst,
              rem
            )
          ),
          subst,
          n
        );
      }
    } else {
      return al_cons(nullptr, subst);
    }
  } else if (al_equal(al_nth(int64_t{1}, t1), "vec") && al_equal(al_nth(int64_t{1}, t2), "tuple")) {
    const auto lits = xa_nth_safe(int64_t{3}, t1);
    const auto es = al_nth(int64_t{2}, t2);
    if (al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))) {
      return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(lits, es, rem), subst, n);
    } else {
      return al_cons(nullptr, subst);
    }
  } else if (al_equal(al_nth(int64_t{1}, t1), "tuple") &&
    al_equal(al_nth(int64_t{1}, t2), "vec") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t2)), int64_t{1})) {
    return xa_gtyp_unify_loop_n(
      xa_gtyp_push_all_to_one(al_nth(int64_t{2}, t1), al_head(al_nth(int64_t{2}, t2)), rem),
      subst,
      n
    );
  } else if (al_equal(al_nth(int64_t{1}, t1), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t1)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, t2), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t2)), int64_t{2})) {
    return xa_gtyp_unify_loop_n(
      al_cons(al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, t1)), al_nth(int64_t{0}, al_nth(int64_t{2}, t2))), al_cons(al_cons(t1, al_nth(int64_t{1}, al_nth(int64_t{2}, t2))), rem)),
      subst,
      n
    );
  } else if (al_equal(al_nth(int64_t{1}, t2), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t2)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, t1), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t1)), int64_t{2})) {
    return xa_gtyp_unify_loop_n(
      al_cons(al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, t1)), al_nth(int64_t{0}, al_nth(int64_t{2}, t2))), al_cons(al_cons(al_nth(int64_t{1}, al_nth(int64_t{2}, t1)), t2), rem)),
      subst,
      n
    );
  } else {
    return al_cons(nullptr, subst);
  }
}

/// Wave-T11 covariant-effect arm of `xa-gtyp-unify-loop-n`: a definite effect pair passes when the actual set is a
/// subset of the expected one, and anything else falls back to the invariant unify path.
[[nodiscard]] AlVal xa_gtyp_unify_eff_cov(auto t2, auto rem, auto subst, auto n) {
  const auto ea = xa_gtyp_deref(al_head(t2), subst);
  const auto eb = xa_gtyp_deref(al_tail(t2), subst);
  if (al_is_pair(ea) &&
    al_equal(al_head(ea), "eff") &&
    al_is_pair(eb) &&
    al_equal(al_head(eb), "eff")) {
    if (al_truthy(xa_gtyp_eff_sub_p(ea, eb))) {
      return xa_gtyp_unify_loop_n(rem, subst, n);
    } else {
      return al_cons(nullptr, subst);
    }
  } else {
    return xa_gtyp_unify_loop_n(al_cons(al_cons(ea, eb), rem), subst, n);
  }
}

/// Unifies an actual vector whose literal slot types are `ls1` (nil when unknown) against the heterogeneous vector
/// literal type `t2`, whose recorded slots a tuple check reads as exact claims: equal-length slots pair up, other
/// recorded slots fail, and unknown slots pass only when no slot of `t2` makes a definite effect claim
/// (`xa-gtyp-eff-cast-bad-p`), binding `t2`'s open variables to `any` like any other unknown actual.
[[nodiscard]] AlVal xa_gtyp_unify_het_slots(auto ls1, auto t2, auto rem, auto subst, auto n) {
  if (al_is_pair(ls1) && al_equal(xa_list_len(ls1), xa_list_len(al_nth(int64_t{2}, t2)))) {
    return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(ls1, al_nth(int64_t{2}, t2), rem), subst, n);
  } else if (al_is_pair(ls1)) {
    return al_cons(nullptr, subst);
  } else if (al_truthy(xa_gtyp_eff_cast_bad_p(t2, subst))) {
    return al_cons(nullptr, subst);
  } else {
    return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n);
  }
}

/// Unifies the recorded literal slot types `ls1` of an actual vector (nil when unknown) against the recorded slots `ls2`
/// of an expected `("g" "vec" (E) ls2)` term `t2` (exact per-slot claims a tuple check reads): equal-length slots pair
/// up, other recorded slots fail, and unknown slots pass only when no slot makes a claim (`xa-gtyp-claim-bot-p`).
[[nodiscard]] AlVal xa_gtyp_unify_lit_slots(auto ls1, auto ls2, auto t2, auto rem, auto subst, auto n) {
  if (al_is_pair(ls1) && al_equal(xa_list_len(ls1), xa_list_len(ls2))) {
    return xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(ls1, ls2, rem), subst, n);
  } else if (al_is_pair(ls1)) {
    return al_cons(nullptr, subst);
  } else if (al_truthy(xa_gtyp_claim_bot_p(ls2, subst))) {
    return al_cons(nullptr, subst);
  } else {
    return xa_gtyp_unify_loop_n(rem, xa_gtyp_absorb_unk_deep(t2, subst), n);
  }
}

/// True when the raw term `r` is a bound unification variable whose chain end is rigid (`xa-gtyp-rigid-key-p`).
[[nodiscard]] AlVal xa_gtyp_rigid_raw_p(auto r, auto subst) {
  return al_and(
    (!(al_is_null(al_get(subst, xa_gtyp_uv_key(al_nth(int64_t{1}, r)))))),
    [&]() -> AlVal {
      return xa_gtyp_rigid_key_p(
        xa_gtyp_uv_key(al_nth(int64_t{1}, xa_gtyp_uv_chain_end(r, subst))),
        subst
      );
    }
  );
}

/// True when a value of type `a` flowing into a receiver of type `e` would put a value into one of `e`'s bottom slots:
/// a `"__err__"` receiver slot met by anything but bottom or an open variable (which binds to it), followed through
/// matching constructors, with a function's parameters flowing back the other way. Such a receiver is RIGID (a
/// function's parameter, a rigid binding): its body or users assumed the slot empty, so the value must be refused.
/// Never inside a bottom-flag probe (`" ?probe"`, `xa-gtyp-probe-body`), whose parameters are bottom by construction.
[[nodiscard]] AlVal xa_gtyp_bot_sink_bad_p(auto a, auto e, auto subst) {
  return al_and(
    al_is_null(al_get(subst, " ?probe")),
    [&]() -> AlVal {
      return xa_gtyp_bot_sink_loop(al_list(al_cons(a, e)), subst, int64_t{0}, nullptr);
    }
  );
}

/// True when some argument type of `as` would put a value into a bottom slot of the matching receiver type in `es`.
[[nodiscard]] AlVal xa_gtyp_bot_sinks_bad_p(auto as, auto es, auto subst) {
  if (al_is_null(al_is_pair(as)) || al_is_null(al_is_pair(es))) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_bot_sink_bad_p(al_head(as), al_head(es), subst))) {
    return true;
  } else {
    return xa_gtyp_bot_sinks_bad_p(al_tail(as), al_tail(es), subst);
  }
}

/// Worker of `xa-gtyp-bot-sink-bad-p` over `(source . receiver)` pairs aligned structurally; mismatched shapes stop the
/// walk there (the unifier itself decides whether they fit).
[[nodiscard]] AlVal xa_gtyp_bot_sink_loop(auto stk, auto subst, auto n, auto seen) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto ra = al_head(al_head(stk));
    const auto re = al_tail(al_head(stk));
    const auto mk = [&]() -> AlVal {
      if ((al_is_pair(ra) && al_equal(al_head(ra), "uv")) ||
        (al_is_pair(re) && al_equal(al_head(re), "uv"))) {
        return al_cat(al_str(al_if(al_is_pair(ra), [&]() { return al_nth(int64_t{1}, ra); }, [&]() { return ra; })), al_cat("|", al_str(al_if(al_is_pair(re), [&]() { return al_nth(int64_t{1}, re); }, [&]() { return re; }))));
      } else {
        return nullptr;
      }
    }();
    const auto dup = ((!al_is_null(mk)) && (!(al_is_null(xa_sb_has_p(mk, seen)))));
    const auto seen_2 = al_if(al_is_null(mk), [&]() { return seen; }, [&]() { return xa_avl_put(mk, true, seen); });
    const auto a = al_if(al_truthy(dup), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(ra, subst); });
    const auto e = al_if(al_truthy(dup), [&]() { return "__ok__"; }, [&]() { return xa_gtyp_deref(re, subst); });
    const auto rem = al_tail(stk);
    if (n > (int64_t{4} * xa_gtyp_size_lim())) {
      return true;
    } else if (al_truthy(dup)) {
      return xa_gtyp_bot_sink_loop(rem, subst, (n + int64_t{1}), seen_2);
    } else if (al_equal(e, "__err__")) {
      if (al_equal(a, "__err__") || (al_is_pair(a) && al_equal(al_head(a), "uv"))) {
        return xa_gtyp_bot_sink_loop(rem, subst, (n + int64_t{1}), seen_2);
      } else {
        return true;
      }
    } else if (al_is_pair(e) &&
      (al_is_null(a) || (al_is_str(a) && (!(al_equal(a, "nil"))) && (!(al_equal(a, "__err__"))))) &&
      al_truthy(xa_gtyp_bot_pos_loop(al_list(al_cons(e, true)), subst, int64_t{1}, nullptr))) {
      return true;
    } else if (al_is_null(al_is_pair(a)) || al_is_null(al_is_pair(e))) {
      return xa_gtyp_bot_sink_loop(rem, subst, (n + int64_t{1}), seen_2);
    } else if (al_equal(al_head(e), "?")) {
      return xa_gtyp_bot_sink_loop(
        al_cons(al_cons(al_if(al_equal(al_head(a), "?"), [&]() { return al_nth(int64_t{1}, a); }, [&]() { return a; }), al_nth(int64_t{1}, e)), rem),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if ((al_equal(al_head(a), "g") || al_equal(al_head(a), "m")) &&
      (al_equal(al_head(e), "g") || al_equal(al_head(e), "m")) &&
      al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, e)) &&
      al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, e)))) {
      const auto la = xa_nth_safe(int64_t{3}, a);
      const auto le = xa_nth_safe(int64_t{3}, e);
      const auto r1 = al_if((al_is_pair(la) && al_is_pair(le) && al_equal(xa_list_len(la), xa_list_len(le))), [&]() { return xa_gtyp_push_pairs(la, le, rem); }, [&]() { return rem; });
      return xa_gtyp_bot_sink_loop(
        xa_gtyp_push_g_args(
          al_nth(int64_t{1}, a),
          xa_gtyp_inv_mode(al_nth(int64_t{1}, a)),
          al_nth(int64_t{2}, a),
          al_nth(int64_t{2}, e),
          subst,
          int64_t{0},
          r1
        ),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(a), "fn") &&
      al_equal(al_head(e), "fn") &&
      al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, e)))) {
      return xa_gtyp_bot_sink_loop(
        al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, e)), xa_gtyp_push_pairs(al_nth(int64_t{1}, e), al_nth(int64_t{1}, a), rem)),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(a), "values") &&
      al_equal(al_head(e), "values") &&
      al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, e)))) {
      return xa_gtyp_bot_sink_loop(
        xa_gtyp_push_pairs(al_nth(int64_t{1}, a), al_nth(int64_t{1}, e), rem),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_truthy(xa_gtyp_vn_p(a)) && al_truthy(xa_gtyp_vn_p(e))) {
      return xa_gtyp_bot_sink_loop(
        al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, e)), rem),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else if (al_equal(al_head(a), "h") &&
      al_equal(al_head(e), "h") &&
      al_is_pair(xa_nth_safe(int64_t{2}, a)) &&
      al_is_pair(xa_nth_safe(int64_t{2}, e)) &&
      al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, e)))) {
      return xa_gtyp_bot_sink_loop(
        xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, e), rem),
        subst,
        (n + int64_t{1}),
        seen_2
      );
    } else {
      return xa_gtyp_bot_sink_loop(rem, subst, (n + int64_t{1}), seen_2);
    }
  }
}

/// Tries to unify actual type `t1` against each member of a closed union until one succeeds, returning
/// `(ok . subst)`; failed attempts never leak their bindings because `subst` is persistent, and the shared
/// step count `n` bounds the search.
[[nodiscard]] AlVal xa_gtyp_unify_or_some(auto t1, auto ms, auto subst, auto n) {
  if (al_truthy(subst) &&
    (!(al_is_null(al_get(subst, " ?vltx")))) &&
    al_truthy(xa_vlu_or_has_vn_p(ms, subst))) {
    return xa_vlu_or_some(t1, ms, subst, n);
  } else {
    return xa_gtyp_unify_or_some_plain(t1, ms, subst, n);
  }
}

/// Plain member-by-member union matching when no active length-indexed disjunction is present.
[[nodiscard]] AlVal xa_gtyp_unify_or_some_plain(auto t1, auto ms, auto subst, auto n) {
  if (al_is_null(ms)) {
    return al_cons(nullptr, subst);
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk_in(n, (int64_t{4} * xa_gtyp_size_lim()), subst);
    const auto r = xa_gtyp_unify_loop_n(al_list(al_cons(t1, al_head(ms))), subst, n);
    if (al_truthy(al_head(r)) && al_truthy(xa_vlu_tx_trial_ok_p(al_tail(r)))) {
      return r;
    } else {
      return xa_gtyp_unify_or_some_plain(t1, al_tail(ms), subst, (n + int64_t{1}));
    }
  }
}

/// Checks that every member of an actual closed union is accepted by some member of the expected union.
[[nodiscard]] AlVal xa_gtyp_unify_or_all(auto ss, auto ms, auto subst, auto n) {
  if (al_is_null(ss)) {
    return al_cons(true, subst);
  } else {
    const auto r = xa_gtyp_unify_or_some(al_head(ss), ms, subst, n);
    if (al_truthy(al_head(r))) {
      return xa_gtyp_unify_or_all(al_tail(ss), ms, al_tail(r), (n + int64_t{1}));
    } else {
      return al_cons(nullptr, subst);
    }
  }
}

/// Upcasts a closed union to one non-union expected type: sound only when every member satisfies it.
[[nodiscard]] AlVal xa_gtyp_unify_or_every(auto ss, auto tk, auto subst, auto n) {
  if (al_is_null(ss)) {
    return al_cons(true, subst);
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk_in(n, (int64_t{4} * xa_gtyp_size_lim()), subst);
    const auto r = xa_gtyp_unify_loop_n(al_list(al_cons(al_head(ss), tk)), subst, n);
    if (al_truthy(al_head(r))) {
      return xa_gtyp_unify_or_every(al_tail(ss), tk, al_tail(r), (n + int64_t{1}));
    } else {
      return al_cons(nullptr, subst);
    }
  }
}

/// Tests whether every member of `as` also appears in `bs` (closed unions compare as member sets, so
/// source order never matters).
[[nodiscard]] AlVal xa_gtyp_or_subset_p(auto as, auto bs) {
  if (al_is_null(as)) {
    return true;
  } else if (al_truthy(xa_gtyp_or_member_p(al_head(as), bs))) {
    return xa_gtyp_or_subset_p(al_tail(as), bs);
  } else {
    return nullptr;
  }
}

/// Set equality of two closed-union member lists.
[[nodiscard]] AlVal xa_gtyp_or_set_eq_p(auto as, auto bs) {
  return al_and(
    al_equal(xa_list_len(as), xa_list_len(bs)),
    [&]() -> AlVal {
      return xa_gtyp_or_subset_p(as, bs);
    }
  );
}

/// Tests for an unbound unification variable left by `xa-gtyp-deref`: inference may still bind it to any
/// type, a closed union included.
[[nodiscard]] AlVal xa_gtyp_open_uv_p(auto d) {
  return (al_is_pair(d) && al_equal(al_head(d), "uv"));
}

/// Initial `(subst . next-uid)` state for one generic-checker run in module table `st0` (the uid starts at `w` under a
/// sandbox work budget `wlim`, else at 1). `subst` starts out holding `st0` itself under `" ?st0"`, so unifier guards
/// (`xa-gtyp-eff-opaque-p`) can resolve nominal struct/ADT field types without extra threading, plus the nominal
/// effect-claim tables (`" ?eclaims"`, `" ?enclaims"`) and the type parameters a generic re-check marks
/// (`" ?efftp"`, `" ?effntp"`), all read by `xa-gtyp-eff-claim-pol-p`. Unification variable ids are fixnums, so the string keys
/// never meet a binding.
[[nodiscard]] AlVal xa_gtyp_init_dyn(auto st0, auto wlim, auto w) {
  const auto gid = al_if(al_is_null(wlim), [&]() { return int64_t{1}; }, [&]() { return w; });
  if (al_is_null(st0)) {
    return al_cons(nullptr, gid);
  } else {
    const auto cl = xa_sb_get_val(" ?eclaims", st0);
    const auto ncl = xa_sb_get_val(" ?enclaims", st0);
    const auto tv = xa_sb_get_val(" ?tvar", st0);
    const auto pn = xa_sb_get_val(" ?pidnoms", st0);
    const auto fn = xa_sb_get_val(" ?fnnoms", st0);
    const auto mk = xa_sb_get_val(" ?efftp", st0);
    const auto nmk = xa_sb_get_val(" ?effntp", st0);
    const auto ec = xa_sb_get_val(" ?effcov", st0);
    const auto s0 = xa_avl_put(" ?st0", st0, nullptr);
    const auto s1 = al_if(al_is_null(ncl), [&]() { return s0; }, [&]() { return xa_avl_put(" ?enclaims", ncl, s0); });
    const auto s2 = al_if(al_is_null(cl), [&]() { return s1; }, [&]() { return xa_avl_put(" ?eclaims", cl, s1); });
    const auto s3 = al_if(al_is_null(tv), [&]() { return s2; }, [&]() { return xa_avl_put(" ?tvar", tv, s2); });
    const auto s4 = al_if(al_is_null(ec), [&]() { return s3; }, [&]() { return xa_avl_put(" ?effcov", ec, s3); });
    const auto s5 = al_if(al_is_null(pn), [&]() { return s4; }, [&]() { return xa_avl_put(" ?pidnoms", pn, s4); });
    const auto s6 = al_if(al_is_null(fn), [&]() { return s5; }, [&]() { return xa_avl_put(" ?fnnoms", fn, s5); });
    const auto s7 = al_if(al_is_null(nmk), [&]() { return s6; }, [&]() { return xa_avl_put(" ?effntp", nmk, s6); });
    return al_cons(al_if(al_is_null(mk), [&]() { return s7; }, [&]() { return xa_avl_put(" ?efftp", mk, s7); }), gid);
  }
}

/// Records the enclosing function name `fn` in `dyn`'s substitution under `" ?fn"` so deep diagnostics name it.
[[nodiscard]] AlVal xa_gtyp_with_fn(auto fn, auto dyn) {
  if (al_is_str(fn)) {
    return al_cons(xa_avl_put(" ?fn", fn, al_head(dyn)), al_tail(dyn));
  } else {
    return dyn;
  }
}

/// True when the substitution `subst` of a generic-checker run (`xa-gtyp-init-dyn`) belongs to a `--strict-types`
/// compile (`" ?strict_tc"` in the module table it holds under `" ?st0"`).
[[nodiscard]] AlVal xa_gtyp_subst_strict_p(auto subst) {
  const auto st0 = xa_sb_get_val(" ?st0", subst);
  return ((!al_is_null(st0)) && (!(al_is_null(xa_sb_get_val(" ?strict_tc", st0)))));
}

/// True when string atom `s` is a known scalar or bare container name carrying no hidden effect parameter or
/// function type (`"fn"` and `"__het__"` are excluded, and unknown atoms fail closed).
[[nodiscard]] AlVal xa_gtyp_eff_opaque_atom_ok_p(auto s) {
  return al_or(
    xa_sym_lit_p(s),
    [&]() -> AlVal {
      return al_or(
        xa_str_in(
          s,
          "i64",
          "f64",
          "f32",
          "i32",
          "u8",
          "bool",
          "str",
          "sym",
          "nil",
          "slice",
          "strbuf",
          "ext-bytes",
          "mut-bytes",
          "pid"
        ),
        [&]() -> AlVal {
          return al_or(
            xa_str_in(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec"),
            [&]() -> AlVal {
              return xa_str_in(s, "vec", "list", "pvec", "map", "pair", "tuple", "future", "__err__");
            }
          );
        }
      );
    }
  );
}

/// Builtin generic container constructors whose type arguments alone determine effect opacity.
[[nodiscard]] AlVal xa_gtyp_eff_opaque_builtin_g_p(auto nm) {
  return xa_str_in(nm, "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future");
}

/// True when a nominal type's formal parameter list `tps` declares any effect parameter (leading `!`).
[[nodiscard]] AlVal xa_gtyp_tparams_has_eff_p(auto tps) {
  if (al_is_null(tps)) {
    return nullptr;
  } else if (al_is_str(al_head(tps)) &&
    (al_len(al_head(tps)) > int64_t{0}) &&
    al_equal(al_at_c<0>(al_head(tps)), int64_t{33})) {
    return true;
  } else {
    return xa_gtyp_tparams_has_eff_p(al_tail(tps));
  }
}

/// Maps every non-effect formal type parameter in `tps` to the effect-free scalar `"i64"` so expanding a generic
/// nominal type's body checks only concrete types introduced by its declaration (its actual type arguments are
/// checked directly on the worklist).
[[nodiscard]] AlVal xa_gtyp_eff_opaque_tmap(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return acc;
  } else {
    return xa_gtyp_eff_opaque_tmap(al_tail(tps), xa_avl_put(al_head(tps), "i64", acc));
  }
}

/// Resolves nominal struct/ADT `nm` through `st0`'s `" ?typmeta:"` table for `xa-gtyp-eff-opaque-p`, skipping
/// already-visited names (`seen`) to terminate on recursive declarations, failing closed on missing metadata,
/// effect-parameterized headers, or unapplied generics, and returning `(opaque . (rem . seen))`.
[[nodiscard]] AlVal xa_gtyp_eff_opaque_nom_expand(auto nm, auto targs, auto has_args, auto rem, auto st0, auto seen) {
  if (al_truthy(xa_sb_has_p(nm, seen))) {
    return al_cons(nullptr, al_cons(rem, seen));
  } else {
    const auto tm = al_if(al_is_null(st0), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(al_cat(" ?typmeta:", nm), st0); });
    if (al_is_null(tm)) {
      return al_cons(true, nullptr);
    } else if (al_is_null(has_args) && (al_nth(int64_t{0}, tm) > int64_t{0})) {
      return al_cons(true, nullptr);
    } else if (al_truthy(xa_gtyp_tparams_has_eff_p(al_nth(int64_t{1}, tm)))) {
      return al_cons(true, nullptr);
    } else if (al_truthy(has_args) && (xa_list_len(targs) < al_nth(int64_t{0}, tm))) {
      return al_cons(true, nullptr);
    } else {
      const auto tmap = al_if(al_truthy(has_args), [&]() { return xa_gtyp_eff_opaque_tmap(al_nth(int64_t{1}, tm), nullptr); }, [&]() { return nullptr; });
      const auto rawts = al_if(al_truthy(al_nth(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); });
      const auto ftys = xa_gtyp_raw_list(rawts, tmap, st0, nullptr);
      const auto seen1 = xa_sb_put(nm, true, seen);
      return al_cons(nullptr, al_cons(xa_rev_prepend(ftys, rem), seen1));
    }
  }
}

/// Explicit-stack structural test whether a type term may carry an effect that runtime guards cannot see: a
/// function type (bare `"fn"` or `("fn" ...)`), an effect argument (`(Router !io)` and `(Router !pure)` share one
/// runtime layout), a type/unification variable, or a nominal `struct`/`data` type whose declared fields/payloads
/// transitively reach one (resolved via `st0` with cycle detection `seen`). Walks type-AST constructors explicitly
/// (never raw cons tails) and fails closed on unknown forms or budget exhaustion, so closed-union checking stays
/// member-order-independent and blocks monomorphic struct/ADT wrappers holding effect-parameterized values.
[[nodiscard]] AlVal xa_gtyp_eff_opaque_p(auto stk, auto subst, auto st0, auto seen, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(stk), subst);
    const auto rem = al_tail(stk);
    if (n > (int64_t{4} * xa_gtyp_size_lim())) {
      return true;
    } else if (al_is_null(t0)) {
      return xa_gtyp_eff_opaque_p(rem, subst, st0, seen, (n + int64_t{1}));
    } else if (al_is_str(t0)) {
      if (al_truthy(xa_gtyp_eff_opaque_atom_ok_p(t0))) {
        return xa_gtyp_eff_opaque_p(rem, subst, st0, seen, (n + int64_t{1}));
      } else if (al_truthy(xa_typ_is_struct_p(t0))) {
        const auto er = xa_gtyp_eff_opaque_nom_expand(
          al_sub(t0, int64_t{7}, al_len(t0)),
          nullptr,
          nullptr,
          rem,
          st0,
          seen
        );
        if (al_truthy(al_head(er))) {
          return true;
        } else {
          return xa_gtyp_eff_opaque_p(
            al_head(al_tail(er)),
            subst,
            st0,
            al_tail(al_tail(er)),
            (n + int64_t{1})
          );
        }
      } else {
        return true;
      }
    } else if (al_is_null(al_is_pair(t0))) {
      return true;
    } else if (al_truthy(xa_str_in(al_head(t0), "eff", "tp", "uv", "fn", "poly"))) {
      return true;
    } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
      const auto nm = al_nth(int64_t{1}, t0);
      const auto targs = al_nth(int64_t{2}, t0);
      const auto lits = xa_nth_safe(int64_t{3}, t0);
      const auto s1 = xa_rev_prepend(
        targs,
        al_if(al_is_pair(lits), [&]() { return xa_rev_prepend(lits, rem); }, [&]() { return rem; })
      );
      if (al_truthy(xa_gtyp_eff_opaque_builtin_g_p(nm))) {
        return xa_gtyp_eff_opaque_p(s1, subst, st0, seen, (n + int64_t{1}));
      } else {
        const auto er = xa_gtyp_eff_opaque_nom_expand(nm, targs, true, s1, st0, seen);
        if (al_truthy(al_head(er))) {
          return true;
        } else {
          return xa_gtyp_eff_opaque_p(
            al_head(al_tail(er)),
            subst,
            st0,
            al_tail(al_tail(er)),
            (n + int64_t{1})
          );
        }
      }
    } else if (al_equal(al_head(t0), "h")) {
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      if (al_is_pair(lits)) {
        return xa_gtyp_eff_opaque_p(xa_rev_prepend(lits, rem), subst, st0, seen, (n + int64_t{1}));
      } else {
        return true;
      }
    } else if (al_equal(al_head(t0), "or") || al_equal(al_head(t0), "values")) {
      return xa_gtyp_eff_opaque_p(
        xa_rev_prepend(al_nth(int64_t{1}, t0), rem),
        subst,
        st0,
        seen,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "?")) {
      return xa_gtyp_eff_opaque_p(
        al_cons(al_nth(int64_t{1}, t0), rem),
        subst,
        st0,
        seen,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "u")) {
      return xa_gtyp_eff_opaque_p(
        al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)),
        subst,
        st0,
        seen,
        (n + int64_t{1})
      );
    } else if (al_equal(al_head(t0), "vn")) {
      return xa_gtyp_eff_opaque_p(
        al_cons(al_nth(int64_t{2}, t0), rem),
        subst,
        st0,
        seen,
        (n + int64_t{1})
      );
    } else {
      return true;
    }
  }
}

/// Gradual `any` (the unifier's `nil`) or an earlier `__err__` against a closed union in a container argument: `any`
/// is consistent with every type, a union included, exactly as `(pair sym i64)` meets `(pair sym any)`, unless the
/// union holds an effect-opaque member (`xa-gtyp-eff-opaque-p`), which keeps the closed-union guard.
[[nodiscard]] AlVal xa_gtyp_gradual_union_ok_p(auto da, auto db, auto subst) {
  const auto st0 = xa_sb_get_val(" ?st0", subst);
  if ((al_is_null(da) || al_equal(da, "__err__")) && al_truthy(xa_gtyp_or_p(db))) {
    return al_is_null(xa_gtyp_eff_opaque_p(al_list(db), subst, st0, nullptr, int64_t{0}));
  } else if ((al_is_null(db) || al_equal(db, "__err__")) && al_truthy(xa_gtyp_or_p(da))) {
    return al_is_null(xa_gtyp_eff_opaque_p(al_list(da), subst, st0, nullptr, int64_t{0}));
  } else {
    return nullptr;
  }
}

/// Invariance guard for a container's type argument: a closed union may only meet an identical union
/// there, because `(map (or i64 str) V)` and `(map i64 V)` must stay distinct types. An open type variable
/// is the exception: `(get m 1)` instantiates `(map K V)`, and binding `K` to the union itself keeps both
/// sides identical, so union-keyed containers reach every generic builtin and user generic. Gradual `any`
/// meets an effect-free union in either direction (`xa-gtyp-gradual-union-ok-p`).
[[nodiscard]] AlVal xa_gtyp_inv_arg_ok_p(auto a, auto b, auto subst) {
  const auto da = xa_gtyp_deref(a, subst);
  const auto db = xa_gtyp_deref(b, subst);
  if (al_truthy(xa_gtyp_open_uv_p(da)) || al_truthy(xa_gtyp_open_uv_p(db))) {
    return true;
  } else if (al_truthy(xa_gtyp_gradual_union_ok_p(da, db, subst))) {
    return true;
  } else if (al_truthy(xa_sym_union_widen_ok_p(da, db))) {
    return true;
  } else if (al_truthy(xa_gtyp_or_p(da)) && al_truthy(xa_gtyp_or_p(db))) {
    return xa_gtyp_or_set_eq_p(al_nth(int64_t{1}, da), al_nth(int64_t{1}, db));
  } else if (al_truthy(xa_gtyp_or_p(da))) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_or_p(db))) {
    return nullptr;
  } else {
    return true;
  }
}

/// Element-position guard for the covariant containers `(list T)`, `(vec T)`, `(pvec T)` and `(map K V)` values:
/// a narrower actual element may flow into a wider closed union or a nullable `(? T)` whose inner type accepts it,
/// an open type variable binds to an actual union element, and an effect-free union element also flows into gradual
/// `any` (`xa-gtyp-gradual-union-ok-p`), while narrowing into a smaller union or concrete non-union element stays rejected.
[[nodiscard]] AlVal xa_gtyp_cov_arg_ok_p(auto a, auto b, auto subst) {
  const auto da = xa_gtyp_deref(a, subst);
  const auto db = xa_gtyp_deref(b, subst);
  if (al_truthy(xa_gtyp_gradual_union_ok_p(da, db, subst))) {
    return true;
  } else if (al_is_pair(db) && al_equal(al_head(db), "?")) {
    return xa_gtyp_cov_arg_ok_p(da, al_nth(int64_t{1}, db), subst);
  } else if (al_truthy(xa_sym_union_widen_ok_p(da, db))) {
    return true;
  } else if (al_truthy(xa_gtyp_or_p(da)) && al_truthy(xa_gtyp_or_p(db))) {
    return xa_gtyp_or_subset_p(al_nth(int64_t{1}, da), al_nth(int64_t{1}, db));
  } else if (al_truthy(xa_gtyp_or_p(da)) && al_is_null(xa_gtyp_open_uv_p(db))) {
    return nullptr;
  } else {
    return true;
  }
}

/// Order-insensitive equality of two optional effect terms (`nil` or `("eff" mask evars)`), used by invariant
/// container comparison (`(pid ...)`) so `(!e1 !e2)` and `(!e2 !e1)` denote the same effect set.
[[nodiscard]] AlVal xa_gtyp_eff_eq_p(auto e1, auto e2) {
  if (al_is_null(e1) && al_is_null(e2)) {
    return true;
  } else if (al_is_null(e1) || al_is_null(e2)) {
    return nullptr;
  } else {
    return al_and(xa_gtyp_eff_sub_p(e1, e2), [&]() -> AlVal { return xa_gtyp_eff_sub_p(e2, e1); });
  }
}

/// Explicit-stack structural equality for invariant container arguments: `(pid M)` admits exactly one `M`,
/// so every compound (`(? T)`, `(fn ...)` with its effects, `(tuple ...)`, `(vec ...)`, `(pair ...)`,
/// `(list ...)`, `(map ...)`, `(or ...)`, `(pid ...)`, `(future ...)`, structs and ADTs) is compared
/// recursively instead of unifying with a wider or nullable partner. Gradual `any`, `__err__` and unbound
/// `("uv" ...)` slots stay open so inference can still bind them; during `--strict-types` pid re-checking
/// (`" ?spid_rechk"`), an actual bare `pid` outside any nested `(pid M)` protocol also meets a rebound `(pid M)`.
[[nodiscard]] AlVal xa_gtyp_inv_eq_loop(auto stk, auto subst) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto pr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_eq(al_head(pr), al_sym("xa-spid-restore"))) {
      return xa_gtyp_inv_eq_loop(rem, xa_avl_put(" ?spid_rechk", al_tail(pr), subst));
    } else {
      const auto a = xa_gtyp_deref(al_head(pr), subst);
      const auto b = xa_gtyp_deref(al_tail(pr), subst);
      if (al_is_null(a) || al_is_null(b)) {
        return xa_gtyp_inv_eq_loop(rem, subst);
      } else if (al_equal(a, "__err__") || al_equal(b, "__err__")) {
        return xa_gtyp_inv_eq_loop(rem, subst);
      } else if ((al_is_pair(a) && al_equal(al_head(a), "uv")) ||
        (al_is_pair(b) && al_equal(al_head(b), "uv"))) {
        return xa_gtyp_inv_eq_loop(rem, subst);
      } else if ((!(al_is_null(al_get(subst, " ?spid_rechk")))) &&
        al_equal(a, "pid") &&
        al_is_pair(b) &&
        al_equal(al_head(b), "g") &&
        al_equal(al_nth(int64_t{1}, b), "pid")) {
        return xa_gtyp_inv_eq_loop(rem, subst);
      } else if (al_is_str(a) && al_is_str(b)) {
        if (al_equal(a, b)) {
          return xa_gtyp_inv_eq_loop(rem, subst);
        } else {
          return nullptr;
        }
      } else if (al_is_null(al_is_pair(a)) || al_is_null(al_is_pair(b))) {
        if (al_equal(a, b)) {
          return xa_gtyp_inv_eq_loop(rem, subst);
        } else {
          return nullptr;
        }
      } else if (al_truthy(xa_gtrec_term_p(a)) && al_truthy(xa_gtrec_term_p(b))) {
        const auto r = xa_gtrec_inv_eq_push(a, b, subst, rem);
        if (al_eq(r, al_sym("fail"))) {
          return nullptr;
        } else {
          return xa_gtyp_inv_eq_loop(r, subst);
        }
      } else if (al_is_null(al_equal(al_head(a), al_head(b)))) {
        return nullptr;
      } else if (al_truthy(xa_gtyp_or_p(a))) {
        if (al_truthy(xa_gtyp_or_p(b)) &&
          al_truthy(xa_gtyp_or_set_eq_p(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)))) {
          return xa_gtyp_inv_eq_loop(rem, subst);
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(a), "?")) {
        return xa_gtyp_inv_eq_loop(
          al_cons(al_cons(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)), rem),
          subst
        );
      } else if (al_equal(al_head(a), "u")) {
        return xa_gtyp_inv_eq_loop(
          al_cons(al_cons(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)), al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), rem)),
          subst
        );
      } else if (al_equal(al_head(a), "tp")) {
        if (al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b))) {
          return xa_gtyp_inv_eq_loop(rem, subst);
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(a), "eff")) {
        if (al_truthy(xa_gtyp_eff_eq_p(a, b))) {
          return xa_gtyp_inv_eq_loop(rem, subst);
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(a), "fn")) {
        if (al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, b))) &&
          al_truthy(xa_gtyp_eff_eq_p(xa_gtyp_fn_eff(a), xa_gtyp_fn_eff(b)))) {
          return xa_gtyp_inv_eq_loop(
            xa_gtyp_push_pairs(
              al_nth(int64_t{1}, a),
              al_nth(int64_t{1}, b),
              al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), rem)
            ),
            subst
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(a), "values")) {
        if (al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, b)))) {
          return xa_gtyp_inv_eq_loop(
            xa_gtyp_push_pairs(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b), rem),
            subst
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(a), "vn")) {
        if (al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)) &&
          al_equal(xa_vecn_deref_len(al_nth(int64_t{3}, a), subst), xa_vecn_deref_len(al_nth(int64_t{3}, b), subst))) {
          return xa_gtyp_inv_eq_loop(
            al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), rem),
            subst
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(a), "g") || al_equal(al_head(a), "m")) {
        if (al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)) &&
          al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
          if (al_equal(al_nth(int64_t{1}, a), "pid") && (!(al_is_null(al_get(subst, " ?spid_rechk"))))) {
            return xa_gtyp_inv_eq_loop(
              xa_gtyp_push_pairs(
                al_nth(int64_t{2}, a),
                al_nth(int64_t{2}, b),
                al_cons(al_cons(al_sym("xa-spid-restore"), true), rem)
              ),
              xa_avl_put(" ?spid_rechk", nullptr, subst)
            );
          } else {
            return xa_gtyp_inv_eq_loop(
              xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b), rem),
              subst
            );
          }
        } else {
          return nullptr;
        }
      } else if (al_equal(al_head(a), "h") &&
        al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)) &&
        al_is_pair(xa_nth_safe(int64_t{2}, a)) &&
        al_is_pair(xa_nth_safe(int64_t{2}, b)) &&
        al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
        return xa_gtyp_inv_eq_loop(
          xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b), rem),
          subst
        );
      } else if (al_equal(a, b)) {
        return xa_gtyp_inv_eq_loop(rem, subst);
      } else {
        return nullptr;
      }
    }
  }
}

/// True when `tps` declares at least one effect parameter (a `"!e"` entry).
[[nodiscard]] AlVal xa_gtyp_has_effparam_p(auto tps) {
  if (al_is_null(al_is_pair(tps))) {
    return nullptr;
  } else if (al_is_str(al_head(tps)) &&
    (al_len(al_head(tps)) > int64_t{1}) &&
    (al_at_c<0>(al_head(tps)) == int64_t{33})) {
    return true;
  } else {
    return xa_gtyp_has_effparam_p(al_tail(tps));
  }
}

/// `(name tps raw-field-types)` for every user nominal in `st0` declaring an effect parameter, an ADT's
/// variant field types flattened, forming the input of the variance fixpoint.
[[nodiscard]] AlVal xa_gtyp_effvar_decls(auto keys, auto st0, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    if (al_is_str(k) && (al_len(k) > int64_t{10}) && al_string_eq_at(k, int64_t{0}, " ?typmeta:")) {
      const auto tm = al_get(st0, k);
      return xa_gtyp_effvar_decls(
        al_tail(keys),
        st0,
        [&]() -> AlVal {
          if (al_truthy(xa_gtyp_has_effparam_p(al_nth(int64_t{1}, tm)))) {
            return al_cons(al_list(
              al_sub(k, int64_t{10}, al_len(k)),
              al_nth(int64_t{1}, tm),
              al_if(al_truthy(xa_nth_safe(int64_t{3}, tm)), [&]() { return xa_data_vars_raw_types(al_nth(int64_t{2}, tm), nullptr); }, [&]() { return al_nth(int64_t{2}, tm); })
            ), acc);
          } else {
            return acc;
          }
        }()
      );
    } else {
      return xa_gtyp_effvar_decls(al_tail(keys), st0, acc);
    }
  }
}

/// Flips the polarity of a stored function's parameter position; an invariant position stays invariant.
[[nodiscard]] AlVal xa_gtyp_ev_flip(auto pol) {
  if (al_eq(pol, al_sym("pos"))) {
    return al_sym("neg");
  } else if (al_eq(pol, al_sym("neg"))) {
    return al_sym("pos");
  } else {
    return al_sym("inv");
  }
}

/// Pushes every member of `xs` onto the variance walk stack at polarity `pol`.
[[nodiscard]] AlVal xa_gtyp_ev_push(auto xs, auto pol, auto rem) {
  if (al_is_null(al_is_pair(xs))) {
    return rem;
  } else {
    return xa_gtyp_ev_push(al_tail(xs), pol, al_cons(al_cons(al_head(xs), pol), rem));
  }
}

/// Pushes a nominal application's type arguments at the polarity its own variance entry allows: a covariant
/// effect slot keeps `pol`, every other slot is invariant.
[[nodiscard]] AlVal xa_gtyp_ev_push_nom(auto args, auto flags, auto pol, auto rem) {
  if (al_is_null(al_is_pair(args))) {
    return rem;
  } else {
    return xa_gtyp_ev_push_nom(
      al_tail(args),
      al_if(al_is_pair(flags), [&]() { return al_tail(flags); }, [&]() { return nullptr; }),
      pol,
      al_cons(al_cons(al_head(args), al_if((al_is_pair(flags) && al_truthy(al_head(flags))), [&]() { return pol; }, [&]() { return al_sym("inv"); })), rem)
    );
  }
}

/// Explicit-stack walk of one declaration's raw field types collecting, into AVL set `bad`, every effect
/// parameter occurring at a non-covariant position.
[[nodiscard]] AlVal xa_gtyp_ev_scan(auto stk, auto tbl, auto bad, auto n) {
  if (al_is_null(stk)) {
    return bad;
  } else {
    [[maybe_unused]] const auto _c = xa_gtyp_size_chk(n, (int64_t{4} * xa_gtyp_size_lim()));
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto pol = al_tail(it);
    const auto rem = al_tail(stk);
    const auto n1 = (n + int64_t{1});
    if (al_is_sym(x)) {
      const auto sy = al_if(al_is_null(x), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(x)); });
      return xa_gtyp_ev_scan(
        rem,
        tbl,
        [&]() -> AlVal {
          if ((al_len(sy) > int64_t{1}) &&
            (al_at_c<0>(sy) == int64_t{33}) &&
            al_is_null(al_eq(pol, al_sym("pos")))) {
            return xa_sb_put(sy, true, bad);
          } else {
            return bad;
          }
        }(),
        n1
      );
    } else if (al_is_null(al_is_pair(x)) || al_is_null(xa_proper_list_p(x))) {
      return xa_gtyp_ev_scan(rem, tbl, bad, n1);
    } else if (al_truthy(xa_eff_list_targ_p(x))) {
      return xa_gtyp_ev_scan(xa_gtyp_ev_push(x, pol, rem), tbl, bad, n1);
    } else if (al_is_null(al_is_sym(al_head(x)))) {
      return xa_gtyp_ev_scan(xa_gtyp_ev_push(x, al_sym("inv"), rem), tbl, bad, n1);
    } else {
      const auto hs = al_string_downcase(al_str(al_head(x)));
      const auto hit = xa_avl_get(al_string_downcase(al_str(al_head(x))), tbl);
      if (al_equal(hs, "fn")) {
        const auto ps = xa_nth_safe(int64_t{1}, x);
        return xa_gtyp_ev_scan(
          xa_gtyp_ev_push(
            al_tail(al_tail(x)),
            pol,
            al_if(al_truthy(xa_proper_list_p(ps)), [&]() { return xa_gtyp_ev_push(ps, xa_gtyp_ev_flip(pol), rem); }, [&]() { return rem; })
          ),
          tbl,
          bad,
          n1
        );
      } else if (al_truthy(xa_str_in(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "future"))) {
        return xa_gtyp_ev_scan(xa_gtyp_ev_push(al_tail(x), pol, rem), tbl, bad, n1);
      } else if (al_equal(hs, "map")) {
        return xa_gtyp_ev_scan(
          xa_gtyp_ev_push(
            al_tail(al_tail(x)),
            pol,
            xa_gtyp_ev_push(al_list(xa_nth_safe(int64_t{1}, x)), al_sym("inv"), rem)
          ),
          tbl,
          bad,
          n1
        );
      } else if (!al_is_null(hit)) {
        return xa_gtyp_ev_scan(xa_gtyp_ev_push_nom(al_tail(x), al_tail(hit), pol, rem), tbl, bad, n1);
      } else {
        return xa_gtyp_ev_scan(xa_gtyp_ev_push(al_tail(x), al_sym("inv"), rem), tbl, bad, n1);
      }
    }
  }
}

/// Variance flags for one declaration: an effect parameter is covariant (`t`) unless `bad` holds its name,
/// and every value type parameter stays invariant (`nil`).
[[nodiscard]] AlVal xa_gtyp_ev_flags(auto tps, auto bad, auto acc) {
  if (al_is_null(al_is_pair(tps))) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_ev_flags(
      al_tail(tps),
      bad,
      al_cons((al_is_str(al_head(tps)) &&
        (al_len(al_head(tps)) > int64_t{1}) &&
        (al_at_c<0>(al_head(tps)) == int64_t{33}) &&
        al_is_null(xa_sb_has_p(al_string_downcase(al_head(tps)), bad))), acc)
    );
  }
}

/// One fixpoint pass rescanning every declaration under the current table; returns `(changed . tbl)`.
[[nodiscard]] AlVal xa_gtyp_ev_pass(auto decls, auto tbl, auto changed) {
  if (al_is_null(decls)) {
    return al_cons(changed, tbl);
  } else {
    const auto d = al_head(decls);
    const auto nm = al_nth(int64_t{0}, d);
    const auto nf = xa_gtyp_ev_flags(
      al_nth(int64_t{1}, d),
      xa_gtyp_ev_scan(
        xa_gtyp_ev_push(al_nth(int64_t{2}, d), al_sym("pos"), nullptr),
        tbl,
        nullptr,
        int64_t{0}
      ),
      nullptr
    );
    const auto old = xa_avl_get(nm, tbl);
    if (al_equal(al_tail(old), nf)) {
      return xa_gtyp_ev_pass(al_tail(decls), tbl, changed);
    } else {
      return xa_gtyp_ev_pass(al_tail(decls), xa_avl_put(nm, nf, tbl), true);
    }
  }
}

/// Greatest fixpoint of the variance table: each changing pass demotes at least one covariant effect parameter, so `rounds`
/// (one per declared effect parameter, plus the confirming pass) suffices; an exhausted budget fails closed with an empty, all-invariant table.
[[nodiscard]] AlVal xa_gtyp_ev_fix(auto decls, auto tbl, auto rounds) {
  if (rounds <= int64_t{0}) {
    return nullptr;
  } else {
    const auto r = xa_gtyp_ev_pass(decls, tbl, nullptr);
    if (al_truthy(al_head(r))) {
      return xa_gtyp_ev_fix(decls, al_tail(r), al_fx_sub(rounds, int64_t{1}));
    } else {
      return al_tail(r);
    }
  }
}

/// Seeds every declaration's effect parameters as covariant before the fixpoint demotes them.
[[nodiscard]] AlVal xa_gtyp_ev_seed(auto decls, auto tbl) {
  if (al_is_null(decls)) {
    return tbl;
  } else {
    return xa_gtyp_ev_seed(
      al_tail(decls),
      xa_avl_put(
        al_nth(int64_t{0}, al_head(decls)),
        xa_gtyp_ev_flags(al_nth(int64_t{1}, al_head(decls)), nullptr, nullptr),
        tbl
      )
    );
  }
}

/// Effect-parameter variance table for every user nominal in `st0`, keyed by the lowercase declaration name
/// and holding one flag per declared type parameter (`t` marks a covariant effect parameter).
[[nodiscard]] AlVal xa_gtyp_effvar_tbl(auto keys, auto st0) {
  if (al_is_null(st0)) {
    return nullptr;
  } else {
    const auto decls = xa_gtyp_effvar_decls(keys, st0, nullptr);
    if (al_is_null(decls)) {
      return nullptr;
    } else {
      return xa_gtyp_ev_fix(
        decls,
        xa_gtyp_ev_seed(decls, nullptr),
        (xa_gtyp_ev_nparams(decls, int64_t{0}) + int64_t{1})
      );
    }
  }
}

/// True when type-argument position `idx` of user nominal `nm` is an effect parameter proven covariant, so a
/// narrower effect set may flow into it and two branches may union there.
[[nodiscard]] AlVal xa_gtyp_eff_cov_at_p(auto nm, auto idx, auto subst) {
  const auto tbl = xa_sb_get_val(" ?effcov", subst);
  if (al_is_null(tbl)) {
    return nullptr;
  } else {
    const auto hit = xa_avl_get(nm, tbl);
    return ((!al_is_null(hit)) && (!(al_is_null(xa_nth_safe(idx, al_tail(hit))))));
  }
}

/// Replaces each covariant effect argument of nominal `name` with the union of both branches' effects, so the
/// element-wise branch join widens `(Route !pure)` and `(Route !io)` to `(Route !io)`; every other position
/// keeps the value from `xs`.
[[nodiscard]] AlVal xa_gtyp_join_ev_args(auto name, auto xs, auto ys, auto idx, auto subst, auto acc) {
  if (al_is_null(xs) || al_is_null(ys)) {
    return al_reverse(acc);
  } else {
    const auto da = xa_gtyp_deref(al_head(xs), subst);
    const auto db = xa_gtyp_deref(al_head(ys), subst);
    return xa_gtyp_join_ev_args(
      name,
      al_tail(xs),
      al_tail(ys),
      (idx + int64_t{1}),
      subst,
      al_cons([&]() -> AlVal {
        if (al_truthy(xa_gtyp_eff_cov_at_p(name, idx, subst)) &&
          al_is_pair(da) &&
          al_equal(al_head(da), "eff") &&
          al_is_pair(db) &&
          al_equal(al_head(db), "eff")) {
          return xa_gtyp_join_eff(da, db);
        } else {
          return al_head(xs);
        }
      }(), acc)
    );
  }
}

/// Variance of a container's type arguments: `strict` structural equality for `(pid M)` message protocols,
/// `cov` for immutable `list`/`vec`/`pvec` elements, and the closed-union guard for every other container.
[[nodiscard]] AlVal xa_gtyp_inv_mode(auto name) {
  if (al_truthy(xa_gtrec_name_p(name))) {
    return al_sym("cov");
  } else if (al_equal(name, "pid")) {
    return al_sym("strict");
  } else if (al_equal(name, "list") || al_equal(name, "vec") || al_equal(name, "pvec")) {
    return al_sym("cov");
  } else {
    return al_sym("inv");
  }
}

/// Variance mode of one type-argument position: `pid` `'strict`, immutable `list`/`vec`/`pvec` and a `map` value
/// `'cov`, every other builtin `'inv` (read like `'strict` by `xa-gtyp-claim-any-args-bad-p`), a user generic its
/// `" ?tvar"` variance.
[[nodiscard]] AlVal xa_gtyp_inv_mode_at(auto name, auto mode, auto idx, auto subst) {
  if (al_truthy(xa_gtrec_name_p(name))) {
    return al_sym("cov");
  } else if (al_equal(name, "pid")) {
    return al_sym("strict");
  } else if (al_truthy(xa_str_in(name, "list", "vec", "pvec"))) {
    return al_sym("cov");
  } else if (al_equal(name, "map")) {
    if (al_equal(idx, int64_t{1})) {
      return al_sym("cov");
    } else {
      return al_sym("inv");
    }
  } else if (al_truthy(xa_str_in(name, "pair", "tuple", "future"))) {
    return al_sym("inv");
  } else {
    const auto tvtbl = al_if(al_is_null(subst), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(" ?tvar", subst); });
    if (al_is_null(tvtbl)) {
      return mode;
    } else {
      const auto vs = xa_sb_get_val(name, tvtbl);
      if (al_is_null(vs)) {
        return mode;
      } else {
        const auto v = xa_nth_safe(idx, vs);
        if (al_eq(v, al_sym("inv"))) {
          return al_sym("strict");
        } else if (al_eq(v, al_sym("contra"))) {
          return al_sym("contra");
        } else if (al_eq(v, al_sym("cov"))) {
          return al_sym("cov");
        } else if (al_eq(v, al_sym("none"))) {
          return al_sym("inv");
        } else {
          return al_sym("strict");
        }
      }
    }
  }
}

/// Applies the variance `mode` to one container or nominal type-argument position.
[[nodiscard]] AlVal xa_gtyp_inv_arg_mode_ok_p(auto mode, auto a, auto b, auto subst) {
  if (al_eq(mode, al_sym("strict"))) {
    return xa_gtyp_inv_eq_loop(al_list(al_cons(a, b)), subst);
  } else if (al_eq(mode, al_sym("contra"))) {
    return xa_gtyp_cov_arg_ok_p(b, a, subst);
  } else if (al_eq(mode, al_sym("cov"))) {
    return xa_gtyp_cov_arg_ok_p(a, b, subst);
  } else {
    return xa_gtyp_inv_arg_ok_p(a, b, subst);
  }
}

/// Applies the container or nominal's per-position variance across two parallel type-argument lists.
[[nodiscard]] AlVal xa_gtyp_inv_args_ok_p(auto name, auto mode, auto as, auto bs, auto subst, auto idx) {
  if (al_is_null(as) || al_is_null(bs)) {
    return true;
  } else if (al_truthy(xa_gtyp_inv_arg_mode_ok_p(
    xa_gtyp_inv_mode_at(name, mode, idx, subst),
    al_head(as),
    al_head(bs),
    al_if((al_equal(name, "pid") && (!(al_is_null(al_get(subst, " ?spid_rechk"))))), [&]() { return xa_avl_put(" ?spid_rechk", nullptr, subst); }, [&]() { return subst; })
  ))) {
    return xa_gtyp_inv_args_ok_p(name, mode, al_tail(as), al_tail(bs), subst, (idx + int64_t{1}));
  } else {
    return nullptr;
  }
}

/// Tail-recursively pushes unification pairs for two matching `("g"/"m" name args)` applications honoring
/// per-position variance: `'cov`/`'inv` push `(a . b)`, `'contra` pushes `(b . a)`, and `'strict` pushes
/// both `(a . b)` and `(b . a)` so invariant positions also reject effect-claiming casts to `any`. Nominal
/// `("eff" ...)` arguments keep `(a . b)` because `xa-gtyp-unify-loop-n` already enforces exact effect equality
/// while allowing generated struct constructors (`(Sink any)` -> `(Sink !e)`) to typecheck.
[[nodiscard]] AlVal xa_gtyp_push_g_args(auto name, auto mode, auto as, auto bs, auto subst, auto idx, auto rem) {
  if (al_is_null(as) || al_is_null(bs)) {
    return rem;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    const auto a = al_head(as);
    const auto b = al_head(bs);
    const auto ad = xa_gtyp_deref(a, subst);
    const auto bd = xa_gtyp_deref(b, subst);
    const auto effp = ((al_is_pair(ad) && al_equal(al_head(ad), "eff")) ||
      (al_is_pair(bd) && al_equal(al_head(bd), "eff")));
    const auto rem1 = [&]() -> AlVal {
      if (al_truthy(effp)) {
        if (al_truthy(xa_gtyp_eff_cov_at_p(name, idx, subst))) {
          return al_cons(al_cons(al_sym("xa-gtyp-eff-cov"), al_cons(a, b)), rem);
        } else {
          return al_cons(al_cons(a, b), rem);
        }
      } else if (al_eq(m, al_sym("strict"))) {
        return al_cons(al_cons(a, b), al_cons(al_cons(b, a), rem));
      } else if (al_eq(m, al_sym("contra"))) {
        return al_cons(al_cons(b, a), rem);
      } else {
        return al_cons(al_cons(a, b), rem);
      }
    }();
    return xa_gtyp_push_g_args(
      name,
      mode,
      al_tail(as),
      al_tail(bs),
      subst,
      (idx + int64_t{1}),
      rem1
    );
  }
}

/// True when any position of `name` requires a post-unification variance re-check (`'strict` always, because
/// `xa-gtyp-inv-eq-loop` skips nested open variables; `'inv`/`'contra` when either top-level argument is open).
[[nodiscard]] AlVal xa_gtyp_needs_recheck_p(auto name, auto mode, auto as, auto bs, auto subst, auto idx) {
  if (al_is_null(as) || al_is_null(bs)) {
    return nullptr;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    if (al_eq(m, al_sym("strict"))) {
      return true;
    } else if ((al_eq(m, al_sym("inv")) || al_eq(m, al_sym("contra"))) &&
      (al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(al_head(as), subst))) ||
        al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(al_head(bs), subst))))) {
      return true;
    } else {
      return xa_gtyp_needs_recheck_p(name, mode, al_tail(as), al_tail(bs), subst, (idx + int64_t{1}));
    }
  }
}

/// Queues a re-check of an invariant or contravariant container/nominal's arguments under the live substitution,
/// below the argument pairs so it runs after them.
[[nodiscard]] AlVal xa_gtyp_inv_recheck_push(auto name, auto mode, auto as, auto bs, auto subst, auto rem) {
  if (al_truthy(xa_gtyp_needs_recheck_p(name, mode, as, bs, subst, int64_t{0}))) {
    return al_cons(al_cons(al_sym("xa-gtyp-inv-recheck"), al_list(name, mode, as, bs)), rem);
  } else {
    return rem;
  }
}

/// Tests whether any type in `ts` dereferences to an unbound unification variable.
[[nodiscard]] AlVal xa_gtyp_any_open_uv_p(auto ts, auto subst) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(al_head(ts), subst)))) {
    return true;
  } else {
    return xa_gtyp_any_open_uv_p(al_tail(ts), subst);
  }
}

/// True when any invariant (`'strict`) or contravariant (`'contra`) argument position of two same-head generic
/// applications disagrees structurally (or pairs gradual `any` with an effect-claiming type), excluding nominal
/// `("eff" ...)` arguments so `xa-gtyp-join-eval` keeps raising the direct invariant-effect error on them.
[[nodiscard]] AlVal xa_gtyp_args_split_p(auto name, auto mode, auto as, auto bs, auto subst, auto idx) {
  if (al_is_null(as) || al_is_null(bs)) {
    return nullptr;
  } else {
    const auto m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
    const auto a = xa_gtyp_deref(al_head(as), subst);
    const auto b = xa_gtyp_deref(al_head(bs), subst);
    const auto effp = (al_is_pair(a) &&
      al_equal(al_head(a), "eff") &&
      al_is_pair(b) &&
      al_equal(al_head(b), "eff"));
    if ((al_eq(m, al_sym("strict")) || al_eq(m, al_sym("contra"))) &&
      al_is_null(effp) &&
      (al_is_null(xa_gtyp_inv_eq_loop(al_list(al_cons(a, b)), subst)) ||
        al_truthy(xa_gtyp_any_claim_pair_bad_p(al_list(al_cons(a, b)), subst, int64_t{0})))) {
      return true;
    } else {
      return xa_gtyp_args_split_p(name, mode, al_tail(as), al_tail(bs), subst, (idx + int64_t{1}));
    }
  }
}

/// True when a join meets two same-head `(pid M)` or invariant/contravariant user generic values whose
/// invariant/contravariant arguments differ. An element-wise join would widen a protocol or sink input, so
/// branch and container joins keep both as the closed union `(or d1 d2)` instead.
[[nodiscard]] AlVal xa_gtyp_pid_split_p(auto d1, auto d2, auto subst) {
  return al_and(
    al_is_pair(d1),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(d2),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_head(d1), "g"),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(d2), "g"),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_nth(int64_t{1}, d1), al_nth(int64_t{1}, d2)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_list_len(al_nth(int64_t{2}, d1)), xa_list_len(al_nth(int64_t{2}, d2))),
                        [&]() -> AlVal {
                          return xa_gtyp_args_split_p(
                            al_nth(int64_t{1}, d1),
                            xa_gtyp_inv_mode(al_nth(int64_t{1}, d1)),
                            al_nth(int64_t{2}, d1),
                            al_nth(int64_t{2}, d2),
                            subst,
                            int64_t{0}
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

/// Unifies two generic type terms (`t1` actual against `t2` expected) against `(subst . next-uid)` and returns `(ok . updated-dyn)`;
/// an unknown actual fails only against a positively claiming expected type, an unknown expected type only against a negatively claiming actual, and an unknown actual binds the open expected variables to `any`.
[[nodiscard]] AlVal xa_gtyp_unify_one(auto t1, auto t2, auto dyn) {
  const auto p1 = al_or(xa_gtyp_ja_p(t1), [&]() -> AlVal { return xa_gtyp_ea_p(t1); });
  const auto a1 = al_or(al_is_null(t1), [&]() -> AlVal { return p1; });
  const auto a2 = al_or(
    al_is_null(t2),
    [&]() -> AlVal {
      return al_or(xa_gtyp_ja_p(t2), [&]() -> AlVal { return xa_gtyp_ea_p(t2); });
    }
  );
  const auto d2 = al_if(al_truthy(p1), [&]() { return xa_gtyp_deref_raw(t2, al_head(dyn)); }, [&]() { return nullptr; });
  if (al_truthy(p1) && al_truthy(xa_gtyp_open_uv_p(d2))) {
    return al_cons(true, al_cons(xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, d2)), t1, al_head(dyn)), al_tail(dyn)));
  } else if (al_truthy(a1) &&
    al_truthy(xa_gtyp_eff_cast_bad_p(t2, xa_gtyp_absorb_unk_deep(t2, al_head(dyn))))) {
    return al_cons(nullptr, dyn);
  } else if (al_truthy(a1)) {
    return al_cons(true, al_cons(xa_gtyp_absorb_unk_deep(t2, al_head(dyn)), al_tail(dyn)));
  } else if (al_truthy(xa_gtrec_map_boundary_p(t1, t2, al_head(dyn)))) {
    return al_cons(true, al_cons(xa_gtyp_absorb_unk_deep(t2, al_head(dyn)), al_tail(dyn)));
  } else if (al_truthy(a2) && al_truthy(xa_gtyp_eff_claim_neg_p(t1, al_head(dyn)))) {
    return al_cons(nullptr, dyn);
  } else if (al_truthy(a2) ||
    al_equal(t1, "__err__") ||
    al_equal(t2, "__err__") ||
    (al_is_str(t1) && al_equal(t1, t2))) {
    return al_cons(true, dyn);
  } else {
    const auto res = xa_gtyp_unify_loop(al_list(al_cons(t1, t2)), al_head(dyn));
    return al_cons(al_head(res), al_cons(al_tail(res), al_tail(dyn)));
  }
}

/// Directionally checks that actual type `ta` satisfies expected type `tk`: scalar/safe-struct refined rigid parameters
/// upcast to `rk`, polymorphic container refinements (`pair`/`vec`/`map`/`pvec`/`future`) unify through an opaque
/// rigid-element structural view (preventing `any` erasure and concrete element forging), and `"fn"` matches only bare
/// `"fn"`, never unifying in reverse or letting a concrete value forge `a`. A container or callable refinement whose
/// instance owes a negative effect obligation (a generic re-check marks it) meets neither: a bare `fn`, a bare container
/// or one of `any` elements would drop the obligation.
[[nodiscard]] AlVal xa_gtyp_compat_one(auto ta, auto tk, auto dyn) {
  const auto subst = al_head(dyn);
  const auto da = xa_gtyp_deref(ta, subst);
  const auto dk = xa_gtyp_deref(tk, subst);
  const auto dk0 = al_if((al_is_pair(dk) && al_equal(al_head(dk), "?")), [&]() { return xa_gtyp_deref(al_nth(int64_t{1}, dk), subst); }, [&]() { return dk; });
  const auto rk = xa_gtyp_tp_ref_kind(da);
  if ((!al_is_null(rk)) &&
    (!al_is_null(dk0)) &&
    (!(al_is_pair(dk) && al_equal(al_head(dk), "uv"))) &&
    (!(al_is_pair(dk0) && al_equal(al_head(dk0), "tp"))) &&
    al_is_null(xa_gtyp_eff_cast_bad_p(dk, subst)) &&
    al_is_null(xa_gtyp_type_has_typed_pid_p(dk, subst))) {
    const auto ur = xa_gtyp_unify_one(ta, tk, dyn);
    if (al_truthy(al_head(ur))) {
      return ur;
    } else if (al_truthy(xa_gtyp_tp_scalar_ref_p(rk))) {
      return xa_gtyp_unify_one(rk, dk, dyn);
    } else if (al_truthy(xa_gtyp_eff_claim_neg_p(da, subst))) {
      return al_cons(nullptr, dyn);
    } else if (al_equal(rk, "fn")) {
      if (al_equal(dk0, "fn")) {
        return al_cons(true, dyn);
      } else {
        return al_cons(nullptr, dyn);
      }
    } else if (al_truthy(xa_gtyp_tp_poly_ref_p(rk))) {
      const auto vw = xa_gtyp_tp_poly_view(da, dk0, xa_gtyp_subst_strict_p(subst));
      if (al_is_null(vw)) {
        return al_cons(nullptr, dyn);
      } else {
        return xa_gtyp_unify_one(vw, dk, dyn);
      }
    } else {
      return al_cons(nullptr, dyn);
    }
  } else {
    return xa_gtyp_unify_one(ta, tk, dyn);
  }
}

/// Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0` as written (bound
/// unification variables are not followed), visiting at most 4x `xa-gtyp-size-lim` cons cells (past that, `t`).
[[nodiscard]] AlVal xa_gtyp_lit_bot_p(auto t0) {
  return xa_gtyp_lit_bot_loop(al_list(t0), int64_t{0});
}

/// Worker of `xa-gtyp-lit-bot-p` walking every cons cell of the pending terms `stk`.
[[nodiscard]] AlVal xa_gtyp_lit_bot_loop(auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (n > (int64_t{4} * xa_gtyp_size_lim())) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xa_gtyp_lit_bot_loop(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      (n + int64_t{1})
    );
  } else if (al_equal(al_head(stk), "__err__")) {
    return true;
  } else {
    return xa_gtyp_lit_bot_loop(al_tail(stk), (n + int64_t{1}));
  }
}

/// Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0`, also inside the
/// bindings `subst` gives its unification variables (bounded like `xa-gtyp-lit-bot-p`).
[[nodiscard]] AlVal xa_gtyp_has_bot_p(auto t0, auto subst) {
  return xa_gtyp_has_bot_loop(al_list(t0), subst, int64_t{0}, nullptr);
}

/// Worker of `xa-gtyp-has-bot-p`; a bound `("uv" id)` cell also queues the binding it dereferences to, once per variable
/// (`seen`), so a binding shared through an exponential DAG of variables is walked a single time.
[[nodiscard]] AlVal xa_gtyp_has_bot_loop(auto stk, auto subst, auto n, auto seen) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (n > (int64_t{4} * xa_gtyp_size_lim())) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    const auto x = al_head(stk);
    const auto s1 = al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk)));
    const auto uvp = (al_equal(al_head(x), "uv") && al_is_pair(al_tail(x)));
    const auto key = al_if(al_truthy(uvp), [&]() { return xa_gtyp_uv_key(al_nth(int64_t{1}, x)); }, [&]() { return nullptr; });
    if (al_truthy(uvp) && (!(al_is_null(xa_sb_has_p(key, seen))))) {
      return xa_gtyp_has_bot_loop(al_tail(stk), subst, (n + int64_t{1}), seen);
    } else if (al_truthy(uvp)) {
      const auto d = xa_gtyp_deref(x, subst);
      return xa_gtyp_has_bot_loop(
        al_if((al_is_pair(d) && al_equal(al_head(d), "uv")), [&]() { return al_tail(stk); }, [&]() { return al_cons(d, al_tail(stk)); }),
        subst,
        (n + int64_t{1}),
        xa_avl_put(key, true, seen)
      );
    } else {
      return xa_gtyp_has_bot_loop(s1, subst, (n + int64_t{1}), seen);
    }
  } else if (al_equal(al_head(stk), "__err__")) {
    return true;
  } else {
    return xa_gtyp_has_bot_loop(al_tail(stk), subst, (n + int64_t{1}), seen);
  }
}

/// Bottom-filling retention for a check that accepted actual `a` into the expected or accumulated type `e`. The unifier
/// lets a bottom slot (`"__err__"`: a phantom `None` payload, a provably empty list) accept any value, so a check that
/// keeps `e` keeps it with each bottom slot replaced by `a`'s matching slot; otherwise `car`, `Some-v` and friends
/// would read a concrete (say `!io`-carrying) value back as bottom, which every type accepts. Slots `a` does not line
/// up with become gradual `any`, and function parameters keep `e`'s (contravariant) types.
[[nodiscard]] AlVal xa_gtyp_bot_fill(auto a, auto e, auto subst) {
  return xa_gtyp_bot_fill_ev(a, e, subst, nullptr, int64_t{0}, nullptr);
}

/// Constraint form of `xa-gtyp-bot-fill` for a value of type `e` (a bound variable's binding) that flowed into `a`: each
/// bottom slot takes `a`'s matching slot, so later values for the variable must also fit it, while slots `a` leaves
/// unknown or unaligned stay bottom, as `a` constrains nothing there.
[[nodiscard]] AlVal xa_gtyp_bot_narrow(auto a, auto e, auto subst) {
  return xa_gtyp_bot_fill_ev(a, e, subst, nullptr, int64_t{0}, true);
}

/// Worker of `xa-gtyp-bot-fill` / `xa-gtyp-bot-narrow` (`cm`) over the continuation stack `kstk`, counting visited nodes
/// in `n`.
[[nodiscard]] AlVal xa_gtyp_bot_fill_ev(auto a, auto e, auto subst, auto kstk, auto n, auto cm) {
  const auto n1 = (n + int64_t{1});
  [[maybe_unused]] const auto _c = xa_gtyp_size_chk(n1, (int64_t{4} * xa_gtyp_size_lim()));
  const auto de = xa_gtyp_deref(e, subst);
  const auto d0 = xa_gtyp_deref(a, subst);
  const auto da = al_if(al_equal(d0, "__het__"), [&]() { return nullptr; }, [&]() { return d0; });
  if (al_equal(de, "__err__")) {
    return xa_gtyp_bot_fill_cont(
      al_if((al_truthy(cm) && al_is_null(da)), [&]() { return "__err__"; }, [&]() { return da; }),
      subst,
      kstk,
      n1,
      cm
    );
  } else if ((!al_is_pair(de)) || al_is_null(xa_gtyp_has_bot_p(de, subst))) {
    return xa_gtyp_bot_fill_cont(de, subst, kstk, n1, cm);
  } else if (al_equal(al_head(de), "g") || al_equal(al_head(de), "m")) {
    const auto args = al_nth(int64_t{2}, de);
    const auto dh = xa_gtyp_bot_fill_same_head(de, da, subst);
    const auto as = xa_gtyp_bot_fill_align(de, dh, subst);
    if (!al_is_pair(args)) {
      return xa_gtyp_bot_fill_cont(
        al_list(al_head(de), al_nth(int64_t{1}, de), args),
        subst,
        kstk,
        n1,
        cm
      );
    } else if (al_truthy(cm) && al_is_null(as) && (!al_is_null(da))) {
      return xa_gtyp_bot_fill_cont(
        al_if(al_is_pair(dh), [&]() { return dh; }, [&]() { return da; }),
        subst,
        kstk,
        n1,
        cm
      );
    } else {
      return xa_gtyp_bot_fill_ev(
        al_head(as),
        al_head(args),
        subst,
        al_cons(al_list(
          int64_t{0},
          al_head(de),
          al_nth(int64_t{1}, de),
          nullptr,
          al_tail(as),
          al_tail(args),
          xa_nth_safe(int64_t{3}, de),
          xa_gtyp_bot_fill_alits(de, dh)
        ), kstk),
        n1,
        cm
      );
    }
  } else if (al_equal(al_head(de), "?")) {
    return xa_gtyp_bot_fill_ev(
      [&]() -> AlVal {
        if (al_is_pair(da) && al_equal(al_head(da), "?")) {
          return al_nth(int64_t{1}, da);
        } else if (al_equal(da, "nil")) {
          return "__err__";
        } else {
          return da;
        }
      }(),
      al_nth(int64_t{1}, de),
      subst,
      al_cons(al_list(int64_t{1}, xa_nth_safe(int64_t{2}, de)), kstk),
      n1,
      cm
    );
  } else if (al_equal(al_head(de), "fn")) {
    return xa_gtyp_bot_fill_ev(
      [&]() -> AlVal {
        if (al_is_pair(da) &&
          al_equal(al_head(da), "fn") &&
          al_equal(xa_list_len(al_nth(int64_t{1}, da)), xa_list_len(al_nth(int64_t{1}, de)))) {
          return al_nth(int64_t{2}, da);
        } else {
          return nullptr;
        }
      }(),
      al_nth(int64_t{2}, de),
      subst,
      al_cons(al_list(int64_t{2}, al_nth(int64_t{1}, de), xa_gtyp_fn_eff(de)), kstk),
      n1,
      cm
    );
  } else if (al_equal(al_head(de), "values") && al_is_pair(al_nth(int64_t{1}, de))) {
    const auto ts = al_nth(int64_t{1}, de);
    const auto as = [&]() -> AlVal {
      if (al_is_pair(da) &&
        al_equal(al_head(da), "values") &&
        al_equal(xa_list_len(al_nth(int64_t{1}, da)), xa_list_len(al_nth(int64_t{1}, de)))) {
        return al_nth(int64_t{1}, da);
      } else {
        return nullptr;
      }
    }();
    return xa_gtyp_bot_fill_ev(
      al_head(as),
      al_head(ts),
      subst,
      al_cons(al_list(int64_t{3}, nullptr, al_tail(as), al_tail(ts), xa_nth_safe(int64_t{2}, de)), kstk),
      n1,
      cm
    );
  } else if (al_truthy(xa_gtyp_vn_p(de))) {
    return xa_gtyp_bot_fill_ev(
      [&]() -> AlVal {
        if (al_truthy(xa_gtyp_vn_p(da)) && al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, de))) {
          return al_nth(int64_t{2}, da);
        } else if (al_is_pair(da) &&
          al_equal(al_head(da), "g") &&
          al_equal(al_nth(int64_t{1}, da), "vec") &&
          al_equal(xa_list_len(al_nth(int64_t{2}, da)), int64_t{1})) {
          return al_head(al_nth(int64_t{2}, da));
        } else {
          return nullptr;
        }
      }(),
      al_nth(int64_t{2}, de),
      subst,
      al_cons(al_list(
        int64_t{4},
        al_nth(int64_t{1}, de),
        al_nth(int64_t{3}, de),
        xa_nth_safe(int64_t{4}, de)
      ), kstk),
      n1,
      cm
    );
  } else if (al_equal(al_head(de), "h") && al_is_pair(xa_nth_safe(int64_t{2}, de))) {
    const auto ls = al_nth(int64_t{2}, de);
    const auto as = xa_gtyp_bot_fill_hlits(de, da);
    if (al_is_pair(as)) {
      return xa_gtyp_bot_fill_ev(
        al_head(as),
        al_head(ls),
        subst,
        al_cons(al_list(
          int64_t{5},
          al_nth(int64_t{1}, de),
          nullptr,
          al_tail(as),
          al_tail(ls),
          xa_gtyp_het_obl(de)
        ), kstk),
        n1,
        cm
      );
    } else if (al_truthy(cm) && (!al_is_null(da))) {
      return xa_gtyp_bot_fill_cont(da, subst, kstk, n1, cm);
    } else {
      return xa_gtyp_bot_fill_cont(
        al_if(al_truthy(cm), [&]() { return de; }, [&]() { return xa_gtyp_mk_h(al_nth(int64_t{1}, de), nullptr, xa_gtyp_het_own_obl(de, subst)); }),
        subst,
        kstk,
        n1,
        cm
      );
    }
  } else if (al_truthy(cm) && (!al_is_null(da))) {
    return xa_gtyp_bot_fill_cont(da, subst, kstk, n1, cm);
  } else {
    return xa_gtyp_bot_fill_cont(
      al_if(al_truthy(cm), [&]() { return de; }, [&]() { return nullptr; }),
      subst,
      kstk,
      n1,
      cm
    );
  }
}

/// Continuation step of `xa-gtyp-bot-fill-ev` rebuilding `"g"`/`"m"` (arguments, then vector literal slots, which are
/// dropped when they hold bottom and `a` has no matching slots, unless `cm`), `"?"`, `"fn"`, `"values"`, `"vn"` and `"h"`
/// terms.
[[nodiscard]] AlVal xa_gtyp_bot_fill_cont(auto val, auto subst, auto kstk, auto n, auto cm) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto as = al_nth(int64_t{4}, fr);
      const auto es = al_nth(int64_t{5}, fr);
      const auto lits = al_nth(int64_t{6}, fr);
      const auto alits = al_nth(int64_t{7}, fr);
      if (al_is_pair(es)) {
        return xa_gtyp_bot_fill_ev(
          al_head(as),
          al_head(es),
          subst,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(as),
            al_tail(es),
            lits,
            alits
          ), rem),
          n,
          cm
        );
      } else if (al_is_null(lits)) {
        return xa_gtyp_bot_fill_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone)),
          subst,
          rem,
          n,
          cm
        );
      } else if ((!al_is_pair(lits)) || al_is_null(xa_gtyp_has_bot_p(lits, subst))) {
        return xa_gtyp_bot_fill_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone), lits),
          subst,
          rem,
          n,
          cm
        );
      } else if (al_is_pair(alits)) {
        return xa_gtyp_bot_fill_ev(
          al_head(alits),
          al_head(lits),
          subst,
          al_cons(al_list(
            int64_t{6},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_reverse(ndone),
            nullptr,
            al_tail(alits),
            al_tail(lits)
          ), rem),
          n,
          cm
        );
      } else if (al_truthy(cm)) {
        return xa_gtyp_bot_fill_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone), lits),
          subst,
          rem,
          n,
          cm
        );
      } else {
        return xa_gtyp_bot_fill_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone)),
          subst,
          rem,
          n,
          cm
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_gtyp_bot_fill_cont(xa_gtyp_mk_opt_k(val, al_nth(int64_t{1}, fr)), subst, rem, n, cm);
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_bot_fill_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        subst,
        rem,
        n,
        cm
      );
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto as = al_nth(int64_t{2}, fr);
      const auto es = al_nth(int64_t{3}, fr);
      const auto expl = al_nth(int64_t{4}, fr);
      if (al_is_pair(es)) {
        return xa_gtyp_bot_fill_ev(
          al_head(as),
          al_head(es),
          subst,
          al_cons(al_list(int64_t{3}, ndone, al_tail(as), al_tail(es), expl), rem),
          n,
          cm
        );
      } else {
        return xa_gtyp_bot_fill_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          subst,
          rem,
          n,
          cm
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      return xa_gtyp_bot_fill_cont(
        xa_gtyp_mk_vn_k(
          al_nth(int64_t{1}, fr),
          val,
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr)
        ),
        subst,
        rem,
        n,
        cm
      );
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto as = al_nth(int64_t{3}, fr);
      const auto es = al_nth(int64_t{4}, fr);
      if (al_is_pair(es)) {
        return xa_gtyp_bot_fill_ev(
          al_head(as),
          al_head(es),
          subst,
          al_cons(al_list(
            int64_t{5},
            al_nth(int64_t{1}, fr),
            ndone,
            al_tail(as),
            al_tail(es),
            al_nth(int64_t{5}, fr)
          ), rem),
          n,
          cm
        );
      } else {
        return xa_gtyp_bot_fill_cont(
          xa_gtyp_mk_h(al_nth(int64_t{1}, fr), al_reverse(ndone), al_nth(int64_t{5}, fr)),
          subst,
          rem,
          n,
          cm
        );
      }
    } else {
      const auto ndone = al_cons(val, al_nth(int64_t{4}, fr));
      const auto as = al_nth(int64_t{5}, fr);
      const auto es = al_nth(int64_t{6}, fr);
      if (al_is_pair(es)) {
        return xa_gtyp_bot_fill_ev(
          al_head(as),
          al_head(es),
          subst,
          al_cons(al_list(
            int64_t{6},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            ndone,
            al_tail(as),
            al_tail(es)
          ), rem),
          n,
          cm
        );
      } else {
        return xa_gtyp_bot_fill_cont(
          al_list(
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            al_reverse(ndone)
          ),
          subst,
          rem,
          n,
          cm
        );
      }
    }
  }
}

/// Slot types of actual `da` lined up with the type arguments of the `"g"`/`"m"` term `de` for `xa-gtyp-bot-fill`: the
/// same constructor's arguments, the head of a one-cell `(pair A nil)` for a list element, a list's element and the
/// list itself for a pair, or a vector literal's slots for a tuple; nil (every slot unknown) otherwise.
[[nodiscard]] AlVal xa_gtyp_bot_fill_align(auto de, auto da, auto subst) {
  const auto args = al_nth(int64_t{2}, de);
  const auto nm = al_nth(int64_t{1}, de);
  if (!al_is_pair(da)) {
    return nullptr;
  } else if ((al_equal(al_head(da), "g") || al_equal(al_head(da), "m")) &&
    al_equal(al_nth(int64_t{1}, da), nm) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), xa_list_len(args))) {
    return al_nth(int64_t{2}, da);
  } else if (al_equal(nm, "list") &&
    al_equal(xa_list_len(args), int64_t{1}) &&
    al_equal(al_head(da), "g") &&
    al_equal(al_nth(int64_t{1}, da), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), int64_t{2}) &&
    al_equal(xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, da)), subst), "nil")) {
    return al_list(al_nth(int64_t{0}, al_nth(int64_t{2}, da)));
  } else if (al_equal(nm, "pair") &&
    al_equal(xa_list_len(args), int64_t{2}) &&
    al_equal(al_head(da), "g") &&
    al_equal(al_nth(int64_t{1}, da), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), int64_t{1})) {
    return al_list(al_head(al_nth(int64_t{2}, da)), da);
  } else if (al_equal(nm, "tuple") &&
    al_equal(al_head(da), "g") &&
    al_equal(al_nth(int64_t{1}, da), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{3}, da)) &&
    al_equal(xa_list_len(al_nth(int64_t{3}, da)), xa_list_len(args))) {
    return al_nth(int64_t{3}, da);
  } else if (al_equal(nm, "tuple") &&
    al_equal(al_head(da), "h") &&
    al_equal(al_nth(int64_t{1}, da), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{2}, da)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), xa_list_len(args))) {
    return al_nth(int64_t{2}, da);
  } else {
    return nullptr;
  }
}

/// The part of the other side `da` that lines up with the `"g"`/`"m"` term `de` in `xa-gtyp-bot-fill-ev`: the payload of a
/// nullable `(? T)`, the only closed-union member with `de`'s constructor and name (nil when none or several), or `da`.
[[nodiscard]] AlVal xa_gtyp_bot_fill_same_head(auto de, auto da, auto subst) {
  if (al_is_pair(da) && al_equal(al_head(da), "?")) {
    return xa_gtyp_bot_fill_same_head(de, xa_gtyp_deref(al_nth(int64_t{1}, da), subst), subst);
  } else if (al_truthy(xa_gtyp_or_p(da))) {
    return xa_gtyp_bot_fill_or_member(de, al_nth(int64_t{1}, da), subst, nullptr);
  } else {
    return da;
  }
}

/// The only member of the closed union `ms` sharing the constructor and name of the `"g"`/`"m"` term `de` (the one met so
/// far is `found`), else nil.
[[nodiscard]] AlVal xa_gtyp_bot_fill_or_member(auto de, auto ms, auto subst, auto found) {
  if (al_is_null(ms)) {
    return found;
  } else {
    const auto m = xa_gtyp_deref(al_head(ms), subst);
    if (!(al_is_pair(m) &&
      (al_equal(al_head(m), "g") || al_equal(al_head(m), "m")) &&
      al_equal(al_nth(int64_t{1}, m), al_nth(int64_t{1}, de)))) {
      return xa_gtyp_bot_fill_or_member(de, al_tail(ms), subst, found);
    } else if (al_is_null(found)) {
      return xa_gtyp_bot_fill_or_member(de, al_tail(ms), subst, m);
    } else {
      return nullptr;
    }
  }
}

/// Literal slot types of actual `da` lined up with the literal slot list of the `"g"`/`"m"` vector term `de`, else nil.
[[nodiscard]] AlVal xa_gtyp_bot_fill_alits(auto de, auto da) {
  const auto ls = xa_nth_safe(int64_t{3}, de);
  if ((!al_is_pair(ls)) || (!al_is_pair(da))) {
    return nullptr;
  } else if ((al_equal(al_head(da), "g") || al_equal(al_head(da), "m")) &&
    al_is_pair(xa_nth_safe(int64_t{3}, da)) &&
    al_equal(xa_list_len(al_nth(int64_t{3}, da)), xa_list_len(ls))) {
    return al_nth(int64_t{3}, da);
  } else if (al_equal(al_head(da), "h") &&
    al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, de)) &&
    al_is_pair(xa_nth_safe(int64_t{2}, da)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), xa_list_len(ls))) {
    return al_nth(int64_t{2}, da);
  } else {
    return nullptr;
  }
}

/// Slot types of actual `da` lined up with the recorded slots of the heterogeneous vector term `de`, else nil (a
/// heterogeneous list records a set of distinct element types, which has no slots to line up).
[[nodiscard]] AlVal xa_gtyp_bot_fill_hlits(auto de, auto da) {
  const auto ls = al_nth(int64_t{2}, de);
  if ((!(al_equal(al_nth(int64_t{1}, de), "vec"))) || (!al_is_pair(da))) {
    return nullptr;
  } else if (al_equal(al_head(da), "h") &&
    al_equal(al_nth(int64_t{1}, da), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{2}, da)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), xa_list_len(ls))) {
    return al_nth(int64_t{2}, da);
  } else if ((al_equal(al_head(da), "g") || al_equal(al_head(da), "m")) &&
    al_equal(al_nth(int64_t{1}, da), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{3}, da)) &&
    al_equal(xa_list_len(al_nth(int64_t{3}, da)), xa_list_len(ls))) {
    return al_nth(int64_t{3}, da);
  } else if (al_equal(al_head(da), "g") &&
    al_equal(al_nth(int64_t{1}, da), "tuple") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), xa_list_len(ls))) {
    return al_nth(int64_t{2}, da);
  } else {
    return nullptr;
  }
}

/// The expected type a container update checks its value `ta` against: the element, slot, key or value type `tk` with
/// its bottom slots filled from `ta` (`xa-gtyp-bot-keep`, `any` for an unknown value), since the update keeps that
/// filled type; `tk` itself when it holds no bottom.
[[nodiscard]] AlVal xa_gtyp_bot_exp(auto ta, auto tk, auto subst) {
  if (al_truthy(xa_gtyp_has_bot_p(tk, subst))) {
    return xa_gtyp_bot_keep(ta, tk, subst);
  } else {
    return tk;
  }
}

/// The type a check keeps after accepting actual `ta` into the expected or accumulated type `tk`: `tk` resolved, with
/// its bottom slots filled from `ta` (`xa-gtyp-bot-fill`) when it has any.
[[nodiscard]] AlVal xa_gtyp_bot_keep(auto ta, auto tk, auto subst) {
  const auto rk = xa_gtyp_resolve_eval(tk, subst, nullptr);
  if (al_truthy(xa_gtyp_lit_bot_p(rk))) {
    return xa_gtyp_resolve_eval(xa_gtyp_bot_fill(ta, rk, subst), subst, nullptr);
  } else {
    return rk;
  }
}

/// Tuple slot types after `vec-set`/`put` stores a value of type `tval` at slot `ridx` (at every slot when `ridx` is
/// nil, a non-constant index): each such slot keeps its type with bottom slots filled from `tval` (`xa-gtyp-bot-keep`).
[[nodiscard]] AlVal xa_gtyp_bot_keep_slots(auto ts, auto tval, auto ridx, auto i, auto subst, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_bot_keep_slots(
      al_tail(ts),
      tval,
      ridx,
      (i + int64_t{1}),
      subst,
      al_cons(al_if((al_is_null(ridx) || al_equal(i, ridx)), [&]() { return xa_gtyp_bot_keep(tval, al_head(ts), subst); }, [&]() { return al_head(ts); }), acc)
    );
  }
}

/// The last unification variable on the binding chain from the bound variable term `tp`: the one bound to a term that
/// is not itself a bound variable, whose binding every alias on the chain shares.
[[nodiscard]] AlVal xa_gtyp_uv_chain_end(auto tp, auto subst) {
  const auto v = al_get(subst, xa_gtyp_uv_key(al_nth(int64_t{1}, tp)));
  if (al_is_pair(v) &&
    al_equal(al_head(v), "uv") &&
    al_is_pair(al_tail(v)) &&
    (!(al_is_null(al_get(subst, xa_gtyp_uv_key(al_nth(int64_t{1}, v))))))) {
    return xa_gtyp_uv_chain_end(v, subst);
  } else {
    return tp;
  }
}

/// True when the raw ACTUAL term `r` of a unifier pair is a bound, non-rigid unification variable whose binding `tb`
/// holds bottom (`xa-gtyp-has-bot-p`) and its values flow into a known receiver `to` (neither `any`, bottom,
/// `"__het__"` nor an open variable): the variable is then narrowed to the receiver's slot types once the pair unifies
/// (`xa-gtyp-bot-rebind-push`), so a later value cannot refill a slot a receiver already constrained.
[[nodiscard]] AlVal xa_gtyp_bot_rebind_p(auto r, auto to, auto tb, auto subst) {
  return al_and(
    al_is_pair(r),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_head(r), "uv"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(r)),
            [&]() -> AlVal {
              return al_and(
                (!(al_is_null(al_get(subst, xa_gtyp_uv_key(al_nth(int64_t{1}, r)))))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xa_gtyp_rigid_raw_p(r, subst)),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(to)),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_equal(to, "__err__"))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_equal(to, "__het__"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(al_is_pair(to) && al_equal(al_head(to), "uv"))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!(al_is_pair(tb) && al_equal(al_head(tb), "uv"))),
                                        [&]() -> AlVal {
                                          return xa_gtyp_has_bot_p(tb, subst);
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

/// Queues the `'xa-gtyp-bot-rebind` marker below a pair (it runs once the pair unified) narrowing the actual-side
/// variable of `(car pr)` to the receiver `t2` (`xa-gtyp-bot-narrow`), so `(app (None) pf (Some r))` of
/// `(def (app A) ((x A) (f (fn (A) i64)) (y A)) ...)` cannot hand an `!io` router to a `pf` typed for `!pure` ones.
[[nodiscard]] AlVal xa_gtyp_bot_rebind_push(auto pr, auto t1, auto t2, auto subst, auto rem) {
  return al_cons(al_cons(al_sym("xa-gtyp-bot-rebind"), al_list(
    al_sym("bot"),
    al_nth(int64_t{1}, xa_gtyp_uv_chain_end(al_head(pr), subst)),
    t2,
    t1,
    true
  )), rem);
}

/// True when `h` is a heterogeneous vector literal type recording its per-slot types, which a tuple check reads as
/// exact slot claims (so an h-vec may only take in vectors whose slots satisfy them).
[[nodiscard]] AlVal xa_gtyp_het_vec_slots_p(auto h) {
  return (al_is_pair(h) &&
    al_equal(al_head(h), "h") &&
    al_equal(al_nth(int64_t{1}, h), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{2}, h)));
}

/// Joins two optional function effect annotations (`nil` if either is unconstrained, else bitwise union of caps and union of evars).
[[nodiscard]] AlVal xa_gtyp_join_eff(auto e1, auto e2) {
  if (al_is_null(e1) || al_is_null(e2)) {
    return nullptr;
  } else {
    return al_list(
      "eff",
      (al_nth(int64_t{1}, e1) | al_nth(int64_t{1}, e2)),
      xa_fncap_union_caps(al_nth(int64_t{2}, e1), al_nth(int64_t{2}, e2))
    );
  }
}

/// Joins `"nil"` with a dereferenced type `t0`: preserves `nil`/`bool`/`list`/`(? T)`, widens 1-element
/// `("g" "pair" (A "nil"))` to `(list A)`, and produces `(? T)` under `--strict-types` or gradual `any` otherwise.
[[nodiscard]] AlVal xa_gtyp_join_nil_with(auto t0, auto strict_p) {
  if (al_equal(t0, "nil") || al_equal(t0, "bool") || al_equal(t0, "list")) {
    return t0;
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
    return t0;
  } else if (al_is_pair(t0) &&
    (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "h")) &&
    al_equal(al_nth(int64_t{1}, t0), "list")) {
    return t0;
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(al_nth(int64_t{1}, t0), "pair") &&
    al_equal(al_nth(int64_t{1}, al_nth(int64_t{2}, t0)), "nil")) {
    return al_list("g", "list", al_list(al_nth(int64_t{0}, al_nth(int64_t{2}, t0))));
  } else if (al_truthy(strict_p)) {
    return xa_gtyp_mk_opt(t0);
  } else {
    return nullptr;
  }
}

/// Reports whether parameter type `ta` is a definite subtype of `tb`, so a contravariant parameter meet can keep the
/// stricter side: a non-empty `(pair A (list A))` under `(list A)`, bare `pair` under `list`, and `T` under `(? T)`.
[[nodiscard]] AlVal xa_gtyp_param_sub_p(auto ta, auto tb, auto subst) {
  const auto da = xa_gtyp_deref(ta, subst);
  const auto db = xa_gtyp_deref(tb, subst);
  if (al_is_null(da) || al_is_null(db)) {
    return nullptr;
  } else if (al_is_pair(db) && al_equal(al_head(db), "?")) {
    return al_equal(xa_gtyp_resolve_eval(da, subst, nullptr), xa_gtyp_resolve_eval(al_nth(int64_t{1}, db), subst, nullptr));
  } else if (al_is_pair(da) &&
    al_equal(al_head(da), "g") &&
    al_equal(al_nth(int64_t{1}, da), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, da)), int64_t{2}) &&
    al_is_pair(db) &&
    al_equal(al_head(db), "g") &&
    al_equal(al_nth(int64_t{1}, db), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, db)), int64_t{1})) {
    return (al_equal(xa_gtyp_resolve_eval(al_nth(int64_t{0}, al_nth(int64_t{2}, da)), subst, nullptr), xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, db)), subst, nullptr)) &&
      al_equal(xa_gtyp_resolve_eval(al_nth(int64_t{1}, al_nth(int64_t{2}, da)), subst, nullptr), xa_gtyp_resolve_eval(db, subst, nullptr)));
  } else if (al_equal(da, "pair") && al_equal(db, "list")) {
    return true;
  } else {
    return nullptr;
  }
}

/// Contravariant meet of a `(list E)` parameter with a non-empty `(pair A B)` one, in either order, as `(type . dyn)`:
/// the pair side when it fits the list side (its head into `E` and its tail into `(list E)`, `xa-gtyp-unify-one`),
/// so every argument it admits suits both functions; nil for other shapes or when it does not fit, leaving the
/// general unification of `xa-gtyp-meet-param-list`. Keeping the pair side unchecked would let
/// `(if c f1 f2)` of `f1 ((xs (list (Router !pure))))` and `f2 ((p (pair (Router !io) (list (Router !io)))))` take an
/// `!io` router for `f1`, or a `(pair str (list str))` for a `(list i64)`.
[[nodiscard]] AlVal xa_gtyp_meet_list_pair(auto da, auto db, auto dyn) {
  if (al_truthy(xa_gtyp_list_pair_shapes_p(da, db))) {
    return xa_gtyp_meet_pair_fit(db, da, dyn);
  } else if (al_truthy(xa_gtyp_list_pair_shapes_p(db, da))) {
    return xa_gtyp_meet_pair_fit(da, db, dyn);
  } else {
    return nullptr;
  }
}

/// True when `dl` is a `("g" "list" (E))` term and `dp` a `("g" "pair" (A B))` term.
[[nodiscard]] AlVal xa_gtyp_list_pair_shapes_p(auto dl, auto dp) {
  return (al_is_pair(dl) &&
    al_equal(al_head(dl), "g") &&
    al_equal(al_nth(int64_t{1}, dl), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, dl)), int64_t{1}) &&
    al_is_pair(dp) &&
    al_equal(al_head(dp), "g") &&
    al_equal(al_nth(int64_t{1}, dp), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, dp)), int64_t{2}));
}

/// `(dp . dyn)`, `dp` resolved, when the pair parameter type `dp` unifies into the list parameter type `dl`, else nil.
[[nodiscard]] AlVal xa_gtyp_meet_pair_fit(auto dp, auto dl, auto dyn) {
  const auto ur = xa_gtyp_unify_one(dp, dl, dyn);
  if (al_truthy(al_head(ur))) {
    return al_cons(xa_gtyp_resolve_eval(dp, al_head(al_tail(ur)), nullptr), al_tail(ur));
  } else {
    return nullptr;
  }
}

/// Computes the contravariant parameter meet of two function parameter lists for branch joins, returning `(params . dyn)` or `nil` when incompatible.
[[nodiscard]] AlVal xa_gtyp_meet_param_list(auto p1, auto p2, auto dyn, auto acc) {
  if (al_is_null(p1)) {
    return al_cons(al_reverse(acc), dyn);
  } else {
    const auto subst = al_head(dyn);
    const auto da = xa_gtyp_deref(al_head(p1), subst);
    const auto db = xa_gtyp_deref(al_head(p2), subst);
    const auto lp = xa_gtyp_meet_list_pair(da, db, dyn);
    if (al_equal(da, db)) {
      return xa_gtyp_meet_param_list(al_tail(p1), al_tail(p2), dyn, al_cons(da, acc));
    } else if (al_is_null(da)) {
      return xa_gtyp_meet_param_list(al_tail(p1), al_tail(p2), dyn, al_cons(db, acc));
    } else if (al_is_null(db)) {
      return xa_gtyp_meet_param_list(al_tail(p1), al_tail(p2), dyn, al_cons(da, acc));
    } else if (al_truthy(xa_gtyp_param_sub_p(da, db, subst))) {
      return xa_gtyp_meet_param_list(al_tail(p1), al_tail(p2), dyn, al_cons(da, acc));
    } else if (al_truthy(xa_gtyp_param_sub_p(db, da, subst))) {
      return xa_gtyp_meet_param_list(al_tail(p1), al_tail(p2), dyn, al_cons(db, acc));
    } else if (al_is_str(da) &&
      al_is_pair(db) &&
      (al_equal(al_head(db), "g") || al_equal(al_head(db), "m")) &&
      al_truthy(xa_gtyp_gradual_compat_p(db, da))) {
      return xa_gtyp_meet_param_list(al_tail(p1), al_tail(p2), dyn, al_cons(db, acc));
    } else if (al_is_str(db) &&
      al_is_pair(da) &&
      (al_equal(al_head(da), "g") || al_equal(al_head(da), "m")) &&
      al_truthy(xa_gtyp_gradual_compat_p(da, db))) {
      return xa_gtyp_meet_param_list(al_tail(p1), al_tail(p2), dyn, al_cons(da, acc));
    } else if (!al_is_null(lp)) {
      return xa_gtyp_meet_param_list(
        al_tail(p1),
        al_tail(p2),
        al_tail(lp),
        al_cons(al_head(lp), acc)
      );
    } else {
      const auto u1 = xa_gtyp_unify_one(da, db, dyn);
      if (al_truthy(al_head(u1))) {
        const auto dyn1 = al_tail(u1);
        return xa_gtyp_meet_param_list(
          al_tail(p1),
          al_tail(p2),
          dyn1,
          al_cons(xa_gtyp_resolve_eval(da, al_head(dyn1), nullptr), acc)
        );
      } else {
        const auto u2 = xa_gtyp_unify_one(db, da, dyn);
        if (al_truthy(al_head(u2))) {
          const auto dyn1 = al_tail(u2);
          return xa_gtyp_meet_param_list(
            al_tail(p1),
            al_tail(p2),
            dyn1,
            al_cons(xa_gtyp_resolve_eval(db, al_head(dyn1), nullptr), acc)
          );
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Unindexed widening of a length-indexed vector term, used when a branch join cannot keep the length.
[[nodiscard]] AlVal xa_gtyp_vn_wide(auto d) {
  if (al_equal(al_nth(int64_t{1}, d), "vec")) {
    return al_list("g", "vec", al_list(al_nth(int64_t{2}, d)));
  } else {
    return al_nth(int64_t{1}, d);
  }
}

/// Joins a length-indexed vector with another type. The join never invents an element type: equal kind,
/// element and length keep the index; a differing length keeps the element and drops the index; a differing
/// element drops to the bare vector kind (which claims nothing about elements) or to gradual `any`.
[[nodiscard]] AlVal xa_gtyp_join_vn(auto d1, auto d2, auto subst) {
  if (al_truthy(xa_gtyp_vn_p(d1)) && al_truthy(xa_gtyp_vn_p(d2))) {
    if (al_is_null(al_equal(al_nth(int64_t{1}, d1), al_nth(int64_t{1}, d2)))) {
      return nullptr;
    } else if (al_is_null(al_equal(al_nth(int64_t{2}, d1), al_nth(int64_t{2}, d2)))) {
      if (al_equal(al_nth(int64_t{1}, d1), "vec")) {
        return nullptr;
      } else {
        return al_nth(int64_t{1}, d1);
      }
    } else if ((!(al_is_null(xa_vecn_deref_len(al_nth(int64_t{3}, d1), subst)))) &&
      al_equal(xa_vecn_deref_len(al_nth(int64_t{3}, d1), subst), xa_vecn_deref_len(al_nth(int64_t{3}, d2), subst))) {
      return xa_gtyp_mk_vn_k(
        al_nth(int64_t{1}, d1),
        al_nth(int64_t{2}, d1),
        xa_vecn_deref_len(al_nth(int64_t{3}, d1), subst),
        al_or(xa_nth_safe(int64_t{4}, d1), [&]() -> AlVal { return xa_nth_safe(int64_t{4}, d2); })
      );
    } else {
      return xa_gtyp_vn_wide(d1);
    }
  } else if (al_truthy(xa_gtyp_vn_p(d1))) {
    return xa_gtyp_join_vn_one(d1, d2, subst);
  } else {
    return xa_gtyp_join_vn_one(d2, d1, subst);
  }
}

/// Element term of a non-indexed vector partner (`(vec T)`), or the marker `'none` when the partner claims
/// nothing about its elements, so a join can tell "unknown element" from "different element".
[[nodiscard]] AlVal xa_gtyp_join_vn_other_elem(auto dother) {
  if (al_is_pair(dother) &&
    al_equal(al_head(dother), "g") &&
    al_equal(al_nth(int64_t{1}, dother), "vec") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, dother)), int64_t{1})) {
    return al_head(al_nth(int64_t{2}, dother));
  } else {
    return al_sym("none");
  }
}

/// Joins a length-indexed vector `dv` with a non-indexed partner. A bare polymorphic `"vec"` claims nothing about its
/// elements, so joining it with `(vec T N)` always drops to bare `"vec"` (never inventing `T` for the unknown elements).
/// A bare packed kind (`i64-vec`, `f64-vec`, ...) already guarantees its element type, so its gradual join keeps `dv`'s
/// length as an INFERRED index (static index rejection stays off, runtime guard stays on). A `(vec T)` partner with the
/// same element keeps that element and drops only the length; anything else falls back to `"vec"` or `nil`.
[[nodiscard]] AlVal xa_gtyp_join_vn_one(auto dv, auto dother, [[maybe_unused]] auto subst) {
  const auto oe = xa_gtyp_join_vn_other_elem(dother);
  if (al_equal(dother, al_nth(int64_t{1}, dv)) && al_equal(dother, "vec")) {
    return "vec";
  } else if (al_equal(dother, al_nth(int64_t{1}, dv))) {
    return xa_gtyp_mk_vn_k(
      al_nth(int64_t{1}, dv),
      al_nth(int64_t{2}, dv),
      al_nth(int64_t{3}, dv),
      al_sym("inf")
    );
  } else if (al_equal(al_nth(int64_t{1}, dv), "vec") &&
    (!(al_eq(oe, al_sym("none")))) &&
    al_equal(oe, al_nth(int64_t{2}, dv))) {
    return dother;
  } else if (al_equal(al_nth(int64_t{1}, dv), "vec") &&
    al_is_pair(dother) &&
    al_equal(al_head(dother), "g") &&
    al_equal(al_nth(int64_t{1}, dother), "vec")) {
    return "vec";
  } else if (al_equal(al_nth(int64_t{1}, dv), "vec") &&
    al_is_pair(dother) &&
    al_equal(al_head(dother), "h") &&
    al_equal(al_nth(int64_t{1}, dother), "vec")) {
    return "vec";
  } else {
    return nullptr;
  }
}

/// Drops the length index from a vector term, leaving the unindexed shape the sequence builtins match on,
/// so a term whose length was merely INFERRED (`(i64-vec-from-list (list 1 2))`) is still accepted wherever
/// its unindexed kind is; non-indexed terms pass through untouched.
[[nodiscard]] AlVal xa_gtyp_vn_unindex(auto t0) {
  if (al_truthy(xa_gtyp_vn_p(t0))) {
    return xa_gtyp_vn_wide(t0);
  } else {
    return t0;
  }
}

