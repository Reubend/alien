// [Alien pure view (cpp) | 138 fns, 0 structs | 0 effectful]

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
template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    return xs.empty() ? static_cast<E>(d) : xs.front();
  } else { (void)xs; return AlVal(d); }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] AlVal xal_all_avalfree_p_with(auto ftypes, auto tpset, auto smap, auto dmap, auto depth);
[[nodiscard]] AlVal xal_data_avalfree_p_with(auto vs, auto tpset, auto smap, auto dmap, auto depth);
[[nodiscard]] AlVal xal_kind_avalfree_p(auto k, auto smap, auto dmap);
[[nodiscard]] AlVal xal_contract_term(auto expr, auto vt, auto tsigs, auto tenv, auto expected_k);
[[nodiscard]] AlVal xal_contract_term_f32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_contract_term_i32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_contract_term_u8_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_contract_term_control(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_contract_term_call(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap);
[[nodiscard]] AlVal xal_contract_term_core(auto expr, auto vt, auto tsigs, auto tenv, auto expected_k);
[[nodiscard]] AlVal xal_contract_prop(auto expr, auto vt, auto tsigs, auto tenv);
[[nodiscard]] AlVal xal_tsig_ret_exact_p(auto sig);
[[nodiscard]] AlVal xal_or_alt_vars_list(auto pats, auto vmap, auto acc);
[[nodiscard]] AlVal xal_check_or_alts_sym_loop(auto arms, auto vmap, auto ref);
[[nodiscard]] AlVal xal_check_dup_pvars_pat(auto pat, auto seen, auto vmap, auto smap);
[[nodiscard]] AlVal xal_pat_seq_kind_p(auto p, auto kind);
[[nodiscard]] AlVal xal_pats_disjoint_list_p(auto ps1, auto ps2, auto vmap);
[[nodiscard]] AlVal xal_pat_ctor_name(auto pat, auto vmap);
[[nodiscard]] AlVal xal_scope_pattern_list(auto pats, auto vars, auto vmap);
[[nodiscard]] AlVal xal_collect_pat_vars(auto pat, auto vmap, auto acc);

/// Runtime `equal` compares maps order-insensitively and floats numerically, but Lean's derived structural `=` does not.
/// A typed `equal` may therefore be emitted as `=` only when the compared kind contains no AVal / float / generic
/// payload (those compare through aEqual/aValEq in the untyped path instead).
/// Checks whether a type expression contains no `AVal`, float, or generic payload so Lean `=` matches runtime `equal`.
[[nodiscard]] AlVal xal_type_avalfree_p_with(auto ty, auto tpset, auto smap, auto dmap, auto depth) {
  if (depth <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(ty)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    if ((!al_is_null(tpset)) && (!(al_is_null(al_member(ty, tpset))))) {
      return nullptr;
    } else {
      const auto s = xal_unbang_type_str(ty);
      if (al_equal(s, "i64") ||
        al_equal(s, "int") ||
        al_equal(s, "integer") ||
        al_equal(s, "fixnum") ||
        al_equal(s, "bool") ||
        al_equal(s, "str") ||
        al_equal(s, "string") ||
        al_equal(s, "i64-vec") ||
        al_equal(s, "i32-vec") ||
        al_equal(s, "u8-vec")) {
        return true;
      } else if ((!al_is_null(smap)) &&
        al_has(smap, ty) &&
        al_truthy(al_at_c<3>(al_get(smap, ty))) &&
        al_is_null(al_at_c<4>(al_get(smap, ty)))) {
        return xal_all_avalfree_p_with(
          al_at_c<2>(al_get(smap, ty)),
          nullptr,
          smap,
          dmap,
          al_fx_sub(depth, int64_t{1})
        );
      } else if ((!al_is_null(dmap)) && al_has(dmap, ty) && al_is_null(al_at_c<2>(al_get(dmap, ty)))) {
        return xal_data_avalfree_p_with(
          al_at_c<1>(al_get(dmap, ty)),
          nullptr,
          smap,
          dmap,
          al_fx_sub(depth, int64_t{1})
        );
      } else {
        return nullptr;
      }
    }
  } else if (al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto targs = al_tail(ty);
    const auto tlen = xal_proper_list_len(al_tail(ty));
    const auto hs = xal_unbang_type_str(al_head(ty));
    if (al_equal(al_string_downcase(al_str(hd)), "list") && (tlen == int64_t{1})) {
      return xal_type_avalfree_p_with(
        al_head(targs),
        tpset,
        smap,
        dmap,
        al_fx_sub(depth, int64_t{1})
      );
    } else if (((al_equal(hs, "vec") || al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) &&
        (tlen == int64_t{1})) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen == int64_t{2})) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= int64_t{1})) ||
      (al_equal(hs, "or") && (tlen >= int64_t{2}))) {
      return nullptr;
    } else if ((!al_is_null(smap)) &&
      al_has(smap, hd) &&
      al_truthy(al_at_c<3>(al_get(smap, hd))) &&
      (tlen == xal_proper_list_len(al_at_c<4>(al_get(smap, hd))))) {
      return al_and(
        xal_all_avalfree_p_with(
          al_at_c<2>(al_get(smap, hd)),
          al_at_c<4>(al_get(smap, hd)),
          smap,
          dmap,
          al_fx_sub(depth, int64_t{1})
        ),
        [&]() -> AlVal {
          return xal_all_avalfree_p_with(targs, tpset, smap, dmap, al_fx_sub(depth, int64_t{1}));
        }
      );
    } else if ((!al_is_null(dmap)) &&
      al_has(dmap, hd) &&
      (tlen == xal_proper_list_len(al_at_c<2>(al_get(dmap, hd))))) {
      return al_and(
        xal_data_avalfree_p_with(
          al_at_c<1>(al_get(dmap, hd)),
          al_at_c<2>(al_get(dmap, hd)),
          smap,
          dmap,
          al_fx_sub(depth, int64_t{1})
        ),
        [&]() -> AlVal {
          return xal_all_avalfree_p_with(targs, tpset, smap, dmap, al_fx_sub(depth, int64_t{1}));
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Verifies `AVal`/float-freedom across all field types of a struct or variant.
[[nodiscard]] AlVal xal_all_avalfree_p_with(auto ftypes, auto tpset, auto smap, auto dmap, auto depth) {
  if (al_is_null(ftypes)) {
    return true;
  } else if (al_truthy(xal_type_avalfree_p_with(al_head(ftypes), tpset, smap, dmap, depth))) {
    return xal_all_avalfree_p_with(al_tail(ftypes), tpset, smap, dmap, depth);
  } else {
    return nullptr;
  }
}

/// Verifies `AVal`/float-freedom across all variants of a `data` declaration.
[[nodiscard]] AlVal xal_data_avalfree_p_with(auto vs, auto tpset, auto smap, auto dmap, auto depth) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_truthy(xal_all_avalfree_p_with(al_at_c<2>(al_head(vs)), tpset, smap, dmap, depth))) {
    return xal_data_avalfree_p_with(al_tail(vs), tpset, smap, dmap, depth);
  } else {
    return nullptr;
  }
}

/// Checks that every instantiated type-argument kind in a list is free of `AVal` and floats.
[[nodiscard]] AlVal xal_kind_list_avalfree_p(auto ks, auto smap, auto dmap) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy(xal_kind_avalfree_p(al_head(ks), smap, dmap))) {
    return xal_kind_list_avalfree_p(al_tail(ks), smap, dmap);
  } else {
    return nullptr;
  }
}

/// Determines whether an internal type kind is free of `AVal`/float payloads for sound Lean `=` lowering.
[[nodiscard]] AlVal xal_kind_avalfree_p(auto k, auto smap, auto dmap) {
  if (al_eq(k, al_sym("int")) ||
    al_eq(k, al_sym("bool")) ||
    al_eq(k, al_sym("str")) ||
    al_eq(k, al_sym("i64vec")) ||
    al_eq(k, al_sym("i32vec")) ||
    al_eq(k, al_sym("u8vec"))) {
    return true;
  } else if (al_truthy(xal_list_kind_p(k))) {
    return xal_kind_avalfree_p(al_head(al_tail(k)), smap, dmap);
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("struct"))) {
    const auto sn = al_head(al_tail(k));
    const auto targs = xal_kind_targs(k);
    if ((!al_is_null(smap)) && al_has(smap, sn)) {
      return al_and(
        xal_all_avalfree_p_with(
          al_at_c<2>(al_get(smap, sn)),
          al_at_c<4>(al_get(smap, sn)),
          smap,
          dmap,
          int64_t{16}
        ),
        [&]() -> AlVal {
          return xal_kind_list_avalfree_p(targs, smap, dmap);
        }
      );
    } else {
      return nullptr;
    }
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("data"))) {
    const auto tn = al_head(al_tail(k));
    const auto targs = xal_kind_targs(k);
    if ((!al_is_null(dmap)) && al_has(dmap, tn)) {
      return al_and(
        xal_data_avalfree_p_with(
          al_at_c<1>(al_get(dmap, tn)),
          al_at_c<2>(al_get(dmap, tn)),
          smap,
          dmap,
          int64_t{16}
        ),
        [&]() -> AlVal {
          return xal_kind_list_avalfree_p(targs, smap, dmap);
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Checks whether `eq`, `equal` or a numeric comparison is faithfully modelled by Lean's relation on a kind; `equal`
/// on lists/structs/ADTs is excluded (unchecked elements and payloads can make it non-reflexive, V-01/V-05), except a
/// newtype over an `i64`, `str` or `bool` base (`xal-t21a-nt-cmp-kind-p`).
[[nodiscard]] AlVal xal_comparison_kind_p(auto op, auto kind, auto tenv) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("eq"))) {
    return al_eq(kind, al_sym("bool"));
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return al_or(
      al_and(
        (al_eq(kind, al_sym("int")) ||
          al_eq(kind, al_sym("str")) ||
          al_eq(kind, al_sym("bool")) ||
          al_eq(kind, al_sym("i64vec")) ||
          al_eq(kind, al_sym("i32vec")) ||
          al_eq(kind, al_sym("u8vec"))),
        [&]() -> AlVal {
          return al_and(
            xal_kind_decidable_eq_p(kind, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)),
            [&]() -> AlVal {
              return xal_kind_avalfree_p(kind, xal_tenv_smap(tenv), xal_tenv_dmap(tenv));
            }
          );
        }
      ),
      [&]() -> AlVal {
        return xal_t21a_nt_cmp_kind_p(al_sym("equal"), kind, tenv);
      }
    );
  } else {
    return al_eq(kind, al_sym("int"));
  }
}

/// Maps Alien comparison and equality operators to Lean `Prop` relation symbols (`≤`, `<`, `≥`, `>`, `=`).
[[nodiscard]] AlVal xal_contract_cmp_prop_op(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("<="))) {
    return "≤";
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return "≤";
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return "<";
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return "<";
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return "≥";
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return "≥";
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return ">";
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return ">";
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return "=";
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return "=";
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return "=";
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return "=";
  } else {
    return nullptr;
  }
}

/// Translates a list of contract subterms, optionally checking each against an expected kind.
[[nodiscard]] AlVal xal_contract_term_list(auto args, auto vt, auto tsigs, auto tenv, auto expected_k, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, expected_k);
    if (al_is_null(r) || ((!al_is_null(expected_k)) && (!(al_equal(al_head(r), expected_k))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_contract_term_list(
        al_tail(args),
        vt,
        tsigs,
        tenv,
        expected_k,
        al_cons(al_tail(r), acc)
      );
    }
  }
}

/// Translates int-operator operands inside a contract (same admissibility as xal-int-args-typed).
[[nodiscard]] AlVal xal_int_args_contract(auto args, auto vt, auto tsigs, auto tenv, auto ks, auto ss) {
  if (al_is_null(args)) {
    return al_cons(true, al_cons(al_reverse(ks), al_reverse(ss)));
  } else {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("int"));
    if (al_is_null(r) ||
      (!(al_eq(al_head(r), al_sym("int")) || al_truthy(xal_utd_int_p(al_head(r)))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_int_args_contract(
        al_tail(args),
        vt,
        tsigs,
        tenv,
        al_cons(al_head(r), ks),
        al_cons(al_tail(r), ss)
      );
    }
  }
}

/// Translates function call arguments inside a contract against a typed callee's parameter kinds.
[[nodiscard]] AlVal xal_contract_call_args(auto args, auto param_kinds, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(args) && al_is_null(param_kinds)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_null(args) || al_is_null(param_kinds)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto storage = al_head(param_kinds);
    const auto base = xal_t14_value_kind(storage);
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, base);
    if (al_is_null(r) || (!(al_truthy(xal_kind_boundary_ok_p(al_head(r), base, true))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_contract_call_args(
        al_tail(args),
        al_tail(param_kinds),
        vt,
        tsigs,
        tenv,
        al_cons(xal_t14_pack(storage, al_tail(r)), acc)
      );
    }
  }
}

/// Translates `let`/`let*` bindings inside contracts, handling shadowing of the special `result` postcondition symbol.
[[nodiscard]] AlVal xal_contract_let_binds_in(auto binds, auto vt, auto tsigs, auto tenv, auto seq_p, auto bound_set, auto pnames, auto vstrs, auto vt_cur) {
  if (al_is_null(binds)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(pnames), al_reverse(vstrs), vt_cur});
  } else {
    const auto b = al_head(binds);
    const auto lp = al_if((al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})), [&]() { return xal_let_lhs_parts(al_head(b)); }, [&]() { return nullptr; });
    if (!al_is_null(lp)) {
      const auto vsym = al_at_c<0>(lp);
      const auto has_ty = al_at_c<1>(lp);
      const auto vty = al_at_c<2>(lp);
      const auto ek = al_if(al_is_null(has_ty), [&]() { return nullptr; }, [&]() { return xal_type_kind(vty, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)); });
      if (al_truthy(has_ty) && al_is_null(ek)) {
        return al_cons(nullptr, nullptr);
      } else {
        const auto ev_vt = al_if(al_truthy(seq_p), [&]() { return vt_cur; }, [&]() { return vt; });
        const auto r = xal_contract_term(al_head(al_tail(b)), ev_vt, tsigs, tenv, ek);
        if (al_is_null(r) || ((!al_is_null(ek)) && (!(al_equal(al_head(r), ek))))) {
          return al_cons(nullptr, nullptr);
        } else {
          const auto vt1 = xal_vt_put_var(vt_cur, vsym, al_head(r));
          const auto vt1f = [&]() -> AlVal {
            if (al_truthy(xaln_tag_p(r, al_sym("int"))) &&
              al_truthy(xal_fix61_expr_p(al_head(al_tail(b)), ev_vt))) {
              return xal_vt_mark_fix(vt1, vsym);
            } else {
              return vt1;
            }
          }();
          const auto vt1v = xal_vt_bind_i64vec_info_in(vt1f, vsym, al_head(al_tail(b)), ev_vt, bound_set);
          const auto vt2 = al_if(al_eq(vsym, al_sym("result")), [&]() { return al_put(vt1v, int64_t{8}, xal_lean_var(vsym)); }, [&]() { return vt1v; });
          return xal_contract_let_binds_in(
            al_tail(binds),
            vt,
            tsigs,
            tenv,
            seq_p,
            bound_set,
            al_cons(xal_lean_var(vsym), pnames),
            al_cons(al_tail(r), vstrs),
            vt2
          );
        }
      }
    } else {
      return al_cons(nullptr, nullptr);
    }
  }
}

/// Evaluates a non-empty sequence of pure contract body expressions, returning the final term and discarding prefixes.
[[nodiscard]] AlVal xal_contract_progn_term(auto exprs, auto vt, auto tsigs, auto tenv, auto expected_k) {
  if (al_is_null(exprs)) {
    return nullptr;
  } else if (al_is_null(al_tail(exprs))) {
    return xal_contract_term(al_head(exprs), vt, tsigs, tenv, expected_k);
  } else {
    const auto r0 = xal_contract_term(al_head(exprs), vt, tsigs, tenv, nullptr);
    if (al_is_null(r0)) {
      return nullptr;
    } else {
      const auto rr = xal_contract_progn_term(al_tail(exprs), vt, tsigs, tenv, expected_k);
      if (al_is_null(rr)) {
        return nullptr;
      } else {
        return al_cons(al_head(rr), al_cat("(let _ := ", al_tail(r0), "; ", al_tail(rr), ")"));
      }
    }
  }
}

/// Evaluates a non-empty sequence of pure contract body expressions, returning the final Prop and discarding prefixes.
[[nodiscard]] AlVal xal_contract_progn_prop(auto exprs, auto vt, auto tsigs, auto tenv) {
  if (al_is_null(exprs)) {
    return nullptr;
  } else if (al_is_null(al_tail(exprs))) {
    return xal_contract_prop(al_head(exprs), vt, tsigs, tenv);
  } else {
    const auto r0 = xal_contract_term(al_head(exprs), vt, tsigs, tenv, nullptr);
    if (al_is_null(r0)) {
      return nullptr;
    } else {
      const auto pr = xal_contract_progn_prop(al_tail(exprs), vt, tsigs, tenv);
      if (al_is_null(pr)) {
        return nullptr;
      } else {
        return al_cat("(let _ := ", al_tail(r0), "; ", pr, ")");
      }
    }
  }
}

/// Wrapper around `xal-contract-let-binds-in` collecting the bound-variable set for parallel `let` blocks.
[[nodiscard]] AlVal xal_contract_let_binds(auto binds, auto vt, auto tsigs, auto tenv, auto seq_p, auto pnames, auto vstrs, auto vt_cur) {
  const auto bound_set = al_if(al_truthy(seq_p), [&]() { return nullptr; }, [&]() { return xal_collect_let_bound_set(binds, AlMap{}); });
  return xal_contract_let_binds_in(
    binds,
    vt,
    tsigs,
    tenv,
    seq_p,
    bound_set,
    pnames,
    vstrs,
    vt_cur
  );
}

/// Resolves a variable name in contract context, mapping `result` to the theorem's `_xa_result` binding unless shadowed.
[[nodiscard]] AlVal xal_contract_var(auto sym, auto vt) {
  const auto result_name = al_get(vt, int64_t{8});
  if (al_eq(sym, al_sym("result")) && (!al_is_null(result_name))) {
    return result_name;
  } else {
    return xal_lean_var(sym);
  }
}

/// Translates a contract's f32 input using the same direct integer rounding as the runtime model.
[[nodiscard]] AlVal xal_contract_as_float(auto expr, auto vt, auto tsigs, auto tenv) {
  const auto r = xal_contract_term(expr, vt, tsigs, tenv, al_sym("float"));
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_truthy(xaln_tag_p(r, al_sym("float")))) {
    return al_tail(r);
  } else if (al_truthy(xaln_tag_p(r, al_sym("int")))) {
    return al_cat("(aIntToF32Float ", al_tail(r), ")");
  } else {
    return nullptr;
  }
}

/// Translates literal float-vector element terms inside contracts, rounding each with `aF32Cast`.
[[nodiscard]] AlVal xal_contract_float_list(auto xs, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto s = xal_contract_as_float(al_head(xs), vt, tsigs, tenv);
    if (al_is_null(s)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_contract_float_list(
        al_tail(xs),
        vt,
        tsigs,
        tenv,
        al_cons(al_cat("(aF32Cast ", s, ")"), acc)
      );
    }
  }
}

/// Translates literal `i32`/`u8` vector element terms inside contracts with optional width wrapping.
[[nodiscard]] AlVal xal_contract_int_list(auto xs, auto vt, auto tsigs, auto tenv, auto wrap_fn, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = xal_contract_term(al_head(xs), vt, tsigs, tenv, al_sym("int"));
    if (al_is_null(r) || (!(al_truthy(xaln_tag_p(r, al_sym("int")))))) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_contract_int_list(
        al_tail(xs),
        vt,
        tsigs,
        tenv,
        wrap_fn,
        al_cons(al_if(al_is_null(wrap_fn), [&]() { return al_tail(r); }, [&]() { return al_cat("(", wrap_fn, " ", al_tail(r), ")"); }), acc)
      );
    }
  }
}

/// Translates an Alien expression inside a contract (`requires`/`ensures`/`decreases`) and taints untrusted bools.
[[nodiscard]] AlVal xal_contract_term(auto expr, auto vt, auto tsigs, auto tenv, auto expected_k) {
  const auto ek = xal_strip_utd(expected_k);
  return xal_opt_coerce_res(
    xal_taint_result(expr, tsigs, xal_contract_term_core(expr, vt, tsigs, tenv, ek)),
    ek
  );
}

/// Verify argument kinds and emit the selected ADT constructor.
// local
[[nodiscard]] AlVal xal_contract_term_adt(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto smap, auto dmap) {
  const auto vi = al_get(vmap, hd);
  const auto tname = al_at_c<0>(vi);
  const auto vname = al_at_c<1>(vi);
  const auto ftypes = al_at_c<3>(vi);
  const auto tps = al_at_c<4>(vi);
  const auto cname = al_cat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
  if (!(len == xal_proper_list_len(ftypes))) {
    return nullptr;
  } else if (al_is_null(tps)) {
    if (al_truthy(xal_any_aval_field_guarded_p(ftypes, nullptr, nullptr, smap, dmap))) {
      return nullptr;
    } else {
      const auto fkinds = xal_field_kinds_list(ftypes, smap, dmap, nullptr);
      return xal_let_ok_nil(
        (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
        al_cons(al_list(al_sym("data"), tname, nullptr), al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat("(", cname, " ", xal_join(astrs, " "), ")"); }))
      );
    }
  } else {
    const auto exp_targs = [&]() -> AlVal {
      if (al_is_pair(expected_k) &&
        al_truthy(xaln_tag_p(expected_k, al_sym("data"))) &&
        al_eq(al_head(al_tail(expected_k)), tname)) {
        return xal_kind_targs(expected_k);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(exp_targs)) {
      const auto tp_env = xal_make_tp_env(tps, exp_targs, AlMap{});
      if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
        return nullptr;
      } else {
        const auto fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, nullptr);
        return xal_let_ok_nil(
          (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
          [&]() -> AlVal {
            const auto app = al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat(cname, " ", xal_join(astrs, " ")); });
            return al_cons(expected_k, al_cat("(", app, " : ", xal_kind_lean_type(expected_k), ")"));
          }()
        );
      }
    } else {
      const auto ir = xal_contract_infer_ctor_args(args, ftypes, tps, AlMap{}, vt, tsigs, tenv, nullptr);
      if (al_is_null(al_head(ir))) {
        return nullptr;
      } else {
        const auto tp_env = al_head(al_tail(ir));
        const auto astrs = al_tail(al_tail(ir));
        if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
          return nullptr;
        } else {
          return xal_let_ok_nil(
            (tr(xal_resolve_targs_from_map(tps, tp_env, nullptr)))(),
            [&]() -> AlVal {
              const auto rk = al_list(al_sym("data"), tname, tr);
              const auto app = al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat(cname, " ", xal_join(astrs, " ")); });
              return al_cons(rk, al_cat("(", app, " : ", xal_kind_lean_type(rk), ")"));
            }()
          );
        }
      }
    }
  }
}

