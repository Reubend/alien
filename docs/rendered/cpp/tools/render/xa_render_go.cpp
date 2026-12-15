// [Alien pure view (cpp) | 84 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
}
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
inline double al_nan() { return std::numeric_limits<double>::quiet_NaN(); }
inline double al_inf(double sign) { return sign * std::numeric_limits<double>::infinity(); }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xar_go_render_ret_type_tp(auto ty, auto kw, auto env, auto stbl, auto tpset);
[[nodiscard]] AlVal xar_go_render_expr(auto expr, auto env, auto stbl);
[[nodiscard]] AlVal xar_go_pat_cond(auto pat, auto scrut, auto env, auto stbl);
[[nodiscard]] AlVal xar_go_pat_collect_binds(auto pat, auto access, auto env, auto stbl, auto acc);
[[nodiscard]] AlVal xar_go_render_ret_match_clauses(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_adt, auto multi_ret, auto acc);
[[nodiscard]] AlVal xar_go_render_match_clauses(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto first, auto is_adt, auto multi_ret, auto acc);

/// Builtin dispatch `cond` shared by the Go, Erlang and C++20 shards: a row `(helper arity name...)` becomes
/// `((and <hn names> <n arity>) (call-fn pre suf call-args...))`, any other clause passes through unchanged.
// macro
[[nodiscard]] AlVal xar_cge_m_cond(auto hn, auto n, auto call, const std::vector<AlVal>& clauses) {
  const auto row_p = [=](auto c) -> AlVal {
    return (al_is_str(al_head(c)) || (al_is_pair(al_head(c)) && al_is_str(al_head(al_head(c)))));
  };
  const auto eqs = [=](auto self, auto ns, auto acc) -> AlVal {
    if (al_is_null(ns)) {
      return al_reverse(acc);
    } else {
      return self(self, al_tail(ns), al_cons(al_list(al_sym("equal"), hn, al_head(ns)), acc));
    }
  };
  const auto expand = [=](auto c) -> AlVal {
    if (!al_truthy(row_p(c))) {
      return c;
    } else {
      const auto h = al_head(c);
      const auto k = al_head(al_tail(c));
      const auto ts = eqs(eqs, al_tail(al_tail(c)), nullptr);
      const auto nt = al_if(al_is_null(al_tail(ts)), [&]() { return al_head(ts); }, [&]() { return al_cons(al_sym("or"), ts); });
      const auto ar = al_if(al_is_int(k), [&]() { return al_list(al_sym("fx="), n, k); }, [&]() { return al_list(al_sym("fx>="), n, al_head(al_tail(k))); });
      const auto pre = al_if(al_is_str(h), [&]() { return al_cat(h, "("); }, [&]() { return al_head(h); });
      const auto suf = al_if(al_is_str(h), [&]() { return ")"; }, [&]() { return al_head(al_tail(h)); });
      return al_list(
        al_list(al_sym("and"), nt, ar),
        al_cons(al_head(call), al_cons(pre, al_cons(suf, al_tail(call))))
      );
    }
  };
  const auto walk = [=](auto self, auto cs, auto acc) -> AlVal {
    if (al_is_null(cs)) {
      return al_reverse(acc);
    } else {
      return self(self, al_tail(cs), al_cons(expand(al_head(cs)), acc));
    }
  };
  return al_cons(al_sym("cond"), walk(walk, clauses, nullptr));
}

/// Define each wrapped form twice, once per Go and C++20 backend: `xar-L-` symbols become `xar-go-` / `xar-cpp-`
/// and `(xar-L-pick go-form cpp-form)` keeps only the backend's own form, so identical helpers live once.
// macro
[[nodiscard]] AlVal xar_cge_m_twin(const std::vector<AlVal>& forms) {
  const auto walk = [=](auto self, auto x, auto lang, auto idx) -> AlVal {
    if (al_is_sym(x) && (!al_is_null(x))) {
      const auto s = al_str(x);
      if ((al_len(s) > int64_t{6}) && al_string_eq_at(al_string_downcase(s), int64_t{0}, "xar-l-")) {
        return al_sym(al_cat("xar-", lang, "-", al_sub(s, int64_t{6}, al_len(s))));
      } else {
        return x;
      }
    } else if (al_is_pair(x)) {
      if (al_eq(al_head(x), al_sym("xar-l-pick"))) {
        return self(
          self,
          al_if((idx == int64_t{0}), [&]() { return al_head(al_tail(x)); }, [&]() { return al_head(al_tail(al_tail(x))); }),
          lang,
          idx
        );
      } else {
        return al_cons(self(self, al_head(x), lang, idx), self(self, al_tail(x), lang, idx));
      }
    } else {
      return x;
    }
  };
  const auto each = [=](auto self, auto fs, auto acc) -> AlVal {
    if (al_is_null(fs)) {
      return al_reverse(acc);
    } else {
      return self(
        self,
        al_tail(fs),
        al_cons(walk(walk, al_head(fs), "cpp", int64_t{1}), al_cons(walk(walk, al_head(fs), "go", int64_t{0}), acc))
      );
    }
  };
  return al_cons(al_sym("progn"), each(each, forms, nullptr));
}

/// Selective prelude builder shared by the Go, Erlang and C++20 shards: each `(keys snippet...)` entry emits its
/// concatenated snippet only when the `used` set has one of `keys` (a string or a list of strings).
// macro
[[nodiscard]] AlVal xar_cge_m_prelude(auto used, const std::vector<AlVal>& entries) {
  const auto has_any = [=](auto self, auto ks, auto acc) -> AlVal {
    if (al_is_null(ks)) {
      return al_reverse(acc);
    } else {
      return self(self, al_tail(ks), al_cons(al_list(al_sym("has"), used, al_head(ks)), acc));
    }
  };
  const auto entry = [=](auto e) -> AlVal {
    const auto ks = al_if(al_is_str(al_head(e)), [&]() { return al_list(al_head(e)); }, [&]() { return al_head(e); });
    const auto ts = has_any(has_any, ks, nullptr);
    const auto test = al_if(al_is_null(al_tail(ts)), [&]() { return al_head(ts); }, [&]() { return al_cons(al_sym("or"), ts); });
    const auto body = al_if(al_is_null(al_tail(al_tail(e))), [&]() { return al_head(al_tail(e)); }, [&]() { return al_cons(al_sym("cat"), al_tail(e)); });
    return al_list(al_sym("if"), test, body, "");
  };
  const auto walk = [=](auto self, auto es, auto acc) -> AlVal {
    if (al_is_null(es)) {
      return al_reverse(acc);
    } else {
      return self(self, al_tail(es), al_cons(entry(al_head(es)), acc));
    }
  };
  return al_cons(al_sym("cat"), walk(walk, entries, nullptr));
}

/// Flush the pending unescaped run `s[seg..i)` onto the reversed escape-loop accumulator (shared by Go, Erlang and C++20).
// local
[[nodiscard]] AlVal xar_cge_flush(auto s, auto seg, auto i, auto acc) {
  if (i > seg) {
    return al_cons(al_sub(s, seg, i), acc);
  } else {
    return acc;
  }
}

/// Build tab indentation strings in 4-tab chunks for Go nesting depths beyond the fast-path cache.
[[nodiscard]] AlVal xar_go_tabs_loop(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_bytes_concat(acc);
  } else if (n >= int64_t{4}) {
    return xar_go_tabs_loop(al_fx_sub(n, int64_t{4}), al_cons("\t\t\t\t", acc));
  } else {
    return xar_go_tabs_loop(al_fx_sub(n, int64_t{1}), al_cons("\t", acc));
  }
}

/// Return gofmt-style tab indentation for a Go nesting level, fast-pathing depths 0..6 and capping at 256 tabs.
[[nodiscard]] AlVal xar_go_indent(auto lvl) {
  const auto clvl = al_if((lvl > int64_t{256}), [&]() { return int64_t{256}; }, [&]() { return lvl; });
  const auto xar_case_k = clvl;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return "";
      }
      case int64_t{1}:
      {
        return "\t";
      }
      case int64_t{2}:
      {
        return "\t\t";
      }
      case int64_t{3}:
      {
        return "\t\t\t";
      }
      case int64_t{4}:
      {
        return "\t\t\t\t";
      }
      case int64_t{5}:
      {
        return "\t\t\t\t\t";
      }
      case int64_t{6}:
      {
        return "\t\t\t\t\t\t";
      }
      default: break;
    }
  }
  return xar_go_tabs_loop(clvl, nullptr);
}

/// Format a byte as a two-digit Go `\xNN` escape for ASCII control bytes or invalid UTF-8 sequences.
[[nodiscard]] AlVal xar_go_hex_byte(auto cc) {
  return al_cat("\\x", xar_hex_nibble((al_shr(cc, int64_t{4}) & int64_t{15})), xar_hex_nibble((cc & int64_t{15})));
}

[[maybe_unused]] static const int xar_init_7 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_esc_ascii,
      cc(),
      [&]() -> AlVal {
        const auto xar_case_k = cc;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{10}:
            {
              return "\\n";
            }
            case int64_t{13}:
            {
              return "\\r";
            }
            case int64_t{9}:
            {
              return "\\t";
            }
            case int64_t{34}:
            {
              return "\\\"";
            }
            case int64_t{92}:
            {
              return "\\\\";
            }
            default: break;
          }
        }
        return (xar_l_pick(xar_l_hex_byte, xar_l_oct_byte))(cc);
      }()
    )
  ));
  return 0;
}();

/// Go double-quoted string literal: valid UTF-8 passes verbatim, ASCII ctrl/quote/backslash
/// and any non-UTF-8 raw byte are escaped as \n/\r/\t/\"/\\/\xNN (100% lossless in Go).
[[nodiscard]] AlVal xar_go_escape_str_loop(auto s, auto i, auto n, auto seg, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_cons("\"", al_reverse(al_cons("\"", xar_cge_flush(s, seg, i, acc)))));
  } else {
    const auto cc = al_at(s, i);
    if (cc < int64_t{128}) {
      if ((cc == int64_t{34}) || (cc == int64_t{92}) || (cc < int64_t{32}) || (cc == int64_t{127})) {
        return xar_go_escape_str_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xar_go_esc_ascii(cc), xar_cge_flush(s, seg, i, acc))
        );
      } else {
        return xar_go_escape_str_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
      }
    } else {
      const auto k = xar_utf8_seq_len(s, i, n);
      if (k > int64_t{0}) {
        return xar_go_escape_str_loop(s, al_fx_add(i, k), n, seg, acc);
      } else {
        return xar_go_escape_str_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons(xar_go_hex_byte(cc), xar_cge_flush(s, seg, i, acc))
        );
      }
    }
  }
}

/// Wrap a byte string in a lossless Go double-quoted literal, preserving valid UTF-8 and escaping raw bytes.
[[nodiscard]] AlVal xar_go_escape_str(auto s) {
  return xar_go_escape_str_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// Ensure final Go source has zero raw NUL bytes and zero invalid UTF-8 bytes anywhere
/// (including comments/docblocks/annotations).
[[nodiscard]] AlVal xar_go_fix_utf8_loop(auto s, auto i, auto n, auto seg, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(al_if((n > seg), [&]() { return al_cons(al_sub(s, seg, n), acc); }, [&]() { return acc; })));
  } else {
    const auto cc = al_at(s, i);
    if (cc == int64_t{0}) {
      return xar_go_fix_utf8_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons("?", xar_cge_flush(s, seg, i, acc))
      );
    } else if (cc < int64_t{128}) {
      return xar_go_fix_utf8_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
    } else {
      const auto k = xar_utf8_seq_len(s, i, n);
      if (k > int64_t{0}) {
        return xar_go_fix_utf8_loop(s, al_fx_add(i, k), n, seg, acc);
      } else {
        return xar_go_fix_utf8_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          al_fx_add(i, int64_t{1}),
          al_cons("?", xar_cge_flush(s, seg, i, acc))
        );
      }
    }
  }
}

/// Replace NUL and invalid UTF-8 bytes in rendered Go output with `?` so `gofmt` accepts comments and annotations.
[[nodiscard]] AlVal xar_go_fix_utf8(auto s) {
  return xar_go_fix_utf8_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// Return the set of Go reserved keywords that mangled identifiers must avoid colliding with.
[[nodiscard]] AlMap xar_go_kw_map() {
  return xar_list_to_set(
    al_list(
      "break",
      "case",
      "chan",
      "const",
      "continue",
      "default",
      "defer",
      "else",
      "fallthrough",
      "for",
      "func",
      "go",
      "goto",
      "if",
      "import",
      "interface",
      "map",
      "package",
      "range",
      "return",
      "select",
      "struct",
      "switch",
      "type",
      "var"
    )
  );
}

/// List all `al*` runtime helper functions that the selective Go prelude can emit on demand.
[[nodiscard]] XarStrlist xar_go_helper_names() {
  return al_list(
    "alSym",
    "alTruthy",
    "alAnd",
    "alOr",
    "alEq",
    "alEqual",
    "alDiv",
    "alMod",
    "alWrap",
    "alShl",
    "alShr",
    "alAt",
    "alVecRef",
    "alVecGetOr",
    "alVecFromList",
    "alVecSum",
    "alLen",
    "alSub",
    "alInt",
    "alStr",
    "alCat",
    "alCons",
    "alHead",
    "alListHeadOr",
    "alTail",
    "alIsPair",
    "alIsVec",
    "alList",
    "alGet",
    "alMapGetOr",
    "alMapFold",
    "alPut",
    "alHas",
    "alDel",
    "alNarrow",
    "alSliceHeadOpt",
    "alApply",
    "alAssert",
    "alBigInt",
    "alNaN",
    "alInf",
    "alNegZero",
    "alCatchReturn",
    "alReturnVal",
    "alF64Fma",
    "alF32Fma",
    "alF64Floor",
    "alF64Ceil",
    "alF64Trunc",
    "alF16Widen",
    "alF16Narrow",
    "alFuture",
    "alForce",
    "alRecv",
    "alRecvTimeout",
    "alQuasiquote",
    "alUnquote",
    "alUnquoteSplice",
    "alValues"
  );
}

/// Return Go predeclared types, constants, builtins, and renderer helpers that user definitions must not shadow.
[[nodiscard]] XarStrset xar_go_internal_names() {
  return xar_list_to_set(
    xar_append_fast(
      al_list(
        "AlSym",
        "AlPid",
        "AlPair",
        "alMath",
        "any",
        "bool",
        "byte",
        "comparable",
        "complex64",
        "complex128",
        "error",
        "float32",
        "float64",
        "int",
        "int8",
        "int16",
        "int32",
        "int64",
        "rune",
        "string",
        "uint",
        "uint8",
        "uint16",
        "uint32",
        "uint64",
        "uintptr",
        "true",
        "false",
        "iota",
        "nil",
        "append",
        "cap",
        "clear",
        "close",
        "complex",
        "copy",
        "delete",
        "imag",
        "len",
        "make",
        "max",
        "min",
        "new",
        "panic",
        "print",
        "println",
        "real",
        "recover"
      ),
      xar_go_helper_names()
    )
  );
}

/// Map Lisp punctuation (`?`, `!`, `+`, `/`, etc.) to readable camelCase tokens for Go identifiers.
[[nodiscard]] AlVal xar_go_san_special(auto cc) {
  const auto xar_case_k = cc;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{63}:
      {
        return "P";
      }
      case int64_t{33}:
      {
        return "Bang";
      }
      case int64_t{35}:
      {
        return "Hash";
      }
      case int64_t{43}:
      {
        return "Plus";
      }
      case int64_t{42}:
      {
        return "Star";
      }
      case int64_t{47}:
      {
        return "Div";
      }
      case int64_t{60}:
      {
        return "Lt";
      }
      case int64_t{62}:
      {
        return "Gt";
      }
      case int64_t{61}:
      {
        return "Eq";
      }
      case int64_t{46}:
      {
        return "Dot";
      }
      case int64_t{58}:
      {
        return "_";
      }
      default: break;
    }
  }
  return "_";
}

/// Convert raw Alien symbol bytes into lowerCamelCase Go identifier chunks, translating `->` to `to`/`To`.
[[nodiscard]] AlVal xar_go_san_loop(auto s, auto i, auto n, auto cap_next, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cc = al_at(s, i);
    if ((cc == int64_t{45}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{62})) {
      const auto tok = (al_is_null(acc) ? "to" : "To");
      return xar_go_san_loop(s, al_fx_add(i, int64_t{2}), n, true, al_cons(tok, acc));
    } else if (cc == int64_t{45}) {
      return xar_go_san_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        (!al_is_null(acc)),
        al_if(al_is_null(acc), [&]() { return al_cons("_", acc); }, [&]() { return acc; })
      );
    } else if (al_truthy(xar_is_alnum_or_under(cc))) {
      const auto ch = al_if((al_truthy(cap_next) && (cc >= int64_t{97}) && (cc <= int64_t{122})), [&]() { return xar_cap_cc(cc); }, [&]() { return al_bytes_byte(cc); });
      return xar_go_san_loop(s, al_fx_add(i, int64_t{1}), n, nullptr, al_cons(ch, acc));
    } else {
      return xar_go_san_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        al_cons(xar_go_san_special(cc), acc)
      );
    }
  }
}

[[maybe_unused]] static const int xar_init_17 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_all_under_p,
      s(i, n),
      [&]() -> AlVal {
        if (i >= n) {
          return true;
        } else if (al_at(s, i) == int64_t{95}) {
          return xar_l_all_under_p(s, al_fx_add(i, int64_t{1}), n);
        } else {
          return nullptr;
        }
      }()
    )
  ));
  return 0;
}();

