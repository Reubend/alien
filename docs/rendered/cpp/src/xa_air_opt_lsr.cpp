// [Alien pure view (cpp) | 46 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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

/// True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_cold_dom_p(int64_t b, int64_t h, auto blocks, auto idom, int64_t fuel) {
  const auto at = xa_air_blk_attrs(al_vec_ref(blocks, b));
  const auto p = al_get(idom, b);
  if (al_truthy(xa_air_opt_licm_tag_p(at, "cold")) ||
    al_truthy(xa_air_opt_licm_tag_p(at, "pwf-cold"))) {
    return true;
  } else if ((b == h) || (fuel <= int64_t{0}) || al_is_null(p) || (p == b)) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_fx_sub(fuel, int64_t{1}));
  }
}

/// Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
[[nodiscard]] AlVal xa_air_opt_loop_lsr_csp_scan(auto blocks, int64_t b, int64_t nb, int64_t i, auto insts, int64_t ni) {
  if (i < ni) {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)));
    return al_and(
      (!(al_equal(op, "h.catch.enter") ||
        al_equal(op, "h.arena.enter") ||
        al_equal(op, "h.arena.exit"))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_fx_add(i, int64_t{1}), insts, ni);
      }
    );
  } else if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    return al_and(
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler")))),
      [&]() -> AlVal {
        return xa_air_opt_loop_lsr_csp_scan(
          blocks,
          al_fx_add(b, int64_t{1}),
          nb,
          int64_t{0},
          is,
          al_len(is)
        );
      }
    );
  }
}

/// Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_reg_bit(auto r) {
  if (al_equal(r, "rax")) {
    return int64_t{1};
  } else if (al_equal(r, "rcx")) {
    return int64_t{2};
  } else if (al_equal(r, "rdx")) {
    return int64_t{4};
  } else if (al_equal(r, "rsi")) {
    return int64_t{8};
  } else if (al_equal(r, "rdi")) {
    return int64_t{16};
  } else if (al_equal(r, "r8")) {
    return int64_t{32};
  } else if (al_equal(r, "r9")) {
    return int64_t{64};
  } else if (al_equal(r, "r10")) {
    return int64_t{128};
  } else {
    return int64_t{0};
  }
}

/// Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_regs_mask(auto rs, int64_t m) {
  if (al_eq(rs, al_sym("all"))) {
    return int64_t{255};
  } else if (al_is_null(rs) || (m == int64_t{255})) {
    return m;
  } else {
    return xa_air_opt_loop_lsr_regs_mask(
      al_tail(rs),
      (m | xa_air_opt_loop_lsr_reg_bit(al_head(rs)))
    );
  }
}

/// Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_pop8(int64_t m, int64_t acc) {
  if (m == int64_t{0}) {
    return acc;
  } else {
    return xa_air_opt_loop_lsr_pop8((m & al_fx_sub(m, int64_t{1})), al_fx_add(acc, int64_t{1}));
  }
}

/// Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
/// only in `cold` blocks of CSP-eligible functions.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inst_clob_mask(auto ins, auto csp_here) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto ln = al_len(op);
  const auto c0 = al_if((ln > int64_t{0}), [&]() { return al_at_c<0>(op); }, [&]() { return int64_t{0}; });
  if (c0 == int64_t{108}) {
    const auto c2 = al_if((ln > int64_t{2}), [&]() { return al_at_c<2>(op); }, [&]() { return int64_t{0}; });
    if ((c2 == int64_t{105}) &&
      al_equal(op, "l.isa") &&
      al_truthy([&]() -> AlVal {
        const auto ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
        return (al_is_pair(ka) && (al_equal(al_tail(ka), "a64-hvc0") || al_equal(al_tail(ka), "a64-smc0")));
      }())) {
      return int64_t{255};
    } else {
      return xa_air_opt_loop_lsr_regs_mask(
        xa_be_x64_mir_l_clobbers(op, c2, xa_air_inst_args(ins), al_sym("all")),
        int64_t{0}
      );
    }
  } else if (c0 == int64_t{118}) {
    return int64_t{0};
  } else if (c0 == int64_t{104}) {
    const auto info = xa_air_op_info(op);
    if (al_is_null(info) || (!((al_nth(int64_t{5}, info) & int64_t{497}) == int64_t{0}))) {
      return int64_t{255};
    } else {
      return int64_t{0};
    }
  } else if (c0 == int64_t{99}) {
    if (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw") || al_equal(op, "call.clo")) {
      return int64_t{255};
    } else if (al_equal(op, "call.rt")) {
      const auto as = xa_air_inst_args(ins);
      const auto nm = xa_air_v_callee_name(as);
      const auto na = xa_list_len(as);
      const auto nd = xa_list_len(xa_air_inst_dsts(ins));
      if (al_equal(nm, "rt_w1d_hash_seed") && (na == int64_t{1}) && (nd == int64_t{1})) {
        return int64_t{0};
      } else if ((al_equal(nm, "rt_w1d_in_nursery") || al_equal(nm, "rt_w1d_vec_writable")) &&
        (na == int64_t{2}) &&
        (nd == int64_t{1})) {
        return int64_t{128};
      } else if (al_truthy(csp_here) &&
        (!(al_is_str(nm) && al_truthy(xa_be_x64_rt_nogc_p(nm)))) &&
        (!(al_truthy(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins)))))) {
        return int64_t{0};
      } else {
        return int64_t{255};
      }
    } else if (al_truthy(csp_here) && (al_equal(op, "call") || al_equal(op, "call.u"))) {
      return int64_t{0};
    } else {
      return int64_t{255};
    }
  } else {
    return int64_t{255};
  }
}

/// Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_clob(auto bids, auto fn, auto blocks, auto csp, int64_t mask, int64_t i, auto insts, int64_t ni, auto csp_here) {
  if (mask == int64_t{255}) {
    return int64_t{8};
  } else if (i < ni) {
    return xa_air_opt_loop_lsr_clob(
      bids,
      fn,
      blocks,
      csp,
      (mask | xa_air_opt_loop_lsr_inst_clob_mask(al_vec_ref(insts, i), csp_here)),
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      csp_here
    );
  } else if (al_is_null(bids)) {
    return xa_air_opt_loop_lsr_pop8(mask, int64_t{0});
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold");
    const auto fa = xa_air_fn_attrs(fn);
    const auto is = xa_air_blk_insts(blk);
    const auto csp1 = [&]() -> AlVal {
      if (al_truthy(dc) && al_eq(csp, al_sym("unk"))) {
        return al_and(
          (!(al_truthy(xa_air_opt_licm_tag_p(fa, "isr")))),
          [&]() -> AlVal {
            return al_and(
              (!(al_truthy(xa_air_opt_licm_tag_p(fa, "acr-preempt")))),
              [&]() -> AlVal {
                return xa_air_opt_loop_lsr_csp_scan(
                  blocks,
                  int64_t{0},
                  al_len(blocks),
                  int64_t{0},
                  nullptr,
                  int64_t{0}
                );
              }
            );
          }
        );
      } else {
        return csp;
      }
    }();
    return xa_air_opt_loop_lsr_clob(
      al_tail(bids),
      fn,
      blocks,
      csp1,
      mask,
      int64_t{0},
      is,
      al_len(is),
      al_and(dc, [&]() -> AlVal { return csp1; })
    );
  }
}

/// True when AIR type `ty` occupies a GPR (`'gp` class or materialized `b1`; excludes FP and SIMD).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_gp_ty_p(auto ty) {
  return (al_eq(xa_air_opt_licm_rclass(ty), al_sym("gp")) || al_equal(ty, "b1"));
}

/// Number of GPR-occupying header parameters in `ps` (includes materialized `b1`; excludes FP and SIMD).
[[nodiscard]] int64_t xa_air_opt_loop_lsr_hdr_gp(auto ps, int64_t n) {
  if (al_is_null(ps)) {
    return n;
  } else {
    return xa_air_opt_loop_lsr_hdr_gp(
      al_tail(ps),
      al_if(al_truthy(xa_air_opt_loop_lsr_gp_ty_p(al_nth(int64_t{1}, al_head(ps)))), [&]() { return al_fx_add(n, int64_t{1}); }, [&]() { return n; })
    );
  }
}

/// Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_canon_var(auto vn, auto fx, int64_t d) {
  const auto ins = al_if((d >= int64_t{8}), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_def(vn, fx); });
  if (al_is_null(ins)) {
    return vn;
  } else {
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(as) &&
      al_truthy(xa_air_opt_licm_var_p(al_head(as))) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.copy") ||
        al_equal(op, "h.refine"))) {
      return xa_air_opt_loop_lsr_canon_var(
        al_nth(int64_t{1}, al_head(as)),
        fx,
        al_fx_add(d, int64_t{1})
      );
    } else {
      return vn;
    }
  }
}

/// True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
[[nodiscard]] AlVal xa_air_opt_loop_lsr_remat_p(auto ins) {
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        const auto as = xa_air_inst_args(ins);
        return al_or(
          al_and(
            al_equal(op, "h.const"),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(as),
                [&]() -> AlVal {
                  return al_and(
                    al_is_pair(al_head(as)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto tg = al_head(al_head(as));
                        return (al_eq(tg, al_sym("imm-nil")) ||
                          al_eq(tg, al_sym("imm-t")) ||
                          (al_eq(tg, al_sym("imm-i")) &&
                            al_is_int(al_nth(int64_t{1}, al_head(as))) &&
                            (al_nth(int64_t{1}, al_head(as)) >= int64_t{-268435456}) &&
                            (al_nth(int64_t{1}, al_head(as)) < int64_t{268435456})));
                      }();
                    }
                  );
                }
              );
            }
          ),
          [&]() -> AlVal {
            return al_and(al_equal(op, "l.add"), [&]() -> AlVal { return xa_air_opt_licm_no_vars_p(as); });
          }
        );
      }();
    }
  );
}

/// Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_succs_ops(auto ops, auto blkidx, auto seen, auto acc) {
  if (al_is_null(ops)) {
    return al_cons(seen, acc);
  } else {
    const auto a = al_head(ops);
    const auto bn = [&]() -> AlVal {
      if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, a);
      } else if (al_is_pair(a) &&
        al_eq(al_head(a), al_sym("sw-arm")) &&
        al_is_pair(al_nth(int64_t{2}, a)) &&
        al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
        return al_nth(int64_t{1}, al_nth(int64_t{2}, a));
      } else {
        return nullptr;
      }
    }();
    const auto tid = al_if(al_is_null(bn), [&]() { return nullptr; }, [&]() { return al_get(blkidx, bn); });
    if (al_is_int(tid) && (!(al_has(seen, tid)))) {
      return xa_air_opt_loop_lsr_succs_ops(
        al_tail(ops),
        blkidx,
        al_put(seen, tid, true),
        al_cons(tid, acc)
      );
    } else {
      return xa_air_opt_loop_lsr_succs_ops(al_tail(ops), blkidx, seen, acc);
    }
  }
}

/// Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_blk_succs(auto blk, auto blkidx, int64_t i, std::vector<AlVal> insts, int64_t ni, auto seen, auto acc) {
  if (i < ni) {
    const auto r = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, seen, acc);
    return xa_air_opt_loop_lsr_blk_succs(
      blk,
      blkidx,
      al_fx_add(i, int64_t{1}),
      insts,
      ni,
      al_head(r),
      al_tail(r)
    );
  } else {
    const auto tm = xa_air_blk_term(blk);
    if (al_is_null(tm)) {
      return acc;
    } else {
      return al_tail(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(tm), blkidx, seen, acc));
    }
  }
}

/// Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_add_unseen(auto ss, auto wl, auto reach) {
  if (al_is_null(ss)) {
    return al_cons(wl, reach);
  } else if (al_has(reach, al_head(ss))) {
    return xa_air_opt_loop_lsr_add_unseen(al_tail(ss), wl, reach);
  } else {
    return xa_air_opt_loop_lsr_add_unseen(
      al_tail(ss),
      al_cons(al_head(ss), wl),
      al_put(reach, al_head(ss), true)
    );
  }
}

/// Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_reach(auto wl, auto blocks, auto blkidx, auto reach, auto succ_m, int64_t cap) {
  if (al_len(reach) > cap) {
    return nullptr;
  } else if (al_is_null(wl)) {
    return al_cons(reach, succ_m);
  } else {
    const auto b = al_head(wl);
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto ss = xa_air_opt_loop_lsr_blk_succs(blk, blkidx, int64_t{0}, is, al_len(is), AlMap{}, nullptr);
    const auto pr = xa_air_opt_loop_lsr_add_unseen(ss, al_tail(wl), reach);
    return xa_air_opt_loop_lsr_reach(
      al_head(pr),
      blocks,
      blkidx,
      al_tail(pr),
      al_put(succ_m, b, ss),
      cap
    );
  }
}

/// Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_rev_reach(auto rpo, auto reach, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else if (al_has(reach, al_head(rpo))) {
    return xa_air_opt_loop_lsr_rev_reach(al_tail(rpo), reach, al_cons(al_head(rpo), acc));
  } else {
    return xa_air_opt_loop_lsr_rev_reach(al_tail(rpo), reach, acc);
  }
}

/// Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_ops_uses(auto ops, auto defs, auto uses) {
  if (al_is_null(ops)) {
    return uses;
  } else {
    const auto a = al_head(ops);
    if (al_truthy(xa_air_opt_licm_var_p(a))) {
      const auto vn = al_nth(int64_t{1}, a);
      return xa_air_opt_loop_lsr_ops_uses(
        al_tail(ops),
        defs,
        al_if((al_has(defs, vn) || al_has(uses, vn)), [&]() { return uses; }, [&]() { return al_put(uses, vn, true); })
      );
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
      return xa_air_opt_loop_lsr_ops_uses(
        xa_append_fast(al_nth(int64_t{2}, a), al_tail(ops)),
        defs,
        uses
      );
    } else if (al_is_pair(a) &&
      al_eq(al_head(a), al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, a)) &&
      al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
      return xa_air_opt_loop_lsr_ops_uses(
        xa_append_fast(al_nth(int64_t{2}, al_nth(int64_t{2}, a)), al_tail(ops)),
        defs,
        uses
      );
    } else {
      return xa_air_opt_loop_lsr_ops_uses(al_tail(ops), defs, uses);
    }
  }
}

/// Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_blk_ud(std::vector<AlVal> insts, int64_t i, int64_t ni, auto uses, auto defs) {
  if (i >= ni) {
    return al_cons(uses, defs);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto u1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(ins), defs, uses);
    const auto d1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), nullptr), defs);
    return xa_air_opt_loop_lsr_blk_ud(insts, al_fx_add(i, int64_t{1}), ni, u1, d1);
  }
}

/// Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_ud_map(auto rbids, auto blocks, auto acc) {
  if (al_is_null(rbids)) {
    return acc;
  } else {
    const auto b = al_head(rbids);
    const auto blk = al_vec_ref(blocks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto pd = xa_air_opt_licm_name_set(
      xa_air_opt_licm_dst_list(xa_air_blk_params(blk), nullptr),
      AlMap{}
    );
    const auto ud = xa_air_opt_loop_lsr_blk_ud(is, int64_t{0}, al_len(is), AlMap{}, pd);
    const auto u2 = al_if(al_is_null(tm), [&]() { return al_head(ud); }, [&]() { return xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(tm), al_tail(ud), al_head(ud)); });
    return xa_air_opt_loop_lsr_ud_map(
      al_tail(rbids),
      blocks,
      al_put(acc, b, al_cons(u2, al_tail(ud)))
    );
  }
}

/// Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_succs_in(auto ss, auto lin, auto defs, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    const auto li = al_get(lin, al_head(ss));
    return xa_air_opt_loop_lsr_succs_in(
      al_tail(ss),
      lin,
      defs,
      al_if(al_is_null(li), [&]() { return acc; }, [&]() { return xa_air_opt_licm_lv_union(al_map_keys(li), li, defs, acc); })
    );
  }
}

