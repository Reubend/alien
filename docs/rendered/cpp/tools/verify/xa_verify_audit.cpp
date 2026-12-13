// [Alien pure view (cpp) | 193 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    auto it = m.find(static_cast<typename DM::key_type>(k));
    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);
    return AlVal(d);
  } else { (void)m; (void)k; return AlVal(d); }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xan_canon_prim_type_expr(auto ty);
[[nodiscard]] AlVal xan_type_mentions_future_p(auto ty, auto smap, auto dmap, auto visited);
[[nodiscard]] AlVal xan_type_expr_p_in(auto expr, auto tmap, auto tparams, auto ep_set, auto intarg, auto allow_nom, auto allow_val);
[[nodiscard]] AlVal xan_type_args_p(auto args, auto flags, auto tmap, auto tparams, auto ep_set, auto allow_nom, auto allow_data_arg);
[[nodiscard]] AlVal xan_type_kind_in(auto expr, auto smap, auto dmap, auto tp_bind, auto intarg);
[[nodiscard]] AlVal xan_type_kind_args_in(auto args, auto flags, auto smap, auto dmap, auto tp_bind, auto allow_data_arg, auto acc);
[[nodiscard]] AlVal xan_packed_vec_kind(auto s);
[[nodiscard]] AlVal xan_norm_fn_eff_bound(auto eff, auto tp_bind);
[[nodiscard]] AlVal xan_kind_opt_or_union_has_int_p(auto k);
[[nodiscard]] AlVal xan_kind_has_any_p(auto k);
[[nodiscard]] AlVal xan_kind_compat_p(auto actual, auto expected);
[[nodiscard]] AlVal xan_bool_or_opt_bool_p(auto k);
[[nodiscard]] AlVal xan_kind_guard_compat_p(auto actual, auto expected, auto allow_bool);
[[nodiscard]] AlVal xan_subst_type(auto ty, auto subst);
[[nodiscard]] AlVal xan_norm_type_expr(auto ty, auto tmap, auto amap, auto tp_set, auto visiting, auto norm_map);
[[nodiscard]] AlVal xan_norm_one_alias(auto an, auto tmap, auto amap, auto visiting, auto norm_map);
[[nodiscard]] AlVal xan_expand_type(auto ty, auto norm_amap, auto tp_set);
[[nodiscard]] AlVal xan_type_struct_refs_list(auto xs, auto smap, auto tp_set, auto acc);
[[nodiscard]] AlVal xan_check_struct_cycle_refs(auto refs, auto smap, auto visiting, auto visited, auto cur);
[[nodiscard]] AlVal xan_norm_let_expr(auto expr, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx);
[[nodiscard]] AlVal xan_pat_collect_vars_list(auto ps, auto vmap, auto smap, auto seen, auto ctx);
[[nodiscard]] AlVal xan_pat_var_list_loop(auto ps, auto vmap, auto acc);
[[nodiscard]] AlVal xan_pat_check_or_alts(auto alts, auto vmap, auto smap, auto outer_seen, auto ctx, auto ref_info);
[[nodiscard]] AlVal xan_all_irref_pats_p(auto ps, auto vmap);
[[nodiscard]] AlVal xan_dist_pat_or_alts(auto alts, auto cap, auto acc);
[[nodiscard]] AlVal xan_dist_pat_args(auto args, auto cap);
[[nodiscard]] AlVal xan_cart_cons_pats(auto heads, auto tails, auto cap, auto acc);
[[nodiscard]] AlVal xan_cons_each_tail(auto h, auto tails, auto cap, auto acc);
[[nodiscard]] AlVal xan_wrap_ctor_arg_lists(auto hd, auto arg_lists, auto acc);
[[nodiscard]] AlVal xan_expand_or_alts(auto alts, auto hasg, auto acc);
[[nodiscard]] AlVal xan_any_irref_in_pats_p(auto pats, auto vmap, auto allow_t_wild);
[[nodiscard]] AlVal xan_first_adt_in_pats(auto pats, auto vmap);
[[nodiscard]] AlVal xan_subpat_rows_exhaustive_p(auto rows, auto dmap, auto vmap, auto depth);
[[nodiscard]] AlVal xan_map_car(auto xs, auto acc);
[[nodiscard]] AlVal xan_any_all_irref_row_p(auto rows, auto vmap);
[[nodiscard]] AlVal xan_all_variants_nested_cov_p(auto vlist, auto pats, auto dmap, auto vmap, auto depth);
[[nodiscard]] AlVal xan_check_match_exhaust_loop(auto all_items, auto items, auto has_adt, auto cov_wild, auto ung_bt, auto ung_bf, auto saw_guard, auto prev_cov, auto adt_ty, auto mixed_adt, auto ung_adts, auto only_bool, auto dmap, auto vmap, auto ctx);
[[nodiscard]] AlVal xan_audit_eff_expr_list(auto xs, auto bnd, auto tctx, auto ctx);
[[nodiscard]] AlVal xan_audit_eff_expr(auto expr, auto bnd, auto tctx, auto ctx);
[[nodiscard]] AlVal xan_audit_expr(auto expr, auto bnd, auto ctx, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tctx);
[[nodiscard]] AlVal xan_bind_let_names(auto bs, auto bnd);
[[nodiscard]] AlVal xan_collect_calls_binds(auto bs, auto fnmap, auto bnd, auto seq_p, auto acc);
[[nodiscard]] AlVal xan_collect_calls_list(auto xs, auto fnmap, auto bnd, auto acc);
[[nodiscard]] AlVal xan_collect_calls_cond(auto cls, auto fnmap, auto bnd, auto acc);
[[nodiscard]] AlVal xan_collect_calls_case(auto cls, auto fnmap, auto bnd, auto acc);
[[nodiscard]] AlVal xan_collect_calls_match(auto cls, auto fnmap, auto bnd, auto acc);

/// Reject invalid uniqueness prefixes like !i64 (only vec/map/typed-vecs allowed)
[[nodiscard]] AlVal xan_valid_bang_type_p(auto sym) {
  const auto s = al_string_downcase(al_str(sym));
  if ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33})) {
    return al_and(
      (al_len(s) > int64_t{1}),
      [&]() -> AlVal {
        return xan_bang_base_p(al_sub(s, int64_t{1}, al_len(s)));
      }
    );
  } else {
    return true;
  }
}

/// Return true if a resolved type expression carries a top-level '!' uniqueness sigil.
[[nodiscard]] AlVal xan_type_is_unique_p(auto ty) {
  return al_or(
    al_and(al_is_sym(ty), [&]() -> AlVal { return xan_sym_bang_p(ty); }),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(ty),
        [&]() -> AlVal {
          return al_and(al_is_sym(al_head(ty)), [&]() -> AlVal { return xan_sym_bang_p(al_head(ty)); });
        }
      );
    }
  );
}

/// Construct (? inner) while collapsing nested (? (? T)) into (? T).
[[nodiscard]] AlVal xan_collapse_opt_type(auto inner) {
  if (al_is_pair(inner) &&
    al_truthy(xan_proper_list_p(inner)) &&
    (xan_proper_list_len(inner) == int64_t{2}) &&
    al_is_sym(al_head(inner)) &&
    al_equal(al_string_downcase(al_str(al_head(inner))), "?")) {
    return inner;
  } else {
    return al_list(al_sym("?"), inner);
  }
}

/// Canonicalize built-in primitive type synonym symbols (fixnum -> i64, integer -> int, number -> num, string -> str,
/// etc.) for structural deduplication. Wave-T11 keeps `int` apart from `i64`: `int` is the exact unbounded integer.
[[nodiscard]] AlVal xan_canon_prim_sym(auto s) {
  const auto low = al_string_downcase(al_str(s));
  if (al_equal(low, "fixnum")) {
    return al_sym("i64");
  } else if (al_equal(low, "integer")) {
    return al_sym("int");
  } else if (al_equal(low, "number")) {
    return al_sym("num");
  } else if (al_equal(low, "float")) {
    return al_sym("f64");
  } else if (al_equal(low, "boolean")) {
    return al_sym("bool");
  } else if (al_equal(low, "string")) {
    return al_sym("str");
  } else if (al_equal(low, "symbol")) {
    return al_sym("sym");
  } else if (al_equal(low, "vector")) {
    return al_sym("vec");
  } else if (al_equal(low, "function")) {
    return al_sym("fn");
  } else if (al_equal(low, "val")) {
    return al_sym("any");
  } else {
    return s;
  }
}

/// Recursively canonicalize primitive type synonyms across a list of type expressions.
[[nodiscard]] AlVal xan_canon_prim_type_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xan_canon_prim_type_list(
      al_tail(xs),
      al_cons(xan_canon_prim_type_expr(al_head(xs)), acc)
    );
  }
}

/// Recursively canonicalize built-in primitive type synonyms inside a type expression for union member deduplication.
[[nodiscard]] AlVal xan_canon_prim_type_expr(auto ty) {
  if (al_is_null(ty) || al_eq(ty, true)) {
    return ty;
  } else if (al_is_sym(ty)) {
    return xan_canon_prim_sym(ty);
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto hs = al_string_downcase(al_str(hd));
    const auto n = xan_proper_list_len(ty);
    if (al_eq(hd, al_sym("quote"))) {
      return ty;
    } else if (al_eq(hd, al_sym("__xan_nom")) || al_equal(hs, "struct")) {
      return ty;
    } else if (al_equal(hs, "fn") &&
      ((n == int64_t{3}) || (n == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(ty))))) {
      const auto ps = xan_canon_prim_type_list(al_head(al_tail(ty)), nullptr);
      const auto rt = xan_canon_prim_type_expr(al_nth(int64_t{2}, ty));
      if (n == int64_t{4}) {
        return al_list(al_sym("fn"), ps, rt, al_nth(int64_t{3}, ty));
      } else {
        return al_list(al_sym("fn"), ps, rt);
      }
    } else {
      return al_cons(xan_canon_prim_sym(hd), xan_canon_prim_type_list(al_tail(ty), nullptr));
    }
  } else {
    return ty;
  }
}

/// Return true if a type expression equals an element already present in a list.
[[nodiscard]] AlVal xan_type_member_p(auto ty, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(ty, al_head(xs))) {
    return true;
  } else {
    return xan_type_member_p(ty, al_tail(xs));
  }
}

/// Flatten nested (or ...), extract nil and (? T) nullability, reject !unique members, and deduplicate union members.
[[nodiscard]] AlVal xan_flatten_or_types(auto xs, auto has_nil, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_cons(has_nil, al_reverse(acc)));
  } else {
    const auto m = al_head(xs);
    if (al_is_null(m)) {
      return xan_flatten_or_types(al_tail(xs), true, acc);
    } else if (al_truthy(xan_type_is_unique_p(m))) {
      return al_cons(nullptr, al_cat("Unique '!' type is not allowed inside (or ...) union: ", al_str(m)));
    } else if (al_is_pair(m) &&
      al_truthy(xan_proper_list_p(m)) &&
      al_is_sym(al_head(m)) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "or")) {
      return xan_flatten_or_types(al_append(al_tail(m), al_tail(xs)), has_nil, acc);
    } else if (al_is_pair(m) &&
      al_truthy(xan_proper_list_p(m)) &&
      (xan_proper_list_len(m) == int64_t{2}) &&
      al_is_sym(al_head(m)) &&
      al_equal(al_string_downcase(al_str(al_head(m))), "?")) {
      return xan_flatten_or_types(al_cons(al_head(al_tail(m)), al_tail(xs)), true, acc);
    } else {
      const auto cm = xan_canon_prim_type_expr(m);
      if (al_truthy(xan_type_member_p(cm, acc))) {
        return xan_flatten_or_types(al_tail(xs), has_nil, acc);
      } else {
        return xan_flatten_or_types(al_tail(xs), has_nil, al_cons(cm, acc));
      }
    }
  }
}

/// Normalize a union's member type list: flatten nested (or ...), dedupe members, collapse (or T nil) -> (? T) and (or T T) -> T.
[[nodiscard]] AlVal xan_normalize_or_type(auto args) {
  return xan_let_ok(
    (fr(xan_flatten_or_types(args, nullptr, nullptr)))(),
    [&]() -> AlVal {
      const auto has_nil = al_head(fr);
      const auto ms = al_tail(fr);
      if (al_is_null(ms)) {
        return al_cons(nullptr, "Union type (or ...) must contain at least one non-nil type");
      } else if (al_is_null(al_tail(ms))) {
        if (al_truthy(has_nil)) {
          return al_cons(true, xan_collapse_opt_type(al_head(ms)));
        } else {
          return al_cons(true, al_head(ms));
        }
      } else {
        const auto u = al_cons(al_sym("or"), ms);
        if (al_truthy(has_nil)) {
          return al_cons(true, xan_collapse_opt_type(u));
        } else {
          return al_cons(true, u);
        }
      }
    }()
  );
}

/// Validate (or ...) syntactic arguments: each is either nil or a non-unique type expression, with at least one non-nil member.
[[nodiscard]] AlVal xan_or_type_args_p(auto xs, auto tmap, auto tparams, auto ep_set, auto allow_nom, auto seen_nonnull) {
  if (al_is_null(xs)) {
    return seen_nonnull;
  } else if (al_is_pair(xs)) {
    const auto a = al_head(xs);
    if (al_is_null(a)) {
      return xan_or_type_args_p(al_tail(xs), tmap, tparams, ep_set, allow_nom, seen_nonnull);
    } else if (al_truthy(xan_type_expr_p_in(a, tmap, tparams, ep_set, true, allow_nom, nullptr))) {
      return xan_or_type_args_p(al_tail(xs), tmap, tparams, ep_set, allow_nom, true);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Return true if any element in a list of type expressions mentions future or (future T) directly or via struct/data fields.
[[nodiscard]] AlVal xan_type_list_mentions_future_p(auto xs, auto smap, auto dmap, auto visited) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xan_type_mentions_future_p(al_head(xs), smap, dmap, visited))) {
    return true;
  } else {
    return xan_type_list_mentions_future_p(al_tail(xs), smap, dmap, visited);
  }
}

/// Return true if any (field-name . field-type) spec mentions future or (future T) directly or transitively.
[[nodiscard]] AlVal xan_fields_mention_future_p(auto fspecs, auto smap, auto dmap, auto visited) {
  if (al_is_null(fspecs)) {
    return nullptr;
  } else if (al_truthy(xan_type_mentions_future_p(al_tail(al_head(fspecs)), smap, dmap, visited))) {
    return true;
  } else {
    return xan_fields_mention_future_p(al_tail(fspecs), smap, dmap, visited);
  }
}

/// Return true if any ADT variant field spec mentions future or (future T) directly or transitively.
[[nodiscard]] AlVal xan_variants_mention_future_p(auto vs, auto smap, auto dmap, auto visited) {
  if (al_is_null(vs)) {
    return nullptr;
  } else if (al_truthy(xan_fields_mention_future_p(al_tail(al_head(vs)), smap, dmap, visited))) {
    return true;
  } else {
    return xan_variants_mention_future_p(al_tail(vs), smap, dmap, visited);
  }
}

/// Return true if a resolved type expression mentions future or (future T) directly or through referenced struct/data fields.
[[nodiscard]] AlVal xan_type_mentions_future_p(auto ty, auto smap, auto dmap, auto visited) {
  if (al_is_sym(ty)) {
    if (al_equal(al_string_downcase(al_str(ty)), "future")) {
      return true;
    } else if ((!al_is_null(smap)) && al_has(smap, ty) && (!(al_has(visited, ty)))) {
      return xan_fields_mention_future_p(
        al_at_c<1>(al_get(smap, ty)),
        smap,
        dmap,
        al_put(visited, ty, true)
      );
    } else if ((!al_is_null(dmap)) && al_has(dmap, ty) && (!(al_has(visited, ty)))) {
      return xan_variants_mention_future_p(
        al_at_c<1>(al_get(dmap, ty)),
        smap,
        dmap,
        al_put(visited, ty, true)
      );
    } else {
      return nullptr;
    }
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto s = al_string_downcase(al_str(hd));
    if (al_equal(s, "future")) {
      return true;
    } else if (al_eq(hd, al_sym("__xan_ref")) && (xan_proper_list_len(ty) >= int64_t{4})) {
      return xan_type_mentions_future_p(al_head(al_tail(ty)), smap, dmap, visited);
    } else if ((al_eq(hd, al_sym("__xan_nom")) || al_equal(s, "struct")) &&
      (xan_proper_list_len(ty) == int64_t{2}) &&
      al_is_sym(al_head(al_tail(ty)))) {
      return xan_type_mentions_future_p(al_head(al_tail(ty)), smap, dmap, visited);
    } else if (al_equal(s, "fn") &&
      ((xan_proper_list_len(ty) == int64_t{3}) || (xan_proper_list_len(ty) == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(ty))))) {
      return al_or(
        xan_type_list_mentions_future_p(al_head(al_tail(ty)), smap, dmap, visited),
        [&]() -> AlVal {
          return xan_type_mentions_future_p(al_nth(int64_t{2}, ty), smap, dmap, visited);
        }
      );
    } else if ((!al_is_null(smap)) && al_has(smap, hd)) {
      return al_or(
        xan_type_list_mentions_future_p(al_tail(ty), smap, dmap, visited),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(visited, hd))),
            [&]() -> AlVal {
              return xan_fields_mention_future_p(
                al_at_c<1>(al_get(smap, hd)),
                smap,
                dmap,
                al_put(visited, hd, true)
              );
            }
          );
        }
      );
    } else if ((!al_is_null(dmap)) && al_has(dmap, hd)) {
      return al_or(
        xan_type_list_mentions_future_p(al_tail(ty), smap, dmap, visited),
        [&]() -> AlVal {
          return al_and(
            (!(al_has(visited, hd))),
            [&]() -> AlVal {
              return xan_variants_mention_future_p(
                al_at_c<1>(al_get(dmap, hd)),
                smap,
                dmap,
                al_put(visited, hd, true)
              );
            }
          );
        }
      );
    } else {
      return xan_type_list_mentions_future_p(al_tail(ty), smap, dmap, visited);
    }
  } else {
    return nullptr;
  }
}

/// Validate that every type argument in a parameterized type list is a well-formed type expression.
[[nodiscard]] AlVal xan_type_expr_list_p(auto xs, auto tmap, auto tparams, auto ep_set, auto intarg, auto allow_nom, auto allow_val) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return al_and(
      xan_type_expr_p_in(al_head(xs), tmap, tparams, ep_set, intarg, allow_nom, allow_val),
      [&]() -> AlVal {
        return xan_type_expr_list_p(al_tail(xs), tmap, tparams, ep_set, intarg, allow_nom, allow_val);
      }
    );
  } else {
    return nullptr;
  }
}