/// Check and emit structure construction, field reads, and functional updates.
// local
[[nodiscard]] AlVal xal_contract_term_struct(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto sop, auto smap, auto dmap) {
  const auto opinfo = al_get(sop, hd);
  const auto okind = al_at_c<0>(opinfo);
  const auto sn = al_at_c<1>(opinfo);
  const auto tps = al_at_c<4>(opinfo);
  if (al_eq(okind, al_sym("make"))) {
    const auto ftypes = al_at_c<3>(opinfo);
    const auto mkname = al_cat(xal_lean_type_ident(sn), ".mk");
    if (!(len == xal_proper_list_len(ftypes))) {
      return nullptr;
    } else if (al_is_null(tps)) {
      if (al_truthy(xal_any_aval_field_guarded_p(ftypes, nullptr, nullptr, smap, dmap))) {
        return nullptr;
      } else {
        const auto fkinds = xal_field_kinds_list(ftypes, smap, dmap, nullptr);
        return xal_let_ok_nil(
          (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
          al_cons(al_list(al_sym("struct"), sn, nullptr), al_if(al_is_null(astrs), [&]() { return mkname; }, [&]() { return al_cat("(", mkname, " ", xal_join(astrs, " "), ")"); }))
        );
      }
    } else {
      const auto exp_targs = [&]() -> AlVal {
        if (al_is_pair(expected_k) &&
          al_truthy(xaln_tag_p(expected_k, al_sym("struct"))) &&
          al_eq(al_head(al_tail(expected_k)), sn)) {
          return xal_kind_targs(expected_k);
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(exp_targs)) {
        const auto tp_env = xal_make_tp_env(tps, exp_targs, AlMap{});
        if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
          return nullptr;
        } else {
          const auto fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, nullptr);
          return xal_let_ok_nil(
            (astrs(xal_contract_call_args(args, fkinds, vt, tsigs, tenv, nullptr)))(),
            [&]() -> AlVal {
              const auto app = al_if(al_is_null(astrs), [&]() { return mkname; }, [&]() { return al_cat(mkname, " ", xal_join(astrs, " ")); });
              return al_cons(expected_k, al_cat("(", app, " : ", xal_kind_lean_type(expected_k), ")"));
            }()
          );
        }
      } else {
        const auto ir = xal_contract_infer_ctor_args(args, ftypes, tps, AlMap{}, vt, tsigs, tenv, nullptr);
        if (al_is_null(al_head(ir))) {
          return nullptr;
        } else {
          const auto tp_env = al_head(al_tail(ir));
          const auto astrs = al_tail(al_tail(ir));
          if (al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap))) {
            return nullptr;
          } else {
            return xal_let_ok_nil(
              (tr(xal_resolve_targs_from_map(tps, tp_env, nullptr)))(),
              [&]() -> AlVal {
                const auto rk = al_list(al_sym("struct"), sn, tr);
                const auto app = al_if(al_is_null(astrs), [&]() { return mkname; }, [&]() { return al_cat(mkname, " ", xal_join(astrs, " ")); });
                return al_cons(rk, al_cat("(", app, " : ", xal_kind_lean_type(rk), ")"));
              }()
            );
          }
        }
      }
    }
  } else if (al_eq(okind, al_sym("get")) && (len == int64_t{1})) {
    const auto r0 = xal_contract_term(al_head(args), vt, tsigs, tenv, nullptr);
    if (al_is_null(r0) ||
      (!al_is_pair(xal_strip_utd(al_head(r0)))) ||
      (!(al_truthy(xaln_tag_p(xal_strip_utd(al_head(r0)), al_sym("struct"))))) ||
      (!(al_eq(al_head(al_tail(xal_strip_utd(al_head(r0)))), sn)))) {
      return nullptr;
    } else {
      const auto tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(al_head(r0))), AlMap{});
      if (al_truthy(xal_aval_field_guarded_p(al_at_c<3>(opinfo), tps, tp_env, smap, dmap))) {
        return nullptr;
      } else {
        const auto fk0 = xal_field_type_kind_in(al_at_c<3>(opinfo), tp_env, smap, dmap);
        const auto fk = al_if(al_is_null(tps), [&]() { return fk0; }, [&]() { return xal_utd_kind(fk0); });
        return al_cons(fk, al_cat(al_tail(r0), ".", xal_lean_ident(al_at_c<2>(opinfo))));
      }
    }
  } else if (al_eq(okind, al_sym("set")) && (len == int64_t{2})) {
    const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr);
    if (al_is_null(r0) ||
      (!al_is_pair(xal_strip_utd(al_head(r0)))) ||
      (!(al_truthy(xaln_tag_p(xal_strip_utd(al_head(r0)), al_sym("struct"))))) ||
      (!(al_eq(al_head(al_tail(xal_strip_utd(al_head(r0)))), sn)))) {
      return nullptr;
    } else {
      const auto tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(al_head(r0))), AlMap{});
      if (al_truthy(xal_aval_field_guarded_p(al_at_c<3>(opinfo), tps, tp_env, smap, dmap))) {
        return nullptr;
      } else {
        const auto fk = xal_field_type_kind_in(al_at_c<3>(opinfo), tp_env, smap, dmap);
        const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, fk);
        if ((!al_is_null(r1)) && al_truthy(xal_kind_boundary_ok_p(al_head(r1), fk, true))) {
          return al_cons(xal_strip_utd(al_head(r0)), al_cat("{ ", al_tail(r0), " with ", xal_lean_ident(al_at_c<2>(opinfo)), " := ", al_tail(r1), " }"));
        } else {
          return nullptr;
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Check i64-vector operations against index, length, and element facts in contracts.
// local
[[nodiscard]] AlVal xal_contract_term_i64_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_truthy(xal_t21c_vecx_op_p(hd))) {
    return xal_t21c_typed_expr(hd, args, len, vt, tsigs, tenv, true);
  } else if (al_eq(hd, al_sym("i64-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("i64vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i64vec")))) {
      return al_cons(al_sym("int"), al_cat("(aI64VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("i64-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_i64vec_safe_p(al_sym("i64-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("int"));
      const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        al_truthy(xaln_tag_p(r0, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int")))) {
        return al_cons(al_sym("i64vec"), al_cat("(aI64VecMakeTyped ", al_tail(r0), " ", al_tail(r1), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i64-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_i64vec_safe_p(al_sym("i64-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("i64vec"));
      const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        al_truthy(xaln_tag_p(r0, al_sym("i64vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int")))) {
        return al_cons(al_sym("int"), al_cat("(aI64VecRefTyped ", al_tail(r0), " ", al_tail(r1), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i64-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_i64vec_safe_p(al_sym("i64-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("i64vec"));
      const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"));
      const auto r2 = xal_contract_term(al_nth(int64_t{2}, args), vt, tsigs, tenv, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("i64vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("i64vec"), al_cat("(aI64VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i64-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("i64vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i64vec")))) {
      return al_cons(al_sym("int"), al_cat("(aSumInts ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else {
    return xal_contract_term_f32_vectors(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Check f32-vector construction and typed lane operations in contracts.
// local
[[nodiscard]] AlVal xal_contract_term_f32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("f32-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("f32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("f32vec")))) {
      return al_cons(al_sym("int"), al_cat("(aF32VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("f32-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("int"));
      const auto s1 = xal_contract_as_float(al_nth(int64_t{1}, args), vt, tsigs, tenv);
      if ((!al_is_null(r0)) && al_truthy(xaln_tag_p(r0, al_sym("int"))) && (!al_is_null(s1))) {
        return al_cons(al_sym("f32vec"), al_cat("(aF32VecMakeTyped ", al_tail(r0), " ", s1, ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("f32-vec-from-list")) && (len == int64_t{1})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-from-list"), args, vt)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        lr(xal_literal_list_elems(al_head(args)))(fr(xal_contract_float_list(lr, vt, tsigs, tenv, nullptr))),
        al_cons(al_sym("f32vec"), al_cat("[", xal_join(fr, ", "), "]"))
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("f32vec")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int")),
        al_sym("f32vec"),
        al_sym("int"),
        al_sym("float"),
        "(aF32VecRefTyped "
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("f32vec"));
      const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"));
      const auto s2 = xal_contract_as_float(al_nth(int64_t{2}, args), vt, tsigs, tenv);
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(s2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("f32vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int")))) {
        return al_cons(al_sym("f32vec"), al_cat("(aF32VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", s2, ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("f32-vec-add")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-add"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("f32vec")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("f32vec")),
        al_sym("f32vec"),
        al_sym("f32vec"),
        al_sym("f32vec"),
        "(aF32VecAddTyped "
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-scale")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-scale"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("f32vec"));
      const auto s1 = xal_contract_as_float(al_nth(int64_t{1}, args), vt, tsigs, tenv);
      if ((!al_is_null(r0)) && al_truthy(xaln_tag_p(r0, al_sym("f32vec"))) && (!al_is_null(s1))) {
        return al_cons(al_sym("f32vec"), al_cat("(aF32VecScaleTyped ", al_tail(r0), " ", s1, ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("f32-vec-dot")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("f32-vec-dot"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("f32vec")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("f32vec")),
        al_sym("f32vec"),
        al_sym("f32vec"),
        al_sym("float"),
        "(aF32VecDotTyped "
      );
    }
  } else if (al_eq(hd, al_sym("f32-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("f32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("f32vec")))) {
      return al_cons(al_sym("float"), al_cat("(aF32VecSumTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else {
    return xal_contract_term_i32_vectors(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Check signed narrow-vector operations in the contract model.
// local
[[nodiscard]] AlVal xal_contract_term_i32_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("i32-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("i32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i32vec")))) {
      return al_cons(al_sym("int"), al_cat("(aI32VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("i32-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("int")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int")),
        al_sym("int"),
        al_sym("int"),
        al_sym("i32vec"),
        "(aI32VecMakeTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-from-list")) && (len == int64_t{1})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-from-list"), args, vt)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        lr(xal_literal_list_elems(al_head(args)))(ir(xal_contract_int_list(lr, vt, tsigs, tenv, "aI32Wrap", nullptr))),
        al_cons(al_sym("i32vec"), al_cat("[", xal_join(ir, ", "), "]"))
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("i32vec")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int")),
        al_sym("i32vec"),
        al_sym("int"),
        al_sym("int"),
        "(aI32VecRefTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("i32vec"));
      const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"));
      const auto r2 = xal_contract_term(al_nth(int64_t{2}, args), vt, tsigs, tenv, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("i32vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("i32vec"), al_cat("(aI32VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("i32-vec-add")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-add"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("i32vec")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("i32vec")),
        al_sym("i32vec"),
        al_sym("i32vec"),
        al_sym("i32vec"),
        "(aI32VecAddTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-dot")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("i32-vec-dot"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("i32vec")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("i32vec")),
        al_sym("i32vec"),
        al_sym("i32vec"),
        al_sym("int"),
        "(aI32VecDotTyped "
      );
    }
  } else if (al_eq(hd, al_sym("i32-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("i32vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("i32vec")))) {
      return al_cons(al_sym("int"), al_cat("(aSumInts ((", al_tail(r), ").map aI32Wrap))"));
    } else {
      return nullptr;
    }
  } else {
    return xal_contract_term_u8_vectors(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Check byte-vector operations, including the bounded start index of a search.
// local
[[nodiscard]] AlVal xal_contract_term_u8_vectors(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("u8-vec-len")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("u8vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("u8vec")))) {
      return al_cons(al_sym("int"), al_cat("(aU8VecLenTyped ", al_tail(r), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("u8-vec-make")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-make"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("int")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int")),
        al_sym("int"),
        al_sym("int"),
        al_sym("u8vec"),
        "(aU8VecMakeTyped "
      );
    }
  } else if (al_eq(hd, al_sym("u8-vec-from-list")) && (len == int64_t{1})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-from-list"), args, vt)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        lr(xal_literal_list_elems(al_head(args)))(ir(xal_contract_int_list(lr, vt, tsigs, tenv, "aU8Wrap", nullptr))),
        al_cons(al_sym("u8vec"), al_cat("[", xal_join(ir, ", "), "]"))
      );
    }
  } else if (al_eq(hd, al_sym("u8-vec-ref")) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-ref"), args, vt)))) {
      return nullptr;
    } else {
      return xaln_emit_binop(
        xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("u8vec")),
        xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int")),
        al_sym("u8vec"),
        al_sym("int"),
        al_sym("int"),
        "(aU8VecRefTyped "
      );
    }
  } else if (al_eq(hd, al_sym("u8-vec-set")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-set"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("u8vec"));
      const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"));
      const auto r2 = xal_contract_term(al_nth(int64_t{2}, args), vt, tsigs, tenv, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("u8vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("u8vec"), al_cat("(aU8VecSetTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("u8-vec-find")) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_safe_p(al_sym("u8-vec-find"), args, vt)))) {
      return nullptr;
    } else {
      const auto r0 = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("u8vec"));
      const auto r1 = xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"));
      const auto r2 = xal_contract_term(al_nth(int64_t{2}, args), vt, tsigs, tenv, al_sym("int"));
      if ((!al_is_null(r0)) &&
        (!al_is_null(r1)) &&
        (!al_is_null(r2)) &&
        al_truthy(xaln_tag_p(r0, al_sym("u8vec"))) &&
        al_truthy(xaln_tag_p(r1, al_sym("int"))) &&
        al_truthy(xaln_tag_p(r2, al_sym("int")))) {
        return al_cons(al_sym("int"), al_cat("(aU8VecFindTyped ", al_tail(r0), " ", al_tail(r1), " ", al_tail(r2), ")"));
      } else {
        return nullptr;
      }
    }
  } else if (al_eq(hd, al_sym("u8-vec-sum")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("u8vec"));
    if ((!al_is_null(r)) && al_truthy(xaln_tag_p(r, al_sym("u8vec")))) {
      return al_cons(al_sym("int"), al_cat("(aSumInts ((", al_tail(r), ").map aU8Wrap))"));
    } else {
      return nullptr;
    }
  } else {
    return xal_contract_term_control(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Lower null, lengths, branches and scoped contract bindings after primitive dispatch.
// local
[[nodiscard]] AlVal xal_contract_term_control(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if (al_eq(hd, al_sym("null")) && (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, nullptr);
    if (al_is_null(r)) {
      return nullptr;
    } else if (al_truthy(xal_list_kind_p(al_head(r)))) {
      return al_cons(al_sym("bool"), al_cat("(", al_tail(r), ").isEmpty"));
    } else if (al_truthy(xal_opt_kind_p(al_head(r)))) {
      return al_cons(al_sym("bool"), al_cat("(", al_tail(r), ").isNone"));
    } else if (al_is_pair(al_head(r)) && al_eq(al_head(al_head(r)), al_sym("rlist"))) {
      return al_cons(al_sym("bool"), al_cat("(decide (", al_tail(r), " = AVal.nil))"));
    } else {
      return nullptr;
    }
  } else if ((al_eq(hd, al_sym("length")) ||
      al_eq(hd, al_sym("len")) ||
      al_eq(hd, al_sym("string-length")) ||
      al_eq(hd, al_sym("vec-len"))) &&
    (len == int64_t{1})) {
    const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, nullptr);
    if (al_is_null(r)) {
      return nullptr;
    } else if (al_truthy(xaln_tag_p(r, al_sym("str"))) &&
      (al_eq(hd, al_sym("len")) || al_eq(hd, al_sym("string-length")))) {
      return al_cons(al_sym("int"), al_cat("(Int.ofNat (", al_tail(r), ").length)"));
    } else if (al_eq(hd, al_sym("vec-len")) && al_eq(al_head(r), al_sym("bvec"))) {
      return al_cons(al_sym("int"), al_cat("(Int.ofNat (", al_tail(r), ").length)"));
    } else if (((al_eq(hd, al_sym("length")) || al_eq(hd, al_sym("len"))) &&
        al_truthy(xal_list_kind_p(al_head(r)))) ||
      (al_eq(hd, al_sym("len")) && al_truthy(xal_typed_vec_len_kind_p(al_head(r))))) {
      return al_cons(al_sym("int"), al_cat("(Int.ofNat (", al_tail(r), ").length)"));
    } else if (al_truthy(xal_t18_aval_kind_p(al_head(r)))) {
      return xal_t18_expr_dispatch(hd, args, len, vt, tsigs, tenv, nullptr, expected_k, true);
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("if")) && (len == int64_t{3})) {
    const auto cond_e = al_nth(int64_t{0}, args);
    const auto ov = xal_opt_if_var(cond_e, vt);
    if (!al_is_null(ov)) {
      const auto v = al_at_c<0>(ov);
      const auto ik = al_at_c<1>(ov);
      const auto null_then = al_at_c<2>(ov);
      const auto lv = xal_contract_var(v, vt);
      const auto e_none = al_if(al_truthy(null_then), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{2}, args); });
      const auto e_some = al_if(al_truthy(null_then), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return al_nth(int64_t{1}, args); });
      const auto vt_some = al_put(vt, v, ik);
      const auto rn0 = xal_contract_term(e_none, vt, tsigs, tenv, expected_k);
      const auto exp_s = [&]() -> AlVal {
        if (!al_is_null(expected_k)) {
          return expected_k;
        } else if (al_is_null(rn0)) {
          return nullptr;
        } else {
          return al_head(rn0);
        }
      }();
      const auto rs = xal_contract_term(e_some, vt_some, tsigs, tenv, exp_s);
      const auto rn = al_if((al_is_null(rn0) && (!al_is_null(rs)) && al_is_null(expected_k)), [&]() { return xal_contract_term(e_none, vt, tsigs, tenv, al_head(rs)); }, [&]() { return rn0; });
      if ((!al_is_null(rn)) &&
        (!al_is_null(rs)) &&
        (!(al_is_null(xal_kind_join(al_head(rn), al_head(rs)))))) {
        return al_cons(xal_kind_join(al_head(rn), al_head(rs)), al_cat("(match ", lv, " with | none => ", al_tail(rn), " | some ", lv, " => ", al_tail(rs), ")"));
      } else {
        return nullptr;
      }
    } else {
      const auto pc = xal_contract_prop(cond_e, vt, tsigs, tenv);
      const auto vt_t = xal_vt_add_nz_from_pred(cond_e, vt);
      const auto vt_f = xal_vt_add_nz_from_pred(al_list(al_sym("not"), cond_e), vt);
      const auto rt0 = xal_contract_term(al_nth(int64_t{1}, args), vt_t, tsigs, tenv, expected_k);
      const auto exp_b = [&]() -> AlVal {
        if (!al_is_null(expected_k)) {
          return expected_k;
        } else if (al_is_null(rt0)) {
          return nullptr;
        } else {
          return al_head(rt0);
        }
      }();
      const auto rf = xal_contract_term(al_nth(int64_t{2}, args), vt_f, tsigs, tenv, exp_b);
      const auto rt = al_if((al_is_null(rt0) && (!al_is_null(rf)) && al_is_null(expected_k)), [&]() { return xal_contract_term(al_nth(int64_t{1}, args), vt_t, tsigs, tenv, al_head(rf)); }, [&]() { return rt0; });
      if ((!al_is_null(pc)) &&
        (!al_is_null(rt)) &&
        (!al_is_null(rf)) &&
        (!(al_is_null(xal_kind_join(al_head(rt), al_head(rf)))))) {
        return al_cons(xal_kind_join(al_head(rt), al_head(rf)), al_cat("(if _h : ", pc, " then ", al_tail(rt), " else ", al_tail(rf), ")"));
      } else {
        return nullptr;
      }
    }
  } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
    (len >= int64_t{2}) &&
    al_truthy(xal_proper_list_p(al_head(args)))) {
    const auto seq_p = al_eq(hd, al_sym("let*"));
    return xal_let_ok_nil(
      (info(xal_contract_let_binds(al_head(args), vt, tsigs, tenv, seq_p, nullptr, nullptr, vt)))(),
      [&]() -> AlVal {
        const auto pnames = al_at_c<0>(info);
        const auto vstrs = al_at_c<1>(info);
        const auto vt2 = al_at_c<2>(info);
        const auto rbody = xal_contract_progn_term(al_tail(args), vt2, tsigs, tenv, expected_k);
        if (al_is_null(rbody)) {
          return nullptr;
        } else if (al_truthy(seq_p) || al_is_null(pnames) || al_is_null(al_tail(pnames))) {
          return al_cons(al_head(rbody), xal_typed_let_star_emit(pnames, vstrs, al_tail(rbody)));
        } else {
          return al_cons(al_head(rbody), xal_emit_par_let_temps(pnames, vstrs, al_tail(rbody), int64_t{0}, nullptr));
        }
      }()
    );
  } else {
    return xal_contract_term_call(
      hd,
      args,
      len,
      vt,
      tsigs,
      tenv,
      expected_k,
      vmap,
      sop,
      smap,
      dmap
    );
  }
}

/// Resolve a constructor, structure operation, or declared function signature in a contract.
// local
[[nodiscard]] AlVal xal_contract_term_call(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto expected_k, auto vmap, auto sop, auto smap, auto dmap) {
  if ((!al_is_null(vmap)) && al_has(vmap, hd)) {
    return xal_contract_term_adt(hd, args, len, vt, tsigs, tenv, expected_k, vmap, smap, dmap);
  } else if ((!al_is_null(sop)) && al_has(sop, hd)) {
    return xal_contract_term_struct(hd, args, len, vt, tsigs, tenv, expected_k, sop, smap, dmap);
  } else if (al_has(tsigs, hd)) {
    const auto sig = al_get(tsigs, hd);
    const auto rk = al_at_c<0>(sig);
    const auto pks = al_at_c<1>(sig);
    const auto pvlens = al_at_c<2>(sig);
    if (!(al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs)))) {
      return nullptr;
    } else {
      return xal_let_ok_nil(
        (ra(xal_contract_call_args(args, pks, vt, tsigs, tenv, nullptr)))(),
        [&]() -> AlVal {
          const auto cname = al_cat(xal_lean_ident(hd), "_typed");
          const auto astrs = ra;
          return al_cons(rk, al_if(al_is_null(astrs), [&]() { return cname; }, [&]() { return al_cat("(", cname, " ", xal_join(astrs, " "), ")"); }));
        }()
      );
    }
  } else {
    return xal_t18_expr_dispatch(hd, args, len, vt, tsigs, tenv, nullptr, expected_k, true);
  }
}

/// Core contract term translator lowering arithmetic, vectors, structs, ADTs, and typed calls into Lean terms.
[[nodiscard]] AlVal xal_contract_term_core(auto expr, auto vt, auto tsigs, auto tenv, auto expected_k) {
  if (al_is_int(expr)) {
    return al_cons(al_sym("int"), xal_lean_int(expr));
  } else if (al_eq(expr, true)) {
    return al_cons(al_sym("bool"), "true");
  } else if (al_is_null(expr)) {
    if (al_truthy(xal_opt_kind_p(expected_k))) {
      return al_cons(expected_k, al_cat("(none : ", xal_kind_lean_type(expected_k), ")"));
    } else if (al_is_pair(expected_k) && al_eq(al_head(expected_k), al_sym("rlist"))) {
      return al_cons(expected_k, "AVal.nil");
    } else {
      return al_cons(al_sym("bool"), "false");
    }
  } else if (al_is_str(expr)) {
    return al_cons(al_sym("str"), xal_lean_bytes(expr));
  } else if (!al_is_null(xal_t12_symlit_name(expr))) {
    return al_cons(xal_t12_symset_kind(expr), al_cat("(AVal.sym ", xal_lean_str(xal_t12_symlit_name(expr)), ")"));
  } else if (al_is_sym(expr)) {
    const auto k = al_get(vt, expr);
    if (!al_is_null(k)) {
      return al_cons(k, xal_contract_var(expr, vt));
    } else {
      const auto vmap = xal_tenv_vmap(tenv);
      if ((!al_is_null(vmap)) && al_has(vmap, expr) && al_is_null(al_at_c<2>(al_get(vmap, expr)))) {
        const auto vi = al_get(vmap, expr);
        const auto tname = al_at_c<0>(vi);
        const auto vname = al_at_c<1>(vi);
        const auto tps = al_at_c<4>(vi);
        const auto cname = al_cat(xal_lean_type_ident(tname), ".", xal_lean_variant_ident(vname));
        if (al_is_null(tps)) {
          return al_cons(al_list(al_sym("data"), tname, nullptr), cname);
        } else if (al_is_pair(expected_k) &&
          al_truthy(xaln_tag_p(expected_k, al_sym("data"))) &&
          al_eq(al_head(al_tail(expected_k)), tname)) {
          return al_cons(expected_k, al_cat("(", cname, " : ", xal_kind_lean_type(expected_k), ")"));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (!al_is_sym(al_head(expr))) {
    return nullptr;
  } else if (!al_truthy(xal_proper_list_p(expr))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto len = xal_proper_list_len(args);
    const auto aop = xal_contract_arith_op(hd);
    const auto fxop = xal_fx_bin_int_fn(hd);
    const auto cop = xal_contract_cmp_prop_op(hd);
    const auto vmap = xal_tenv_vmap(tenv);
    const auto sop = xal_tenv_sop(tenv);
    const auto smap = xal_tenv_smap(tenv);
    const auto dmap = xal_tenv_dmap(tenv);
    if (!al_is_null(aop)) {
      if (al_equal(aop, "Int.fdiv") || al_equal(aop, "Int.fmod")) {
        if ((!(len == int64_t{2})) ||
          (!(al_truthy(xal_div_divisor_safe_p(al_nth(int64_t{1}, args), vt, nullptr))))) {
          return nullptr;
        } else {
          return xal_let_ok_nil(
            (ir(xal_int_args_contract(args, vt, tsigs, tenv, nullptr, nullptr)))(),
            al_cons(xal_int_arith_kind(al_head(ir)), xal_int_arith_term(aop, al_head(ir), al_tail(ir)))
          );
        }
      } else if (len == int64_t{0}) {
        if (al_equal(aop, "+")) {
          return al_cons(al_sym("int"), "0");
        } else if (al_equal(aop, "*")) {
          return al_cons(al_sym("int"), "1");
        } else {
          return nullptr;
        }
      } else if (len == int64_t{1}) {
        const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("int"));
        if (al_is_null(r) ||
          (!(al_truthy(xaln_tag_p(r, al_sym("int"))) || al_truthy(xal_utd_int_p(al_head(r)))))) {
          return nullptr;
        } else if (al_equal(aop, "-")) {
          return al_cons(al_sym("int"), al_cat("(0 - ", al_tail(r), ")"));
        } else {
          return r;
        }
      } else {
        return xal_let_ok_nil(
          (ir(xal_int_args_contract(args, vt, tsigs, tenv, nullptr, nullptr)))(),
          al_cons(xal_int_arith_kind(al_head(ir)), xal_int_arith_term(aop, al_head(ir), al_tail(ir)))
        );
      }
    } else if (!al_is_null(fxop)) {
      if (!(al_truthy(xal_fix61_expr_list_p(args, vt)))) {
        return nullptr;
      } else if (al_eq(hd, al_sym("fx-")) && (len == int64_t{1})) {
        const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("int"));
        if (al_is_null(r) || (!(al_truthy(xaln_tag_p(r, al_sym("int")))))) {
          return nullptr;
        } else {
          return al_cons(al_sym("int"), al_cat("(aFxSubInt 0 ", al_tail(r), ")"));
        }
      } else if ((al_eq(hd, al_sym("fx+")) || al_eq(hd, al_sym("fx*"))) && (len == int64_t{1})) {
        const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, al_sym("int"));
        if (al_is_null(r) || (!(al_truthy(xaln_tag_p(r, al_sym("int")))))) {
          return nullptr;
        } else {
          return al_cons(al_sym("int"), al_cat("(aFxWrap ", al_tail(r), ")"));
        }
      } else if (al_truthy(xal_fx_div_op_p(hd))) {
        if ((!(len == int64_t{2})) ||
          (!(al_truthy(xal_div_divisor_safe_p(al_nth(int64_t{1}, args), vt, true))))) {
          return nullptr;
        } else {
          return xal_let_ok_nil(
            (rs(xal_contract_term_list(args, vt, tsigs, tenv, al_sym("int"), nullptr)))(),
            al_cons(al_sym("int"), xal_fold_left(fxop, al_tail(rs), al_head(rs)))
          );
        }
      } else if (al_truthy((al_truthy(xal_int_bin_only_op_p(hd)) ? (len == int64_t{2}) : (len >= int64_t{2})))) {
        return xal_let_ok_nil(
          (rs(xal_contract_term_list(args, vt, tsigs, tenv, al_sym("int"), nullptr)))(),
          al_cons(al_sym("int"), xal_fold_left(fxop, al_tail(rs), al_head(rs)))
        );
      } else {
        return nullptr;
      }
    } else if (!al_is_null(cop)) {
      const auto p = xal_contract_prop(expr, vt, tsigs, tenv);
      if (al_is_null(p)) {
        return nullptr;
      } else {
        return al_cons(al_sym("bool"), al_cat("(decide (", p, "))"));
      }
    } else if (al_eq(hd, al_sym("and")) || al_eq(hd, al_sym("or")) || al_eq(hd, al_sym("not"))) {
      const auto p = xal_contract_prop(expr, vt, tsigs, tenv);
      const auto ko = al_if(al_eq(hd, al_sym("not")), [&]() { return al_cons(true, al_list(al_sym("bool"))); }, [&]() { return xal_contract_bool_operands(args, vt, tsigs, tenv, nullptr); });
      if (al_is_null(p) || al_is_null(al_head(ko))) {
        return nullptr;
      } else {
        return al_cons(al_if(al_eq(hd, al_sym("not")), [&]() { return al_sym("bool"); }, [&]() { return xal_andor_kind(hd, al_tail(ko)); }), al_cat("(decide (", p, "))"));
      }
    } else {
      return xal_contract_term_i64_vectors(
        hd,
        args,
        len,
        vt,
        tsigs,
        tenv,
        expected_k,
        vmap,
        sop,
        smap,
        dmap
      );
    }
  }
}

/// Translates a list of contract predicates into Lean `Prop` strings without threading refinements between siblings.
[[nodiscard]] AlVal xal_contract_prop_list(auto args, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto p = xal_contract_prop(al_head(args), vt, tsigs, tenv);
    if (al_is_null(p)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_contract_prop_list(al_tail(args), vt, tsigs, tenv, al_cons(p, acc));
    }
  }
}

/// Translates a conjunction of contract predicates left-to-right, threading earlier facts into `vt` for later conjuncts.
[[nodiscard]] AlVal xal_contract_prop_and_list(auto args, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(args)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto p = xal_contract_prop(al_head(args), vt, tsigs, tenv);
    if (al_is_null(p)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_contract_prop_and_list(
        al_tail(args),
        xal_vt_add_nz_from_pred(al_head(args), vt),
        tsigs,
        tenv,
        al_cons(p, acc)
      );
    }
  }
}

/// Emits contract `and` via nested dependent `if _h : ... then ... else False` when later clauses call typed functions.
[[nodiscard]] AlVal xal_contract_prop_and_dep(auto args, auto vt, auto tsigs, auto tenv) {
  if (al_is_null(args)) {
    return "True";
  } else if (al_is_null(al_tail(args))) {
    return xal_contract_prop(al_head(args), vt, tsigs, tenv);
  } else {
    const auto p1 = xal_contract_prop(al_head(args), vt, tsigs, tenv);
    if (al_is_null(p1)) {
      return nullptr;
    } else {
      const auto vt1 = xal_vt_add_nz_from_pred(al_head(args), vt);
      const auto p2 = xal_contract_prop_and_dep(al_tail(args), vt1, tsigs, tenv);
      if (al_is_null(p2)) {
        return nullptr;
      } else {
        return al_cat("(if _h : ", p1, " then ", p2, " else False)");
      }
    }
  }
}

/// Emits contract `or` via nested dependent `if _h : ... then True else ...` so negated earlier clauses refine later calls.
[[nodiscard]] AlVal xal_contract_prop_or_dep(auto args, auto vt, auto tsigs, auto tenv) {
  if (al_is_null(args)) {
    return "False";
  } else if (al_is_null(al_tail(args))) {
    return xal_contract_prop(al_head(args), vt, tsigs, tenv);
  } else {
    const auto p1 = xal_contract_prop(al_head(args), vt, tsigs, tenv);
    if (al_is_null(p1)) {
      return nullptr;
    } else {
      const auto vt1 = xal_vt_add_nz_from_pred(al_list(al_sym("not"), al_head(args)), vt);
      const auto p2 = xal_contract_prop_or_dep(al_tail(args), vt1, tsigs, tenv);
      if (al_is_null(p2)) {
        return nullptr;
      } else {
        return al_cat("(if _h : ", p1, " then True else ", p2, ")");
      }
    }
  }
}

/// Translates a boolean contract formula (`requires`/`ensures`) into a Lean 4 `Prop` expression.
[[nodiscard]] AlVal xal_contract_prop(auto expr, auto vt, auto tsigs, auto tenv) {
  if (al_eq(expr, true)) {
    return "True";
  } else if (al_is_null(expr)) {
    return "False";
  } else if (al_is_sym(expr)) {
    const auto k = al_get(vt, expr);
    if (al_eq(k, al_sym("bool")) || al_eq(k, al_sym("tbool"))) {
      return al_cat(xal_contract_var(expr, vt), " = true");
    } else {
      return nullptr;
    }
  } else if (!al_is_pair(expr)) {
    return nullptr;
  } else if (!al_is_sym(al_head(expr))) {
    return nullptr;
  } else if (!al_truthy(xal_proper_list_p(expr))) {
    return nullptr;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto len = xal_proper_list_len(args);
    const auto cop = xal_contract_cmp_prop_op(hd);
    if (al_eq(hd, al_sym("__xal_t18_all"))) {
      return xal_t18_all_prop(args, vt, tsigs, tenv);
    } else if (al_eq(hd, al_sym("__xal_t18_rec"))) {
      return xal_t18_rec_prop(args, vt, tsigs, tenv);
    } else if (al_eq(hd, al_sym("null")) && (len == int64_t{1})) {
      const auto r = xal_contract_term(al_head(args), vt, tsigs, tenv, nullptr);
      if (al_is_null(r)) {
        return nullptr;
      } else if (al_is_pair(al_head(r)) && al_eq(al_head(al_head(r)), al_sym("rlist"))) {
        return al_cat("(", al_tail(r), " = AVal.nil)");
      } else if (al_truthy(xal_list_kind_p(al_head(r)))) {
        return al_cat("(", al_tail(r), ").isEmpty = true");
      } else if (al_truthy(xal_opt_kind_p(al_head(r)))) {
        return al_cat("(", al_tail(r), ").isNone = true");
      } else {
        return nullptr;
      }
    } else if (!al_is_null(cop)) {
      if ((!(len == int64_t{2})) ||
        (al_truthy(xal_fx_cmp_op_p(hd)) && (!(al_truthy(xal_fix61_expr_list_p(args, vt)))))) {
        return nullptr;
      } else {
        const auto r0a = xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr);
        const auto r1 = al_if((!al_is_null(r0a)), [&]() { return xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_head(r0a)); }, [&]() { return xal_contract_term(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr); });
        const auto r0 = al_if((al_is_null(r0a) && (!al_is_null(r1))), [&]() { return xal_contract_term(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_head(r1)); }, [&]() { return r0a; });
        if ((!al_is_null(r0)) &&
          (!al_is_null(r1)) &&
          al_truthy([&]() -> AlVal {
            if (al_eq(hd, al_sym("eq")) || al_eq(hd, al_sym("equal"))) {
              return al_or(
                xal_t12_sym_cmp_ok_p(al_head(r0), al_head(r1)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_head(r0), al_head(r1)),
                    [&]() -> AlVal {
                      return xal_comparison_kind_p(hd, al_head(r0), tenv);
                    }
                  );
                }
              );
            } else {
              return al_or(
                xal_int_operand_pair_ok_p(al_head(r0), al_head(r1), xal_fx_cmp_op_p(hd)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_head(r0), al_head(r1)),
                    [&]() -> AlVal {
                      return xal_t21a_nt_cmp_kind_p(hd, al_head(r0), tenv);
                    }
                  );
                }
              );
            }
          }())) {
          const auto is_fx = xal_fx_cmp_op_p(hd);
          const auto s0 = al_if(al_truthy(is_fx), [&]() { return al_cat("(aFxWrap ", al_tail(r0), ")"); }, [&]() { return xal_t21a_nt_cmp_term(al_head(r0), al_tail(r0), tenv); });
          const auto s1 = al_if(al_truthy(is_fx), [&]() { return al_cat("(aFxWrap ", al_tail(r1), ")"); }, [&]() { return xal_t21a_nt_cmp_term(al_head(r1), al_tail(r1), tenv); });
          return al_cat(s0, " ", cop, " ", s1);
        } else {
          return nullptr;
        }
      }
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
      (len >= int64_t{2}) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      const auto seq_p = al_eq(hd, al_sym("let*"));
      return xal_let_ok_nil(
        (info(xal_contract_let_binds(al_head(args), vt, tsigs, tenv, seq_p, nullptr, nullptr, vt)))(),
        [&]() -> AlVal {
          const auto pnames = al_at_c<0>(info);
          const auto vstrs = al_at_c<1>(info);
          const auto vt2 = al_at_c<2>(info);
          const auto pbody = xal_contract_progn_prop(al_tail(args), vt2, tsigs, tenv);
          if (al_is_null(pbody)) {
            return nullptr;
          } else if (al_truthy(seq_p) || al_is_null(pnames) || al_is_null(al_tail(pnames))) {
            return xal_typed_let_star_emit(pnames, vstrs, pbody);
          } else {
            return xal_emit_par_let_temps(pnames, vstrs, pbody, int64_t{0}, nullptr);
          }
        }()
      );
    } else if (al_eq(hd, al_sym("and"))) {
      if (len == int64_t{0}) {
        return "True";
      } else if (len == int64_t{1}) {
        return xal_contract_prop(al_head(args), vt, tsigs, tenv);
      } else if (al_truthy(xal_expr_has_tsigs_call_p(al_tail(args), tsigs))) {
        return xal_contract_prop_and_dep(args, vt, tsigs, tenv);
      } else {
        return xal_let_ok_nil(
          (ps(xal_contract_prop_and_list(args, vt, tsigs, tenv, nullptr)))(),
          xal_fold_infix("∧", al_tail(ps), al_head(ps))
        );
      }
    } else if (al_eq(hd, al_sym("or"))) {
      if (len == int64_t{0}) {
        return "False";
      } else if (len == int64_t{1}) {
        return xal_contract_prop(al_head(args), vt, tsigs, tenv);
      } else if (al_truthy(xal_expr_has_tsigs_call_p(al_tail(args), tsigs))) {
        return xal_contract_prop_or_dep(args, vt, tsigs, tenv);
      } else {
        return xal_let_ok_nil(
          (ps(xal_contract_prop_list(args, vt, tsigs, tenv, nullptr)))(),
          xal_fold_infix("∨", al_tail(ps), al_head(ps))
        );
      }
    } else if (al_eq(hd, al_sym("not"))) {
      if (!(len == int64_t{1})) {
        return nullptr;
      } else {
        const auto p = xal_contract_prop(al_head(args), vt, tsigs, tenv);
        if (al_is_null(p)) {
          return nullptr;
        } else {
          return al_cat("(¬ (", p, "))");
        }
      }
    } else if (al_eq(hd, al_sym("if")) && (len == int64_t{3})) {
      const auto cond_e = al_nth(int64_t{0}, args);
      const auto ov = xal_opt_if_var(cond_e, vt);
      if (!al_is_null(ov)) {
        const auto v = al_at_c<0>(ov);
        const auto ik = al_at_c<1>(ov);
        const auto null_then = al_at_c<2>(ov);
        const auto lv = xal_contract_var(v, vt);
        const auto e_none = al_if(al_truthy(null_then), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return al_nth(int64_t{2}, args); });
        const auto e_some = al_if(al_truthy(null_then), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return al_nth(int64_t{1}, args); });
        const auto pn = xal_contract_prop(e_none, vt, tsigs, tenv);
        const auto ps = xal_contract_prop(e_some, al_put(vt, v, ik), tsigs, tenv);
        if ((!al_is_null(pn)) && (!al_is_null(ps))) {
          return al_cat("(match ", lv, " with | none => ", pn, " | some ", lv, " => ", ps, ")");
        } else {
          return nullptr;
        }
      } else {
        const auto pc = xal_contract_prop(cond_e, vt, tsigs, tenv);
        const auto vt_t = xal_vt_add_nz_from_pred(cond_e, vt);
        const auto vt_f = xal_vt_add_nz_from_pred(al_list(al_sym("not"), cond_e), vt);
        const auto pt = xal_contract_prop(al_nth(int64_t{1}, args), vt_t, tsigs, tenv);
        const auto pf = xal_contract_prop(al_nth(int64_t{2}, args), vt_f, tsigs, tenv);
        if ((!al_is_null(pc)) && (!al_is_null(pt)) && (!al_is_null(pf))) {
          return al_cat("(if _h : ", pc, " then ", pt, " else ", pf, ")");
        } else {
          return nullptr;
        }
      }
    } else {
      const auto rt = xal_contract_term(expr, vt, tsigs, tenv, al_sym("bool"));
      if (al_truthy(xal_boolish_p(rt))) {
        return al_cat(al_tail(rt), " = true");
      } else {
        return nullptr;
      }
    }
  }
}

/// Emits `(_h_reqN : Prop)` hypothesis binders for a `<name>_spec` theorem while threading preconditions into `vt`.
[[nodiscard]] AlVal xal_contract_req_params(auto reqs, auto idx, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(reqs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto p = xal_contract_prop(al_head(reqs), vt, tsigs, tenv);
    if (al_is_null(p)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_contract_req_params(
        al_tail(reqs),
        al_fx_add(idx, int64_t{1}),
        xal_vt_add_nz_from_pred(al_head(reqs), vt),
        tsigs,
        tenv,
        al_cons(al_cat("(_h_req", al_str(idx), " : ", p, ")"), acc)
      );
    }
  }
}

/// Emits auto-discharged `(_h_reqN : Prop := by ...)` precondition binders on recursive/contracted `_typed` functions.
[[nodiscard]] AlVal xal_rec_req_binders(auto reqs, auto idx, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(reqs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto p = xal_contract_prop(al_head(reqs), vt, tsigs, tenv);
    if (al_is_null(p)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_rec_req_binders(
        al_tail(reqs),
        al_fx_add(idx, int64_t{1}),
        xal_vt_add_nz_from_pred(al_head(reqs), vt),
        tsigs,
        tenv,
        al_cons(al_cat("(_h_req", al_str(idx), " : ", p, " := ", xal_t18_req_tac(tenv), ")"), acc)
      );
    }
  }
}

/// Generates the ordered list of `_h_req0`, `_h_req1`, ... hypothesis names passed to a `_typed` call in its spec theorem.
[[nodiscard]] AlVal xal_rec_req_names(auto reqs, auto idx, auto acc) {
  if (al_is_null(reqs)) {
    return al_reverse(acc);
  } else {
    return xal_rec_req_names(
      al_tail(reqs),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("_h_req", al_str(idx)), acc)
    );
  }
}

/// Formats encoded Lean parameter variable names separated by spaces for function application.
[[nodiscard]] AlVal xal_fmt_param_names(auto params, auto acc) {
  if (al_is_null(params)) {
    return xal_join(al_reverse(acc), " ");
  } else {
    return xal_fmt_param_names(al_tail(params), al_cons(xal_lean_var(al_head(params)), acc));
  }
}

/// Iteratively checks whether any expression in a worklist mentions a target symbol (e.g. `result` in `ensures`).
[[nodiscard]] AlVal xal_expr_mentions_sym_work(auto work, auto target) {
  if (al_is_null(work)) {
    return nullptr;
  } else {
    const auto cur = al_head(work);
    const auto rem = al_tail(work);
    if (al_is_sym(cur)) {
      if (al_eq(cur, target)) {
        return true;
      } else {
        return xal_expr_mentions_sym_work(rem, target);
      }
    } else if (al_is_pair(cur)) {
      return xal_expr_mentions_sym_work(al_cons(al_head(cur), al_cons(al_tail(cur), rem)), target);
    } else {
      return xal_expr_mentions_sym_work(rem, target);
    }
  }
}

/// Collects transitive non-recursive `_typed` callees so non-recursive spec theorems can unfold them via `dsimp only`.
[[nodiscard]] AlVal xal_collect_typed_callees_loop(auto work, auto cg, auto nf, auto tsigs, auto visited, auto acc) {
  if (al_is_null(work)) {
    return al_reverse(acc);
  } else {
    const auto cur = al_head(work);
    const auto rem = al_tail(work);
    if (al_has(visited, cur)) {
      return xal_collect_typed_callees_loop(rem, cg, nf, tsigs, visited, acc);
    } else {
      const auto visited1 = al_put(visited, cur, true);
      const auto callees = al_get(cg, cur);
      const auto work1 = xal_append_fast(callees, rem);
      const auto acc1 = al_if((al_has(tsigs, cur) && (!(al_has(nf, cur)))), [&]() { return al_cons(al_cat(xal_lean_ident(cur), "_typed"), acc); }, [&]() { return acc; });
      return xal_collect_typed_callees_loop(work1, cg, nf, tsigs, visited1, acc1);
    }
  }
}

/// Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments in O(N) time.
// local
[[nodiscard]] std::string xal_fmt_try_unfolds_loop(XalStrlist callees, auto acc) {
  if (al_is_null(callees)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_fmt_try_unfolds_loop(
      al_tail(callees),
      al_cons(al_cat("(try unfold ", al_head(callees), " at *); "), acc)
    );
  }
}

/// Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments.
/// `unfold` in Lean 4 is strict and aborts when any listed identifier is absent from
/// the goal, so we must guard each callee individually (a helper called only inside
/// `(requires ...)` lives in `_h_req*` hypotheses, not the goal; `at *` reaches them).
// local
[[nodiscard]] std::string xal_fmt_try_unfolds(XalStrlist callees, std::string acc) {
  if (al_is_null(callees)) {
    return acc;
  } else {
    return al_cat(acc, xal_fmt_try_unfolds_loop(callees, nullptr));
  }
}

/// Wave-T11 `i64 <: int` widening: reports whether any type in a list is the fix61-ranged `i64`/`fixnum`.
[[nodiscard]] AlVal xal_any_i64_type_p(auto tys) {
  if (!al_is_pair(tys)) {
    return nullptr;
  } else if (al_truthy(xal_i64_type_p(al_head(tys)))) {
    return true;
  } else {
    return xal_any_i64_type_p(al_tail(tys));
  }
}

/// Reports whether any type in a list is the exact arbitrary-precision `int`.
[[nodiscard]] AlVal xal_any_int_exact_type_p(auto tys) {
  if (!al_is_pair(tys)) {
    return nullptr;
  } else if (al_truthy(xal_int_exact_type_p(al_head(tys)))) {
    return true;
  } else {
    return xal_any_int_exact_type_p(al_tail(tys));
  }
}

/// True exactly where a function widens `i64` into an exact `int` position (an `i64` parameter together with
/// an exact `int` parameter or return type), the only signatures that need the widened fix61 range facts.
[[nodiscard]] AlVal xal_widens_i64_to_int_p(auto ptypes, auto ret_ty) {
  return al_and(
    xal_any_i64_type_p(ptypes),
    [&]() -> AlVal {
      return al_or(
        xal_int_exact_type_p(ret_ty),
        [&]() -> AlVal {
          return xal_any_int_exact_type_p(ptypes);
        }
      );
    }
  );
}

/// Emits `(_h_fix61_N : -2^60 <= x /\ x <= 2^60-1)` hypothesis binders carrying each `i64` parameter's runtime
/// range into a `_spec` theorem, so a value widened to the exact `int` keeps its fix61 bounds.  The runtime
/// `aIn61` parameter guard rejects every out-of-range argument before the body runs, so the hypothesis holds
/// on exactly the runs the partial-correctness statement is about.
[[nodiscard]] AlVal xal_fix61_spec_binders(auto params, auto ptypes, auto idx, auto acc) {
  if (al_is_null(params) || (!al_is_pair(ptypes))) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    const auto ty = al_head(ptypes);
    return xal_fix61_spec_binders(
      al_tail(params),
      al_tail(ptypes),
      al_fx_add(idx, int64_t{1}),
      al_if(al_truthy(xal_i64_type_p(ty)), [&]() { return al_cons(al_cat("(_h_fix61_", al_str(idx), " : -1152921504606846976 ≤ ", xal_lean_var(p), " ∧ ", xal_lean_var(p), " ≤ 1152921504606846975)"), acc); }, [&]() { return acc; })
    );
  }
}

/// Emits a Lean `<name>_spec` theorem (plus `#print axioms`) proving a function's `ensures` contract under its length, record, and `requires` hypotheses.
[[nodiscard]] AlVal xal_try_emit_spec_theorem(auto lname, auto nm, auto params, auto pkinds, auto ptypes, auto ret_ty, auto vfacts, auto rfacts, auto reqs, auto ens, auto ret_k, auto vt0, auto tsigs, auto tenv, auto cg, auto nf, auto is_rec, auto has_reqs) {
  if (al_is_null(ens)) {
    return "";
  } else {
    const auto rparams = xal_contract_req_params(reqs, int64_t{0}, vt0, tsigs, tenv, nullptr);
    if (al_is_null(al_head(rparams))) {
      return "";
    } else {
      const auto res_binder = "__xal_result";
      const auto let_binder = al_if(al_truthy(xal_expr_mentions_sym_work(ens, al_sym("result"))), [&]() { return res_binder; }, [&]() { return "_"; });
      const auto vt_req = xal_vt_add_nz_from_preds(reqs, vt0);
      const auto vt_ens = al_put(xal_vt_put_var(vt_req, al_sym("result"), ret_k), int64_t{8}, res_binder);
      const auto ep_res = xal_contract_prop_list(ens, vt_ens, tsigs, tenv, nullptr);
      if (al_is_null(al_head(ep_res))) {
        return "";
      } else {
        const auto eprops = al_tail(ep_res);
        const auto ens_prop = al_if(al_is_null(al_tail(eprops)), [&]() { return al_head(eprops); }, [&]() { return xal_fold_infix("∧", al_tail(eprops), al_head(eprops)); });
        const auto tpstr = xal_fmt_typed_params_loop(params, pkinds, nullptr);
        const auto vlstrs = xal_vlen_spec_binders(vfacts, int64_t{0}, nullptr);
        const auto rcstrs = xal_t18_rec_spec_binders(rfacts, int64_t{0}, nullptr);
        const auto fixstrs = [&]() -> AlVal {
          if (al_truthy(xal_widens_i64_to_int_p(ptypes, ret_ty)) ||
            al_truthy(xal_t18_needs_fix61_p(ptypes, ret_ty, xal_tenv_rmap(tenv)))) {
            return xal_fix61_spec_binders(params, ptypes, int64_t{0}, nullptr);
          } else {
            return nullptr;
          }
        }();
        const auto rstrs = xal_append_fast(
          vlstrs,
          xal_append_fast(rcstrs, xal_append_fast(al_tail(rparams), fixstrs))
        );
        const auto all_binders = [&]() -> AlVal {
          if (al_is_null(rstrs)) {
            return tpstr;
          } else if (al_len(tpstr) == int64_t{0}) {
            return xal_join(rstrs, " ");
          } else {
            return al_cat(tpstr, " ", xal_join(rstrs, " "));
          }
        }();
        const auto pnames = xal_fmt_param_names(params, nullptr);
        const auto vlnames = xal_vlen_arg_names(vfacts, int64_t{0}, nullptr);
        const auto rcnames = xal_t18_rec_arg_names(rfacts, int64_t{0}, nullptr);
        const auto reqnames = al_if(al_truthy(has_reqs), [&]() { return xal_rec_req_names(reqs, int64_t{0}, nullptr); }, [&]() { return nullptr; });
        const auto rnames = xal_join(xal_append_fast(vlnames, xal_append_fast(rcnames, reqnames)), " ");
        const auto call_args = [&]() -> AlVal {
          if ((al_len(pnames) == int64_t{0}) && (al_len(rnames) == int64_t{0})) {
            return "";
          } else if (al_len(pnames) == int64_t{0}) {
            return rnames;
          } else if (al_len(rnames) == int64_t{0}) {
            return pnames;
          } else {
            return al_cat(pnames, " ", rnames);
          }
        }();
        const auto call_rhs = al_if((al_len(call_args) == int64_t{0}), [&]() { return al_cat(lname, "_typed"); }, [&]() { return al_cat(lname, "_typed ", call_args); });
        const auto sig_binders = al_if((al_len(all_binders) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", all_binders); });
        const auto unfold_callees = [&]() -> AlVal {
          if (al_truthy(is_rec) || al_is_null(cg)) {
            return al_list(al_cat(lname, "_typed"));
          } else {
            const auto c_extra = xal_collect_calls_loop(xal_append_fast(reqs, ens), tsigs, nullptr);
            return xal_collect_typed_callees_loop(
              xal_append_fast(al_get(cg, nm), c_extra),
              cg,
              nf,
              tsigs,
              al_put(AlMap{}, nm, true),
              al_list(al_cat(lname, "_typed"))
            );
          }
        }();
        const auto gargs = xal_t18_grind_args(tenv);
        const auto proof_tac = al_if(al_truthy(is_rec), [&]() { return al_cat("  fun_induction ", call_rhs, " <;> (try simp_all +zetaDelta) <;>\n", "    (repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all +zetaDelta | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [", gargs, "]));\n", "    all_goals (try omega); all_goals (try (simp_all +zetaDelta; omega)); all_goals (try decide); all_goals (try grind [", gargs, "])\n"); }, [&]() { return al_cat("  ", xal_fmt_try_unfolds(unfold_callees, ""), "\n", "    first\n", "    | rfl\n", "    | omega\n", "    | (simp only [aFxWrap, aFxModVal, aFxHalf] at *; omega)\n", "    | (simp only [aFxWrap, aFxModVal, aFxHalf]; decide)\n", "    | grind (splits := 32)\n", "    | grind [", gargs, "]\n", "    | (dsimp only; grind [aFxWrap_of_bounds, aFxWrap_aFxMulInt, aFxWrap_aFxAddInt, aFxWrap_aFxSubInt, aFxWrap_aFxDivInt, aFxAddInt, aFxSubInt, aFxMulInt_of_small])\n", "    | ((repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [", gargs, "]));\n", "       all_goals (try omega); all_goals (try (simp_all; omega)); all_goals (try decide); all_goals (try grind [", gargs, "]))\n"); });
        return al_cat("set_option linter.unusedSimpArgs false in\n", "theorem ", lname, "_spec", sig_binders, " :\n", "    let ", let_binder, " := ", call_rhs, "\n", "    ", ens_prop, " := by\n", proof_tac, "#print axioms ", lname, "_spec\n\n");
      }
    }
  }
}

/// Emits a `@[simp] private theorem __xal_vlen_<name>` recording the exact return length of a non-recursive length-indexed vector helper.
// local
[[nodiscard]] AlVal xal_try_emit_vlen_theorem(auto lname, auto nm, auto params, auto pkinds, auto vfacts, auto reqs, auto ret_vlen, auto vt0, auto tsigs, auto tenv, auto cg, auto nf, auto has_reqs) {
  const auto rparams = xal_contract_req_params(reqs, int64_t{0}, vt0, tsigs, tenv, nullptr);
  if (al_is_null(al_head(rparams))) {
    return "";
  } else {
    const auto tpstr = xal_fmt_typed_params_loop(params, pkinds, nullptr);
    const auto vlstrs = xal_vlen_spec_binders(vfacts, int64_t{0}, nullptr);
    const auto rstrs = xal_append_fast(vlstrs, al_tail(rparams));
    const auto all_binders = [&]() -> AlVal {
      if (al_is_null(rstrs)) {
        return tpstr;
      } else if (al_len(tpstr) == int64_t{0}) {
        return xal_join(rstrs, " ");
      } else {
        return al_cat(tpstr, " ", xal_join(rstrs, " "));
      }
    }();
    const auto pnames = xal_fmt_param_names(params, nullptr);
    const auto vlnames = xal_vlen_arg_names(vfacts, int64_t{0}, nullptr);
    const auto reqnames = al_if(al_truthy(has_reqs), [&]() { return xal_rec_req_names(reqs, int64_t{0}, nullptr); }, [&]() { return nullptr; });
    const auto rnames = xal_join(xal_append_fast(vlnames, reqnames), " ");
    const auto call_args = [&]() -> AlVal {
      if ((al_len(pnames) == int64_t{0}) && (al_len(rnames) == int64_t{0})) {
        return "";
      } else if (al_len(pnames) == int64_t{0}) {
        return rnames;
      } else if (al_len(rnames) == int64_t{0}) {
        return pnames;
      } else {
        return al_cat(pnames, " ", rnames);
      }
    }();
    const auto call_rhs = al_if((al_len(call_args) == int64_t{0}), [&]() { return al_cat(lname, "_typed"); }, [&]() { return al_cat(lname, "_typed ", call_args); });
    const auto sig_binders = al_if((al_len(all_binders) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", all_binders); });
    const auto unfold_callees = [&]() -> AlVal {
      if (al_is_null(cg)) {
        return al_list(al_cat(lname, "_typed"));
      } else {
        return xal_collect_typed_callees_loop(
          al_get(cg, nm),
          cg,
          nf,
          tsigs,
          al_put(AlMap{}, nm, true),
          al_list(al_cat(lname, "_typed"))
        );
      }
    }();
    return al_cat("set_option linter.unusedSimpArgs false in\n", "@[simp] private theorem __xal_vlen_", lname, sig_binders, " :\n", "    (", call_rhs, ").length = ", al_str(ret_vlen), " := by\n", "  dsimp only [", xal_join(unfold_callees, ", "), "]; repeat (first | rfl | (split <;> try dsimp only) | omega | simp_all)\n\n");
  }
}

/// Translates a single `decreases` expression into a Lean well-founded termination measure (`.toNat` or `sizeOf`).
[[nodiscard]] AlVal xal_dec_atom(auto expr, auto vt, auto tsigs, auto tenv) {
  const auto r = xal_typed_expr(expr, vt, tsigs, tenv, nullptr, nullptr);
  if (al_is_null(r)) {
    return nullptr;
  } else {
    const auto k = al_head(r);
    const auto s = al_tail(r);
    if (al_eq(k, al_sym("int"))) {
      if (al_is_int(expr)) {
        return al_cat("Int.toNat ", s);
      } else {
        return al_cat(s, ".toNat");
      }
    } else if (al_eq(k, al_sym("i64vec")) ||
      al_eq(k, al_sym("i32vec")) ||
      al_eq(k, al_sym("u8vec")) ||
      al_eq(k, al_sym("f32vec")) ||
      al_eq(k, al_sym("f64vec")) ||
      al_eq(k, al_sym("bvec")) ||
      al_truthy(xal_list_kind_p(k)) ||
      (al_is_pair(k) && al_truthy(xaln_tag_p(k, al_sym("data"))))) {
      return al_cat("sizeOf ", s);
    } else {
      return nullptr;
    }
  }
}

/// `(>= m 0)` obligations for every int-kinded `decreases` measure (list/vector/ADT sizes are never negative).
[[nodiscard]] AlVal xal_dec_nonneg_obligations(auto decs, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(decs)) {
    return al_reverse(acc);
  } else {
    const auto r = xal_typed_expr(al_head(decs), vt, tsigs, tenv, nullptr, nullptr);
    return xal_dec_nonneg_obligations(
      al_tail(decs),
      vt,
      tsigs,
      tenv,
      al_if(((!al_is_null(r)) && al_eq(al_head(r), al_sym("int"))), [&]() { return al_cons(al_list(al_sym(">="), al_head(decs), int64_t{0}), acc); }, [&]() { return acc; })
    );
  }
}

/// Translates all expressions in a `(decreases ...)` clause into Lean termination measure components.
[[nodiscard]] AlVal xal_dec_list(auto decs, auto vt, auto tsigs, auto tenv, auto acc) {
  if (al_is_null(decs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto a = xal_dec_atom(al_head(decs), vt, tsigs, tenv);
    if (al_is_null(a)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_dec_list(al_tail(decs), vt, tsigs, tenv, al_cons(a, acc));
    }
  }
}

/// Emits Lean `termination_by` and `decreasing_by` clauses from a function's `decreases` measure expressions.
[[nodiscard]] AlVal xal_emit_termination_by(auto decs, auto vt, auto tsigs, auto tenv) {
  return xal_let_ok_nil(
    (ms(xal_dec_list(decs, vt, tsigs, tenv, nullptr)))(),
    [&]() -> AlVal {
      if (al_is_null(ms)) {
        return nullptr;
      } else {
        const auto meas = al_if(al_is_null(al_tail(ms)), [&]() { return al_head(ms); }, [&]() { return al_cat("(", xal_join(ms, ", "), ")"); });
        return al_cat("\ntermination_by ", meas, "\ndecreasing_by all_goals (try simp_wf); first | omega | simp_all | (simp_all; omega)");
      }
    }()
  );
}

/// Checks whether any parameter has an inductive `data` type, enabling structural recursion without `decreases`.
[[nodiscard]] AlVal xal_has_data_param_p(auto pkinds) {
  if (al_is_null(pkinds)) {
    return nullptr;
  } else {
    const auto k = al_head(pkinds);
    if (al_is_pair(k) && al_truthy(xaln_tag_p(k, al_sym("data")))) {
      return true;
    } else {
      return xal_has_data_param_p(al_tail(pkinds));
    }
  }
}

/// Removes a list of shadowed type-parameter symbols from a struct/data declaration map.
[[nodiscard]] AlVal xal_map_del_syms(auto m, auto syms) {
  if (al_is_null(syms) || al_is_null(m)) {
    return m;
  } else {
    return xal_map_del_syms(
      al_if(al_has(m, al_head(syms)), [&]() { return al_del(m, al_head(syms)); }, [&]() { return m; }),
      al_tail(syms)
    );
  }
}

/// Extracts a `{fn-sym -> (ret-len . param-vlens)}` map from `tsigs` for return-length propagation in `vt` key 14.
// local
[[nodiscard]] AlVal xal_tsigs_ret_vlens_loop(auto ks, auto tsigs, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto sig = al_get(tsigs, k);
    const auto vl = al_at_c<3>(sig);
    return xal_tsigs_ret_vlens_loop(
      al_tail(ks),
      tsigs,
      al_if(al_is_null(vl), [&]() { return acc; }, [&]() { return al_put(acc, k, al_cons(vl, al_at_c<2>(sig))); })
    );
  }
}

/// Extracts the set of `tsigs` functions declared to return `i64` for `vt` key 15: their results are runtime
/// range-guarded fixnums, so an `fx*` operand may be a call to one.  A function declared `-> int` shares the
/// `'int` KIND but returns an EXACT integer with no 61-bit guard, so entry 4 of its signature marks it exact
/// and it is excluded here.
// local
[[nodiscard]] AlVal xal_tsigs_fix61_fns_loop(auto ks, auto tsigs, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto sig = al_get(tsigs, k);
    return xal_tsigs_fix61_fns_loop(
      al_tail(ks),
      tsigs,
      al_if((al_eq(al_at_c<0>(sig), al_sym("int")) && (!al_truthy(xal_tsig_ret_exact_p(sig)))), [&]() { return al_put(acc, k, true); }, [&]() { return acc; })
    );
  }
}

/// True when a `tsigs` entry records an exact arbitrary-precision `int` return type.
// local
[[nodiscard]] AlVal xal_tsig_ret_exact_p(auto sig) {
  return ((al_len(sig) >= int64_t{5}) && (!al_is_null(al_at_c<4>(sig))));
}

/// Build the `(fn-vlens . fn-fix61)` incremental cache once from an existing `tsigs` map.
// local
[[nodiscard]] AlVal xal_tsigs_make_cache(auto tsigs) {
  if (al_is_null(tsigs) || (al_len(tsigs) == int64_t{0})) {
    return al_cons(AlMap{}, AlMap{});
  } else {
    const auto ks = al_map_keys(tsigs);
    return al_cons(xal_tsigs_ret_vlens_loop(ks, tsigs, AlMap{}), xal_tsigs_fix61_fns_loop(ks, tsigs, AlMap{}));
  }
}

/// Update the `(fn-vlens . fn-fix61)` cache in O(1) when one new typed signature is registered.
// local
[[nodiscard]] AlVal xal_tsigs_cache_add(auto cache, auto nm, auto sig) {
  const auto vl = al_at_c<3>(sig);
  const auto vlens = al_if(al_is_null(vl), [&]() { return al_head(cache); }, [&]() { return al_put(al_head(cache), nm, al_cons(vl, al_at_c<2>(sig))); });
  const auto fix61 = al_if((al_eq(al_at_c<0>(sig), al_sym("int")) && (!al_truthy(xal_tsig_ret_exact_p(sig)))), [&]() { return al_put(al_tail(cache), nm, true); }, [&]() { return al_tail(cache); });
  return al_cons(vlens, fix61);
}

/// Emits a native `<name>_typed` companion using pre-indexed `tcache = (fn-vlens . fn-fix61)` in O(1) per defun.
// local
[[nodiscard]] AlVal xal_try_emit_typed_defun_c(auto d, auto tsigs, auto tcache, auto tenv, auto cg, auto nf, auto is_rec, auto in_mutual) {
  const auto nm = al_at_c<0>(d);
  const auto lname = xal_lean_ident(nm);
  const auto params = al_at_c<1>(d);
  const auto body = al_at_c<2>(d);
  const auto ptypes = al_at_c<3>(d);
  const auto ret_ty = al_at_c<4>(d);
  const auto reqs = al_at_c<6>(d);
  const auto ens = al_at_c<7>(d);
  const auto decs = al_at_c<8>(d);
  const auto fn_tparams = al_at_c<12>(d);
  const auto has_ens = (!al_is_null(ens));
  const auto has_contract = al_or(
    (!al_is_null(reqs)),
    [&]() -> AlVal {
      return al_or(has_ens, [&]() -> AlVal { return (!al_is_null(decs)); });
    }
  );
  const auto fail_msg = al_cat("Lean verify error: cannot extract contract for ", al_str(nm));
  const auto smap = xal_map_del_syms(xal_tenv_smap(tenv), fn_tparams);
  const auto dmap = xal_map_del_syms(xal_tenv_dmap(tenv), fn_tparams);
  const auto tenv1 = [&]() -> AlVal {
    if (al_is_null(fn_tparams)) {
      return tenv;
    } else {
      return std::vector<AlVal>{
        smap,
        dmap,
        xal_tenv_vmap(tenv),
        xal_tenv_sop(tenv),
        nullptr,
        xal_tenv_rmap(tenv),
      };
    }
  }();
  const auto ret_k = al_if(((!al_is_null(fn_tparams)) && (!al_truthy(has_contract))), [&]() { return nullptr; }, [&]() { return xal_type_kind(ret_ty, smap, dmap); });
  if (al_is_null(ret_k) || al_is_null(body) || (al_truthy(is_rec) && al_truthy(in_mutual))) {
    if (al_truthy(has_contract)) {
      return std::vector<AlVal>{nullptr, fail_msg, tsigs};
    } else {
      return std::vector<AlVal>{true, "", tsigs};
    }
  } else {
    const auto pks_res = xal_typed_param_kinds(ptypes, smap, dmap, nullptr);
    if (al_is_null(al_head(pks_res))) {
      if (al_truthy(has_contract)) {
        return std::vector<AlVal>{nullptr, fail_msg, tsigs};
      } else {
        return std::vector<AlVal>{true, "", tsigs};
      }
    } else {
      const auto pkinds = al_tail(pks_res);
      const auto rec_ok = al_or(
        (!al_truthy(is_rec)),
        [&]() -> AlVal {
          return al_or((!al_is_null(decs)), [&]() -> AlVal { return xal_has_data_param_p(pkinds); });
        }
      );
      if (!al_truthy(rec_ok)) {
        if (al_truthy(has_contract)) {
          return std::vector<AlVal>{nullptr, fail_msg, tsigs};
        } else {
          return std::vector<AlVal>{true, "", tsigs};
        }
      } else {
        const auto allow_big = al_and(
          al_is_pair(ret_k),
          [&]() -> AlVal {
            return al_and(
              xaln_tag_p(ret_k, al_sym("struct")),
              [&]() -> AlVal {
                return (!al_truthy(xal_mv_all_i64_p(ptypes)));
              }
            );
          }
        );
        const auto vfacts = xal_vlen_param_facts(params, ptypes, nullptr);
        const auto rfacts = xal_t18_rec_param_facts(params, ptypes, xal_tenv_rmap(tenv1), nullptr);
        const auto param_vlens = xal_param_vlens_list(ptypes, nullptr);
        const auto ret_vlen = xal_packed_vec_type_len(ret_ty);
        const auto fn_vlens = al_if(al_is_null(tcache), [&]() { return AlMap{}; }, [&]() { return al_head(tcache); });
        const auto fn_fix61 = al_if((al_is_null(tcache) || (!al_is_null(allow_big))), [&]() { return AlMap{}; }, [&]() { return al_tail(tcache); });
        const auto vt0a = xal_vt_mark_vlen_params(
          vfacts,
          xal_typed_bind_vars(params, pkinds, ptypes, AlMap{}, allow_big)
        );
        const auto vt0b = al_if((al_len(fn_vlens) == int64_t{0}), [&]() { return vt0a; }, [&]() { return al_put(vt0a, int64_t{14}, fn_vlens); });
        const auto vt0 = al_if((al_len(fn_fix61) == int64_t{0}), [&]() { return vt0b; }, [&]() { return al_put(vt0b, int64_t{15}, fn_fix61); });
        const auto has_reqs = (!al_is_null(reqs));
        const auto rr_res = al_if(al_truthy(has_reqs), [&]() { return xal_rec_req_binders(reqs, int64_t{0}, vt0, tsigs, tenv1, nullptr); }, [&]() { return al_cons(true, nullptr); });
        if (al_is_null(al_head(rr_res))) {
          if (al_truthy(has_contract)) {
            return std::vector<AlVal>{nullptr, fail_msg, tsigs};
          } else {
            return std::vector<AlVal>{true, "", tsigs};
          }
        } else {
          const auto vt = xal_vt_add_nz_from_preds(reqs, vt0);
          const auto tsigs_body = al_put(tsigs, nm, std::vector<AlVal>{ret_k, pkinds, param_vlens, ret_vlen, xal_int_exact_type_p(ret_ty)});
          const auto bres = xal_typed_progn(body, vt, tsigs_body, tenv1, ret_k);
          if (al_is_null(bres) ||
            (!(al_truthy(xal_kind_boundary_ok_p(al_head(bres), ret_k, nullptr)))) ||
            ((!al_is_null(ret_vlen)) &&
              (!(al_equal(xal_progn_exact_vec_len(body, vt, tsigs_body), ret_vlen))))) {
            if (al_truthy(has_contract)) {
              return std::vector<AlVal>{nullptr, fail_msg, tsigs};
            } else {
              return std::vector<AlVal>{true, "", tsigs};
            }
          } else {
            const auto measure = al_if(al_is_null(decs), [&]() { return ""; }, [&]() { return xal_emit_termination_by(decs, vt, tsigs_body, tenv1); });
            const auto term_str = al_if(al_truthy(is_rec), [&]() { return measure; }, [&]() { return ""; });
            if (al_is_null(measure)) {
              if (al_truthy(has_contract)) {
                return std::vector<AlVal>{nullptr, fail_msg, tsigs};
              } else {
                return std::vector<AlVal>{true, "", tsigs};
              }
            } else {
              const auto tpstr = xal_fmt_typed_params_loop(params, pkinds, nullptr);
              const auto vlstrs = xal_vlen_typed_binders(vfacts, int64_t{0}, nullptr);
              const auto rcstrs = xal_t18_rec_typed_binders(rfacts, int64_t{0}, tenv1, nullptr);
              const auto rrstrs = xal_append_fast(vlstrs, xal_append_fast(rcstrs, al_tail(rr_res)));
              const auto all_pstr = [&]() -> AlVal {
                if (al_is_null(rrstrs)) {
                  return tpstr;
                } else if (al_len(tpstr) == int64_t{0}) {
                  return xal_join(rrstrs, " ");
                } else {
                  return al_cat(tpstr, " ", xal_join(rrstrs, " "));
                }
              }();
              const auto rstr = xal_kind_lean_type(ret_k);
              const auto emit_body = al_tail(bres);
              const auto mens = xal_dec_nonneg_obligations(decs, vt0, tsigs_body, tenv1, nullptr);
              const auto spec_ens = xal_append_fast(ens, mens);
              const auto single_inv = al_and(
                al_is_null(mens),
                [&]() -> AlVal {
                  return al_and(
                    (xal_proper_list_len(ens) == int64_t{1}),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_head(ens)),
                        [&]() -> AlVal {
                          return xal_t18_contract_head_p(al_head(al_head(ens)));
                        }
                      );
                    }
                  );
                }
              );
              const auto inv_thm = [&]() -> AlVal {
                if ((!al_truthy(is_rec)) &&
                  (!(al_truthy(xal_str_contains_p(emit_body, "aVecSetChecked")))) &&
                  (!(al_truthy(xal_str_contains_p(emit_body, "aMapPutChecked")))) &&
                  (!al_truthy(xal_t21c_checked_body_p(emit_body)))) {
                  return xal_t18_emit_inv_theorem(
                    lname,
                    params,
                    pkinds,
                    ptypes,
                    ret_ty,
                    ret_k,
                    vfacts,
                    rfacts,
                    reqs,
                    vt0,
                    tsigs_body,
                    tenv1,
                    has_reqs,
                    single_inv
                  );
                } else {
                  return "";
                }
              }();
              const auto tsimp_attr = [&]() -> AlVal {
                if ((!al_truthy(is_rec)) &&
                  (al_len(emit_body) < int64_t{512}) &&
                  (al_len(inv_thm) == int64_t{0}) &&
                  (!(al_truthy(xal_str_contains_p(emit_body, "aVecSetChecked")))) &&
                  (!(al_truthy(xal_str_contains_p(emit_body, "aMapPutChecked")))) &&
                  (!al_truthy(xal_t21c_checked_body_p(emit_body)))) {
                  return "@[simp] ";
                } else {
                  return "";
                }
              }();
              const auto tdef = al_if((al_len(all_pstr) == int64_t{0}), [&]() { return al_cat(tsimp_attr, "def ", lname, "_typed : ", rstr, " :=\n  ", emit_body, term_str, "\n\n"); }, [&]() { return al_cat(tsimp_attr, "def ", lname, "_typed ", all_pstr, " : ", rstr, " :=\n  ", emit_body, term_str, "\n\n"); });
              const auto vlen_thm = [&]() -> AlVal {
                if ((!al_truthy(is_rec)) && (!al_truthy(has_reqs)) && (!al_is_null(ret_vlen))) {
                  return xal_try_emit_vlen_theorem(
                    lname,
                    nm,
                    params,
                    pkinds,
                    vfacts,
                    reqs,
                    ret_vlen,
                    vt0,
                    tsigs_body,
                    tenv1,
                    cg,
                    nf,
                    has_reqs
                  );
                } else {
                  return "";
                }
              }();
              const auto spec_thm = xal_try_emit_spec_theorem(
                lname,
                nm,
                params,
                pkinds,
                ptypes,
                ret_ty,
                vfacts,
                rfacts,
                reqs,
                spec_ens,
                ret_k,
                vt0,
                tsigs_body,
                tenv1,
                cg,
                nf,
                is_rec,
                has_reqs
              );
              const auto tsigs_out = al_if(((!al_is_null(ret_vlen)) && (al_len(vlen_thm) == int64_t{0})), [&]() { return al_put(tsigs, nm, std::vector<AlVal>{ret_k, pkinds, param_vlens, nullptr}); }, [&]() { return tsigs_body; });
              if ((!al_is_null(spec_ens)) && (al_len(spec_thm) == int64_t{0})) {
                return std::vector<AlVal>{nullptr, fail_msg, tsigs};
              } else {
                return std::vector<AlVal>{true, al_cat(tdef, vlen_thm, spec_thm, inv_thm), tsigs_out};
              }
            }
          }
        }
      }
    }
  }
}

/// Emits a native `<name>_typed` companion (and optional `<name>_spec` theorem); fails closed if a contracted fn cannot lower.
[[nodiscard]] AlVal xal_try_emit_typed_defun(auto d, auto tsigs, auto tenv, auto cg, auto nf, auto is_rec, auto in_mutual) {
  return xal_try_emit_typed_defun_c(
    d,
    tsigs,
    xal_tsigs_make_cache(tsigs),
    tenv,
    cg,
    nf,
    is_rec,
    in_mutual
  );
}

/// Attaches (or clears) a declaration's generic type-parameter list in `tenv` so only in-scope type params skip guards.
[[nodiscard]] AlVal xal_tenv_with_tparams(auto tenv, auto tps) {
  if (al_is_null(tenv)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(tenv),
      al_at_c<1>(tenv),
      al_at_c<2>(tenv),
      al_at_c<3>(tenv),
      tps,
      xal_tenv_rmap(tenv),
    };
  }
}

/// Emits a non-recursive `AVal` function plus optional `_int`, `_typed`, and `_spec` companions using cached `tcache`.
// local
[[nodiscard]] AlVal xal_emit_nonfuel_defun_c(auto d, auto nf, auto tsigs, auto tcache, auto tenv, auto cg) {
  const auto tres = xal_try_emit_typed_defun_c(d, tsigs, tcache, tenv, cg, nf, nullptr, nullptr);
  if (al_is_null(al_at_c<0>(tres))) {
    return tres;
  } else {
    const auto nm = al_at_c<0>(d);
    const auto lname = xal_lean_ident(nm);
    const auto params = al_at_c<1>(d);
    const auto body = al_at_c<2>(d);
    const auto smap = xal_tenv_smap(tenv);
    const auto dmap = xal_tenv_dmap(tenv);
    const auto tenv_fn = xal_tenv_with_tparams(tenv, al_at_c<12>(d));
    const auto doc = xal_emit_defun_doc(d, smap, dmap);
    const auto pstr = xal_fmt_params_loop(params, "AVal", nullptr);
    const auto bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, nullptr, tenv_fn, params), tenv_fn);
    const auto head = al_cat(doc, al_if((al_len(pstr) == int64_t{0}), [&]() { return al_cat("def ", lname, " : AVal :=\n  ", bstr, "\n\n"); }, [&]() { return al_cat("def ", lname, " ", pstr, " : AVal :=\n  ", bstr, "\n\n"); }));
    const auto ihead = [&]() -> AlVal {
      if (al_truthy(xal_defun_pure_int_p(d))) {
        const auto ipstr = xal_fmt_params_loop(params, "Int", nullptr);
        const auto ibstr = xal_emit_int_expr(al_head(body));
        if (al_len(ipstr) == int64_t{0}) {
          return al_cat("def ", lname, "_int : Int :=\n  ", ibstr, "\n\n");
        } else {
          return al_cat("def ", lname, "_int ", ipstr, " : Int :=\n  ", ibstr, "\n\n");
        }
      } else {
        return "";
      }
    }();
    return std::vector<AlVal>{true, al_cat(head, ihead, al_at_c<1>(tres)), al_at_c<2>(tres)};
  }
}

/// Emits a non-recursive `AVal` function (with AOT-faithful guards) plus optional `_int`, `_typed`, and `_spec` companions.
[[nodiscard]] AlVal xal_emit_nonfuel_defun(auto d, auto nf, auto tsigs, auto tenv, auto cg) {
  return xal_emit_nonfuel_defun_c(d, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg);
}

/// Emits a fuel-indexed recursive `AVal` function matching `fuel` (`0 => AVal.nil | fuel + 1 => ...`) for a `mutual` block.
[[nodiscard]] AlVal xal_emit_mutual_defun(auto d, auto nf, auto tenv) {
  const auto nm = al_at_c<0>(d);
  const auto lname = xal_lean_ident(nm);
  const auto params = al_at_c<1>(d);
  const auto body = al_at_c<2>(d);
  const auto smap = xal_tenv_smap(tenv);
  const auto dmap = xal_tenv_dmap(tenv);
  const auto tenv_fn = xal_tenv_with_tparams(tenv, al_at_c<12>(d));
  const auto doc = xal_emit_defun_doc(d, smap, dmap);
  const auto pstr = xal_fmt_params_loop(params, "AVal", nullptr);
  const auto bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, nullptr, tenv_fn, params), tenv_fn);
  const auto sig = al_if((al_len(pstr) == int64_t{0}), [&]() { return "(fuel : Nat)"; }, [&]() { return al_cat("(fuel : Nat) ", pstr); });
  return al_cat(doc, "def ", lname, " ", sig, " : AVal :=\n", "  match fuel with\n", "  | 0 => AVal.nil\n", "  | fuel + 1 =>\n", "    ", bstr, "\n\n");
}