/// One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_live_pass(auto rbids, auto ud_m, auto succ_m, auto lin, auto chg) {
  if (al_is_null(rbids)) {
    return al_cons(lin, chg);
  } else {
    const auto b = al_head(rbids);
    const auto ud = al_get(ud_m, b);
    const auto old = al_get(lin, b);
    const auto in1 = xa_air_opt_loop_lsr_succs_in(al_get(succ_m, b), lin, al_tail(ud), al_head(ud));
    const auto grew = (al_is_null(old) || (!(al_len(in1) == al_len(old))));
    return xa_air_opt_loop_lsr_live_pass(
      al_tail(rbids),
      ud_m,
      succ_m,
      al_put(lin, b, in1),
      al_or(chg, [&]() -> AlVal { return grew; })
    );
  }
}

/// Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
// local
[[nodiscard]] AlVal xa_air_opt_loop_lsr_live_fix(auto rbids, auto ud_m, auto succ_m, auto lin, int64_t k, int64_t lim) {
  const auto r = xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (k >= lim) {
    return nullptr;
  } else {
    return xa_air_opt_loop_lsr_live_fix(
      rbids,
      ud_m,
      succ_m,
      al_head(r),
      al_fx_add(k, int64_t{1}),
      lim
    );
  }
}

/// Counts distinct canonicalized non-rematerializable GPR values in `ks` defined outside loop `lp`.
/// Materialized `b1` values occupy `raw-int` GPRs across the loop (only intra-block flag-resident compares stay in
/// RFLAGS, and those are defined inside `lp` rather than crossing from outside `lp` into header `h`).
// local
[[nodiscard]] int64_t xa_air_opt_loop_lsr_count_gp(auto ks, auto lp, auto fx, auto inv) {
  if (al_is_null(ks)) {
    return al_len(inv);
  } else {
    const auto u = xa_air_opt_loop_lsr_canon_var(al_head(ks), fx, int64_t{0});
    const auto vt = al_at_c<2>(fx);
    const auto st = [&]() -> AlVal {
      if ((!(al_has(inv, u))) &&
        al_truthy(xa_air_opt_loop_lsr_gp_ty_p(xa_air_opt_licm_type_of(u, vt)))) {
        return xa_air_opt_licm_site(u, vt, al_at_c<0>(fx));
      } else {
        return nullptr;
      }
    }();
    const auto add = (al_is_pair(st) &&
      (!(al_has(al_at_c<1>(lp), al_nth(int64_t{0}, st)))) &&
      (!(al_truthy(xa_air_opt_loop_lsr_remat_p(al_nth(int64_t{1}, st))))));
    return xa_air_opt_loop_lsr_count_gp(
      al_tail(ks),
      lp,
      fx,
      al_if(al_truthy(add), [&]() { return al_put(inv, u, true); }, [&]() { return inv; })
    );
  }
}

/// Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
/// Fails closed to 8 if the reachable CFG exceeds the liveness budget.
[[nodiscard]] int64_t xa_air_opt_loop_lsr_inv_gp(auto lp, auto fx) {
  const auto h = al_at_c<0>(lp);
  const auto blocks = al_at_c<0>(fx);
  const auto blkidx = al_at_c<1>(fx);
  const auto rr = xa_air_opt_loop_lsr_reach(
    al_list(h),
    blocks,
    blkidx,
    al_put(AlMap{}, h, true),
    AlMap{},
    int64_t{512}
  );
  if (al_is_null(rr)) {
    return int64_t{8};
  } else {
    const auto rb0 = xa_air_opt_loop_lsr_rev_reach(al_at_c<4>(fx), al_head(rr), nullptr);
    const auto rbids = al_if((xa_list_len(rb0) == al_len(al_head(rr))), [&]() { return rb0; }, [&]() { return al_map_keys(al_head(rr)); });
    const auto ud_m = xa_air_opt_loop_lsr_ud_map(rbids, blocks, AlMap{});
    const auto lin = xa_air_opt_loop_lsr_live_fix(rbids, ud_m, al_tail(rr), AlMap{}, int64_t{0}, int64_t{32});
    if (al_is_null(lin)) {
      return int64_t{8};
    } else {
      const auto lh = al_get(lin, h);
      if (al_is_null(lh)) {
        return int64_t{0};
      } else {
        return xa_air_opt_loop_lsr_count_gp(al_map_keys(lh), lp, fx, AlMap{});
      }
    }
  }
}

/// Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
[[nodiscard]] AlVal xa_air_opt_r4_m4b_pre_loop(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r4_m4b_pre_loop(
      al_tail(fns),
      al_cons(xa_air_m4b_opt_l_fn_pre(al_head(fns)), acc)
    );
  }
}

/// Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
// local
[[nodiscard]] AlVal xa_air_opt_r4_m4b_post_loop(auto fns, auto ro_fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_r4_m4b_post_loop(
      al_tail(fns),
      ro_fns,
      al_cons(xa_air_m4b_opt_l_fn_post_ro(al_head(fns), ro_fns), acc)
    );
  }
}

/// Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
/// printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
[[nodiscard]] AlVal xa_air_opt_ptw_order_dump(auto src) {
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return al_tail(pr);
  } else {
    const auto m = al_tail(pr);
    const auto nm = xa_air_mod_name(m);
    const auto md = xa_air_mod_data(m);
    const auto at = xa_air_mod_attrs(m);
    const auto fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(m), md);
    const auto sp = xa_air_opt_l_fns_pre_loop(fns0, nullptr);
    const auto mp = xa_air_opt_r4_m4b_pre_loop(fns0, nullptr);
    const auto so = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(sp, md), md);
    const auto m0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(mp, md), md)));
    const auto mo = xa_air_opt_r2_post_mod_data(
      xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(m0, xa_air_pwf_ro_fns(m0, AlMap{}), nullptr)),
      md
    );
    return al_list(
      xa_air_print_mod(xa_air_mk_mod(nm, md, sp, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, mp, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, so, at)),
      xa_air_print_mod(xa_air_mk_mod(nm, md, mo, at))
    );
  }
}

/// Collect `sb-m` (`var -> t` for `(l.tc.load (type i64) (sym sandbox))`) and `cmp-m` (`var -> 'f|'t` for `==2` / `!=2`).
// local
[[nodiscard]] AlVal xa_air_nosb2_scan_insts(auto insts, int64_t i, int64_t n, auto sb_m, auto cmp_m) {
  if (i >= n) {
    return al_cons(sb_m, cmp_m);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_truthy(xa_air_opt_licm_sandbox_tc_p(op, as))) {
      return xa_air_nosb2_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        al_put(sb_m, xa_air_v_dst_name(al_head(ds)), true),
        cmp_m
      );
    } else if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_truthy([&]() -> AlVal {
        const auto a0 = al_nth(int64_t{0}, as);
        const auto a1 = al_nth(int64_t{1}, as);
        return ((al_eq(xa_air_v_op_tag(a0), al_sym("var")) &&
            al_has(sb_m, xa_air_v_op_arg1(a0)) &&
            al_eq(xa_air_v_op_tag(a1), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(a1), int64_t{2})) ||
          (al_eq(xa_air_v_op_tag(a1), al_sym("var")) &&
            al_has(sb_m, xa_air_v_op_arg1(a1)) &&
            al_eq(xa_air_v_op_tag(a0), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(a0), int64_t{2})));
      }())) {
      return xa_air_nosb2_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        sb_m,
        al_put(cmp_m, xa_air_v_dst_name(al_head(ds)), (al_equal(op, "l.eq") ? al_sym("f") : true))
      );
    } else {
      return xa_air_nosb2_scan_insts(insts, al_fx_add(i, int64_t{1}), n, sb_m, cmp_m);
    }
  }
}

/// Scan all blocks of a function for `sandbox == 2` / `sandbox != 2` comparisons (two passes handle reverse block order).
// local
[[nodiscard]] AlVal xa_air_nosb2_scan_blks(auto blks, int64_t b, int64_t nb, auto sb_m, auto cmp_m) {
  if (b >= nb) {
    return al_cons(sb_m, cmp_m);
  } else {
    const auto is = xa_air_blk_insts(al_vec_ref(blks, b));
    const auto r = xa_air_nosb2_scan_insts(is, int64_t{0}, al_len(is), sb_m, cmp_m);
    return xa_air_nosb2_scan_blks(blks, al_fx_add(b, int64_t{1}), nb, al_head(r), al_tail(r));
  }
}

/// Rewrite `l.eq/l.ne sb 2` instructions to constant comparisons (`0 == 1` / `0 == 0`) for any non-branch uses (e.g. `l.select`).
// local
[[nodiscard]] AlVal xa_air_nosb2_rw_insts(auto insts, int64_t i, int64_t n, auto cmp_m, auto acc, auto chg) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto k = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return al_get(cmp_m, xa_air_v_dst_name(al_head(ds))); }, [&]() { return nullptr; });
    if (al_is_null(k)) {
      return xa_air_nosb2_rw_insts(insts, al_fx_add(i, int64_t{1}), n, cmp_m, al_cons(ins, acc), chg);
    } else {
      const auto nins = xa_air_mk_inst(
        ds,
        "l.eq",
        al_list(
          al_list(al_sym("imm-i"), int64_t{0}),
          al_list(al_sym("imm-i"), (al_eq(k, true) ? int64_t{0} : int64_t{1}))
        ),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
      return xa_air_nosb2_rw_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cmp_m,
        al_cons(nins, acc),
        true
      );
    }
  }
}