/// Check syntactic well-formedness and arity of a type expression, enforcing top-level-only '!', effect scope, and return-only (values ...).
[[nodiscard]] AlVal xan_type_expr_p_in(auto expr, auto tmap, auto tparams, auto ep_set, auto intarg, auto allow_nom, auto allow_val) {
  if (al_is_sym(expr)) {
    if (al_is_null(expr) || al_eq(expr, true)) {
      return nullptr;
    } else if (al_truthy(xan_sym_bang_p(expr))) {
      return al_and(al_is_null(intarg), [&]() -> AlVal { return xan_valid_bang_type_p(expr); });
    } else {
      return al_or(
        ((!al_is_null(tparams)) && al_has(tparams, expr)),
        [&]() -> AlVal {
          return al_or(
            xan_known_prim_type_p(expr),
            [&]() -> AlVal {
              return ((!al_is_null(tmap)) && al_has(tmap, expr) && (xan_tmap_arity(tmap, expr) == int64_t{0}));
            }
          );
        }
      );
    }
  } else if (al_is_pair(expr) &&
    al_truthy(xan_proper_list_p(expr)) &&
    al_is_sym(al_head(expr)) &&
    (!al_is_null(al_head(expr))) &&
    (!(al_eq(al_head(expr), true)))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto s = al_string_downcase(al_str(hd));
    const auto bs = xan_unbang_type_str(hd);
    const auto n = xan_proper_list_len(args);
    if (al_eq(hd, al_sym("quote")) && (n == int64_t{1})) {
      return al_and(al_is_null(intarg), [&]() -> AlVal { return xan_t12_symlit_p(expr); });
    } else if (al_eq(hd, al_sym("__xan_ref"))) {
      return al_and(
        allow_nom,
        [&]() -> AlVal {
          return al_and(
            (n >= int64_t{3}),
            [&]() -> AlVal {
              return xan_type_expr_p_in(al_head(args), tmap, tparams, ep_set, intarg, allow_nom, nullptr);
            }
          );
        }
      );
    } else if (al_truthy(allow_nom) && al_eq(hd, al_sym("__xan_nom"))) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xan_name_sym_p(al_head(args)),
            [&]() -> AlVal {
              return ((!al_is_null(tmap)) &&
                al_has(tmap, al_head(args)) &&
                (xan_tmap_arity(tmap, al_head(args)) == int64_t{0}));
            }
          );
        }
      );
    } else if (al_truthy(xan_sym_bang_p(hd))) {
      if (!al_is_null(intarg)) {
        return nullptr;
      } else if (al_equal(s, "!vec")) {
        return al_and(
          al_or(
            (n == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                (n == int64_t{2}),
                [&]() -> AlVal {
                  return xan_t12_tylen_slot_p(al_head(al_tail(args)), tparams);
                }
              );
            }
          ),
          [&]() -> AlVal {
            return xan_type_expr_p_in(al_head(args), tmap, tparams, ep_set, true, allow_nom, nullptr);
          }
        );
      } else if (al_equal(s, "!map")) {
        return al_and(
          (n == int64_t{2}),
          [&]() -> AlVal {
            return xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, nullptr);
          }
        );
      } else if (al_truthy(xan_packed_vec_base_p(bs))) {
        return al_and(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return xan_t12_tylen_slot_p(al_head(args), tparams);
          }
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xan_packed_vec_base_p(s))) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xan_t12_tylen_slot_p(al_head(args), tparams);
        }
      );
    } else if (al_equal(s, "vec")) {
      return al_and(
        al_or(
          (n == int64_t{1}),
          [&]() -> AlVal {
            return al_and(
              (n == int64_t{2}),
              [&]() -> AlVal {
                return xan_t12_tylen_slot_p(al_head(al_tail(args)), tparams);
              }
            );
          }
        ),
        [&]() -> AlVal {
          return xan_type_expr_p_in(al_head(args), tmap, tparams, ep_set, true, allow_nom, nullptr);
        }
      );
    } else if (al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "pid")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xan_type_expr_p_in(al_head(args), tmap, tparams, ep_set, true, allow_nom, nullptr);
        }
      );
    } else if (al_equal(s, "or")) {
      return al_and(
        (n >= int64_t{2}),
        [&]() -> AlVal {
          return al_and(
            xan_t12_or_symlits_ok_p(args, al_is_null(intarg)),
            [&]() -> AlVal {
              return xan_or_type_args_p(
                xan_t12_drop_quoted(args, nullptr),
                tmap,
                tparams,
                ep_set,
                allow_nom,
                xan_t12_any_quoted_p(args)
              );
            }
          );
        }
      );
    } else if (al_equal(s, "map") || al_equal(s, "pair")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, nullptr);
        }
      );
    } else if (al_equal(s, "tuple")) {
      return al_and(
        (n >= int64_t{1}),
        [&]() -> AlVal {
          return xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, nullptr);
        }
      );
    } else if (al_equal(s, "values")) {
      return al_and(
        allow_val,
        [&]() -> AlVal {
          return al_and(
            (n >= int64_t{1}),
            [&]() -> AlVal {
              return xan_type_expr_list_p(args, tmap, tparams, ep_set, true, allow_nom, nullptr);
            }
          );
        }
      );
    } else if (al_equal(s, "struct")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            xan_name_sym_p(al_head(args)),
            [&]() -> AlVal {
              return ((!al_truthy(xan_sym_bang_p(al_head(args)))) &&
                (!al_is_null(tmap)) &&
                al_has(tmap, al_head(args)) &&
                (xan_tmap_arity(tmap, al_head(args)) == int64_t{0}));
            }
          );
        }
      );
    } else if (al_equal(s, "fn")) {
      return al_and(
        ((n == int64_t{2}) || (n == int64_t{3})),
        [&]() -> AlVal {
          return al_and(
            xan_proper_list_p(al_head(args)),
            [&]() -> AlVal {
              return al_and(
                xan_type_expr_list_p(al_head(args), tmap, tparams, ep_set, true, allow_nom, nullptr),
                [&]() -> AlVal {
                  return al_and(
                    xan_type_expr_p_in(al_head(al_tail(args)), tmap, tparams, ep_set, true, allow_nom, true),
                    [&]() -> AlVal {
                      return al_or(
                        (n == int64_t{2}),
                        [&]() -> AlVal {
                          return xan_valid_fn_eff_p(al_nth(int64_t{2}, args), ep_set);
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
    } else if ((!al_is_null(tmap)) && al_has(tmap, hd) && (xan_tmap_arity(tmap, hd) > int64_t{0})) {
      return al_and(
        (n == xan_tmap_arity(tmap, hd)),
        [&]() -> AlVal {
          return xan_type_args_p(
            args,
            xan_tmap_epflags(tmap, hd),
            tmap,
            tparams,
            ep_set,
            allow_nom,
            al_and(al_is_null(intarg), [&]() -> AlVal { return xan_tmap_data_p(tmap, hd); })
          );
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Validate the arguments of a declared parameterized type, checking effect binder positions as effects
/// (an in-scope !e, a concrete capability, a capability list, or nil for pure), admitting closed singleton symbol
/// unions directly as top-level `data` type arguments when `allow-data-arg` is true, and all others as nested types.
[[nodiscard]] AlVal xan_type_args_p(auto args, auto flags, auto tmap, auto tparams, auto ep_set, auto allow_nom, auto allow_data_arg) {
  if (al_is_null(args)) {
    return true;
  } else if (!al_is_pair(args)) {
    return nullptr;
  } else if (al_is_pair(flags) && al_truthy(al_head(flags))) {
    return al_and(
      xan_valid_fn_eff_p(al_head(args), ep_set),
      [&]() -> AlVal {
        return xan_type_args_p(
          al_tail(args),
          al_tail(flags),
          tmap,
          tparams,
          ep_set,
          allow_nom,
          allow_data_arg
        );
      }
    );
  } else {
    return al_and(
      al_or(
        al_and(
          allow_data_arg,
          [&]() -> AlVal {
            return xan_t12_closed_symset_type_p(al_head(args));
          }
        ),
        [&]() -> AlVal {
          return xan_type_expr_p_in(al_head(args), tmap, tparams, ep_set, true, allow_nom, nullptr);
        }
      ),
      [&]() -> AlVal {
        return xan_type_args_p(
          al_tail(args),
          al_if(al_is_pair(flags), [&]() { return al_tail(flags); }, [&]() { return nullptr; }),
          tmap,
          tparams,
          ep_set,
          allow_nom,
          allow_data_arg
        );
      }
    );
  }
}

/// Check whether a raw top-level syntactic type expression is well-formed (forbidding internal __xan_nom wrappers).
[[nodiscard]] AlVal xan_type_expr_p(auto expr, auto tmap, auto tparams, auto ep_set, auto allow_val) {
  return xan_type_expr_p_in(expr, tmap, tparams, ep_set, nullptr, nullptr, allow_val);
}

/// Check whether an alias-expanded type expression is well-formed, permitting internal __xan_nom nominal wrappers.
[[nodiscard]] AlVal xan_type_expr_expanded_p(auto expr, auto tmap, auto tparams, auto ep_set, auto allow_val) {
  return xan_type_expr_p_in(expr, tmap, tparams, ep_set, nullptr, true, allow_val);
}

/// Canonicalize type expression into internal kind representation:
/// 'int | 'float | 'bool | 'null | 'str | 'sym | 'slice | 'pid | (cons 'pid msg-k) | 'i64vec | 'i32vec | 'u8vec | 'f32vec | 'f64vec
/// | 'vec | (cons 'vec ek) | 'pvec | (cons 'pvec ek) | 'map | (cons 'map (cons kk vk))
/// | 'pair | (cons 'pair (cons ak bk)) | 'fn | (cons 'fn (cons aks rk))
/// | (cons 'fn-eff (cons eff-list (cons aks rk))) | (cons 'opt inner) | (cons 'union member-ks)
/// | (cons 'tuple elem-ks) | (cons 'values slot-ks)
/// | 'list | (cons 'list elem-k) | (cons 'struct (cons sname args))
/// | (cons 'data (cons dname args)) | (cons 'tparam sym) | 'any
/// Canonicalize a list of type argument expressions into internal semantic kinds with intarg context.
[[nodiscard]] AlVal xan_type_kind_list_in(auto xs, auto smap, auto dmap, auto tp_bind, auto intarg, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto k = xan_type_kind_in(al_head(xs), smap, dmap, tp_bind, intarg);
    if (al_is_null(k)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_type_kind_list_in(al_tail(xs), smap, dmap, tp_bind, intarg, al_cons(k, acc));
    }
  }
}

/// Flatten and deduplicate union member kinds, pulling nullability into has-nil so (? T) and (or T nil) share one canonical form.
[[nodiscard]] AlVal xan_flatten_union_kinds(auto ks, auto has_nil, auto acc) {
  if (al_is_null(ks)) {
    return al_cons(has_nil, al_reverse(acc));
  } else {
    const auto k = al_head(ks);
    if (al_eq(k, al_sym("null"))) {
      return xan_flatten_union_kinds(al_tail(ks), true, acc);
    } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("opt"))) {
      return xan_flatten_union_kinds(al_cons(al_tail(k), al_tail(ks)), true, acc);
    } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("union"))) {
      return xan_flatten_union_kinds(al_append(al_tail(k), al_tail(ks)), has_nil, acc);
    } else if (al_truthy(xan_type_member_p(k, acc))) {
      return xan_flatten_union_kinds(al_tail(ks), has_nil, acc);
    } else {
      return xan_flatten_union_kinds(al_tail(ks), has_nil, al_cons(k, acc));
    }
  }
}

/// Build a canonical union, optional, or collapsed singleton semantic kind from a non-empty list of member kinds.
[[nodiscard]] AlVal xan_make_union_kind(auto ks) {
  const auto fr = xan_flatten_union_kinds(ks, nullptr, nullptr);
  const auto has_nil = al_head(fr);
  const auto ms = xan_t12_merge_symsets(al_tail(fr));
  if (al_is_null(ms)) {
    if (al_truthy(has_nil)) {
      return al_sym("null");
    } else {
      return nullptr;
    }
  } else if (al_is_null(al_tail(ms))) {
    if (al_truthy(has_nil)) {
      return al_cons(al_sym("opt"), al_head(ms));
    } else {
      return al_head(ms);
    }
  } else {
    const auto u = al_cons(al_sym("union"), ms);
    if (al_truthy(has_nil)) {
      return al_cons(al_sym("opt"), u);
    } else {
      return u;
    }
  }
}

/// Canonicalize raw (or ...) member expressions (permitting nil members) into internal kinds for union formation.
[[nodiscard]] AlVal xan_or_member_kinds_in(auto xs, auto smap, auto dmap, auto tp_bind, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto x = al_head(xs);
    if (al_is_null(x)) {
      return xan_or_member_kinds_in(al_tail(xs), smap, dmap, tp_bind, al_cons(al_sym("null"), acc));
    } else if (al_truthy(xan_t12_symlit_p(x))) {
      return xan_or_member_kinds_in(
        al_tail(xs),
        smap,
        dmap,
        tp_bind,
        al_cons(al_cons(al_sym("symset"), al_list(xan_t12_symlit_name(x))), acc)
      );
    } else {
      const auto k = xan_type_kind_in(x, smap, dmap, tp_bind, true);
      if (al_is_null(k)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xan_or_member_kinds_in(al_tail(xs), smap, dmap, tp_bind, al_cons(k, acc));
      }
    }
  }
}

/// Canonicalize a bare type NAME: a bound type parameter, a '!'-unique container, a builtin scalar or container,
/// or a 0-arity declared struct or data type. A user declaration of `num`/`number` shadows the numeric builtin.
// local
[[nodiscard]] AlVal xan_type_kind_name(auto expr, auto smap, auto dmap) {
  const auto s = al_string_downcase(al_str(expr));
  if ((al_equal(s, "num") || al_equal(s, "number")) &&
    (!al_is_null(smap)) &&
    al_has(smap, expr) &&
    (xan_proper_list_len(al_at_c<0>(al_get(smap, expr))) == int64_t{0})) {
    return al_cons(al_sym("struct"), al_cons(expr, nullptr));
  } else if ((al_equal(s, "num") || al_equal(s, "number")) &&
    (!al_is_null(dmap)) &&
    al_has(dmap, expr) &&
    (xan_proper_list_len(al_at_c<0>(al_get(dmap, expr))) == int64_t{0})) {
    return al_cons(al_sym("data"), al_cons(expr, nullptr));
  } else if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return al_sym("int");
  } else if (al_equal(s, "int") || al_equal(s, "integer")) {
    return al_sym("exint");
  } else if (al_equal(s, "num") || al_equal(s, "number")) {
    return al_sym("num");
  } else if (al_equal(s, "f64") || al_equal(s, "float")) {
    return al_sym("float");
  } else if (al_equal(s, "bool") || al_equal(s, "boolean")) {
    return al_sym("bool");
  } else if (al_equal(s, "str") || al_equal(s, "string")) {
    return al_sym("str");
  } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
    return al_sym("sym");
  } else if (al_equal(s, "slice")) {
    return al_sym("slice");
  } else if (al_equal(s, "strbuf")) {
    return al_sym("strbuf");
  } else if (al_equal(s, "ext-bytes")) {
    return al_sym("ext-bytes");
  } else if (al_equal(s, "mut-bytes")) {
    return al_sym("mut-bytes");
  } else if (al_equal(s, "pid")) {
    return al_sym("pid");
  } else if (al_equal(s, "i64-vec")) {
    return al_sym("i64vec");
  } else if (al_equal(s, "i32-vec")) {
    return al_sym("i32vec");
  } else if (al_equal(s, "u8-vec")) {
    return al_sym("u8vec");
  } else if (al_equal(s, "f32-vec")) {
    return al_sym("f32vec");
  } else if (al_equal(s, "f64-vec")) {
    return al_sym("f64vec");
  } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
    return al_sym("vec");
  } else if (al_equal(s, "pvec")) {
    return al_sym("pvec");
  } else if (al_equal(s, "map")) {
    return al_sym("map");
  } else if (al_equal(s, "list")) {
    return al_sym("list");
  } else if (al_equal(s, "pair")) {
    return al_sym("pair");
  } else if (al_equal(s, "fn") || al_equal(s, "function")) {
    return al_sym("fn");
  } else if (al_equal(s, "any") || al_equal(s, "val")) {
    return al_sym("any");
  } else if (al_equal(s, "future")) {
    return nullptr;
  } else if ((!al_is_null(smap)) &&
    al_has(smap, expr) &&
    (xan_proper_list_len(al_at_c<0>(al_get(smap, expr))) == int64_t{0})) {
    return al_cons(al_sym("struct"), al_cons(expr, nullptr));
  } else if ((!al_is_null(dmap)) &&
    al_has(dmap, expr) &&
    (xan_proper_list_len(al_at_c<0>(al_get(dmap, expr))) == int64_t{0})) {
    return al_cons(al_sym("data"), al_cons(expr, nullptr));
  } else {
    return nullptr;
  }
}

/// Canonicalize a symbolic type expression, resolving a bound type parameter and the top-level-only '!' sigil
/// before falling back to the ordinary type-name table. A refined or closed-symbol-union type parameter strips to
/// its runtime base at top-level field position and fails closed inside unchecked nested containers (`intarg` true).
// local
[[nodiscard]] AlVal xan_type_kind_sym(auto expr, auto smap, auto dmap, auto tp_bind, auto intarg) {
  if ((!al_is_null(tp_bind)) && al_has(tp_bind, expr)) {
    const auto k = al_get(tp_bind, expr);
    if (al_truthy(xan_t12_ref_k_p(k))) {
      if (al_truthy(intarg)) {
        return nullptr;
      } else {
        return xan_t12_ref_k_base(k);
      }
    } else if (al_truthy(intarg) && al_truthy(xan_t12_symset_k_p(k))) {
      return nullptr;
    } else {
      return k;
    }
  } else if (al_truthy(xan_sym_bang_p(expr))) {
    if (al_truthy(intarg) || (!al_truthy(xan_valid_bang_type_p(expr)))) {
      return nullptr;
    } else {
      const auto s = xan_unbang_type_str(expr);
      if (al_equal(s, "vec")) {
        return al_sym("vec");
      } else if (al_equal(s, "map")) {
        return al_sym("map");
      } else if (al_equal(s, "strbuf")) {
        return al_sym("strbuf");
      } else {
        return xan_packed_vec_kind(s);
      }
    }
  } else {
    return xan_type_kind_name(expr, smap, dmap);
  }
}

/// Canonicalize a validated type expression into internal kind representation while enforcing top-level-only '!'.
[[nodiscard]] AlVal xan_type_kind_in(auto expr, auto smap, auto dmap, auto tp_bind, auto intarg) {
  if (al_is_null(expr)) {
    return nullptr;
  } else if (al_is_sym(expr)) {
    return xan_type_kind_sym(expr, smap, dmap, tp_bind, intarg);
  } else if (al_is_pair(expr) && al_truthy(xan_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto s = al_string_downcase(al_str(hd));
    const auto n = xan_proper_list_len(args);
    if (al_eq(hd, al_sym("quote")) &&
      (n == int64_t{1}) &&
      al_is_null(intarg) &&
      al_truthy(xan_t12_symlit_p(expr))) {
      return al_cons(al_sym("symset"), al_list(xan_t12_symlit_name(expr)));
    } else if (al_eq(hd, al_sym("__xan_ref")) && (n >= int64_t{3})) {
      if (al_truthy(intarg)) {
        return nullptr;
      } else {
        return xan_type_kind_in(al_head(args), smap, dmap, tp_bind, intarg);
      }
    } else if (al_eq(hd, al_sym("__xan_nom")) && (n == int64_t{1}) && al_is_sym(al_head(args))) {
      const auto nm = al_head(args);
      if ((!al_is_null(smap)) &&
        al_has(smap, nm) &&
        (xan_proper_list_len(al_at_c<0>(al_get(smap, nm))) == int64_t{0})) {
        return al_cons(al_sym("struct"), al_cons(nm, nullptr));
      } else if ((!al_is_null(dmap)) &&
        al_has(dmap, nm) &&
        (xan_proper_list_len(al_at_c<0>(al_get(dmap, nm))) == int64_t{0})) {
        return al_cons(al_sym("data"), al_cons(nm, nullptr));
      } else {
        return nullptr;
      }
    } else if (al_truthy(xan_sym_bang_p(hd))) {
      if (!al_is_null(intarg)) {
        return nullptr;
      } else if (al_equal(s, "!vec") &&
        ((n == int64_t{1}) ||
          ((n == int64_t{2}) && al_truthy(xan_t12_tylen_slot_k_p(al_head(al_tail(args))))))) {
        const auto ek = xan_t18_type_kind_container_elem(al_head(args), smap, dmap, tp_bind, intarg);
        if (al_is_null(ek)) {
          return nullptr;
        } else {
          return al_cons(al_sym("vec"), ek);
        }
      } else if (al_equal(s, "!map") && (n == int64_t{2})) {
        const auto kk = xan_type_kind_in(al_nth(int64_t{0}, args), smap, dmap, tp_bind, true);
        const auto vk = xan_t18_type_kind_container_elem(al_nth(int64_t{1}, args), smap, dmap, tp_bind, intarg);
        if (al_is_null(kk) || al_is_null(vk)) {
          return nullptr;
        } else {
          return al_cons(al_sym("map"), al_cons(kk, vk));
        }
      } else if (al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(hd))) &&
        (n == int64_t{1}) &&
        al_truthy(xan_t12_tylen_slot_k_p(al_head(args)))) {
        return xan_packed_vec_kind(xan_unbang_type_str(hd));
      } else {
        return nullptr;
      }
    } else if (al_truthy(xan_packed_vec_base_p(s)) &&
      (n == int64_t{1}) &&
      al_truthy(xan_t12_tylen_slot_k_p(al_head(args)))) {
      return xan_packed_vec_kind(s);
    } else if (al_equal(s, "?") && (n == int64_t{1})) {
      const auto ik = xan_type_kind_in(al_head(args), smap, dmap, tp_bind, true);
      if (al_is_null(ik)) {
        return nullptr;
      } else if (al_is_pair(ik) && al_eq(al_head(ik), al_sym("opt"))) {
        return ik;
      } else {
        return al_cons(al_sym("opt"), ik);
      }
    } else if (al_equal(s, "or") && (n >= int64_t{2})) {
      const auto kr = xan_or_member_kinds_in(args, smap, dmap, tp_bind, nullptr);
      if (al_is_null(al_head(kr))) {
        return nullptr;
      } else {
        const auto uk = xan_make_union_kind(al_tail(kr));
        if (al_eq(uk, al_sym("null"))) {
          return nullptr;
        } else {
          return uk;
        }
      }
    } else if (al_equal(s, "pid") && (n == int64_t{1})) {
      const auto mk = xan_type_kind_in(al_head(args), smap, dmap, tp_bind, true);
      if (al_is_null(mk)) {
        return nullptr;
      } else {
        return al_cons(al_sym("pid"), mk);
      }
    } else if (al_equal(s, "tuple") && (n >= int64_t{1})) {
      const auto kr = xan_type_kind_list_in(args, smap, dmap, tp_bind, true, nullptr);
      if (al_is_null(al_head(kr))) {
        return nullptr;
      } else {
        return al_cons(al_sym("tuple"), al_tail(kr));
      }
    } else if (al_equal(s, "values") && (n >= int64_t{1})) {
      const auto kr = xan_type_kind_list_in(args, smap, dmap, tp_bind, true, nullptr);
      if (al_is_null(al_head(kr))) {
        return nullptr;
      } else {
        return al_cons(al_sym("values"), al_tail(kr));
      }
    } else if (al_equal(s, "future")) {
      return nullptr;
    } else if (al_equal(s, "list") && (n == int64_t{1})) {
      const auto ek = xan_t18_type_kind_container_elem(al_head(args), smap, dmap, tp_bind, intarg);
      if (al_is_null(ek)) {
        return nullptr;
      } else {
        return al_cons(al_sym("list"), ek);
      }
    } else if (al_equal(s, "vec") &&
      ((n == int64_t{1}) ||
        ((n == int64_t{2}) && al_truthy(xan_t12_tylen_slot_k_p(al_head(al_tail(args))))))) {
      const auto ek = xan_t18_type_kind_container_elem(al_head(args), smap, dmap, tp_bind, intarg);
      if (al_is_null(ek)) {
        return nullptr;
      } else {
        return al_cons(al_sym("vec"), ek);
      }
    } else if (al_equal(s, "pvec") && (n == int64_t{1})) {
      const auto ek = xan_t18_type_kind_container_elem(al_head(args), smap, dmap, tp_bind, intarg);
      if (al_is_null(ek)) {
        return nullptr;
      } else {
        return al_cons(al_sym("pvec"), ek);
      }
    } else if (al_equal(s, "map") && (n == int64_t{2})) {
      const auto kk = xan_type_kind_in(al_nth(int64_t{0}, args), smap, dmap, tp_bind, true);
      const auto vk = xan_t18_type_kind_container_elem(al_nth(int64_t{1}, args), smap, dmap, tp_bind, intarg);
      if (al_is_null(kk) || al_is_null(vk)) {
        return nullptr;
      } else {
        return al_cons(al_sym("map"), al_cons(kk, vk));
      }
    } else if (al_equal(s, "pair") && (n == int64_t{2})) {
      const auto ak = xan_type_kind_in(al_nth(int64_t{0}, args), smap, dmap, tp_bind, true);
      const auto bk = xan_type_kind_in(al_nth(int64_t{1}, args), smap, dmap, tp_bind, true);
      if (al_is_null(ak) || al_is_null(bk)) {
        return nullptr;
      } else {
        return al_cons(al_sym("pair"), al_cons(ak, bk));
      }
    } else if (al_equal(s, "fn") &&
      ((n == int64_t{2}) || (n == int64_t{3})) &&
      al_truthy(xan_proper_list_p(al_head(args)))) {
      const auto akr = xan_type_kind_list_in(al_head(args), smap, dmap, tp_bind, true, nullptr);
      const auto rk = xan_type_kind_in(al_head(al_tail(args)), smap, dmap, tp_bind, true);
      const auto er = al_if((n == int64_t{3}), [&]() { return xan_norm_fn_eff_bound(al_nth(int64_t{2}, args), tp_bind); }, [&]() { return al_cons(true, nullptr); });
      if (al_is_null(al_head(akr)) || al_is_null(rk) || al_is_null(al_head(er))) {
        return nullptr;
      } else {
        const auto enorm = al_tail(er);
        if (al_is_null(enorm)) {
          return al_cons(al_sym("fn"), al_cons(al_tail(akr), rk));
        } else {
          return al_cons(al_sym("fn-eff"), al_cons(enorm, al_cons(al_tail(akr), rk)));
        }
      }
    } else if (al_equal(s, "struct") &&
      (n == int64_t{1}) &&
      al_is_sym(al_head(args)) &&
      (!al_is_null(smap)) &&
      al_has(smap, al_head(args)) &&
      (xan_proper_list_len(al_at_c<0>(al_get(smap, al_head(args)))) == int64_t{0})) {
      return al_cons(al_sym("struct"), al_cons(al_head(args), nullptr));
    } else if ((!al_is_null(smap)) &&
      al_has(smap, hd) &&
      (n > int64_t{0}) &&
      (n == xan_proper_list_len(al_at_c<0>(al_get(smap, hd))))) {
      const auto kr = xan_type_kind_args_in(
        args,
        xan_tparam_epflags(al_at_c<0>(al_get(smap, hd))),
        smap,
        dmap,
        tp_bind,
        nullptr,
        nullptr
      );
      if (al_is_null(al_head(kr))) {
        return nullptr;
      } else {
        return al_cons(al_sym("struct"), al_cons(hd, al_tail(kr)));
      }
    } else if ((!al_is_null(dmap)) &&
      al_has(dmap, hd) &&
      (n > int64_t{0}) &&
      (n == xan_proper_list_len(al_at_c<0>(al_get(dmap, hd))))) {
      const auto kr = xan_type_kind_args_in(
        args,
        xan_tparam_epflags(al_at_c<0>(al_get(dmap, hd))),
        smap,
        dmap,
        tp_bind,
        al_is_null(intarg),
        nullptr
      );
      if (al_is_null(al_head(kr))) {
        return nullptr;
      } else {
        return al_cons(al_sym("data"), al_cons(hd, al_tail(kr)));
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Canonicalize a declared type's arguments, turning effect binder positions into opaque `(eff . names)` kinds,
/// preserving refined and closed-symbol-union arguments on top-level `data` types (`allow-data-arg`), and keeping
/// ordinary value arguments as plain kinds.
[[nodiscard]] AlVal xan_type_kind_args_in(auto args, auto flags, auto smap, auto dmap, auto tp_bind, auto allow_data_arg, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_pair(flags) && al_truthy(al_head(flags))) {
    const auto er = xan_norm_fn_eff_bound(al_head(args), tp_bind);
    if (al_is_null(al_head(er))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_type_kind_args_in(
        al_tail(args),
        al_tail(flags),
        smap,
        dmap,
        tp_bind,
        allow_data_arg,
        al_cons(al_cons(al_sym("eff"), al_tail(er)), acc)
      );
    }
  } else {
    const auto a = al_head(args);
    const auto k = [&]() -> AlVal {
      if (al_truthy(allow_data_arg) && al_is_sym(a) && (!al_is_null(tp_bind)) && al_has(tp_bind, a)) {
        return al_get(tp_bind, a);
      } else if (al_truthy(allow_data_arg) && (!al_is_null(xan_t12_fty_ref(a)))) {
        const auto bk = xan_type_kind_in(al_head(al_tail(a)), smap, dmap, tp_bind, nullptr);
        const auto ref = xan_t12_fty_ref(a);
        if (al_is_null(bk)) {
          return nullptr;
        } else {
          return xan_t12_ref_k_make(bk, al_at_c<0>(ref), al_at_c<1>(ref));
        }
      } else if (al_truthy(allow_data_arg) && al_truthy(xan_t12_closed_symset_type_p(a))) {
        return xan_t12_symset_kind(xan_t12_closed_symset_names(a));
      } else {
        return xan_type_kind_in(a, smap, dmap, tp_bind, true);
      }
    }();
    if (al_is_null(k)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_type_kind_args_in(
        al_tail(args),
        al_if(al_is_pair(flags), [&]() { return al_tail(flags); }, [&]() { return nullptr; }),
        smap,
        dmap,
        tp_bind,
        allow_data_arg,
        al_cons(k, acc)
      );
    }
  }
}

/// Map a packed vector base name to its internal semantic kind.
[[nodiscard]] AlVal xan_packed_vec_kind(auto s) {
  if (al_equal(s, "i64-vec")) {
    return al_sym("i64vec");
  } else if (al_equal(s, "i32-vec")) {
    return al_sym("i32vec");
  } else if (al_equal(s, "u8-vec")) {
    return al_sym("u8vec");
  } else if (al_equal(s, "f32-vec")) {
    return al_sym("f32vec");
  } else if (al_equal(s, "f64-vec")) {
    return al_sym("f64vec");
  } else {
    return nullptr;
  }
}

/// Normalize one effect token under the active type-parameter bindings: a bound effect parameter contributes the
/// effects it was instantiated with, an unbound one keeps its own name, and a non-effect binding fails closed.
[[nodiscard]] AlVal xan_norm_fn_eff_tok(auto c, auto tp_bind, auto acc) {
  if ((!al_is_null(tp_bind)) && al_has(tp_bind, c)) {
    const auto k = al_get(tp_bind, c);
    if (al_is_pair(k) && al_eq(al_head(k), al_sym("eff"))) {
      return al_cons(true, xan_norm_fn_eff_list(al_tail(k), acc));
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else {
    return al_cons(true, xan_insert_str_sorted(al_string_downcase(al_str(c)), acc));
  }
}

/// Fold a validated effect-token list into a canonical effect-name list, resolving bound effect parameters.
[[nodiscard]] AlVal xan_norm_fn_eff_bound_list(auto xs, auto tp_bind, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, acc);
  } else {
    const auto r = xan_norm_fn_eff_tok(al_head(xs), tp_bind, acc);
    if (al_is_null(al_head(r))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_norm_fn_eff_bound_list(al_tail(xs), tp_bind, al_tail(r));
    }
  }
}

/// Canonicalize a (fn ...) effect annotation while substituting instantiated effect parameters, returning
/// (ok . effect-names) so an effect parameter bound to a non-effect kind leaves the whole type unmodelled.
[[nodiscard]] AlVal xan_norm_fn_eff_bound(auto eff, auto tp_bind) {
  if (al_is_null(eff)) {
    return al_cons(true, nullptr);
  } else if (al_is_sym(eff)) {
    if (al_equal(al_string_downcase(al_str(eff)), "!pure")) {
      return al_cons(true, nullptr);
    } else {
      return xan_norm_fn_eff_tok(eff, tp_bind, nullptr);
    }
  } else if (al_is_pair(eff)) {
    return xan_norm_fn_eff_bound_list(eff, tp_bind, nullptr);
  } else {
    return al_cons(true, nullptr);
  }
}

/// Canonicalize a validated top-level syntactic type expression into the verifier's internal kind representation.
[[nodiscard]] AlVal xan_type_kind(auto expr, auto smap, auto dmap, auto tp_bind) {
  return xan_type_kind_in(expr, smap, dmap, tp_bind, nullptr);
}

/// Return true if a semantic kind represents any tagged vector type ('vec or (vec . elem)), excluding pvec.
[[nodiscard]] AlVal xan_vec_kind_p(auto k) {
  return (al_eq(k, al_sym("vec")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("vec"))));
}

/// Return true if a semantic kind represents any list type ('list, 'empty-list, or (list . elem)).
[[nodiscard]] AlVal xan_list_kind_p(auto k) {
  return (al_eq(k, al_sym("list")) ||
    al_eq(k, al_sym("empty-list")) ||
    (al_is_pair(k) && al_eq(al_head(k), al_sym("list"))));
}

/// Return true if a semantic kind represents a nullable (? T) type.
[[nodiscard]] AlVal xan_opt_kind_p(auto k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("opt")));
}

/// Return true if a semantic kind represents a bare or parameterized pid type ('pid or (pid . M)).
[[nodiscard]] AlVal xan_pid_kind_p(auto k) {
  return (al_eq(k, al_sym("pid")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("pid"))));
}

/// Return true if a semantic kind represents a normalized union (union k1 k2 ...) type.
[[nodiscard]] AlVal xan_union_kind_p(auto k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("union")));
}

/// Return true if any member kind in a list is 'bool or recursively contains a top-level 'bool alternative.
[[nodiscard]] AlVal xan_kind_list_has_bool_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xan_bool_or_opt_bool_p(al_head(ks)))) {
    return true;
  } else {
    return xan_kind_list_has_bool_p(al_tail(ks));
  }
}

/// True for an exact-integer semantic kind. Wave-T11 splits the two integer kinds: `int` is the fix61-bounded
/// `i64` boundary kind and `exint` is the source type `int`, an exact unbounded mathematical integer. They
/// reason identically; they differ only at a runtime boundary, where only `int` assumes or discharges fix61.
[[nodiscard]] AlVal xan_int_k_p(auto k) {
  return (al_eq(k, al_sym("int")) || al_eq(k, al_sym("exint")));
}