/// Ensure a Go identifier is non-empty, not underscore-only, does not start with a digit, and appends `_` on keyword collisions.
[[nodiscard]] AlVal xar_go_fix_head(auto s, auto kw) {
  const auto s1 = al_if(((al_len(s) == int64_t{0}) || al_truthy(xar_go_all_under_p(s, int64_t{0}, al_len(s)))), [&]() { return "v_"; }, [&]() { return s; });
  const auto c0 = al_at_c<0>(s1);
  const auto s2 = al_if(((c0 >= int64_t{48}) && (c0 <= int64_t{57})), [&]() { return al_cat("_", s1); }, [&]() { return s1; });
  if (al_has(kw, s2)) {
    return al_cat(s2, "_");
  } else {
    return s2;
  }
}

[[maybe_unused]] static const int xar_init_19 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_fmt_mod_segs,
      segs(kw, acc),
      [&]() -> AlVal {
        if (al_is_null(segs)) {
          return al_reverse(acc);
        } else {
          return xar_l_fmt_mod_segs(
            al_tail(segs),
            kw,
            al_cons(xar_l_sanitize_ident(al_head(segs), kw), acc)
          );
        }
      }()
    )
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_20 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_fmt_mod_path,
      modraw(kw),
      [&]() -> AlVal {
        const auto segs = xar_split_dot_loop(modraw, int64_t{0}, al_len(modraw), int64_t{0}, nullptr);
        const auto fsegs = xar_l_fmt_mod_segs(segs, kw, nullptr);
        return al_string_join(fsegs, xar_l_pick(".", "::"));
      }()
    )
  ));
  return 0;
}();

/// Compute the base lowerCamelCase Go identifier for a raw symbol, preserving qualified `mod/member` paths when valid.
[[nodiscard]] AlVal xar_go_sanitize_ident_base(auto raw, auto kw) {
  if (al_equal(raw, "_")) {
    return "_";
  } else {
    const auto n = al_len(raw);
    const auto sl = [&]() -> AlVal {
      if (al_equal(raw, "/") ||
        al_equal(raw, "fx/") ||
        al_equal(raw, "f64/") ||
        (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0})) {
        return int64_t{-1};
      } else {
        return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1});
      }
    }();
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw))) {
      const auto pfx = al_sub(raw, int64_t{0}, sl);
      const auto mem = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      return al_cat(xar_go_fmt_mod_path(pfx, kw), ".", xar_go_sanitize_ident(mem, kw));
    } else {
      return xar_go_fix_head(xar_go_san_loop(raw, int64_t{0}, n, nullptr, nullptr), kw);
    }
  }
}

[[maybe_unused]] static const int xar_init_22 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_sanitize_ident,
      raw(kw),
      [&]() -> AlVal {
        if (al_equal(raw, "_")) {
          return "_";
        } else {
          const auto sc = al_get(kw, al_sym("scache"));
          const auto hit = al_if(al_is_null(sc), [&]() { return nullptr; }, [&]() { return al_get(sc, raw); });
          if (!al_is_null(hit)) {
            return hit;
          } else {
            const auto mg = al_get(kw, al_cat("mg: ", raw));
            if (!al_is_null(mg)) {
              return mg;
            } else {
              return xar_l_sanitize_ident_base(raw, kw);
            }
          }
        }
      }()
    ),
    def(
      xar_l_pascal_ident,
      raw(kw),
      [&]() -> AlVal {
        const auto base = xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr);
        return xar_l_fix_head(base, kw);
      }()
    )
  ));
  return 0;
}();

/// Uppercase an ASCII leading lowercase letter so Go struct fields are exported.
[[nodiscard]] AlVal xar_go_ucfirst(auto s) {
  if (al_len(s) == int64_t{0}) {
    return "_";
  } else {
    const auto c0 = al_at_c<0>(s);
    if ((c0 >= int64_t{97}) && (c0 <= int64_t{122})) {
      return al_cat(al_bytes_byte(al_fx_sub(c0, int64_t{32})), al_sub(s, int64_t{1}, al_len(s)));
    } else {
      return s;
    }
  }
}

/// Format an Alien struct or ADT variant field name as an exported PascalCase Go field identifier.
[[nodiscard]] AlVal xar_go_field_name(auto raw, auto kw) {
  const auto base = xar_go_sanitize_ident(raw, kw);
  if (al_equal(base, "_")) {
    return "_";
  } else {
    return xar_go_fix_head(xar_go_ucfirst(base), kw);
  }
}

[[maybe_unused]] static const int xar_init_25 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_mangle_bases_and_map,
      names(kw, bases, bmap),
      [&]() -> AlVal {
        if (al_is_null(names)) {
          return al_values(bases, bmap);
        } else {
          const auto raw = al_head(names);
          const auto b = xar_l_sanitize_ident_base(raw, kw);
          return xar_l_mangle_bases_and_map(
            al_tail(names),
            kw,
            al_put(bases, b, true),
            al_put(bmap, raw, b)
          );
        }
      }()
    ),
    def(
      xar_l_mangle_assign2,
      names(kw, bases, bmap, taken, ov, scache, udefs),
      [&]() -> AlVal {
        if (al_is_null(names)) {
          return al_values(taken, ov, scache);
        } else {
          const auto raw = al_head(names);
          const auto b = al_get(bmap, raw);
          const auto owner_ok = (al_equal(al_get(taken, b), al_sym("internal")) && al_is_null(al_get(udefs, raw)));
          const auto cacheable = (al_bytes_find_byte(raw, int64_t{0}, int64_t{47}) < int64_t{0});
          if (al_equal(raw, "_") || (!(al_has(taken, b))) || al_truthy(owner_ok)) {
            return xar_l_mangle_assign2(
              al_tail(names),
              kw,
              bases,
              bmap,
              al_put(taken, b, raw),
              ov,
              al_if(al_truthy(cacheable), [&]() { return al_put(scache, raw, b); }, [&]() { return scache; }),
              udefs
            );
          } else {
            const auto cand = xar_mangle_fresh(b, int64_t{2}, taken, bases);
            return xar_l_mangle_assign2(
              al_tail(names),
              kw,
              bases,
              bmap,
              al_put(taken, cand, raw),
              al_put(ov, al_cat("mg: ", raw), cand),
              al_if(al_truthy(cacheable), [&]() { return al_put(scache, raw, cand); }, [&]() { return scache; }),
              udefs
            );
          }
        }
      }()
    )
  ));
  return 0;
}();

/// Build the per-program Go keyword, `scache`, and injective mangling map preventing symbol, builtin, and helper collisions.
[[nodiscard]] AlVal xar_go_build_mangle(auto forms, auto stbl) {
  const auto kw00 = al_put(xar_go_kw_map(), "qm-on", true);
  const auto kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, AlMap{})));
  const auto names = xar_collect_syms(forms, nullptr, AlMap{}, nullptr);
  const auto udefs = xar_user_defs_loop(forms, AlMap{});
  const auto inames = xar_go_internal_names();
  const auto res0 = al_put(xar_list_to_set(xar_go_helper_names()), "_", true);
  const auto taken0 = xar_mark_internal(al_map_keys(inames), res0);
  const auto kw1 = xar_mangle_marks_pfx(al_map_keys(inames), "int: ", kw0);
  const auto [bases, bmap] = xar_go_mangle_bases_and_map(names, kw0, AlMap{}, AlMap{});
  const auto [taken, ov, scache] = xar_go_mangle_assign2(names, kw0, bases, bmap, taken0, AlMap{}, AlMap{}, udefs);
  return al_put(xar_mangle_marks(al_map_keys(taken), xar_merge_map(kw1, ov)), al_sym("scache"), scache);
}

[[maybe_unused]] static const int xar_init_27 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_stbl_kw,
      stbl(),
      [&]() -> AlVal {
        const auto k = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, xar_l_pick("__kw_go", "__kw_cpp")); });
        if (al_is_null(k)) {
          return xar_l_kw_map();
        } else {
          return k;
        }
      }()
    )
  ));
  return 0;
}();

/// Detect when a file consists of a single top-level `(module ...)` form so its name can drive the Go `package` clause.
[[nodiscard]] AlVal xar_go_detect_sole_mod(auto forms) {
  if (al_is_pair(forms) &&
    al_is_null(al_tail(forms)) &&
    al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_str(al_head(al_head(forms))), "module") &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_sym(al_head(al_tail(al_head(forms))))) {
    return al_string_downcase(al_str(al_head(al_tail(al_head(forms)))));
  } else {
    return nullptr;
  }
}

/// Return the final segment of a dot-split module name list.
[[nodiscard]] AlVal xar_go_last_dot_seg(auto segs) {
  if (al_is_null(al_tail(segs))) {
    return al_head(segs);
  } else {
    return xar_go_last_dot_seg(al_tail(segs));
  }
}

/// Filter a module segment down to lowercase ASCII letters, digits, and underscores for a valid Go package name.
[[nodiscard]] AlVal xar_go_pkg_clean_loop(auto s, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cc = al_at(s, i);
    if ((cc >= int64_t{97}) && (cc <= int64_t{122})) {
      return xar_go_pkg_clean_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_bytes_byte(cc), acc));
    } else if ((cc >= int64_t{65}) && (cc <= int64_t{90})) {
      return xar_go_pkg_clean_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_cons(al_bytes_byte(al_fx_add(cc, int64_t{32})), acc)
      );
    } else if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
      return xar_go_pkg_clean_loop(s, al_fx_add(i, int64_t{1}), n, al_cons(al_bytes_byte(cc), acc));
    } else if ((cc == int64_t{95}) || (cc == int64_t{45})) {
      return xar_go_pkg_clean_loop(s, al_fx_add(i, int64_t{1}), n, al_cons("_", acc));
    } else {
      return xar_go_pkg_clean_loop(s, al_fx_add(i, int64_t{1}), n, acc);
    }
  }
}

/// Derive a valid Go `package` identifier from a sole top-level module, defaulting to `alien` when absent or invalid.
[[nodiscard]] AlVal xar_go_pkg_name(auto sole_mod, auto kw) {
  if (al_is_null(sole_mod)) {
    return "alien";
  } else {
    const auto segs = xar_split_dot_loop(sole_mod, int64_t{0}, al_len(sole_mod), int64_t{0}, nullptr);
    const auto last = xar_go_last_dot_seg(segs);
    const auto clean = xar_go_pkg_clean_loop(last, int64_t{0}, al_len(last), nullptr);
    if ((al_len(clean) == int64_t{0}) ||
      al_equal(clean, "_") ||
      ((al_at_c<0>(clean) >= int64_t{48}) && (al_at_c<0>(clean) <= int64_t{57})) ||
      al_has(kw, clean)) {
      return "alien";
    } else {
      return clean;
    }
  }
}

/// Check whether a module name is the file's sole top-level module so its declarations omit redundant prefixes.
[[nodiscard]] AlVal xar_go_sole_mod_p(auto mlow, auto stbl) {
  return ((!al_is_null(mlow)) &&
    (!al_is_null(stbl)) &&
    al_equal(mlow, al_get(stbl, "__go_sole_mod")));
}

/// Join sanitized dot-separated module segments with `_` for flattened multi-module Go function prefixes.
[[nodiscard]] AlVal xar_go_mod_flat_segs(auto segs, auto kw, auto acc) {
  if (al_is_null(segs)) {
    return al_string_join(al_reverse(acc), "_");
  } else {
    return xar_go_mod_flat_segs(
      al_tail(segs),
      kw,
      al_cons(xar_go_sanitize_ident(al_head(segs), kw), acc)
    );
  }
}

/// Compute the flattened lowercase module prefix placed before `__` for Go functions outside a sole module.
[[nodiscard]] AlVal xar_go_mod_flat_pfx(auto mlow, auto kw) {
  return xar_go_mod_flat_segs(
    xar_split_dot_loop(mlow, int64_t{0}, al_len(mlow), int64_t{0}, nullptr),
    kw,
    nullptr
  );
}

/// Concatenate PascalCase segments of a module path for flattened Go type prefixes.
[[nodiscard]] AlVal xar_go_mod_pascal_segs(auto segs, auto kw, auto acc) {
  if (al_is_null(segs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_go_mod_pascal_segs(
      al_tail(segs),
      kw,
      al_cons(xar_go_pascal_ident(al_head(segs), kw), acc)
    );
  }
}

/// Compute the flattened PascalCase module prefix placed before `__` for Go structs and ADTs outside a sole module.
[[nodiscard]] AlVal xar_go_mod_pascal_pfx(auto mlow, auto kw) {
  return xar_go_mod_pascal_segs(
    xar_split_dot_loop(mlow, int64_t{0}, al_len(mlow), int64_t{0}, nullptr),
    kw,
    nullptr
  );
}

[[maybe_unused]] static const int xar_init_37 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_env_empty,
      stbl(),
      std::vector<AlVal>{AlMap{}, AlMap{}, xar_l_stbl_kw(stbl), nullptr, AlMap{}, AlMap{}}
    )
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_38 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_env_alloc,
      raw_sym(env),
      [&]() -> AlVal {
        const auto raw = al_if(al_is_sym(raw_sym), [&]() { return al_str(raw_sym); }, [&]() { return xar_l_pick("_v", "v_"); });
        const auto kw = xar_env_kw(env);
        const auto base = xar_l_sanitize_ident(raw, kw);
        const auto rmap = xar_env_rmap(env);
        const auto used = xar_env_used(env);
        const auto need_fresh = (al_has(used, base) || al_has(kw, al_cat("int: ", base)));
        const auto chosen = al_if(al_truthy(need_fresh), [&]() { return xar_env_fresh_loop(base, int64_t{2}, used, kw); }, [&]() { return base; });
        const auto nrmap = al_put(rmap, raw, chosen);
        const auto nused = al_put(used, chosen, true);
        return al_values(chosen, std::vector<AlVal>{
          nrmap,
          nused,
          kw,
          xar_env_curmod(env),
          xar_env_aliases(env),
          xar_env_unqual(env),
        });
      }()
    )
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_39 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_env_alloc_wild,
      raw_sym(env),
      [&]() -> AlVal {
        const auto raw = al_if(al_is_sym(raw_sym), [&]() { return al_str(raw_sym); }, [&]() { return "_"; });
        if (al_equal(raw, "_")) {
          return al_values("_", env);
        } else {
          return xar_l_env_alloc(raw_sym, env);
        }
      }()
    )
  ));
  return 0;
}();

/// Resolve a type or ADT variant name to its Go PascalCase identifier, applying module prefixes and scanned source casing.
[[nodiscard]] AlVal xar_go_lookup_pascal(auto raw, auto env, auto stbl, auto kw) {
  const auto [tmod, mem] = xar_resolve_mod_sym(raw, true, env, stbl);
  if (!al_is_null(tmod)) {
    const auto qlow = al_cat(tmod, "/", al_string_downcase(mem));
    const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", qlow)); });
    const auto mbase = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(mem, int64_t{0}, al_len(mem), true, nullptr); }, [&]() { return hit; });
    if (al_truthy(xar_go_sole_mod_p(tmod, stbl))) {
      return xar_go_fix_head(mbase, kw);
    } else {
      return xar_go_fix_head(al_cat(xar_go_mod_pascal_pfx(tmod, kw), "__", mbase), kw);
    }
  } else {
    const auto n = al_len(raw);
    const auto sl = al_if((al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/")), [&]() { return int64_t{-1}; }, [&]() { return xar_last_slash_loop(raw, int64_t{0}, n, int64_t{-1}); });
    if ((sl > int64_t{0}) &&
      (al_fx_add(sl, int64_t{1}) < n) &&
      al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, int64_t{0}, sl), kw)) &&
      (!(al_truthy(xar_top_type_p(raw, stbl))))) {
      const auto pfx = al_sub(raw, int64_t{0}, sl);
      const auto mem_2 = al_sub(raw, al_fx_add(sl, int64_t{1}), n);
      const auto low = al_string_downcase(raw);
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", low)); });
      const auto mbase = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(mem_2, int64_t{0}, al_len(mem_2), true, nullptr); }, [&]() { return hit; });
      return al_cat(xar_go_fmt_mod_path(pfx, kw), ".", xar_go_fix_head(mbase, kw));
    } else {
      const auto low = al_string_downcase(raw);
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", low)); });
      const auto base = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr); }, [&]() { return hit; });
      return xar_go_fix_head(base, kw);
    }
  }
}

/// Resolve a symbol reference in Go by checking local bindings, module-qualified targets, and injective mangling in order.
[[nodiscard]] AlVal xar_go_env_lookup(auto raw, auto env, auto stbl) {
  const auto hit = al_get(xar_env_rmap(env), raw);
  if (al_truthy(hit)) {
    return hit;
  } else {
    const auto kw = xar_env_kw(env);
    const auto [tmod, mem] = xar_resolve_mod_sym(raw, nullptr, env, stbl);
    if (!al_is_null(tmod)) {
      if (al_truthy(xar_go_sole_mod_p(tmod, stbl))) {
        return xar_go_sanitize_ident(mem, kw);
      } else {
        return xar_go_fix_head(
          al_cat(xar_go_mod_flat_pfx(tmod, kw), "__", xar_go_sanitize_ident(mem, kw)),
          kw
        );
      }
    } else {
      return xar_go_sanitize_ident(raw, kw);
    }
  }
}