/// Emits a non-cyclic `AVal` wrapper function that forwards `(fuel : Nat)` to recursive callees without decrementing it.
[[nodiscard]] AlVal xal_emit_wrapper_defun(auto d, auto nf, auto tenv) {
  const auto nm = al_at_c<0>(d);
  const auto lname = xal_lean_ident(nm);
  const auto params = al_at_c<1>(d);
  const auto body = al_at_c<2>(d);
  const auto smap = xal_tenv_smap(tenv);
  const auto dmap = xal_tenv_dmap(tenv);
  const auto tenv_fn = xal_tenv_with_tparams(tenv, al_at_c<12>(d));
  const auto doc = xal_emit_defun_doc(d, smap, dmap);
  const auto pstr = xal_fmt_params_loop(params, "AVal", nullptr);
  const auto bstr = xal_fn_i64_guard(d, xal_emit_progn(body, nf, nullptr, tenv_fn, params), tenv_fn);
  const auto sig = al_if((al_len(pstr) == int64_t{0}), [&]() { return "(fuel : Nat)"; }, [&]() { return al_cat("(fuel : Nat) ", pstr); });
  return al_cat(doc, "def ", lname, " ", sig, " : AVal :=\n  ", bstr, "\n\n");
}

/// Emit one non-fuel Lean definition inside a scratch arena using cached `tcache`.
// local
[[nodiscard]] AlVal xal_emit_nonfuel_defun_arena_c(auto d, auto nf, auto tsigs, auto tcache, auto tenv, auto cg) {
  // with-arena
  const auto res = xal_emit_nonfuel_defun_c(d, nf, tsigs, tcache, tenv, cg);
  if (al_is_null(al_at_c<0>(res))) {
    return std::vector<AlVal>{nullptr, al_at_c<1>(res), nullptr};
  } else {
    const auto nm = al_at_c<0>(d);
    const auto ts2 = al_at_c<2>(res);
    const auto sig = al_if(((!(al_eq(ts2, tsigs))) && al_has(ts2, nm)), [&]() { return al_cons(nm, al_get(ts2, nm)); }, [&]() { return nullptr; });
    return std::vector<AlVal>{true, al_at_c<1>(res), sig};
  }
}