/// Rewrite `(br c t-tgt f-tgt)` to `(jump f-tgt)` / `(jump t-tgt)` when `c` is in `cmp-m` (strict 3-arg `br` arity check).
// local
[[nodiscard]] AlVal xa_air_nosb2_rw_term(auto tm, auto cmp_m) {
  if (al_is_null(tm) || (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
    return al_cons(tm, nullptr);
  } else {
    const auto as = xa_air_term_args(tm);
    const auto ok3 = (al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_pair(al_tail(al_tail(as))) &&
      al_is_null(al_tail(al_tail(al_tail(as)))));
    const auto c = al_if(al_truthy(ok3), [&]() { return al_head(as); }, [&]() { return nullptr; });
    const auto k = al_if(((!al_is_null(c)) && al_eq(xa_air_v_op_tag(c), al_sym("var"))), [&]() { return al_get(cmp_m, xa_air_v_op_arg1(c)); }, [&]() { return nullptr; });
    if (al_is_null(k)) {
      return al_cons(tm, nullptr);
    } else {
      return al_cons(xa_air_mk_term(
        "jump",
        al_list(al_if(al_eq(k, true), [&]() { return al_nth(int64_t{1}, as); }, [&]() { return al_nth(int64_t{2}, as); })),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
      ), true);
    }
  }
}

/// Rewrite all blocks of `fn` using `cmp-m`.
// local
[[nodiscard]] AlVal xa_air_nosb2_rw_blks(auto blks, int64_t b, int64_t nb, auto cmp_m, auto acc, auto chg) {
  if (b >= nb) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), chg);
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto is = xa_air_blk_insts(blk);
    const auto ri = xa_air_nosb2_rw_insts(is, int64_t{0}, al_len(is), cmp_m, nullptr, nullptr);
    const auto rt = xa_air_nosb2_rw_term(xa_air_blk_term(blk), cmp_m);
    const auto c1 = al_or(al_tail(ri), [&]() -> AlVal { return al_tail(rt); });
    const auto nb1 = [&]() -> AlVal {
      if (al_truthy(c1)) {
        return xa_air_mk_blk(
          b,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          al_head(ri),
          al_head(rt),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_nosb2_rw_blks(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      cmp_m,
      al_cons(nb1, acc),
      al_or(chg, [&]() -> AlVal { return c1; })
    );
  }
}

/// Fold `(l.tc.load sandbox) == 2` -> false in one AIR-L function, then clean up CFG & dead code.
[[nodiscard]] AlVal xa_air_opt_no_sb2_fn(auto fn) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  const auto s0 = xa_air_nosb2_scan_blks(blks, int64_t{0}, nb, AlMap{}, AlMap{});
  const auto s1 = al_if((al_len(al_head(s0)) == int64_t{0}), [&]() { return s0; }, [&]() { return xa_air_nosb2_scan_blks(blks, int64_t{0}, nb, al_head(s0), al_tail(s0)); });
  const auto cmp_m = al_tail(s1);
  if (al_len(cmp_m) == int64_t{0}) {
    return fn;
  } else {
    const auto rw = xa_air_nosb2_rw_blks(blks, int64_t{0}, nb, cmp_m, nullptr, nullptr);
    if (!al_truthy(al_tail(rw))) {
      return fn;
    } else {
      return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, al_head(rw)));
    }
  }
}

/// Fold `(l.tc.load sandbox) == 2` -> false across a list of AIR-L functions.
[[nodiscard]] AlVal xa_air_opt_no_sb2_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_no_sb2_fns(al_tail(fns), al_cons(xa_air_opt_no_sb2_fn(al_head(fns)), acc));
  }
}

/// Public entry: fold unreachable `sandbox == 2` checks across a non-JIT, non-sandbox AIR-L module.
[[nodiscard]] AlVal xa_air_opt_no_sb2_mod(auto lmod) {
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    xa_air_opt_no_sb2_fns(xa_air_mod_funcs(lmod), nullptr),
    xa_air_mod_attrs(lmod)
  );
}