[[maybe_unused]] static const int xar_init_42 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_add_used_idents,
      ks(kw, used),
      [&]() -> AlVal {
        if (al_is_null(ks)) {
          return used;
        } else {
          return xar_l_add_used_idents(
            al_tail(ks),
            kw,
            al_put(used, xar_l_sanitize_ident(al_head(ks), kw), true)
          );
        }
      }()
    ),
    def(
      xar_l_env_apply_import,
      env(f, stbl),
      [&]() -> AlVal {
        if (!(al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f))))) {
          return env;
        } else {
          const auto tm = al_string_downcase(al_str(al_head(al_tail(f))));
          const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
          const auto apfx = al_if(al_truthy(has_al), [&]() { return al_string_downcase(al_str(alias)); }, [&]() { return tm; });
          const auto al0 = xar_env_aliases(env);
          const auto al1 = al_put(al_if(al_is_null(al0), [&]() { return AlMap{}; }, [&]() { return al0; }), apfx, tm);
          const auto uq0 = [&]() -> AlVal {
            const auto m = xar_env_unqual(env);
            if (al_is_null(m)) {
              return AlMap{};
            } else {
              return m;
            }
          }();
          const auto uq1 = [&]() -> AlVal {
            if (al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))) {
              return xar_env_add_only(uq0, tm, onlys);
            } else if (al_truthy(has_al)) {
              return uq0;
            } else {
              const auto exp_all = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exp_all_", tm)); });
              const auto exps = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exps_", tm)); });
              if ((!al_truthy(exp_all)) && (!al_is_null(exps))) {
                return xar_env_add_keys(uq0, tm, al_map_keys(exps));
              } else {
                const auto defs = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_defs_", tm)); });
                if (al_is_null(defs)) {
                  return uq0;
                } else {
                  return xar_env_add_keys(uq0, tm, al_map_keys(defs));
                }
              }
            }
          }();
          const auto kw = xar_env_kw(env);
          const auto u1 = xar_l_add_used_idents(al_map_keys(uq1), kw, xar_env_used(env));
          const auto u2 = al_put(u1, xar_l_sanitize_ident(apfx, kw), true);
          return xar_env_with_mod(xar_env_with_used(env, u2), xar_env_curmod(env), al1, uq1);
        }
      }()
    )
  ));
  return 0;
}();

/// Record flattened Go function names inside a `(module ...)` body as used identifiers so locals never shadow them.
[[nodiscard]] AlVal xar_go_collect_mod_flat_defs(auto forms, auto kw, auto mlow, auto stbl, auto used) {
  if (al_is_null(forms)) {
    return used;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (xar_proper_list_len(f) >= int64_t{3}) &&
      (((al_eq(al_head(f), al_sym("defun")) ||
            al_eq(al_head(f), al_sym("defun-local")) ||
            al_eq(al_head(f), al_sym("def")) ||
            al_eq(al_head(f), al_sym("def-"))) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_eq(al_head(f), al_sym("defmacro")) && al_is_sym(al_head(al_tail(f)))))) {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      const auto base_fn = xar_go_sanitize_ident(fraw, kw);
      const auto flat_fn = al_if(al_truthy(xar_go_sole_mod_p(mlow, stbl)), [&]() { return base_fn; }, [&]() { return xar_go_fix_head(al_cat(xar_go_mod_flat_pfx(mlow, kw), "__", base_fn), kw); });
      return xar_go_collect_mod_flat_defs(rem, kw, mlow, stbl, al_put(used, flat_fn, true));
    } else {
      return xar_go_collect_mod_flat_defs(rem, kw, mlow, stbl, used);
    }
  }
}

/// Pre-register top-level and nested module function names in the Go used-identifier set before rendering bodies.
[[nodiscard]] AlVal xar_go_collect_top_defs(auto forms, auto kw, auto curmod, auto stbl, auto used) {
  if (al_is_null(forms)) {
    return used;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_go_collect_top_defs(rem, kw, curmod, stbl, used);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if ((flen >= int64_t{3}) &&
        (((al_equal(hn, "defun") ||
              al_equal(hn, "defun-local") ||
              al_equal(hn, "def") ||
              al_equal(hn, "def-")) &&
            al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
          (al_equal(hn, "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto base_fn = xar_go_sanitize_ident(fraw, kw);
        const auto u1 = al_put(used, base_fn, true);
        const auto u2 = al_if(((!al_is_null(curmod)) && (!(al_truthy(xar_go_sole_mod_p(curmod, stbl))))), [&]() { return al_put(u1, xar_go_fix_head(al_cat(xar_go_mod_flat_pfx(curmod, kw), "__", base_fn), kw), true); }, [&]() { return u1; });
        return xar_go_collect_top_defs(rem, kw, curmod, stbl, u2);
      } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto mlow = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto u1 = xar_go_collect_mod_flat_defs(al_tail(al_tail(f)), kw, mlow, stbl, used);
        return xar_go_collect_top_defs(rem, kw, curmod, stbl, u1);
      } else {
        return xar_go_collect_top_defs(rem, kw, curmod, stbl, used);
      }
    }
  }
}

/// Populate the Go lexical rename map with top-level function and macro bindings for calls within the current scope.
[[nodiscard]] AlVal xar_go_seed_def_names(auto forms, auto rmap, auto kw, auto curmod, auto stbl) {
  if (al_is_null(forms)) {
    return rmap;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (xar_proper_list_len(f) >= int64_t{3}) &&
      (((al_eq(al_head(f), al_sym("def")) ||
            al_eq(al_head(f), al_sym("defun")) ||
            al_eq(al_head(f), al_sym("def-")) ||
            al_eq(al_head(f), al_sym("defun-local"))) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_eq(al_head(f), al_sym("defmacro")) && al_is_sym(al_head(al_tail(f)))))) {
      const auto [_fsym, raw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      const auto base = xar_go_sanitize_ident(raw, kw);
      const auto nm = al_if(((!al_is_null(curmod)) && (!(al_truthy(xar_go_sole_mod_p(curmod, stbl))))), [&]() { return xar_go_fix_head(al_cat(xar_go_mod_flat_pfx(curmod, kw), "__", base), kw); }, [&]() { return base; });
      return xar_go_seed_def_names(al_tail(forms), al_put(rmap, raw, nm), kw, curmod, stbl);
    } else {
      return xar_go_seed_def_names(al_tail(forms), rmap, kw, curmod, stbl);
    }
  }
}

/// Seed a Go scope environment with top-level definition names and used-identifier reservations before rendering.
[[nodiscard]] AlVal xar_go_env_seed_top_defs(auto forms0, auto env, auto stbl) {
  const auto forms = xar_expand_impl_forms_in(forms0, env, stbl, nullptr);
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto u1 = xar_go_collect_top_defs(forms, kw, cm, stbl, xar_env_used(env));
  const auto rm = xar_go_seed_def_names(forms, xar_env_rmap(env), kw, cm, stbl);
  return std::vector<AlVal>{rm, u1, kw, cm, xar_env_aliases(env), xar_env_unqual(env)};
}

[[maybe_unused]] static const int xar_init_47 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_type_list,
      tys(kw, env, stbl, tpset, acc),
      [&]() -> AlVal {
        if (!al_is_pair(tys)) {
          return al_reverse(acc);
        } else {
          return xar_l_render_type_list(
            al_tail(tys),
            kw,
            env,
            stbl,
            tpset,
            al_cons(xar_l_render_type_tp(al_head(tys), kw, env, stbl, tpset), acc)
          );
        }
      }()
    )
  ));
  return 0;
}();

/// Translate an Alien gradual type (primitives, slices, maps, pairs, closed unions, typed actor
/// handles, funcs, generic ADTs) into Go type syntax.
[[nodiscard]] AlVal xar_go_render_type_tp(auto ty0, auto kw, auto env, auto stbl, auto tpset) {
  const auto ty = xar_canon_or_nil_ty(ty0);
  const auto eff_tp = xar_eff_tpset(tpset, stbl);
  if (al_truthy(xar_t12_sym_lit_p(ty))) {
    return xar_t12_sym_union_alsym(al_list(xar_t12_sym_lit_name(ty)));
  } else if (al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
    return xar_t12_refine_decorate(
      xar_go_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset),
      xar_t12_refine_note(ty),
      "go"
    );
  } else if (al_truthy(xar_t15_record_p(ty))) {
    return xar_t15_render_record(ty, "go", kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t18b_dyn_type_p(ty))) {
    return xar_t18b_render_dyn_type(ty, "go", kw, env, stbl, eff_tp);
  } else if (al_truthy(xar_t15_projection_trait(ty, stbl))) {
    return xar_t15_go_proj_type(ty, kw, env, stbl, eff_tp);
  } else if (al_is_sym(ty)) {
    const auto [isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    const auto raw_sym = al_if(al_truthy(isb), [&]() { return al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))); }, [&]() { return al_str(ty); });
    if ((!al_is_null(eff_tp)) && al_has(eff_tp, nm)) {
      const auto hit = al_get(eff_tp, nm);
      if (al_is_str(hit)) {
        return hit;
      } else {
        return xar_go_pascal_ident(nm, kw);
      }
    } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return "int64";
    } else if (al_equal(nm, "int")) {
      return xar_t11_int_name(stbl, "go");
    } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return "any";
    } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
      return "float64";
    } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
      return "bool";
    } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
      return "string";
    } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return "AlSym";
    } else if (al_equal(nm, "f64-vec")) {
      return "[]float64";
    } else if (al_equal(nm, "i64-vec")) {
      return "[]int64";
    } else if (al_equal(nm, "f32-vec")) {
      return "[]float32";
    } else if (al_equal(nm, "i32-vec")) {
      return "[]int32";
    } else if (al_equal(nm, "u8-vec")) {
      return "[]uint8";
    } else if (al_equal(nm, "pid")) {
      return "AlPid[any]";
    } else if (al_equal(nm, "any") || al_equal(nm, "val") || al_equal(nm, "t")) {
      return "any";
    } else if (al_equal(nm, "list") ||
      al_equal(nm, "vec") ||
      al_equal(nm, "vector") ||
      al_equal(nm, "pvec")) {
      return "[]any";
    } else if (al_equal(nm, "map")) {
      return "map[any]any";
    } else if (al_equal(nm, "pair")) {
      return "AlPair";
    } else if (al_equal(nm, "tuple")) {
      return "[]any";
    } else if (al_equal(nm, "future")) {
      return "any";
    } else {
      return xar_go_lookup_pascal(raw_sym, env, stbl, kw);
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto args = xar_strip_eff_type_args(al_tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
    if (al_equal(hn, "?")) {
      const auto inner = al_if(al_is_pair(args), [&]() { return xar_go_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "any"; });
      if (al_equal(inner, "any") ||
        ((al_len(inner) >= int64_t{4}) && al_equal(al_sub(inner, int64_t{0}, int64_t{4}), "any ")) ||
        ((al_len(inner) > int64_t{0}) && (al_at_c<0>(inner) == int64_t{42}))) {
        return inner;
      } else {
        return al_cat("*", inner);
      }
    } else if (al_equal(hn, "tuple")) {
      return "[]any";
    } else if (al_equal(hn, "future")) {
      return "any";
    } else if (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec")) {
      const auto elem = al_if(al_is_pair(args), [&]() { return xar_go_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "any"; });
      const auto vlen = al_if(al_equal(hn, "list"), [&]() { return int64_t{-1}; }, [&]() { return xar_vec_tail_len(args); });
      const auto slen = xar_t12_len_ident(
        al_if(al_equal(hn, "list"), [&]() { return ""; }, [&]() { return xar_t12_vec_tail_len_sym(args, stbl, eff_tp); }),
        kw
      );
      if (al_len(slen) > int64_t{0}) {
        return al_cat("[]", elem, xar_t12_len_cmt_s(slen));
      } else if (vlen < int64_t{0}) {
        return al_cat("[]", elem);
      } else if (al_truthy(xar_str_contains_p(elem, "/* len="))) {
        return al_cat("[]", xar_len_cmt(vlen), " ", elem);
      } else {
        return al_cat("[]", elem, xar_len_cmt(vlen));
      }
    } else if (al_truthy(xar_prim_vec_head_p(hn))) {
      const auto vlen = xar_prim_vec_len(args);
      const auto slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw);
      if (al_len(slen) > int64_t{0}) {
        return al_cat("[]", xar_go_prim_vec_elem(hn), xar_t12_len_cmt_s(slen));
      } else if (vlen < int64_t{0}) {
        return xar_go_render_type_tp(al_head(ty), kw, env, stbl, tpset);
      } else {
        return al_cat("[]", xar_go_prim_vec_elem(hn), xar_len_cmt(vlen));
      }
    } else if (al_equal(hn, "map")) {
      const auto kt = al_if(al_is_pair(args), [&]() { return xar_go_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "any"; });
      const auto vt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_go_render_type_tp(al_head(al_tail(args)), kw, env, stbl, tpset); }, [&]() { return "any"; });
      return al_cat("map[", kt, "]", vt);
    } else if (al_equal(hn, "pair")) {
      const auto at = al_if(al_is_pair(args), [&]() { return xar_go_render_type_tp(al_head(args), kw, env, stbl, tpset); }, [&]() { return "any"; });
      const auto bt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_go_render_type_tp(al_head(al_tail(args)), kw, env, stbl, tpset); }, [&]() { return "any"; });
      return al_cat("struct{ Head ", at, "; Tail ", bt, " }");
    } else if (al_equal(hn, "values")) {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        return xar_go_render_type_tp(al_head(args), kw, env, stbl, tpset);
      } else {
        return "[]any";
      }
    } else if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      const auto ps = al_if((al_is_pair(args) && al_truthy(xar_proper_list_p(al_head(args)))), [&]() { return xar_go_render_type_list(al_head(args), kw, env, stbl, tpset, nullptr); }, [&]() { return nullptr; });
      const auto rt = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xar_go_render_ret_type_tp(al_head(al_tail(args)), kw, env, stbl, tpset); }, [&]() { return "any"; });
      if (al_len(rt) == int64_t{0}) {
        return al_cat("func(", al_string_join(ps, ", "), ")");
      } else {
        return al_cat("func(", al_string_join(ps, ", "), ") ", rt);
      }
    } else if (al_equal(hn, "struct")) {
      if (al_is_pair(args) && al_is_null(al_tail(args))) {
        return xar_go_render_type_tp(al_head(args), kw, env, stbl, tpset);
      } else {
        return "any";
      }
    } else if (al_equal(hn, "or")) {
      const auto sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
      if (!al_is_null(sn)) {
        return xar_t12_sym_union_alsym(sn);
      } else {
        const auto ts = xar_dedup_strs(
          xar_strip_blk_cmts_list(
            xar_go_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, nullptr),
            nullptr
          )
        );
        if (al_is_null(ts)) {
          return "any";
        } else if (al_is_null(al_tail(ts))) {
          return al_head(ts);
        } else {
          return al_cat("any /* ", al_string_join(ts, " | "), " */");
        }
      }
    } else if (al_equal(hn, "pid")) {
      if (al_is_pair(args)) {
        return al_cat("AlPid[", xar_go_render_type_tp(al_head(args), kw, env, stbl, tpset), "]");
      } else {
        return "AlPid[any]";
      }
    } else {
      const auto cname = xar_go_lookup_pascal(al_str(al_head(ty)), env, stbl, kw);
      const auto ts = xar_go_render_type_list(args, kw, env, stbl, eff_tp, nullptr);
      if (al_is_null(ts)) {
        return cname;
      } else {
        return al_cat(cname, "[", al_string_join(ts, ", "), "]");
      }
    }
  } else {
    return "any";
  }
}

[[maybe_unused]] static const int xar_init_49 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_type,
      ty(kw, env, stbl),
      xar_l_render_type_tp(ty, kw, env, stbl, nullptr)
    )
  ));
  return 0;
}();

/// Format a Go function return type, mapping `(values ...)` annotations to native Go multi-return tuple syntax.
[[nodiscard]] AlVal xar_go_render_ret_type_tp(auto ty, auto kw, auto env, auto stbl, auto tpset) {
  if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "values")) {
    const auto ts = xar_go_render_type_list(al_tail(ty), kw, env, stbl, tpset, nullptr);
    const auto n = xar_proper_list_len(ts);
    if (n == int64_t{0}) {
      return "any";
    } else if (n == int64_t{1}) {
      return al_head(ts);
    } else {
      return al_cat("(", al_string_join(ts, ", "), ")");
    }
  } else {
    return xar_go_render_type_tp(ty, kw, env, stbl, tpset);
  }
}

[[maybe_unused]] static const int xar_init_51 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_ret_type,
      ty(kw, env, stbl),
      xar_l_render_ret_type_tp(ty, kw, env, stbl, nullptr)
    ),
    def(
      xar_l_multi_ret_ty_p,
      ty(),
      (al_is_pair(ty) &&
        al_is_sym(al_head(ty)) &&
        al_equal(al_string_downcase(al_str(al_head(ty))), "values") &&
        (xar_proper_list_len(al_tail(ty)) >= int64_t{2}))
    )
  ));
  return 0;
}();

/// Build a parenthesized Go multi-return tuple type of `any` slots for unannotated multi-value functions.
[[nodiscard]] AlVal xar_go_any_tuple(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_cat("(", al_string_join(acc, ", "), ")");
  } else {
    return xar_go_any_tuple(al_fx_sub(n, int64_t{1}), al_cons("any", acc));
  }
}

/// Detect tail (values e1 e2 ...) arity for unannotated functions so Go emits multi-return.
[[nodiscard]] AlVal xar_go_expr_values_arity(auto e) {
  if (!(al_is_pair(e) && al_is_sym(al_head(e)))) {
    return int64_t{0};
  } else {
    const auto hn = al_str(al_head(e));
    const auto args = al_tail(e);
    if (al_equal(hn, "values")) {
      const auto k = xar_proper_list_len(args);
      if (k >= int64_t{2}) {
        return k;
      } else {
        return int64_t{0};
      }
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xar_go_body_values_arity(al_tail(args));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))) {
        return xar_go_body_values_arity(al_tail(al_tail(args)));
      } else {
        return int64_t{0};
      }
    } else if (al_equal(hn, "progn") || al_equal(hn, "with-arena")) {
      return xar_go_body_values_arity(args);
    } else if (al_equal(hn, "if") && (xar_proper_list_len(args) >= int64_t{2})) {
      const auto a1 = xar_go_expr_values_arity(al_head(al_tail(args)));
      if (a1 >= int64_t{2}) {
        return a1;
      } else if (al_is_pair(al_tail(al_tail(args)))) {
        return xar_go_expr_values_arity(al_head(al_tail(al_tail(args))));
      } else {
        return int64_t{0};
      }
    } else {
      return int64_t{0};
    }
  }
}