/// Emit one non-fuel Lean definition inside a scratch arena and return its Lean text plus any newly registered typed signature entry.
[[nodiscard]] AlVal xal_emit_nonfuel_defun_arena(auto d, auto nf, auto tsigs, auto tenv, auto cg) {
  return xal_emit_nonfuel_defun_arena_c(d, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv, cg);
}

/// Thread `tcache` across non-fuel defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
// local
[[nodiscard]] AlVal xal_emit_nonfuel_defuns_loop_c(auto defuns, auto nf, auto tsigs, auto tcache, auto tenv, auto cg, auto acc) {
  if (al_is_null(defuns)) {
    return std::vector<AlVal>{true, al_bytes_concat(al_reverse(acc)), tsigs};
  } else {
    const auto res = xal_emit_nonfuel_defun_arena_c(al_head(defuns), nf, tsigs, tcache, tenv, cg);
    if (al_is_null(al_at_c<0>(res))) {
      return std::vector<AlVal>{nullptr, al_at_c<1>(res), tsigs};
    } else {
      const auto sig = al_at_c<2>(res);
      const auto tsigs2 = al_if(al_is_null(sig), [&]() { return tsigs; }, [&]() { return al_put(tsigs, al_head(sig), al_tail(sig)); });
      const auto tcache2 = al_if(al_is_null(sig), [&]() { return tcache; }, [&]() { return xal_tsigs_cache_add(tcache, al_head(sig), al_tail(sig)); });
      return xal_emit_nonfuel_defuns_loop_c(
        al_tail(defuns),
        nf,
        tsigs2,
        tcache2,
        tenv,
        cg,
        al_cons(al_at_c<1>(res), acc)
      );
    }
  }
}