/// True for the numeric union kind of the source type `num`, which widens from `i64`, `int` and `f64`. No
/// arithmetic is modelled over it: a `num` operand may be a float, so every numeric op on one fails closed.
[[nodiscard]] AlVal xan_num_k_p(auto k) {
  return al_eq(k, al_sym("num"));
}

/// Return true if any member kind in a list is 'int or contains 'int as a union/nullable alternative.
[[nodiscard]] AlVal xan_kind_list_has_int_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_eq(al_head(ks), al_sym("int")) ||
    al_truthy(xan_kind_opt_or_union_has_int_p(al_head(ks)))) {
    return true;
  } else {
    return xan_kind_list_has_int_p(al_tail(ks));
  }
}

/// Return true if a nullable (? ...) or union (union ...) kind admits 'int values requiring fix61 bounds at boundaries.
[[nodiscard]] AlVal xan_kind_opt_or_union_has_int_p(auto k) {
  if (al_truthy(xan_opt_kind_p(k))) {
    return al_or(
      al_eq(al_tail(k), al_sym("int")),
      [&]() -> AlVal {
        return xan_kind_opt_or_union_has_int_p(al_tail(k));
      }
    );
  } else if (al_truthy(xan_union_kind_p(k))) {
    return xan_kind_list_has_int_p(al_tail(k));
  } else {
    return nullptr;
  }
}

/// Return true if a semantic kind represents a fixed-arity (tuple T1 ... TN) type.
[[nodiscard]] AlVal xan_tuple_kind_p(auto k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("tuple")));
}

/// Return true if a semantic kind represents a multi-value (values T1 ... TN) return type.
[[nodiscard]] AlVal xan_values_kind_p(auto k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("values")));
}

/// Return true if any semantic kind in a list is 'any or nests 'any inside a compound type.
[[nodiscard]] AlVal xan_kind_has_any_list_p(auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_truthy(xan_kind_has_any_p(al_head(ks)))) {
    return true;
  } else {
    return xan_kind_has_any_list_p(al_tail(ks));
  }
}

/// Return true if a semantic kind is 'any or nests 'any inside a container, pair, fn, opt, union, pid, tuple, values, struct, or data kind.
[[nodiscard]] AlVal xan_kind_has_any_p(auto k) {
  if (al_eq(k, al_sym("any"))) {
    return true;
  } else if (!al_is_pair(k)) {
    return nullptr;
  } else {
    const auto tag = al_head(k);
    if (al_eq(tag, al_sym("list")) ||
      al_eq(tag, al_sym("vec")) ||
      al_eq(tag, al_sym("pvec")) ||
      al_eq(tag, al_sym("opt")) ||
      al_eq(tag, al_sym("pid"))) {
      return xan_kind_has_any_p(al_tail(k));
    } else if (al_eq(tag, al_sym("tuple")) || al_eq(tag, al_sym("values")) || al_eq(tag, al_sym("union"))) {
      return xan_kind_has_any_list_p(al_tail(k));
    } else if (al_eq(tag, al_sym("map")) || al_eq(tag, al_sym("pair"))) {
      return al_or(
        xan_kind_has_any_p(al_head(al_tail(k))),
        [&]() -> AlVal {
          return xan_kind_has_any_p(al_tail(al_tail(k)));
        }
      );
    } else if (al_eq(tag, al_sym("fn"))) {
      return al_or(
        xan_kind_has_any_list_p(al_head(al_tail(k))),
        [&]() -> AlVal {
          return xan_kind_has_any_p(al_tail(al_tail(k)));
        }
      );
    } else if (al_eq(tag, al_sym("fn-eff"))) {
      return al_or(
        xan_kind_has_any_list_p(al_head(al_tail(al_tail(k)))),
        [&]() -> AlVal {
          return xan_kind_has_any_p(al_tail(al_tail(al_tail(k))));
        }
      );
    } else if (al_eq(tag, al_sym("ref"))) {
      return xan_kind_has_any_p(al_head(al_tail(k)));
    } else if (al_eq(tag, al_sym("struct")) || al_eq(tag, al_sym("data"))) {
      return xan_kind_has_any_list_p(al_tail(al_tail(k)));
    } else {
      return nullptr;
    }
  }
}

/// Pointwise strict semantic kind compatibility over two equal-length lists of kinds.
[[nodiscard]] AlVal xan_kind_list_compat_p(auto as, auto es) {
  if (al_is_null(as) && al_is_null(es)) {
    return true;
  } else if (al_is_null(as) || al_is_null(es)) {
    return nullptr;
  } else if (al_truthy(xan_kind_compat_p(al_head(as), al_head(es)))) {
    return xan_kind_list_compat_p(al_tail(as), al_tail(es));
  } else {
    return nullptr;
  }
}

/// Return true if every member kind in actual-members is compatible with expected.
[[nodiscard]] AlVal xan_kind_all_compat_p(auto actual_members, auto expected) {
  if (al_is_null(actual_members)) {
    return true;
  } else if (al_truthy(xan_kind_compat_p(al_head(actual_members), expected))) {
    return xan_kind_all_compat_p(al_tail(actual_members), expected);
  } else {
    return nullptr;
  }
}

/// Return true if actual is compatible with at least one member kind in expected-members.
[[nodiscard]] AlVal xan_kind_any_compat_p(auto actual, auto expected_members) {
  if (al_is_null(expected_members)) {
    return nullptr;
  } else if (al_truthy(xan_kind_compat_p(actual, al_head(expected_members)))) {
    return true;
  } else {
    return xan_kind_any_compat_p(actual, al_tail(expected_members));
  }
}

/// Check strict semantic kind compatibility (rejecting any/nested-any, supporting null, (? T), (or ...), (pid M), (tuple ...), (values ...), and pure->eff fn).
[[nodiscard]] AlVal xan_kind_compat_p(auto actual, auto expected) {
  if (al_truthy(xan_kind_has_any_p(expected)) || al_truthy(xan_kind_has_any_p(actual))) {
    return nullptr;
  } else if (al_equal(actual, expected)) {
    return true;
  } else if (al_eq(actual, al_sym("int")) && al_eq(expected, al_sym("exint"))) {
    return true;
  } else if (al_eq(expected, al_sym("num")) &&
    (al_truthy(xan_int_k_p(actual)) || al_eq(actual, al_sym("float")))) {
    return true;
  } else if (al_truthy(xan_t12_symset_k_p(actual)) && al_eq(expected, al_sym("sym"))) {
    return true;
  } else if (al_truthy(xan_t12_symset_k_p(actual)) && al_truthy(xan_t12_symset_k_p(expected))) {
    return xan_t12_names_subset_p(al_tail(actual), al_tail(expected));
  } else if (al_truthy(xan_union_kind_p(actual))) {
    return xan_kind_all_compat_p(al_tail(actual), expected);
  } else if (al_truthy(xan_opt_kind_p(actual)) && al_truthy(xan_union_kind_p(expected))) {
    return al_and(
      xan_kind_compat_p(al_tail(actual), expected),
      [&]() -> AlVal {
        return xan_kind_compat_p(al_sym("null"), expected);
      }
    );
  } else if (al_truthy(xan_union_kind_p(expected))) {
    return xan_kind_any_compat_p(actual, al_tail(expected));
  } else if (al_is_pair(actual) &&
    al_eq(al_head(actual), al_sym("pid")) &&
    al_is_pair(expected) &&
    al_eq(al_head(expected), al_sym("pid"))) {
    return al_and(
      xan_kind_compat_p(al_tail(actual), al_tail(expected)),
      [&]() -> AlVal {
        return xan_kind_compat_p(al_tail(expected), al_tail(actual));
      }
    );
  } else if (al_eq(actual, al_sym("empty-list")) && al_truthy(xan_list_kind_p(expected))) {
    return true;
  } else if (al_eq(actual, al_sym("null")) &&
    (al_eq(expected, al_sym("bool")) ||
      al_truthy(xan_list_kind_p(expected)) ||
      al_truthy(xan_opt_kind_p(expected)))) {
    return true;
  } else if (al_truthy(xan_opt_kind_p(expected)) && al_truthy(xan_opt_kind_p(actual))) {
    return xan_kind_compat_p(al_tail(actual), al_tail(expected));
  } else if (al_truthy(xan_opt_kind_p(expected)) && (!al_truthy(xan_opt_kind_p(actual)))) {
    return xan_kind_compat_p(actual, al_tail(expected));
  } else if (al_truthy(xan_tuple_kind_p(actual)) && al_truthy(xan_tuple_kind_p(expected))) {
    return xan_kind_list_compat_p(al_tail(actual), al_tail(expected));
  } else if (al_truthy(xan_values_kind_p(actual)) && al_truthy(xan_values_kind_p(expected))) {
    return xan_kind_list_compat_p(al_tail(actual), al_tail(expected));
  } else if (al_truthy(xan_values_kind_p(actual)) &&
    (xan_proper_list_len(al_tail(actual)) == int64_t{1})) {
    return xan_kind_compat_p(al_head(al_tail(actual)), expected);
  } else if (al_truthy(xan_values_kind_p(expected)) &&
    (xan_proper_list_len(al_tail(expected)) == int64_t{1})) {
    return xan_kind_compat_p(actual, al_head(al_tail(expected)));
  } else if (al_is_pair(actual) &&
    al_eq(al_head(actual), al_sym("fn")) &&
    al_is_pair(expected) &&
    al_eq(al_head(expected), al_sym("fn-eff"))) {
    return al_equal(al_tail(actual), al_tail(al_tail(expected)));
  } else if (al_truthy(xan_t18_container_widen_compat_p(actual, expected))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True for an unvalidated (utd . K) kind.
[[nodiscard]] AlVal xan_utd_p(auto k) {
  return (al_is_pair(k) && al_eq(al_head(k), al_sym("utd")));
}

/// Strip a top-level unvalidated wrapper, leaving validated kinds unchanged.
[[nodiscard]] AlVal xan_strip_utd(auto k) {
  if (al_truthy(xan_utd_p(k))) {
    return al_tail(k);
  } else {
    return k;
  }
}

/// Kind of a value read from an unchecked position; opaque type parameters and 'any are left unchanged.
[[nodiscard]] AlVal xan_utd_kind(auto k) {
  if (al_is_null(k) || al_eq(k, al_sym("any")) || al_truthy(xan_utd_p(k))) {
    return k;
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("tparam"))) {
    return k;
  } else {
    return al_cons(al_sym("utd"), k);
  }
}

/// True for an unvalidated int, which may hold a BigInt, a float, nil or any other value at runtime.
[[nodiscard]] AlVal xan_utd_int_p(auto k) {
  return al_and(xan_utd_p(k), [&]() -> AlVal { return xan_int_k_p(al_tail(k)); });
}

/// True for a canonical bool, literal nil, or unvalidated bool, usable only in truthiness positions.
[[nodiscard]] AlVal xan_boolish_kind_p(auto k) {
  return al_or(
    al_eq(k, al_sym("bool")),
    [&]() -> AlVal {
      return al_or(
        al_eq(k, al_sym("null")),
        [&]() -> AlVal {
          return al_and(xan_utd_p(k), [&]() -> AlVal { return al_eq(al_tail(k), al_sym("bool")); });
        }
      );
    }
  );
}

/// True for bool, (? bool), or any union/nullable containing bool, none of which are canonicalized at runtime boundaries (V-04).
[[nodiscard]] AlVal xan_bool_or_opt_bool_p(auto k) {
  if (al_eq(k, al_sym("bool"))) {
    return true;
  } else if (al_truthy(xan_opt_kind_p(k))) {
    return xan_bool_or_opt_bool_p(al_tail(k));
  } else if (al_truthy(xan_union_kind_p(k))) {
    return xan_kind_list_has_bool_p(al_tail(k));
  } else {
    return nullptr;
  }
}

/// Unwrap a 1-arg (values T) kind to T while leaving multi-value (values T1 T2 ...) and non-values kinds intact.
[[nodiscard]] AlVal xan_unwrap_single_val(auto k) {
  if (al_truthy(xan_values_kind_p(k)) && (xan_proper_list_len(al_tail(k)) == int64_t{1})) {
    return al_head(al_tail(k));
  } else {
    return k;
  }
}

/// True for a multi-value (values T1 T2 ...) kind with 2 or more slots.
[[nodiscard]] AlVal xan_multi_values_kind_p(auto k) {
  return al_and(
    xan_values_kind_p(k),
    [&]() -> AlVal {
      return (xan_proper_list_len(al_tail(k)) >= int64_t{2});
    }
  );
}

/// Pointwise runtime-guarded kind compatibility across equal-length lists of slot kinds.
[[nodiscard]] AlVal xan_kind_guard_list_compat_p(auto as, auto es, auto allow_bool) {
  if (al_is_null(as) && al_is_null(es)) {
    return true;
  } else if (al_is_null(as) || al_is_null(es)) {
    return nullptr;
  } else if (al_truthy(xan_kind_guard_compat_p(al_head(as), al_head(es), allow_bool))) {
    return xan_kind_guard_list_compat_p(al_tail(as), al_tail(es), allow_bool);
  } else {
    return nullptr;
  }
}

/// Kind compatibility at a runtime-checked boundary (call arg, ctor/updater field, result): the guard re-validates
/// the top-level shape, so (utd . K) passes where K is expected; unvalidated bool/(? bool) pass only with allow-bool,
/// and unvalidated tuples or non-bool values into (? T) fail closed to prevent V-01/V-02/V-05 laundering.
[[nodiscard]] AlVal xan_kind_guard_compat_p(auto actual, auto expected, auto allow_bool) {
  if (al_truthy(xan_kind_compat_p(actual, expected))) {
    return true;
  } else if (al_truthy(xan_values_kind_p(actual)) && al_truthy(xan_values_kind_p(expected))) {
    return xan_kind_guard_list_compat_p(al_tail(actual), al_tail(expected), allow_bool);
  } else if (al_truthy(xan_values_kind_p(actual)) &&
    (xan_proper_list_len(al_tail(actual)) == int64_t{1})) {
    return xan_kind_guard_compat_p(al_head(al_tail(actual)), expected, allow_bool);
  } else if (al_truthy(xan_values_kind_p(expected)) &&
    (xan_proper_list_len(al_tail(expected)) == int64_t{1})) {
    return xan_kind_guard_compat_p(actual, al_head(al_tail(expected)), allow_bool);
  } else if (al_truthy(xan_utd_p(actual)) && (!al_truthy(xan_utd_p(expected)))) {
    const auto inner = al_tail(actual);
    if (al_truthy(xan_t18_ref_container_kind_p(expected))) {
      return nullptr;
    } else if (al_truthy(xan_tuple_kind_p(inner))) {
      return nullptr;
    } else if (al_truthy(xan_opt_kind_p(expected))) {
      return al_and(
        allow_bool,
        [&]() -> AlVal {
          return al_and(
            xan_bool_or_opt_bool_p(expected),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  al_eq(inner, al_sym("bool")),
                  [&]() -> AlVal {
                    return xan_bool_or_opt_bool_p(inner);
                  }
                ),
                [&]() -> AlVal {
                  return xan_kind_compat_p(inner, expected);
                }
              );
            }
          );
        }
      );
    } else if (al_truthy(xan_union_kind_p(expected))) {
      return al_and(
        allow_bool,
        [&]() -> AlVal {
          return al_and(
            xan_bool_or_opt_bool_p(expected),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  al_eq(inner, al_sym("bool")),
                  [&]() -> AlVal {
                    return xan_bool_or_opt_bool_p(inner);
                  }
                ),
                [&]() -> AlVal {
                  return xan_kind_compat_p(inner, expected);
                }
              );
            }
          );
        }
      );
    } else {
      return al_and(
        al_or(allow_bool, [&]() -> AlVal { return (!(al_eq(inner, al_sym("bool")))); }),
        [&]() -> AlVal {
          return xan_kind_compat_p(inner, expected);
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Reject a reserved or already-declared struct/data/type name (case-insensitively), then validate its type parameters.
// local
[[nodiscard]] AlVal xan_check_type_decl(auto tn, auto tps, auto tlow, auto tmap, auto seen_low, auto ctx) {
  if (al_truthy(xan_sym_bang_p(tn)) ||
    al_truthy(xan_has_slash_p(al_str(tn))) ||
    al_truthy(xan_reserved_op_p(tn)) ||
    al_truthy(xan_decl_reserved_type_name_p(tlow))) {
    return al_cons(nullptr, al_cat("Cannot redefine reserved type/op '", al_str(tn), "'"));
  } else if (al_has(tmap, tn) || al_has(seen_low, tlow)) {
    return al_cons(nullptr, al_cat("Duplicate type declaration '", al_str(tn), "'"));
  } else {
    return xan_validate_tparams(tps, ctx);
  }
}

/// First pass: collect type arities (tmap: sym -> arity) and raw type aliases (amap: sym -> (vec tparams target)),
/// rejecting case-insensitive duplicate type names across struct, data, and type declarations.
[[nodiscard]] AlVal xan_collect_type_arities(auto forms, auto tmap, auto amap, auto anames, auto seen_low) {
  if (al_is_null(forms)) {
    return al_cons(true, std::vector<AlVal>{tmap, amap, al_reverse(anames)});
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_truthy(xan_proper_list_p(f)) && al_is_sym(al_head(f))) {
      const auto hd = al_head(f);
      if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct")) || al_eq(hd, al_sym("data"))) {
        if (xan_proper_list_len(f) < int64_t{2}) {
          return al_cons(nullptr, al_cat("Malformed ", al_str(hd), " declaration"));
        } else {
          const auto hdr = xan_parse_type_header(al_head(al_tail(f)));
          if (al_is_null(hdr)) {
            return xan_err_cat("Malformed header in ", al_str(hd));
          } else {
            const auto tn = al_head(hdr);
            const auto tps = al_tail(hdr);
            const auto tlow = al_string_downcase(al_str(tn));
            return xan_let_ok(
              (_tc(xan_check_type_decl(tn, tps, tlow, tmap, seen_low, al_cat(al_str(hd), " ", al_str(tn)))))(),
              xan_collect_type_arities(
                al_tail(forms),
                al_put(tmap, tn, al_if(al_eq(hd, al_sym("data")), [&]() { return xan_tmap_entry_data(tps); }, [&]() { return xan_tmap_entry(tps); })),
                amap,
                anames,
                al_put(seen_low, tlow, true)
              )
            );
          }
        }
      } else if (al_eq(hd, al_sym("type"))) {
        if (!(xan_proper_list_len(f) == int64_t{3})) {
          return al_cons(nullptr, "Malformed type alias declaration");
        } else {
          const auto hdr = xan_parse_type_header(al_head(al_tail(f)));
          if (al_is_null(hdr)) {
            return al_cons(nullptr, "Malformed header in type alias");
          } else {
            const auto tn = al_head(hdr);
            const auto tps = al_tail(hdr);
            const auto tlow = al_string_downcase(al_str(tn));
            return xan_let_ok(
              (_tc(xan_check_type_decl(tn, tps, tlow, tmap, seen_low, al_cat("type ", al_str(tn)))))(),
              xan_collect_type_arities(
                al_tail(forms),
                al_put(tmap, tn, xan_tmap_entry(tps)),
                al_put(amap, tn, std::vector<AlVal>{tps, al_nth(int64_t{2}, f)}),
                al_cons(tn, anames),
                al_put(seen_low, tlow, true)
              )
            );
          }
        }
      } else {
        return xan_collect_type_arities(al_tail(forms), tmap, amap, anames, seen_low);
      }
    } else {
      return xan_collect_type_arities(al_tail(forms), tmap, amap, anames, seen_low);
    }
  }
}

/// Tail-recursively count AST nodes in a type expression up to a cap to prevent exponential alias blowup.
[[nodiscard]] AlVal xan_type_node_count_loop(auto stk, auto cnt, auto cap) {
  if (cnt > cap) {
    return cnt;
  } else if (al_is_null(stk)) {
    return cnt;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(e)) {
      return xan_type_node_count_loop(
        al_cons(al_head(e), al_cons(al_tail(e), rem)),
        al_fx_add(cnt, int64_t{1}),
        cap
      );
    } else {
      return xan_type_node_count_loop(rem, al_fx_add(cnt, int64_t{1}), cap);
    }
  }
}

/// Return true if a type expression stays within the 2048-node expansion size bound.
[[nodiscard]] AlVal xan_type_size_ok_p(auto ty) {
  return (xan_type_node_count_loop(al_list(ty), int64_t{0}, int64_t{2048}) <= int64_t{2048});
}

/// Substitute formal type parameters across a list of type expressions.
[[nodiscard]] AlVal xan_subst_type_list(auto xs, auto subst, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xan_subst_type_list(
      al_tail(xs),
      subst,
      al_cons(xan_subst_type(al_head(xs), subst), acc)
    );
  }
}

/// Substitute effect parameters inside a (fn ... eff) annotation, splicing a capability list and dropping a pure
/// argument (`()` or `!pure`), so instantiating an effect-parameterized alias rewrites !e to its actual effects.
[[nodiscard]] AlVal xan_subst_eff_list(auto xs, auto subst, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto e = al_head(xs);
    const auto r = al_if(al_is_sym(e), [&]() { return al_map_get_or(subst, e, e); }, [&]() { return e; });
    if (al_is_null(r) || (al_is_sym(r) && al_equal(al_string_downcase(al_str(r)), "!pure"))) {
      return xan_subst_eff_list(al_tail(xs), subst, acc);
    } else if (al_is_pair(r) && al_truthy(xan_proper_list_p(r))) {
      return xan_subst_eff_list(al_tail(xs), subst, xan_rev_append(r, acc));
    } else {
      return xan_subst_eff_list(al_tail(xs), subst, al_cons(r, acc));
    }
  }
}

/// Substitute effect parameters in a function type's effect annotation (a bare token or a capability list).
[[nodiscard]] AlVal xan_subst_eff(auto eff, auto subst) {
  if (al_is_null(eff)) {
    return nullptr;
  } else if (al_is_sym(eff)) {
    return al_map_get_or(subst, eff, eff);
  } else if (al_is_pair(eff) && al_truthy(xan_proper_list_p(eff))) {
    return xan_subst_eff_list(eff, subst, nullptr);
  } else {
    return eff;
  }
}

/// Capture-avoiding substitution of type parameter bindings into a normalized alias target expression.
[[nodiscard]] AlVal xan_subst_type(auto ty, auto subst) {
  if (al_is_sym(ty)) {
    return al_map_get_or(subst, ty, ty);
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto hs = al_string_downcase(al_str(hd));
    const auto n = xan_proper_list_len(ty);
    if (al_eq(hd, al_sym("quote"))) {
      return ty;
    } else if (al_eq(hd, al_sym("__xan_nom")) || al_equal(hs, "struct")) {
      return ty;
    } else if (al_truthy(xan_sym_bang_p(hd)) &&
      (!(al_equal(hs, "!vec"))) &&
      (!(al_equal(hs, "!map"))) &&
      (!al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(hd))))) {
      return xan_subst_eff(ty, subst);
    } else if (al_equal(hs, "?") && (n == int64_t{2})) {
      return xan_collapse_opt_type(xan_subst_type(al_head(al_tail(ty)), subst));
    } else if (al_equal(hs, "or") && (n >= int64_t{3})) {
      const auto sargs = xan_subst_type_list(al_tail(ty), subst, nullptr);
      const auto nr = xan_normalize_or_type(sargs);
      if (al_truthy(al_head(nr))) {
        return al_tail(nr);
      } else {
        return al_cons(al_sym("or"), sargs);
      }
    } else if (al_equal(hs, "fn") &&
      ((n == int64_t{3}) || (n == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(ty))))) {
      const auto ps = xan_subst_type_list(al_head(al_tail(ty)), subst, nullptr);
      const auto rt = xan_subst_type(al_nth(int64_t{2}, ty), subst);
      if (n == int64_t{4}) {
        return al_list(al_sym("fn"), ps, rt, xan_subst_eff(al_nth(int64_t{3}, ty), subst));
      } else {
        return al_list(al_sym("fn"), ps, rt);
      }
    } else {
      return al_cons(hd, xan_subst_type_list(al_tail(ty), subst, nullptr));
    }
  } else {
    return ty;
  }
}

/// Normalize a list of type argument expressions against the alias DAG during cycle detection.
[[nodiscard]] AlVal xan_norm_type_expr_list(auto xs, auto tmap, auto amap, auto tp_set, auto visiting, auto norm_map, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_cons(al_reverse(acc), norm_map));
  } else {
    return xan_let_ok(
      (r(xan_norm_type_expr(al_head(xs), tmap, amap, tp_set, visiting, norm_map)))(),
      xan_norm_type_expr_list(
        al_tail(xs),
        tmap,
        amap,
        tp_set,
        visiting,
        al_tail(r),
        al_cons(al_head(r), acc)
      )
    );
  }
}

/// Expand a nullary use of a normalized alias record (vec tparams target), rejecting a missing type argument list.
// local
[[nodiscard]] AlVal xan_alias_nullary(auto an, auto narec) {
  const auto atps = al_at_c<0>(narec);
  if (!al_is_null(atps)) {
    return al_cons(nullptr, al_cat("Type alias '", al_str(an), "' expects ", al_str(xan_proper_list_len(atps)), " type argument(s)"));
  } else {
    return al_cons(true, al_at_c<1>(narec));
  }
}

/// Instantiate a normalized parameterized alias record with expanded arguments, enforcing arity and the size cap.
// local
[[nodiscard]] AlVal xan_alias_instantiate(auto an, auto narec, auto exp_args) {
  const auto atps = al_at_c<0>(narec);
  if (!(xan_proper_list_len(exp_args) == xan_proper_list_len(atps))) {
    return al_cons(nullptr, al_cat("Type alias '", al_str(an), "' arity mismatch"));
  } else {
    const auto inst = xan_subst_type(al_at_c<1>(narec), xan_bind_tparams(atps, exp_args, AlMap{}));
    if (!al_truthy(xan_type_size_ok_p(inst))) {
      return al_cons(nullptr, al_cat("Type alias expansion size limit exceeded for '", al_str(an), "'"));
    } else {
      return al_cons(true, inst);
    }
  }
}

/// Unwrap a (__xan_nom T) nominal marker to T so (struct T) names the struct itself; other types pass through.
// local
[[nodiscard]] AlVal xan_strip_nom(auto ty) {
  if (al_is_pair(ty) &&
    (xan_proper_list_len(ty) == int64_t{2}) &&
    al_eq(al_head(ty), al_sym("__xan_nom"))) {
    return al_head(al_tail(ty));
  } else {
    return ty;
  }
}