[[maybe_unused]] static const int xar_init_54 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_body_values_arity,
      body(),
      [&]() -> AlVal {
        if (!al_is_pair(body)) {
          return int64_t{0};
        } else if (!al_is_pair(al_tail(body))) {
          return xar_l_expr_values_arity(al_head(body));
        } else {
          return xar_l_body_values_arity(al_tail(body));
        }
      }()
    )
  ));
  return 0;
}();

/// Render an integer literal for Go, wrapping values outside signed 64-bit range in `alBigInt("...")`.
[[nodiscard]] AlVal xar_go_int_lit(auto q) {
  if ((q > int64_t{9223372036854775807LL}) || (q < int64_t{-9223372036854775807LL-1})) {
    return al_cat("alBigInt(\"", al_str(q), "\")");
  } else {
    return al_str(q);
  }
}

[[maybe_unused]] static const int xar_init_56 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_f64_lit,
      x(),
      [&]() -> AlVal {
        const auto t0 = al_str(x);
        if (!(x == x)) {
          return xar_l_pick("alNaN()", "al_nan()");
        } else if (al_equal(t0, "inf")) {
          return xar_l_pick("alInf(1)", "al_inf(1.0)");
        } else if (al_equal(t0, "-inf")) {
          return xar_l_pick("alInf(-1)", "al_inf(-1.0)");
        } else if (al_equal(t0, "-0.0")) {
          return xar_l_pick("alNegZero()", t0);
        } else {
          return t0;
        }
      }()
    )
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_57 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_fold_cons,
      ritems(tail_str),
      [&]() -> AlVal {
        if (al_is_null(ritems)) {
          return tail_str;
        } else {
          return xar_l_fold_cons(
            al_tail(ritems),
            al_cat(xar_l_pick("alCons(", "al_cons("), al_head(ritems), ", ", tail_str, ")")
          );
        }
      }()
    )
  ));
  return 0;
}();

/// Render a quoted list as a Go `[]any{...}` slice literal, falling back to `alCons` chains for dotted tails.
[[nodiscard]] AlVal xar_go_render_quote_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return xar_fmt_delim("[]any{", "}", al_reverse(acc), "\t", true, int64_t{96});
  } else if (al_is_pair(xs) &&
    (!(al_is_sym(al_head(xs)) && al_eq(al_head(xs), al_sym("__xa_vec_lit"))))) {
    return xar_go_render_quote_list(al_tail(xs), al_cons(xar_go_render_quote(al_head(xs)), acc));
  } else {
    return xar_go_fold_cons(acc, xar_go_render_quote(xs));
  }
}

[[maybe_unused]] static const int xar_init_59 = []() -> int {
  (void)(xar_cge_m_twin(
    def_(
      xar_l_render_quote_atom,
      q(),
      _to_,
      str,
      [&]() -> AlVal {
        if (al_is_null(q)) {
          return xar_l_pick("nil", "nullptr");
        } else if (al_eq(q, true)) {
          return "true";
        } else if (al_is_int(q)) {
          return xar_l_int_lit(q);
        } else if (al_is_f64(q)) {
          return xar_l_f64_lit(q);
        } else if (al_is_str(q)) {
          return xar_l_escape_str(q);
        } else if (al_is_sym(q)) {
          return al_cat(xar_l_pick("alSym(", "al_sym("), xar_l_escape_str(al_str(q)), ")");
        } else {
          return xar_l_escape_str(al_format_sexp(q));
        }
      }()
    )
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_60 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_quote,
      q(),
      [&]() -> AlVal {
        const auto opn = xar_l_pick("[]any{", "sexp(");
        const auto cls = xar_l_pick("}", ")");
        const auto u = xar_l_pick("\t", "  ");
        const auto tr = xar_l_pick(true, nullptr);
        const auto lim = xar_l_pick(int64_t{96}, int64_t{88});
        const auto cfg = std::vector<AlVal>{
          opn,
          cls,
          opn,
          cls,
          al_cat(opn, cls),
          al_sym("cons"),
          xar_l_pick("alCons(", "al_cons("),
          ", ",
          ")",
        };
        return xar_render_quote_iter(
          q,
          xar_l_render_quote_atom,
          [=](auto items, [[maybe_unused]] auto _is_vec) -> AlVal {
            return xar_fmt_delim(opn, cls, items, u, tr, lim);
          },
          cfg
        );
      }()
    )
  ));
  return 0;
}();

/// Render a quasiquoted list via `alList(...)` or `alCons` chains while threading quasiquote nesting depth.
[[nodiscard]] AlVal xar_go_render_qq_list(auto xs, auto env, auto stbl, auto depth, auto acc) {
  if (al_is_null(xs)) {
    return al_cat("alList(", al_string_join(al_reverse(acc), ", "), ")");
  } else if (al_is_pair(xs)) {
    return xar_go_render_qq_list(
      al_tail(xs),
      env,
      stbl,
      depth,
      al_cons(xar_go_render_qq(al_head(xs), env, stbl, depth), acc)
    );
  } else {
    return xar_go_fold_cons(acc, xar_go_render_qq(xs, env, stbl, depth));
  }
}

[[maybe_unused]] static const int xar_init_62 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_qq,
      q(env, stbl, depth),
      [&]() -> AlVal {
        if (al_is_null(q)) {
          return xar_l_pick("nil", "nullptr");
        } else if (al_eq(q, true)) {
          return "true";
        } else if (al_is_int(q)) {
          return xar_l_int_lit(q);
        } else if (al_is_f64(q)) {
          return xar_l_f64_lit(q);
        } else if (al_is_str(q)) {
          return xar_l_escape_str(q);
        } else if (al_is_sym(q)) {
          return al_cat(xar_l_pick("alSym(", "al_sym("), xar_l_escape_str(al_str(q)), ")");
        } else if (al_is_vec(q)) {
          return xar_l_render_qq_list(xar_vec_to_list(q), env, stbl, depth, nullptr);
        } else if (al_is_pair(q)) {
          if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("unquote")) && al_is_pair(al_tail(q))) {
            if (depth == int64_t{1}) {
              return al_cat(xar_l_pick("alUnquote(", "al_unquote("), xar_l_render_expr(al_head(al_tail(q)), env, stbl), ")");
            } else {
              return al_cat(xar_l_pick("alList(alSym(\"unquote\"), ", "sexp(al_sym(\"unquote\"), "), xar_l_render_qq(al_head(al_tail(q)), env, stbl, al_fx_sub(depth, int64_t{1})), ")");
            }
          } else if (al_is_sym(al_head(q)) &&
            al_eq(al_head(q), al_sym("unquote-splicing")) &&
            al_is_pair(al_tail(q))) {
            if (depth == int64_t{1}) {
              return al_cat(xar_l_pick("alUnquoteSplice(", "al_unquote_splice("), xar_l_render_expr(al_head(al_tail(q)), env, stbl), ")");
            } else {
              return al_cat(xar_l_pick(
                "alList(alSym(\"unquote-splicing\"), ",
                "sexp(al_sym(\"unquote-splicing\"), "
              ), xar_l_render_qq(al_head(al_tail(q)), env, stbl, al_fx_sub(depth, int64_t{1})), ")");
            }
          } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("quasiquote")) && al_is_pair(al_tail(q))) {
            return al_cat(xar_l_pick("alList(alSym(\"quasiquote\"), ", "sexp(al_sym(\"quasiquote\"), "), xar_l_render_qq(al_head(al_tail(q)), env, stbl, al_fx_add(depth, int64_t{1})), ")");
          } else if (al_is_sym(al_head(q)) && al_eq(al_head(q), al_sym("__xa_vec_lit"))) {
            return xar_l_render_qq_list(al_tail(q), env, stbl, depth, nullptr);
          } else {
            return xar_l_render_qq_list(q, env, stbl, depth, nullptr);
          }
        } else {
          return xar_l_escape_str(al_format_sexp(q));
        }
      }()
    )
  ));
  return 0;
}();

/// Parenthesize a Go subexpression when needed so unary operators or calls bind safely.
[[nodiscard]] AlVal xar_go_wrap_recv(auto s) {
  const auto n = al_len(s);
  if (n == int64_t{0}) {
    return "nil";
  } else {
    const auto c0 = al_at_c<0>(s);
    if ((c0 == int64_t{45}) ||
      (al_truthy(xar_str_contains_p(s, " ")) &&
        (!(al_truthy(xar_balanced_wrap_p(s, int64_t{40}, int64_t{41})))) &&
        (!(al_truthy(xar_balanced_wrap_p(s, int64_t{91}, int64_t{93})))))) {
      return al_cat("(", s, ")");
    } else {
      return s;
    }
  }
}

[[maybe_unused]] static const int xar_init_64 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_cond_list,
      xs(env, stbl, acc),
      [&]() -> AlVal {
        if (al_is_null(xs)) {
          return al_reverse(acc);
        } else {
          return xar_l_render_cond_list(
            al_tail(xs),
            env,
            stbl,
            al_cons(xar_l_render_cond(al_head(xs), env, stbl), acc)
          );
        }
      }()
    )
  ));
  return 0;
}();

/// Render an expression in Go boolean context using native `!`/`&&`/`||` and wrapping non-booleans in `alTruthy(...)`.
[[nodiscard]] AlVal xar_go_render_cond(auto expr, auto env, auto stbl) {
  const auto hn = al_if((al_is_pair(expr) && al_is_sym(al_head(expr))), [&]() { return al_str(al_head(expr)); }, [&]() { return ""; });
  const auto local = (!(al_is_null(al_get(xar_env_rmap(env), hn))));
  const auto args = al_if(al_is_pair(expr), [&]() { return al_tail(expr); }, [&]() { return nullptr; });
  const auto n = xar_proper_list_len(args);
  if (al_truthy(xar_t18_predicate_p(expr))) {
    return xar_t18_expr(expr, env, stbl, "go");
  } else if ((!al_truthy(local)) && al_equal(hn, "not") && (n == int64_t{1})) {
    return al_cat("(!", xar_go_wrap_recv(xar_go_render_cond(al_head(args), env, stbl)), ")");
  } else if ((!al_truthy(local)) && al_truthy(xar_str_eq2(hn, "and", "or")) && (n >= int64_t{2})) {
    return xar_fmt_bin_chain(
      xar_go_render_cond_list(args, env, stbl, nullptr),
      (al_equal(hn, "and") ? "&&" : "||"),
      "\t",
      int64_t{96}
    );
  } else {
    const auto s = xar_go_render_expr(expr, env, stbl);
    if (al_truthy(xar_static_bool_p(expr, env))) {
      return s;
    } else {
      return al_cat("alTruthy(", s, ")");
    }
  }
}

/// Return capped Go tab indentation (<= 200 tabs) for chained `alAnd`/`alOr` assembly.
// local
[[nodiscard]] std::string xar_go_andor_pad(int64_t depth) {
  return xar_go_indent(((depth > int64_t{200}) ? int64_t{200} : depth));
}

/// Assemble outer multiline Go `alAnd`/`alOr` frames in O(N) with a single `bytes-concat`.
// local
[[nodiscard]] std::string xar_go_andor_ml(std::string fn, auto frames, std::string acc, int64_t depth, XarStrlist rev_pfxs, XarStrlist sfxs) {
  if (al_is_null(frames)) {
    const auto mid = xar_indent_cont(acc, xar_go_andor_pad(depth));
    return al_bytes_concat(xar_chain_rev_append(rev_pfxs, al_cons(mid, sfxs)));
  } else {
    const auto first_s = al_head(frames);
    const auto p0 = xar_go_andor_pad(depth);
    const auto p1 = xar_go_andor_pad(al_fx_add(depth, int64_t{1}));
    const auto p2 = xar_go_andor_pad(al_fx_add(depth, int64_t{2}));
    const auto pfx = al_cat(fn, "(\n", p1, xar_indent_cont(first_s, p1), ",\n", p1, "func() any {\n", p2, "return ");
    const auto sfx = al_cat("\n", p1, "},\n", p0, ")");
    return xar_go_andor_ml(
      fn,
      al_tail(frames),
      acc,
      al_fx_add(depth, int64_t{2}),
      al_cons(pfx, rev_pfxs),
      al_cons(sfx, sfxs)
    );
  }
}

/// Fold inner Go `alAnd`/`alOr` frames inline while <= 96 chars with no newline, then assemble in O(N).
// local
[[nodiscard]] std::string xar_go_andor_fold(std::string fn, auto frames, std::string acc) {
  if (al_is_null(frames)) {
    return acc;
  } else {
    const auto first_s = al_head(frames);
    const auto can_in = ((al_len(acc) <= int64_t{96}) && (al_string_find(acc, "\n", int64_t{0}) < int64_t{0}));
    const auto inline_ = al_if(al_truthy(can_in), [&]() { return al_cat(fn, "(", first_s, ", func() any { return ", acc, " })"); }, [&]() { return ""; });
    if (al_truthy(can_in) &&
      (al_len(inline_) <= int64_t{96}) &&
      (al_string_find(inline_, "\n", int64_t{0}) < int64_t{0})) {
      return xar_go_andor_fold(fn, al_tail(frames), inline_);
    } else {
      return xar_go_andor_ml(fn, al_reverse(frames), acc, int64_t{0}, nullptr, nullptr);
    }
  }
}

/// Tail-recursively collect Go `alAnd`/`alOr` operand frames left-to-right up to any static-bool suffix.
// local
[[nodiscard]] std::string xar_go_andor_collect(auto hn, std::string fn, auto args, auto env, auto stbl, int64_t idx, int64_t bt_start, auto frames) {
  if (!al_is_pair(al_tail(args))) {
    return xar_go_andor_fold(fn, frames, xar_go_render_expr(al_head(args), env, stbl));
  } else if (idx >= bt_start) {
    const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
    const auto tail_s = xar_fmt_bin_chain(vals, (al_equal(hn, "and") ? "&&" : "||"), "\t", int64_t{96});
    return xar_go_andor_fold(fn, frames, tail_s);
  } else {
    const auto first_s = xar_go_render_expr(al_head(args), env, stbl);
    return xar_go_andor_collect(
      hn,
      fn,
      al_tail(args),
      env,
      stbl,
      al_fx_add(idx, int64_t{1}),
      bt_start,
      al_cons(first_s, frames)
    );
  }
}

/// Render value-producing `and`/`or` in Go, using native `&&`/`||` when statically boolean and lazy `alAnd`/`alOr` thunks otherwise.
[[nodiscard]] AlVal xar_go_render_andor(auto hn, auto args, auto env, auto stbl) {
  const auto fargs = xar_flatten_andor_args(hn, args, env);
  if (!al_is_pair(fargs)) {
    if (al_equal(hn, "and")) {
      return "true";
    } else {
      return "nil";
    }
  } else if (!al_is_pair(al_tail(fargs))) {
    return xar_go_render_expr(al_head(fargs), env, stbl);
  } else {
    return xar_go_andor_collect(
      hn,
      (al_equal(hn, "and") ? al_str("alAnd") : al_str("alOr")),
      fargs,
      env,
      stbl,
      int64_t{0},
      xar_andor_bool_tail_start(fargs, env, int64_t{0}, int64_t{-1}),
      nullptr
    );
  }
}

/// Map Alien arithmetic, bitwise, and comparison primitives to their corresponding Go infix operator tokens.
[[nodiscard]] AlVal xar_go_infix_op(auto hn) {
  if (al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+")) {
    return "+";
  } else if (al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-")) {
    return "-";
  } else if (al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*")) {
    return "*";
  } else if (al_equal(hn, "f64/")) {
    return "/";
  } else if (al_equal(hn, "fxand")) {
    return "&";
  } else if (al_equal(hn, "fxor")) {
    return "|";
  } else if (al_equal(hn, "fxxor")) {
    return "^";
  } else if (al_equal(hn, "fxshl")) {
    return "<<";
  } else if (al_equal(hn, "fxshr")) {
    return ">>";
  } else if (al_equal(hn, "<") || al_equal(hn, "fx<") || al_equal(hn, "f64<")) {
    return "<";
  } else if (al_equal(hn, "<=") || al_equal(hn, "fx<=") || al_equal(hn, "f64<=")) {
    return "<=";
  } else if (al_equal(hn, ">") || al_equal(hn, "fx>") || al_equal(hn, "f64>")) {
    return ">";
  } else if (al_equal(hn, ">=") || al_equal(hn, "fx>=") || al_equal(hn, "f64>=")) {
    return ">=";
  } else if (al_equal(hn, "=") || al_equal(hn, "fx=") || al_equal(hn, "f64=")) {
    return "==";
  } else {
    return nullptr;
  }
}

/// Check whether a Go infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
[[nodiscard]] AlVal xar_go_cmp_op_p(auto op) {
  return (al_equal(op, "<") ||
    al_equal(op, "<=") ||
    al_equal(op, ">") ||
    al_equal(op, ">=") ||
    al_equal(op, "=="));
}

[[maybe_unused]] static const int xar_init_73 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_cmp_chain,
      op(vals, acc),
      [&]() -> AlVal {
        if (al_is_null(vals) || al_is_null(al_tail(vals))) {
          return al_cat("(", al_string_join(al_reverse(acc), " && "), ")");
        } else {
          return xar_l_render_cmp_chain(
            op,
            al_tail(vals),
            al_cons(al_cat("(", al_head(vals), " ", op, " ", al_head(al_tail(vals)), ")"), acc)
          );
        }
      }()
    )
  ));
  return 0;
}();