/// Emits all acyclic non-fuel definitions in topological order while accumulating typed signatures in `tsigs`.
[[nodiscard]] AlVal xal_emit_nonfuel_defuns_loop(auto defuns, auto nf, auto tsigs, auto tenv, auto cg, auto acc) {
  return xal_emit_nonfuel_defuns_loop_c(
    defuns,
    nf,
    tsigs,
    xal_tsigs_make_cache(tsigs),
    tenv,
    cg,
    acc
  );
}

/// Emits either a mutual-block (`kind=2`) or wrapper-block list of fuel-indexed `AVal` functions.
[[nodiscard]] AlVal xal_emit_defuns_loop(auto defuns, auto kind, auto nf, auto tenv, auto acc) {
  if (al_is_null(defuns)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = [&]() -> AlVal {
      // with-arena
      const auto xar_case_k = kind;
      if (al_is_int(xar_case_k)) {
        switch (al_int(xar_case_k)) {
          case int64_t{2}:
          {
            return xal_emit_mutual_defun(al_head(defuns), nf, tenv);
          }
          default: break;
        }
      }
      return xal_emit_wrapper_defun(al_head(defuns), nf, tenv);
    }();
    return xal_emit_defuns_loop(al_tail(defuns), kind, nf, tenv, al_cons(s, acc));
  }
}

/// Attempt typed Lean emission for a recursive or mutual function inside a scratch arena using cached `tcache`.
// local
[[nodiscard]] AlVal xal_emit_rec_typed_arena_c(auto d, auto cyc, auto cg, auto nf, auto tsigs, auto tcache, auto tenv) {
  // with-arena
  const auto nm = al_at_c<0>(d);
  const auto is_rec = al_has(cyc, nm);
  const auto in_mut = al_eq(al_get(cyc, nm), al_sym("mutual"));
  const auto res = xal_try_emit_typed_defun_c(d, tsigs, tcache, tenv, cg, nf, is_rec, in_mut);
  if (al_is_null(al_at_c<0>(res))) {
    return std::vector<AlVal>{nullptr, al_at_c<1>(res), nullptr};
  } else {
    const auto ts2 = al_at_c<2>(res);
    const auto sig = al_if(((!(al_eq(ts2, tsigs))) && al_has(ts2, nm)), [&]() { return al_cons(nm, al_get(ts2, nm)); }, [&]() { return nullptr; });
    return std::vector<AlVal>{true, al_at_c<1>(res), sig};
  }
}

/// Attempt typed Lean emission for a recursive or mutual function inside a scratch arena, returning its Lean text and newly registered signature if accepted.
[[nodiscard]] AlVal xal_emit_rec_typed_arena(auto d, auto cyc, auto cg, auto nf, auto tsigs, auto tenv) {
  return xal_emit_rec_typed_arena_c(d, cyc, cg, nf, tsigs, xal_tsigs_make_cache(tsigs), tenv);
}

/// Thread `tcache` across fuel-indexed defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
// local
[[nodiscard]] AlVal xal_emit_rec_typed_loop_c(auto defuns, auto cyc, auto cg, auto nf, auto tsigs, auto tcache, auto tenv, auto acc) {
  if (al_is_null(defuns)) {
    return std::vector<AlVal>{true, al_bytes_concat(al_reverse(acc)), tsigs};
  } else {
    const auto res = xal_emit_rec_typed_arena_c(al_head(defuns), cyc, cg, nf, tsigs, tcache, tenv);
    if (al_is_null(al_at_c<0>(res))) {
      return std::vector<AlVal>{nullptr, al_at_c<1>(res), tsigs};
    } else {
      const auto sig = al_at_c<2>(res);
      const auto tsigs2 = al_if(al_is_null(sig), [&]() { return tsigs; }, [&]() { return al_put(tsigs, al_head(sig), al_tail(sig)); });
      const auto tcache2 = al_if(al_is_null(sig), [&]() { return tcache; }, [&]() { return xal_tsigs_cache_add(tcache, al_head(sig), al_tail(sig)); });
      return xal_emit_rec_typed_loop_c(
        al_tail(defuns),
        cyc,
        cg,
        nf,
        tsigs2,
        tcache2,
        tenv,
        al_cons(al_at_c<1>(res), acc)
      );
    }
  }
}

/// Attempts to emit native `_typed` companions and `_spec` theorems for fuel-indexed functions (via `decreases` or structural ADT).
[[nodiscard]] AlVal xal_emit_rec_typed_loop(auto defuns, auto cyc, auto cg, auto nf, auto tsigs, auto tenv, auto acc) {
  return xal_emit_rec_typed_loop_c(
    defuns,
    cyc,
    cg,
    nf,
    tsigs,
    xal_tsigs_make_cache(tsigs),
    tenv,
    acc
  );
}

/// Law / verify-theorem emission
/// Checks whether both sides of a `law`/`verify-theorem` stay within pure-Int arithmetic to select `Int` vs `AVal` binders.
[[nodiscard]] AlVal xal_law_is_int_p(auto vars, auto lhs, auto rhs) {
  return al_and(
    xal_pure_int_expr_p(lhs, vars),
    [&]() -> AlVal {
      return xal_pure_int_expr_p(rhs, vars);
    }
  );
}

/// Collects transitive non-fuel user-defined function names called by a law so Lean's `simp` can unfold them safely.
[[nodiscard]] AlVal xal_law_callees_bfs(auto work, auto cg, auto nf, auto seen, auto acc) {
  if (al_is_null(work)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(work);
    const auto rem = al_tail(work);
    if (al_has(seen, fn) || al_has(nf, fn)) {
      return xal_law_callees_bfs(rem, cg, nf, seen, acc);
    } else {
      const auto next = al_get(cg, fn);
      return xal_law_callees_bfs(
        xal_rev_append(next, rem),
        cg,
        nf,
        al_put(seen, fn, true),
        al_cons(xal_lean_ident(fn), acc)
      );
    }
  }
}

/// Emits a `theorem law_<name>` equality proof (with `#print axioms`) over either unboxed `Int` or `AVal` parameters.
[[nodiscard]] AlVal xal_emit_law(auto form, auto nf, auto def_map, auto cg, auto tenv) {
  const auto lname = xal_lean_ident(al_nth(int64_t{1}, form));
  const auto vars = al_nth(int64_t{2}, form);
  const auto lhs = al_nth(int64_t{3}, form);
  const auto rhs = al_nth(int64_t{4}, form);
  const auto is_int = al_and(
    xal_proper_list_p(vars),
    [&]() -> AlVal {
      return al_and(xal_all_symbols_p(vars), [&]() -> AlVal { return xal_law_is_int_p(vars, lhs, rhs); });
    }
  );
  if (al_truthy(is_int)) {
    const auto pstr = xal_fmt_params_loop(vars, "Int", nullptr);
    const auto lstr = xal_emit_expr(lhs, nf, vars, tenv, vars);
    const auto rstr = xal_emit_expr(rhs, nf, vars, tenv, vars);
    return al_cat("set_option linter.unusedSimpArgs false in\n", "theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  first\n", "  | simp [Int.mul_add, Int.add_mul, Int.add_assoc, Int.add_comm, Int.mul_comm, Int.mul_assoc]\n", "  | (simp; omega)\n", "#print axioms law_", lname, "\n\n");
  } else {
    const auto pstr = xal_fmt_params_loop(vars, "AVal", nullptr);
    const auto lstr = xal_emit_expr(lhs, nf, nullptr, tenv, vars);
    const auto rstr = xal_emit_expr(rhs, nf, nullptr, tenv, vars);
    const auto direct = xal_collect_calls_loop(al_list(lhs, rhs), def_map, nullptr);
    const auto unfolds = al_if(al_is_null(direct), [&]() { return nullptr; }, [&]() { return xal_law_callees_bfs(direct, cg, nf, AlMap{}, nullptr); });
    if (al_is_null(unfolds)) {
      return al_cat("theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  simp\n", "#print axioms law_", lname, "\n\n");
    } else {
      return al_cat("set_option linter.unusedSimpArgs false in\n", "theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  simp [", xal_join(unfolds, ", "), "]\n", "#print axioms law_", lname, "\n\n");
    }
  }
}

/// Emits Lean theorem blocks for all collected `law`, `bidi-law`, and `verify-theorem` declarations.
[[nodiscard]] AlVal xal_emit_laws_loop(auto laws, auto nf, auto def_map, auto cg, auto tenv, auto acc) {
  if (al_is_null(laws)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_emit_laws_loop(
      al_tail(laws),
      nf,
      def_map,
      cg,
      tenv,
      al_cons(xal_emit_law(al_head(laws), nf, def_map, cg, tenv), acc)
    );
  }
}

/// Partitions functions into non-fuel, mutual-fuel, and wrapper-fuel buckets for Lean emission ordering.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_split_defuns_loop(auto defuns, auto nf, auto mut, auto nonf, auto mutf, auto wrapf) {
  if (al_is_null(defuns)) {
    return std::make_tuple(al_reverse(nonf), al_reverse(mutf), al_reverse(wrapf));
  } else {
    const auto d = al_head(defuns);
    const auto nm = al_at_c<0>(d);
    if (!(al_has(nf, nm))) {
      return xal_split_defuns_loop(al_tail(defuns), nf, mut, al_cons(d, nonf), mutf, wrapf);
    } else if (al_has(mut, nm)) {
      return xal_split_defuns_loop(al_tail(defuns), nf, mut, nonf, al_cons(d, mutf), wrapf);
    } else {
      return xal_split_defuns_loop(al_tail(defuns), nf, mut, nonf, mutf, al_cons(d, wrapf));
    }
  }
}