/// Expand all type alias references within a type expression while detecting alias cycles via DFS,
/// wrapping 0-arity nominal struct/data references in (__xan_nom S) so outer type parameters never capture them.
[[nodiscard]] AlVal xan_norm_type_expr(auto ty, auto tmap, auto amap, auto tp_set, auto visiting, auto norm_map) {
  if (al_is_sym(ty)) {
    if ((!al_is_null(tp_set)) && al_has(tp_set, ty)) {
      return al_cons(true, al_cons(ty, norm_map));
    } else if (al_has(amap, ty)) {
      return xan_let_ok(
        (nm1(xan_norm_one_alias(ty, tmap, amap, visiting, norm_map)))(anorm(xan_alias_nullary(ty, al_get(nm1, ty)))),
        al_cons(true, al_cons(anorm, nm1))
      );
    } else if ((!al_is_null(tmap)) && al_has(tmap, ty) && (xan_tmap_arity(tmap, ty) == int64_t{0})) {
      return al_cons(true, al_cons(al_list(al_sym("__xan_nom"), ty), norm_map));
    } else {
      return al_cons(true, al_cons(ty, norm_map));
    }
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto hs = al_string_downcase(al_str(hd));
    const auto args = al_tail(ty);
    const auto n = xan_proper_list_len(ty);
    if (al_eq(hd, al_sym("quote"))) {
      return al_cons(true, al_cons(ty, norm_map));
    } else if (al_equal(hs, "?") && (n == int64_t{2})) {
      return xan_let_ok(
        (ir(xan_norm_type_expr(al_head(args), tmap, amap, tp_set, visiting, norm_map)))(),
        al_cons(true, al_cons(xan_collapse_opt_type(al_head(ir)), al_tail(ir)))
      );
    } else if (al_equal(hs, "or") && (n >= int64_t{3})) {
      return xan_let_ok(
        (ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, norm_map, nullptr)))(nr(xan_normalize_or_type(al_head(ar)))),
        al_cons(true, al_cons(nr, al_tail(ar)))
      );
    } else if (al_equal(hs, "fn") &&
      ((n == int64_t{3}) || (n == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_head(args)))) {
      return xan_let_ok(
        (pr(xan_norm_type_expr_list(al_head(args), tmap, amap, tp_set, visiting, norm_map, nullptr)))(rr(xan_norm_type_expr(al_head(al_tail(args)), tmap, amap, tp_set, visiting, al_tail(pr)))),
        al_cons(true, al_cons(al_if((n == int64_t{4}), [&]() { return al_list(al_sym("fn"), al_head(pr), al_head(rr), al_nth(int64_t{3}, ty)); }, [&]() { return al_list(al_sym("fn"), al_head(pr), al_head(rr)); }), al_tail(rr)))
      );
    } else if (al_equal(hs, "struct") && (n == int64_t{2}) && al_is_sym(al_head(args))) {
      return xan_let_ok(
        (sr(xan_norm_type_expr(al_head(args), tmap, amap, nullptr, visiting, norm_map)))(),
        al_cons(true, al_cons(al_list(al_sym("struct"), xan_strip_nom(al_head(sr))), al_tail(sr)))
      );
    } else if (al_has(amap, hd)) {
      return xan_let_ok(
        (nm1(xan_norm_one_alias(hd, tmap, amap, visiting, norm_map)))(ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, nm1, nullptr)), inst(xan_alias_instantiate(hd, al_get(al_tail(ar), hd), al_head(ar)))),
        al_cons(true, al_cons(inst, al_tail(ar)))
      );
    } else {
      return xan_let_ok(
        (ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, norm_map, nullptr)))(),
        al_cons(true, al_cons(al_cons(hd, al_head(ar)), al_tail(ar)))
      );
    }
  } else {
    return al_cons(true, al_cons(ty, norm_map));
  }
}

/// Normalize one type alias via memoized DFS, rejecting direct, mutual, parameterized, and nested cycles.
[[nodiscard]] AlVal xan_norm_one_alias(auto an, auto tmap, auto amap, auto visiting, auto norm_map) {
  if (al_has(visiting, an)) {
    return al_cons(nullptr, al_cat("Cyclic type alias involving '", al_str(an), "'"));
  } else if (al_has(norm_map, an)) {
    return al_cons(true, norm_map);
  } else {
    const auto arec = al_get(amap, an);
    const auto tps = al_at_c<0>(arec);
    const auto target = al_at_c<1>(arec);
    const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
    return xan_let_ok(
      (er(xan_norm_type_expr(target, tmap, amap, tp_set, al_put(visiting, an, true), norm_map)))(),
      [&]() -> AlVal {
        const auto ntgt = al_head(er);
        const auto nm1 = al_tail(er);
        if (!al_truthy(xan_type_size_ok_p(ntgt))) {
          return al_cons(nullptr, al_cat("Type alias expansion size limit exceeded for '", al_str(an), "'"));
        } else if (!(al_truthy(xan_type_expr_expanded_p(ntgt, tmap, tp_set, tp_set, true)))) {
          return al_cons(nullptr, al_cat("Invalid expanded target type in type alias '", al_str(an), "': ", al_str(ntgt)));
        } else {
          return al_cons(true, al_put(nm1, an, std::vector<AlVal>{tps, ntgt}));
        }
      }()
    );
  }
}

/// Verify syntactic well-formedness and arity of every declared type alias target before DAG normalization.
[[nodiscard]] AlVal xan_check_alias_targets(auto anames, auto tmap, auto amap) {
  if (al_is_null(anames)) {
    return al_cons(true, nullptr);
  } else {
    const auto an = al_head(anames);
    const auto arec = al_get(amap, an);
    const auto tps = al_at_c<0>(arec);
    const auto target = al_at_c<1>(arec);
    const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
    if (!(al_truthy(xan_type_expr_p(target, tmap, tp_set, tp_set, true)))) {
      return al_cons(nullptr, al_cat("Invalid target type in type alias '", al_str(an), "': ", al_str(target)));
    } else {
      return xan_check_alias_targets(al_tail(anames), tmap, amap);
    }
  }
}

/// Normalize all declared type aliases into an alias-free DAG map, rejecting any cycle.
[[nodiscard]] AlVal xan_norm_all_aliases(auto anames, auto tmap, auto amap, auto norm_map) {
  if (al_is_null(anames)) {
    return al_cons(true, norm_map);
  } else {
    return xan_let_ok(
      (nm1(xan_norm_one_alias(al_head(anames), tmap, amap, AlMap{}, norm_map)))(),
      xan_norm_all_aliases(al_tail(anames), tmap, amap, nm1)
    );
  }
}

/// Validate all type alias targets, reject all cycles, and return the normalized alias-expansion map.
[[nodiscard]] AlVal xan_validate_and_norm_aliases(auto anames, auto tmap, auto amap) {
  if (al_is_null(anames)) {
    return al_cons(true, AlMap{});
  } else {
    return xan_let_ok(
      (_chk(xan_check_alias_targets(anames, tmap, amap)))(),
      xan_norm_all_aliases(anames, tmap, amap, AlMap{})
    );
  }
}

/// Expand normalized type aliases across a list of type expressions.
[[nodiscard]] AlVal xan_expand_type_list(auto xs, auto norm_amap, auto tp_set, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (r(xan_expand_type(al_head(xs), norm_amap, tp_set)))(),
      xan_expand_type_list(al_tail(xs), norm_amap, tp_set, al_cons(r, acc))
    );
  }
}

/// Expand all normalized type aliases in a type expression with capture-avoiding substitution and size cap.
[[nodiscard]] AlVal xan_expand_type(auto ty, auto norm_amap, auto tp_set) {
  if (al_is_sym(ty)) {
    if ((!al_is_null(tp_set)) && al_has(tp_set, ty)) {
      return al_cons(true, ty);
    } else if (al_has(norm_amap, ty)) {
      return xan_alias_nullary(ty, al_get(norm_amap, ty));
    } else {
      return al_cons(true, ty);
    }
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto hs = al_string_downcase(al_str(hd));
    const auto args = al_tail(ty);
    const auto n = xan_proper_list_len(ty);
    if (al_eq(hd, al_sym("__xan_nom"))) {
      return al_cons(true, ty);
    } else if (al_eq(hd, al_sym("quote"))) {
      return al_cons(true, ty);
    } else if (al_equal(hs, "?") && (n == int64_t{2})) {
      return xan_let_ok(
        (ir(xan_expand_type(al_head(args), norm_amap, tp_set)))(),
        al_cons(true, xan_collapse_opt_type(ir))
      );
    } else if (al_equal(hs, "or") && (n >= int64_t{3})) {
      return xan_let_ok(
        (eargs(xan_expand_type_list(args, norm_amap, tp_set, nullptr)))(nr(xan_normalize_or_type(eargs))),
        al_cons(true, nr)
      );
    } else if (al_equal(hs, "fn") &&
      ((n == int64_t{3}) || (n == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_head(args)))) {
      return xan_let_ok(
        (pr(xan_expand_type_list(al_head(args), norm_amap, tp_set, nullptr)))(rr(xan_expand_type(al_head(al_tail(args)), norm_amap, tp_set))),
        al_cons(true, al_if((n == int64_t{4}), [&]() { return al_list(al_sym("fn"), pr, rr, al_nth(int64_t{3}, ty)); }, [&]() { return al_list(al_sym("fn"), pr, rr); }))
      );
    } else if (al_equal(hs, "struct") && (n == int64_t{2}) && al_is_sym(al_head(args))) {
      return xan_let_ok(
        (sr(xan_expand_type(al_head(args), norm_amap, nullptr)))(),
        al_cons(true, al_list(al_sym("struct"), xan_strip_nom(sr)))
      );
    } else if (al_has(norm_amap, hd)) {
      return xan_let_ok(
        (exp_args(xan_expand_type_list(args, norm_amap, tp_set, nullptr)))(),
        xan_alias_instantiate(hd, al_get(norm_amap, hd), exp_args)
      );
    } else {
      return xan_let_ok(
        (exp_args(xan_expand_type_list(args, norm_amap, tp_set, nullptr)))(),
        al_cons(true, al_cons(hd, exp_args))
      );
    }
  } else {
    return al_cons(true, ty);
  }
}

/// Return true if a type expression is a length-indexed vector form such as (i64-vec N), (!u8-vec N) or (vec T N).
/// The index is today's literal or, since Wave-T12, a length VARIABLE bound by the enclosing generic header.
[[nodiscard]] AlVal xan_tylen_indexed_p(auto ty, auto tp_set) {
  return al_and(
    al_is_pair(ty),
    [&]() -> AlVal {
      return al_and(
        xan_proper_list_p(ty),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(ty)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto bs = xan_unbang_type_str(al_head(ty));
                const auto n = xan_proper_list_len(al_tail(ty));
                return al_or(
                  al_and(
                    al_equal(bs, "vec"),
                    [&]() -> AlVal {
                      return al_and(
                        (n == int64_t{2}),
                        [&]() -> AlVal {
                          return xan_t12_tylen_slot_p(al_nth(int64_t{2}, ty), tp_set);
                        }
                      );
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xan_packed_vec_base_p(bs),
                      [&]() -> AlVal {
                        return al_and(
                          (n == int64_t{1}),
                          [&]() -> AlVal {
                            return xan_t12_tylen_slot_p(al_head(al_tail(ty)), tp_set);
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
  );
}

/// Walk every cons cell of a type expression looking for a length index the verifier would not discharge.
[[nodiscard]] AlVal xan_tylen_free_loop(auto stk, auto tp_set) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xan_tylen_free_loop(rem, tp_set);
    } else if (al_eq(al_head(e), al_sym("__xan_ref")) && al_is_pair(al_tail(e))) {
      return xan_tylen_free_loop(al_cons(al_head(al_tail(e)), rem), tp_set);
    } else if (al_truthy(xan_tylen_indexed_p(e, tp_set))) {
      return nullptr;
    } else {
      return xan_tylen_free_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), tp_set);
    }
  }
}

/// Recognize a length index whose base carries no modelled length builtin, which today is exactly the float-lane
/// packed vectors (`(f64-vec N)`, `(f32-vec N)`, and their `!`-unique spellings). The verifier models no float lanes,
/// so such an index can never become a checked obligation and must fail closed instead of passing vacuously.
/// A SYMBOLIC index on a float lane is a well-formed annotation that simply contributes nothing (Wave-T12 #5),
/// so only a LITERAL index on an unmodelled lane keeps today's hard rejection and its exact message.
[[nodiscard]] AlVal xan_tylen_unmodelled_p(auto ty, auto tp_set) {
  return al_and(
    xan_tylen_indexed_p(ty, tp_set),
    [&]() -> AlVal {
      return al_and(
        xan_t12_tylen_literal_index_p(ty),
        [&]() -> AlVal {
          return al_is_null(xan_tylen_len_op(xan_unbang_type_str(al_head(ty))));
        }
      );
    }
  );
}

/// Walk every cons cell of a type expression looking for a length index on unmodelled float lanes, so the rejection
/// names its real cause instead of the generic unchecked-index message.
[[nodiscard]] AlVal xan_tylen_unmodelled_loop(auto stk, auto tp_set) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xan_tylen_unmodelled_loop(rem, tp_set);
    } else if (al_eq(al_head(e), al_sym("__xan_ref")) && al_is_pair(al_tail(e))) {
      return xan_tylen_unmodelled_loop(al_cons(al_head(al_tail(e)), rem), tp_set);
    } else if (al_truthy(xan_tylen_unmodelled_p(e, tp_set))) {
      return true;
    } else {
      return xan_tylen_unmodelled_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)), tp_set);
    }
  }
}

/// True when a type expression nowhere carries a length index the verifier cannot model.
[[nodiscard]] AlVal xan_tylen_modelled_ok_p(auto ty, auto tp_set) {
  return al_is_null(xan_tylen_unmodelled_loop(al_list(ty), tp_set));
}

/// Enforce that a length index appears only where the verifier turns it into a checked obligation: the top level of
/// a parameter type (implicit requires) or of a def return type (implicit ensures), and only on a base whose length
/// the verifier models. Everywhere else it fails closed, so no field, variant, binder, nested annotation or
/// unmodelled float lane can assert a length nothing proves. In an effectful signature the index is inert:
/// effectful bodies raise no VCs and pure code cannot call them, so nothing assumes it.
[[nodiscard]] AlVal xan_tylen_pos_ok_p(auto ty, auto allow_top, auto tp_set) {
  if (al_truthy(allow_top) &&
    al_truthy(xan_tylen_indexed_p(ty, tp_set)) &&
    (!(al_truthy(xan_tylen_unmodelled_p(ty, tp_set))))) {
    return xan_tylen_free_loop(al_list(al_tail(ty)), tp_set);
  } else {
    return xan_tylen_free_loop(al_list(ty), tp_set);
  }
}

/// Admit an expanded type only if every length index is on a modelled base and sits where the caller discharges it.
// local
[[nodiscard]] AlVal xan_check_tylen_exp(auto exp_, auto ctx, auto allow_len, auto tp_set) {
  if (!(al_truthy(xan_tylen_modelled_ok_p(exp_, tp_set)))) {
    return al_cons(nullptr, al_cat("Unmodelled float-lane length index in ", ctx, ": ", al_str(exp_)));
  } else if (!(al_truthy(xan_tylen_pos_ok_p(exp_, allow_len, tp_set)))) {
    return al_cons(nullptr, al_cat("Unchecked vector length index in ", ctx, ": ", al_str(exp_)));
  } else {
    return al_cons(true, exp_);
  }
}

/// Validate a raw value-position type expression (forbidding top-level (values ...)), expand aliases, and re-validate,
/// admitting a top-level length index only where the caller discharges it.
[[nodiscard]] AlVal xan_resolve_type_expr_in(auto ty, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto allow_len) {
  if (!(al_truthy(xan_type_expr_p(ty, tmap, tp_set, ep_set, nullptr)))) {
    const auto diag = xan_t21c_diagnose_bad_vec_len(ty, tp_set);
    return al_cons(nullptr, al_if((!al_is_null(diag)), [&]() { return diag; }, [&]() { return al_cat("Invalid type in ", ctx, ": ", al_str(ty)); }));
  } else {
    return xan_let_ok(
      (_rf(xan_t12_check_refine_pos_in(ty, tmap, norm_amap, tp_set, ctx, allow_len)))(exp_(xan_t12_expand_type(ty, tmap, norm_amap, tp_set, allow_len))),
      al_if((!(al_truthy(xan_type_expr_expanded_p(exp_, tmap, tp_set, ep_set, nullptr)))), [&]() { return al_cons(nullptr, al_cat("Invalid expanded type in ", ctx, ": ", al_str(exp_))); }, [&]() { return xan_check_tylen_exp(exp_, ctx, allow_len, tp_set); })
    );
  }
}

/// Validate a value-position type expression, rejecting every length index because nothing discharges it here.
[[nodiscard]] AlVal xan_resolve_type_expr(auto ty, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx) {
  return xan_resolve_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, nullptr);
}

/// Validate a function parameter type, where a top-level length index becomes an implicit requires.
[[nodiscard]] AlVal xan_resolve_param_type_expr(auto ty, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx) {
  return xan_resolve_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, true);
}

/// Validate a raw return-position type expression (permitting top-level (values ...)), expand aliases, and re-validate,
/// admitting a top-level length index only where the caller discharges it.
[[nodiscard]] AlVal xan_resolve_ret_type_expr_in(auto ty, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto allow_len) {
  if (!(al_truthy(xan_type_expr_p(ty, tmap, tp_set, ep_set, true)))) {
    const auto diag = xan_t21c_diagnose_bad_vec_len(ty, tp_set);
    return al_cons(nullptr, al_if((!al_is_null(diag)), [&]() { return diag; }, [&]() { return al_cat("Invalid return type in ", ctx, ": ", al_str(ty)); }));
  } else {
    return xan_let_ok(
      (_rf(xan_t12_check_refine_pos_in(ty, tmap, norm_amap, tp_set, ctx, allow_len)))(exp_(xan_t12_expand_type(ty, tmap, norm_amap, tp_set, allow_len))),
      al_if((!(al_truthy(xan_type_expr_expanded_p(exp_, tmap, tp_set, ep_set, true)))), [&]() { return al_cons(nullptr, al_cat("Invalid expanded return type in ", ctx, ": ", al_str(exp_))); }, [&]() { return xan_check_tylen_exp(exp_, ctx, allow_len, tp_set); })
    );
  }
}

/// Validate a return-position type expression, rejecting every length index because nothing discharges it here.
[[nodiscard]] AlVal xan_resolve_ret_type_expr(auto ty, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx) {
  return xan_resolve_ret_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, nullptr);
}

/// Validate a def/defun return type, where a top-level length index becomes an implicit ensures on result.
[[nodiscard]] AlVal xan_resolve_def_ret_type_expr(auto ty, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx) {
  return xan_resolve_ret_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, true);
}

/// Verify that a list of binder/parameter/type-param symbols contains only valid, non-duplicate identifiers.
[[nodiscard]] AlVal xan_check_unique_syms(auto syms, auto seen, auto ctx) {
  if (al_is_null(syms)) {
    return al_cons(true, nullptr);
  } else {
    const auto s = al_head(syms);
    if ((!al_is_sym(s)) || al_is_null(s) || al_eq(s, true)) {
      return al_cons(nullptr, al_cat("Invalid binder in ", ctx, ": ", al_str(s)));
    } else if (al_has(seen, s)) {
      return al_cons(nullptr, al_cat("Duplicate binder '", al_str(s), "' in ", ctx));
    } else {
      return xan_check_unique_syms(al_tail(syms), al_put(seen, s, true), ctx);
    }
  }
}

/// Parse and validate (name type) field specifications for a struct or ADT variant, expanding type aliases.
[[nodiscard]] AlVal xan_parse_field_specs(auto fs, auto tmap, auto norm_amap, auto tp_set, auto ctx, auto seen, auto acc) {
  if (al_is_null(fs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(fs);
    if (!(al_is_pair(f) &&
      (xan_proper_list_len(f) == int64_t{2}) &&
      al_truthy(xan_name_sym_p(al_head(f))))) {
      return xan_err_cat("Malformed field spec in ", ctx);
    } else {
      const auto fnm = al_head(f);
      const auto fty = al_head(al_tail(f));
      if (al_has(seen, fnm)) {
        return al_cons(nullptr, al_cat("Duplicate field '", al_str(fnm), "' in ", ctx));
      } else {
        return xan_let_ok(
          (ef(xan_t12_resolve_field_type(fty, tmap, norm_amap, tp_set, ctx)))(),
          xan_parse_field_specs(
            al_tail(fs),
            tmap,
            norm_amap,
            tp_set,
            ctx,
            al_put(seen, fnm, true),
            al_cons(al_cons(fnm, ef), acc)
          )
        );
      }
    }
  }
}

/// Parse ADT variant declarations, checking uniqueness, builtin shadowing, and alias-expanded field types.
[[nodiscard]] AlVal xan_parse_data_variants(auto dname, auto vs, auto tmap, auto norm_amap, auto tp_set, auto vmap, auto acc) {
  if (al_is_null(vs)) {
    return al_cons(true, al_cons(al_reverse(acc), vmap));
  } else {
    const auto v = al_head(vs);
    if (al_truthy(xan_name_sym_p(v))) {
      if (al_truthy(xan_reserved_op_p(v))) {
        return al_cons(nullptr, al_cat("Data variant cannot shadow builtin '", al_str(v), "'"));
      } else if (al_has(vmap, v)) {
        return al_cons(nullptr, al_cat("Duplicate data variant '", al_str(v), "'"));
      } else {
        const auto vrec = std::vector<AlVal>{dname, v, nullptr};
        return xan_parse_data_variants(
          dname,
          al_tail(vs),
          tmap,
          norm_amap,
          tp_set,
          al_put(vmap, v, vrec),
          al_cons(al_cons(v, nullptr), acc)
        );
      }
    } else if (al_is_pair(v) &&
      al_truthy(xan_proper_list_p(v)) &&
      al_is_sym(al_head(v)) &&
      (!al_is_null(al_head(v))) &&
      (!(al_eq(al_head(v), true)))) {
      const auto vn = al_head(v);
      if (al_truthy(xan_reserved_op_p(vn))) {
        return al_cons(nullptr, al_cat("Data variant cannot shadow builtin '", al_str(vn), "'"));
      } else if (al_has(vmap, vn)) {
        return al_cons(nullptr, al_cat("Duplicate data variant '", al_str(vn), "'"));
      } else {
        return xan_let_ok(
          (fr(
            xan_parse_field_specs(
              al_tail(v),
              tmap,
              norm_amap,
              tp_set,
              al_cat("variant ", al_str(vn)),
              AlMap{},
              nullptr
            )
          ))(),
          [&]() -> AlVal {
            const auto vrec = std::vector<AlVal>{dname, vn, fr};
            return xan_parse_data_variants(
              dname,
              al_tail(vs),
              tmap,
              norm_amap,
              tp_set,
              al_put(vmap, vn, vrec),
              al_cons(al_cons(vn, fr), acc)
            );
          }()
        );
      }
    } else {
      return xan_err_cat("Malformed variant in data ", al_str(dname));
    }
  }
}

/// Detect cyclic struct definitions (struct A -> struct B -> struct A), respecting bound type parameters and __xan_nom refs.
[[nodiscard]] AlVal xan_type_struct_refs(auto ty, auto smap, auto tp_set, auto acc) {
  if (al_is_sym(ty)) {
    if ((al_is_null(tp_set) || (!(al_has(tp_set, ty)))) && al_has(smap, ty)) {
      return al_cons(ty, acc);
    } else {
      return acc;
    }
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty))) {
    const auto hd = al_head(ty);
    if (al_eq(hd, al_sym("__xan_ref"))) {
      return xan_type_struct_refs(xan_t12_fty_base(ty), smap, tp_set, acc);
    } else if (al_is_sym(hd) &&
      (al_eq(hd, al_sym("__xan_nom")) || al_equal(al_string_downcase(al_str(hd)), "struct"))) {
      return xan_type_struct_refs_list(al_tail(ty), smap, nullptr, acc);
    } else if (al_is_sym(hd) &&
      al_equal(al_string_downcase(al_str(hd)), "fn") &&
      ((xan_proper_list_len(ty) == int64_t{3}) || (xan_proper_list_len(ty) == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_head(al_tail(ty))))) {
      return xan_type_struct_refs(
        al_nth(int64_t{2}, ty),
        smap,
        tp_set,
        xan_type_struct_refs_list(al_head(al_tail(ty)), smap, tp_set, acc)
      );
    } else {
      const auto acc1 = al_if((al_is_sym(hd) && al_has(smap, hd)), [&]() { return al_cons(hd, acc); }, [&]() { return acc; });
      return xan_type_struct_refs_list(al_tail(ty), smap, tp_set, acc1);
    }
  } else {
    return acc;
  }
}

/// Collect struct names referenced across a list of type expressions for cycle detection.
[[nodiscard]] AlVal xan_type_struct_refs_list(auto xs, auto smap, auto tp_set, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xan_type_struct_refs_list(
      al_tail(xs),
      smap,
      tp_set,
      xan_type_struct_refs(al_head(xs), smap, tp_set, acc)
    );
  }
}

/// Collect all struct names referenced in a struct's field types.
[[nodiscard]] AlVal xan_struct_fields_refs(auto fields, auto smap, auto tp_set, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    return xan_struct_fields_refs(
      al_tail(fields),
      smap,
      tp_set,
      xan_type_struct_refs(al_tail(al_head(fields)), smap, tp_set, acc)
    );
  }
}

/// DFS cycle detector rejecting mutually recursive or self-referential struct definitions.
[[nodiscard]] AlVal xan_check_struct_cycle_dfs(auto sn, auto smap, auto visiting, auto visited) {
  if (al_has(visiting, sn)) {
    return al_cons(nullptr, al_cat("Cyclic struct definition involving '", al_str(sn), "'"));
  } else if (al_has(visited, sn)) {
    return al_cons(true, visited);
  } else {
    const auto srec = al_get(smap, sn);
    const auto tp_set = xan_mod_bind_syms(al_at_c<0>(srec), AlMap{});
    const auto refs = xan_struct_fields_refs(al_at_c<1>(srec), smap, tp_set, nullptr);
    return xan_check_struct_cycle_refs(refs, smap, al_put(visiting, sn, true), visited, sn);
  }
}

/// Traverse outgoing struct-type reference edges during struct cycle DFS.
[[nodiscard]] AlVal xan_check_struct_cycle_refs(auto refs, auto smap, auto visiting, auto visited, auto cur) {
  if (al_is_null(refs)) {
    return al_cons(true, al_put(visited, cur, true));
  } else {
    return xan_let_ok(
      (r(xan_check_struct_cycle_dfs(al_head(refs), smap, visiting, visited)))(),
      xan_check_struct_cycle_refs(al_tail(refs), smap, visiting, r, cur)
    );
  }
}

/// Verify that no struct definition in the program participates in a value-type cycle.
[[nodiscard]] AlVal xan_check_all_struct_cycles(auto snames, auto smap, auto visited) {
  if (al_is_null(snames)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (r(xan_check_struct_cycle_dfs(al_head(snames), smap, AlMap{}, visited)))(),
      xan_check_all_struct_cycles(al_tail(snames), smap, r)
    );
  }
}