/// Render an Alien infix call in Go, handling 0-ary identities, unary negation, and variadic comparison chains.
[[nodiscard]] AlVal xar_go_render_infix_raw(auto hn, auto args, auto env, auto stbl) {
  const auto op = xar_go_infix_op(hn);
  const auto n = xar_proper_list_len(args);
  if (n == int64_t{0}) {
    if (al_equal(hn, "+") || al_equal(hn, "fx+") || al_equal(hn, "f64+")) {
      return "0";
    } else if (al_equal(hn, "*") || al_equal(hn, "fx*") || al_equal(hn, "f64*")) {
      return "1";
    } else {
      return al_cat(xar_go_sanitize_ident(hn, xar_env_kw(env)), "()");
    }
  } else if (n == int64_t{1}) {
    const auto a0 = xar_go_render_expr(al_head(args), env, stbl);
    if (al_equal(hn, "-") || al_equal(hn, "fx-") || al_equal(hn, "f64-")) {
      return al_cat("(-", xar_go_wrap_recv(a0), ")");
    } else if (al_equal(hn, "+") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "f64+") ||
      al_equal(hn, "*") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "f64*")) {
      return a0;
    } else {
      return al_cat(xar_go_sanitize_ident(hn, xar_env_kw(env)), "(", a0, ")");
    }
  } else if (al_truthy(xar_go_cmp_op_p(op)) && (n >= int64_t{3})) {
    return xar_go_render_cmp_chain(op, xar_go_render_expr_list(args, env, stbl, nullptr), nullptr);
  } else if (al_truthy(xar_str_eq2(hn, "fxshl", "fxshr")) && (n == int64_t{2})) {
    const auto a0 = xar_go_render_expr(al_head(args), env, stbl);
    const auto a1 = xar_go_render_expr(al_head(al_tail(args)), env, stbl);
    const auto fn = (al_equal(hn, "fxshl") ? "alShl" : "alShr");
    return al_cat(fn, "(", a0, ", ", a1, ")");
  } else {
    const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
    return al_cat("(", al_string_join(vals, al_cat(" ", op, " ")), ")");
  }
}

/// Render a Go infix expression, wrapping fixnum arithmetic ops in `alWrap(...)` to preserve 61-bit wrap semantics.
[[nodiscard]] AlVal xar_go_render_infix(auto hn, auto args, auto env, auto stbl) {
  const auto s = xar_go_render_infix_raw(hn, args, env, stbl);
  if (al_truthy(xar_fx_wrap_op_p(hn)) && (xar_proper_list_len(args) >= int64_t{1})) {
    return al_cat("alWrap(", s, ")");
  } else {
    return s;
  }
}

[[maybe_unused]] static const int xar_init_76 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_expr_list,
      xs(env, stbl, acc),
      [&]() -> AlVal {
        if (al_is_null(xs)) {
          return al_reverse(acc);
        } else if (al_is_pair(xs)) {
          return xar_l_render_expr_list(
            al_tail(xs),
            env,
            stbl,
            al_cons(xar_l_render_expr(al_head(xs), env, stbl), acc)
          );
        } else {
          return al_reverse(al_cons(xar_l_render_expr(xs, env, stbl), acc));
        }
      }()
    )
  ));
  return 0;
}();

/// Pair alternating key/value Go expressions into `k: v` entries for a Go map literal.
[[nodiscard]] XarStrlist xar_go_render_map_pairs(XarStrlist vals, XarStrlist acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(vals);
    const auto v = al_list_head_or(al_tail(vals), "nil");
    const auto rem = al_if(al_is_pair(al_tail(vals)), [&]() { return al_tail(al_tail(vals)); }, [&]() { return nullptr; });
    return xar_go_render_map_pairs(rem, al_cons(al_cat(k, ": ", v), acc));
  }
}

/// Render `(map k1 v1 ...)` as a Go `map[any]any{...}` composite literal.
[[nodiscard]] AlVal xar_go_render_map_expr(auto args, auto env, auto stbl) {
  if (al_is_null(args)) {
    return "map[any]any{}";
  } else {
    const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
    const auto pairs = xar_go_render_map_pairs(vals, nullptr);
    return xar_fmt_delim("map[any]any{", "}", pairs, "\t", true, int64_t{96});
  }
}

/// Format struct or ADT variant constructor arguments as exported `Field: val` Go composite-literal entries.
[[nodiscard]] AlVal xar_go_struct_lit_fields(auto fnames, auto vals, auto kw, auto acc) {
  if (al_is_null(fnames) || al_is_null(vals)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto fnm = xar_go_field_name(al_str(al_head(fnames)), kw);
    return xar_go_struct_lit_fields(
      al_tail(fnames),
      al_tail(vals),
      kw,
      al_cons(al_cat(fnm, ": ", al_head(vals)), acc)
    );
  }
}

[[maybe_unused]] static const int xar_init_80 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_adt_vname,
      hn(env, stbl, kw),
      [&]() -> AlVal {
        const auto [ak, _bk, _m, _tm] = xar_resolve_adt_var(hn, env, stbl);
        const auto ren = al_if(((!al_is_null(ak)) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat(xar_l_pick("__go_vrename_", "__cpp_vrename_"), ak)); }, [&]() { return nullptr; });
        if (al_is_str(ren)) {
          return ren;
        } else {
          return xar_l_lookup_pascal(hn, env, stbl, kw);
        }
      }()
    ),
    def(
      xar_l_extract_targs,
      ty_str(adt_name),
      [&]() -> AlVal {
        if (al_is_str(ty_str) &&
          al_is_str(adt_name) &&
          (al_len(ty_str) > al_len(adt_name)) &&
          al_string_eq_at(ty_str, int64_t{0}, al_cat(adt_name, xar_l_pick("[", "<")))) {
          return al_sub(ty_str, al_len(adt_name), al_len(ty_str));
        } else {
          return "";
        }
      }()
    )
  ));
  return 0;
}();

/// Render an ADT variant constructor call as a Go composite struct literal, applying any multi-variant
/// rename and expected generic type-argument instantiation (e.g. `GBoxVariant[int64]`).
[[nodiscard]] AlVal xar_go_render_adt_lit_ty(auto hn, auto args, auto env, auto stbl, auto exp_ty) {
  const auto [ak, bk, _m, _tm] = xar_resolve_adt_var(hn, env, stbl);
  const auto kw = xar_env_kw(env);
  const auto vname0 = xar_go_adt_vname(hn, env, stbl, kw);
  const auto adt_tname = al_if(((!al_is_null(ak)) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat("__go_vgeneric_", ak)); }, [&]() { return nullptr; });
  const auto targs = al_if((!al_is_null(adt_tname)), [&]() { return xar_go_extract_targs(exp_ty, adt_tname); }, [&]() { return xar_go_extract_targs(exp_ty, vname0); });
  const auto vname = al_cat(vname0, targs);
  const auto fnames = al_if(al_is_null(bk), [&]() { return nullptr; }, [&]() { return al_get(stbl, bk); });
  const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
  const auto vn = xar_proper_list_len(vals);
  const auto fn = xar_proper_list_len(fnames);
  if (vn == int64_t{0}) {
    return al_cat(vname, "{}");
  } else if (vn == fn) {
    return al_cat(vname, "{", xar_go_struct_lit_fields(fnames, vals, kw, nullptr), "}");
  } else {
    return al_cat(vname, "{", al_string_join(vals, ", "), "}");
  }
}

[[maybe_unused]] static const int xar_init_82 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_render_adt_lit,
      hn(args, env, stbl),
      xar_l_render_adt_lit_ty(hn, args, env, stbl, nullptr)
    )
  ));
  return 0;
}();

/// Render function call arguments in Go while passing expected parameter types to direct generic ADT
/// constructor calls and bare zero-field ADT constructors so Go structs receive their type instantiation.
[[nodiscard]] AlVal xar_go_render_call_args(auto xs, auto ptys, auto env, auto stbl, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    const auto a = al_head(xs);
    const auto et = al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return nullptr; });
    const auto rem_pt = al_if((al_is_pair(ptys) && al_is_pair(al_tail(ptys))), [&]() { return al_tail(ptys); }, [&]() { return ptys; });
    const auto s = [&]() -> AlVal {
      if ((!al_is_null(et)) &&
        al_is_pair(a) &&
        al_is_sym(al_head(a)) &&
        al_truthy(xar_adt_ctor_head_p(al_str(al_head(a)), env, stbl))) {
        return xar_go_render_adt_lit_ty(
          al_str(al_head(a)),
          al_tail(a),
          env,
          stbl,
          xar_go_render_type(et, xar_env_kw(env), env, stbl)
        );
      } else if ((!al_is_null(et)) &&
        al_is_sym(a) &&
        al_is_null(al_get(xar_env_rmap(env), al_str(a))) &&
        al_truthy(xar_adt_zero_field_in_p(a, env, stbl))) {
        return xar_go_render_adt_lit_ty(
          al_str(a),
          nullptr,
          env,
          stbl,
          xar_go_render_type(et, xar_env_kw(env), env, stbl)
        );
      } else {
        return xar_go_render_expr(a, env, stbl);
      }
    }();
    return xar_go_render_call_args(al_tail(xs), rem_pt, env, stbl, al_cons(s, acc));
  } else {
    return al_reverse(al_cons(xar_go_render_expr(xs, env, stbl), acc));
  }
}

[[maybe_unused]] static const int xar_init_84 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_special_head_p,
      hn(),
      al_or(
        xar_special_head_p(hn),
        [&]() -> AlVal {
          return (al_equal(hn, "quasiquote") ||
            al_equal(hn, "unquote") ||
            al_equal(hn, "unquote-splicing") ||
            al_equal(hn, "catch-return") ||
            al_equal(hn, "return-val") ||
            al_equal(hn, "values"));
        }
      )
    ),
    def(
      xar_l_compound_form_p,
      e(),
      al_and(
        al_is_pair(e),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(e)),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto hn = al_str(al_head(e));
                return (al_equal(hn, "let") ||
                  al_equal(hn, "par-let") ||
                  al_equal(hn, "let*") ||
                  al_equal(hn, "mv-let") ||
                  al_equal(hn, "bind") ||
                  al_equal(hn, "progn") ||
                  al_equal(hn, "with-arena") ||
                  al_equal(hn, "if") ||
                  al_equal(hn, "cond") ||
                  al_equal(hn, "case") ||
                  al_equal(hn, "match") ||
                  al_equal(hn, "recv-match") ||
                  al_equal(hn, "error") ||
                  al_equal(hn, "catch-return") ||
                  al_equal(hn, "return-val") ||
                  al_equal(hn, "setq") ||
                  al_equal(hn, "while") ||
                  al_equal(hn, "->>"));
              }();
            }
          );
        }
      )
    )
  ));
  return 0;
}();

/// Wrap a statement-oriented Alien form in an immediately invoked Go `func() any { ... }()` expression,
/// clearing any enclosing concrete return type so nested ADT literals are not mis-instantiated.
[[nodiscard]] AlVal xar_go_render_iife(auto expr, auto env, auto stbl) {
  const auto stbl_any = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_put(stbl, "__go_cur_ret_ty", nullptr); });
  const auto bstr = xar_go_render_stmts(al_list(expr), "ret", int64_t{1}, env, stbl_any, nullptr, nullptr);
  return al_cat("func() any {\n", bstr, "}()");
}