/// F6 Audit Validation: Duplicate Match Pattern Vars & Post-Sanitization Identifier Collisions
/// Validates each arm of an `(or ...)` pattern independently against outer pattern variables for duplicates.
[[nodiscard]] AlVal xal_check_dup_pvars_or(auto arms, auto seen, auto vmap, auto smap) {
  if (al_is_null(arms)) {
    return al_cons(true, seen);
  } else {
    return xal_let_ok(
      (r(xal_check_dup_pvars_pat(al_head(arms), seen, vmap, smap)))(),
      xal_check_dup_pvars_or(al_tail(arms), seen, vmap, smap)
    );
  }
}

/// Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative), mirroring
/// the compiler's binder-consistency rule.
[[nodiscard]] AlVal xal_or_alt_vars(auto pat, auto vmap, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) ||
      ((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat))))) {
      return acc;
    } else {
      return al_put(acc, pat, true);
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
      return acc;
    } else if (al_eq(al_head(pat), al_sym("or"))) {
      if (al_is_pair(al_tail(pat))) {
        return xal_or_alt_vars(al_head(al_tail(pat)), vmap, acc);
      } else {
        return acc;
      }
    } else {
      return xal_or_alt_vars_list(al_tail(pat), vmap, acc);
    }
  } else {
    return acc;
  }
}

/// Folds `xal-or-alt-vars` over the sub-patterns of a compound pattern.
[[nodiscard]] AlVal xal_or_alt_vars_list(auto pats, auto vmap, auto acc) {
  if (al_is_pair(pats)) {
    return xal_or_alt_vars_list(al_tail(pats), vmap, xal_or_alt_vars(al_head(pats), vmap, acc));
  } else {
    return acc;
  }
}

/// Tests whether every key of a variable list is present in a variable map.
[[nodiscard]] AlVal xal_keys_in_p(auto ks, auto m) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(m, al_head(ks))) {
    return xal_keys_in_p(al_tail(ks), m);
  } else {
    return nullptr;
  }
}

/// Rejects an empty `(or)` and `or` alternatives that bind different variables (the compiler's compile errors), so
/// an alternative's body can never silently read an outer binding.
[[nodiscard]] AlVal xal_check_or_alts_sym(auto arms, auto vmap) {
  if (al_is_null(arms)) {
    return al_cons(nullptr, "Match error: invalid or-pattern");
  } else {
    const auto ref = xal_or_alt_vars(al_head(arms), vmap, AlMap{});
    return xal_check_or_alts_sym_loop(al_tail(arms), vmap, ref);
  }
}

/// Compares each remaining `or` alternative's bound-variable set with the first alternative's.
[[nodiscard]] AlVal xal_check_or_alts_sym_loop(auto arms, auto vmap, auto ref) {
  if (al_is_null(arms)) {
    return al_cons(true, nullptr);
  } else {
    const auto vs = xal_or_alt_vars(al_head(arms), vmap, AlMap{});
    if ((al_len(vs) == al_len(ref)) && al_truthy(xal_keys_in_p(al_map_keys(vs), ref))) {
      return xal_check_or_alts_sym_loop(al_tail(arms), vmap, ref);
    } else {
      return al_cons(nullptr, "Match error: or-pattern alternatives must bind identical variables");
    }
  }
}

/// Checks a sequence of sub-patterns for duplicate variable bindings after Lean identifier sanitization.
[[nodiscard]] AlVal xal_check_dup_pvars_list(auto pats, auto seen, auto vmap, auto smap) {
  if (al_is_null(pats)) {
    return al_cons(true, seen);
  } else {
    return xal_let_ok(
      (r(xal_check_dup_pvars_pat(al_head(pats), seen, vmap, smap)))(),
      xal_check_dup_pvars_list(al_tail(pats), r, vmap, smap)
    );
  }
}

/// Rejects duplicate pattern variables (including post-sanitization Lean ident collisions) within a single `match` pattern.
[[nodiscard]] AlVal xal_check_dup_pvars_pat(auto pat, auto seen, auto vmap, auto smap) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return al_cons(true, seen);
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) ||
      ((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat))))) {
      return al_cons(true, seen);
    } else {
      const auto lid = xal_lean_ident(pat);
      if (al_has(seen, lid)) {
        return al_cons(nullptr, al_cat("Match error: duplicate pattern variable '", al_str(pat), "' (Lean ident '", lid, "')"));
      } else {
        return al_cons(true, al_put(seen, lid, al_str(pat)));
      }
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    const auto hd = al_head(pat);
    const auto args = al_tail(pat);
    if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
      return al_cons(true, seen);
    } else if (al_eq(hd, al_sym("or"))) {
      return xal_let_ok(
        (_sym(xal_check_or_alts_sym(args, vmap)))(),
        xal_check_dup_pvars_or(args, seen, vmap, smap)
      );
    } else {
      return xal_check_dup_pvars_list(args, seen, vmap, smap);
    }
  } else {
    return al_cons(true, seen);
  }
}

/// Flattens `(or ...)` patterns in `match` clauses into `(vec pat has-guard from-or)` entries for exhaustiveness checking.
[[nodiscard]] AlVal xal_expand_match_clauses_chk_work(auto work, auto acc) {
  if (al_is_null(work)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto item = al_head(work);
    const auto cl = al_at_c<0>(item);
    const auto from_or = al_at_c<1>(item);
    const auto sr = xal_split_match_clause(cl);
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto pat = al_at_c<1>(sr);
      const auto hasg = al_at_c<2>(sr);
      const auto top_or = al_and(
        al_is_pair(pat),
        [&]() -> AlVal {
          return al_and(xal_proper_list_p(pat), [&]() -> AlVal { return xaln_tag_p(pat, al_sym("or")); });
        }
      );
      const auto nested_or = al_and((!al_truthy(top_or)), [&]() -> AlVal { return xal_pat_has_or_p(pat); });
      if (al_truthy(top_or) || al_truthy(nested_or)) {
        const auto alts = al_if(al_truthy(top_or), [&]() { return al_tail(pat); }, [&]() { return xal_dist_pat_or(pat, int64_t{64}); });
        if (al_is_null(alts)) {
          return al_cons(nullptr, nullptr);
        } else {
          return xal_expand_match_clauses_chk_work(
            xal_match_expand_or_tagged_rev(al_reverse(alts), al_tail(cl), al_tail(work)),
            acc
          );
        }
      } else {
        return xal_expand_match_clauses_chk_work(
          al_tail(work),
          al_cons(std::vector<AlVal>{pat, hasg, from_or}, acc)
        );
      }
    }
  }
}

/// Tags and expands raw `match` clauses before running the static exhaustiveness check.
[[nodiscard]] AlVal xal_expand_match_clauses_chk(auto clauses, auto acc) {
  return xal_expand_match_clauses_chk_work(xal_tag_match_clauses(clauses, nullptr, nullptr), acc);
}

/// Tests whether a pattern matches a literal boolean (`t`, `nil`, `'t`, or `'nil`).
[[nodiscard]] AlVal xal_pat_bool_lit_p(auto pat) {
  return al_or(
    al_is_null(pat),
    [&]() -> AlVal {
      return al_or(
        al_eq(pat, true),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(pat),
            [&]() -> AlVal {
              return al_and(
                xal_proper_list_p(pat),
                [&]() -> AlVal {
                  return al_and(
                    xaln_tag_p(pat, al_sym("quote")),
                    [&]() -> AlVal {
                      return ((xal_proper_list_len(pat) == int64_t{2}) &&
                        (al_is_null(al_head(al_tail(pat))) || al_eq(al_head(al_tail(pat)), true)));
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

/// Structural pattern heads the AVal model lowers itself; they are never ADT constructors, so an unknown-head
/// check must not flag them.
[[nodiscard]] AlVal xal_pat_builtin_head_p(auto hd) {
  return (al_eq(hd, al_sym("quote")) ||
    al_eq(hd, al_sym("__xa_vec_lit")) ||
    al_eq(hd, al_sym("or")) ||
    al_eq(hd, al_sym("list")) ||
    al_eq(hd, al_sym("cons")) ||
    al_eq(hd, al_sym("vec")));
}

/// Validates one `match` pattern head against the declared `data` constructor table (existence and field arity),
/// mirroring the macro expander so a source the Alien compiler refuses cannot be extracted at all.
[[nodiscard]] AlVal xal_check_one_adt_pat(auto pat, auto has_adt, auto vmap, auto smap) {
  if (al_is_null(vmap)) {
    return al_cons(true, nullptr);
  } else if (al_is_sym(pat) &&
    (!al_is_null(pat)) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, al_sym("_")))) &&
    (!(al_eq(pat, al_sym("else")))) &&
    al_has(vmap, pat) &&
    (!(al_is_null(al_at_c<2>(al_get(vmap, pat)))))) {
    return al_cons(nullptr, al_cat("Lean verify error: match variant ", al_str(pat), " expects ", al_str(xal_proper_list_len(al_at_c<2>(al_get(vmap, pat)))), " fields, got 0"));
  } else if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    al_has(vmap, al_head(pat))) {
    const auto k = xal_proper_list_len(al_at_c<2>(al_get(vmap, al_head(pat))));
    const auto got = xal_proper_list_len(al_tail(pat));
    if (got == k) {
      return al_cons(true, nullptr);
    } else {
      return al_cons(nullptr, al_cat("Lean verify error: match variant ", al_str(al_head(pat)), " expects ", al_str(k), " fields, got ", al_str(got)));
    }
  } else if (al_truthy(has_adt) &&
    al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    (!al_truthy(xal_pat_builtin_head_p(al_head(pat)))) &&
    (al_is_null(smap) || (!(al_has(smap, al_head(pat)))))) {
    return al_cons(nullptr, al_cat("Lean verify error: unknown match constructor ", al_str(al_head(pat))));
  } else {
    return al_cons(true, nullptr);
  }
}

/// Audits every expanded `match` arm, including arms earlier clauses already make unreachable, so a malformed or
/// wrong-arity constructor pattern fails closed instead of being silently dropped from the emitted Lean match.
[[nodiscard]] AlVal xal_check_adt_pat_wf(auto items, auto has_adt, auto vmap, auto smap) {
  if (al_is_null(items)) {
    return al_cons(true, nullptr);
  } else {
    const auto r = xal_check_one_adt_pat(al_at_c<0>(al_head(items)), has_adt, vmap, smap);
    if (al_is_null(al_head(r))) {
      return r;
    } else {
      return xal_check_adt_pat_wf(al_tail(items), has_adt, vmap, smap);
    }
  }
}

/// Identifies the parent `data` type name if a pattern matches a declared ADT constructor.
[[nodiscard]] AlVal xal_pat_adt_type(auto pat, auto vmap) {
  if (al_is_sym(pat) &&
    (!al_is_null(vmap)) &&
    al_has(vmap, pat) &&
    al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
    return al_at_c<0>(al_get(vmap, pat));
  } else if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(vmap)) &&
    al_has(vmap, al_head(pat))) {
    return al_at_c<0>(al_get(vmap, al_head(pat)));
  } else {
    return nullptr;
  }
}

/// Walks expanded `match` arms to enforce exhaustiveness for ADTs (including nested multi-field ADTs), booleans, and `:when`-guarded matches.
[[nodiscard]] AlVal xal_match_exhaust_step(auto cls, auto has_adt, auto cov_wild, auto ung_bt, auto ung_bf, auto saw_guard, auto prev_cov, auto adt_type, auto mixed_adt, auto ung_adts, auto ung_pats, auto only_bool, auto tenv) {
  if (al_is_null(cls)) {
    const auto vmap = xal_tenv_vmap(tenv);
    const auto dmap = xal_tenv_dmap(tenv);
    const auto adt_cov = al_and(
      (!al_is_null(adt_type)),
      [&]() -> AlVal {
        return al_and(
          (!al_truthy(mixed_adt)),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(dmap)),
              [&]() -> AlVal {
                return al_and(
                  al_has(dmap, adt_type),
                  [&]() -> AlVal {
                    return al_or(
                      xal_all_variants_covered_p(al_at_c<1>(al_get(dmap, adt_type)), ung_adts),
                      [&]() -> AlVal {
                        return xal_adt_pats_exhaustive_p(adt_type, al_reverse(ung_pats), tenv);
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
    const auto bool_cov = al_and(
      only_bool,
      [&]() -> AlVal {
        return al_and(ung_bt, [&]() -> AlVal { return ung_bf; });
      }
    );
    if (al_truthy(saw_guard)) {
      if (al_truthy(cov_wild) || al_truthy(adt_cov) || al_truthy(bool_cov)) {
        return al_cons(true, nullptr);
      } else {
        return al_cons(nullptr, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)");
      }
    } else if (al_truthy(has_adt) && (!al_truthy(cov_wild)) && (!al_truthy(adt_cov))) {
      return al_cons(nullptr, "Lean verify error: non-exhaustive ADT match");
    } else if (al_truthy(only_bool) &&
      (al_truthy(ung_bt) || al_truthy(ung_bf)) &&
      (!al_truthy(cov_wild)) &&
      (!al_truthy(bool_cov))) {
      return al_cons(nullptr, "Lean verify error: non-exhaustive Bool match");
    } else {
      return al_cons(true, nullptr);
    }
  } else {
    const auto item = al_head(cls);
    const auto pat = al_at_c<0>(item);
    const auto hasg = al_at_c<1>(item);
    const auto from_or = al_at_c<2>(item);
    const auto is_or_t_else = al_and(from_or, [&]() -> AlVal { return xal_pat_or_lit_t_p(pat); });
    if (al_truthy(has_adt) && al_truthy(is_or_t_else)) {
      return al_cons(nullptr, "Lean verify error: t inside (or ...) is not an ADT wildcard");
    } else {
      const auto is_last = al_is_null(al_tail(cls));
      const auto vmap = xal_tenv_vmap(tenv);
      const auto dmap = xal_tenv_dmap(tenv);
      const auto irref = al_if(al_truthy(is_or_t_else), [&]() { return nullptr; }, [&]() { return xal_pat_irrefutable_p(pat, tenv); });
      const auto atp = xal_pat_adt_type(pat, vmap);
      const auto nadt = al_if(al_is_null(adt_type), [&]() { return atp; }, [&]() { return adt_type; });
      const auto nmixed = al_or(
        mixed_adt,
        [&]() -> AlVal {
          return ((!al_is_null(adt_type)) && (!al_is_null(atp)) && (!(al_eq(adt_type, atp))));
        }
      );
      const auto adt_done = al_and(
        (!al_is_null(nadt)),
        [&]() -> AlVal {
          return al_and(
            (!al_truthy(nmixed)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(dmap)),
                [&]() -> AlVal {
                  return al_and(
                    al_has(dmap, nadt),
                    [&]() -> AlVal {
                      return al_or(
                        xal_all_variants_covered_p(al_at_c<1>(al_get(dmap, nadt)), ung_adts),
                        [&]() -> AlVal {
                          return xal_adt_pats_exhaustive_p(nadt, al_reverse(ung_pats), tenv);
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
          return al_cons(nullptr, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)");
        } else {
          const auto nb = al_and(
            only_bool,
            [&]() -> AlVal {
              return al_or(irref, [&]() -> AlVal { return xal_pat_bool_lit_p(pat); });
            }
          );
          return xal_match_exhaust_step(
            al_tail(cls),
            has_adt,
            cov_wild,
            ung_bt,
            ung_bf,
            true,
            now_prev,
            nadt,
            nmixed,
            ung_adts,
            ung_pats,
            nb,
            tenv
          );
        }
      } else {
        const auto is_wc = al_or(
          irref,
          [&]() -> AlVal {
            return al_and(has_adt, [&]() -> AlVal { return ((!al_truthy(from_or)) && al_eq(pat, true)); });
          }
        );
        const auto bl = xal_pat_bool_lit(pat);
        const auto nbt = al_or(ung_bt, [&]() -> AlVal { return al_eq(bl, al_sym("bool_true")); });
        const auto nbf = al_or(ung_bf, [&]() -> AlVal { return al_eq(bl, al_sym("bool_false")); });
        const auto cv = xal_pat_top_ctor_covered(pat, tenv);
        const auto nuadts = al_if(al_is_null(cv), [&]() { return ung_adts; }, [&]() { return al_put(ung_adts, cv, true); });
        const auto nb = al_and(
          only_bool,
          [&]() -> AlVal {
            return al_or(is_wc, [&]() -> AlVal { return (!al_is_null(bl)); });
          }
        );
        return xal_match_exhaust_step(
          al_tail(cls),
          has_adt,
          al_or(cov_wild, [&]() -> AlVal { return is_wc; }),
          nbt,
          nbf,
          saw_guard,
          now_prev,
          nadt,
          nmixed,
          nuadts,
          al_cons(pat, ung_pats),
          nb,
          tenv
        );
      }
    }
  }
}

/// Proves two patterns can never match the same value (different constructors, literals or vector arities at some
/// common position); nil means they may overlap.
[[nodiscard]] AlVal xal_pats_disjoint_p(auto p1, auto p2, auto vmap) {
  const auto c1 = xal_pat_ctor_name(p1, vmap);
  const auto c2 = xal_pat_ctor_name(p2, vmap);
  if ((!al_is_null(c1)) && (!al_is_null(c2))) {
    if (al_eq(c1, c2)) {
      return al_and(
        al_is_pair(p1),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(p2),
            [&]() -> AlVal {
              return xal_pats_disjoint_list_p(al_tail(p1), al_tail(p2), vmap);
            }
          );
        }
      );
    } else {
      return true;
    }
  } else if (al_is_int(p1) && al_is_int(p2)) {
    return (!(al_equal(p1, p2)));
  } else if (al_is_str(p1) && al_is_str(p2)) {
    return (!(al_equal(p1, p2)));
  } else if ((al_is_null(p1) && al_eq(p2, true)) || (al_eq(p1, true) && al_is_null(p2))) {
    return true;
  } else if (al_is_pair(p1) &&
    al_is_pair(p2) &&
    al_eq(al_head(p1), al_sym("cons")) &&
    al_eq(al_head(p2), al_sym("cons")) &&
    (xal_proper_list_len(p1) == int64_t{3}) &&
    (xal_proper_list_len(p2) == int64_t{3})) {
    return xal_pats_disjoint_list_p(al_tail(p1), al_tail(p2), vmap);
  } else if (al_is_pair(p1) &&
    al_is_pair(p2) &&
    al_eq(al_head(p1), al_sym("vec")) &&
    al_eq(al_head(p2), al_sym("vec")) &&
    al_truthy(xal_proper_list_p(p1)) &&
    al_truthy(xal_proper_list_p(p2))) {
    if (xal_proper_list_len(p1) == xal_proper_list_len(p2)) {
      return xal_pats_disjoint_list_p(al_tail(p1), al_tail(p2), vmap);
    } else {
      return true;
    }
  } else if (al_is_pair(p1) &&
    al_is_pair(p2) &&
    al_eq(al_head(p1), al_sym("list")) &&
    al_eq(al_head(p2), al_sym("list")) &&
    al_truthy(xal_proper_list_p(p1)) &&
    al_truthy(xal_proper_list_p(p2))) {
    if (xal_proper_list_len(p1) == xal_proper_list_len(p2)) {
      return xal_pats_disjoint_list_p(al_tail(p1), al_tail(p2), vmap);
    } else {
      return true;
    }
  } else if ((al_truthy(xal_pat_seq_kind_p(p1, al_sym("list"))) &&
      al_truthy(xal_pat_seq_kind_p(p2, al_sym("vec")))) ||
    (al_truthy(xal_pat_seq_kind_p(p1, al_sym("vec"))) &&
      al_truthy(xal_pat_seq_kind_p(p2, al_sym("list"))))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
[[nodiscard]] AlVal xal_pat_seq_kind_p(auto p, auto kind) {
  return al_and(
    al_is_pair(p),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(p)),
        [&]() -> AlVal {
          return (al_eq(kind, al_sym("vec")) ? al_eq(al_head(p), al_sym("vec")) : (al_eq(al_head(p), al_sym("cons")) || al_eq(al_head(p), al_sym("list"))));
        }
      );
    }
  );
}

/// Tests whether some pair of corresponding sub-patterns is disjoint.
[[nodiscard]] AlVal xal_pats_disjoint_list_p(auto ps1, auto ps2, auto vmap) {
  if ((!al_is_pair(ps1)) || (!al_is_pair(ps2))) {
    return nullptr;
  } else if (al_truthy(xal_pats_disjoint_p(al_head(ps1), al_head(ps2), vmap))) {
    return true;
  } else {
    return xal_pats_disjoint_list_p(al_tail(ps1), al_tail(ps2), vmap);
  }
}

/// Returns the ADT constructor a pattern requires (nullary symbol or constructor head), or nil.
[[nodiscard]] AlVal xal_pat_ctor_name(auto pat, auto vmap) {
  if (al_is_null(vmap)) {
    return nullptr;
  } else if (al_is_sym(pat) &&
    (!al_is_null(pat)) &&
    al_has(vmap, pat) &&
    al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
    return pat;
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat)) && al_has(vmap, al_head(pat))) {
    return al_head(pat);
  } else {
    return nullptr;
  }
}

/// Tests whether an alternative is disjoint from every alternative in a list.
[[nodiscard]] AlVal xal_pat_disjoint_all_p(auto p, auto ps, auto vmap) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xal_pats_disjoint_p(p, al_head(ps), vmap))) {
    return xal_pat_disjoint_all_p(p, al_tail(ps), vmap);
  } else {
    return nullptr;
  }
}

/// Tests whether the alternatives of an `or` pattern are pairwise disjoint.
[[nodiscard]] AlVal xal_or_alts_disjoint_p(auto alts, auto vmap) {
  if (al_is_null(alts)) {
    return true;
  } else if (al_truthy(xal_pat_disjoint_all_p(al_head(alts), al_tail(alts), vmap))) {
    return xal_or_alts_disjoint_p(al_tail(alts), vmap);
  } else {
    return nullptr;
  }
}

/// A guarded `or` arm tests its guard only with the first matching alternative (the per-alternative expansion would
/// retry later ones), so a variable-binding guarded `or` must have pairwise disjoint alternatives or fail closed.
[[nodiscard]] AlVal xal_check_guarded_or(auto pat, auto hasg, auto vmap) {
  if (al_truthy(hasg) &&
    al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_truthy(xaln_tag_p(pat, al_sym("or"))) &&
    (al_len(xal_or_alt_vars(pat, vmap, AlMap{})) > int64_t{0}) &&
    (!(al_truthy(xal_or_alts_disjoint_p(al_tail(pat), vmap))))) {
    return al_cons(nullptr, "Lean verify error: guarded or-pattern alternatives that bind variables must be disjoint");
  } else {
    return al_cons(true, nullptr);
  }
}

/// Checks every arm of a `match` for duplicate pattern variables and queues guards and bodies for nested match checks.
[[nodiscard]] AlVal xal_check_match_dups_clauses(auto clauses, auto vmap, auto smap, auto stk, auto tenv) {
  if (al_is_null(clauses)) {
    return al_cons(true, stk);
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xal_check_match_dups_clauses(al_tail(clauses), vmap, smap, stk, tenv);
    } else {
      const auto sr = xal_split_match_clause(cl);
      const auto pat = al_if(al_truthy(al_at_c<0>(sr)), [&]() { return al_at_c<1>(sr); }, [&]() { return al_head(cl); });
      const auto hasg = al_if(al_truthy(al_at_c<0>(sr)), [&]() { return al_at_c<2>(sr); }, [&]() { return nullptr; });
      const auto guard = al_at_c<3>(sr);
      const auto body = al_if(al_truthy(al_at_c<0>(sr)), [&]() { return al_at_c<4>(sr); }, [&]() { return al_tail(cl); });
      return xal_let_ok(
        (pr(xal_check_dup_pvars_pat(pat, AlMap{}, vmap, smap)))(),
        [&]() -> AlVal {
          const auto stk0 = al_if(al_truthy(hasg), [&]() { return al_cons(guard, stk); }, [&]() { return stk; });
          const auto stk1 = al_if(al_truthy(xal_proper_list_p(body)), [&]() { return xal_rev_append(body, stk0); }, [&]() { return stk0; });
          return xal_check_match_dups_clauses(al_tail(clauses), vmap, smap, stk1, tenv);
        }()
      );
    }
  }
}

/// Iteratively audits all `match` expressions in a worklist for exhaustiveness and duplicate pattern variables.
[[nodiscard]] AlVal xal_check_match_dups_loop(auto stk, auto tenv) {
  if (al_is_null(stk)) {
    return al_cons(true, nullptr);
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(expr)) {
      return xal_check_match_dups_loop(rem, tenv);
    } else {
      const auto hd = al_head(expr);
      const auto vmap = xal_tenv_vmap(tenv);
      const auto smap = xal_tenv_smap(tenv);
      if (!al_is_sym(hd)) {
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(expr)), [&]() { return xal_rev_append(expr, rem); }, [&]() { return rem; });
        return xal_check_match_dups_loop(stk1, tenv);
      } else if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
        return xal_check_match_dups_loop(rem, tenv);
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
        al_is_pair(al_tail(expr))) {
        const auto binds = al_head(al_tail(expr));
        const auto body = al_tail(al_tail(expr));
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(body)), [&]() { return xal_rev_append(body, rem); }, [&]() { return rem; });
        const auto stk2 = al_if(al_truthy(xal_proper_list_p(binds)), [&]() { return xal_push_bind_vals(binds, stk1); }, [&]() { return stk1; });
        return xal_check_match_dups_loop(stk2, tenv);
      } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
        al_is_pair(al_tail(expr)) &&
        al_is_pair(al_tail(al_tail(expr)))) {
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(al_tail(al_tail(expr)))), [&]() { return xal_rev_append(al_tail(al_tail(expr)), rem); }, [&]() { return rem; });
        return xal_check_match_dups_loop(stk1, tenv);
      } else if (al_eq(hd, al_sym("lambda")) &&
        al_is_pair(al_tail(expr)) &&
        al_is_pair(al_tail(al_tail(expr)))) {
        const auto rest = al_tail(al_tail(expr));
        const auto body = [&]() -> AlVal {
          if (al_is_pair(rest) &&
            al_truthy(xal_arrow_sym_p(al_head(rest))) &&
            al_is_pair(al_tail(rest)) &&
            al_is_pair(al_tail(al_tail(rest)))) {
            return al_tail(al_tail(rest));
          } else {
            return rest;
          }
        }();
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(body)), [&]() { return xal_rev_append(body, rem); }, [&]() { return rem; });
        return xal_check_match_dups_loop(stk1, tenv);
      } else if (al_eq(hd, al_sym("match")) &&
        al_truthy(xal_proper_list_p(expr)) &&
        al_is_pair(al_tail(expr))) {
        const auto cls = al_tail(al_tail(expr));
        const auto er = xal_expand_match_clauses_chk(cls, nullptr);
        if (al_is_null(al_head(er))) {
          return al_cons(nullptr, "Lean verify error: malformed match clause");
        } else {
          const auto hadt = xal_match_has_adt_p(cls, vmap);
          return xal_let_ok(
            (wfr(al_if(al_truthy(xal_t18a_typed_cls_p(cls)), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_check_adt_pat_wf(al_tail(er), hadt, vmap, smap); })))(exr(
              [&]() -> AlVal {
                if (al_truthy(xal_t18a_typed_cls_p(cls))) {
                  return al_cons(true, nullptr);
                } else {
                  return xal_match_exhaust_step(
                    al_tail(er),
                    hadt,
                    nullptr,
                    nullptr,
                    nullptr,
                    nullptr,
                    nullptr,
                    nullptr,
                    nullptr,
                    AlMap{},
                    nullptr,
                    true,
                    tenv
                  );
                }
              }()
            )),
            [&]() -> AlVal {
              const auto stk1 = al_cons(al_head(al_tail(expr)), rem);
              return xal_let_ok(
                (cr(xal_check_match_dups_clauses(cls, vmap, smap, stk1, tenv)))(),
                xal_check_match_dups_loop(cr, tenv)
              );
            }()
          );
        }
      } else {
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(al_tail(expr))), [&]() { return xal_rev_append(al_tail(expr), rem); }, [&]() { return rem; });
        return xal_check_match_dups_loop(stk1, tenv);
      }
    }
  }
}