/// Parse a single trailing &rest parameter (bare xs, typed (xs (list T)), or refined (xs (list T) pred)) for def/defun.
[[nodiscard]] AlVal xan_parse_rest_param(auto tail, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto seen, auto names, auto types, auto has_t, auto reqs) {
  if (al_is_null(tail) || (!al_is_pair(tail)) || (!al_is_null(al_tail(tail)))) {
    return al_cons(nullptr, al_cat("Malformed &rest parameter in ", ctx, ": expected exactly one trailing parameter"));
  } else {
    const auto p = al_head(tail);
    if (al_is_sym(p)) {
      if (al_is_null(p) || al_eq(p, true) || al_truthy(xan_rest_kw_p(p))) {
        return xan_err_cat("Invalid &rest parameter name in ", ctx);
      } else if (al_has(seen, p)) {
        return al_cons(nullptr, al_cat("Duplicate parameter '", al_str(p), "' in ", ctx));
      } else {
        return al_cons(true, std::vector<AlVal>{
          al_reverse(al_cons(p, names)),
          al_reverse(al_cons(nullptr, types)),
          has_t,
          al_reverse(reqs),
          true,
        });
      }
    } else if (al_is_pair(p) &&
      ((xan_proper_list_len(p) == int64_t{2}) || (xan_proper_list_len(p) == int64_t{3})) &&
      al_truthy(xan_name_sym_p(al_head(p))) &&
      (!al_truthy(xan_rest_kw_p(al_head(p))))) {
      const auto pn = al_head(p);
      const auto pt = al_head(al_tail(p));
      if (al_has(seen, pn)) {
        return al_cons(nullptr, al_cat("Duplicate parameter '", al_str(pn), "' in ", ctx));
      } else {
        return xan_let_ok(
          (ept(xan_resolve_type_expr(pt, tmap, norm_amap, tp_set, ep_set, ctx)))(),
          [&]() -> AlVal {
            if (!al_truthy(xan_rest_type_valid_p(ept))) {
              return al_cons(nullptr, al_cat("Invalid &rest parameter type for '", al_str(pn), "' in ", ctx, ": expected list or (list T), got ", al_str(ept)));
            } else {
              const auto nreqs = al_if((xan_proper_list_len(p) == int64_t{3}), [&]() { return al_cons(al_nth(int64_t{2}, p), reqs); }, [&]() { return reqs; });
              return al_cons(true, std::vector<AlVal>{
                al_reverse(al_cons(pn, names)),
                al_reverse(al_cons(ept, types)),
                true,
                al_reverse(nreqs),
                true,
              });
            }
          }()
        );
      }
    } else {
      return xan_err_cat("Malformed &rest parameter spec in ", ctx);
    }
  }
}

/// Parse parameters (with optional inline type, inline refinement, and trailing &rest), expanding type aliases.
/// Returns (cons t (vec pnames ptypes has-typed inline-reqs has-rest))
[[nodiscard]] AlVal xan_parse_params(auto ps, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto seen, auto names, auto types, auto has_t, auto reqs) {
  if (al_is_null(ps)) {
    return al_cons(true, std::vector<AlVal>{
      al_reverse(names),
      al_reverse(types),
      has_t,
      al_reverse(reqs),
      nullptr,
    });
  } else if (!al_is_pair(ps)) {
    return xan_err_cat("Malformed parameter list in ", ctx);
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xan_rest_kw_p(p))) {
      return xan_parse_rest_param(
        al_tail(ps),
        tmap,
        norm_amap,
        tp_set,
        ep_set,
        ctx,
        seen,
        names,
        types,
        has_t,
        reqs
      );
    } else if (al_is_sym(p)) {
      if (al_is_null(p) || al_eq(p, true)) {
        return xan_err_cat("Invalid parameter name in ", ctx);
      } else if (al_has(seen, p)) {
        return al_cons(nullptr, al_cat("Duplicate parameter '", al_str(p), "' in ", ctx));
      } else {
        return xan_parse_params(
          al_tail(ps),
          tmap,
          norm_amap,
          tp_set,
          ep_set,
          ctx,
          al_put(seen, p, true),
          al_cons(p, names),
          al_cons(nullptr, types),
          has_t,
          reqs
        );
      }
    } else if (al_is_pair(p) &&
      ((xan_proper_list_len(p) == int64_t{2}) || (xan_proper_list_len(p) == int64_t{3})) &&
      al_truthy(xan_name_sym_p(al_head(p))) &&
      (!al_truthy(xan_rest_kw_p(al_head(p))))) {
      const auto pn = al_head(p);
      const auto pt = al_head(al_tail(p));
      if (al_has(seen, pn)) {
        return al_cons(nullptr, al_cat("Duplicate parameter '", al_str(pn), "' in ", ctx));
      } else {
        return xan_let_ok(
          (ept(xan_resolve_param_type_expr(pt, tmap, norm_amap, tp_set, ep_set, ctx)))(),
          [&]() -> AlVal {
            const auto nreqs = al_if((xan_proper_list_len(p) == int64_t{3}), [&]() { return al_cons(al_nth(int64_t{2}, p), reqs); }, [&]() { return reqs; });
            return xan_parse_params(
              al_tail(ps),
              tmap,
              norm_amap,
              tp_set,
              ep_set,
              ctx,
              al_put(seen, pn, true),
              al_cons(pn, names),
              al_cons(ept, types),
              true,
              nreqs
            );
          }()
        );
      }
    } else {
      return xan_err_cat("Malformed parameter spec in ", ctx);
    }
  }
}

/// Resolve annotations now, retaining them on binders for the symbolic RHS check.
[[nodiscard]] AlVal xan_norm_let_binds(auto binds, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto acc) {
  if (al_is_null(binds)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(binds)) {
    return xan_err_cat("Malformed let bindings in ", ctx);
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xan_proper_list_len(b) == int64_t{2})), [&]() { return xan_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (al_is_null(lp)) {
      return xan_err_cat("Malformed let binding in ", ctx);
    } else {
      return xan_let_ok(
        (nlhs(
          [&]() -> AlVal {
            if (al_is_sym(al_head(b))) {
              return al_cons(true, al_head(lp));
            } else {
              return xan_let_ok(
                (ty(xan_resolve_type_expr(al_tail(lp), tmap, norm_amap, tp_set, ep_set, ctx)))(),
                al_cons(true, al_list(al_head(lp), ty))
              );
            }
          }()
        ))(nrhs(xan_norm_let_expr(al_head(al_tail(b)), tmap, norm_amap, tp_set, ep_set, ctx))),
        xan_norm_let_binds(
          al_tail(binds),
          tmap,
          norm_amap,
          tp_set,
          ep_set,
          ctx,
          al_cons(al_list(nlhs, nrhs), acc)
        )
      );
    }
  }
}

/// Resolve annotations on typed let/let*/par-let bindings across a list of expressions.
[[nodiscard]] AlVal xan_norm_let_list(auto xs, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (r(xan_norm_let_expr(al_head(xs), tmap, norm_amap, tp_set, ep_set, ctx)))(),
      xan_norm_let_list(al_tail(xs), tmap, norm_amap, tp_set, ep_set, ctx, al_cons(r, acc))
    );
  }
}

/// Resolve annotations on typed let bindings inside cond clauses.
[[nodiscard]] AlVal xan_norm_let_cond(auto cls, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xan_proper_list_p(cl))) {
      return xan_let_ok(
        (r(xan_norm_let_list(cl, tmap, norm_amap, tp_set, ep_set, ctx, nullptr)))(),
        xan_norm_let_cond(al_tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, al_cons(r, acc))
      );
    } else {
      return xan_norm_let_cond(al_tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, al_cons(cl, acc));
    }
  }
}

/// Resolve annotations on typed let bindings inside case clause bodies while preserving literal keys.
[[nodiscard]] AlVal xan_norm_let_case(auto cls, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xan_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      return xan_let_ok(
        (r(xan_norm_let_list(al_tail(cl), tmap, norm_amap, tp_set, ep_set, ctx, nullptr)))(),
        xan_norm_let_case(
          al_tail(cls),
          tmap,
          norm_amap,
          tp_set,
          ep_set,
          ctx,
          al_cons(al_cons(al_head(cl), r), acc)
        )
      );
    } else {
      return xan_norm_let_case(al_tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, al_cons(cl, acc));
    }
  }
}

/// Resolve annotations on typed let bindings inside match :when guards and clause bodies while preserving patterns.
[[nodiscard]] AlVal xan_norm_let_match(auto cls, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto cl = al_head(cls);
    const auto sr = xan_split_match_clause(cl);
    if (al_is_null(al_at_c<0>(sr))) {
      return xan_norm_let_match(al_tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, al_cons(cl, acc));
    } else {
      return xan_let_ok(
        (ng(al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xan_norm_let_expr(al_at_c<3>(sr), tmap, norm_amap, tp_set, ep_set, ctx); }, [&]() { return al_cons(true, nullptr); })))(nb(xan_norm_let_list(al_at_c<4>(sr), tmap, norm_amap, tp_set, ep_set, ctx, nullptr))),
        [&]() -> AlVal {
          const auto ncl = al_if(al_truthy(al_at_c<2>(sr)), [&]() { return al_cons(al_at_c<1>(sr), al_cons(al_sym(":when"), al_cons(ng, nb))); }, [&]() { return al_cons(al_at_c<1>(sr), nb); });
          return xan_norm_let_match(
            al_tail(cls),
            tmap,
            norm_amap,
            tp_set,
            ep_set,
            ctx,
            al_cons(ncl, acc)
          );
        }()
      );
    }
  }
}

/// Recursively resolve typed let/let*/par-let binding annotations in an expression, skipping quotes/patterns.
[[nodiscard]] AlVal xan_norm_let_expr(auto expr, auto tmap, auto norm_amap, auto tp_set, auto ep_set, auto ctx) {
  if (!(al_is_pair(expr) && al_truthy(xan_proper_list_p(expr)))) {
    return al_cons(true, expr);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return xan_norm_let_list(expr, tmap, norm_amap, tp_set, ep_set, ctx, nullptr);
    } else if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return al_cons(true, expr);
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
      al_is_pair(args)) {
      return xan_let_ok(
        (nb(xan_norm_let_binds(al_head(args), tmap, norm_amap, tp_set, ep_set, ctx, nullptr)))(nbody(xan_norm_let_list(al_tail(args), tmap, norm_amap, tp_set, ep_set, ctx, nullptr))),
        al_cons(true, al_cons(hd, al_cons(nb, nbody)))
      );
    } else if ((al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xan_let_ok(
        (np(xan_norm_let_expr(al_head(al_tail(args)), tmap, norm_amap, tp_set, ep_set, ctx)))(nbody(xan_norm_let_list(al_tail(al_tail(args)), tmap, norm_amap, tp_set, ep_set, ctx, nullptr))),
        al_cons(true, al_cons(hd, al_cons(al_head(args), al_cons(np, nbody))))
      );
    } else if (al_eq(hd, al_sym("cond")) && al_is_pair(args)) {
      return xan_let_ok(
        (nc(xan_norm_let_cond(args, tmap, norm_amap, tp_set, ep_set, ctx, nullptr)))(),
        al_cons(true, al_cons(hd, nc))
      );
    } else if (al_eq(hd, al_sym("case")) && al_is_pair(args)) {
      return xan_let_ok(
        (ns(xan_norm_let_expr(al_head(args), tmap, norm_amap, tp_set, ep_set, ctx)))(nc(xan_norm_let_case(al_tail(args), tmap, norm_amap, tp_set, ep_set, ctx, nullptr))),
        al_cons(true, al_cons(hd, al_cons(ns, nc)))
      );
    } else if (al_eq(hd, al_sym("match")) && al_is_pair(args)) {
      return xan_let_ok(
        (ns(xan_norm_let_expr(al_head(args), tmap, norm_amap, tp_set, ep_set, ctx)))(nc(xan_norm_let_match(al_tail(args), tmap, norm_amap, tp_set, ep_set, ctx, nullptr))),
        al_cons(true, al_cons(hd, al_cons(ns, nc)))
      );
    } else if (al_eq(hd, al_sym("lambda")) && al_is_pair(args)) {
      if (al_is_pair(al_tail(args)) &&
        al_truthy(xan_arrow_sym_p(al_head(al_tail(args)))) &&
        al_is_pair(al_tail(al_tail(args)))) {
        return xan_let_ok(
          (nbody(
            xan_norm_let_list(
              al_tail(al_tail(al_tail(args))),
              tmap,
              norm_amap,
              tp_set,
              ep_set,
              ctx,
              nullptr
            )
          ))(),
          al_cons(true, al_cons(hd, al_cons(al_head(args), al_cons(al_head(al_tail(args)), al_cons(al_nth(int64_t{2}, args), nbody)))))
        );
      } else {
        return xan_let_ok(
          (nbody(xan_norm_let_list(al_tail(args), tmap, norm_amap, tp_set, ep_set, ctx, nullptr)))(),
          al_cons(true, al_cons(hd, al_cons(al_head(args), nbody)))
        );
      }
    } else {
      return xan_let_ok(
        (na(xan_norm_let_list(args, tmap, norm_amap, tp_set, ep_set, ctx, nullptr)))(),
        al_cons(true, al_cons(hd, na))
      );
    }
  }
}

/// Parse contract clauses (requires / ensures / decreases) before function body
[[nodiscard]] AlVal xan_parse_clauses(auto rest, auto reqs, auto ens, auto decs) {
  if (al_is_null(rest)) {
    return std::vector<AlVal>{al_reverse(reqs), al_reverse(ens), al_reverse(decs), nullptr};
  } else {
    const auto f = al_head(rest);
    if (al_is_pair(f) && al_truthy(xan_proper_list_p(f)) && al_is_sym(al_head(f))) {
      if (al_eq(al_head(f), al_sym("requires"))) {
        return xan_parse_clauses(al_tail(rest), xan_rev_append(al_tail(f), reqs), ens, decs);
      } else if (al_eq(al_head(f), al_sym("ensures"))) {
        return xan_parse_clauses(al_tail(rest), reqs, xan_rev_append(al_tail(f), ens), decs);
      } else if (al_eq(al_head(f), al_sym("decreases"))) {
        return xan_parse_clauses(al_tail(rest), reqs, ens, xan_rev_append(al_tail(f), decs));
      } else {
        return std::vector<AlVal>{al_reverse(reqs), al_reverse(ens), al_reverse(decs), rest};
      }
    } else {
      return std::vector<AlVal>{al_reverse(reqs), al_reverse(ens), al_reverse(decs), rest};
    }
  }
}

/// Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` symbol occur
/// anywhere in a form, call heads included (quote and __xa_vec_lit subforms skipped)?
[[nodiscard]] AlVal xan_cc_ret_mentions_result_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      if (al_equal(al_string_downcase(al_str(e)), "result")) {
        return true;
      } else {
        return xan_cc_ret_mentions_result_loop(rem);
      }
    } else if (al_is_pair(e)) {
      const auto hd = al_head(e);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
        return xan_cc_ret_mentions_result_loop(rem);
      } else {
        return xan_cc_ret_mentions_result_loop(al_cons(al_head(e), al_cons(al_tail(e), rem)));
      }
    } else {
      return xan_cc_ret_mentions_result_loop(rem);
    }
  }
}

/// Mirror of the compiler's xa-ret-pred-head-p (second return-spec item starts with a refinement predicate).
[[nodiscard]] AlVal xan_cc_ret_pred_head_p(auto p0) {
  return al_and(
    al_is_pair(p0),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(p0)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto s = al_string_downcase(al_str(al_head(p0)));
            return (al_equal(s, "=") ||
              al_equal(s, "<") ||
              al_equal(s, ">") ||
              al_equal(s, "<=") ||
              al_equal(s, ">=") ||
              al_equal(s, "fx=") ||
              al_equal(s, "fx<") ||
              al_equal(s, "fx>") ||
              al_equal(s, "fx<=") ||
              al_equal(s, "fx>=") ||
              al_equal(s, "f64=") ||
              al_equal(s, "f64<") ||
              al_equal(s, "f64>") ||
              al_equal(s, "and") ||
              al_equal(s, "or") ||
              al_equal(s, "not") ||
              al_equal(s, "eq") ||
              al_equal(s, "equal") ||
              al_equal(s, "null") ||
              al_equal(s, "pairp") ||
              al_equal(s, "vecp") ||
              al_equal(s, "pvecp") ||
              al_equal(s, "mapp") ||
              al_equal(s, "numberp") ||
              al_equal(s, "stringp") ||
              al_equal(s, "symbolp"));
          }();
        }
      );
    }
  );
}

/// Decide exactly like the compiler's return splitter whether `(T0 P0)` is a refinement (type T0 plus runtime
/// ensures P0), so no contract the compiler emits is dropped (e.g. `(list (fail result))`, V-03).
[[nodiscard]] AlVal xan_cc_ret_split_p(auto rawret, auto tmap, auto tp_set, auto ep_set) {
  if (!(al_is_pair(rawret) &&
    (xan_proper_list_len(rawret) == int64_t{2}) &&
    al_is_pair(al_head(al_tail(rawret))))) {
    return nullptr;
  } else {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    const auto ment = al_and(
      (!(al_has(tp_set, al_sym("result")))),
      [&]() -> AlVal {
        return xan_cc_ret_mentions_result_loop(al_list(p0));
      }
    );
    if (!al_is_sym(t0)) {
      return true;
    } else {
      const auto ts = al_string_downcase(al_str(t0));
      if (al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "or") ||
        al_equal(ts, "tuple")) {
        return nullptr;
      } else if ((!al_is_null(tmap)) && al_has(tmap, t0)) {
        if (xan_tmap_arity(tmap, t0) > int64_t{0}) {
          return ment;
        } else {
          return true;
        }
      } else if (al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid")) {
        if ((!al_truthy(ment)) &&
          al_is_sym(al_head(p0)) &&
          al_equal(al_string_downcase(al_str(al_head(p0))), "or") &&
          al_truthy(xan_type_expr_p(p0, tmap, tp_set, ep_set, nullptr))) {
          return nullptr;
        } else {
          return al_or(ment, [&]() -> AlVal { return xan_cc_ret_pred_head_p(p0); });
        }
      } else if (al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(t0)))) {
        return al_or(ment, [&]() -> AlVal { return xan_cc_ret_pred_head_p(p0); });
      } else {
        return true;
      }
    }
  }
}

/// Build the implicit length invariant contributed by a length-indexed vector type, or nil when the type carries
/// no length or its element lanes are unmodelled floats (f32-vec/f64-vec stay fail-closed).
[[nodiscard]] AlVal xan_tylen_fact(auto ty, auto subj) {
  if (!(al_is_pair(ty) && al_truthy(xan_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return nullptr;
  } else {
    const auto hd = al_head(ty);
    const auto bs = xan_unbang_type_str(hd);
    const auto n = xan_proper_list_len(al_tail(ty));
    if (al_equal(bs, "vec") &&
      (n == int64_t{2}) &&
      al_truthy(xan_tylen_lit_p(al_nth(int64_t{2}, ty)))) {
      return al_list(al_sym("="), al_list(al_sym("vec-len"), subj), al_nth(int64_t{2}, ty));
    } else if (al_truthy(xan_packed_vec_base_p(bs)) &&
      (n == int64_t{1}) &&
      al_truthy(xan_tylen_lit_p(al_head(al_tail(ty))))) {
      const auto op = xan_tylen_len_op(bs);
      if (al_is_null(op)) {
        return nullptr;
      } else {
        return al_list(al_sym("="), al_list(op, subj), al_head(al_tail(ty)));
      }
    } else {
      return nullptr;
    }
  }
}

/// Collect, in parameter order, the implicit length invariants a function's length-indexed parameter types assume.
[[nodiscard]] AlVal xan_tylen_param_facts(auto names, auto types, auto acc) {
  if (al_is_null(names) || al_is_null(types)) {
    return al_reverse(acc);
  } else {
    const auto f = xan_tylen_fact(al_head(types), al_head(names));
    return xan_tylen_param_facts(
      al_tail(names),
      al_tail(types),
      al_if(al_is_null(f), [&]() { return acc; }, [&]() { return al_cons(f, acc); })
    );
  }
}

/// Build the proof obligation a length-indexed return type adds, so the length is checked rather than assumed.
[[nodiscard]] AlVal xan_tylen_ret_ens(auto ty) {
  const auto f = xan_tylen_fact(ty, al_sym("result"));
  if (al_is_null(f)) {
    return nullptr;
  } else {
    return al_list(f);
  }
}

/// Parse a plain or polymorphic def/defun/def-/defun-local form ->
/// (cons t (vec nm pnames ptypes ret-ty cap-mode cap-spec reqs ens decs body fn-tparams fn-eparams has-rest))
[[nodiscard]] AlVal xan_parse_defun(auto f, auto tmap, auto norm_amap) {
  if (xan_proper_list_len(f) < int64_t{4}) {
    return al_cons(nullptr, "Malformed def/defun form");
  } else {
    const auto hdr = xan_parse_def_header(al_head(al_tail(f)));
    const auto ps = al_nth(int64_t{2}, f);
    if (al_is_null(hdr)) {
      return al_cons(nullptr, "Invalid function header");
    } else if (al_truthy(xan_reserved_op_p(al_head(hdr)))) {
      return al_cons(nullptr, al_cat("Cannot redefine builtin/special op '", al_str(al_head(hdr)), "'"));
    } else if (!al_truthy(xan_proper_list_p(ps))) {
      return xan_err_cat("Malformed parameter list in ", al_str(al_head(hdr)));
    } else {
      const auto nm = al_head(hdr);
      const auto raw_ps = al_tail(hdr);
      return xan_let_ok(
        (sp(xan_split_def_params(raw_ps, al_cat("function ", al_str(nm)))))(),
        [&]() -> AlVal {
          const auto tps = al_head(sp);
          const auto eps = al_tail(sp);
          const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
          const auto ep_set = xan_mod_bind_syms(eps, AlMap{});
          return xan_let_ok(
            (pv(
              xan_parse_params(
                ps,
                tmap,
                norm_amap,
                tp_set,
                ep_set,
                al_str(nm),
                AlMap{},
                nullptr,
                nullptr,
                nullptr,
                nullptr
              )
            ))(),
            [&]() -> AlVal {
              const auto pnames = al_at_c<0>(pv);
              const auto ptypes = al_at_c<1>(pv);
              const auto ireqs = al_at_c<3>(pv);
              const auto has_rest = al_at_c<4>(pv);
              const auto rest0 = al_tail(al_tail(al_tail(f)));
              const auto has_ret = al_and(
                al_is_pair(rest0),
                [&]() -> AlVal {
                  return al_and(
                    xan_arrow_sym_p(al_head(rest0)),
                    [&]() -> AlVal {
                      return al_is_pair(al_tail(rest0));
                    }
                  );
                }
              );
              const auto ret_spec = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(rest0)); }, [&]() { return nullptr; });
              const auto ret_is_ref = al_and(
                has_ret,
                [&]() -> AlVal {
                  return xan_cc_ret_split_p(ret_spec, tmap, tp_set, ep_set);
                }
              );
              const auto raw_ret_ty = [&]() -> AlVal {
                if (al_truthy(has_ret)) {
                  if (al_truthy(ret_is_ref)) {
                    return al_head(ret_spec);
                  } else {
                    return ret_spec;
                  }
                } else {
                  return nullptr;
                }
              }();
              const auto iens = al_if(al_truthy(ret_is_ref), [&]() { return al_list(al_head(al_tail(ret_spec))); }, [&]() { return nullptr; });
              return xan_let_ok(
                (_amb(al_if((al_truthy(ret_is_ref) && al_truthy(xan_type_expr_p(ret_spec, tmap, tp_set, ep_set, true))), [&]() { return al_cons(nullptr, al_cat("Ambiguous return spec in ", al_str(nm), ": the compiler treats it as a refinement because it mentions `result`", " (rename the `result`/`Result` type or alias)")); }, [&]() { return al_cons(true, nullptr); })))(ret_ty(
                  [&]() -> AlVal {
                    if (al_truthy(has_ret)) {
                      return xan_resolve_def_ret_type_expr(
                        raw_ret_ty,
                        tmap,
                        norm_amap,
                        tp_set,
                        ep_set,
                        al_cat("return type of ", al_str(nm))
                      );
                    } else {
                      return al_cons(true, nullptr);
                    }
                  }()
                )),
                [&]() -> AlVal {
                  const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest0)); }, [&]() { return rest0; });
                  const auto has_cap = al_and(
                    al_is_pair(rest1),
                    [&]() -> AlVal {
                      return al_and(
                        xan_cap_form_p(al_head(rest1)),
                        [&]() -> AlVal {
                          return al_is_pair(al_tail(rest1));
                        }
                      );
                    }
                  );
                  const auto cinfo = al_if(al_truthy(has_cap), [&]() { return xan_parse_fn_cap_spec(al_head(rest1), ep_set); }, [&]() { return std::vector<AlVal>{al_sym("pure"), nullptr, ""}; });
                  if (!al_is_null(al_at_c<1>(cinfo))) {
                    return al_cons(nullptr, al_at_c<1>(cinfo));
                  } else {
                    return xan_let_ok(
                      (vlr(xan_t12_vlen_sig_facts(pnames, ptypes, ret_ty, tps, al_str(nm))))(rfp(xan_t12_refine_param_facts_in(ps, norm_amap, tp_set, al_str(nm), nullptr)), rfr(xan_t12_refine_ret_ens_in(raw_ret_ty, norm_amap, tp_set, al_str(nm)))),
                      [&]() -> AlVal {
                        const auto rest2 = al_if(al_truthy(has_cap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
                        const auto pure_p = al_eq(al_at_c<0>(cinfo), al_sym("pure"));
                        const auto lreqs = [&]() -> AlVal {
                          if (al_truthy(pure_p)) {
                            return xan_append_fast(
                              xan_t12_implicit_param_facts(pnames, ptypes),
                              xan_append_fast(al_head(vlr), rfp)
                            );
                          } else {
                            return nullptr;
                          }
                        }();
                        const auto lens = xan_append_fast(
                          al_if(al_truthy(pure_p), [&]() { return xan_append_fast(xan_t12_implicit_ret_ens(ret_ty), al_tail(vlr)); }, [&]() { return nullptr; }),
                          rfr
                        );
                        const auto clv = xan_parse_clauses(
                          rest2,
                          al_reverse(xan_append_fast(lreqs, ireqs)),
                          al_reverse(xan_append_fast(iens, lens)),
                          nullptr
                        );
                        const auto reqs = al_at_c<0>(clv);
                        const auto ens = al_at_c<1>(clv);
                        const auto decs = al_at_c<2>(clv);
                        const auto body = al_at_c<3>(clv);
                        if (al_is_null(body)) {
                          return al_cons(nullptr, al_cat("Empty function body in ", al_str(nm)));
                        } else {
                          return xan_let_ok(
                            (reqs1(xan_norm_let_list(reqs, tmap, norm_amap, tp_set, ep_set, al_str(nm), nullptr)))(ens1(xan_norm_let_list(ens, tmap, norm_amap, tp_set, ep_set, al_str(nm), nullptr)), decs1(xan_norm_let_list(decs, tmap, norm_amap, tp_set, ep_set, al_str(nm), nullptr)), body1(xan_norm_let_list(body, tmap, norm_amap, tp_set, ep_set, al_str(nm), nullptr))),
                            al_cons(true, std::vector<AlVal>{
                              nm,
                              pnames,
                              ptypes,
                              ret_ty,
                              al_at_c<0>(cinfo),
                              al_at_c<2>(cinfo),
                              reqs1,
                              ens1,
                              decs1,
                              body1,
                              tps,
                              eps,
                              has_rest,
                            })
                          );
                        }
                      }()
                    );
                  }
                }()
              );
            }()
          );
        }()
      );
    }
  }
}