/// Render a `(lambda ((x T) y) [-> RetType] body...)` form as a Go anonymous `func(...) RetType { ... }` literal.
[[nodiscard]] AlVal xar_go_render_lambda_expr(auto params, auto rest, auto env, auto stbl) {
  const auto [has_ret, raw_ret, body] = xar_split_defun_body(rest);
  const auto [pnames, ptypes, has_rest, _preqs, _uniqs, env2] = xar_go_bind_params(params, nullptr, env, stbl);
  const auto [ret_ty_expr, _hrp, _rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(
        raw_ret,
        stbl,
        xar_eff_tpset(nullptr, stbl),
        xar_env_to_mod_ctx(env)
      );
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto kw = xar_env_kw(env);
  const auto pstr = xar_go_fmt_params(pnames, ptypes, has_rest, nullptr);
  const auto multi_ret = al_and(has_ret, [&]() -> AlVal { return xar_go_multi_ret_ty_p(ret_ty_expr); });
  const auto ret_ann = al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type_tp(ret_ty_expr, kw, env2, stbl, nullptr); }, [&]() { return "any"; });
  const auto ret_mode = ((al_equal(ret_ann, "any") || (al_len(ret_ann) == int64_t{0})) ? "ret" : "ret-typed");
  const auto stbl_body = [&]() -> AlVal {
    if (al_is_null(stbl)) {
      return nullptr;
    } else if (al_equal(ret_mode, "ret-typed") && (!al_truthy(multi_ret))) {
      return al_put(stbl, "__go_cur_ret_ty", ret_ann);
    } else {
      return al_put(stbl, "__go_cur_ret_ty", nullptr);
    }
  }();
  const auto ret_sp = al_if((al_len(ret_ann) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", ret_ann); });
  const auto b1 = al_if(al_is_null(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
  const auto bstr = xar_go_render_stmts(b1, ret_mode, int64_t{1}, env2, stbl_body, multi_ret, nullptr);
  return al_cat("func(", pstr, ")", ret_sp, " {\n", bstr, "}");
}

/// Render a Go expression in tail return position, propagating the enclosing function's concrete
/// return type into direct and zero-field generic ADT constructors when present, and rendering a
/// value-position `and`/`or` in boolean context when the function returns `bool` (the lazy
/// `alAnd`/`alOr` thunks yield `any`, which Go will not return as a `bool`).
[[nodiscard]] AlVal xar_go_render_ret_expr(auto expr, auto env, auto stbl) {
  const auto rty = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__go_cur_ret_ty"); });
  if (al_is_str(rty) &&
    (al_len(rty) > int64_t{0}) &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_truthy(xar_adt_ctor_head_p(al_str(al_head(expr)), env, stbl))) {
    return xar_go_render_adt_lit_ty(al_str(al_head(expr)), al_tail(expr), env, stbl, rty);
  } else if (al_is_str(rty) &&
    (al_len(rty) > int64_t{0}) &&
    al_is_sym(expr) &&
    al_is_null(al_get(xar_env_rmap(env), al_str(expr))) &&
    al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))) {
    return xar_go_render_adt_lit_ty(al_str(expr), nullptr, env, stbl, rty);
  } else if (al_equal(rty, "bool") &&
    al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_truthy(xar_str_eq2(al_str(al_head(expr)), "and", "or")) &&
    al_is_null(al_get(xar_env_rmap(env), al_str(al_head(expr)))) &&
    al_truthy(xar_proper_list_p(al_tail(expr))) &&
    (xar_proper_list_len(al_tail(expr)) >= int64_t{2}) &&
    (!(al_truthy(xar_all_static_bool_p(al_tail(expr), env))))) {
    return xar_go_render_cond(expr, env, stbl);
  } else if (al_is_str(rty) && (al_len(rty) > int64_t{0})) {
    const auto t15_hit = xar_t15_go_render_ret_hook(expr, rty, env, stbl);
    if (!al_is_null(t15_hit)) {
      return t15_hit;
    } else {
      return xar_go_render_expr(expr, env, stbl);
    }
  } else {
    return xar_go_render_expr(expr, env, stbl);
  }
}

/// Render a user function call in Go, passing any prescanned parameter types so direct generic ADT
/// constructor arguments receive their expected Go type instantiation.
[[nodiscard]] AlVal xar_go_render_user_call(auto hn, auto args, auto env, auto stbl) {
  const auto fn = xar_go_env_lookup(hn, env, stbl);
  const auto cm = xar_env_curmod(env);
  const auto low = al_string_downcase(hn);
  const auto ptys = [&]() -> AlVal {
    if (al_is_null(stbl)) {
      return nullptr;
    } else {
      const auto h1 = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__go_fn_ptys_", cm, "/", low)); });
      if (!al_is_null(h1)) {
        return h1;
      } else {
        return al_get(stbl, al_cat("__go_fn_ptys_", low));
      }
    }
  }();
  const auto vals = al_if(al_is_null(ptys), [&]() { return xar_go_render_expr_list(args, env, stbl, nullptr); }, [&]() { return xar_go_render_call_args(args, ptys, env, stbl, nullptr); });
  return xar_fmt_delim(al_cat(fn, "("), ")", vals, "\t", true, int64_t{96});
}

[[maybe_unused]] static const int xar_init_89 = []() -> int {
  (void)(xar_cge_m_twin(
    def_(
      xar_l_m_call,
      pre(suf, args, env, stbl),
      al_cat(pre, al_string_join(xar_l_render_expr_list(args, env, stbl, nullptr), ", "), suf)
    )
  ));
  return 0;
}();

/// Dispatch symbol-headed call expressions to Go special forms, runtime helpers, ADT constructors, or ordinary function calls.
[[nodiscard]] AlVal xar_go_render_builtin_expr(auto expr, auto env, auto stbl) {
  const auto hd = al_head(expr);
  const auto args = al_tail(expr);
  const auto hn = al_str(hd);
  const auto n = xar_proper_list_len(args);
  return xar_cge_m_cond(
    hn,
    n,
    xar_go_m_call(args, env, stbl),
    (al_equal(hn, "__xar_t15_call"))(xar_t15_go_render_call(args, env, stbl)),
    (al_equal(hn, "__xar_t15_generic"))(xar_t15_go_render_generic(args, env, stbl)),
    (al_equal(hn, "__xar_t18b_dyn_pack"))(xar_t18b_go_dyn_pack(args, env, stbl)),
    (al_equal(hn, "__xar_t18b_dyn_call"))(xar_t18b_go_dyn_call(args, env, stbl)),
    (al_equal(hn, "__xar_t21_vecop"))(xar_t21_render_go(args, env, stbl)),
    ((!al_truthy(xar_go_special_head_p(hn))) && (!(al_is_null(al_get(xar_env_rmap(env), hn)))))(xar_go_render_user_call(hn, args, env, stbl)),
    xar_fpx_builtin_p(hn)(xar_go_m_call(al_cat(xar_fpx_helper(hn, n, "go"), "("), ")", args, env, stbl)),
    (al_equal(hn, "quote"))(al_if(al_is_pair(args), [&]() { return xar_go_render_quote(al_head(args)); }, [&]() { return "nil"; })),
    (al_equal(hn, "quasiquote"))(al_if(al_is_pair(args), [&]() { return al_cat("alQuasiquote(", xar_go_render_qq(al_head(args), env, stbl, int64_t{1}), ")"); }, [&]() { return "nil"; })),
    "alUnquote"(int64_t{1}, "unquote"),
    "alUnquoteSplice"(int64_t{1}, "unquote-splicing"),
    (al_equal(hn, "->>"))(xar_go_render_expr(xar_desugar_thread(args, env), env, stbl)),
    (al_equal(hn, "__xa_vec_lit"))([&]() -> AlVal {
      const auto [cnt, inner] = xar_peel_singleton_vec(expr, int64_t{0});
      if (cnt >= int64_t{2}) {
        return xar_repeat_wrap("[]any{", "}", cnt, xar_go_render_expr(inner, env, stbl));
      } else {
        return xar_fmt_delim(
          "[]any{",
          "}",
          xar_go_render_expr_list(args, env, stbl, nullptr),
          "\t",
          true,
          int64_t{96}
        );
      }
    }()),
    (xar_str_eq2(hn, "and", "or"))(xar_go_render_andor(hn, args, env, stbl)),
    "alEq"(int64_t{2}, "eq"),
    "alEqual"(int64_t{2}, "equal"),
    (al_and(xar_str_eq2(hn, "/", "fx/"), [&]() -> AlVal { return (n >= int64_t{2}); }))([&]() -> AlVal {
      const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
      const auto folded = xar_render_helper_fold("alDiv", al_tail(vals), al_head(vals));
      if (al_equal(hn, "fx/")) {
        return al_cat("alWrap(", folded, ")");
      } else {
        return folded;
      }
    }()),
    (al_and(xar_str_eq2(hn, "mod", "fxmod"), [&]() -> AlVal { return (n >= int64_t{2}); }))([&]() -> AlVal {
      const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
      return xar_render_helper_fold("alMod", al_tail(vals), al_head(vals));
    }()),
    xar_go_infix_op(hn)(xar_go_render_infix(hn, args, env, stbl)),
    (al_equal(hn, "not") && (n == int64_t{1}))(xar_go_render_cond(expr, env, stbl)),
    ("("(" == nil)"))(int64_t{1}, "null"),
    (al_equal(hn, "if") && (n >= int64_t{2}))([&]() -> AlVal {
      const auto c = xar_go_render_cond(al_head(args), env, stbl);
      const auto th = xar_go_render_expr(al_head(al_tail(args)), env, stbl);
      const auto el = al_if((n >= int64_t{3}), [&]() { return xar_go_render_expr(al_head(al_tail(al_tail(args))), env, stbl); }, [&]() { return "nil"; });
      if (al_truthy(xar_str_contains_p(c, "\n")) ||
        al_truthy(xar_str_contains_p(th, "\n")) ||
        al_truthy(xar_str_contains_p(el, "\n"))) {
        return xar_go_render_iife(expr, env, stbl);
      } else {
        return al_cat("func() any { if ", c, " { return ", th, " }; return ", el, " }()");
      }
    }()),
    "alAt"(int64_t{2}, "at", "char-code-at", "byte"),
    "alVecRef"(int64_t{2}, "vec-ref", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"),
    "alVecFromList"(int64_t{1}, "i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list"),
    "alVecSum"(int64_t{1}, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
    (al_and(xar_str_eq2(hn, "map-get", "get"), [&]() -> AlVal { return (n == int64_t{2}); }))(xar_t15_go_render_map_read(hn, args, env, stbl)),
    (al_and(
      xar_str_eq2(hn, "map-get-or", "get-or"),
      [&]() -> AlVal {
        return (n == int64_t{3});
      }
    ))(xar_t15_go_render_map_read(hn, args, env, stbl)),
    "alVecGetOr"(int64_t{3}, "vec-get-or", "pvec-get-or"),
    "alListHeadOr"(int64_t{2}, "list-head-or"),
    "alHas"(int64_t{2}, "map-has", "has"),
    "alMapFold"(int64_t{3}, "map-fold"),
    "alPut"(int64_t{3}, "map-put", "put"),
    "alDel"(int64_t{2}, "map-del", "del"),
    "alSub"(int64_t{3}, "slice", "substring", "sub"),
    "alLen"(int64_t{1}, "string-length", "vec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"),
    (xar_str_eq2(hn, "string-append", "cat"))([&]() -> AlVal {
      const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
      if (al_is_null(vals)) {
        return "\"\"";
      } else if (al_is_null(al_tail(vals))) {
        return al_head(vals);
      } else {
        return al_cat("alCat(", al_string_join(vals, ", "), ")");
      }
    }()),
    "alStr"(int64_t{1}, "str", "number-to-string", "symbol-to-string", "f64->str"),
    "alSym"(int64_t{1}, "string-to-symbol", "sym"),
    "alInt"(int64_t{1}, "int", "string-to-number", "f64->int"),
    (al_equal(hn, "cons") && (n == int64_t{2}))([&]() -> AlVal {
      const auto [cnt, hs, tail] = xar_peel_cons_chain(expr, env, nullptr, int64_t{0});
      if (cnt >= int64_t{16}) {
        return xar_wrap_cons_chain(
          "alCons(",
          ", ",
          ")",
          xar_go_render_expr_list(hs, env, stbl, nullptr),
          xar_go_render_expr(tail, env, stbl)
        );
      } else {
        return xar_go_m_call("alCons(", ")", args, env, stbl);
      }
    }()),
    (al_equal(hn, "car") && (n == int64_t{1}))([&]() -> AlVal {
      const auto pacc = xar_t15_go_pair_field_access(hn, al_head(args), env, stbl);
      if (!al_is_null(pacc)) {
        return pacc;
      } else {
        return al_cat("alHead(", xar_go_render_expr(al_head(args), env, stbl), ")");
      }
    }()),
    (al_equal(hn, "cdr") && (n == int64_t{1}))([&]() -> AlVal {
      const auto pacc = xar_t15_go_pair_field_access(hn, al_head(args), env, stbl);
      if (!al_is_null(pacc)) {
        return pacc;
      } else {
        return al_cat("alTail(", xar_go_render_expr(al_head(args), env, stbl), ")");
      }
    }()),
    "alHead(alTail("("))")(int64_t{1}, "cadr"),
    "alTail(alTail("("))")(int64_t{1}, "cddr"),
    (al_equal(hn, "list") && (n == int64_t{0}))("nil"),
    (xar_str_eq2(hn, "list", "vec"))([&]() -> AlVal {
      const auto de = xar_t18b_go_dyn_list_elem(args, env, stbl);
      return xar_fmt_delim(
        al_cat("[]", al_if(al_is_null(de), [&]() { return "any"; }, [&]() { return de; }), "{"),
        "}",
        xar_go_render_expr_list(args, env, stbl, nullptr),
        "\t",
        true,
        int64_t{96}
      );
    }()),
    (al_equal(hn, "make-map") && (n == int64_t{0}))("map[any]any{}"),
    (al_equal(hn, "map"))(xar_go_render_map_expr(args, env, stbl)),
    (al_equal(hn, "funcall") && (n >= int64_t{1}))([&]() -> AlVal {
      const auto f = xar_go_wrap_recv(xar_go_render_expr(al_head(args), env, stbl));
      const auto rest_vals = xar_go_render_expr_list(al_tail(args), env, stbl, nullptr);
      return al_cat(f, "(", al_string_join(rest_vals, ", "), ")");
    }()),
    "alApply"(int64_t{2}, "apply"),
    (al_equal(hn, "future") && (n >= int64_t{1}))([&]() -> AlVal {
      const auto bstr = xar_go_render_stmts(args, "ret", int64_t{1}, env, stbl, nullptr, nullptr);
      return al_cat("alFuture(func() any {\n", bstr, "})");
    }()),
    "alForce"(int64_t{1}, "force"),
    (al_equal(hn, "values"))([&]() -> AlVal {
      const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
      if (al_is_null(vals)) {
        return "nil";
      } else if (al_is_null(al_tail(vals))) {
        return al_head(vals);
      } else {
        return al_cat("alValues(", al_string_join(vals, ", "), ")");
      }
    }()),
    (al_equal(hn, "lambda"))(al_if(al_is_pair(args), [&]() { return xar_go_render_lambda_expr(al_head(args), al_tail(args), env, stbl); }, [&]() { return xar_go_render_lambda_expr(nullptr, nullptr, env, stbl); })),
    (al_equal(hn, "catch-return"))([&]() -> AlVal {
      const auto bstr = xar_go_render_stmts(
        al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; }),
        "ret",
        int64_t{1},
        env,
        stbl,
        nullptr,
        nullptr
      );
      return al_cat("alCatchReturn(func() any {\n", bstr, "})");
    }()),
    (al_equal(hn, "return-val"))(al_cat("alReturnVal(", al_if(al_is_null(args), [&]() { return "nil"; }, [&]() { return xar_go_render_expr(al_head(args), env, stbl); }), ")")),
    (al_equal(hn, "error"))([&]() -> AlVal {
      const auto vals = xar_go_render_expr_list(args, env, stbl, nullptr);
      return al_cat("func() any { panic(", al_list_head_or(vals, "\"error\""), ") }()");
    }()),
    (al_equal(hn, "let") ||
      al_equal(hn, "par-let") ||
      al_equal(hn, "let*") ||
      al_equal(hn, "mv-let") ||
      al_equal(hn, "bind") ||
      al_equal(hn, "progn") ||
      al_equal(hn, "with-arena") ||
      al_equal(hn, "cond") ||
      al_equal(hn, "case") ||
      al_equal(hn, "match") ||
      al_equal(hn, "recv-match") ||
      al_equal(hn, "setq") ||
      al_equal(hn, "while"))([&]() -> AlVal {
      if (al_equal(hn, "setq") &&
        (!((xar_proper_list_len(args) == int64_t{2}) && al_is_sym(al_head(args))))) {
        return "nil";
      } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
        (!(al_is_pair(args) && al_is_pair(al_tail(args))))) {
        return "nil";
      } else if ((al_equal(hn, "let") ||
          al_equal(hn, "par-let") ||
          al_equal(hn, "let*") ||
          al_equal(hn, "case") ||
          al_equal(hn, "match") ||
          al_equal(hn, "recv-match") ||
          al_equal(hn, "while")) &&
        (!al_is_pair(args))) {
        return "nil";
      } else {
        return xar_go_render_iife(expr, env, stbl);
      }
    }()),
    (xar_adt_ctor_head_p(hn, env, stbl))(xar_go_render_adt_lit(hn, args, env, stbl)),
    (xar_t21a_call_p(hn, env, stbl))(xar_t21a_go_call(hn, args, env, stbl)),
    t(xar_go_render_user_call(hn, args, env, stbl))
  );
}

/// Render any Alien expression in value position to a Go expression string, handling atoms, zero-field ADTs, vectors, and calls.
[[nodiscard]] AlVal xar_go_render_expr(auto expr, auto env, auto stbl) {
  if (al_truthy(xar_t18_marker_p(expr))) {
    return xar_t18_expr(expr, env, stbl, "go");
  } else if (al_is_null(expr)) {
    return "nil";
  } else if (al_eq(expr, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) {
    return "true";
  } else if (al_is_int(expr)) {
    return xar_go_int_lit(expr);
  } else if (al_is_f64(expr)) {
    return xar_go_f64_lit(expr);
  } else if (al_is_str(expr)) {
    return xar_go_escape_str(expr);
  } else if (al_is_sym(expr)) {
    if (al_is_null(al_get(xar_env_rmap(env), al_str(expr))) &&
      al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))) {
      return al_cat(xar_go_adt_vname(al_str(expr), env, stbl, xar_env_kw(env)), "{}");
    } else {
      return xar_go_env_lookup(al_str(expr), env, stbl);
    }
  } else if (al_is_vec(expr)) {
    const auto [cnt, inner] = xar_peel_singleton_vec(expr, int64_t{0});
    if (cnt >= int64_t{2}) {
      return xar_repeat_wrap("[]any{", "}", cnt, xar_go_render_expr(inner, env, stbl));
    } else {
      return xar_fmt_delim(
        "[]any{",
        "}",
        xar_go_render_expr_list(xar_vec_to_list(expr), env, stbl, nullptr),
        "\t",
        true,
        int64_t{96}
      );
    }
  } else if (al_is_pair(expr)) {
    const auto hd = al_head(expr);
    if (al_is_sym(hd)) {
      return xar_go_render_builtin_expr(expr, env, stbl);
    } else {
      const auto fn = xar_go_wrap_recv(xar_go_render_expr(hd, env, stbl));
      const auto vals = xar_go_render_expr_list(al_tail(expr), env, stbl, nullptr);
      return xar_fmt_delim(al_cat(fn, "("), ")", vals, "\t", true, int64_t{96});
    }
  } else {
    return "nil";
  }
}

[[maybe_unused]] static const int xar_init_92 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_pat_or,
      pats(scrut, env, stbl, acc),
      [&]() -> AlVal {
        if (!al_is_pair(pats)) {
          if (al_is_null(acc)) {
            return "false";
          } else {
            return al_cat("(", al_string_join(al_reverse(acc), " || "), ")");
          }
        } else {
          return xar_l_pat_or(
            al_tail(pats),
            scrut,
            env,
            stbl,
            al_cons(xar_l_pat_cond(al_head(pats), scrut, env, stbl), acc)
          );
        }
      }()
    )
  ));
  return 0;
}();

/// Compile a fixed-length `(list ...)` match pattern into nested Go `alIsPair`/`alHead`/`alTail` checks ending in `== nil`.
[[nodiscard]] AlVal xar_go_pat_list(auto pats, auto scrut, auto env, auto stbl) {
  if (!al_is_pair(pats)) {
    return al_cat("(", scrut, " == nil)");
  } else {
    const auto c0 = xar_go_pat_cond(al_head(pats), al_cat("alHead(", scrut, ")"), env, stbl);
    const auto c1 = xar_go_pat_list(al_tail(pats), al_cat("alTail(", scrut, ")"), env, stbl);
    const auto parts = al_if(al_equal(c0, "true"), [&]() { return al_list(al_cat("alIsPair(", scrut, ")"), c1); }, [&]() { return al_list(al_cat("alIsPair(", scrut, ")"), c0, c1); });
    return xar_fmt_bin_chain(parts, "&&", "\t", int64_t{96});
  }
}

/// Compile a `(vec ...)` match pattern into a Go `alIsVec` + length check conjoined with indexed element predicates.
[[nodiscard]] AlVal xar_go_pat_vec(auto pats, auto idx, auto n, auto scrut, auto env, auto stbl, auto acc) {
  if (!al_is_pair(pats)) {
    const auto hdr = al_cat("alIsVec(", scrut, ") && (alLen(", scrut, ") == ", al_str(n), ")");
    return al_cat("(", al_string_join(al_cons(hdr, al_reverse(acc)), " && "), ")");
  } else {
    return xar_go_pat_vec(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      n,
      scrut,
      env,
      stbl,
      al_cons(xar_go_pat_cond(
        al_head(pats),
        al_cat("alAt(", scrut, ", ", al_str(idx), ")"),
        env,
        stbl
      ), acc)
    );
  }
}

[[maybe_unused]] static const int xar_init_95 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_scrut_is_struct_p,
      scrut(sname, stbl),
      [&]() -> AlVal {
        if (al_is_null(stbl)) {
          return nullptr;
        } else {
          const auto lt = al_get(stbl, al_cat(xar_l_pick("__go_ltype_", "__cpp_ltype_"), scrut));
          return al_and(
            al_is_str(lt),
            [&]() -> AlVal {
              return al_or(
                al_equal(lt, sname),
                [&]() -> AlVal {
                  return ((al_len(lt) > al_len(sname)) &&
                    al_string_eq_at(lt, int64_t{0}, al_cat(sname, xar_l_pick("[", "<"))));
                }
              );
            }
          );
        }
      }()
    ),
    def(
      xar_l_single_adt_p,
      hn(env, stbl),
      [&]() -> AlVal {
        const auto [ak, _bk, _m, _tm] = xar_resolve_adt_var(hn, env, stbl);
        return ((!al_is_null(ak)) &&
          (!al_is_null(stbl)) &&
          al_has(stbl, al_cat(xar_l_pick("__go_single_", "__cpp_single_"), ak)));
      }()
    )
  ));
  return 0;
}();

/// Compile struct or ADT pattern sub-patterns into Go field predicates, using direct field selection
/// when the scrutinee already has the concrete struct type and type assertions otherwise.
[[nodiscard]] AlVal xar_go_pat_struct_fields(auto sname, auto direct, auto wrap_any, auto fields, auto args, auto scrut, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return al_reverse(acc);
  } else {
    const auto f = xar_go_field_name(al_str(al_head(fields)), xar_go_stbl_kw(stbl));
    const auto facc = [&]() -> AlVal {
      if (al_truthy(direct)) {
        return al_cat(scrut, ".", f);
      } else if (al_truthy(wrap_any)) {
        return al_cat("any(", scrut, ").(", sname, ").", f);
      } else {
        return al_cat(scrut, ".(", sname, ").", f);
      }
    }();
    const auto sub = xar_go_pat_cond(al_head(args), facc, env, stbl);
    return xar_go_pat_struct_fields(
      sname,
      direct,
      wrap_any,
      al_tail(fields),
      al_tail(args),
      scrut,
      env,
      stbl,
      al_if(al_equal(sub, "true"), [&]() { return acc; }, [&]() { return al_cons(sub, acc); })
    );
  }
}