/// Collects all pure function bodies, contracts, law sides, and top-level expressions into a uniform audit worklist.
[[nodiscard]] AlVal xal_collect_match_stk_loop(auto forms, auto tmap, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto drec = xal_parse_defun_form_with(f, tmap);
    if (!al_is_null(drec)) {
      if (al_eq(al_at_c<9>(drec), al_sym("effect"))) {
        return xal_collect_match_stk_loop(al_tail(forms), tmap, acc);
      } else {
        const auto acc1 = xal_rev_append(
          al_at_c<6>(drec),
          xal_rev_append(
            al_at_c<7>(drec),
            xal_rev_append(al_at_c<8>(drec), xal_rev_append(al_at_c<2>(drec), acc))
          )
        );
        return xal_collect_match_stk_loop(al_tail(forms), tmap, acc1);
      }
    } else if ((!(al_is_null(xal_parse_defstruct_form_with(f, tmap)))) ||
      (!al_is_null(xal_parse_data_form(f))) ||
      (al_is_pair(f) &&
        (al_truthy(xaln_tag_p(f, al_sym("export"))) ||
          al_truthy(xaln_tag_p(f, al_sym("type"))) ||
          al_truthy(xaln_tag_p(f, al_sym("extern-c"))) ||
          al_truthy(xaln_tag_p(f, al_sym("export-c")))))) {
      return xal_collect_match_stk_loop(al_tail(forms), tmap, acc);
    } else if (al_is_pair(f) &&
      (al_truthy(xaln_tag_p(f, al_sym("law"))) ||
        al_truthy(xaln_tag_p(f, al_sym("bidi-law"))) ||
        al_truthy(xaln_tag_p(f, al_sym("verify-theorem")))) &&
      (xal_proper_list_len(f) >= int64_t{5}) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xal_collect_match_stk_loop(
        al_tail(forms),
        tmap,
        al_cons(al_nth(int64_t{3}, f), al_cons(al_nth(int64_t{4}, f), acc))
      );
    } else {
      return xal_collect_match_stk_loop(al_tail(forms), tmap, al_cons(f, acc));
    }
  }
}

/// Top-level entry running pattern-variable uniqueness and match-exhaustiveness audits across a whole program.
[[nodiscard]] AlVal xal_check_match_dups_forms(auto forms, auto tmap, auto tenv) {
  return xal_check_match_dups_loop(xal_collect_match_stk_loop(forms, tmap, nullptr), tenv);
}

/// Ensures a list of parameter, field, or law variable symbols remains pairwise distinct after Lean identifier sanitization.
[[nodiscard]] AlVal xal_check_unique_sanitized_syms(auto syms, auto seen, auto ctx) {
  if (al_is_null(syms)) {
    return al_cons(true, nullptr);
  } else {
    const auto s = al_head(syms);
    const auto lid = xal_lean_ident(s);
    if (al_has(seen, lid)) {
      return al_cons(nullptr, al_cat("Lean identifier collision in ", ctx, ": '", al_str(s), "' -> '", lid, "' (conflicts with '", al_str(al_get(seen, lid)), "')"));
    } else {
      return xal_check_unique_sanitized_syms(al_tail(syms), al_put(seen, lid, s), ctx);
    }
  }
}

/// Registers a sanitized top-level Lean name and rejects collisions with earlier top-level or generated sibling names.
[[nodiscard]] AlVal xal_reg_top_name(auto lid, auto desc, auto seen_top, auto seen_sibs) {
  if (al_has(seen_top, lid)) {
    return al_cons(nullptr, al_cat("Lean identifier collision: '", lid, "' (", desc, " conflicts with ", al_get(seen_top, lid), ")"));
  } else if ((!al_is_null(seen_sibs)) && al_has(seen_sibs, lid)) {
    return al_cons(nullptr, al_cat("Lean identifier collision: '", lid, "' (", desc, " conflicts with generated ", al_get(seen_sibs, lid), ")"));
  } else {
    return al_cons(true, al_put(seen_top, lid, desc));
  }
}

/// Verifies that every generated struct getter and `-with-` updater sanitizes to a unique top-level Lean name.
[[nodiscard]] AlVal xal_check_struct_op_names(auto sn, auto fields, auto seen_top) {
  if (al_is_null(fields)) {
    return al_cons(true, seen_top);
  } else {
    const auto fn = al_head(fields);
    const auto an = xal_lean_ident(xal_struct_op_sym_get(sn, fn));
    const auto un = xal_lean_ident(xal_struct_op_sym_set(sn, fn));
    const auto sl = xal_lean_ident(sn);
    const auto fl = xal_lean_ident(fn);
    return xal_let_ok(
      (r1(xal_reg_top_name(an, al_cat("struct accessor ", sl, ".", fl), seen_top, nullptr)))(r2(xal_reg_top_name(un, al_cat("struct updater ", sl, ".", fl), r1, nullptr))),
      xal_check_struct_op_names(sn, al_tail(fields), r2)
    );
  }
}

/// Checks that all ADT constructor names and their field names stay collision-free after Lean sanitization,
/// registering each variant name in `seen-top` so collisions with `def` or struct ops fail closed.
[[nodiscard]] AlVal xal_check_variants_sanitized(auto tname, auto vs, auto seen_vars, auto seen_top) {
  if (al_is_null(vs)) {
    return std::vector<AlVal>{true, seen_vars, seen_top};
  } else {
    const auto v = al_head(vs);
    const auto vn = al_at_c<0>(v);
    const auto lv = xal_lean_variant_ident(vn);
    if (al_has(seen_vars, lv)) {
      const auto prev = al_get(seen_vars, lv);
      return std::vector<AlVal>{
        nullptr,
        al_cat("Lean identifier collision for data variant '", al_str(vn), "' -> '", lv, "' (conflicts with '", al_str(al_tail(prev)), "' in ", al_str(al_head(prev)), ")"),
        nullptr,
      };
    } else {
      return xal_let_ok_or(
        xal_fail_vec3,
        (_fr(
          xal_check_unique_sanitized_syms(
            al_at_c<1>(v),
            AlMap{},
            al_cat("variant ", al_str(vn), " field")
          )
        ))(top1(
          xal_reg_top_name(
            lv,
            al_cat("data variant ", al_str(vn), " of ", al_str(tname)),
            seen_top,
            nullptr
          )
        )),
        xal_check_variants_sanitized(
          tname,
          al_tail(vs),
          al_put(seen_vars, lv, al_cons(tname, vn)),
          top1
        )
      );
    }
  }
}

/// Audits all struct and data declarations for post-sanitization collisions among types, variants, fields, and struct ops.
[[nodiscard]] AlVal xal_check_tdecls_collisions(auto tdecls, auto seen_types, auto seen_vars, auto seen_top) {
  if (al_is_null(tdecls)) {
    return std::vector<AlVal>{true, seen_top};
  } else {
    const auto td = al_head(tdecls);
    const auto kind = al_head(td);
    const auto rec = al_tail(td);
    const auto tn = al_at_c<0>(rec);
    const auto lt = xal_lean_type_ident(tn);
    if (al_has(seen_types, lt) || al_has(seen_top, lt)) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Lean identifier collision for type '", al_str(tn), "' -> '", lt, "'"),
        nullptr,
      };
    } else {
      const auto st1 = al_put(seen_types, lt, tn);
      const auto top1 = al_put(seen_top, lt, al_cat("type ", al_str(tn)));
      if (al_eq(kind, al_sym("data"))) {
        const auto vr = xal_check_variants_sanitized(tn, al_at_c<1>(rec), seen_vars, top1);
        if (al_is_null(al_at_c<0>(vr))) {
          return vr;
        } else {
          return xal_check_tdecls_collisions(al_tail(tdecls), st1, al_at_c<1>(vr), al_at_c<2>(vr));
        }
      } else {
        const auto fields = al_at_c<1>(rec);
        return xal_let_ok_or(
          xal_fail_vec3,
          (fr(
            xal_check_unique_sanitized_syms(
              fields,
              AlMap{},
              al_cat("struct ", al_str(tn), " field")
            )
          ))(),
          [&]() -> AlVal {
            const auto mk_ln = xal_lean_ident(xal_struct_op_sym_make(tn));
            const auto p_ln = xal_lean_ident(xal_struct_op_sym_pred(tn));
            return xal_let_ok_or(
              xal_fail_vec3,
              (r1(xal_reg_top_name(mk_ln, al_cat("struct ", mk_ln), top1, nullptr)))(r2(xal_reg_top_name(p_ln, al_cat("struct ", p_ln), r1, nullptr)), r3(xal_check_struct_op_names(tn, fields, r2))),
              xal_check_tdecls_collisions(al_tail(tdecls), st1, seen_vars, r3)
            );
          }()
        );
      }
    }
  }
}

/// Reserves a generated `_int`, `_typed`, or `_spec` sibling identifier and rejects clashes with any declaration.
[[nodiscard]] AlVal xal_reg_sibling_name(auto sib, auto desc, auto seen_top, auto seen_sibs) {
  if (al_has(seen_top, sib)) {
    return al_cons(nullptr, al_cat("Lean identifier collision: generated ", desc, " '", sib, "' conflicts with ", al_get(seen_top, sib)));
  } else if (al_has(seen_sibs, sib)) {
    return al_cons(nullptr, al_cat("Lean identifier collision: generated ", desc, " '", sib, "' conflicts with ", al_get(seen_sibs, sib)));
  } else {
    return al_cons(true, al_put(seen_sibs, sib, desc));
  }
}

/// Checks all functions for parameter shadowing of `t`, duplicate sanitized params, and top-level/sibling name clashes.
[[nodiscard]] AlVal xal_check_defuns_collisions(auto defuns, auto seen_top, auto seen_sibs) {
  if (al_is_null(defuns)) {
    return std::vector<AlVal>{true, seen_top, seen_sibs};
  } else {
    const auto d = al_head(defuns);
    const auto nm = al_at_c<0>(d);
    const auto lname = xal_lean_ident(nm);
    const auto params = al_at_c<1>(d);
    return xal_let_ok_or(
      xal_fail_vec3,
      (pr(
        [&]() -> AlVal {
          if (al_truthy(al_member(true, params))) {
            return al_cons(nullptr, al_cat("Lean verify error: parameter shadows t in ", al_str(nm)));
          } else {
            return xal_check_unique_sanitized_syms(
              params,
              AlMap{},
              al_cat("defun ", al_str(nm), " parameter")
            );
          }
        }()
      ))(top1(xal_reg_top_name(lname, al_cat("defun ", al_str(nm)), seen_top, seen_sibs)), sib1(
        [&]() -> AlVal {
          if (al_truthy(xal_defun_pure_int_p(d))) {
            return xal_reg_sibling_name(
              al_cat(lname, "_int"),
              al_cat("unboxed ", al_str(nm), "_int"),
              top1,
              seen_sibs
            );
          } else {
            return al_cons(true, seen_sibs);
          }
        }()
      ), sib2(
        [&]() -> AlVal {
          if ((al_is_null(al_at_c<12>(d)) ||
              (!al_is_null(al_at_c<6>(d))) ||
              (!al_is_null(al_at_c<7>(d))) ||
              (!al_is_null(al_at_c<8>(d)))) &&
            ((!al_is_null(al_at_c<4>(d))) ||
              (!al_is_null(al_at_c<6>(d))) ||
              (!al_is_null(al_at_c<7>(d))) ||
              (!al_is_null(al_at_c<8>(d))))) {
            return xal_reg_sibling_name(
              al_cat(lname, "_typed"),
              al_cat("typed ", al_str(nm), "_typed"),
              top1,
              sib1
            );
          } else {
            return al_cons(true, sib1);
          }
        }()
      ), sib3(
        [&]() -> AlVal {
          if ((al_is_null(al_at_c<12>(d)) ||
              (!al_is_null(al_at_c<6>(d))) ||
              (!al_is_null(al_at_c<7>(d))) ||
              (!al_is_null(al_at_c<8>(d)))) &&
            (!al_is_null(xal_packed_vec_type_len(al_at_c<4>(d))))) {
            return xal_reg_sibling_name(
              al_cat("__xal_vlen_", lname),
              al_cat("vlen lemma __xal_vlen_", al_str(nm)),
              top1,
              sib2
            );
          } else {
            return al_cons(true, sib2);
          }
        }()
      ), r3(
        [&]() -> AlVal {
          if (!al_is_null(al_at_c<7>(d))) {
            return xal_reg_sibling_name(
              al_cat(lname, "_spec"),
              al_cat("spec theorem ", al_str(nm), "_spec"),
              top1,
              sib3
            );
          } else {
            return al_cons(true, sib3);
          }
        }()
      )),
      xal_check_defuns_collisions(al_tail(defuns), top1, r3)
    );
  }
}

/// Checks all `law`/`verify-theorem` names (`law_<id>`) and binder lists for post-sanitization Lean collisions.
[[nodiscard]] AlVal xal_check_laws_collisions(auto laws, auto seen_top, auto seen_sibs) {
  if (al_is_null(laws)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(laws);
    const auto lnm = al_nth(int64_t{1}, f);
    const auto vars = al_nth(int64_t{2}, f);
    const auto lname = al_cat("law_", xal_lean_ident(lnm));
    const auto r0 = xal_reg_top_name(lname, al_cat("law ", al_str(lnm)), seen_top, seen_sibs);
    if (al_is_null(al_head(r0))) {
      return r0;
    } else if (al_truthy(xal_proper_list_p(vars)) && al_truthy(xal_all_symbols_p(vars))) {
      return xal_let_ok(
        (vr(xal_check_unique_sanitized_syms(vars, AlMap{}, al_cat("law ", al_str(lnm), " variable"))))(),
        xal_check_laws_collisions(al_tail(laws), al_tail(r0), seen_sibs)
      );
    } else {
      return xal_check_laws_collisions(al_tail(laws), al_tail(r0), seen_sibs);
    }
  }
}

/// The extractor has a first-order model. Resolve lexical call heads before
/// recognizing operators so an indirect call cannot be modeled as a builtin.
/// Pushes a list of expressions paired with the active lexical variable list onto the first-order scope worklist.
[[nodiscard]] AlVal xal_scope_push(auto exprs, auto vars, auto work) {
  if (al_is_null(exprs)) {
    return work;
  } else {
    return xal_scope_push(al_tail(exprs), vars, al_cons(al_cons(al_head(exprs), vars), work));
  }
}

/// Queues `let`/`let*` initializer expressions for call-head scope checking, extending lexical vars sequentially for `let*`.
[[nodiscard]] AlVal xal_scope_let(auto binds, auto vars, auto sequential, auto work) {
  if (al_is_null(binds)) {
    return work;
  } else {
    const auto binding = al_head(binds);
    const auto vsym = al_if(al_is_pair(binding), [&]() { return xal_let_lhs_sym(al_head(binding)); }, [&]() { return nullptr; });
    const auto next_vars = al_if((al_truthy(sequential) && (!al_is_null(vsym))), [&]() { return al_cons(vsym, vars); }, [&]() { return vars; });
    return xal_scope_let(
      al_tail(binds),
      next_vars,
      sequential,
      al_cons(al_cons(al_head(al_tail(binding)), vars), work)
    );
  }
}

/// Adds non-wildcard, non-nullary-ctor variables bound by a `match` pattern to the lexical variable list.
[[nodiscard]] AlVal xal_scope_pattern_vars(auto pat, auto vars, auto vmap) {
  if (al_is_sym(pat) &&
    (!al_is_null(pat)) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, al_sym("_")))) &&
    (!(al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))))) {
    return al_cons(pat, vars);
  } else if (al_is_pair(pat) &&
    (!(al_truthy(xaln_tag_p(pat, al_sym("quote"))))) &&
    al_truthy(xal_proper_list_p(pat))) {
    return xal_scope_pattern_list(al_tail(pat), vars, vmap);
  } else {
    return vars;
  }
}

/// Extends a lexical variable list across a list of `match` sub-patterns.
[[nodiscard]] AlVal xal_scope_pattern_list(auto pats, auto vars, auto vmap) {
  if (al_is_null(pats)) {
    return vars;
  } else {
    return xal_scope_pattern_list(
      al_tail(pats),
      xal_scope_pattern_vars(al_head(pats), vars, vmap),
      vmap
    );
  }
}

/// Queues `case` or `match` arm guards and bodies with their lexical pattern bindings for call-head checking.
[[nodiscard]] AlVal xal_scope_clauses(auto clauses, auto kind, auto vars, auto vmap, auto work) {
  if (al_is_null(clauses)) {
    return work;
  } else {
    const auto clause = al_head(clauses);
    if (al_eq(kind, al_sym("match"))) {
      const auto sr = xal_split_match_clause(clause);
      const auto pat = al_if(al_truthy(al_at_c<0>(sr)), [&]() { return al_at_c<1>(sr); }, [&]() { return al_head(clause); });
      const auto hasg = al_if(al_truthy(al_at_c<0>(sr)), [&]() { return al_at_c<2>(sr); }, [&]() { return nullptr; });
      const auto guard = al_at_c<3>(sr);
      const auto body = al_if(al_truthy(al_at_c<0>(sr)), [&]() { return al_at_c<4>(sr); }, [&]() { return al_tail(clause); });
      const auto arm_vars = xal_scope_pattern_vars(pat, vars, vmap);
      const auto w1 = al_if(al_truthy(hasg), [&]() { return al_cons(al_cons(guard, arm_vars), work); }, [&]() { return work; });
      return xal_scope_clauses(
        al_tail(clauses),
        kind,
        vars,
        vmap,
        xal_scope_push(body, arm_vars, w1)
      );
    } else {
      return xal_scope_clauses(
        al_tail(clauses),
        kind,
        vars,
        vmap,
        xal_scope_push(al_tail(clause), vars, work)
      );
    }
  }
}

/// Queues `cond` clauses for scope checking and rejects unbound `else` (Alien `cond` uses `t` as default).
[[nodiscard]] AlVal xal_scope_cond_clauses(auto clauses, auto vars, auto work) {
  if (al_is_null(clauses)) {
    return al_cons(true, work);
  } else {
    const auto clause = al_head(clauses);
    const auto test = al_head(clause);
    if (al_eq(test, true)) {
      return al_cons(true, xal_scope_push(al_tail(clause), vars, work));
    } else if (al_eq(test, al_sym("else")) && (!(al_truthy(al_member(al_sym("else"), vars))))) {
      return al_cons(nullptr, "Lean verify error: cond requires a binding for else. Use t for the default clause");
    } else {
      return xal_scope_cond_clauses(al_tail(clauses), vars, xal_scope_push(clause, vars, work));
    }
  }
}