/// Collect all declarations: structs, datas, defuns, laws
/// Returns (cons t (vec smap snames dmap vmap defuns dmap-fns laws effects allowed))
/// Generate module-flattened constructor aliases (mod__make-S) when a struct name contains '__'.
[[nodiscard]] AlVal xan_struct_make_syms_loop(auto nstr, auto i, auto n, auto acc) {
  if (al_fx_add(i, int64_t{1}) >= n) {
    return acc;
  } else if ((al_at(nstr, i) == int64_t{95}) && (al_at(nstr, al_fx_add(i, int64_t{1})) == int64_t{95})) {
    const auto cand = al_sym(al_cat(al_sub(nstr, int64_t{0}, i), "__make-", al_sub(nstr, al_fx_add(i, int64_t{2}), n)));
    return xan_struct_make_syms_loop(nstr, al_fx_add(i, int64_t{1}), n, al_cons(cand, acc));
  } else {
    return xan_struct_make_syms_loop(nstr, al_fx_add(i, int64_t{1}), n, acc);
  }
}

/// Return all valid make-S constructor symbol spellings for a struct (plain and module-flattened).
[[nodiscard]] AlVal xan_struct_make_syms(auto sn) {
  const auto nstr = al_string_downcase(al_str(sn));
  const auto mk1 = al_sym(al_cat("make-", nstr));
  return al_cons(mk1, xan_struct_make_syms_loop(nstr, int64_t{0}, al_len(nstr), nullptr));
}

/// Collect generated accessor (S-f) and functional updater (S-with-f) symbols for a struct's fields.
[[nodiscard]] AlVal xan_struct_field_op_syms(auto nstr, auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_string_downcase(al_str(al_head(al_head(fields))));
    return xan_struct_field_op_syms(
      nstr,
      al_tail(fields),
      al_cons(al_sym(al_cat(nstr, "-with-", fn)), al_cons(al_sym(al_cat(nstr, "-", fn)), acc))
    );
  }
}

/// Collect all auto-generated predicate, constructor, accessor, and updater symbols for a struct.
[[nodiscard]] AlVal xan_struct_op_syms(auto sn, auto fields) {
  const auto nstr = al_string_downcase(al_str(sn));
  const auto mks = xan_struct_make_syms(sn);
  const auto pr = al_sym(al_cat(nstr, "-p"));
  return xan_append_fast(al_cons(pr, mks), xan_struct_field_op_syms(nstr, fields, nullptr));
}

/// Collect generated field accessor (V-f) symbols for one ADT variant.
[[nodiscard]] AlVal xan_data_var_field_op_syms(auto vstr, auto fspecs, auto acc) {
  if (al_is_null(fspecs)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_string_downcase(al_str(al_head(al_head(fspecs))));
    return xan_data_var_field_op_syms(
      vstr,
      al_tail(fspecs),
      al_cons(al_sym(al_cat(vstr, "-", fn)), acc)
    );
  }
}

/// Collect constructor, predicate, and field-accessor symbols for all variants of an ADT.
[[nodiscard]] AlVal xan_data_var_op_syms(auto vars, auto acc) {
  if (al_is_null(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vn = al_head(v);
    const auto vstr = al_string_downcase(al_str(vn));
    const auto fops = xan_data_var_field_op_syms(vstr, al_tail(v), nullptr);
    return xan_data_var_op_syms(
      al_tail(vars),
      xan_append_fast(acc, al_cons(vn, al_cons(al_sym(al_cat(vstr, "-p")), fops)))
    );
  }
}

/// Collect all auto-generated predicate, constructor, and accessor symbols for a data declaration.
[[nodiscard]] AlVal xan_data_op_syms(auto dname, auto vars) {
  return al_cons(al_sym(al_cat(al_string_downcase(al_str(dname)), "-p")), xan_data_var_op_syms(vars, nullptr));
}

/// Reserve generated struct/ADT operator symbols, failing closed on builtin or user-definition collisions.
[[nodiscard]] AlVal xan_claim_op_syms(auto ops, auto used, auto allowed, auto ctx) {
  if (al_is_null(ops)) {
    return al_cons(true, al_cons(used, allowed));
  } else {
    const auto op = al_head(ops);
    if (al_truthy(xan_reserved_op_p(op))) {
      return al_cons(nullptr, al_cat("Name collision in ", ctx, ": generated op '", al_str(op), "' collides with reserved/builtin op"));
    } else if (al_has(used, op)) {
      return al_cons(nullptr, al_cat("Name collision in ", ctx, ": generated op '", al_str(op), "' collides with existing definition"));
    } else {
      return xan_claim_op_syms(al_tail(ops), al_put(used, op, true), al_put(allowed, op, true), ctx);
    }
  }
}

/// Collect and validate all top-level struct, data, type, defun, and law declarations and check struct acyclicity.
[[nodiscard]] AlVal xan_collect_decls(auto forms, auto tmap, auto norm_amap, auto smap, auto snames, auto dmap, auto vmap, auto defuns, auto fnmap, auto laws, auto effects, auto allowed, auto used) {
  if (al_is_null(forms)) {
    return xan_let_ok(
      (cr(xan_check_all_struct_cycles(al_reverse(snames), smap, AlMap{})))(),
      al_cons(true, std::vector<AlVal>{
        smap,
        al_reverse(snames),
        dmap,
        vmap,
        al_reverse(defuns),
        fnmap,
        al_reverse(laws),
        effects,
        allowed,
      })
    );
  } else {
    const auto f = al_head(forms);
    if ((!al_is_pair(f)) || (!al_truthy(xan_proper_list_p(f))) || (!al_is_sym(al_head(f)))) {
      return al_cons(nullptr, "Unsupported non-list top-level form in verified program");
    } else {
      const auto hd = al_head(f);
      if (al_eq(hd, al_sym("struct")) || al_eq(hd, al_sym("defstruct"))) {
        const auto hdr = xan_parse_type_header(al_head(al_tail(f)));
        const auto sn = al_head(hdr);
        const auto tps = al_tail(hdr);
        const auto tchk = xan_validate_tparams(tps, al_cat("struct ", al_str(sn)));
        if (al_has(smap, sn) || al_has(dmap, sn)) {
          return al_cons(nullptr, al_cat("Duplicate type definition '", al_str(sn), "'"));
        } else if (al_is_null(al_head(tchk))) {
          return tchk;
        } else {
          const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
          return xan_let_ok(
            (fr(
              xan_parse_field_specs(
                al_tail(al_tail(f)),
                tmap,
                norm_amap,
                tp_set,
                al_cat("struct ", al_str(sn)),
                AlMap{},
                nullptr
              )
            ))(cl(
              xan_claim_op_syms(
                xan_struct_op_syms(sn, fr),
                used,
                allowed,
                al_cat("struct ", al_str(sn))
              )
            )),
            [&]() -> AlVal {
              const auto srec = std::vector<AlVal>{tps, fr};
              return xan_collect_decls(
                al_tail(forms),
                tmap,
                norm_amap,
                al_put(smap, sn, srec),
                al_cons(sn, snames),
                dmap,
                vmap,
                defuns,
                fnmap,
                laws,
                effects,
                al_tail(cl),
                al_head(cl)
              );
            }()
          );
        }
      } else if (al_eq(hd, al_sym("data"))) {
        const auto hdr = xan_parse_type_header(al_head(al_tail(f)));
        const auto dn = al_head(hdr);
        const auto tps = al_tail(hdr);
        const auto tchk = xan_validate_tparams(tps, al_cat("data ", al_str(dn)));
        if (al_has(smap, dn) || al_has(dmap, dn)) {
          return al_cons(nullptr, al_cat("Duplicate type definition '", al_str(dn), "'"));
        } else if (al_is_null(al_head(tchk))) {
          return tchk;
        } else {
          const auto tp_set = xan_mod_bind_syms(tps, AlMap{});
          return xan_let_ok(
            (vr(xan_parse_data_variants(dn, al_tail(al_tail(f)), tmap, norm_amap, tp_set, vmap, nullptr)))(),
            [&]() -> AlVal {
              const auto vlist = al_head(vr);
              const auto vmap1 = al_tail(vr);
              const auto drec = std::vector<AlVal>{tps, vlist};
              if (al_is_null(vlist)) {
                return al_cons(nullptr, al_cat("Data type '", al_str(dn), "' must have at least one variant"));
              } else {
                return xan_let_ok(
                  (cl(
                    xan_claim_op_syms(
                      xan_data_op_syms(dn, vlist),
                      used,
                      allowed,
                      al_cat("data ", al_str(dn))
                    )
                  ))(),
                  xan_collect_decls(
                    al_tail(forms),
                    tmap,
                    norm_amap,
                    smap,
                    snames,
                    al_put(dmap, dn, drec),
                    vmap1,
                    defuns,
                    fnmap,
                    laws,
                    effects,
                    al_tail(cl),
                    al_head(cl)
                  )
                );
              }
            }()
          );
        }
      } else if (al_eq(hd, al_sym("type"))) {
        return xan_collect_decls(
          al_tail(forms),
          tmap,
          norm_amap,
          smap,
          snames,
          dmap,
          vmap,
          defuns,
          fnmap,
          laws,
          effects,
          allowed,
          used
        );
      } else if (al_truthy(xan_def_head_p(hd))) {
        return xan_let_ok(
          (d(xan_parse_defun(f, tmap, norm_amap)))(),
          [&]() -> AlVal {
            const auto nm = al_at_c<0>(d);
            const auto cap_mode = al_at_c<4>(d);
            if (al_has(fnmap, nm) || al_has(used, nm)) {
              return al_cons(nullptr, al_cat("Name collision: function '", al_str(nm), "' collides with existing function or struct/data op"));
            } else if (al_eq(cap_mode, al_sym("effect")) &&
              ((!al_is_null(al_at_c<6>(d))) ||
                (!al_is_null(al_at_c<7>(d))) ||
                (!al_is_null(al_at_c<8>(d))))) {
              return al_cons(nullptr, al_cat("Verification error in ", al_str(nm), ": effectful function cannot have requires/ensures/decreases contracts"));
            } else {
              const auto eff1 = al_if(al_eq(cap_mode, al_sym("effect")), [&]() { return al_put(effects, nm, al_at_c<5>(d)); }, [&]() { return effects; });
              const auto all1 = al_if(al_eq(cap_mode, al_sym("pure")), [&]() { return al_put(allowed, nm, true); }, [&]() { return allowed; });
              return xan_collect_decls(
                al_tail(forms),
                tmap,
                norm_amap,
                smap,
                snames,
                dmap,
                vmap,
                al_cons(d, defuns),
                al_put(fnmap, nm, d),
                laws,
                eff1,
                all1,
                al_put(used, nm, true)
              );
            }
          }()
        );
      } else if (al_eq(hd, al_sym("law")) ||
        al_eq(hd, al_sym("bidi-law")) ||
        al_eq(hd, al_sym("verify-theorem"))) {
        if (!al_truthy(xan_law_form_valid_p(f))) {
          return al_cons(nullptr, "Malformed law/verify-theorem form");
        } else {
          const auto lctx = al_cat("law ", al_str(al_head(al_tail(f))));
          return xan_let_ok(
            (vchk(xan_check_unique_syms(al_nth(int64_t{2}, f), AlMap{}, lctx)))(nlhs(xan_norm_let_expr(al_nth(int64_t{3}, f), tmap, norm_amap, AlMap{}, AlMap{}, lctx)), nrhs(xan_norm_let_expr(al_nth(int64_t{4}, f), tmap, norm_amap, AlMap{}, AlMap{}, lctx))),
            [&]() -> AlVal {
              const auto nf = al_list(al_head(f), al_head(al_tail(f)), al_nth(int64_t{2}, f), nlhs, nrhs);
              return xan_collect_decls(
                al_tail(forms),
                tmap,
                norm_amap,
                smap,
                snames,
                dmap,
                vmap,
                defuns,
                fnmap,
                al_cons(nf, laws),
                effects,
                allowed,
                used
              );
            }()
          );
        }
      } else if (al_eq(hd, al_sym("export")) || al_eq(hd, al_sym("export-c"))) {
        return xan_collect_decls(
          al_tail(forms),
          tmap,
          norm_amap,
          smap,
          snames,
          dmap,
          vmap,
          defuns,
          fnmap,
          laws,
          effects,
          allowed,
          used
        );
      } else if (al_eq(hd, al_sym("extern-c"))) {
        const auto eff1 = al_if((al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))), [&]() { return al_put(effects, al_head(al_tail(f)), "!ffi"); }, [&]() { return effects; });
        return xan_collect_decls(
          al_tail(forms),
          tmap,
          norm_amap,
          smap,
          snames,
          dmap,
          vmap,
          defuns,
          fnmap,
          laws,
          eff1,
          allowed,
          used
        );
      } else {
        return al_cons(nullptr, al_cat("Unsupported top-level form (", al_str(hd), ") in verified program"));
      }
    }
  }
}

/// Static Purity + Lexical Shadowing + Duplicate Binder + Match Exhaustiveness Auditor
/// Validate match pattern structure, arities, and (or ...) branch consistency while detecting duplicate binders.
[[nodiscard]] AlVal xan_pat_collect_vars(auto pat, auto vmap, auto smap, auto seen, auto ctx) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return al_cons(true, seen);
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) ||
      (al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat))))) {
      return al_cons(true, seen);
    } else if (al_has(seen, pat)) {
      return al_cons(nullptr, al_cat("Match error: duplicate pattern variable '", al_str(pat), "' in ", ctx));
    } else {
      return al_cons(true, al_put(seen, pat, true));
    }
  } else if (al_is_pair(pat) && al_truthy(xan_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    const auto hd = al_head(pat);
    if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return al_cons(true, seen);
    } else if (al_truthy(xan_t18a_pat_head_p(hd))) {
      return xan_pat_collect_vars_list(al_tail(pat), vmap, smap, seen, ctx);
    } else if (al_eq(hd, al_sym("or"))) {
      if (al_is_null(al_tail(pat))) {
        return xan_err_cat("Match error: empty (or) pattern in ", ctx);
      } else {
        return xan_pat_check_or_alts(al_tail(pat), vmap, smap, seen, ctx, nullptr);
      }
    } else if (al_eq(hd, al_sym("cons"))) {
      if (!(xan_proper_list_len(al_tail(pat)) == int64_t{2})) {
        return xan_err_cat("Match error: cons pattern expects 2 args in ", ctx);
      } else {
        return xan_pat_collect_vars_list(al_tail(pat), vmap, smap, seen, ctx);
      }
    } else if (al_has(vmap, hd)) {
      const auto nf = xan_proper_list_len(al_at_c<2>(al_get(vmap, hd)));
      if (!(xan_proper_list_len(al_tail(pat)) == nf)) {
        return al_cons(nullptr, al_cat("Match error: variant '", al_str(hd), "' expects ", al_str(nf), " fields in ", ctx));
      } else {
        return xan_pat_collect_vars_list(al_tail(pat), vmap, smap, seen, ctx);
      }
    } else if (al_has(smap, hd)) {
      const auto nf = xan_proper_list_len(al_at_c<1>(al_get(smap, hd)));
      if (!(xan_proper_list_len(al_tail(pat)) == nf)) {
        return al_cons(nullptr, al_cat("Match error: struct '", al_str(hd), "' expects ", al_str(nf), " fields in ", ctx));
      } else {
        return xan_pat_collect_vars_list(al_tail(pat), vmap, smap, seen, ctx);
      }
    } else {
      return al_cons(nullptr, al_cat("Match error: unknown pattern constructor '", al_str(hd), "' in ", ctx));
    }
  } else {
    return xan_err_cat("Match error: invalid pattern in ", ctx);
  }
}

/// Validate a sequence of nested match sub-patterns while accumulating bound variables.
[[nodiscard]] AlVal xan_pat_collect_vars_list(auto ps, auto vmap, auto smap, auto seen, auto ctx) {
  if (al_is_null(ps)) {
    return al_cons(true, seen);
  } else {
    return xan_let_ok(
      (r(xan_pat_collect_vars(al_head(ps), vmap, smap, seen, ctx)))(),
      xan_pat_collect_vars_list(al_tail(ps), vmap, smap, r, ctx)
    );
  }
}

/// Check that every key in a list is present in a comparison map.
template <typename K = AlVal, typename V = AlVal>
[[nodiscard]] bool xan_map_same_keys_loop(std::vector<K> ks, std::unordered_map<K, V> m2) {
  return al_truthy(xan_list_all_p(
    [=](auto x) -> AlVal {
      return al_has(m2, x);
    },
    ks
  ));
}

/// Extract the list of variables bound by a match pattern (excluding wildcards, literals, and nullary ADTs).
[[nodiscard]] AlVal xan_pat_var_list(auto pat, auto vmap, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) ||
      (al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat))))) {
      return acc;
    } else {
      return al_cons(pat, acc);
    }
  } else if (al_is_pair(pat) && al_truthy(xan_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    if (al_eq(al_head(pat), al_sym("quote")) ||
      al_eq(al_head(pat), al_sym("__xa_vec_lit")) ||
      al_eq(al_head(pat), al_sym("__xan_float"))) {
      return acc;
    } else if (al_eq(al_head(pat), al_sym("or"))) {
      if (al_is_pair(al_tail(pat))) {
        return xan_pat_var_list(al_head(al_tail(pat)), vmap, acc);
      } else {
        return acc;
      }
    } else {
      return xan_pat_var_list_loop(al_tail(pat), vmap, acc);
    }
  } else {
    return acc;
  }
}

/// Collect pattern-bound variables across a list of sub-patterns.
[[nodiscard]] AlVal xan_pat_var_list_loop(auto ps, auto vmap, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xan_pat_var_list_loop(al_tail(ps), vmap, xan_pat_var_list(al_head(ps), vmap, acc));
  }
}

/// Verify that every branch of an (or ...) pattern binds the exact same set of pattern variables.
[[nodiscard]] AlVal xan_pat_check_or_alts(auto alts, auto vmap, auto smap, auto outer_seen, auto ctx, auto ref_info) {
  if (al_is_null(alts)) {
    return al_cons(true, al_if(al_is_null(ref_info), [&]() { return outer_seen; }, [&]() { return al_tail(ref_info); }));
  } else {
    return xan_let_ok(
      (r(xan_pat_collect_vars(al_head(alts), vmap, smap, outer_seen, ctx)))(),
      [&]() -> AlVal {
        const auto alt_vars = xan_pat_var_list(al_head(alts), vmap, nullptr);
        const auto alt_map = r;
        if (al_is_null(ref_info)) {
          return xan_pat_check_or_alts(
            al_tail(alts),
            vmap,
            smap,
            outer_seen,
            ctx,
            al_cons(alt_vars, alt_map)
          );
        } else {
          const auto ref_vars = al_head(ref_info);
          const auto ref_map = al_tail(ref_info);
          if (xan_map_same_keys_loop(ref_vars, alt_map) && xan_map_same_keys_loop(alt_vars, ref_map)) {
            return xan_pat_check_or_alts(al_tail(alts), vmap, smap, outer_seen, ctx, ref_info);
          } else {
            return al_cons(nullptr, al_cat("Match error: (or ...) alternatives bind different variables in ", ctx));
          }
        }
      }()
    );
  }
}

/// Return true if a match pattern always succeeds (wildcard or a variable that is not a nullary ADT constructor).
[[nodiscard]] AlVal xan_pat_irrefutable_p(auto pat, auto vmap) {
  if (al_eq(pat, al_sym("_"))) {
    return true;
  } else if (al_eq(pat, al_sym("__xt18a_end"))) {
    return nullptr;
  } else if (al_truthy(xan_name_sym_p(pat))) {
    return (!(al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))));
  } else {
    return nullptr;
  }
}