[[maybe_unused]] static const int xar_init_97 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_pat_struct_name,
      hn(scrut, env, stbl, kw),
      [&]() -> AlVal {
        const auto vname0 = xar_l_adt_vname(hn, env, stbl, kw);
        const auto [ak, _bk, _m, _tm] = xar_resolve_adt_var(hn, env, stbl);
        const auto adt_tname = al_if(((!al_is_null(ak)) && (!al_is_null(stbl))), [&]() { return al_get(stbl, al_cat(xar_l_pick("__go_vgeneric_", "__cpp_vgeneric_"), ak)); }, [&]() { return nullptr; });
        const auto lt = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat(xar_l_pick("__go_ltype_", "__cpp_ltype_"), scrut)); });
        const auto targs = al_if(((!al_is_null(adt_tname)) && al_is_str(lt)), [&]() { return (xar_l_pick(xar_l_extract_targs, xar_l_extract_targs_any))(lt, adt_tname); }, [&]() { return ""; });
        return al_cat(vname0, targs);
      }()
    )
  ));
  return 0;
}();

/// Compile a struct or ADT variant pattern into a zero-import Go type-assertion check (or direct match
/// when the scrutinee already holds a 1-variant concrete struct) conjoined with field predicates.
[[nodiscard]] AlVal xar_go_pat_struct(auto hn, auto fields, auto args, auto scrut, auto env, auto stbl) {
  const auto kw = xar_go_stbl_kw(stbl);
  const auto sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw);
  const auto is_single = xar_go_single_adt_p(hn, env, stbl);
  const auto direct = al_and(is_single, [&]() -> AlVal { return xar_go_scrut_is_struct_p(scrut, sname, stbl); });
  const auto hdr = [&]() -> AlVal {
    if (al_truthy(direct)) {
      return "true";
    } else if (al_truthy(is_single)) {
      return al_cat("func() bool { _, ok := any(", scrut, ").(", sname, "); return ok }()");
    } else {
      return al_cat("func() bool { _, ok := ", scrut, ".(", sname, "); return ok }()");
    }
  }();
  const auto subs = xar_go_pat_struct_fields(
    sname,
    direct,
    is_single,
    fields,
    args,
    scrut,
    env,
    stbl,
    nullptr
  );
  if (al_is_null(subs)) {
    return hdr;
  } else if (al_truthy(direct)) {
    if (al_is_null(al_tail(subs))) {
      return al_head(subs);
    } else {
      return al_cat("(", al_string_join(subs, " && "), ")");
    }
  } else {
    return al_cat("(", al_string_join(al_cons(hdr, subs), " && "), ")");
  }
}

/// Compile a quoted literal pattern into a Go `==` test for scalars/symbols or `alEqual` for compound values.
[[nodiscard]] AlVal xar_go_pat_quote_eq(auto q, auto scrut) {
  if (al_is_null(q)) {
    return al_cat("(", scrut, " == nil)");
  } else if (al_eq(q, true)) {
    return al_cat("(", scrut, " == true)");
  } else if (al_is_int(q) || al_truthy(xar_finite_f64_p(q)) || al_is_str(q) || al_is_sym(q)) {
    return al_cat("(", scrut, " == ", xar_go_render_quote(q), ")");
  } else {
    return al_cat("alEqual(", scrut, ", ", xar_go_render_quote(q), ")");
  }
}

/// Compile a single Alien `match` pattern into a Go boolean predicate expression over the scrutinee.
[[nodiscard]] AlVal xar_go_pat_cond(auto pat, auto scrut, auto env, auto stbl) {
  if (al_is_null(pat)) {
    return al_cat("(", scrut, " == nil)");
  } else if (al_eq(pat, true)) {
    return al_cat("(", scrut, " == true)");
  } else if (al_is_int(pat)) {
    return al_cat("(", scrut, " == ", xar_go_int_lit(pat), ")");
  } else if (al_is_f64(pat)) {
    if (al_truthy(xar_finite_f64_p(pat))) {
      return al_cat("(", scrut, " == ", xar_go_f64_lit(pat), ")");
    } else {
      return al_cat("alEqual(", scrut, ", ", xar_go_f64_lit(pat), ")");
    }
  } else if (al_is_str(pat)) {
    return al_cat("(", scrut, " == ", xar_go_escape_str(pat), ")");
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "nil")) {
      return al_cat("(", scrut, " == nil)");
    } else if (al_equal(nm, "t")) {
      return al_cat("(", scrut, " == true)");
    } else if (al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return xar_go_pat_struct(nm, nullptr, nullptr, scrut, env, stbl);
    } else {
      return "true";
    }
  } else if (!al_is_pair(pat)) {
    return "true";
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("quote"))) {
    return xar_go_pat_quote_eq(al_head(al_tail(pat)), scrut);
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return al_cat("alEqual(", scrut, ", ", xar_go_render_quote(pat), ")");
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "or")) {
      return xar_go_pat_or(args, scrut, env, stbl, nullptr);
    } else if (al_equal(hn, "cons")) {
      if (xar_proper_list_len(args) == int64_t{2}) {
        return al_cat("(alIsPair(", scrut, ") && ", xar_go_pat_cond(al_head(args), al_cat("alHead(", scrut, ")"), env, stbl), " && ", xar_go_pat_cond(al_head(al_tail(args)), al_cat("alTail(", scrut, ")"), env, stbl), ")");
      } else {
        return "false";
      }
    } else if (al_equal(hn, "list")) {
      return xar_go_pat_list(args, scrut, env, stbl);
    } else if (al_equal(hn, "vec")) {
      return xar_go_pat_vec(args, int64_t{0}, xar_proper_list_len(args), scrut, env, stbl, nullptr);
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      return xar_go_pat_struct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl);
    } else {
      return "false";
    }
  } else {
    return "false";
  }
}

[[maybe_unused]] static const int xar_init_101 = []() -> int {
  (void)(xar_cge_m_twin(
    def(
      xar_l_pat_collect_list_binds,
      pats(access, env, stbl, acc),
      [&]() -> AlVal {
        if (!al_is_pair(pats)) {
          return acc;
        } else {
          return xar_l_pat_collect_list_binds(
            al_tail(pats),
            al_cat(xar_l_pick("alTail(", "al_tail("), access, ")"),
            env,
            stbl,
            xar_l_pat_collect_binds(
              al_head(pats),
              al_cat(xar_l_pick("alHead(", "al_head("), access, ")"),
              env,
              stbl,
              acc
            )
          );
        }
      }()
    )
  ));
  return 0;
}();

/// Collect pattern variable bindings from a `(vec ...)` pattern using indexed `alAt(scrut, i)` accessors.
[[nodiscard]] AlVal xar_go_pat_collect_vec_binds(auto pats, auto idx, auto access, auto env, auto stbl, auto acc) {
  if (!al_is_pair(pats)) {
    return acc;
  } else {
    return xar_go_pat_collect_vec_binds(
      al_tail(pats),
      al_fx_add(idx, int64_t{1}),
      access,
      env,
      stbl,
      xar_go_pat_collect_binds(
        al_head(pats),
        al_cat("alAt(", access, ", ", al_str(idx), ")"),
        env,
        stbl,
        acc
      )
    );
  }
}

/// Collect pattern variable bindings from struct or ADT pattern fields via Go field selectors.
[[nodiscard]] AlVal xar_go_pat_collect_struct_binds(auto sname, auto direct, auto wrap_any, auto fields, auto args, auto access, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return acc;
  } else {
    const auto f = xar_go_field_name(al_str(al_head(fields)), xar_go_stbl_kw(stbl));
    const auto facc = [&]() -> AlVal {
      if (al_truthy(direct)) {
        return al_cat(access, ".", f);
      } else if (al_truthy(wrap_any)) {
        return al_cat("any(", access, ").(", sname, ").", f);
      } else {
        return al_cat(access, ".(", sname, ").", f);
      }
    }();
    return xar_go_pat_collect_struct_binds(
      sname,
      direct,
      wrap_any,
      al_tail(fields),
      al_tail(args),
      access,
      env,
      stbl,
      xar_go_pat_collect_binds(al_head(args), facc, env, stbl, acc)
    );
  }
}

/// Walk a `match` pattern and accumulate `(var . access-expr)` pairs for every non-wildcard pattern variable.
[[nodiscard]] AlVal xar_go_pat_collect_binds(auto pat, auto access, auto env, auto stbl, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
      return acc;
    } else {
      return al_cons(al_cons(pat, access), acc);
    }
  } else if (!al_is_pair(pat)) {
    return acc;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) ||
      al_eq(al_head(pat), al_sym("__xa_vec_lit")) ||
      al_eq(al_head(pat), al_sym("or")))) {
    return acc;
  } else if (al_is_sym(al_head(pat))) {
    const auto hn = al_str(al_head(pat));
    const auto args = al_tail(pat);
    if (al_equal(hn, "cons") && (xar_proper_list_len(args) == int64_t{2})) {
      return xar_go_pat_collect_binds(
        al_head(al_tail(args)),
        al_cat("alTail(", access, ")"),
        env,
        stbl,
        xar_go_pat_collect_binds(al_head(args), al_cat("alHead(", access, ")"), env, stbl, acc)
      );
    } else if (al_equal(hn, "list")) {
      return xar_go_pat_collect_list_binds(args, access, env, stbl, acc);
    } else if (al_equal(hn, "vec")) {
      return xar_go_pat_collect_vec_binds(args, int64_t{0}, access, env, stbl, acc);
    } else if (al_truthy(xar_stbl_has_in_p(hn, env, stbl))) {
      const auto sname = xar_go_pat_struct_name(hn, access, env, stbl, xar_go_stbl_kw(stbl));
      const auto is_single = xar_go_single_adt_p(hn, env, stbl);
      const auto direct = al_and(is_single, [&]() -> AlVal { return xar_go_scrut_is_struct_p(access, sname, stbl); });
      return xar_go_pat_collect_struct_binds(
        sname,
        direct,
        is_single,
        xar_stbl_get_fields_in(hn, env, stbl),
        args,
        access,
        env,
        stbl,
        acc
      );
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/// Collect struct sub-field predicates directly from a bound typed variable SV instead of repeating type assertions.
[[nodiscard]] AlVal xar_go_pat_struct_fields_direct(auto fields, auto args, auto sv, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return al_reverse(acc);
  } else {
    const auto f = xar_go_field_name(al_str(al_head(fields)), xar_go_stbl_kw(stbl));
    const auto sub = xar_go_pat_cond(al_head(args), al_cat(sv, ".", f), env, stbl);
    return xar_go_pat_struct_fields_direct(
      al_tail(fields),
      al_tail(args),
      sv,
      env,
      stbl,
      al_if(al_equal(sub, "true"), [&]() { return acc; }, [&]() { return al_cons(sub, acc); })
    );
  }
}

/// Collect pattern variable bindings directly from a bound typed variable SV instead of repeating type assertions.
[[nodiscard]] AlVal xar_go_pat_collect_struct_binds_direct(auto fields, auto args, auto sv, auto env, auto stbl, auto acc) {
  if ((!al_is_pair(fields)) || (!al_is_pair(args))) {
    return acc;
  } else {
    const auto f = xar_go_field_name(al_str(al_head(fields)), xar_go_stbl_kw(stbl));
    const auto facc = al_cat(sv, ".", f);
    return xar_go_pat_collect_struct_binds_direct(
      al_tail(fields),
      al_tail(args),
      sv,
      env,
      stbl,
      xar_go_pat_collect_binds(al_head(args), facc, env, stbl, acc)
    );
  }
}

/// Detect whether PAT is a direct struct or ADT variant pattern, returning
/// `(values t sname fields pargs is-single direct)` with generic/multi-variant resolution.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_go_match_struct_pat_info(auto pat, auto scrut, auto env, auto stbl) {
  const auto kw = xar_go_stbl_kw(stbl);
  if (al_is_sym(pat) && al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))) {
    const auto hn = al_str(pat);
    const auto sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw);
    const auto is_single = xar_go_single_adt_p(hn, env, stbl);
    const auto direct = al_and(is_single, [&]() -> AlVal { return xar_go_scrut_is_struct_p(scrut, sname, stbl); });
    return std::make_tuple(true, sname, nullptr, nullptr, is_single, direct);
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    al_truthy(xar_stbl_has_in_p(al_str(al_head(pat)), env, stbl))) {
    const auto hn = al_str(al_head(pat));
    const auto sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw);
    const auto is_single = xar_go_single_adt_p(hn, env, stbl);
    const auto direct = al_and(is_single, [&]() -> AlVal { return xar_go_scrut_is_struct_p(scrut, sname, stbl); });
    return std::make_tuple(true, sname, xar_stbl_get_fields_in(hn, env, stbl), al_tail(pat), is_single, direct);
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
  }
}

/// Emit Go `:=` (or `_ =`) binding statements for collected pattern variables (with `_ = nm` so unused
/// pattern binders never fail `go vet`) and return the extended lexical scope.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_go_emit_pat_binds(auto bnds, auto lvl, auto env, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto sym = al_head(al_head(bnds));
    const auto aexpr = al_tail(al_head(bnds));
    const auto pad = xar_go_indent(lvl);
    const auto a2 = xar_indent_cont(aexpr, pad);
    const auto [nm, env2] = xar_go_env_alloc_wild(sym, env);
    const auto line = al_if(al_equal(nm, "_"), [&]() { return al_cat(pad, "_ = ", a2, "\n"); }, [&]() { return al_cat(pad, nm, " := ", a2, "\n", pad, "_ = ", nm, "\n"); });
    return xar_go_emit_pat_binds(al_tail(bnds), lvl, env2, al_cons(line, acc));
  }
}

/// Build typed local `:=` binding statements (with `_ = nm` guards against unused-var errors) for
/// a zero-arg Go `:when` guard IIFE so bound pattern fields keep their static Go types.
[[nodiscard]] AlVal xar_go_guard_bind_stmts(auto bnds, auto env2, auto acc) {
  if (al_is_null(bnds)) {
    return al_string_join(al_reverse(acc), "; ");
  } else {
    const auto b = al_head(bnds);
    const auto nm = xar_go_env_lookup(al_str(al_head(b)), env2, nullptr);
    const auto ax = al_tail(b);
    const auto stmt = al_if(al_equal(nm, "_"), [&]() { return al_cat("_ = ", ax); }, [&]() { return al_cat(nm, " := ", ax, "; _ = ", nm); });
    return xar_go_guard_bind_stmts(al_tail(bnds), env2, al_cons(stmt, acc));
  }
}

/// Render a `:when` match guard in Go, wrapping it in a zero-arg `func() bool { ... }()` IIFE when
/// pattern variables are in scope so Go preserves concrete inferred field types.
[[nodiscard]] AlVal xar_go_render_guard_with_binds(auto guard, auto bnds, auto env2, auto stbl) {
  const auto gstr = xar_go_render_cond(guard, env2, stbl);
  if (al_is_null(bnds)) {
    return gstr;
  } else {
    return al_cat("func() bool { ", xar_go_guard_bind_stmts(bnds, env2, nullptr), "; return ", gstr, " }()");
  }
}

/// Emit a fallback return statement for empty/non-exhaustive Go value paths (`return nil` for `any`,
/// `panic("non-exhaustive")` for concrete typed functions where `nil` is not assignable).
[[nodiscard]] AlVal xar_go_emit_nil_fallback(auto mode, auto lvl, auto multi_ret) {
  if (al_equal(mode, "void")) {
    return "";
  } else if (al_equal(mode, "ret-typed")) {
    return al_cat(xar_go_indent(lvl), "panic(\"non-exhaustive\")\n");
  } else {
    return xar_go_emit_ret_str("nil", mode, lvl, multi_ret);
  }
}

/// Render a Go match-arm body at depth `blvl` after the `pre` bindings, nesting it under `if <guard>`
/// when the clause carries a `:when` guard.
// local
[[nodiscard]] AlVal xar_go_guarded_body(auto pre, auto has_g, auto guard, auto body, auto mode, auto blvl, auto env, auto stbl, auto multi_ret) {
  if (al_truthy(has_g)) {
    const auto padk = xar_go_indent(blvl);
    const auto gstr = xar_indent_cont(xar_go_render_cond(guard, env, stbl), padk);
    const auto bstr = xar_go_render_stmts(
      body,
      mode,
      al_fx_add(blvl, int64_t{1}),
      env,
      stbl,
      multi_ret,
      nullptr
    );
    return al_cat(pre, padk, "if ", gstr, " {\n", bstr, padk, "}\n");
  } else {
    return al_cat(pre, xar_go_render_stmts(body, mode, blvl, env, stbl, multi_ret, nullptr));
  }
}

/// Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern in return
/// mode, negating prior alternative predicates before falling through to remaining clauses.
[[nodiscard]] AlVal xar_go_render_ret_match_or_guarded(auto scrut, auto alts, auto guard, auto body, auto rem, auto mode, auto lvl, auto env, auto stbl, auto first, auto is_adt, auto multi_ret, auto prev_conds, auto acc) {
  if (al_is_null(alts)) {
    const auto acc2 = al_if(al_truthy(first), [&]() { return acc; }, [&]() { return al_cons(al_cat(xar_go_indent(lvl), "}\n"), acc); });
    return xar_go_render_ret_match_clauses(
      scrut,
      rem,
      mode,
      lvl,
      env,
      stbl,
      is_adt,
      multi_ret,
      acc2
    );
  } else {
    const auto pat = al_head(alts);
    const auto is_wild = al_or(
      al_eq(pat, al_sym("_")),
      [&]() -> AlVal {
        return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
      }
    );
    const auto cond_base = al_if(al_truthy(is_wild), [&]() { return "true"; }, [&]() { return xar_go_pat_cond(pat, scrut, env, stbl); });
    const auto base_true = al_equal(cond_base, "true");
    const auto pad = xar_go_indent(lvl);
    const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, nullptr)); });
    const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
    const auto gstr = xar_go_render_guard_with_binds(guard, bnds, env2, stbl);
    const auto c1 = al_if(al_truthy(base_true), [&]() { return gstr; }, [&]() { return al_cat(cond_base, " && ", gstr); });
    const auto cond_s = xar_indent_cont(xar_prepend_prev_negs(prev_conds, c1, "go"), pad);
    const auto bstr = xar_go_render_stmts(
      body,
      mode,
      al_fx_add(lvl, int64_t{1}),
      env2,
      stbl,
      multi_ret,
      nullptr
    );
    const auto hdr = al_cat(pad, (al_truthy(first) ? "if " : "} else if "), cond_s, " {\n");
    return xar_go_render_ret_match_or_guarded(
      scrut,
      al_tail(alts),
      guard,
      body,
      rem,
      mode,
      lvl,
      env,
      stbl,
      nullptr,
      is_adt,
      multi_ret,
      al_cons(cond_base, prev_conds),
      al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc)))
    );
  }
}