/// Rejects indirect calls where a lexically bound variable appears in call-head position (unsupported in first-order model).
[[nodiscard]] AlVal xal_check_call_scope_loop(auto work, auto vmap) {
  if (al_is_null(work)) {
    return al_cons(true, nullptr);
  } else {
    const auto expr = al_head(al_head(work));
    const auto vars = al_tail(al_head(work));
    const auto rest = al_tail(work);
    if (al_is_vec(expr)) {
      return xal_check_call_scope_loop(rest, vmap);
    } else if (!al_is_pair(expr)) {
      return xal_check_call_scope_loop(rest, vmap);
    } else {
      const auto op = al_head(expr);
      const auto args = al_tail(expr);
      if (al_eq(op, al_sym("quote"))) {
        return xal_check_call_scope_loop(rest, vmap);
      } else if (al_eq(op, al_sym("let")) || al_eq(op, al_sym("par-let")) || al_eq(op, al_sym("let*"))) {
        const auto binds = al_head(args);
        const auto rhs = xal_scope_let(binds, vars, al_eq(op, al_sym("let*")), rest);
        const auto next = xal_scope_push(al_tail(args), xal_bind_names(binds, vars), rhs);
        return xal_check_call_scope_loop(next, vmap);
      } else if (al_eq(op, al_sym("bind")) || al_eq(op, al_sym("mv-let"))) {
        return xal_check_call_scope_loop(
          xal_scope_push(
            al_tail(al_tail(args)),
            xal_append_fast(xal_mv_binder_syms(al_head(args), nullptr), vars),
            al_cons(al_cons(al_head(al_tail(args)), vars), rest)
          ),
          vmap
        );
      } else if (al_eq(op, al_sym("lambda"))) {
        const auto li = xal_parse_lambda_form(expr);
        if (al_is_null(li)) {
          return xal_check_call_scope_loop(rest, vmap);
        } else {
          return xal_check_call_scope_loop(
            xal_scope_push(al_at_c<4>(li), xal_append_fast(al_at_c<0>(li), vars), rest),
            vmap
          );
        }
      } else if (al_is_pair(op) && al_eq(al_head(op), al_sym("lambda"))) {
        return xal_check_call_scope_loop(
          al_cons(al_cons(op, vars), xal_scope_push(args, vars, rest)),
          vmap
        );
      } else if (al_eq(op, al_sym("cond"))) {
        const auto res = xal_scope_cond_clauses(args, vars, rest);
        if (al_truthy(al_head(res))) {
          return xal_check_call_scope_loop(al_tail(res), vmap);
        } else {
          return res;
        }
      } else if (al_eq(op, al_sym("case")) || al_eq(op, al_sym("match"))) {
        return xal_check_call_scope_loop(
          xal_scope_clauses(
            al_tail(args),
            op,
            vars,
            vmap,
            al_cons(al_cons(al_head(args), vars), rest)
          ),
          vmap
        );
      } else if (al_truthy(al_member(op, vars)) && (!al_truthy(xal_pure_special_p(op)))) {
        return al_cons(nullptr, al_cat("Lean verify error: indirect call to local binding ", al_str(op)));
      } else {
        return xal_check_call_scope_loop(xal_scope_push(args, vars, rest), vmap);
      }
    }
  }
}

/// Runs first-order call-head scope auditing across every pure function's body and contracts.
[[nodiscard]] AlVal xal_check_defun_scopes(auto defuns, auto vmap) {
  if (al_is_null(defuns)) {
    return al_cons(true, nullptr);
  } else {
    const auto d = al_head(defuns);
    const auto params = al_at_c<1>(d);
    const auto work = xal_scope_push(
      al_at_c<2>(d),
      params,
      xal_scope_push(
        al_at_c<6>(d),
        params,
        xal_scope_push(
          al_at_c<7>(d),
          al_cons(al_sym("result"), params),
          xal_scope_push(al_at_c<8>(d), params, nullptr)
        )
      )
    );
    return xal_let_ok(
      (res(xal_check_call_scope_loop(work, vmap)))(),
      xal_check_defun_scopes(al_tail(defuns), vmap)
    );
  }
}

/// Validates law variable lists and runs first-order call-head scope auditing across both sides of every law.
[[nodiscard]] AlVal xal_check_law_scopes(auto laws, auto vmap) {
  if (al_is_null(laws)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(laws);
    const auto vars = al_nth(int64_t{2}, f);
    return xal_let_ok(
      (res(
        [&]() -> AlVal {
          if (al_truthy(xal_proper_list_p(vars)) && (!(al_truthy(al_member(true, vars))))) {
            return xal_check_call_scope_loop(
              xal_scope_push(al_list(al_nth(int64_t{3}, f), al_nth(int64_t{4}, f)), vars, nullptr),
              vmap
            );
          } else {
            return al_cons(nullptr, "Lean verify error: invalid law variables");
          }
        }()
      ))(),
      xal_check_law_scopes(al_tail(laws), vmap)
    );
  }
}

/// Master hygiene audit checking prelude/type/defun/sibling/law name collisions and lexical call-head shadowing.
[[nodiscard]] AlVal xal_check_lean_collisions(auto tdecls, auto defuns, auto laws, auto tenv) {
  const auto init_top = al_put(al_put(AlMap{}, "AVal", "prelude type AVal"), "aTrue", "prelude abbrev aTrue");
  const auto tr = xal_check_tdecls_collisions(tdecls, AlMap{}, AlMap{}, init_top);
  if (al_is_null(al_at_c<0>(tr))) {
    return al_cons(nullptr, al_at_c<1>(tr));
  } else {
    const auto dr = xal_check_defuns_collisions(defuns, al_at_c<1>(tr), AlMap{});
    if (al_is_null(al_at_c<0>(dr))) {
      return al_cons(nullptr, al_at_c<1>(dr));
    } else {
      const auto lr = xal_check_laws_collisions(laws, al_at_c<1>(dr), al_at_c<2>(dr));
      const auto vmap = xal_tenv_vmap(tenv);
      return xal_let_ok(
        (dr_scope(al_if(al_is_null(al_head(lr)), [&]() { return lr; }, [&]() { return xal_check_defun_scopes(defuns, vmap); })))(),
        xal_check_law_scopes(laws, vmap)
      );
    }
  }
}

/// Checks whether an `eq` operand is a runtime immediate literal (nil, t, symbol, or 61-bit fixnum) with portable pointer identity.
[[nodiscard]] AlVal xal_safe_eq_imm_p(auto e) {
  return al_or(
    al_is_null(e),
    [&]() -> AlVal {
      return al_or(
        al_eq(e, true),
        [&]() -> AlVal {
          return al_or(
            xal_safe_const_for_cmp(e, true),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(e),
                [&]() -> AlVal {
                  return al_and(
                    xaln_tag_p(e, al_sym("quote")),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(al_tail(e)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_tail(al_tail(e))),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto q = al_head(al_tail(e));
                                return al_or(
                                  al_is_null(q),
                                  [&]() -> AlVal {
                                    return al_or(al_is_sym(q), [&]() -> AlVal { return xal_safe_const_for_cmp(q, true); });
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
  );
}

/// Static literal division/mod by zero & non-immediate eq check across all expressions and contracts
[[nodiscard]] AlVal xal_check_div0_loop(auto stk) {
  if (al_is_null(stk)) {
    return al_cons(true, nullptr);
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_vec(expr)) {
      return xal_check_div0_loop(rem);
    } else if (!al_is_pair(expr)) {
      return xal_check_div0_loop(rem);
    } else {
      const auto hd = al_head(expr);
      if (!al_is_sym(hd)) {
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(expr)), [&]() { return xal_rev_append(expr, rem); }, [&]() { return rem; });
        return xal_check_div0_loop(stk1);
      } else if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
        return xal_check_div0_loop(rem);
      } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
        al_is_pair(al_tail(expr))) {
        const auto binds = al_head(al_tail(expr));
        const auto body = al_tail(al_tail(expr));
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(body)), [&]() { return xal_rev_append(body, rem); }, [&]() { return rem; });
        const auto stk2 = al_if(al_truthy(xal_proper_list_p(binds)), [&]() { return xal_push_bind_vals(binds, stk1); }, [&]() { return stk1; });
        return xal_check_div0_loop(stk2);
      } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
        al_is_pair(al_tail(expr)) &&
        al_is_pair(al_tail(al_tail(expr)))) {
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(al_tail(al_tail(expr)))), [&]() { return xal_rev_append(al_tail(al_tail(expr)), rem); }, [&]() { return rem; });
        return xal_check_div0_loop(stk1);
      } else if (al_eq(hd, al_sym("lambda")) &&
        al_is_pair(al_tail(expr)) &&
        al_is_pair(al_tail(al_tail(expr)))) {
        const auto rest = al_tail(al_tail(expr));
        const auto body = [&]() -> AlVal {
          if (al_is_pair(rest) &&
            al_truthy(xal_arrow_sym_p(al_head(rest))) &&
            al_is_pair(al_tail(rest)) &&
            al_is_pair(al_tail(al_tail(rest)))) {
            return al_tail(al_tail(rest));
          } else {
            return rest;
          }
        }();
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(body)), [&]() { return xal_rev_append(body, rem); }, [&]() { return rem; });
        return xal_check_div0_loop(stk1);
      } else if (al_eq(hd, al_sym("cond"))) {
        return xal_check_div0_loop(xal_push_cond_clauses(al_tail(expr), rem));
      } else if (al_eq(hd, al_sym("case")) && al_is_pair(al_tail(expr))) {
        const auto scrut = al_head(al_tail(expr));
        const auto stk1 = xal_push_case_clauses(al_tail(al_tail(expr)), rem);
        return xal_check_div0_loop(al_cons(scrut, stk1));
      } else if (al_eq(hd, al_sym("match")) && al_is_pair(al_tail(expr))) {
        const auto scrut = al_head(al_tail(expr));
        const auto mr = xal_push_match_clauses(al_tail(al_tail(expr)), rem);
        const auto stk1 = al_if(al_truthy(al_head(mr)), [&]() { return al_tail(mr); }, [&]() { return xal_push_case_clauses(al_tail(al_tail(expr)), rem); });
        return xal_check_div0_loop(al_cons(scrut, stk1));
      } else if (al_truthy(xal_div_op_p(hd)) &&
        (xal_proper_list_len(expr) == int64_t{3}) &&
        al_truthy(xal_zero_lit_p(al_nth(int64_t{2}, expr), xal_fx_div_op_p(hd)))) {
        return al_cons(nullptr, "Lean verify error: division/mod by zero");
      } else if (al_eq(hd, al_sym("eq")) &&
        (xal_proper_list_len(expr) == int64_t{3}) &&
        (!(al_truthy(xal_safe_eq_imm_p(al_nth(int64_t{1}, expr))) ||
          al_truthy(xal_safe_eq_imm_p(al_nth(int64_t{2}, expr)))))) {
        return al_cons(nullptr, "Lean verify error: eq requires at least one immediate literal (sym/nil/t/fixnum); use = or equal");
      } else {
        const auto stk1 = al_if(al_truthy(xal_proper_list_p(al_tail(expr))), [&]() { return xal_rev_append(al_tail(expr), rem); }, [&]() { return rem; });
        return xal_check_div0_loop(stk1);
      }
    }
  }
}

/// Top-level entry running literal div-by-zero and immediate-`eq` checks across all pure forms and contracts.
[[nodiscard]] AlVal xal_check_div0_forms(auto forms, auto tmap) {
  return xal_check_div0_loop(xal_collect_match_stk_loop(forms, tmap, nullptr));
}

/// Soundness audit for i64-vec-make / i64-vec-ref / i64-vec-set across BOTH typed & untyped defs
/// Seeds `vt` with known parameter types, 61-bit fixnum facts, and length-indexed vector lengths for the standalone typed-vector safety audit.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_bind_i64_params_only(XalSymlist params, std::vector<AlVal> ptypes, std::unordered_map<AlVal, AlVal> vt, auto smap, auto dmap, bool allow_big) {
  if (al_is_null(params)) {
    return vt;
  } else {
    const auto p = al_head(params);
    const auto pt = al_list_head_or(ptypes, nullptr);
    const auto k = al_if(al_is_null(pt), [&]() { return nullptr; }, [&]() { return xal_type_kind(pt, smap, dmap); });
    const auto vt0 = al_if(al_is_null(k), [&]() { return vt; }, [&]() { return al_put(vt, p, k); });
    const auto vt1 = [&]() -> AlVal {
      if (al_eq(k, al_sym("int")) && al_truthy(xal_int_exact_type_p(pt))) {
        return xal_vt_mark_exact_int(vt0, p);
      } else if (al_eq(k, al_sym("int")) && al_is_null(allow_big)) {
        return xal_vt_mark_fix(vt0, p);
      } else {
        return vt0;
      }
    }();
    const auto vlen = al_if(al_is_null(pt), [&]() { return nullptr; }, [&]() { return xal_packed_vec_type_len(pt); });
    const auto vt2 = al_if(al_is_null(vlen), [&]() { return vt1; }, [&]() { return xal_vt_mark_vlen_exact(vt1, p, vlen); });
    return xal_bind_i64_params_only(
      al_tail(params),
      al_if(al_is_pair(ptypes), [&]() { return al_tail(ptypes); }, [&]() { return nullptr; }),
      vt2,
      smap,
      dmap,
      allow_big
    );
  }
}

/// Seeds length-indexed packed-vector facts for typed `lambda` parameters during the typed-vector safety audit.
// local
[[nodiscard]] AlVal xal_bind_lambda_vlen_params(auto raw, auto vt) {
  if (al_is_null(raw)) {
    return vt;
  } else {
    const auto p = al_head(raw);
    if (al_is_pair(p) &&
      al_truthy(xal_proper_list_p(p)) &&
      (xal_proper_list_len(p) == int64_t{2}) &&
      al_is_sym(al_head(p))) {
      const auto vl = xal_packed_vec_type_len(al_head(al_tail(p)));
      return xal_bind_lambda_vlen_params(
        al_tail(raw),
        al_if(al_is_null(vl), [&]() { return vt; }, [&]() { return xal_vt_mark_vlen_exact(vt, al_head(p), vl); })
      );
    } else {
      return xal_bind_lambda_vlen_params(al_tail(raw), vt);
    }
  }
}

/// Collects all bound variable symbols from a list of `match` sub-patterns so stale `vt` facts can be cleared.
[[nodiscard]] AlVal xal_collect_pat_vars_list(auto pats, auto vmap, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    return xal_collect_pat_vars_list(
      al_tail(pats),
      vmap,
      xal_collect_pat_vars(al_head(pats), vmap, acc)
    );
  }
}

/// Collects variable symbols introduced by a `match` pattern (skipping wildcards, quotes, and nullary constructors).
[[nodiscard]] AlVal xal_collect_pat_vars(auto pat, auto vmap, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) ||
      ((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat))))) {
      return acc;
    } else {
      return al_cons(pat, acc);
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    if (al_truthy(xaln_tag_p(pat, al_sym("quote"))) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
      return acc;
    } else {
      return xal_collect_pat_vars_list(al_tail(pat), vmap, acc);
    }
  } else {
    return acc;
  }
}

/// Extracts bare or type-annotated binder symbols from `mv-let`/`bind`/`lambda` parameter lists.
[[nodiscard]] AlVal xal_extract_bind_syms(auto raw, auto acc) {
  if (al_is_null(raw)) {
    return acc;
  } else {
    const auto p = al_head(raw);
    if (al_is_sym(p)) {
      return xal_extract_bind_syms(al_tail(raw), al_cons(p, acc));
    } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
      return xal_extract_bind_syms(al_tail(raw), al_cons(al_head(p), acc));
    } else {
      return xal_extract_bind_syms(al_tail(raw), acc);
    }
  }
}

/// Runs the typed-vector bounds and domain safety audit over a list of expressions.
[[nodiscard]] AlVal xal_check_i64vec_list(auto exprs, auto vt, auto fn_name, auto vmap) {
  if (al_is_null(exprs)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (r(xal_check_i64vec_expr(al_head(exprs), vt, fn_name, vmap)))(),
      xal_check_i64vec_list(al_tail(exprs), vt, fn_name, vmap)
    );
  }
}

/// Infers lightweight `'int`/`'float` result kinds for untyped `let` bindings during the typed-vector safety audit.
[[nodiscard]] AlVal xal_audit_infer_val_kind(auto rhs, auto vt) {
  if (al_is_sym(rhs)) {
    return al_get(vt, rhs);
  } else if (al_is_pair(rhs) && al_truthy(xal_proper_list_p(rhs)) && al_is_sym(al_head(rhs))) {
    const auto hd = al_head(rhs);
    if (al_eq(hd, al_sym("f32-vec-ref")) ||
      al_eq(hd, al_sym("f32-vec-dot")) ||
      al_eq(hd, al_sym("f32-vec-sum"))) {
      return al_sym("float");
    } else if (al_eq(hd, al_sym("i32-vec-ref")) ||
      al_eq(hd, al_sym("i32-vec-dot")) ||
      al_eq(hd, al_sym("i32-vec-sum")) ||
      al_eq(hd, al_sym("u8-vec-ref")) ||
      al_eq(hd, al_sym("u8-vec-find")) ||
      al_eq(hd, al_sym("u8-vec-sum")) ||
      al_eq(hd, al_sym("i64-vec-ref")) ||
      al_eq(hd, al_sym("i64-vec-sum")) ||
      al_eq(hd, al_sym("i32-vec-len")) ||
      al_eq(hd, al_sym("u8-vec-len")) ||
      al_eq(hd, al_sym("f32-vec-len")) ||
      al_eq(hd, al_sym("i64-vec-len")) ||
      al_eq(hd, al_sym("+")) ||
      al_eq(hd, al_sym("-")) ||
      al_eq(hd, al_sym("*")) ||
      al_eq(hd, al_sym("/")) ||
      al_eq(hd, al_sym("mod"))) {
      return al_sym("int");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Audits `let`/`let*` initializers for safe typed-vector ops while propagating fix61, length, and interval facts.
[[nodiscard]] AlVal xal_check_i64vec_let_binds_in(auto binds, auto vt, auto vt_cur, auto seq_p, auto bound_set, auto fn_name, auto vmap) {
  if (al_is_null(binds)) {
    return al_cons(true, vt_cur);
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2})) {
      const auto ev_vt = al_if(al_truthy(seq_p), [&]() { return vt_cur; }, [&]() { return vt; });
      const auto vs = [&]() -> AlVal {
        if (al_is_sym(al_head(b))) {
          return al_head(b);
        } else if (al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))) {
          return al_head(al_head(b));
        } else {
          return nullptr;
        }
      }();
      const auto rhs = al_head(al_tail(b));
      return xal_let_ok(
        (r(xal_check_i64vec_expr(rhs, ev_vt, fn_name, vmap)))(),
        [&]() -> AlVal {
          const auto vt1 = al_if(al_is_null(vs), [&]() { return vt_cur; }, [&]() { return xal_vt_clear_nz(vt_cur, vs); });
          const auto rk = al_if(al_is_null(vs), [&]() { return nullptr; }, [&]() { return xal_audit_infer_val_kind(rhs, ev_vt); });
          const auto vt1b = al_if(al_is_null(rk), [&]() { return vt1; }, [&]() { return al_put(vt1, vs, rk); });
          const auto vt2 = al_if(((!al_is_null(vs)) && al_truthy(xal_fix61_expr_p(rhs, ev_vt))), [&]() { return xal_vt_mark_fix(vt1b, vs); }, [&]() { return vt1b; });
          const auto vt3 = al_if(al_is_null(vs), [&]() { return vt2; }, [&]() { return xal_vt_bind_i64vec_info_in(vt2, vs, rhs, ev_vt, bound_set); });
          return xal_check_i64vec_let_binds_in(al_tail(binds), vt, vt3, seq_p, bound_set, fn_name, vmap);
        }()
      );
    } else {
      return xal_check_i64vec_let_binds_in(
        al_tail(binds),
        vt,
        vt_cur,
        seq_p,
        bound_set,
        fn_name,
        vmap
      );
    }
  }
}

/// Wrapper around `xal-check-i64vec-let-binds-in` computing the parallel bound-variable set for non-sequential `let`.
[[nodiscard]] AlVal xal_check_i64vec_let_binds(auto binds, auto vt, auto vt_cur, auto seq_p, auto fn_name, auto vmap) {
  const auto bound_set = al_if(al_truthy(seq_p), [&]() { return nullptr; }, [&]() { return xal_collect_let_bound_set(binds, AlMap{}); });
  return xal_check_i64vec_let_binds_in(binds, vt, vt_cur, seq_p, bound_set, fn_name, vmap);
}

/// Audits `cond` clauses for typed-vector safety, refining `vt` with each branch predicate and its negation.
[[nodiscard]] AlVal xal_check_i64vec_cond(auto clauses, auto vt, auto fn_name, auto vmap) {
  if (al_is_null(clauses)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(clauses);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return xal_check_i64vec_cond(al_tail(clauses), vt, fn_name, vmap);
    } else {
      const auto test = al_head(cl);
      const auto body = al_tail(cl);
      const auto is_else = al_eq(test, true);
      return xal_let_ok(
        (rt(al_if(al_truthy(is_else), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_check_i64vec_expr(test, vt, fn_name, vmap); })))(),
        [&]() -> AlVal {
          const auto vt_then = al_if(al_truthy(is_else), [&]() { return vt; }, [&]() { return xal_vt_add_nz_from_pred(test, vt); });
          const auto rb = xal_check_i64vec_list(body, vt_then, fn_name, vmap);
          if (al_is_null(al_head(rb))) {
            return rb;
          } else if (al_truthy(is_else)) {
            return al_cons(true, nullptr);
          } else {
            return xal_check_i64vec_cond(
              al_tail(clauses),
              xal_vt_add_nz_from_pred(al_list(al_sym("not"), test), vt),
              fn_name,
              vmap
            );
          }
        }()
      );
    }
  }
}

/// Audits `case` and `match` arm guards and bodies for typed-vector safety while clearing shadowed pattern vars.
[[nodiscard]] AlVal xal_check_i64vec_match_clauses(auto clauses, auto vt, auto is_match, auto fn_name, auto vmap) {
  if (al_is_null(clauses)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(clauses);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return xal_check_i64vec_match_clauses(al_tail(clauses), vt, is_match, fn_name, vmap);
    } else if (al_truthy(is_match)) {
      const auto sr = xal_split_match_clause(cl);
      if (al_is_null(al_at_c<0>(sr))) {
        return xal_check_i64vec_match_clauses(al_tail(clauses), vt, is_match, fn_name, vmap);
      } else {
        const auto pat = al_at_c<1>(sr);
        const auto hasg = al_at_c<2>(sr);
        const auto guard = al_at_c<3>(sr);
        const auto body = al_at_c<4>(sr);
        const auto vt_arm = xal_vt_clear_syms(vt, xal_collect_pat_vars(pat, vmap, nullptr));
        return xal_let_ok(
          (rg(al_if(al_truthy(hasg), [&]() { return xal_check_i64vec_expr(guard, vt_arm, fn_name, vmap); }, [&]() { return al_cons(true, nullptr); })))(),
          [&]() -> AlVal {
            const auto vt_body = al_if(al_truthy(hasg), [&]() { return xal_vt_add_nz_from_pred(guard, vt_arm); }, [&]() { return vt_arm; });
            return xal_let_ok(
              (rb(xal_check_i64vec_list(body, vt_body, fn_name, vmap)))(),
              xal_check_i64vec_match_clauses(al_tail(clauses), vt, is_match, fn_name, vmap)
            );
          }()
        );
      }
    } else {
      return xal_let_ok(
        (rb(xal_check_i64vec_list(al_tail(cl), vt, fn_name, vmap)))(),
        xal_check_i64vec_match_clauses(al_tail(clauses), vt, is_match, fn_name, vmap)
      );
    }
  }
}