/// Return the owning ADT name if a pattern matches a declared ADT constructor, else nil.
[[nodiscard]] AlVal xan_pat_adt_type(auto pat, auto vmap) {
  if (al_is_sym(pat) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
    return al_at_c<0>(al_get(vmap, pat));
  } else if (al_is_pair(pat) &&
    al_truthy(xan_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    al_has(vmap, al_head(pat))) {
    return al_at_c<0>(al_get(vmap, al_head(pat)));
  } else {
    return nullptr;
  }
}

/// Return the constructor name if a pattern unconditionally covers that variant (nullary or all-irrefutable subpats).
[[nodiscard]] AlVal xan_pat_top_ctor_covered(auto pat, auto vmap) {
  if (al_is_sym(pat) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
    return pat;
  } else if (al_is_pair(pat) &&
    al_truthy(xan_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    al_has(vmap, al_head(pat))) {
    if (al_truthy(xan_all_irref_pats_p(al_tail(pat), vmap))) {
      return al_head(pat);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Check that every sub-pattern in a constructor pattern is irrefutable.
[[nodiscard]] AlVal xan_all_irref_pats_p(auto ps, auto vmap) {
  if (al_is_null(ps)) {
    return true;
  } else {
    return al_and(
      xan_pat_irrefutable_p(al_head(ps), vmap),
      [&]() -> AlVal {
        return xan_all_irref_pats_p(al_tail(ps), vmap);
      }
    );
  }
}

/// Distribute nested `(or ...)` patterns inside constructor arguments into a list of flat patterns (bounded by cap).
[[nodiscard]] AlVal xan_dist_pat_or(auto pat, auto cap) {
  if (cap <= int64_t{0}) {
    return al_list(pat);
  } else if (al_is_pair(pat) && al_truthy(xan_proper_list_p(pat)) && al_eq(al_head(pat), al_sym("or"))) {
    return xan_dist_pat_or_alts(al_tail(pat), cap, nullptr);
  } else if (al_is_pair(pat) &&
    al_truthy(xan_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    (!(al_eq(al_head(pat), al_sym("quote"))))) {
    const auto arg_lists = xan_dist_pat_args(al_tail(pat), cap);
    return xan_wrap_ctor_arg_lists(al_head(pat), arg_lists, nullptr);
  } else {
    return al_list(pat);
  }
}

/// Flatten alternatives of an `(or ...)` pattern for nested exhaustiveness distribution.
[[nodiscard]] AlVal xan_dist_pat_or_alts(auto alts, auto cap, auto acc) {
  if (al_is_null(alts) || (cap <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    const auto xs = xan_dist_pat_or(al_head(alts), cap);
    const auto n = xan_proper_list_len(xs);
    return xan_dist_pat_or_alts(al_tail(alts), al_fx_sub(cap, n), xan_rev_append(xs, acc));
  }
}

/// Cartesian-expand constructor argument lists that may contain nested `(or ...)` patterns, bounded by cap.
[[nodiscard]] AlVal xan_dist_pat_args(auto args, auto cap) {
  if (al_is_null(args)) {
    return al_list(nullptr);
  } else {
    const auto heads = xan_dist_pat_or(al_head(args), cap);
    const auto tails = xan_dist_pat_args(al_tail(args), cap);
    return xan_cart_cons_pats(heads, tails, cap, nullptr);
  }
}

/// Prepend each head pattern onto every tail pattern list up to cap total combinations.
[[nodiscard]] AlVal xan_cart_cons_pats(auto heads, auto tails, auto cap, auto acc) {
  if (al_is_null(heads) || (cap <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    const auto row = xan_cons_each_tail(al_head(heads), tails, cap, nullptr);
    const auto n = xan_proper_list_len(row);
    return xan_cart_cons_pats(al_tail(heads), tails, al_fx_sub(cap, n), xan_rev_append(row, acc));
  }
}

/// Prepend one head pattern onto each tail list up to cap entries.
[[nodiscard]] AlVal xan_cons_each_tail(auto h, auto tails, auto cap, auto acc) {
  if (al_is_null(tails) || (cap <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xan_cons_each_tail(
      h,
      al_tail(tails),
      al_fx_sub(cap, int64_t{1}),
      al_cons(al_cons(h, al_head(tails)), acc)
    );
  }
}

/// Wrap each expanded constructor argument list back with its constructor head symbol.
[[nodiscard]] AlVal xan_wrap_ctor_arg_lists(auto hd, auto arg_lists, auto acc) {
  if (al_is_null(arg_lists)) {
    return al_reverse(acc);
  } else {
    return xan_wrap_ctor_arg_lists(
      hd,
      al_tail(arg_lists),
      al_cons(al_cons(hd, al_head(arg_lists)), acc)
    );
  }
}

/// Push each distributed pattern as a coverage item into acc.
[[nodiscard]] AlVal xan_push_or_items(auto pats, auto hasg, auto from_or, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    return xan_push_or_items(
      al_tail(pats),
      hasg,
      from_or,
      al_cons(std::vector<AlVal>{al_head(pats), hasg, from_or}, acc)
    );
  }
}

/// Flatten top-level and nested (or ...) match patterns into individual (pat has-guard from-or) coverage items.
[[nodiscard]] AlVal xan_expand_or_items(auto pat, auto hasg, auto from_or, auto acc) {
  if (al_is_pair(pat) && al_truthy(xan_proper_list_p(pat)) && al_eq(al_head(pat), al_sym("or"))) {
    return xan_expand_or_alts(al_tail(pat), hasg, acc);
  } else {
    const auto dpats = xan_dist_pat_or(pat, int64_t{64});
    return xan_push_or_items(
      dpats,
      hasg,
      al_or(from_or, [&]() -> AlVal { return (!al_is_null(al_tail(dpats))); }),
      acc
    );
  }
}

/// Flatten each alternative of an (or ...) pattern into the coverage item list.
[[nodiscard]] AlVal xan_expand_or_alts(auto alts, auto hasg, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    return xan_expand_or_alts(
      al_tail(alts),
      hasg,
      xan_expand_or_items(al_head(alts), hasg, true, acc)
    );
  }
}

/// Expand all clauses of a match expression into a flat list of coverage items for exhaustiveness checking.
[[nodiscard]] AlVal xan_expand_match_clauses(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, "Match error: malformed match clause");
    } else {
      return xan_expand_match_clauses(
        al_tail(cls),
        xan_expand_or_items(
          al_at_c<1>(sr),
          xan_t18a_real_guard_p(al_at_c<2>(sr), al_at_c<3>(sr)),
          nullptr,
          acc
        )
      );
    }
  }
}

/// Return true if every variant of an ADT is present in the covered-variant map.
[[nodiscard]] AlVal xan_all_variants_cov_p(auto vlist, auto cov_map) {
  if (al_is_null(vlist)) {
    return true;
  } else if (al_has(cov_map, al_head(al_head(vlist)))) {
    return xan_all_variants_cov_p(al_tail(vlist), cov_map);
  } else {
    return nullptr;
  }
}

/// Return true if any pattern item in a match expression references an ADT constructor.
[[nodiscard]] AlVal xan_items_has_adt_p(auto items, auto vmap) {
  if (al_is_null(items)) {
    return nullptr;
  } else if (!(al_is_null(xan_pat_adt_type(al_at_c<0>(al_head(items)), vmap)))) {
    return true;
  } else {
    return xan_items_has_adt_p(al_tail(items), vmap);
  }
}

/// Classify a literal match pattern as 'bool_true (t/'t), 'bool_false (nil/'nil), or nil.
[[nodiscard]] AlVal xan_pat_bool_lit(auto pat) {
  if (al_eq(pat, true)) {
    return al_sym("bool_true");
  } else if (al_is_null(pat)) {
    return al_sym("bool_false");
  } else if (al_is_pair(pat) &&
    (xan_proper_list_len(pat) == int64_t{2}) &&
    al_eq(al_head(pat), al_sym("quote"))) {
    if (al_eq(al_head(al_tail(pat)), true)) {
      return al_sym("bool_true");
    } else if (al_is_null(al_head(al_tail(pat)))) {
      return al_sym("bool_false");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Recursive nested-ADT exhaustiveness checker over unguarded pattern matrix
/// Filter expanded match coverage items down to unguarded patterns for nested-ADT exhaustiveness analysis.
[[nodiscard]] AlVal xan_unguarded_pats(auto items, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    if (al_truthy(al_at_c<1>(it))) {
      return xan_unguarded_pats(al_tail(items), acc);
    } else {
      return xan_unguarded_pats(al_tail(items), al_cons(al_at_c<0>(it), acc));
    }
  }
}

/// Recursively verify whether a column of unguarded patterns exhausts an ADT (up to nesting depth 12).
[[nodiscard]] AlVal xan_pat_list_exhaustive_p(auto pats, auto dmap, auto vmap, auto depth) {
  if ((depth > int64_t{12}) || al_is_null(pats)) {
    return nullptr;
  } else if (al_truthy(xan_any_irref_in_pats_p(pats, vmap, (depth == int64_t{0})))) {
    return true;
  } else {
    const auto dname = xan_first_adt_in_pats(pats, vmap);
    if (al_is_null(dname) || (!(al_has(dmap, dname)))) {
      return nullptr;
    } else {
      return xan_all_variants_nested_cov_p(al_at_c<1>(al_get(dmap, dname)), pats, dmap, vmap, depth);
    }
  }
}

/// Return true if any pattern in a column is irrefutable (or top-level t wildcard).
[[nodiscard]] AlVal xan_any_irref_in_pats_p(auto pats, auto vmap, auto allow_t_wild) {
  if (al_is_null(pats)) {
    return nullptr;
  } else {
    const auto p = al_head(pats);
    if (al_truthy(xan_pat_irrefutable_p(p, vmap)) || (al_truthy(allow_t_wild) && al_eq(p, true))) {
      return true;
    } else {
      return xan_any_irref_in_pats_p(al_tail(pats), vmap, allow_t_wild);
    }
  }
}

/// Find the first ADT type referenced in a pattern column to split nested exhaustiveness by constructor.
[[nodiscard]] AlVal xan_first_adt_in_pats(auto pats, auto vmap) {
  if (al_is_null(pats)) {
    return nullptr;
  } else {
    const auto a = xan_pat_adt_type(al_head(pats), vmap);
    if (!al_is_null(a)) {
      return a;
    } else {
      return xan_first_adt_in_pats(al_tail(pats), vmap);
    }
  }
}

/// Specialize a pattern column to the sub-pattern rows matching one ADT variant constructor.
[[nodiscard]] AlVal xan_collect_ctor_subpats(auto vn, auto nf, auto pats, auto acc) {
  if (al_is_null(pats)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(pats);
    if ((nf == int64_t{0}) && al_eq(p, vn)) {
      return xan_collect_ctor_subpats(vn, nf, al_tail(pats), al_cons(nullptr, acc));
    } else if (al_is_pair(p) && al_eq(al_head(p), vn) && (xan_proper_list_len(al_tail(p)) == nf)) {
      return xan_collect_ctor_subpats(vn, nf, al_tail(pats), al_cons(al_tail(p), acc));
    } else {
      return xan_collect_ctor_subpats(vn, nf, al_tail(pats), acc);
    }
  }
}

/// Specialize a multi-column pattern matrix on column-0 ADT constructor `vn` (arity `nf`).
[[nodiscard]] AlVal xan_spec_rows_ctor(auto vn, auto nf, auto rows, auto vmap, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    const auto p0 = al_head(row);
    const auto rest = al_tail(row);
    if ((nf == int64_t{0}) && al_eq(p0, vn)) {
      return xan_spec_rows_ctor(vn, nf, al_tail(rows), vmap, al_cons(rest, acc));
    } else if (al_is_pair(p0) && al_eq(al_head(p0), vn) && (xan_proper_list_len(al_tail(p0)) == nf)) {
      return xan_spec_rows_ctor(
        vn,
        nf,
        al_tail(rows),
        vmap,
        al_cons(xan_append_fast(al_tail(p0), rest), acc)
      );
    } else if (al_truthy(xan_pat_irrefutable_p(p0, vmap))) {
      return xan_spec_rows_ctor(
        vn,
        nf,
        al_tail(rows),
        vmap,
        al_cons(xan_append_fast(xan_repeat_kind(nf, al_sym("_"), nullptr), rest), acc)
      );
    } else {
      return xan_spec_rows_ctor(vn, nf, al_tail(rows), vmap, acc);
    }
  }
}

/// Keep only matrix rows whose column-0 pattern is irrefutable, dropping column 0.
[[nodiscard]] AlVal xan_filter_irref_col0(auto rows, auto vmap, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    if (al_truthy(xan_pat_irrefutable_p(al_head(row), vmap))) {
      return xan_filter_irref_col0(al_tail(rows), vmap, al_cons(al_tail(row), acc));
    } else {
      return xan_filter_irref_col0(al_tail(rows), vmap, acc);
    }
  }
}

/// Verify that every variant of an ADT has an exhaustive specialized sub-pattern matrix.
[[nodiscard]] AlVal xan_all_variants_rows_cov_p(auto vlist, auto rows, auto dmap, auto vmap, auto depth) {
  if (al_is_null(vlist)) {
    return true;
  } else {
    const auto v = al_head(vlist);
    const auto vn = al_head(v);
    const auto nf = xan_proper_list_len(al_tail(v));
    const auto srows = xan_spec_rows_ctor(vn, nf, rows, vmap, nullptr);
    if (al_truthy(xan_subpat_rows_exhaustive_p(srows, dmap, vmap, al_fx_add(depth, int64_t{1})))) {
      return xan_all_variants_rows_cov_p(al_tail(vlist), rows, dmap, vmap, depth);
    } else {
      return nullptr;
    }
  }
}

/// Check whether specialized sub-pattern rows for one ADT constructor are exhaustive (supports multi-column nested ADTs).
[[nodiscard]] AlVal xan_subpat_rows_exhaustive_p(auto rows, auto dmap, auto vmap, auto depth) {
  if ((depth > int64_t{12}) || al_is_null(rows)) {
    return nullptr;
  } else if (al_is_null(al_head(rows))) {
    return true;
  } else if (al_is_null(al_tail(al_head(rows)))) {
    return xan_pat_list_exhaustive_p(
      xan_map_car(rows, nullptr),
      dmap,
      vmap,
      al_fx_add(depth, int64_t{1})
    );
  } else if (al_truthy(xan_any_all_irref_row_p(rows, vmap))) {
    return true;
  } else {
    const auto col0 = xan_map_car(rows, nullptr);
    const auto dname = xan_first_adt_in_pats(col0, vmap);
    if ((!al_is_null(dname)) && al_has(dmap, dname)) {
      return xan_all_variants_rows_cov_p(al_at_c<1>(al_get(dmap, dname)), rows, dmap, vmap, depth);
    } else {
      return xan_subpat_rows_exhaustive_p(
        xan_filter_irref_col0(rows, vmap, nullptr),
        dmap,
        vmap,
        al_fx_add(depth, int64_t{1})
      );
    }
  }
}

/// Extract the first element from each sub-pattern row for single-field nested ADT recursion.
[[nodiscard]] AlVal xan_map_car(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xan_map_car(al_tail(xs), al_cons(al_head(al_head(xs)), acc));
  }
}

/// Check whether at least one multi-field constructor row has exclusively irrefutable field patterns.
[[nodiscard]] AlVal xan_any_all_irref_row_p(auto rows, auto vmap) {
  if (al_is_null(rows)) {
    return nullptr;
  } else if (al_truthy(xan_all_irref_pats_p(al_head(rows), vmap))) {
    return true;
  } else {
    return xan_any_all_irref_row_p(al_tail(rows), vmap);
  }
}

/// Verify that every variant of an ADT has exhaustive specialized sub-pattern rows.
[[nodiscard]] AlVal xan_all_variants_nested_cov_p(auto vlist, auto pats, auto dmap, auto vmap, auto depth) {
  if (al_is_null(vlist)) {
    return true;
  } else {
    const auto v = al_head(vlist);
    const auto vn = al_head(v);
    const auto nf = xan_proper_list_len(al_tail(v));
    const auto rows = xan_collect_ctor_subpats(vn, nf, pats, nullptr);
    if (al_truthy(xan_subpat_rows_exhaustive_p(rows, dmap, vmap, depth))) {
      return xan_all_variants_nested_cov_p(al_tail(vlist), pats, dmap, vmap, depth);
    } else {
      return nullptr;
    }
  }
}

/// Entrypoint for static match exhaustiveness auditing over ADT, Bool, and guarded match arms.
[[nodiscard]] AlVal xan_check_match_exhaust(auto items, auto has_adt, auto cov_wild, auto ung_bt, auto ung_bf, auto saw_guard, auto prev_cov, auto adt_ty, auto mixed_adt, auto ung_adts, auto only_bool, auto dmap, auto vmap, auto ctx) {
  return xan_check_match_exhaust_loop(
    items,
    items,
    has_adt,
    cov_wild,
    ung_bt,
    ung_bf,
    saw_guard,
    prev_cov,
    adt_ty,
    mixed_adt,
    ung_adts,
    only_bool,
    dmap,
    vmap,
    ctx
  );
}

/// Walk expanded match items enforcing guard fallbacks, forbidding t in (or ...), and checking ADT/Bool coverage.
[[nodiscard]] AlVal xan_check_match_exhaust_loop(auto all_items, auto items, auto has_adt, auto cov_wild, auto ung_bt, auto ung_bf, auto saw_guard, auto prev_cov, auto adt_ty, auto mixed_adt, auto ung_adts, auto only_bool, auto dmap, auto vmap, auto ctx) {
  if (al_is_null(items)) {
    const auto adt_cov = al_and(
      (!al_is_null(adt_ty)),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(mixed_adt)),
          [&]() -> AlVal {
            return al_and(
              al_has(dmap, adt_ty),
              [&]() -> AlVal {
                return al_or(
                  xan_all_variants_cov_p(al_at_c<1>(al_get(dmap, adt_ty)), ung_adts),
                  [&]() -> AlVal {
                    return xan_pat_list_exhaustive_p(
                      xan_unguarded_pats(all_items, nullptr),
                      dmap,
                      vmap,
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
    const auto bool_cov = al_and(
      only_bool,
      [&]() -> AlVal {
        return al_and(ung_bt, [&]() -> AlVal { return ung_bf; });
      }
    );
    if (al_truthy(saw_guard) &&
      (!al_truthy(cov_wild)) &&
      (!al_truthy(adt_cov)) &&
      (!al_truthy(bool_cov))) {
      return al_cons(nullptr, al_cat("Match error in ", ctx, ": non-exhaustive match (guarded arm requires unguarded fallback)"));
    } else if (al_truthy(has_adt) && (!al_truthy(cov_wild)) && (!al_truthy(adt_cov))) {
      return al_cons(nullptr, al_cat("Match error in ", ctx, ": non-exhaustive ADT match"));
    } else if (al_truthy(only_bool) &&
      (al_truthy(ung_bt) || al_truthy(ung_bf)) &&
      (!al_truthy(cov_wild)) &&
      (!al_truthy(bool_cov))) {
      return al_cons(nullptr, al_cat("Match error in ", ctx, ": non-exhaustive Bool match"));
    } else {
      return al_cons(true, nullptr);
    }
  } else {
    const auto it = al_head(items);
    const auto pat = al_at_c<0>(it);
    const auto hasg = al_at_c<1>(it);
    const auto from_or = al_at_c<2>(it);
    const auto is_or_te = al_and(from_or, [&]() -> AlVal { return al_eq(pat, true); });
    if (al_truthy(has_adt) && al_truthy(is_or_te)) {
      return al_cons(nullptr, al_cat("Match error in ", ctx, ": t inside (or ...) is not an ADT wildcard"));
    } else {
      const auto is_last = al_is_null(al_tail(items));
      const auto irref = al_if(al_truthy(is_or_te), [&]() { return nullptr; }, [&]() { return xan_pat_irrefutable_p(pat, vmap); });
      const auto atp = xan_pat_adt_type(pat, vmap);
      const auto nadt = al_if(al_is_null(adt_ty), [&]() { return atp; }, [&]() { return adt_ty; });
      const auto nmixed = al_or(
        mixed_adt,
        [&]() -> AlVal {
          return ((!al_is_null(adt_ty)) && (!al_is_null(atp)) && (!(al_eq(adt_ty, atp))));
        }
      );
      const auto adt_done = al_and(
        (!al_is_null(nadt)),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(nmixed)),
            [&]() -> AlVal {
              return al_and(
                al_has(dmap, nadt),
                [&]() -> AlVal {
                  return xan_all_variants_cov_p(al_at_c<1>(al_get(dmap, nadt)), ung_adts);
                }
              );
            }
          );
        }
      );
      const auto now_prev = al_or(
        prev_cov,
        [&]() -> AlVal {
          return al_or(
            cov_wild,
            [&]() -> AlVal {
              return al_or(
                adt_done,
                [&]() -> AlVal {
                  return al_and(
                    only_bool,
                    [&]() -> AlVal {
                      return al_and(ung_bt, [&]() -> AlVal { return ung_bf; });
                    }
                  );
                }
              );
            }
          );
        }
      );
      if (al_truthy(hasg)) {
        if (al_truthy(is_last) && (!al_truthy(now_prev))) {
          return al_cons(nullptr, al_cat("Match error in ", ctx, ": non-exhaustive match (guarded arm requires unguarded fallback)"));
        } else {
          const auto nb = al_and(
            only_bool,
            [&]() -> AlVal {
              return al_or(irref, [&]() -> AlVal { return (!al_is_null(xan_pat_bool_lit(pat))); });
            }
          );
          return xan_check_match_exhaust_loop(
            all_items,
            al_tail(items),
            has_adt,
            cov_wild,
            ung_bt,
            ung_bf,
            true,
            now_prev,
            nadt,
            nmixed,
            ung_adts,
            nb,
            dmap,
            vmap,
            ctx
          );
        }
      } else {
        const auto is_wc = al_or(
          irref,
          [&]() -> AlVal {
            return al_and(has_adt, [&]() -> AlVal { return ((!al_truthy(from_or)) && al_eq(pat, true)); });
          }
        );
        const auto bl = xan_pat_bool_lit(pat);
        const auto nbt = al_or(ung_bt, [&]() -> AlVal { return al_eq(bl, al_sym("bool_true")); });
        const auto nbf = al_or(ung_bf, [&]() -> AlVal { return al_eq(bl, al_sym("bool_false")); });
        const auto cv = xan_pat_top_ctor_covered(pat, vmap);
        const auto nuadts = al_if(al_is_null(cv), [&]() { return ung_adts; }, [&]() { return al_put(ung_adts, cv, true); });
        const auto nb = al_and(
          only_bool,
          [&]() -> AlVal {
            return al_or(is_wc, [&]() -> AlVal { return (!al_is_null(bl)); });
          }
        );
        return xan_check_match_exhaust_loop(
          all_items,
          al_tail(items),
          has_adt,
          al_or(cov_wild, [&]() -> AlVal { return is_wc; }),
          nbt,
          nbf,
          saw_guard,
          now_prev,
          nadt,
          nmixed,
          nuadts,
          nb,
          dmap,
          vmap,
          ctx
        );
      }
    }
  }
}

/// Pure expression auditor: purity, value leaks, binder uniqueness, typed bind/lambda validation, builtin shadow, match exhaustiveness
/// Validate typed binder/lambda parameter specs against tmap/norm-amap/tp-set/ep-set, rejecting unique '!' types (even via aliases).
[[nodiscard]] AlVal xan_audit_typed_specs(auto pspecs, auto tctx, auto role, auto ctx) {
  if (al_is_null(pspecs)) {
    return al_cons(true, nullptr);
  } else {
    const auto sp = al_head(pspecs);
    if (!al_truthy(al_at_c<1>(sp))) {
      return xan_audit_typed_specs(al_tail(pspecs), tctx, role, ctx);
    } else {
      return xan_let_ok(
        (exp_(
          xan_resolve_type_expr(
            al_at_c<2>(sp),
            al_at_c<0>(tctx),
            al_at_c<1>(tctx),
            al_at_c<2>(tctx),
            al_at_c<3>(tctx),
            al_cat(role, " '", al_str(al_at_c<0>(sp)), "' in ", ctx)
          )
        ))(),
        al_if(al_truthy(xan_type_is_unique_p(exp_)), [&]() { return al_cons(nullptr, al_cat("Unique '!' type is forbidden in ", role, " '", al_str(al_at_c<0>(sp)), "' in ", ctx, ": ", al_str(exp_))); }, [&]() { return xan_audit_typed_specs(al_tail(pspecs), tctx, role, ctx); })
      );
    }
  }
}

/// Validate a typed &rest lambda parameter spec against tctx, enforcing list / (list T) shape and non-unique elements.
[[nodiscard]] AlVal xan_audit_rest_spec(auto has_rest, auto rsp, auto tctx, auto ctx) {
  if ((!al_truthy(has_rest)) || al_is_null(rsp) || (!al_truthy(al_at_c<1>(rsp)))) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (exp_(
        xan_resolve_type_expr(
          al_at_c<2>(rsp),
          al_at_c<0>(tctx),
          al_at_c<1>(tctx),
          al_at_c<2>(tctx),
          al_at_c<3>(tctx),
          al_cat("&rest lambda parameter '", al_str(al_at_c<0>(rsp)), "' in ", ctx)
        )
      ))(),
      [&]() -> AlVal {
        if (al_truthy(xan_type_is_unique_p(exp_))) {
          return al_cons(nullptr, al_cat("Unique '!' type is forbidden in &rest lambda parameter '", al_str(al_at_c<0>(rsp)), "' in ", ctx, ": ", al_str(exp_)));
        } else if (!al_truthy(xan_rest_type_valid_p(exp_))) {
          return al_cons(nullptr, al_cat("Invalid &rest lambda parameter type for '", al_str(al_at_c<0>(rsp)), "' in ", ctx, ": expected list or (list T), got ", al_str(exp_)));
        } else {
          return al_cons(true, nullptr);
        }
      }()
    );
  }
}

/// Split a lambda and audit its parameter, &rest, and return annotations (no unique '!' return), yielding the split vec.
// local
[[nodiscard]] AlVal xan_audit_lambda_sig(auto expr, auto tctx, auto ctx) {
  return xan_let_ok(
    (lv(xan_split_lambda(expr, ctx)))(_pt(xan_audit_typed_specs(al_at_c<1>(lv), tctx, "lambda parameter", ctx)), _rst(xan_audit_rest_spec(al_at_c<6>(lv), al_at_c<7>(lv), tctx, ctx)), _rt(
      [&]() -> AlVal {
        if (al_truthy(al_at_c<3>(lv))) {
          return xan_let_ok(
            (rexp(
              xan_resolve_ret_type_expr(
                al_at_c<4>(lv),
                al_at_c<0>(tctx),
                al_at_c<1>(tctx),
                al_at_c<2>(tctx),
                al_at_c<3>(tctx),
                al_cat("lambda return type in ", ctx)
              )
            ))(),
            al_if(al_truthy(xan_type_is_unique_p(rexp)), [&]() { return al_cons(nullptr, al_cat("Unique '!' type is forbidden in lambda return type in ", ctx, ": ", al_str(rexp))); }, [&]() { return al_cons(true, rexp); })
          );
        } else {
          return al_cons(true, nullptr);
        }
      }()
    )),
    al_cons(true, lv)
  );
}

/// Validate embedded typed bind/mv-let, let annotations, and lambda annotations inside let/let*/par-let bindings of effectful bodies.
[[nodiscard]] AlVal xan_audit_eff_let_binds(auto binds, auto bnd, auto seq_p, auto tctx, auto ctx) {
  if (!al_is_pair(binds)) {
    return al_cons(true, bnd);
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xan_proper_list_len(b) == int64_t{2})), [&]() { return xan_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (!al_is_null(lp)) {
      const auto nm = al_head(lp);
      return xan_let_ok(
        (_t(
          [&]() -> AlVal {
            if (al_is_null(al_tail(lp))) {
              return al_cons(true, nullptr);
            } else {
              return xan_resolve_type_expr(
                al_tail(lp),
                al_at_c<0>(tctx),
                al_at_c<1>(tctx),
                al_at_c<2>(tctx),
                al_at_c<3>(tctx),
                al_cat("let binder '", al_str(nm), "' in ", ctx)
              );
            }
          }()
        ))(_r(xan_audit_eff_expr(al_head(al_tail(b)), bnd, tctx, ctx))),
        [&]() -> AlVal {
          const auto nbnd = al_put(bnd, nm, true);
          if (al_truthy(seq_p)) {
            return xan_audit_eff_let_binds(al_tail(binds), nbnd, true, tctx, ctx);
          } else {
            return xan_let_ok(
              (rr(xan_audit_eff_let_binds(al_tail(binds), bnd, nullptr, tctx, ctx)))(),
              al_cons(true, al_put(rr, nm, true))
            );
          }
        }()
      );
    } else {
      return xan_audit_eff_let_binds(al_tail(binds), bnd, seq_p, tctx, ctx);
    }
  }
}

/// Validate embedded typed bind/mv-let and lambda annotations across match clauses of effectful bodies.
[[nodiscard]] AlVal xan_audit_eff_match(auto cls, auto bnd, auto tctx, auto ctx) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sr))) {
      return xan_audit_eff_match(al_tail(cls), bnd, tctx, ctx);
    } else {
      const auto abnd = xan_thread_pat_bind(al_at_c<1>(sr), bnd);
      return xan_let_ok(
        (_gr(al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xan_audit_eff_expr(al_at_c<3>(sr), abnd, tctx, ctx); }, [&]() { return al_cons(true, nullptr); })))(_br(xan_audit_eff_expr_list(al_at_c<4>(sr), abnd, tctx, ctx))),
        xan_audit_eff_match(al_tail(cls), bnd, tctx, ctx)
      );
    }
  }
}

/// Validate embedded typed bind/mv-let and lambda annotations across case branch bodies of effectful functions.
[[nodiscard]] AlVal xan_audit_eff_case(auto cls, auto bnd, auto tctx, auto ctx) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xan_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      return xan_let_ok(
        (_r(xan_audit_eff_expr_list(al_tail(cl), bnd, tctx, ctx)))(),
        xan_audit_eff_case(al_tail(cls), bnd, tctx, ctx)
      );
    } else {
      return xan_audit_eff_case(al_tail(cls), bnd, tctx, ctx);
    }
  }
}

/// Validate embedded typed bind/mv-let and lambda annotations across cond clauses of effectful functions.
[[nodiscard]] AlVal xan_audit_eff_cond(auto cls, auto bnd, auto tctx, auto ctx) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xan_proper_list_p(cl))) {
      return xan_let_ok(
        (_r(xan_audit_eff_expr_list(cl, bnd, tctx, ctx)))(),
        xan_audit_eff_cond(al_tail(cls), bnd, tctx, ctx)
      );
    } else {
      return xan_audit_eff_cond(al_tail(cls), bnd, tctx, ctx);
    }
  }
}

/// Validate type annotations inside bind/mv-let and lambda forms within effectful function bodies without restricting effects.
[[nodiscard]] AlVal xan_audit_eff_expr_list(auto xs, auto bnd, auto tctx, auto ctx) {
  if (al_is_null(xs)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (_r(xan_audit_eff_expr(al_head(xs), bnd, tctx, ctx)))(),
      xan_audit_eff_expr_list(al_tail(xs), bnd, tctx, ctx)
    );
  }
}

/// Walk an effectful expression solely to validate embedded typed bind/mv-let and lambda annotations.
[[nodiscard]] AlVal xan_audit_eff_expr(auto expr, auto bnd, auto tctx, auto ctx) {
  if ((!al_is_pair(expr)) || (!al_truthy(xan_proper_list_p(expr)))) {
    return al_cons(true, nullptr);
  } else {
    const auto hd = al_head(expr);
    if (!al_is_sym(hd)) {
      return xan_audit_eff_expr_list(expr, bnd, tctx, ctx);
    } else if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float")) ||
      al_has(bnd, hd)) {
      if (al_has(bnd, hd)) {
        return xan_audit_eff_expr_list(al_tail(expr), bnd, tctx, ctx);
      } else {
        return al_cons(true, nullptr);
      }
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
      (xan_proper_list_len(expr) >= int64_t{3})) {
      return xan_let_ok(
        (nbnd(
          xan_audit_eff_let_binds(
            al_head(al_tail(expr)),
            bnd,
            al_eq(hd, al_sym("let*")),
            tctx,
            ctx
          )
        ))(),
        xan_audit_eff_expr_list(al_tail(al_tail(expr)), nbnd, tctx, ctx)
      );
    } else if (al_eq(hd, al_sym("cond"))) {
      return xan_audit_eff_cond(al_tail(expr), bnd, tctx, ctx);
    } else if (al_eq(hd, al_sym("case")) && (xan_proper_list_len(expr) >= int64_t{2})) {
      return xan_let_ok(
        (_dk(xan_case_validate_clauses(al_tail(al_tail(expr)), nullptr, nullptr)))(_sr(xan_audit_eff_expr(al_head(al_tail(expr)), bnd, tctx, ctx))),
        xan_audit_eff_case(al_tail(al_tail(expr)), bnd, tctx, ctx)
      );
    } else if (al_eq(hd, al_sym("match")) && (xan_proper_list_len(expr) >= int64_t{2})) {
      return xan_let_ok(
        (_sr(xan_audit_eff_expr(al_head(al_tail(expr)), bnd, tctx, ctx)))(),
        xan_audit_eff_match(al_tail(al_tail(expr)), bnd, tctx, ctx)
      );
    } else if (al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) {
      if (xan_proper_list_len(expr) < int64_t{4}) {
        return al_cons(nullptr, al_cat("Malformed ", al_str(hd), " in ", ctx));
      } else {
        return xan_let_ok(
          (bv(xan_parse_bind_specs(al_head(al_tail(expr)), al_cat(al_str(hd), " in ", ctx))))(_bt(xan_audit_typed_specs(al_at_c<1>(bv), tctx, al_cat(al_str(hd), " binder"), ctx)), _pr(xan_audit_eff_expr(al_nth(int64_t{2}, expr), bnd, tctx, ctx))),
          xan_audit_eff_expr_list(
            al_tail(al_tail(al_tail(expr))),
            xan_mod_bind_syms(al_at_c<0>(bv), bnd),
            tctx,
            ctx
          )
        );
      }
    } else if (al_eq(hd, al_sym("lambda"))) {
      return xan_let_ok(
        (lv(xan_audit_lambda_sig(expr, tctx, ctx)))(),
        xan_audit_eff_expr_list(
          al_at_c<5>(lv),
          xan_mod_bind_syms(al_at_c<0>(lv), bnd),
          tctx,
          ctx
        )
      );
    } else {
      return xan_audit_eff_expr_list(al_tail(expr), bnd, tctx, ctx);
    }
  }
}