/// Emit sequential return-mode Go `if` blocks for Alien `match` clauses using native `if v, ok := scrut.(T); ok`
/// checks, concrete 1-variant direct struct access, and `(or ...)` binding expansion.
[[nodiscard]] AlVal xar_go_render_ret_match_clauses(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto is_adt, auto multi_ret, auto acc) {
  if (!al_is_pair(clauses)) {
    return al_bytes_concat(al_reverse(al_cons(xar_go_emit_nil_fallback(mode, lvl, multi_ret), acc)));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_go_render_ret_match_clauses(
        scrut,
        rem,
        mode,
        lvl,
        env,
        stbl,
        is_adt,
        multi_ret,
        acc
      );
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      if (al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
        const auto alts = xar_pat_expand_ors_in(pat, env, stbl);
        if (al_truthy(has_g)) {
          return xar_go_render_ret_match_or_guarded(
            scrut,
            alts,
            guard,
            body,
            rem,
            mode,
            lvl,
            env,
            stbl,
            true,
            is_adt,
            multi_ret,
            nullptr,
            acc
          );
        } else {
          return xar_go_render_ret_match_clauses(
            scrut,
            xar_or_plain_clauses(alts, body, rem),
            mode,
            lvl,
            env,
            stbl,
            is_adt,
            multi_ret,
            acc
          );
        }
      } else {
        const auto is_wild = al_or(
          al_eq(pat, al_sym("_")),
          [&]() -> AlVal {
            return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
          }
        );
        const auto pad = xar_go_indent(lvl);
        const auto pad1 = xar_go_indent(al_fx_add(lvl, int64_t{1}));
        const auto [is_sp, sname, fields, pargs, is_single, direct] = [&]() -> std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> {
          if (al_truthy(is_wild)) {
            return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
          } else {
            return xar_go_match_struct_pat_info(pat, scrut, env, stbl);
          }
        }();
        if (al_truthy(is_sp)) {
          if (al_truthy(direct)) {
            const auto sub_conds = xar_go_pat_struct_fields_direct(fields, pargs, scrut, env, stbl, nullptr);
            const auto bnds = al_reverse(xar_go_pat_collect_struct_binds_direct(fields, pargs, scrut, env, stbl, nullptr));
            if (al_is_null(sub_conds) && (!al_truthy(has_g))) {
              const auto [env2, bs0] = xar_go_emit_pat_binds(bnds, lvl, env, nullptr);
              const auto b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, nullptr);
              return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
            } else if (al_is_null(sub_conds)) {
              const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
              const auto gstr = xar_indent_cont(xar_go_render_cond(guard, env2, stbl), pad1);
              const auto bstr = xar_go_render_stmts(
                body,
                mode,
                al_fx_add(lvl, int64_t{2}),
                env2,
                stbl,
                multi_ret,
                nullptr
              );
              const auto blk = al_cat(pad, "{\n", bnd_s, pad1, "if ", gstr, " {\n", bstr, pad1, "}\n", pad, "}\n");
              return xar_go_render_ret_match_clauses(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                al_cons(blk, acc)
              );
            } else {
              const auto sub_c = al_if(al_is_null(al_tail(sub_conds)), [&]() { return al_head(sub_conds); }, [&]() { return xar_fmt_bin_chain(sub_conds, "&&", "\t", int64_t{92}); });
              const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
              const auto inner = xar_go_guarded_body(
                bnd_s,
                has_g,
                guard,
                body,
                mode,
                al_fx_add(lvl, int64_t{1}),
                env2,
                stbl,
                multi_ret
              );
              const auto blk = al_cat(pad, "if ", xar_indent_cont(sub_c, pad), " {\n", inner, pad, "}\n");
              return xar_go_render_ret_match_clauses(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                al_cons(blk, acc)
              );
            }
          } else {
            const auto assert_expr = al_if(al_truthy(is_single), [&]() { return al_cat("any(", scrut, ").(", sname, ")"); }, [&]() { return al_cat(scrut, ".(", sname, ")"); });
            const auto [sv, env_s] = xar_go_env_alloc(al_sym("__xar_v"), env);
            const auto sub_conds = xar_go_pat_struct_fields_direct(fields, pargs, sv, env, stbl, nullptr);
            const auto bnds = al_reverse(xar_go_pat_collect_struct_binds_direct(fields, pargs, sv, env, stbl, nullptr));
            if (al_is_null(sub_conds) && al_is_null(bnds)) {
              const auto inner = xar_go_guarded_body(
                "",
                has_g,
                guard,
                body,
                mode,
                al_fx_add(lvl, int64_t{1}),
                env,
                stbl,
                multi_ret
              );
              const auto blk = al_cat(pad, "if _, ok := ", assert_expr, "; ok {\n", inner, pad, "}\n");
              return xar_go_render_ret_match_clauses(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                al_cons(blk, acc)
              );
            } else if (al_is_null(sub_conds)) {
              const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env_s, nullptr);
              const auto inner = xar_go_guarded_body(
                bnd_s,
                has_g,
                guard,
                body,
                mode,
                al_fx_add(lvl, int64_t{1}),
                env2,
                stbl,
                multi_ret
              );
              const auto blk = al_cat(pad, "if ", sv, ", ok := ", assert_expr, "; ok {\n", inner, pad, "}\n");
              return xar_go_render_ret_match_clauses(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                al_cons(blk, acc)
              );
            } else {
              const auto sub_c = al_if(al_is_null(al_tail(sub_conds)), [&]() { return al_head(sub_conds); }, [&]() { return xar_fmt_bin_chain(sub_conds, "&&", "\t", int64_t{92}); });
              const auto sv_used = al_or((!al_is_null(bnds)), [&]() -> AlVal { return xar_str_contains_p(sub_c, sv); });
              const auto sv_lhs = al_if(al_truthy(sv_used), [&]() { return sv; }, [&]() { return "_"; });
              const auto pad2 = xar_go_indent(al_fx_add(lvl, int64_t{2}));
              const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{2}), env_s, nullptr);
              const auto inner2 = xar_go_guarded_body(
                bnd_s,
                has_g,
                guard,
                body,
                mode,
                al_fx_add(lvl, int64_t{2}),
                env2,
                stbl,
                multi_ret
              );
              const auto blk = al_cat(pad, "if ", sv_lhs, ", ok := ", assert_expr, "; ok {\n", pad1, "if ", xar_indent_cont(sub_c, pad1), " {\n", inner2, pad1, "}\n", pad, "}\n");
              return xar_go_render_ret_match_clauses(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                al_cons(blk, acc)
              );
            }
          }
        } else {
          const auto cond_base = al_if(al_truthy(is_wild), [&]() { return "true"; }, [&]() { return xar_go_pat_cond(pat, scrut, env, stbl); });
          const auto base_true = al_equal(cond_base, "true");
          const auto is_else = al_and((!al_truthy(has_g)), [&]() -> AlVal { return base_true; });
          const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, nullptr)); });
          if (al_truthy(is_else)) {
            const auto [env2, bs0] = xar_go_emit_pat_binds(bnds, lvl, env, nullptr);
            const auto b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, nullptr);
            return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
          } else if (al_truthy(base_true) && al_truthy(has_g)) {
            if (al_is_null(bnds)) {
              const auto gstr = xar_indent_cont(xar_go_render_cond(guard, env, stbl), pad);
              const auto bstr = xar_go_render_stmts(
                body,
                mode,
                al_fx_add(lvl, int64_t{1}),
                env,
                stbl,
                multi_ret,
                nullptr
              );
              const auto blk = al_cat(pad, "if ", gstr, " {\n", bstr, pad, "}\n");
              return xar_go_render_ret_match_clauses(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                al_cons(blk, acc)
              );
            } else {
              const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
              const auto gstr = xar_indent_cont(xar_go_render_cond(guard, env2, stbl), pad1);
              const auto bstr = xar_go_render_stmts(
                body,
                mode,
                al_fx_add(lvl, int64_t{2}),
                env2,
                stbl,
                multi_ret,
                nullptr
              );
              const auto blk = al_cat(pad, "{\n", bnd_s, pad1, "if ", gstr, " {\n", bstr, pad1, "}\n", pad, "}\n");
              return xar_go_render_ret_match_clauses(
                scrut,
                rem,
                mode,
                lvl,
                env,
                stbl,
                is_adt,
                multi_ret,
                al_cons(blk, acc)
              );
            }
          } else {
            const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
            const auto inner = xar_go_guarded_body(
              bnd_s,
              has_g,
              guard,
              body,
              mode,
              al_fx_add(lvl, int64_t{1}),
              env2,
              stbl,
              multi_ret
            );
            const auto blk = al_cat(pad, "if ", xar_indent_cont(cond_base, pad), " {\n", inner, pad, "}\n");
            return xar_go_render_ret_match_clauses(
              scrut,
              rem,
              mode,
              lvl,
              env,
              stbl,
              is_adt,
              multi_ret,
              al_cons(blk, acc)
            );
          }
        }
      }
    }
  }
}

/// Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern that binds
/// variables in void/if-chain mode, negating prior alternative predicates so the first match owns the guard.
[[nodiscard]] AlVal xar_go_render_match_or_guarded(auto scrut, auto alts, auto guard, auto body, auto rem, auto mode, auto lvl, auto env, auto stbl, auto first, auto is_adt, auto multi_ret, auto prev_conds, auto acc) {
  if (al_is_null(alts)) {
    return xar_go_render_match_clauses(
      scrut,
      rem,
      mode,
      lvl,
      env,
      stbl,
      first,
      is_adt,
      multi_ret,
      acc
    );
  } else {
    const auto pat = al_head(alts);
    const auto is_wild = al_or(
      al_eq(pat, al_sym("_")),
      [&]() -> AlVal {
        return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
      }
    );
    const auto cond_base = al_if(al_truthy(is_wild), [&]() { return "true"; }, [&]() { return xar_go_pat_cond(pat, scrut, env, stbl); });
    const auto base_true = al_equal(cond_base, "true");
    const auto pad = xar_go_indent(lvl);
    const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, nullptr)); });
    const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
    const auto gstr = xar_go_render_guard_with_binds(guard, bnds, env2, stbl);
    const auto c1 = al_if(al_truthy(base_true), [&]() { return gstr; }, [&]() { return al_cat(cond_base, " && ", gstr); });
    const auto cond_s = xar_indent_cont(xar_prepend_prev_negs(prev_conds, c1, "go"), pad);
    const auto bstr = xar_go_render_stmts(
      body,
      mode,
      al_fx_add(lvl, int64_t{1}),
      env2,
      stbl,
      multi_ret,
      nullptr
    );
    const auto hdr = al_cat(pad, (al_truthy(first) ? "if " : "} else if "), cond_s, " {\n");
    return xar_go_render_match_or_guarded(
      scrut,
      al_tail(alts),
      guard,
      body,
      rem,
      mode,
      lvl,
      env,
      stbl,
      nullptr,
      is_adt,
      multi_ret,
      al_cons(cond_base, prev_conds),
      al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc)))
    );
  }
}

/// Emit an `if` / `else if` / `else` chain (or sequential `if` blocks in return mode) for Alien `match`
/// clauses with pattern predicates, bindings, `(or ...)` binding expansion, and `:when` guards.
[[nodiscard]] AlVal xar_go_render_match_clauses(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto first, auto is_adt, auto multi_ret, auto acc) {
  if (al_truthy(first) && al_is_null(acc) && (!(al_equal(mode, "void")))) {
    return xar_go_render_ret_match_clauses(
      scrut,
      clauses,
      mode,
      lvl,
      env,
      stbl,
      is_adt,
      multi_ret,
      nullptr
    );
  } else if (!al_is_pair(clauses)) {
    if (!(al_equal(mode, "void"))) {
      const auto pad = xar_go_indent(lvl);
      const auto ret_nil = al_if(al_truthy(first), [&]() { return xar_go_emit_nil_fallback(mode, lvl, multi_ret); }, [&]() { return al_cat(pad, "} else {\n", xar_go_emit_nil_fallback(mode, al_fx_add(lvl, int64_t{1}), multi_ret), pad, "}\n"); });
      return al_bytes_concat(al_reverse(al_cons(ret_nil, acc)));
    } else {
      const auto cls = al_if((!al_truthy(first)), [&]() { return al_cons(al_cat(xar_go_indent(lvl), "}\n"), acc); }, [&]() { return acc; });
      return al_bytes_concat(al_reverse(cls));
    }
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_go_render_match_clauses(
        scrut,
        rem,
        mode,
        lvl,
        env,
        stbl,
        first,
        is_adt,
        multi_ret,
        acc
      );
    } else {
      const auto [pat, has_g, guard, raw_body] = xar_split_match_clause(cl);
      const auto body = al_if(al_is_null(raw_body), [&]() { return al_list(nullptr); }, [&]() { return raw_body; });
      if (al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
        const auto alts = xar_pat_expand_ors_in(pat, env, stbl);
        if (al_truthy(has_g)) {
          return xar_go_render_match_or_guarded(
            scrut,
            alts,
            guard,
            body,
            rem,
            mode,
            lvl,
            env,
            stbl,
            first,
            is_adt,
            multi_ret,
            nullptr,
            acc
          );
        } else {
          return xar_go_render_match_clauses(
            scrut,
            xar_or_plain_clauses(alts, body, rem),
            mode,
            lvl,
            env,
            stbl,
            first,
            is_adt,
            multi_ret,
            acc
          );
        }
      } else {
        const auto is_wild = al_or(
          al_eq(pat, al_sym("_")),
          [&]() -> AlVal {
            return al_and(is_adt, [&]() -> AlVal { return al_eq(pat, true); });
          }
        );
        const auto cond_base = al_if(al_truthy(is_wild), [&]() { return "true"; }, [&]() { return xar_go_pat_cond(pat, scrut, env, stbl); });
        const auto base_true = al_equal(cond_base, "true");
        const auto is_else = al_and((!al_truthy(has_g)), [&]() -> AlVal { return base_true; });
        const auto pad = xar_go_indent(lvl);
        const auto bnds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, nullptr)); });
        const auto [env2, bnd_s] = xar_go_emit_pat_binds(bnds, al_fx_add(lvl, int64_t{1}), env, nullptr);
        const auto gstr = al_if(al_truthy(has_g), [&]() { return xar_go_render_guard_with_binds(guard, bnds, env2, stbl); }, [&]() { return nullptr; });
        const auto cond_s = [&]() -> AlVal {
          if (!al_truthy(has_g)) {
            return cond_base;
          } else if (al_truthy(base_true)) {
            return gstr;
          } else {
            return xar_fmt_bin_chain(al_list(cond_base, gstr), "&&", "\t", int64_t{92});
          }
        }();
        const auto cond_i = xar_indent_cont(cond_s, pad);
        const auto bstr = xar_go_render_stmts(
          body,
          mode,
          al_fx_add(lvl, int64_t{1}),
          env2,
          stbl,
          multi_ret,
          nullptr
        );
        if (al_truthy(first) && al_truthy(is_else)) {
          const auto [_e, bs0] = xar_go_emit_pat_binds(bnds, lvl, env, nullptr);
          const auto b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, nullptr);
          return al_bytes_concat(al_reverse(al_cons(b0, al_cons(bs0, acc))));
        } else {
          const auto hdr = [&]() -> AlVal {
            if (al_truthy(first)) {
              return al_cat(pad, "if ", cond_i, " {\n");
            } else if (al_truthy(is_else)) {
              return al_cat(pad, "} else {\n");
            } else {
              return al_cat(pad, "} else if ", cond_i, " {\n");
            }
          }();
          if (al_truthy(is_else)) {
            return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "}\n"), al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc))))));
          } else {
            return xar_go_render_match_clauses(
              scrut,
              rem,
              mode,
              lvl,
              env,
              stbl,
              nullptr,
              is_adt,
              multi_ret,
              al_cons(bstr, al_cons(bnd_s, al_cons(hdr, acc)))
            );
          }
        }
      }
    }
  }
}

/// True when S is a simple call expression safe as a bare void Go statement (no leading parens/ops).
[[nodiscard]] AlVal xar_go_call_stmt_p(auto s) {
  const auto n = al_len(s);
  return al_and(
    (n >= int64_t{3}),
    [&]() -> AlVal {
      return al_and(
        (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{41}),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto c0 = al_at_c<0>(s);
              return (((c0 >= int64_t{97}) && (c0 <= int64_t{122})) ||
                ((c0 >= int64_t{65}) && (c0 <= int64_t{90})) ||
                (c0 == int64_t{95}));
            }(),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto p = al_string_find(s, "(", int64_t{0});
                return ((p > int64_t{0}) && (!(al_truthy(xar_str_contains_p(al_sub(s, int64_t{0}, p), " ")))));
              }();
            }
          );
        }
      );
    }
  );
}