/// True when any block in `blks[b..nb)` carries the `"loop-header"` attribute (shared R3/R5 fast guard).
[[nodiscard]] bool xa_air_r5_has_lh_p(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "loop-header"))) {
    return true;
  } else {
    return xa_air_r5_has_lh_p(blks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Allocation-free tail-recursive check whether operand list `ops` references SSA variable `pnm`.
[[nodiscard]] bool xa_air_r5ub_ops_has_var(auto ops, auto pnm) {
  if (al_is_null(ops)) {
    return false;
  } else {
    const auto a = al_head(ops);
    const auto tg = xa_air_v_op_tag(a);
    if (al_eq(tg, al_sym("var")) && al_equal(xa_air_v_op_arg1(a), pnm)) {
      return true;
    } else if (al_eq(tg, al_sym("blk-ref"))) {
      return xa_air_r5ub_ops_has_var(xa_append_fast(xa_air_v_op_arg2(a), al_tail(ops)), pnm);
    } else if (al_eq(tg, al_sym("sw-arm"))) {
      return xa_air_r5ub_ops_has_var(al_cons(al_nth(int64_t{2}, a), al_tail(ops)), pnm);
    } else {
      return xa_air_r5ub_ops_has_var(al_tail(ops), pnm);
    }
  }
}

/// True when `iv[i..n)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
// local
[[nodiscard]] bool xa_air_r5_iv_has_lenload_p(std::vector<AlVal> iv, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.load") &&
      (xa_list_len(as) == int64_t{3}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
      return true;
    } else {
      return xa_air_r5_iv_has_lenload_p(iv, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// True when any block in `blks[b..nb)` contains an `(l.load (type i64) _ (i 3))` vector-length load.
[[nodiscard]] bool xa_air_r5_has_lenload_p(std::vector<AlVal> blks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else {
    const auto iv = xa_air_blk_insts(al_vec_ref(blks, b));
    if (xa_air_r5_iv_has_lenload_p(iv, int64_t{0}, al_len(iv))) {
      return true;
    } else {
      return xa_air_r5_has_lenload_p(blks, al_fx_add(b, int64_t{1}), nb);
    }
  }
}

/// Single-pass opcode bitmask scan for `xa-air-opt-r5-post-fn` fast-path guards (zero map allocations).
/// Bits: 1=loop-header, 2=l.load i64 3, 4=l.sar, 8=l.shl, 16=l.ult, 32=l.ge -2^31, 64=trunc/sext/loadx/storex, 128=cold.
// local
[[nodiscard]] int64_t xa_air_r5_scan_iv(std::vector<AlVal> iv, int64_t i, int64_t n, int64_t fl) {
  if ((i >= n) || ((fl & int64_t{126}) == int64_t{126})) {
    return fl;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    const auto f1 = [&]() -> AlVal {
      if (al_equal(op, "l.sar")) {
        return (fl | int64_t{4});
      } else if (al_equal(op, "l.shl")) {
        return (fl | int64_t{8});
      } else if (al_equal(op, "l.ult")) {
        return (fl | int64_t{16});
      } else if (al_equal(op, "l.trunc") ||
        al_equal(op, "l.sext") ||
        al_equal(op, "l.loadx") ||
        al_equal(op, "l.storex")) {
        return (fl | int64_t{64});
      } else if (al_equal(op, "l.load") &&
        (xa_list_len(as) == int64_t{3}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
        al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), "i64") &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{3})) {
        return (fl | int64_t{2});
      } else if (al_equal(op, "l.ge") &&
        (xa_list_len(as) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{-2147483648})) {
        return (fl | int64_t{32});
      } else {
        return fl;
      }
    }();
    return xa_air_r5_scan_iv(iv, al_fx_add(i, int64_t{1}), n, f1);
  }
}

/// Accumulate `xa-air-r5-scan-iv` bits plus `"loop-header"` (1) and `"cold"` (128) across `blks[b..nb)`.
[[nodiscard]] int64_t xa_air_r5_scan_flags(std::vector<AlVal> blks, int64_t b, int64_t nb, int64_t fl) {
  if ((b >= nb) || (fl == int64_t{255})) {
    return fl;
  } else {
    const auto blk = al_vec_ref(blks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto iv = xa_air_blk_insts(blk);
    const auto f1 = al_if(al_truthy(xa_air_v_has_attr_p(at, "loop-header")), [&]() { return (fl | int64_t{1}); }, [&]() { return fl; });
    const auto f2 = al_if(al_truthy(xa_air_v_has_attr_p(at, "cold")), [&]() { return (f1 | int64_t{128}); }, [&]() { return f1; });
    return xa_air_r5_scan_flags(
      blks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_r5_scan_iv(iv, int64_t{0}, al_len(iv), f2)
    );
  }
}

/// Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
// local
[[nodiscard]] bool xa_air_r3db_iv_ok_p(std::vector<AlVal> iv, int64_t i, int64_t n, auto mode) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(iv, i);
    const auto op = al_str(xa_air_inst_op(ins));
    if ((al_len(op) >= int64_t{2}) && al_equal(al_sub(op, int64_t{0}, int64_t{2}), "v.")) {
      return false;
    } else if (al_eq(mode, al_sym("fast"))) {
      return xa_air_r3db_iv_ok_p(iv, al_fx_add(i, int64_t{1}), n, mode);
    } else {
      const auto info = xa_air_op_info(op);
      if (al_is_null(info) ||
        al_truthy(xa_air_v_any_call_op_p(op)) ||
        al_equal(op, "l.ult") ||
        (!((al_nth(int64_t{4}, info) & int64_t{510}) == int64_t{0})) ||
        (!((al_nth(int64_t{5}, info) & int64_t{2031}) == int64_t{0}))) {
        return false;
      } else {
        return xa_air_r3db_iv_ok_p(iv, al_fx_add(i, int64_t{1}), n, mode);
      }
    }
  }
}

/// Pushes target block indices from terminator operand list `as` onto `wl`.
// local
[[nodiscard]] AlVal xa_air_r3db_targs(auto as, auto bi, auto wl) {
  if (al_is_null(as)) {
    return wl;
  } else if (al_is_pair(al_head(as)) && al_eq(al_head(al_head(as)), al_sym("blk-ref"))) {
    const auto ti = al_get(bi, al_nth(int64_t{1}, al_head(as)));
    return xa_air_r3db_targs(
      al_tail(as),
      bi,
      al_if(al_is_null(ti), [&]() { return wl; }, [&]() { return al_cons(ti, wl); })
    );
  } else if (al_is_pair(al_head(as)) && al_eq(al_head(al_head(as)), al_sym("sw-arm"))) {
    return xa_air_r3db_targs(al_cons(al_nth(int64_t{2}, al_head(as)), al_tail(as)), bi, wl);
  } else {
    return xa_air_r3db_targs(al_tail(as), bi, wl);
  }
}

/// Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
// local
[[nodiscard]] bool xa_air_r3db_reach_ok_p(auto wl, auto seen, std::vector<AlVal> blocks, auto bi, auto mode) {
  if (al_is_null(wl)) {
    return true;
  } else if (al_has(seen, al_head(wl))) {
    return xa_air_r3db_reach_ok_p(al_tail(wl), seen, blocks, bi, mode);
  } else {
    const auto b = al_head(wl);
    const auto blk = al_vec_ref(blocks, b);
    const auto iv = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    if (!(xa_air_r3db_iv_ok_p(iv, int64_t{0}, al_len(iv), mode))) {
      return false;
    } else if (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) {
      return xa_air_r3db_reach_ok_p(
        xa_air_r3db_targs(xa_air_term_args(tm), bi, al_tail(wl)),
        al_put(seen, b, true),
        blocks,
        bi,
        mode
      );
    } else if (al_equal(top, "ret") ||
      al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      (al_eq(mode, al_sym("fast")) && (al_equal(top, "trap") || al_equal(top, "unreachable")))) {
      return xa_air_r3db_reach_ok_p(al_tail(wl), al_put(seen, b, true), blocks, bi, mode);
    } else {
      return false;
    }
  }
}

/// Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
// local
[[nodiscard]] AlVal xa_air_r3db_scan(std::vector<AlVal> blocks, int64_t d, int64_t nb, auto bi, auto acc, auto chg) {
  if (d >= nb) {
    return al_cons(al_if(al_truthy(chg), [&]() { return xa_air_list_to_vec(al_reverse(acc)); }, [&]() { return blocks; }), chg);
  } else {
    const auto blk = al_vec_ref(blocks, d);
    const auto tm = xa_air_blk_term(blk);
    const auto tas = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto r1 = [&]() -> AlVal {
      if ((!al_is_null(tm)) &&
        al_equal(al_str(xa_air_term_op(tm)), "br") &&
        (xa_list_len(tas) == int64_t{3}) &&
        al_is_null(xa_air_term_attrs(tm))) {
        return al_nth(int64_t{1}, tas);
      } else {
        return nullptr;
      }
    }();
    const auto r2 = al_if(al_is_null(r1), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, tas); });
    const auto si = al_if((al_is_pair(r1) && al_eq(al_head(r1), al_sym("blk-ref"))), [&]() { return al_get(bi, al_nth(int64_t{1}, r1)); }, [&]() { return nullptr; });
    const auto ti = [&]() -> AlVal {
      if (al_is_pair(r2) &&
        al_eq(al_head(r2), al_sym("blk-ref")) &&
        al_is_null(al_nth(int64_t{2}, r2))) {
        return al_get(bi, al_nth(int64_t{1}, r2));
      } else {
        return nullptr;
      }
    }();
    const auto tb = al_if(((!al_is_null(si)) && (!al_is_null(ti)) && (!(ti == d)) && (!(si == d)) && (!(ti == si))), [&]() { return al_vec_ref(blocks, ti); }, [&]() { return nullptr; });
    const auto ttm = [&]() -> AlVal {
      if ((!al_is_null(tb)) &&
        al_is_null(xa_air_blk_params(tb)) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "lv-wdisp")))) &&
        xa_air_r3db_iv_ok_p(
          xa_air_blk_insts(tb),
          int64_t{0},
          al_len(xa_air_blk_insts(tb)),
          al_sym("slow")
        )) {
        return xa_air_blk_term(tb);
      } else {
        return nullptr;
      }
    }();
    const auto ttas = [&]() -> AlVal {
      if ((!al_is_null(ttm)) &&
        al_equal(al_str(xa_air_term_op(ttm)), "br") &&
        (xa_list_len(xa_air_term_args(ttm)) == int64_t{3}) &&
        al_is_null(xa_air_term_attrs(ttm))) {
        return xa_air_term_args(ttm);
      } else {
        return nullptr;
      }
    }();
    const auto fr = al_if(al_is_null(ttas), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, ttas); });
    const auto sr2 = al_if(al_is_null(ttas), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{2}, ttas); });
    const auto fi = [&]() -> AlVal {
      if (al_is_pair(fr) &&
        al_eq(al_head(fr), al_sym("blk-ref")) &&
        al_is_pair(sr2) &&
        al_eq(al_head(sr2), al_sym("blk-ref")) &&
        al_equal(al_nth(int64_t{1}, sr2), al_nth(int64_t{1}, r1)) &&
        al_equal(al_nth(int64_t{2}, sr2), al_nth(int64_t{2}, r1)) &&
        al_equal(al_nth(int64_t{2}, fr), al_nth(int64_t{2}, r1))) {
        return al_get(bi, al_nth(int64_t{1}, fr));
      } else {
        return nullptr;
      }
    }();
    const auto fb = al_if(((!al_is_null(fi)) && (!(fi == si)) && (!(fi == ti)) && (!(fi == d))), [&]() { return al_vec_ref(blocks, fi); }, [&]() { return nullptr; });
    const auto hit = al_and(
      (!al_is_null(fb)),
      [&]() -> AlVal {
        return al_and(
          xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-bce-fh"),
          [&]() -> AlVal {
            return ((!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-wfh")))) &&
              xa_air_r3db_reach_ok_p(al_list(si), AlMap{}, blocks, bi, al_sym("slow")) &&
              xa_air_r3db_reach_ok_p(al_list(fi), AlMap{}, blocks, bi, al_sym("fast")));
          }
        );
      }
    );
    const auto nbk = [&]() -> AlVal {
      if (al_truthy(hit)) {
        return xa_air_mk_blk(
          d,
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          xa_air_blk_insts(blk),
          xa_air_mk_term("jump", al_list(r1), xa_air_term_src(tm), nullptr),
          xa_air_blk_attrs(blk)
        );
      } else {
        return blk;
      }
    }();
    return xa_air_r3db_scan(
      blocks,
      al_fx_add(d, int64_t{1}),
      nb,
      bi,
      al_cons(nbk, acc),
      al_or(chg, [&]() -> AlVal { return hit; })
    );
  }
}

/// Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
[[nodiscard]] AlVal xa_air_opt_r3_drop_dup_bce_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  if ((!al_truthy(xa_air_opt_loop_enabled_p(fn))) ||
    (nb < int64_t{4}) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    const auto r = xa_air_r3db_scan(blocks, int64_t{0}, nb, xa_air_fn_blkidx(fn), nullptr, nullptr);
    if (!al_truthy(al_tail(r))) {
      return fn;
    } else {
      const auto out = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, al_head(r)));
      if (al_truthy(xa_air_opt_loop_fn_ok_p(out))) {
        return out;
      } else {
        return fn;
      }
    }
  }
}