/// Audit let/par-let/let* bindings for purity, well-formedness, and duplicate parallel binders.
[[nodiscard]] AlVal xan_audit_let_binds(auto binds, auto bnd, auto seq_p, auto seen, auto ctx, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tctx) {
  if (al_is_null(binds)) {
    return al_cons(true, bnd);
  } else if (!al_is_pair(binds)) {
    return xan_err_cat("Malformed let bindings in ", ctx);
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xan_proper_list_len(b) == int64_t{2})), [&]() { return xan_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (al_is_null(lp)) {
      return xan_err_cat("Malformed let binding in ", ctx);
    } else {
      const auto nm = al_head(lp);
      if ((!al_truthy(seq_p)) && al_has(seen, nm)) {
        return al_cons(nullptr, al_cat("Duplicate binder '", al_str(nm), "' in parallel let/par-let in ", ctx));
      } else {
        return xan_let_ok(
          (vr(
            xan_audit_expr(
              al_head(al_tail(b)),
              al_if(al_truthy(seq_p), [&]() { return bnd; }, [&]() { return bnd; }),
              ctx,
              allowed,
              effects,
              dmap,
              smap,
              vmap,
              tctx
            )
          ))(),
          [&]() -> AlVal {
            const auto nbnd = al_put(bnd, nm, true);
            if (al_truthy(seq_p)) {
              return xan_audit_let_binds(
                al_tail(binds),
                nbnd,
                true,
                seen,
                ctx,
                allowed,
                effects,
                dmap,
                smap,
                vmap,
                tctx
              );
            } else {
              return xan_let_ok(
                (rr(
                  xan_audit_let_binds(
                    al_tail(binds),
                    bnd,
                    nullptr,
                    al_put(seen, nm, true),
                    ctx,
                    allowed,
                    effects,
                    dmap,
                    smap,
                    vmap,
                    tctx
                  )
                ))(),
                al_cons(true, al_put(rr, nm, true))
              );
            }
          }()
        );
      }
    }
  }
}

/// Run the static purity, hygiene, and exhaustiveness audit over every expression in a list.
[[nodiscard]] AlVal xan_audit_expr_list(auto xs, auto bnd, auto ctx, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tctx) {
  if (al_is_null(xs)) {
    return al_cons(true, nullptr);
  } else {
    return xan_let_ok(
      (r(xan_audit_expr(al_head(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
      xan_audit_expr_list(al_tail(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
    );
  }
}

/// Audit cond clauses, rejecting unbound 'else (Alien cond uses t) and auditing tests/bodies.
[[nodiscard]] AlVal xan_audit_cond_clauses(auto cls, auto bnd, auto ctx, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) &&
      al_truthy(xan_proper_list_p(cl)) &&
      (xan_proper_list_len(cl) >= int64_t{2}))) {
      return xan_err_cat("Malformed cond clause in ", ctx);
    } else if (al_eq(al_head(cl), al_sym("else")) && (!(al_has(bnd, al_sym("else"))))) {
      return al_cons(nullptr, al_cat("Invalid cond clause in ", ctx, ": cond uses t, not unbound else"));
    } else {
      return xan_let_ok(
        (r(xan_audit_expr_list(cl, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
        xan_audit_cond_clauses(al_tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
      );
    }
  }
}

/// Audit case branch bodies for purity and hygiene.
[[nodiscard]] AlVal xan_audit_case_clauses(auto cls, auto bnd, auto ctx, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) &&
      al_truthy(xan_proper_list_p(cl)) &&
      (xan_proper_list_len(cl) >= int64_t{2}))) {
      return xan_err_cat("Malformed case clause in ", ctx);
    } else {
      return xan_let_ok(
        (r(xan_audit_expr_list(al_tail(cl), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
        xan_audit_case_clauses(al_tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
      );
    }
  }
}

/// Audit match clause patterns, :when guards, and bodies with pattern variables in scope.
[[nodiscard]] AlVal xan_audit_match_clauses(auto cls, auto bnd, auto ctx, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tctx) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sr))) {
      return xan_err_cat("Match error: malformed match clause in ", ctx);
    } else {
      return xan_let_ok(
        (pr(xan_pat_collect_vars(al_at_c<1>(sr), vmap, smap, AlMap{}, ctx)))(),
        [&]() -> AlVal {
          const auto pvars = xan_pat_var_list(al_at_c<1>(sr), vmap, nullptr);
          const auto abnd = xan_mod_bind_syms(pvars, bnd);
          return xan_let_ok(
            (gr(al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xan_audit_expr(al_at_c<3>(sr), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx); }, [&]() { return al_cons(true, nullptr); })))(br(xan_audit_expr_list(al_at_c<4>(sr), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
            xan_audit_match_clauses(
              al_tail(cls),
              bnd,
              ctx,
              allowed,
              effects,
              dmap,
              smap,
              vmap,
              tctx
            )
          );
        }()
      );
    }
  }
}

/// Static purity and hygiene auditor rejecting impure ops, effectful/special value leaks, local-var calls, and non-exhaustive matches.
[[nodiscard]] AlVal xan_audit_expr(auto expr, auto bnd, auto ctx, auto allowed, auto effects, auto dmap, auto smap, auto vmap, auto tctx) {
  if (al_is_vec(expr)) {
    return al_cons(true, nullptr);
  } else if (!al_is_pair(expr)) {
    if (al_truthy(xan_name_sym_p(expr)) && (!(al_has(bnd, expr)))) {
      if (al_truthy(xan_impure_op_p(expr)) || al_has(effects, expr)) {
        return al_cons(nullptr, al_cat("Purity violation in ", ctx, ": effectful op/function cannot be used as value: ", al_str(expr)));
      } else if (al_truthy(xan_special_head_p(expr))) {
        return al_cons(nullptr, al_cat("Purity violation in ", ctx, ": special form cannot be used as bare value: ", al_str(expr)));
      } else if (al_has(vmap, expr) || al_has(allowed, expr)) {
        return al_cons(true, nullptr);
      } else {
        return al_cons(true, nullptr);
      }
    } else {
      return al_cons(true, nullptr);
    }
  } else if (!al_truthy(xan_proper_list_p(expr))) {
    return xan_err_cat("Improper call form in ", ctx);
  } else {
    const auto hd = al_head(expr);
    if (!al_is_sym(hd)) {
      return al_cons(nullptr, al_cat("Purity violation in ", ctx, ": non-symbol call head"));
    } else if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return al_cons(true, nullptr);
    } else if (al_truthy(xan_t18a_expr_head_p(hd))) {
      return xan_audit_expr_list(al_tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
    } else if (al_truthy(xan_impure_op_p(hd))) {
      return al_cons(nullptr, al_cat("Purity violation in ", ctx, ": forbidden impure form (", al_str(hd), " ...)"));
    } else if (al_has(bnd, hd)) {
      return al_cons(nullptr, al_cat("Hygiene violation in ", ctx, ": cannot call local variable '", al_str(hd), "' in call-head position"));
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) {
      if (xan_proper_list_len(expr) < int64_t{3}) {
        return al_cons(nullptr, al_cat("Malformed ", al_str(hd), " in ", ctx));
      } else {
        return xan_let_ok(
          (br(
            xan_audit_let_binds(
              al_head(al_tail(expr)),
              bnd,
              al_eq(hd, al_sym("let*")),
              AlMap{},
              ctx,
              allowed,
              effects,
              dmap,
              smap,
              vmap,
              tctx
            )
          ))(),
          xan_audit_expr_list(
            al_tail(al_tail(expr)),
            br,
            ctx,
            allowed,
            effects,
            dmap,
            smap,
            vmap,
            tctx
          )
        );
      }
    } else if (al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) {
      if (xan_proper_list_len(expr) < int64_t{4}) {
        return al_cons(nullptr, al_cat("Malformed ", al_str(hd), " in ", ctx));
      } else {
        return xan_let_ok(
          (bv(xan_parse_bind_specs(al_head(al_tail(expr)), al_cat(al_str(hd), " in ", ctx))))(_bt(xan_audit_typed_specs(al_at_c<1>(bv), tctx, al_cat(al_str(hd), " binder"), ctx))),
          [&]() -> AlVal {
            const auto prod = al_nth(int64_t{2}, expr);
            return xan_let_ok(
              (pr(
                [&]() -> AlVal {
                  if (al_is_pair(prod) &&
                    al_eq(al_head(prod), al_sym("values")) &&
                    al_truthy(xan_proper_list_p(prod))) {
                    if (al_is_null(al_tail(prod))) {
                      return al_cons(nullptr, al_cat("Malformed (values) in ", ctx, ": requires at least 1 argument"));
                    } else {
                      return xan_audit_expr_list(al_tail(prod), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
                    }
                  } else {
                    return xan_audit_expr(prod, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
                  }
                }()
              ))(),
              [&]() -> AlVal {
                const auto nbnd = xan_mod_bind_syms(al_at_c<0>(bv), bnd);
                return xan_audit_expr_list(
                  al_tail(al_tail(al_tail(expr))),
                  nbnd,
                  ctx,
                  allowed,
                  effects,
                  dmap,
                  smap,
                  vmap,
                  tctx
                );
              }()
            );
          }()
        );
      }
    } else if (al_eq(hd, al_sym("lambda"))) {
      return xan_let_ok(
        (lv(xan_audit_lambda_sig(expr, tctx, ctx)))(),
        [&]() -> AlVal {
          if (al_truthy(al_at_c<6>(lv))) {
            return al_cons(nullptr, al_cat("Verification error in ", ctx, ": variadic &rest lambda is not modeled in pure verification (fails closed)"));
          } else {
            const auto nbnd = xan_mod_bind_syms(al_at_c<0>(lv), bnd);
            return xan_audit_expr_list(al_at_c<5>(lv), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
          }
        }()
      );
    } else if (al_eq(hd, al_sym("values"))) {
      if (xan_proper_list_len(al_tail(expr)) < int64_t{1}) {
        return al_cons(nullptr, al_cat("Malformed (values) in ", ctx, ": requires at least 1 argument"));
      } else {
        return xan_audit_expr_list(al_tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
      }
    } else if (al_eq(hd, al_sym("cond"))) {
      return xan_audit_cond_clauses(
        al_tail(expr),
        bnd,
        ctx,
        allowed,
        effects,
        dmap,
        smap,
        vmap,
        tctx
      );
    } else if (al_eq(hd, al_sym("case"))) {
      if (xan_proper_list_len(expr) < int64_t{2}) {
        return xan_err_cat("Malformed case in ", ctx);
      } else {
        return xan_let_ok(
          (dk(xan_case_validate_clauses(al_tail(al_tail(expr)), nullptr, nullptr)))(sr(
            xan_audit_expr(
              al_head(al_tail(expr)),
              bnd,
              ctx,
              allowed,
              effects,
              dmap,
              smap,
              vmap,
              tctx
            )
          )),
          xan_audit_case_clauses(
            al_tail(al_tail(expr)),
            bnd,
            ctx,
            allowed,
            effects,
            dmap,
            smap,
            vmap,
            tctx
          )
        );
      }
    } else if (al_eq(hd, al_sym("match"))) {
      if (xan_proper_list_len(expr) < int64_t{2}) {
        return xan_err_cat("Malformed match in ", ctx);
      } else {
        return xan_let_ok(
          (sr(
            xan_audit_expr(
              al_head(al_tail(expr)),
              bnd,
              ctx,
              allowed,
              effects,
              dmap,
              smap,
              vmap,
              tctx
            )
          ))(items(xan_expand_match_clauses(al_tail(al_tail(expr)), nullptr))),
          [&]() -> AlVal {
            const auto has_adt = xan_items_has_adt_p(items, vmap);
            return xan_let_ok(
              (exr(
                [&]() -> AlVal {
                  if (al_truthy(xan_t18a_typed_cls_p(al_tail(al_tail(expr))))) {
                    return al_cons(true, nullptr);
                  } else {
                    return xan_check_match_exhaust(
                      items,
                      has_adt,
                      nullptr,
                      nullptr,
                      nullptr,
                      nullptr,
                      nullptr,
                      nullptr,
                      nullptr,
                      AlMap{},
                      true,
                      dmap,
                      vmap,
                      ctx
                    );
                  }
                }()
              ))(),
              xan_audit_match_clauses(
                al_tail(al_tail(expr)),
                bnd,
                ctx,
                allowed,
                effects,
                dmap,
                smap,
                vmap,
                tctx
              )
            );
          }()
        );
      }
    } else if (al_has(effects, hd)) {
      return al_cons(nullptr, al_cat("Purity violation in ", ctx, ": pure code cannot call effectful function ", al_str(hd)));
    } else if (al_eq(hd, al_sym("ffi-callback")) && (!(al_has(bnd, hd)))) {
      return al_cons(nullptr, al_cat("Purity violation in ", ctx, ": ffi-callback is an opaque !ffi effect (static C callback address) and is not modeled in pure verification; annotate the function !ffi"));
    } else if (al_eq(hd, al_sym("__xan_nt_bool_id")) ||
      al_truthy(xan_pure_special_p(hd)) ||
      al_truthy(xan_pure_builtin_p(hd)) ||
      al_has(allowed, hd)) {
      return xan_audit_expr_list(al_tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx);
    } else {
      return al_cons(nullptr, al_cat("Purity/verification error in ", ctx, ": disallowed or unknown op (", al_str(hd), " ...)"));
    }
  }
}

/// Call Graph & Recursion / Mutual-Cycle Analysis
/// Collect user-defined function calls within an expression for call-graph and recursion analysis.
[[nodiscard]] AlVal xan_collect_calls_expr(auto expr, auto fnmap, auto bnd, auto acc) {
  if (!al_is_pair(expr)) {
    return acc;
  } else if (!al_truthy(xan_proper_list_p(expr))) {
    return acc;
  } else {
    const auto hd = al_head(expr);
    if (al_eq(hd, al_sym("quote")) ||
      al_eq(hd, al_sym("__xa_vec_lit")) ||
      al_eq(hd, al_sym("__xan_float"))) {
      return acc;
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) {
      const auto bs = al_head(al_tail(expr));
      const auto a1 = xan_collect_calls_binds(bs, fnmap, bnd, al_eq(hd, al_sym("let*")), acc);
      const auto nb = xan_bind_let_names(bs, bnd);
      return xan_collect_calls_list(al_tail(al_tail(expr)), fnmap, nb, a1);
    } else if (al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) {
      const auto a1 = xan_collect_calls_expr(al_nth(int64_t{2}, expr), fnmap, bnd, acc);
      const auto nb = xan_mod_bind_syms(xan_extract_binder_names(al_head(al_tail(expr)), nullptr), bnd);
      return xan_collect_calls_list(al_tail(al_tail(al_tail(expr))), fnmap, nb, a1);
    } else if (al_eq(hd, al_sym("lambda"))) {
      const auto nb = xan_mod_bind_syms(xan_extract_binder_names(al_head(al_tail(expr)), nullptr), bnd);
      const auto lrest = al_tail(al_tail(expr));
      const auto lbody = [&]() -> AlVal {
        if (al_is_pair(lrest) &&
          al_truthy(xan_arrow_sym_p(al_head(lrest))) &&
          al_is_pair(al_tail(lrest))) {
          return al_tail(al_tail(lrest));
        } else {
          return lrest;
        }
      }();
      return xan_collect_calls_list(lbody, fnmap, nb, acc);
    } else if (al_eq(hd, al_sym("cond"))) {
      return xan_collect_calls_cond(al_tail(expr), fnmap, bnd, acc);
    } else if (al_eq(hd, al_sym("case"))) {
      return xan_collect_calls_case(
        al_tail(al_tail(expr)),
        fnmap,
        bnd,
        xan_collect_calls_expr(al_head(al_tail(expr)), fnmap, bnd, acc)
      );
    } else if (al_eq(hd, al_sym("match"))) {
      return xan_collect_calls_match(
        al_tail(al_tail(expr)),
        fnmap,
        bnd,
        xan_collect_calls_expr(al_head(al_tail(expr)), fnmap, bnd, acc)
      );
    } else {
      const auto a1 = al_if((al_is_sym(hd) && (!(al_has(bnd, hd))) && al_has(fnmap, hd)), [&]() { return al_cons(hd, acc); }, [&]() { return acc; });
      return xan_collect_calls_list(al_tail(expr), fnmap, bnd, a1);
    }
  }
}

/// Add all variable names from a let binding list into the lexical shadow map during call collection.
[[nodiscard]] AlVal xan_bind_let_names(auto bs, auto bnd) {
  if (al_is_null(bs)) {
    return bnd;
  } else {
    return xan_bind_let_names(
      al_tail(bs),
      al_put(bnd, al_head(xan_let_lhs_parts(al_head(al_head(bs)))), true)
    );
  }
}

/// Collect user function calls inside let/let*/par-let binding RHS expressions.
[[nodiscard]] AlVal xan_collect_calls_binds(auto bs, auto fnmap, auto bnd, auto seq_p, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    const auto b = al_head(bs);
    const auto a1 = xan_collect_calls_expr(al_head(al_tail(b)), fnmap, bnd, acc);
    const auto nb = al_if(al_truthy(seq_p), [&]() { return al_put(bnd, al_head(xan_let_lhs_parts(al_head(b))), true); }, [&]() { return bnd; });
    return xan_collect_calls_binds(al_tail(bs), fnmap, nb, seq_p, a1);
  }
}

/// Collect user function calls across a list of expressions.
[[nodiscard]] AlVal xan_collect_calls_list(auto xs, auto fnmap, auto bnd, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xan_collect_calls_list(
      al_tail(xs),
      fnmap,
      bnd,
      xan_collect_calls_expr(al_head(xs), fnmap, bnd, acc)
    );
  }
}

/// Collect user function calls across all cond clause tests and bodies.
[[nodiscard]] AlVal xan_collect_calls_cond(auto cls, auto fnmap, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    return xan_collect_calls_cond(
      al_tail(cls),
      fnmap,
      bnd,
      xan_collect_calls_list(al_head(cls), fnmap, bnd, acc)
    );
  }
}

/// Collect user function calls across all case branch bodies.
[[nodiscard]] AlVal xan_collect_calls_case(auto cls, auto fnmap, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    return xan_collect_calls_case(
      al_tail(cls),
      fnmap,
      bnd,
      xan_collect_calls_list(al_tail(al_head(cls)), fnmap, bnd, acc)
    );
  }
}

/// Collect user function calls across match :when guards and bodies.
[[nodiscard]] AlVal xan_collect_calls_match(auto cls, auto fnmap, auto bnd, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    [[maybe_unused]] const auto _x_th_1 = al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xan_collect_calls_expr(al_at_c<3>(sr), fnmap, bnd, acc); }, [&]() { return acc; });
    [[maybe_unused]] const auto _x_th_2 = xan_collect_calls_list(al_at_c<4>(sr), fnmap, bnd, _x_th_1);
    return xan_collect_calls_match(al_tail(cls), fnmap, bnd, _x_th_2);
  }
}

/// Deduplicate a list of callee symbols while preserving order.
[[nodiscard]] AlVal xan_dedup_syms(auto xs, auto seen, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_has(seen, al_head(xs))) {
    return xan_dedup_syms(al_tail(xs), seen, acc);
  } else {
    return xan_dedup_syms(al_tail(xs), al_put(seen, al_head(xs), true), al_cons(al_head(xs), acc));
  }
}

/// The purity audit already rejected calls from pure functions into effectful
/// functions. Verification also skips effectful bodies, so their edges cannot
/// affect pure recursion or contract checks.
[[nodiscard]] AlVal xan_build_cg(auto defuns, auto fnmap, auto cg) {
  if (al_is_null(defuns)) {
    return cg;
  } else {
    const auto d = al_head(defuns);
    if (al_eq(al_at_c<4>(d), al_sym("effect"))) {
      return xan_build_cg(al_tail(defuns), fnmap, cg);
    } else {
      const auto nm = al_at_c<0>(d);
      const auto bnd = xan_mod_bind_syms(al_at_c<1>(d), AlMap{});
      const auto reqs = al_at_c<6>(d);
      const auto ens = al_at_c<7>(d);
      const auto decs = al_at_c<8>(d);
      const auto c0 = xan_collect_calls_list(al_at_c<9>(d), fnmap, bnd, nullptr);
      const auto c1 = al_if(al_is_null(reqs), [&]() { return c0; }, [&]() { return xan_collect_calls_list(reqs, fnmap, bnd, c0); });
      const auto c2 = al_if(al_is_null(ens), [&]() { return c1; }, [&]() { return xan_collect_calls_list(ens, fnmap, al_put(bnd, al_sym("result"), true), c1); });
      const auto c3 = al_if(al_is_null(decs), [&]() { return c2; }, [&]() { return xan_collect_calls_list(decs, fnmap, bnd, c2); });
      const auto cs = al_if(al_is_null(al_tail(c3)), [&]() { return c3; }, [&]() { return xan_dedup_syms(c3, AlMap{}, nullptr); });
      return xan_build_cg(
        al_tail(defuns),
        fnmap,
        al_if(al_is_null(cs), [&]() { return cg; }, [&]() { return al_put(cg, nm, cs); })
      );
    }
  }
}

/// Gabow's path-based SCC pass uses an explicit DFS stack with pending
/// edge lists and function-name finish markers. The active path holds vertices
/// awaiting a component and candidates holds possible component roots.
[[nodiscard]] AlVal xan_cg_trim_roots(auto candidates, auto preorder) {
  if (al_tail(al_head(candidates)) > preorder) {
    return xan_cg_trim_roots(al_tail(candidates), preorder);
  } else {
    return candidates;
  }
}

/// Pop an entire multi-node SCC off Gabow's active stack and classify every member as 'mutual.
[[nodiscard]] AlVal xan_cg_close(auto active, auto root, auto seen) {
  const auto fn = al_head(al_head(active));
  const auto rest = al_tail(active);
  const auto new_seen = al_put(seen, fn, al_sym("mutual"));
  if (al_eq(fn, root)) {
    return al_cons(rest, new_seen);
  } else {
    return xan_cg_close(rest, root, new_seen);
  }
}

/// Skip Gabow DFS when a function's outgoing edges all point to leaf functions with no outgoing edges.
[[nodiscard]] AlVal xan_cg_nonterminal_edge_p(auto edges, auto cg) {
  return al_and(
    (!al_is_null(edges)),
    [&]() -> AlVal {
      return al_or(
        al_has(cg, al_head(edges)),
        [&]() -> AlVal {
          return xan_cg_nonterminal_edge_p(al_tail(edges), cg);
        }
      );
    }
  );
}

/// A positive preorder is live only within this scan. Finished vertices
/// remain memoized as 'acyclic, 'self, or 'mutual for subsequent roots.
[[nodiscard]] AlVal xan_cg_scan(auto stack, auto cg, auto seen, auto active, auto candidates, auto preorder) {
  if (al_is_null(stack)) {
    return seen;
  } else if (al_is_null(al_head(stack))) {
    return xan_cg_scan(al_tail(stack), cg, seen, active, candidates, preorder);
  } else if (al_is_sym(al_head(stack))) {
    const auto fn = al_head(stack);
    if (!(al_eq(fn, al_head(al_head(candidates))))) {
      return xan_cg_scan(al_tail(stack), cg, seen, active, candidates, preorder);
    } else if (al_eq(fn, al_head(al_head(active)))) {
      return xan_cg_scan(
        al_tail(stack),
        cg,
        al_put(seen, fn, (al_truthy(al_member(fn, al_get(cg, fn))) ? al_sym("self") : al_sym("acyclic"))),
        al_tail(active),
        al_tail(candidates),
        preorder
      );
    } else {
      const auto closed = xan_cg_close(active, fn, seen);
      return xan_cg_scan(
        al_tail(stack),
        cg,
        al_tail(closed),
        al_head(closed),
        al_tail(candidates),
        preorder
      );
    }
  } else {
    const auto edges = al_head(stack);
    const auto fn = al_head(edges);
    const auto rest = al_cons(al_tail(edges), al_tail(stack));
    const auto index = al_get(seen, fn);
    if (al_is_int(index)) {
      return xan_cg_scan(rest, cg, seen, active, xan_cg_trim_roots(candidates, index), preorder);
    } else if (al_is_null(index)) {
      const auto outgoing = al_get(cg, fn);
      if (al_is_null(outgoing)) {
        return xan_cg_scan(rest, cg, seen, active, candidates, preorder);
      } else {
        const auto entry = al_cons(fn, preorder);
        return xan_cg_scan(
          al_cons(outgoing, al_cons(fn, rest)),
          cg,
          al_put(seen, fn, preorder),
          al_cons(entry, active),
          al_cons(entry, candidates),
          al_fx_add(preorder, int64_t{1})
        );
      }
    } else {
      return xan_cg_scan(rest, cg, seen, active, candidates, preorder);
    }
  }
}

/// Launch Gabow's path-based SCC scan from one unvisited call-graph root function.
[[nodiscard]] AlVal xan_cg_scan_root(auto fn, auto outgoing, auto cg, auto seen) {
  if (!(al_truthy(xan_cg_nonterminal_edge_p(outgoing, cg)))) {
    return seen;
  } else {
    const auto entry = al_cons(fn, int64_t{1});
    return xan_cg_scan(
      al_list(outgoing, fn),
      cg,
      al_put(seen, fn, int64_t{1}),
      al_list(entry),
      al_list(entry),
      int64_t{2}
    );
  }
}

/// Valid typed signatures always have a return annotation. Untyped functions
/// are classified on demand when verification reaches them in source order.
[[nodiscard]] AlVal xan_cg_scan_typed(auto defuns, auto cg, auto seen) {
  if (al_is_null(defuns)) {
    return seen;
  } else {
    const auto d = al_head(defuns);
    const auto fn = al_at_c<0>(d);
    const auto next = al_if((al_eq(al_at_c<4>(d), al_sym("effect")) || al_is_null(al_at_c<3>(d)) || al_has(seen, fn)), [&]() { return seen; }, [&]() { return xan_cg_scan_root(fn, al_get(cg, fn), cg, seen); });
    return xan_cg_scan_typed(al_tail(defuns), cg, next);
  }
}

