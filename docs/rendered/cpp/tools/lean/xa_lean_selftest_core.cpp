// [Alien pure view (cpp) | 83 fns, 0 structs | 39 effectful]
// effects: spawn=1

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
template <typename T> inline bool al_list_empty(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);
  else if constexpr (!std::is_same_v<D, std::string> &&
                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();
  else return al_is_null(x);
}
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
inline AlVal al_recv() { return nullptr; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }

[[nodiscard]] AlVal xal_st_err_lines(auto out);
[[nodiscard]] AlVal xal_st_all_rejected_with_p(auto srcs, auto needle);

/// Returns a precomputed Lean kernel result from the parallel pool map, or runs Lean serially with optional precompiled prelude.
// effects: !exec
[[nodiscard]] AlVal xal_st_get_lean_res(auto lean_bin, auto tmp_dir, auto res_map, auto key, auto path, auto use_pre) {
  if (al_is_null(res_map)) {
    return xal_st_run_lean_opts(lean_bin, tmp_dir, path, int64_t{1}, use_pre, nullptr);
  } else {
    return al_map_get_or(res_map, key, al_list(int64_t{-1}, "", al_cat("missing Lean worker result for ", key)));
  }
}

/// Actor worker loop executing queued Lean kernel verification jobs under `xa-try` and replying to the pool coordinator.
// effects: (!actors !exec !try)
[[nodiscard]] AlVal xal_st_lean_worker(auto parent, auto lean_bin, auto tmp_dir, auto threads, auto use_pre) {
  const auto cont = [&]() -> AlVal {
    const auto xar_msg = al_recv(); // recv-match
    if (al_is_null(xar_msg)) {
      return nullptr;
    }
    const auto job = xar_msg;
    const auto key = al_head(job);
    const auto path = al_head(al_tail(job));
    const auto obj = al_if(al_is_pair(al_tail(al_tail(job))), [&]() { return al_nth(int64_t{2}, job); }, [&]() { return nullptr; });
    const auto tr = al_try([=]() -> AlVal {
      return xal_st_run_lean_opts(lean_bin, tmp_dir, path, threads, use_pre, obj);
    });
    const auto ex = al_if((al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok"))), [&]() { return al_at_c<1>(tr); }, [&]() { return al_list(int64_t{-1}, "", al_cat("lean worker exception: ", al_str(al_at_c<1>(tr)))); });
    (void)(al_send(parent, al_list(al_self(), key, ex)));
    return true;
  }();
  if (al_truthy(cont)) {
    return xal_st_lean_worker(parent, lean_bin, tmp_dir, threads, use_pre);
  } else {
    return nullptr;
  }
}

/// Spawns and monitors a fixed pool of Lean kernel worker actors for parallel `--self-test` execution.
// effects: (!actors !exec !try)
[[nodiscard]] AlVal xal_st_spawn_lean_workers(auto parent, auto lean_bin, auto tmp_dir, auto threads, auto use_pre, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto pid = al_spawn(xal_st_lean_worker, al_list(parent, lean_bin, tmp_dir, threads, use_pre));
    (void)(al_monitor(pid));
    return xal_st_spawn_lean_workers(
      parent,
      lean_bin,
      tmp_dir,
      threads,
      use_pre,
      al_fx_sub(n, int64_t{1}),
      al_cons(pid, acc)
    );
  }
}

/// Deals the initial wave of Lean self-test jobs to worker actors, shutting down excess idle workers.
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_st_dispatch_init(auto pids, auto jobs, auto pending, auto active) {
  if (al_is_null(pids)) {
    return std::make_tuple(jobs, pending, active);
  } else if (al_is_null(jobs)) {
    (void)(al_send(al_head(pids), nullptr));
    return xal_st_dispatch_init(al_tail(pids), nullptr, pending, active);
  } else {
    const auto wpid = al_head(pids);
    const auto job = al_head(jobs);
    const auto jkey = al_head(job);
    (void)(al_send(wpid, job));
    return xal_st_dispatch_init(
      al_tail(pids),
      al_tail(jobs),
      al_fx_add(pending, int64_t{1}),
      al_put(active, wpid, jkey)
    );
  }
}

/// Marks remaining queued jobs as failed if all worker actors crash before the queue drains.
[[nodiscard]] AlVal xal_st_fail_queued(auto rem_jobs, auto reason, auto res_map) {
  if (al_is_null(rem_jobs)) {
    return res_map;
  } else {
    const auto jkey = al_head(al_head(rem_jobs));
    return xal_st_fail_queued(
      al_tail(rem_jobs),
      reason,
      al_put(res_map, jkey, al_list(int64_t{-1}, "", al_cat("lean worker crashed: ", al_str(reason))))
    );
  }
}

/// Builds the live-worker PID membership set used to filter monitor `down` notices in xal-st-pool-loop.
[[nodiscard]] AlVal xal_st_init_live(auto pids, auto m) {
  if (al_is_null(pids)) {
    return m;
  } else {
    return xal_st_init_live(al_tail(pids), al_put(m, al_head(pids), true));
  }
}

/// Coordinator loop collecting Lean worker results, dispatching queued jobs, and draining monitored actor `down` notices before exit.
// effects: !actors
[[nodiscard]] AlVal xal_st_pool_loop(auto rem_jobs, auto pending, auto alive, auto res_map, auto active, auto live) {
  if ((pending <= int64_t{0}) && (alive <= int64_t{0})) {
    return res_map;
  } else {
    const auto msg = al_recv();
    if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("down"))) {
      const auto wpid = al_nth(int64_t{1}, msg);
      if (!(al_has(live, wpid))) {
        return xal_st_pool_loop(rem_jobs, pending, alive, res_map, active, live);
      } else {
        const auto reason = al_nth(int64_t{2}, msg);
        const auto jkey = al_get(active, wpid);
        const auto nlive = al_del(live, wpid);
        const auto nalive = al_fx_sub(alive, int64_t{1});
        if (al_is_null(jkey)) {
          return xal_st_pool_loop(rem_jobs, pending, nalive, res_map, active, nlive);
        } else {
          const auto nactive = al_if(al_has(active, wpid), [&]() { return al_del(active, wpid); }, [&]() { return active; });
          const auto nrmap = al_put(res_map, jkey, al_list(int64_t{-1}, "", al_cat("lean worker crashed: ", al_str(reason))));
          const auto npend = al_fx_sub(pending, int64_t{1});
          if ((npend <= int64_t{0}) && al_is_pair(rem_jobs)) {
            return xal_st_pool_loop(
              nullptr,
              int64_t{0},
              nalive,
              xal_st_fail_queued(rem_jobs, reason, nrmap),
              nactive,
              nlive
            );
          } else {
            return xal_st_pool_loop(rem_jobs, npend, nalive, nrmap, nactive, nlive);
          }
        }
      }
    } else if (al_is_pair(msg) && al_has(live, al_nth(int64_t{0}, msg))) {
      const auto wpid = al_nth(int64_t{0}, msg);
      const auto jkey = al_nth(int64_t{1}, msg);
      const auto ex = al_nth(int64_t{2}, msg);
      const auto nactive = al_if(al_has(active, wpid), [&]() { return al_del(active, wpid); }, [&]() { return active; });
      const auto nrmap = al_put(res_map, jkey, ex);
      if (al_is_null(rem_jobs)) {
        (void)(al_send(wpid, nullptr));
        return xal_st_pool_loop(nullptr, al_fx_sub(pending, int64_t{1}), alive, nrmap, nactive, live);
      } else {
        const auto njob = al_head(rem_jobs);
        const auto njkey = al_head(njob);
        (void)(al_send(wpid, njob));
        return xal_st_pool_loop(
          al_tail(rem_jobs),
          pending,
          alive,
          nrmap,
          al_put(nactive, wpid, njkey),
          live
        );
      }
    } else {
      return xal_st_pool_loop(rem_jobs, pending, alive, res_map, active, live);
    }
  }
}

/// Runs a batch of Lean kernel check files in parallel across up to `max-jobs` monitored worker actors.
// effects: (!actors !exec !try)
[[nodiscard]] AlVal xal_st_run_lean_pool(auto lean_bin, auto tmp_dir, auto jobs, auto max_jobs, auto threads, auto use_pre) {
  if (al_is_null(jobs)) {
    return AlMap{};
  } else {
    const auto nw = xal_min2(max_jobs, xal_proper_list_len(jobs));
    const auto pids = xal_st_spawn_lean_workers(al_self(), lean_bin, tmp_dir, threads, use_pre, nw, nullptr);
    const auto live0 = xal_st_init_live(pids, AlMap{});
    const auto [rem, pend, active] = xal_st_dispatch_init(pids, jobs, int64_t{0}, AlMap{});
    return xal_st_pool_loop(rem, pend, nw, AlMap{}, active, live0);
  }
}

/// Gathers all `(key path)` Lean execution jobs from prepared self-test suites tagged `'run`.
[[nodiscard]] AlVal xal_st_collect_jobs(auto preps, auto acc) {
  if (al_is_null(preps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(preps);
    if (al_eq(al_at_c<0>(p), al_sym("run"))) {
      return xal_st_collect_jobs(al_tail(preps), xal_rev_append(al_at_c<1>(p), acc));
    } else {
      return xal_st_collect_jobs(al_tail(preps), acc);
    }
  }
}

/// Places handwritten kernel checks under the same arbitrary interpretation as the extracted program; a local
/// coercion lets them write UTF-8 string literals `.str "abc"` for the byte lists the model carries.
// local
[[nodiscard]] std::string xal_st_lean_model_scope(std::string mod_name) {
  return al_cat("\nset_option linter.unusedSectionVars false\n", "local instance : Coe String (List UInt8) := ⟨", mod_name, ".aUtf8⟩\n", "variable [", mod_name, ".AValModel]\n", "local macro \"model_decide\" : tactic =>\n", "  `(tactic| first | rfl | decide +kernel | (apply of_decide_eq_true; with_unfolding_all rfl))\n");
}

/// Prepares the core live-kernel self-test covering maps, pure-Int companions, mutual recursion, and algebraic laws.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_live(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat("(defun env-put (env k v) (if (symbolp k) (map-put env k v) env))\n", "(defun env-get (env k) (if (symbolp k) (map-get env k) nil))\n", "(defun poly-factored (a b c) (* a (+ b c)))\n", "(defun poly-expanded (a b c) (+ (* a b) (* a c)))\n", "(defun list-rev-acc (xs acc)\n", "  (if (null xs) acc (list-rev-acc (cdr xs) (cons (car xs) acc))))\n", "(defun list-rev (xs) (list-rev-acc xs nil))\n", "(defun even-p (n) (if (<= n 0) t (odd-p (- n 1))))\n", "(defun odd-p (n) (if (<= n 0) nil (even-p (- n 1))))\n", "(bidi-law mul-distrib (x y z) (* x (+ y z)) (+ (* x y) (* x z)))\n", "(law sub-add-cancel (x y) (- (+ x y) y) x)\n", "(law car-cons (a b) (car (cons a b)) a)\n", "(law cdr-cons (a b) (cdr (cons a b)) b)\n", "(law append-nil-l (xs) (append nil xs) xs)\n", "(law if-true (a b) (if t a b) a)\n");
    const auto pres = xal_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program_opts(al_tail(pres), "SelfTest", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto lpath = al_cat(tmp_dir, "/live.lean");
        const auto extra_checks = al_cat("\n-- Live kernel theorem checks on extracted defs\n", "theorem st_poly_eq (a b c : Int) : SelfTest.poly_expanded_int a b c = SelfTest.poly_factored_int a b c := by\n", "  simp [SelfTest.poly_expanded_int, SelfTest.poly_factored_int, Int.mul_add]\n", "theorem st_env_same (env v : SelfTest.AVal) (s : String) : SelfTest.env_get (SelfTest.env_put env (.sym s) v) (.sym s) = v := by\n", "  cases env <;> simp [SelfTest.env_get, SelfTest.env_put]\n", "theorem st_even_4 : SelfTest.even_p 10 (.int 4) = SelfTest.aTrue := by rfl\n", "theorem st_rev_123 : SelfTest.list_rev 10 (SelfTest.aList [.int 1, .int 2, .int 3]) = SelfTest.aList [.int 3, .int 2, .int 1] := by rfl\n", "#print axioms SelfTest.law_mul_distrib\n", "#print axioms SelfTest.law_sub_add_cancel\n", "#print axioms SelfTest.law_car_cons\n", "#print axioms st_poly_eq\n", "#print axioms st_env_same\n");
        const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("SelfTest"), extra_checks);
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
        (void)(al_write_file(lpath, full_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("live", lpath)),
          std::vector<AlVal>{lpath, dcnt, lcnt, no_sorry_src},
        };
      }
    }
  }
}

/// Evaluates the Lean kernel output of the core live self-test and reports zero-sorry verification status.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_live(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("live-lean4-kernel");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("live-lean4-kernel", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto lcnt = al_at_c<2>(st);
    const auto no_sorry_src = al_at_c<3>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "live", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(no_sorry_src, [&]() -> AlVal { return no_sorry_ax; });
      }
    );
    return xal_st_report(
      "live-lean4-kernel",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 defuns=", al_str(dcnt), " lean_lines=", al_str(lcnt), " bin=", lean_bin); }, [&]() { return al_cat("rc=", al_str(rc), " err=", err, " out=", out); })
    );
  }
}

/// Prepares the typed self-test covering structs, `fdiv`/`fmod`, fixnum wrapping, UTF-8 indexing, and map equality.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_typed(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat("(defstruct tseg (a tfpt) (b tfpt))\n", "(defstruct tfpt (x f64) (y f64))\n", "(defstruct tpoint (x i64) (y i64))\n", "(defstruct tbox (val i64))\n", "(struct tpair (fst i64) (snd i64))\n", "(def nested-keys ()\n", "  (let* ((k (map 'a 1 'b 2)) (other (map 'b 2 'a 1))\n", "         (m (map k 7)) (updated (put m other 8)))\n", "    (list (get m other) (has m other) (len updated) (get updated k)\n", "          (len (del m other)) (length (member other (list k)))\n", "          (cdr (assoc other (list (cons k 7)))))))\n", "(defun tadd ((x i64) (y i64)) -> i64 (+ x y))\n", "(defun tdiv ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (/ a b))\n", "(defun tmod ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (mod a b))\n", "(defun safe-div ((a i64) (b i64)) -> i64 (if (= b 0) 0 (/ a b)))\n", "(defun tfxadd ((x i64) (y i64)) -> i64 (fx+ x y))\n", "(defun tplet (x) (let ((x 1) (y x)) (+ x y)))\n", "(defun tfpt-swap ((p tfpt)) -> tfpt (make-tfpt (tfpt-y p) (tfpt-x p)))\n", "(defun tclamp ((x i64) (lo i64) (hi i64)) -> i64 (if (< x lo) lo (if (> x hi) hi x)))\n", "(defun tin-range ((x i64) (lo i64) (hi i64)) -> bool (and (<= lo x) (<= x hi)))\n", "(defun-local tpt-sum ((p tpoint)) -> i64 (tadd (tpoint-x p) (tpoint-y p)))\n", "(def tpair-sum ((p tpair)) -> i64 (tadd (tpair-fst p) (tpair-snd p)))\n", "(def- short-demo (s xs)\n", "  (bind (a b) (values (len s) (byte s 0))\n", "    (let* ((m0 (map \"k\" a))\n", "           (m1 (put m0 \"b\" b))\n", "           (m2 (del m1 \"b\"))\n", "           (s1 (cat (sub s 0 2) (str (+ a (int 3))))))\n", "      (if (has m2 \"k\")\n", "        (list (get m2 \"k\") (at xs 0) (sym s1) (len (map)) (put xs 0 99))\n", "        nil))))\n");
    const auto pres = xal_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program_opts(al_tail(pres), "TypedTest", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto lpath = al_cat(tmp_dir, "/typed.lean");
        const auto has_doc = xal_str_contains_p(lean_code, "/-- Alien type: (x : Int) -> (y : Int) -> Int -/");
        const auto has_struct = xal_str_contains_p(lean_code, "structure Tpoint where");
        const auto has_box = xal_str_contains_p(lean_code, "structure Tbox where");
        const auto has_pair = xal_str_contains_p(lean_code, "structure Tpair where");
        const auto extra_checks = al_cat("\n-- Typed native Lean 4 kernel checks\n", "example : TypedTest.Tpoint := { x := 3, y := 4 }\n", "example : TypedTest.Tbox := { val := 42 }\n", "example : TypedTest.Tpair := { fst := 1, snd := 2 }\n", "theorem st_tadd_comm (x y : Int) : TypedTest.tadd_typed x y = TypedTest.tadd_typed y x := by\n", "  simp [TypedTest.tadd_typed]; omega\n", "theorem st_tclamp_bounds (x lo hi : Int) (h : lo <= hi) :\n", "    lo <= TypedTest.tclamp_typed x lo hi ∧ TypedTest.tclamp_typed x lo hi <= hi := by\n", "  simp [TypedTest.tclamp_typed]; split <;> (try split) <;> omega\n", "theorem st_tin_range (x lo hi : Int) : TypedTest.tin_range_typed x lo hi = true <-> (lo <= x ∧ x <= hi) := by\n", "  simp [TypedTest.tin_range_typed]\n", "theorem st_tpoint_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n", "    TypedTest.tpt_sum (TypedTest.make_tpoint (.int a) (.int b)) = .int (a + b) := by\n", "  have h1 : -9223372036854775808 ≤ a := by omega\n", "  have h2 : a ≤ 9223372036854775807 := by omega\n", "  have h3 : -9223372036854775808 ≤ b := by omega\n", "  have h4 : b ≤ 9223372036854775807 := by omega\n", "  simp [TypedTest.tpt_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n", "theorem st_tpair_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n", "    TypedTest.tpair_sum (TypedTest.make_tpair (.int a) (.int b)) = .int (a + b) := by\n", "  have h1 : -9223372036854775808 ≤ a := by omega\n", "  have h2 : a ≤ 9223372036854775807 := by omega\n", "  have h3 : -9223372036854775808 ≤ b := by omega\n", "  have h4 : b ≤ 9223372036854775807 := by omega\n", "  simp [TypedTest.tpair_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n", "theorem st_short_demo :\n", "    TypedTest.short_demo (.str \"ABC\") (.vec [.int 7]) =\n", "      TypedTest.aList [.int 3, .int 7, .sym \"ab6\", .int 0, .vec [.int 99]] := by\n", "  model_decide\n", "theorem st_fdiv_neg : TypedTest.tdiv_typed 7 (-2) = -4 ∧ TypedTest.tmod_typed 7 (-2) = -1 := by model_decide\n", "theorem st_safe_div : TypedTest.safe_div_typed 7 (-2) = -4 ∧ TypedTest.safe_div_typed 7 0 = 0 := by model_decide\n", "theorem st_div0_err : TypedTest.aDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aMod (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxMod (.int 7) (.int 0) = .err \"div0\" := by model_decide\n", "theorem st_i64vec_disjoint : TypedTest.aI64VecP (.vec [.str \"a\"]) = .nil ∧ TypedTest.aVecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = .nil ∧ TypedTest.aI64VecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = TypedTest.aTrue := by model_decide\n", "theorem st_neg_idx_set : TypedTest.aVecSet (.vec [.int 1, .int 2]) (.int (-1)) (.int 9) = .vec [.int 1, .int 9] ∧ TypedTest.aI64VecRef (TypedTest.aI64VecSet (TypedTest.aI64VecMake (.int 3) (.int 1)) (.int (-1)) (.int 7)) (.int (-1)) = .int 7 := by model_decide\n", "theorem st_i64vec_sum_exact : TypedTest.aI64VecSum (TypedTest.aI64VecFromList (TypedTest.aList [.int 1152921504606846975, .int 1])) = .int 1152921504606846976 := by model_decide\n", "open TypedTest in\n", "theorem st_f32_int_single_round :\n", "    aValToF32Bits (.int 9007199791611904) = 1509949440 ∧\n", "    aValToF32Bits (.int (-9007199791611905)) = 3657433089 ∧\n", "    aPut (aF32VecMake (.int 1) (.int 0)) (.int 0) (.int 9007199791611905) = .f32vec [1509949441] := by model_decide\n", "theorem st_utf8_bytes : TypedTest.aLen (.str \"\\u00e9\") = .int 2 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 0) = .int 195 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 1) = .int 169 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int (-1)) = .int 169 ∧ TypedTest.aSubstring (.str \"\\u00e9a\") (.int 0) (.int 2) = .str \"\\u00e9\" := by model_decide\n", "theorem st_eq_heap_err : TypedTest.aEq (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = .err \"eq-heap\" ∧ TypedTest.aEq (.int 1152921504606846976) (.int 1152921504606846976) = .err \"eq-bigint\" ∧ TypedTest.aEqual (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = TypedTest.aTrue := by simp\n", "theorem st_map_eq_order : TypedTest.aEqual (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"a\") (.int 1)) (.sym \"b\") (.int 2)) (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"b\") (.int 2)) (.sym \"a\") (.int 1)) = TypedTest.aTrue := by simp\n", "open TypedTest in\n", "theorem st_extracted_nested_keys : nested_keys = aList [.int 7, aTrue, .int 1, .int 8, .int 0, .int 1, .int 7] := by simp [nested_keys]\n", "#print axioms st_extracted_nested_keys\n", "theorem st_fx_bigint_err : TypedTest.aFxAdd (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" ∧ TypedTest.aFxLt (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" := by model_decide\n", "theorem st_fx_wrap : TypedTest.tfxadd_typed 1152921504606846975 1 = -1152921504606846976 := by model_decide\n", "theorem st_plet_par : TypedTest.tplet_int 10 = 11 := by rfl\n", "theorem st_at_str_byte : TypedTest.aAt (.str \"ABC\") (.int 0) = .int 65 ∧ TypedTest.aAt (.str \"ABC\") (.int (-1)) = .int 67 := by model_decide\n", "theorem st_map_overwrite_len : TypedTest.aMapLen (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.str \"k\") (.int 1)) (.str \"k\") (.int 2)) = .int 1 := by model_decide\n", "#print axioms st_tadd_comm\n", "#print axioms st_tclamp_bounds\n", "#print axioms st_tpoint_sum\n", "#print axioms st_tpair_sum\n", "#print axioms st_short_demo\n", "#print axioms st_fdiv_neg\n", "#print axioms st_safe_div\n", "#print axioms st_div0_err\n", "#print axioms st_i64vec_disjoint\n", "#print axioms st_neg_idx_set\n", "#print axioms st_i64vec_sum_exact\n", "#print axioms st_f32_int_single_round\n", "#print axioms st_utf8_bytes\n", "#print axioms st_eq_heap_err\n", "#print axioms st_map_eq_order\n", "#print axioms st_fx_bigint_err\n", "#print axioms st_fx_wrap\n", "#print axioms st_plet_par\n", "#print axioms st_at_str_byte\n", "#print axioms st_map_overwrite_len\n");
        const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("TypedTest"), extra_checks);
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
        (void)(al_write_file(lpath, full_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("typed", lpath)),
          std::vector<AlVal>{
            lpath,
            dcnt,
            lcnt,
            has_doc,
            has_struct,
            has_box,
            has_pair,
            no_sorry_src,
          },
        };
      }
    }
  }
}

/// Verifies Lean kernel acceptance, emitted doc/structure signatures, and zero-sorry status for the typed suite.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_typed(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("typed-lean4-kernel");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("typed-lean4-kernel", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto lcnt = al_at_c<2>(st);
    const auto has_doc = al_at_c<3>(st);
    const auto has_struct = al_at_c<4>(st);
    const auto has_box = al_at_c<5>(st);
    const auto has_pair = al_at_c<6>(st);
    const auto no_sorry_src = al_at_c<7>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "typed", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          has_doc,
          [&]() -> AlVal {
            return al_and(
              has_struct,
              [&]() -> AlVal {
                return al_and(
                  has_box,
                  [&]() -> AlVal {
                    return al_and(
                      has_pair,
                      [&]() -> AlVal {
                        return al_and(no_sorry_src, [&]() -> AlVal { return no_sorry_ax; });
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
    return xal_st_report(
      "typed-lean4-kernel",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 typed_defuns=", al_str(dcnt), " lean_lines=", al_str(lcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " has_doc=", (al_truthy(has_doc) ? "t" : "nil"), " has_struct=", (al_truthy(has_struct) ? "t" : "nil"), " has_box=", (al_truthy(has_box) ? "t" : "nil"), " has_pair=", (al_truthy(has_pair) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Prepares the contract auto-proof self-test covering 11 `requires`/`ensures` theorems over ints, lists, and `i64-vec`.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_contracts(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n", "  (requires (<= lo hi))\n", "  (ensures (and (>= result lo) (<= result hi)))\n", "  (if (< x lo) lo (if (> x hi) hi x)))\n", "(def abs-val ((x i64)) -> i64\n", "  (ensures (>= result 0))\n", "  (if (< x 0) (- 0 x) x))\n", "(def max2 ((a i64) (b i64)) -> i64\n", "  (ensures (and (>= result a) (>= result b)))\n", "  (if (>= a b) a b))\n", "(def half-nonneg ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (ensures (>= result 0))\n", "  (/ n 2))\n", "(def plet-contract ((x i64)) -> i64\n", "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n", "  (let ((x 1) (y x)) (+ x y)))\n", "(def sum-pos ((v i64-vec)) -> i64\n", "  (ensures (>= (i64-vec-len v) 0))\n", "  (i64-vec-sum v))\n", "(def make-len ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 33554432)))\n", "  (ensures (= result n))\n", "  (i64-vec-len (i64-vec-make n 7)))\n", "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n", "  (requires (and (>= i 0) (< i (i64-vec-len v))))\n", "  (ensures (= result (i64-vec-len v)))\n", "  (i64-vec-len (i64-vec-set v i x)))\n", "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n", "  (requires (> (i64-vec-len v) 0))\n", "  (ensures (= result x))\n", "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n", "(def list-nonneg ((xs (list i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (length xs))\n", "(def list-empty-len ((xs (list i64))) -> i64\n", "  (requires (null xs))\n", "  (ensures (= result 0))\n", "  (len xs))\n", "(def vec-smoke ((xs i64-vec) (_fv f64-vec)) -> i64\n", "  (+ (i64-vec-len xs) (i64-vec-sum xs)))\n", "(def vec-ops-smoke ()\n", "  (let* ((v0 (i64-vec-make 3 9223372036854775807))\n", "         (v1 (i64-vec-set v0 1 -9223372036854775808))\n", "         (v2 (i64-vec-from-list '(1 -9223372036854775808 9223372036854775807))))\n", "    (list (i64-vecp v1) (i64-vec-ref v1 1) (i64-vec-sum v2))))\n");
    const auto pres = xal_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program_opts(al_tail(pres), "ContractsTest", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto lpath = al_cat(tmp_dir, "/contracts.lean");
        const auto has_clamp = xal_str_contains_p(lean_code, "theorem clamp_spec");
        const auto has_abs = xal_str_contains_p(lean_code, "theorem abs_val_spec");
        const auto has_max2 = xal_str_contains_p(lean_code, "theorem max2_spec");
        const auto has_half = xal_str_contains_p(lean_code, "theorem half_nonneg_spec");
        const auto has_plet = xal_str_contains_p(lean_code, "theorem plet_contract_spec");
        const auto has_sumpos = xal_str_contains_p(lean_code, "theorem sum_pos_spec");
        const auto has_makelen = xal_str_contains_p(lean_code, "theorem make_len_spec");
        const auto has_setlen = xal_str_contains_p(lean_code, "theorem set_len_spec");
        const auto has_refset = xal_str_contains_p(lean_code, "theorem ref_set_same_spec");
        const auto has_listnn = xal_str_contains_p(lean_code, "theorem list_nonneg_spec");
        const auto has_listemp = xal_str_contains_p(lean_code, "theorem list_empty_len_spec");
        const auto has_axioms = xal_str_contains_p(lean_code, "#print axioms clamp_spec");
        const auto extra_checks = al_cat("\n-- Contract auto-proof axiom verification\n", "#print axioms ContractsTest.clamp_spec\n", "#print axioms ContractsTest.abs_val_spec\n", "#print axioms ContractsTest.max2_spec\n", "#print axioms ContractsTest.half_nonneg_spec\n", "#print axioms ContractsTest.plet_contract_spec\n", "#print axioms ContractsTest.sum_pos_spec\n", "#print axioms ContractsTest.make_len_spec\n", "#print axioms ContractsTest.set_len_spec\n", "#print axioms ContractsTest.ref_set_same_spec\n", "#print axioms ContractsTest.list_nonneg_spec\n", "#print axioms ContractsTest.list_empty_len_spec\n", "theorem st_vec_smoke : ContractsTest.vec_smoke (ContractsTest.aI64VecFromList (ContractsTest.aList [.int 1, .int 2, .int 3])) (.f64vec []) = .int 9 := by rfl\n");
        const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("ContractsTest"), extra_checks);
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
        (void)(al_write_file(lpath, full_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("contracts", lpath)),
          std::vector<AlVal>{
            lpath,
            dcnt,
            lcnt,
            has_clamp,
            has_abs,
            has_max2,
            has_half,
            has_plet,
            has_sumpos,
            has_makelen,
            has_setlen,
            has_refset,
            has_listnn,
            has_listemp,
            has_axioms,
            no_sorry_src,
          },
        };
      }
    }
  }
}

/// Verifies all 11 auto-proved `_spec` theorems pass Lean with zero `sorryAx` and zero warnings.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_contracts(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("contracts-lean4-auto-proof");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("contracts-lean4-auto-proof", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto lcnt = al_at_c<2>(st);
    const auto has_clamp = al_at_c<3>(st);
    const auto has_abs = al_at_c<4>(st);
    const auto has_max2 = al_at_c<5>(st);
    const auto has_half = al_at_c<6>(st);
    const auto has_plet = al_at_c<7>(st);
    const auto has_sumpos = al_at_c<8>(st);
    const auto has_makelen = al_at_c<9>(st);
    const auto has_setlen = al_at_c<10>(st);
    const auto has_refset = al_at_c<11>(st);
    const auto has_listnn = al_at_c<12>(st);
    const auto has_listemp = al_at_c<13>(st);
    const auto has_axioms = al_at_c<14>(st);
    const auto no_sorry_src = al_at_c<15>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "contracts", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto no_warn = xal_st_no_warn_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          has_clamp,
          [&]() -> AlVal {
            return al_and(
              has_abs,
              [&]() -> AlVal {
                return al_and(
                  has_max2,
                  [&]() -> AlVal {
                    return al_and(
                      has_half,
                      [&]() -> AlVal {
                        return al_and(
                          has_plet,
                          [&]() -> AlVal {
                            return al_and(
                              has_sumpos,
                              [&]() -> AlVal {
                                return al_and(
                                  has_makelen,
                                  [&]() -> AlVal {
                                    return al_and(
                                      has_setlen,
                                      [&]() -> AlVal {
                                        return al_and(
                                          has_refset,
                                          [&]() -> AlVal {
                                            return al_and(
                                              has_listnn,
                                              [&]() -> AlVal {
                                                return al_and(
                                                  has_listemp,
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      has_axioms,
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          no_sorry_src,
                                                          [&]() -> AlVal {
                                                            return al_and(no_sorry_ax, [&]() -> AlVal { return no_warn; });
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
    return xal_st_report(
      "contracts-lean4-auto-proof",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 theorems=11 defuns=", al_str(dcnt), " lean_lines=", al_str(lcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " clamp=", (al_truthy(has_clamp) ? "t" : "nil"), " abs=", (al_truthy(has_abs) ? "t" : "nil"), " max2=", (al_truthy(has_max2) ? "t" : "nil"), " half=", (al_truthy(has_half) ? "t" : "nil"), " plet=", (al_truthy(has_plet) ? "t" : "nil"), " sumpos=", (al_truthy(has_sumpos) ? "t" : "nil"), " makelen=", (al_truthy(has_makelen) ? "t" : "nil"), " setlen=", (al_truthy(has_setlen) ? "t" : "nil"), " refset=", (al_truthy(has_refset) ? "t" : "nil"), " listnn=", (al_truthy(has_listnn) ? "t" : "nil"), " listemp=", (al_truthy(has_listemp) ? "t" : "nil"), " axioms=", (al_truthy(has_axioms) ? "t" : "nil"), " no_sorry=", (al_truthy(no_sorry_src) ? "t" : "nil"), " no_warn=", (al_truthy(no_warn) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Prepares the inductive ADT self-test verifying `Expr` emission, structural recursion, `t`/`else` wildcards, and `_spec`.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_adt(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit n) n)\n", "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n", "(def size-expr ((e Expr)) -> i64\n", "  (ensures (>= result 1))\n", "  (match e\n", "    ((Lit _) 1)\n", "    ((Add a b) (+ 1 (+ (size-expr a) (size-expr b))))))\n", "(def is-lit ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit _) 1)\n", "    (t 0)))\n", "(def is-add ((e Expr)) -> i64\n", "  (match e\n", "    ((Add _ _) 1)\n", "    (else 0)))\n", "(def sample-expr () -> Expr\n", "  (Add (Lit 2) (Lit 3)))\n");
    const auto pres = xal_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program_opts(al_tail(pres), "AdtTest", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto lpath = al_cat(tmp_dir, "/adt.lean");
        const auto has_ind = xal_str_contains_p(lean_code, "inductive Expr");
        const auto has_eval = xal_str_contains_p(lean_code, "def eval_expr_typed");
        const auto has_spec = xal_str_contains_p(lean_code, "theorem size_expr_spec");
        const auto extra_checks = al_cat("\n-- Live ADT inductive + structural induction kernel checks\n", "theorem st_eval_expr_typed : AdtTest.eval_expr_typed AdtTest.sample_expr_typed = 5 := by rfl\n", "theorem st_eval_expr_aval : AdtTest.eval_expr 10 AdtTest.sample_expr = .int 5 := by rfl\n", "theorem st_size_expr_typed : AdtTest.size_expr_typed (.add (.lit 1) (.add (.lit 2) (.lit 3))) = 5 := by rfl\n", "theorem st_wild_t : AdtTest.is_lit_typed AdtTest.sample_expr_typed = 0 ∧ AdtTest.is_lit AdtTest.sample_expr = .int 0 := by model_decide\n", "theorem st_wild_else : AdtTest.is_add_typed (.lit 9) = 0 ∧ AdtTest.is_add (.vec [.err \"__data_4:expr:lit\", .int 9]) = .int 0 := by model_decide\n", "#print axioms AdtTest.size_expr_spec\n", "#print axioms st_eval_expr_typed\n", "#print axioms st_eval_expr_aval\n", "#print axioms st_wild_t\n", "#print axioms st_wild_else\n");
        const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("AdtTest"), extra_checks);
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
        (void)(al_write_file(lpath, full_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("adt", lpath)),
          std::vector<AlVal>{lpath, dcnt, lcnt, has_ind, has_eval, has_spec, no_sorry_src},
        };
      }
    }
  }
}

/// Verifies Lean kernel acceptance and zero-sorry proofs for the inductive ADT self-test.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_adt(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("adt-inductive-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("adt-inductive-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto lcnt = al_at_c<2>(st);
    const auto has_ind = al_at_c<3>(st);
    const auto has_eval = al_at_c<4>(st);
    const auto has_spec = al_at_c<5>(st);
    const auto no_sorry_src = al_at_c<6>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "adt", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          has_ind,
          [&]() -> AlVal {
            return al_and(
              has_eval,
              [&]() -> AlVal {
                return al_and(
                  has_spec,
                  [&]() -> AlVal {
                    return al_and(no_sorry_src, [&]() -> AlVal { return no_sorry_ax; });
                  }
                );
              }
            );
          }
        );
      }
    );
    return xal_st_report(
      "adt-inductive-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 inductive=Expr defuns=", al_str(dcnt), " lean_lines=", al_str(lcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " ind=", (al_truthy(has_ind) ? "t" : "nil"), " eval=", (al_truthy(has_eval) ? "t" : "nil"), " spec=", (al_truthy(has_spec) ? "t" : "nil"), " no_sorry=", (al_truthy(no_sorry_src) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Prepares the `decreases` self-test with valid `termination_by`/`fun_induction` proofs plus a non-terminating negative.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_decreases(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat("(def sum-to ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 0))\n", "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n", "(def double-down ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (= result (* 2 n)))\n", "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n", "(def fact ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 1))\n", "  (if (<= n 0) 1 (* n (fact (- n 1)))))\n");
    const auto buggy_src = al_cat("(def buggy-rec ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 0))\n", "  (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))\n");
    const auto pres = xal_parse_lisp(src);
    const auto bpres = xal_parse_lisp(buggy_src);
    if (al_is_null(al_head(pres)) || al_is_null(al_head(bpres))) {
      return std::vector<AlVal>{
        al_sym("done"),
        nullptr,
        al_if(al_is_null(al_head(pres)), [&]() { return al_tail(pres); }, [&]() { return al_tail(bpres); }),
      };
    } else {
      const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program_opts(al_tail(pres), "DecTest", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto [bok, blean_code, _bdc, _blc] = xal_translate_program_opts(al_tail(bpres), "BuggyTest", use_pre);
        if (al_is_null(bok)) {
          return std::vector<AlVal>{al_sym("done"), nullptr, blean_code};
        } else {
          const auto lpath = al_cat(tmp_dir, "/decreases.lean");
          const auto bpath = al_cat(tmp_dir, "/decreases_invalid.lean");
          const auto has_term = xal_str_contains_p(lean_code, "termination_by");
          const auto has_sum = xal_str_contains_p(lean_code, "theorem sum_to_spec");
          const auto has_dbl = xal_str_contains_p(lean_code, "theorem double_down_spec");
          const auto has_fact = xal_str_contains_p(lean_code, "theorem fact_spec");
          const auto extra_checks = al_cat("\n-- Live recursive termination_by + fun_induction kernel checks\n", "theorem st_sum_to_5 : DecTest.sum_to_typed 5 = 15 := by simp [DecTest.sum_to_typed]\n", "theorem st_double_down_4 : DecTest.double_down_typed 4 = 8 := by simp [DecTest.double_down_typed]\n", "theorem st_fact_5 : DecTest.fact_typed 5 = 120 := by simp [DecTest.fact_typed]\n", "#print axioms DecTest.sum_to_spec\n", "#print axioms DecTest.double_down_spec\n", "#print axioms DecTest.fact_spec\n");
          const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("DecTest"), extra_checks);
          const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
          (void)(al_write_file(lpath, full_lean));
          (void)(al_write_file(bpath, blean_code));
          return std::vector<AlVal>{
            al_sym("run"),
            al_list(al_list("decreases", lpath), al_list("decreases_invalid", bpath)),
            std::vector<AlVal>{
              lpath,
              bpath,
              dcnt,
              lcnt,
              has_term,
              has_sum,
              has_dbl,
              has_fact,
              no_sorry_src,
            },
          };
        }
      }
    }
  }
}

/// Verifies that valid `decreases` proofs pass Lean and that the non-terminating negative is rejected by the kernel.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_decreases(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("recursive-decreases-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("recursive-decreases-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto bpath = al_at_c<1>(st);
    const auto dcnt = al_at_c<2>(st);
    const auto lcnt = al_at_c<3>(st);
    const auto has_term = al_at_c<4>(st);
    const auto has_sum = al_at_c<5>(st);
    const auto has_dbl = al_at_c<6>(st);
    const auto has_fact = al_at_c<7>(st);
    const auto no_sorry_src = al_at_c<8>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "decreases", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto bex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "decreases_invalid", bpath, use_pre);
    const auto brc = al_nth(int64_t{0}, bex);
    const auto bdiag = al_cat(al_nth(int64_t{1}, bex), "\n", al_nth(int64_t{2}, bex));
    const auto buggy_rejected = al_and(
      (brc == int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          xal_str_contains_p(bdiag, "could not synthesize default value for parameter '_h_req0'"),
          [&]() -> AlVal {
            return (!al_is_null(xal_st_err_lines(bdiag)));
          }
        );
      }
    );
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          has_term,
          [&]() -> AlVal {
            return al_and(
              has_sum,
              [&]() -> AlVal {
                return al_and(
                  has_dbl,
                  [&]() -> AlVal {
                    return al_and(
                      has_fact,
                      [&]() -> AlVal {
                        return al_and(
                          no_sorry_src,
                          [&]() -> AlVal {
                            return al_and(no_sorry_ax, [&]() -> AlVal { return buggy_rejected; });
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
    return xal_st_report(
      "recursive-decreases-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 theorems=3 buggy_rejected=t defuns=", al_str(dcnt), " lean_lines=", al_str(lcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " brc=", al_str(brc), " term=", (al_truthy(has_term) ? "t" : "nil"), " sum=", (al_truthy(has_sum) ? "t" : "nil"), " dbl=", (al_truthy(has_dbl) ? "t" : "nil"), " fact=", (al_truthy(has_fact) ? "t" : "nil"), " no_sorry=", (al_truthy(no_sorry_src) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Build the positive hardening fixture used for both unboxed and AVal kernel checks.
// local
[[nodiscard]] std::string xal_st_hardening_positive_src() {
  return al_cat("(data Option (NoneV) (SomeV (x i64)))\n", "(def unwrap-or ((o Option) (d i64)) -> i64\n", "  (match o (NoneV d) ((SomeV v) v)))\n", "(def nonrec-inc ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (ensures (>= result 1))\n", "  (+ n 1))\n", "(def call-nonrec ((x i64)) -> i64\n", "  (if (>= x 0) (nonrec-inc x) 0))\n", "(def mb ((x i64)) -> i64\n", "  (ensures (>= result 0))\n", "  (match (< x 1) (nil 0) (t 1)))\n", "(def mb-aval (b)\n", "  (match b (t 1) (_ 0)))\n", "(def match-or ((x i64)) -> i64\n", "  (ensures (or (= result 10) (= result 0)))\n", "  (match x ((or 1 2) 10) (_ 0)))\n", "(def match-or-nested (p)\n", "  (match p ((cons (or 1 2) y) y) (_ 0)))\n", "(def hy-temp ((__xal_m i64)) -> i64\n", "  (match __xal_m (1 (+ __xal_m 10)) (_ __xal_m)))\n", "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n", "(def cond-else ((else bool)) -> i64\n", "  (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n", "(data WrapE (WrapElse (item i64)))\n", "(def else-pat ((w WrapE)) -> i64\n", "  (let ((else 1)) (match w ((WrapElse else) else))))\n", "(def else-pat-id ((n i64)) -> i64\n", "  (ensures (= result n)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n", "(def else-top ((n i64)) -> i64\n", "  (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n", "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n", "(data Wr10 (Wr10c (w W10)))\n", "(def or-nested-bind ((v Wr10)) -> i64\n", "  (let ((x 1)) (match v ((Wr10c (or (A10 x) (B10 x))) x) (_ 0))))\n", "(def or-direct-bind ((w W10)) -> i64\n", "  (let ((x 1)) (match w ((or (A10 x) (B10 x)) x) (C10 0))))\n", "(def guarded-or-disjoint ((e W10)) -> i64\n", "  (match e ((or (A10 x) (B10 x)) :when (> x 0) x) (_ 0)))\n", "(def hy-local ((x-y i64)) -> i64\n", "  (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n", "(def hy-contract ((a-b i64)) -> i64\n", "  (ensures (let ((a_b 16)) (= result a-b))) a-b)\n", "(def f-kw ((noncomputable i64) (exists i64) (forall i64)) -> i64\n", "  (ensures (= result (+ noncomputable (+ exists forall))))\n", "  (+ noncomputable (+ exists forall)))\n", "(def res-inc ((result i64)) -> i64\n", "  (requires (>= result 0))\n", "  (ensures (>= result 1))\n", "  (+ result 1))\n", "(def proc-item ((x i64)) -> i64\n", "  (requires (>= x 0))\n", "  (ensures (>= result 1))\n", "  (+ x 1))\n", "(def call-proc-item ((x i64)) -> i64\n", "  (if (>= x 0) (proc-item x) 1))\n", "(def ok-i32-quoted () -> i64\n", "  (ensures (= result 3)) (i32-vec-len (i32-vec-from-list '(1 2 3))))\n", "(def ok-u8-quoted () -> i64\n", "  (ensures (= result 2)) (u8-vec-len (u8-vec-from-list '(7 255))))\n");
}

/// Build the rejected hardening fixtures for contract, vector, shadowing, and naming checks.
// local
[[nodiscard]] std::vector<std::string> xal_st_hardening_negative_srcs() {
  return std::vector<std::string>{
    "(defun bad-ens (x) (ensures (= result x)) x)",
    "(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
    "(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
    "(def bad-req-untyped (x) (requires (> x 0)) x)",
    "(def bad-bool-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
    "(def bad-bool-eqt ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
    "(def bad-bool-eqt2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-g ((x bool)) -> i64 (bad-bool-eqt2 x))",
    "(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
    "(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
    "(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
    "(def bad-bool-and ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
    "(def bad-bool-or ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
    "(struct bcfg (flag bool)) (def bad-bool-structeq ((a bcfg) (b bcfg)) -> bool (ensures (not result)) (equal a b))",
    "(def need-pos ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (>= result 1)) (+ x 1)) (def bad-untyped-caller () (need-pos -5))",
    "(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
    "(def mod0 ((x i64)) -> i64 (mod x 0))",
    "(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
    "(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
    "(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
    "(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
    "(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
    "(def bad-order ((s str)) -> str (requires (<= s s)) s)",
    "(def bad-measure ((s str)) -> str (decreases s) s)",
    "(data bad-data (cons (a i64) (b i64)))",
    "(def bad-truth (t) t)",
    "(def bad-default () (cond (else 0)))",
    "(def + ((x i64) (y i64)) -> i64 x)",
    "(def local-call (+ x) (+ x 1))",
    "(def local-let (x) (let ((+ x)) (+ x 1)))",
    "(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
    "(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
    "(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
    "(defstruct My-Pt (x i64)) (defstruct My_Pt (y i64))",
    "(data Option (NoneV) (SomeV (x i64))) (data Option-Val (Ov))",
    "(data Foo (Var-A)) (data Bar (Var_A))",
    "(defun my-fn (x) x) (defun my_fn (y) y)",
    "(defun dup-p (a-b a_b) (+ a-b a_b))",
    "(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
    "(defun match-san-dup (e) (match e ((cons a-b a_b) a-b) (_ 0)))",
    "(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
    "(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
    "(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
    "(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
    "(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
    "(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
    "(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
    "(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
    "(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
    "(def bad-iv-list () (i64-vec-from-list '(-9223372036854775809)))",
    "(def bad-iv-quoted () (i64-vec-from-list '((+ 1 2))))",
    "(def bad-i32-quoted () -> i64 (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '((+ 1 2)))))",
    "(def bad-u8-quoted () -> i64 (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '((+ 1 2)))))",
    "(def bad-f32-quoted () -> i64 (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '((+ 1 2)))))",
    "(def bad-i32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '(x))))",
    "(def bad-u8-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '(x))))",
    "(def bad-f32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '(x))))",
    "(def proc-wait ((x i64)) -> i64 x) (def use-pw () -> i64 (proc-wait 1))",
    "(def use-pr ((h i64)) (proc-read-line h))",
    "(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
    "(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
    "(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
    "(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
    "(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
    "(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
    "(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
    "(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
    "(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
    "(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
    "(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
    "(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
    "(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
    "(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
    "(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
    "(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
    "(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
    "(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
    "(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
    "(def bad-parlet1b ((v i32-vec) (w i32-vec)) -> i64 (let ((v w) (m (i32-vec-len v))) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
    "(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
    "(def bad-parlet2b ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
    "(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
    "(def bad-parlet1-par ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (par-let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
    "(def bad-parlet-typed ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x str) n)) 0))",
    "(def bad-parlet-unknown ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x BogusTy) n)) 0))",
    "(def bad-parlet-dup ((n i64)) -> i64 (par-let ((x 1) (x 2)) x))",
    "(def bad-let-dup ((n i64)) -> i64 (let ((x 1) (x 2)) x))",
    "(def bad-parlet-bogus-untyped () (par-let (((x BogusTy) 123)) (+ x 1)))",
    "(def bad-parlet-bang-i64 ((n i64)) -> i64 (par-let (((x !i64) n)) x))",
    "(def bad-parlet-bang-i64-c ((n i64)) -> i64 (ensures (= result 1)) (par-let (((y !i64) 1)) y))",
    "(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
    "(data Opt4 (None4) (Some4 (v i64))) (def bad-or-t2 ((x Opt4)) -> i64 (match x ((or None4 t) 1) ((Some4 v) v)))",
    "(data Opt5 (None5) (Some5 (v i64))) (def bad-or-else ((x Opt5)) -> i64 (match x ((or None5 else) 1)))",
    "(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
    "(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
    "(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((x 1)) (match v ((Wr8c (or (A8 x) (B8 y))) x) (_ 1))))",
    "(def bad-or-empty (p) (match p ((cons (or) y) y) (_ 0)))",
  };
}

/// Prepares the hardening self-test rejecting unsafe contracts/vectors/shadowing/collisions and proving hygiene positives.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_hardening(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto reject_srcs = xal_st_hardening_negative_srcs();
    const auto all_rej = xal_st_all_rejected_p(reject_srcs);
    const auto rej_cnt = xal_proper_list_len(reject_srcs);
    const auto good_src = xal_st_hardening_positive_src();
    const auto pres = xal_parse_lisp(good_src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, dcnt, _lcnt] = xal_translate_program_opts(al_tail(pres), "HardTest", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto lpath = al_cat(tmp_dir, "/hardening.lean");
        const auto has_opt = xal_str_contains_p(lean_code, "inductive OptionVal");
        const auto has_bool_true = xal_str_contains_p(lean_code, "| true => 1");
        const auto has_res_binder = xal_str_contains_p(lean_code, "let __xal_result := res_inc_typed __xal_var_result");
        const auto extra_checks = al_cat("\n-- Hardening F1/F2/F5/F6/F7 + W4 checks\n", "theorem st_neg_vec_ref : HardTest.aVecRef (.vec [.int 10, .int 20]) (.int (-1)) = .int 20 ∧ HardTest.aVecRef (.vec [.int 10]) (.int (-2)) = .nil := by model_decide\n", "theorem st_mb_true : HardTest.mb_typed 0 = 1 ∧ HardTest.mb_typed 5 = 0 := by model_decide\n", "theorem st_mb_aval_strict : HardTest.mb_aval (.int 5) = .int 0 ∧ HardTest.mb_aval HardTest.aTrue = .int 1 := by model_decide\n", "theorem st_match_or : HardTest.match_or_typed 1 = 10 ∧ HardTest.match_or_typed 2 = 10 ∧ HardTest.match_or_typed 3 = 0 ∧ HardTest.match_or (.int 2) = .int 10 ∧ HardTest.match_or (.int 3) = .int 0 := by model_decide\n", "theorem st_match_or_nested : HardTest.match_or_nested (.pair (.int 2) (.int 42)) = .int 42 ∧ HardTest.match_or_nested (.pair (.int 9) (.int 42)) = .int 0 := by model_decide\n", "theorem st_hy_temp : HardTest.hy_temp_typed 1 = 11 ∧ HardTest.hy_temp (.int 1) = .int 11 := by model_decide\n", "theorem st_hy_local : HardTest.hy_local_typed 7 = 7 ∧ HardTest.hy_local (.int 7) = .int 7 ∧ HardTest.hy_local_int 7 = 7 := by model_decide\n", "#print axioms HardTest.hy_contract_spec\n", "#print axioms HardTest.string_identity_spec\n", "theorem st_cond_else : HardTest.cond_else_typed false = 0 ∧ HardTest.cond_else .nil = .int 0 := by model_decide\n", "theorem st_else_pat : HardTest.else_pat_typed (.wrapelse 99) = 99 ∧ HardTest.else_pat (.vec [.err \"__data_5:wrape:wrapelse\", .int 99]) = .int 99 := by model_decide\n", "#print axioms HardTest.else_pat_id_spec\n", "#print axioms HardTest.else_top_spec\n", "theorem st_or_nested_bind : HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:a10\", .int 5]]) = .int 5 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:b10\", .int 6]]) = .int 6 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:c10\"]]) = .int 0 := by model_decide\n", "theorem st_or_direct_bind : HardTest.or_direct_bind_typed (.a10 5) = 5 ∧ HardTest.or_direct_bind_typed (.b10 6) = 6 ∧ HardTest.or_direct_bind_typed .c10 = 0 := by model_decide\n", "theorem st_guarded_or_disjoint : HardTest.guarded_or_disjoint_typed (.a10 5) = 5 ∧ HardTest.guarded_or_disjoint_typed (.b10 (-2)) = 0 ∧ HardTest.guarded_or_disjoint_typed (.b10 3) = 3 := by model_decide\n", "#print axioms HardTest.cond_else_spec\n", "#print axioms HardTest.nonrec_inc_spec\n", "#print axioms HardTest.mb_spec\n", "#print axioms HardTest.match_or_spec\n", "#print axioms HardTest.f_kw_spec\n", "#print axioms HardTest.res_inc_spec\n", "#print axioms HardTest.proc_item_spec\n", "#print axioms HardTest.ok_i32_quoted_spec\n", "#print axioms HardTest.ok_u8_quoted_spec\n", "theorem st_proc_item : HardTest.call_proc_item_typed 4 = 5 ∧ HardTest.call_proc_item_typed (-3) = 1 := by model_decide\n");
        const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("HardTest"), extra_checks);
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
        (void)(al_write_file(lpath, full_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("hardening", lpath)),
          std::vector<AlVal>{
            lpath,
            dcnt,
            all_rej,
            rej_cnt,
            has_opt,
            has_bool_true,
            has_res_binder,
            no_sorry_src,
          },
        };
      }
    }
  }
}

/// Evaluates negative rejections and live Lean kernel proofs for the F1–F7/W4 hardening suite.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_hardening(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("hardening-f1-f7-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("hardening-f1-f7-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto all_rej = al_at_c<2>(st);
    const auto rej_cnt = al_at_c<3>(st);
    const auto has_opt = al_at_c<4>(st);
    const auto has_bool_true = al_at_c<5>(st);
    const auto has_res_binder = al_at_c<6>(st);
    const auto no_sorry_src = al_at_c<7>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "hardening", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto pass = al_and(
      all_rej,
      [&]() -> AlVal {
        return al_and(
          (rc == int64_t{0}),
          [&]() -> AlVal {
            return al_and(
              has_opt,
              [&]() -> AlVal {
                return al_and(
                  has_bool_true,
                  [&]() -> AlVal {
                    return al_and(
                      has_res_binder,
                      [&]() -> AlVal {
                        return al_and(no_sorry_src, [&]() -> AlVal { return no_sorry_ax; });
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
    return xal_st_report(
      "hardening-f1-f7-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 rejected=", al_str(rej_cnt), " defuns=", al_str(dcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " rej=", (al_truthy(all_rej) ? "t" : "nil"), " opt=", (al_truthy(has_opt) ? "t" : "nil"), " btrue=", (al_truthy(has_bool_true) ? "t" : "nil"), " resb=", (al_truthy(has_res_binder) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Build the positive extraction fixture for module, generic, guard, and packed-vector parity.
// local
[[nodiscard]] std::string xal_st_sprint234_positive_src() {
  return al_cat("(module math\n", "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n", "  (data (Option a) (None) (Some (val a)))\n", "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n", "  (struct (Box a) (val a))\n", "  (def add-pos ((a i64 (> a 0)) (b i64 (> b 0))) -> (i64 (> result 0))\n", "    (+ a b))\n", "  (def box-id ((b (Box i64))) -> (Box i64)\n", "    (make-Box (Box-val b)))\n", "  (law add-zero (x) (+ x 0) x)\n", "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n", "(module app\n", "  (import math :as m :only (add-pos))\n", "  (export bumped)\n", "  (def bumped ((x i64 (> x 0))) -> (i64 (>= result 2))\n", "    (m/add-pos x 1)))\n", "(import math)\n", "(import app :only (bumped))\n", "(def io-logger ((msg str)) -> i64 (!io !fs-ro)\n", "  (print msg)\n", "  0)\n", "(def dyn-wrapper ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n", "  (funcall f x))\n", "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n", "  (match o\n", "    (None d)\n", "    ((Some n) :when (> n 0) n)\n", "    ((Some _) 0)))\n", "(def nested-res ((flag bool) (x i64)) -> (Option (Box i64))\n", "  (if flag (Some (make-Box x)) (None)))\n", "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n", "  (match x\n", "    (v :when (> v 10) (* v 2))\n", "    (v :when (> v 0) v)\n", "    (_ 0)))\n", "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n", "  (match x\n", "    ((or 1 2) :when (> x 0) (+ x 10))\n", "    (_ 1)))\n", "(def arena-uniq-demo ((xs !i64-vec) (ys !i32-vec) (zs !u8-vec)) -> (i64 (>= result 0))\n", "  (requires (= (i64-vec-len xs) 2) (> (i64-vec-ref xs 0) 0) (> (i64-vec-ref xs 1) 0))\n", "  (with-arena\n", "    (let* ((a (i64-vec-ref xs 0))\n", "           (b (i64-vec-ref xs 1))\n", "           (d (+ (i32-vec-len ys) (u8-vec-len zs))))\n", "      (+ (+ a b) d))))\n", "(def str-len-ok ((s str)) -> (i64 (>= result 0)) (len s))\n", "(def box-str-len ((b (Box str))) -> (i64 (>= result 0))\n", "  (str-len-ok (Box-val b)))\n", "(def packed-aval-smoke (dummy)\n", "  (let* ((fv0 (f32-vec-make 2 3))\n", "         (fv1 (f32-vec-set fv0 1 4))\n", "         (iv0 (i32-vec-make 2 10))\n", "         (iv1 (i32-vec-add iv0 (i32-vec-from-list (list 5 7))))\n", "         (uv0 (u8-vec-from-list (list 10 65 20 65))))\n", "    (list (f32-vec-len fv1) (i32-vec-sum iv1) (u8-vec-find uv0 65 0) (u8-vec-sum uv0))))\n", "(def uniq-aval-smoke ((xs !vec) (m !map) (f !f32-vec) (i !i32-vec) (u !u8-vec) (iv !i64-vec) (fv !f64-vec))\n", "  (with-arena\n", "    (list (vecp xs) (mapp m) (f32-vecp f) (i32-vecp i) (u8-vecp u) (i64-vecp iv) (f64-vecp fv) (len fv))))\n", "(def f64v-len-nn ((fv f64-vec)) -> i64\n", "  (ensures (>= result 0))\n", "  (len fv))\n", "(def caller-bumped ((n i64 (> n 0))) -> (i64 (>= result 2))\n", "  (bumped n))\n", "(struct Point (x i64) (y i64))\n", "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0))\n", "  (make-Point x 0))\n", "(def list-ne ((xs list)) -> (list (not (null result)))\n", "  (requires (not (null xs)))\n", "  xs)\n", "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n", "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n", "  (ensures (= result (i32-vec-len a)))\n", "  (i32-vec-len (i32-vec-add a b)))\n", "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n", "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n", "  (u8-vec-find v 65 s))\n", "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n", "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n", "  (ensures (= result (f32-vec-len a)))\n", "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n", "(def req-pos ((x i64)) -> i64\n", "  (requires (> x 0))\n", "  (ensures (>= result 2))\n", "  (+ x 1))\n", "(def use-req-let ((a i64) (b i64)) -> i64\n", "  (requires (and (> a 0) (> b 0)))\n", "  (ensures (>= result 4))\n", "  (let ((p (req-pos a)) (q (req-pos b)))\n", "    (+ p q)))\n", "(def use-req-contract ((a i64)) -> i64\n", "  (ensures (= result (if (> a 0) (req-pos a) 1)))\n", "  (if (> a 0) (req-pos a) 1))\n", "(def par-let-shadow ((x i64) (y i64)) -> i64\n", "  (ensures (= result (+ (+ x 10) (+ x y))))\n", "  (par-let (((x i64) (+ x 10))\n", "            (y (+ x y)))\n", "    (+ x y)))\n", "(def par-let-aval (x)\n", "  (par-let ((x 10) (y x))\n", "    (list x y)))\n");
}

/// Prepares the Sprint 2–4 parity self-test covering modules, capabilities, generics, `:when` guards, and packed vectors.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_sprint234(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto reject_srcs = al_list(
      "(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
      "(def bad-dyn-caller ((x i64)) -> i64 (dyn-eff x)) (def dyn-eff ((x i64)) -> i64 !dyn (print x) x)",
      "(def bad-pure ((x i64)) -> i64 !pure x)",
      "(def bad-cap ((x i64)) -> i64 !bogus x)",
      "(def bad-mix ((x i64)) -> i64 (!pure !io) x)",
      "(def bad-when ((x i64)) -> i64 (match x (_ :when (> x 0)) (_ 0)))",
      "(def bad-dup-when ((p)) (match p ((cons x x) :when (> x 0) x) (_ 0)))",
      "(module ../evil (defun f (x) x))",
      "(module a (export ghost) (defun x () 1))",
      "(module a (import a) (defun x () 1))",
      "(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
      "(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
      "(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
      "(module a (export f) (defun f () 1)) (def g () (a/f))",
      "(def bad-i32-oob ((v !i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 99))",
      "(def bad-u8-oob ((v !u8-vec)) -> i64 (u8-vec-ref v 0))",
      "(def bad-i32-add ((a !i32-vec) (b !i32-vec)) -> !i32-vec (i32-vec-add a b))",
      "(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
      "(def bad-u8-find ((v !u8-vec)) -> i64 (u8-vec-find v 65 -1))",
      "(def eff (x) !io (print x)) (def leak-fn () eff)",
      "(def leak-bi () sys-exec)",
      "(def eff (x) !io (print x)) (def leak-let () (let ((eff 1)) eff) eff)",
      "(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
      "(def eff (x) !io (print x)) (def leak-par2 () (par-let ((eff 1) (y eff)) y))",
      "(def bad-fut () (future 1))",
      "(def bad-frc (h) (force h))",
      "(def bad-futp (x) (futurep x))",
      "(def bad-pmv (f v) (pmap-vec f v))",
      "(def bad-pfold (f c i xs) (pfold f c i xs))",
      "(def leak-frc () force)",
      "(def leak-pmv () pmap-vec)"
    );
    const auto all_rej = xal_st_all_rejected_p(reject_srcs);
    const auto rej_cnt = xal_proper_list_len(reject_srcs);
    const auto pure_err_ok = [&]() -> AlVal {
      const auto p1 = xal_parse_lisp("(def bad-pure ((x i64)) -> i64 !pure x)");
      const auto p2 = xal_parse_lisp("(def bad-mix ((x i64)) -> i64 (!pure !io) x)");
      return al_and(
        al_head(p1),
        [&]() -> AlVal {
          return al_and(
            al_head(p2),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto [ok1, msg1, _dc1, _lc1] = xal_translate_program(al_tail(p1), "RejPure");
                const auto [ok2, msg2, _dc2, _lc2] = xal_translate_program(al_tail(p2), "RejMix");
                return al_and(
                  al_is_null(ok1),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(ok2),
                      [&]() -> AlVal {
                        return al_and(
                          xal_str_contains_p(msg1, "!pure is removed"),
                          [&]() -> AlVal {
                            return xal_str_contains_p(msg2, "!pure is removed");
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
    }();
    const auto val_leak_ok = [&]() -> AlVal {
      const auto p1 = xal_parse_lisp("(def eff (x) !io (print x)) (def leak-fn () eff)");
      const auto p2 = xal_parse_lisp("(def leak-bi () sys-exec)");
      const auto p3 = xal_parse_lisp(al_cat("(def eff (x) !io (print x))", " (def ok-q () 'eff)", " (def ok-vl () (__xa_vec_lit eff sys-exec))", " (def ok-c (k) (case k (eff 1) (sys-exec 2) (else 0)))", " (def ok-p (sys-exec) sys-exec)", " (def ok-l () (let ((eff 1)) eff))", " (def ok-ls () (let* ((eff 1) (y eff)) y))", " (def ok-b () (bind (eff) (values 1) eff))", " (def ok-m (v) (match v ((cons eff _) eff) (_ 0)))"));
      return al_and(
        al_head(p1),
        [&]() -> AlVal {
          return al_and(
            al_head(p2),
            [&]() -> AlVal {
              return al_and(
                al_head(p3),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto r1 = xal_verify_purity_loop(al_tail(p1));
                    const auto r2 = xal_verify_purity_loop(al_tail(p2));
                    const auto r3 = xal_verify_purity_loop(al_tail(p3));
                    return al_and(
                      al_is_null(al_head(r1)),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(al_head(r2)),
                          [&]() -> AlVal {
                            return al_and(
                              (!al_is_null(al_head(r3))),
                              [&]() -> AlVal {
                                return al_and(
                                  xal_str_contains_p(al_tail(r1), "effectful op/function cannot be used as value"),
                                  [&]() -> AlVal {
                                    return xal_str_contains_p(al_tail(r2), "effectful op/function cannot be used as value");
                                  }
                                );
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
    }();
    const auto good_src = xal_st_sprint234_positive_src();
    const auto pres = xal_parse_lisp(good_src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program_opts(al_tail(pres), "Sprint234Test", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto lpath = al_cat(tmp_dir, "/sprint234.lean");
        const auto skipped_io = (!(al_truthy(xal_str_contains_p(lean_code, "io_logger"))));
        const auto skipped_dyn = (!(al_truthy(xal_str_contains_p(lean_code, "dyn_wrapper"))));
        const auto has_gen_opt = xal_str_contains_p(lean_code, "inductive MathOption (a : Type)");
        const auto has_gen_res = xal_str_contains_p(lean_code, "inductive MathResult (o : Type) (e : Type)");
        const auto has_gen_box = xal_str_contains_p(lean_code, "structure MathBox (a : Type)");
        const auto has_add_spec = xal_str_contains_p(lean_code, "theorem math_add_pos_spec");
        const auto has_bump_spec = xal_str_contains_p(lean_code, "theorem app_bumped_spec");
        const auto has_opt_spec = xal_str_contains_p(lean_code, "theorem opt_positive_or_spec");
        const auto has_when_spec = xal_str_contains_p(lean_code, "theorem when_fallthrough_spec");
        const auto has_arena_spec = xal_str_contains_p(lean_code, "theorem arena_uniq_demo_spec");
        const auto extra_checks = al_cat("\n-- Sprint 2-4 Parity Lean 4 Kernel Verification\n", "#print axioms Sprint234Test.math_add_pos_spec\n", "#print axioms Sprint234Test.app_bumped_spec\n", "#print axioms Sprint234Test.caller_bumped_spec\n", "#print axioms Sprint234Test.opt_positive_or_spec\n", "#print axioms Sprint234Test.when_fallthrough_spec\n", "#print axioms Sprint234Test.when_or_test_spec\n", "#print axioms Sprint234Test.arena_uniq_demo_spec\n", "#print axioms Sprint234Test.box_str_len_spec\n", "#print axioms Sprint234Test.pt_pos_spec\n", "#print axioms Sprint234Test.list_ne_spec\n", "#print axioms Sprint234Test.i32_safe_add_len_spec\n", "#print axioms Sprint234Test.f32_safe_add_len_spec\n", "#print axioms Sprint234Test.req_pos_spec\n", "#print axioms Sprint234Test.use_req_let_spec\n", "#print axioms Sprint234Test.use_req_contract_spec\n", "#print axioms Sprint234Test.par_let_shadow_spec\n", "#print axioms Sprint234Test.law_math_add_zero\n", "theorem st_nested_res : Sprint234Test.nested_res_typed true 42 = .math_some ⟨42⟩ ∧ Sprint234Test.nested_res_typed false 42 = .math_none := by model_decide\n", "theorem st_when_fall : Sprint234Test.when_fallthrough_typed 12 = 24 ∧ Sprint234Test.when_fallthrough_typed 5 = 5 ∧ Sprint234Test.when_fallthrough_typed (-3) = 0 := by model_decide\n", "theorem st_when_or : Sprint234Test.when_or_test_typed 2 = 12 ∧ Sprint234Test.when_or_test_typed 9 = 1 := by model_decide\n", "theorem st_packed_smoke : Sprint234Test.packed_aval_smoke .nil = Sprint234Test.aList [.int 2, .int 32, .int 1, .int 160] := by model_decide\n", "theorem st_box_str : Sprint234Test.box_str_len_typed ⟨\"abcd\"⟩ = 4 := by model_decide\n", "theorem st_par_let_shadow : Sprint234Test.par_let_shadow_typed 5 3 = 23 ∧ Sprint234Test.par_let_shadow_int 5 3 = 23 := by model_decide\n", "theorem st_par_let_aval : Sprint234Test.par_let_aval (.int 5) = Sprint234Test.aList [.int 10, .int 5] := by model_decide\n", "#print axioms st_nested_res\n", "#print axioms st_when_fall\n", "#print axioms st_when_or\n", "#print axioms st_packed_smoke\n", "#print axioms st_box_str\n", "#print axioms st_par_let_shadow\n", "#print axioms st_par_let_aval\n");
        const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("Sprint234Test"), extra_checks);
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
        (void)(al_write_file(lpath, full_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("sprint234", lpath)),
          std::vector<AlVal>{
            lpath,
            dcnt,
            lcnt,
            rej_cnt,
            all_rej,
            pure_err_ok,
            val_leak_ok,
            skipped_io,
            skipped_dyn,
            has_gen_opt,
            has_gen_res,
            has_gen_box,
            has_add_spec,
            has_bump_spec,
            has_opt_spec,
            has_when_spec,
            has_arena_spec,
            no_sorry_src,
          },
        };
      }
    }
  }
}

/// Evaluates rejections, capability skipping, generic ADT emission, and zero-warning Lean proofs for Sprint 2–4 parity.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_sprint234(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("sprint234-parity-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("sprint234-parity-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto lcnt = al_at_c<2>(st);
    const auto rej_cnt = al_at_c<3>(st);
    const auto all_rej = al_at_c<4>(st);
    const auto pure_err_ok = al_at_c<5>(st);
    const auto val_leak_ok = al_at_c<6>(st);
    const auto skipped_io = al_at_c<7>(st);
    const auto skipped_dyn = al_at_c<8>(st);
    const auto has_gen_opt = al_at_c<9>(st);
    const auto has_gen_res = al_at_c<10>(st);
    const auto has_gen_box = al_at_c<11>(st);
    const auto has_add_spec = al_at_c<12>(st);
    const auto has_bump_spec = al_at_c<13>(st);
    const auto has_opt_spec = al_at_c<14>(st);
    const auto has_when_spec = al_at_c<15>(st);
    const auto has_arena_spec = al_at_c<16>(st);
    const auto no_sorry_src = al_at_c<17>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "sprint234", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto no_warn = xal_st_no_warn_p(out, err);
    const auto pass = al_and(
      all_rej,
      [&]() -> AlVal {
        return al_and(
          pure_err_ok,
          [&]() -> AlVal {
            return al_and(
              val_leak_ok,
              [&]() -> AlVal {
                return al_and(
                  (rc == int64_t{0}),
                  [&]() -> AlVal {
                    return al_and(
                      skipped_io,
                      [&]() -> AlVal {
                        return al_and(
                          skipped_dyn,
                          [&]() -> AlVal {
                            return al_and(
                              has_gen_opt,
                              [&]() -> AlVal {
                                return al_and(
                                  has_gen_res,
                                  [&]() -> AlVal {
                                    return al_and(
                                      has_gen_box,
                                      [&]() -> AlVal {
                                        return al_and(
                                          has_add_spec,
                                          [&]() -> AlVal {
                                            return al_and(
                                              has_bump_spec,
                                              [&]() -> AlVal {
                                                return al_and(
                                                  has_opt_spec,
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      has_when_spec,
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          has_arena_spec,
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              no_sorry_src,
                                                              [&]() -> AlVal {
                                                                return al_and(no_sorry_ax, [&]() -> AlVal { return no_warn; });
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
    return xal_st_report(
      "sprint234-parity-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 warns=0 rejected=", al_str(rej_cnt), " defuns=", al_str(dcnt), " lean_lines=", al_str(lcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " rej=", (al_truthy(all_rej) ? "t" : "nil"), " pure_err=", (al_truthy(pure_err_ok) ? "t" : "nil"), " val_leak=", (al_truthy(val_leak_ok) ? "t" : "nil"), " skip_io=", (al_truthy(skipped_io) ? "t" : "nil"), " skip_dyn=", (al_truthy(skipped_dyn) ? "t" : "nil"), " gen_opt=", (al_truthy(has_gen_opt) ? "t" : "nil"), " gen_res=", (al_truthy(has_gen_res) ? "t" : "nil"), " gen_box=", (al_truthy(has_gen_box) ? "t" : "nil"), " add_spec=", (al_truthy(has_add_spec) ? "t" : "nil"), " bump_spec=", (al_truthy(has_bump_spec) ? "t" : "nil"), " opt_spec=", (al_truthy(has_opt_spec) ? "t" : "nil"), " when_spec=", (al_truthy(has_when_spec) ? "t" : "nil"), " arena_spec=", (al_truthy(has_arena_spec) ? "t" : "nil"), " no_warn=", (al_truthy(no_warn) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Model-fidelity regression: every expected value below was observed from the COMPILED runtime
/// (build/alien --run), then proven here by the kernel. The negative file asserts the OLD wrong model
/// values; the kernel must reject every one of them (and the opaque non-UTF-8 sub result).
/// Returns Lean kernel theorems pinning runtime-observed `sym`, `int`, `str`, UTF-8 `sub`, and compound map-key semantics.
[[nodiscard]] AlVal xal_st_fid_pos_checks() {
  return al_cat("\n-- Model-fidelity theorems (values observed from the compiled runtime)\n", "theorem st_fid_sym_fold : FidTest.aSym (.str \"Hello World\") = .sym \"hello world\" ∧ FidTest.aEqual (FidTest.aSym (.str \"ABC\")) (.sym \"abc\") = FidTest.aTrue ∧ FidTest.aSymToStr (FidTest.aSym (.str \"ABC\")) = .str \"abc\" ∧ FidTest.aStrToSym (.str \"Zz@[`{\") = .sym \"zz@[`{\" ∧ FidTest.aSym (.str \"\\u00c9\") = .sym \"\\u00c9\" ∧ FidTest.aSymToStr .nil = .str \"nil\" ∧ FidTest.aSymToStr FidTest.aTrue = .str \"t\" := by simp <;> model_decide\n", "theorem st_fid_int_parse : FidTest.aInt (.str \"abc\") = .int 0 ∧ FidTest.aInt (.str \"\") = .int 0 ∧ FidTest.aInt (.str \"12abc\") = .int 12 ∧ FidTest.aInt (.str \" 12\") = .int 12 ∧ FidTest.aInt (.str \"-\") = .int 0 ∧ FidTest.aInt (.str \"1.5\") = .int 1 ∧ FidTest.aInt (.str \"+5\") = .int 5 ∧ FidTest.aInt (.str \"1e3\") = .int 1 ∧ FidTest.aInt (.str \"-007\") = .int (-7) ∧ FidTest.aInt (.str \"\\t\\n\\r  9\") = .int 9 ∧ FidTest.aInt (.str \"\\x0b5\") = .int 0 ∧ FidTest.aInt (.str \"- 5\") = .int 0 ∧ FidTest.aInt (.str \"--5\") = .int 0 ∧ FidTest.aInt (.str \"5-\") = .int 5 ∧ FidTest.aInt (.str \"99999999999999999999999\") = .int 99999999999999999999999 ∧ FidTest.aInt (.str \"-99999999999999999999999\") = .int (-99999999999999999999999) ∧ FidTest.aInt (.str \"0x10\") = .int 0 := by model_decide\n", "theorem st_fid_str_print : FidTest.aStr (FidTest.aList [.int 1, .int 2]) = .str \"(1 2)\" ∧ FidTest.aStr (.pair (.int 1) (.int 2)) = .str \"(1 . 2)\" ∧ FidTest.aStr (.pair (.int 1) (.pair (.int 2) (.int 3))) = .str \"(1 2 . 3)\" ∧ FidTest.aStr (FidTest.aList [.int 1, FidTest.aList [.int 2, .int 3], .nil]) = .str \"(1 (2 3) nil)\" ∧ FidTest.aStr (FidTest.aList [.str \"a\\nb\\\"c\\\\\", .sym \"q\", .int (-5)]) = .str \"(\\\"a\\\\nb\\\\\\\"c\\\\\\\\\\\" q -5)\" ∧ FidTest.aStr (.vec [.int 1, .str \"a\", .sym \"b\", .vec []]) = .str \"#(1 \\\"a\\\" b #())\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .sym \"a\"]) = .str \"'a\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .int 1, .int 2]) = .str \"(quote 1 2)\" ∧ FidTest.aStr (.map []) = .str \"#<map:0>\" ∧ FidTest.aStr (FidTest.aI64VecMake (.int 3) (.int 0)) = .str \"#<i64-vec:3>\" ∧ FidTest.aStr (FidTest.aList [FidTest.aTrue, .nil, .int 100000000000000000000]) = .str \"(t nil 100000000000000000000)\" ∧ FidTest.aStr (.str \"raw\") = .str \"raw\" ∧ FidTest.aNumToStr (.int (-12)) = .str \"-12\" := by first | model_decide | (simp <;> model_decide)\n", "theorem st_fid_sub_valid : FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 3) = .str \"h\\u00e9\" ∧ FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 1) (.int 3) = .str \"\\u00e9\" := by model_decide\n", "theorem st_fid_sym_bar : FidTest.aStr (FidTest.aList [.sym \"a b\", .sym \"nil\", .sym \"12\", .sym \"\", .sym \"x|y\", .sym \"plain\"]) = .str \"(|a b| |nil| |12| || |x\\\\|y| plain)\" ∧ FidTest.aStr (FidTest.aList [.sym \"-3\", .sym \"-\", .sym \"#t\", .sym \"a.b\", .sym \"1.5\", .sym \"q)\"]) = .str \"(|-3| - |#t| a.b |1.5| |q)|)\" ∧ FidTest.aStr (.sym \"a b\") = .str \"a b\" := by first | model_decide | (simp <;> model_decide)\n", "theorem st_fid_sym_float : FidTest.aStr (FidTest.aList [.sym \"1.5\", .sym \"-0.0\", .sym \"1e5\", .sym \"2E-3\", .sym \"+1.25\", .sym \"1.0e+22\", .sym \"1.\", .sym \".5\", .sym \"1e\", .sym \"e5\", .sym \"1e+\", .sym \"1.2.3\", .sym \"0x1f\", .sym \"1/2\", .sym \"inf\", .sym \"nan\"]) = .str \"(|1.5| |-0.0| |1e5| |2E-3| |+1.25| |1.0e+22| 1. .5 1e e5 1e+ 1.2.3 0x1f 1/2 inf nan)\" := by first | model_decide | (simp <;> model_decide)\n", "#print axioms st_fid_sym_fold\n", "#print axioms st_fid_sym_float\n", "#print axioms st_fid_sym_bar\n", "#print axioms st_fid_int_parse\n", "#print axioms st_fid_str_print\n", "theorem st_fid_map_key_get : FidTest.mkey = .sym \"found\" := by simp [FidTest.mkey]\n", "theorem st_fid_map_key_len : FidTest.mlen = .int 1 := by simp [FidTest.mlen]\n", "theorem st_fid_map_key_assoc : FidTest.masc = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.sym \"v\") := by simp [FidTest.masc]\n", "theorem st_fid_map_key_has : FidTest.mhas = .sym \"yes\" := by simp [FidTest.mhas]\n", "theorem st_fid_map_key_member : FidTest.mmem = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.pair (.int 9) .nil) := by simp [FidTest.mmem]\n", "theorem st_fid_map_key_del : FidTest.mdel = .int 0 := by simp [FidTest.mdel]\n", "#print axioms st_fid_sub_valid\n", "#print axioms st_fid_map_key_get\n", "#print axioms st_fid_map_key_len\n", "#print axioms st_fid_map_key_assoc\n", "#print axioms st_fid_map_key_has\n", "#print axioms st_fid_map_key_member\n", "#print axioms st_fid_map_key_del\n");
}

/// (The old `neg_f32_neg0_diff` -- aEqual of two f32 vectors = nil -- is intentionally NOT in the table: it needs Float.beq, which the
/// kernel cannot evaluate, so neither it nor its true counterpart can be decided; a negative that cannot be paired with a
/// provable counterpart would be vacuous.)
/// Negative fidelity table: one entry per OLD (wrong) model value.  Each entry is
///   #(name lhs wrong-rhs right-rhs tactic)
/// and yields two theorems proved/refuted with the SAME tactic: `neg_<name>` (lhs = wrong) which the kernel must REFUSE
/// and `pos_<name>` (lhs = right) which it must ACCEPT.  The pair makes each negative non-vacuous: it can fail only
/// because the statement is false, not because the tactic is too weak for the term.
/// Shared Lean decision tactic used identically on paired positive and negative model-fidelity theorems.
[[nodiscard]] AlVal xal_st_fid_tac_decide() {
  return "first | model_decide | (try simp; try model_decide)";
}

/// Constructs a paired positive/negative model-fidelity test entry comparing an old wrong value against the true value.
[[nodiscard]] AlVal xal_st_fid_entry(auto nm, auto lhs, auto wrong, auto right, auto tac) {
  return std::vector<AlVal>{nm, lhs, wrong, right, tac, nullptr};
}

/// Entry whose TRUE counterpart is a custom proposition (`posfull`, text after "theorem pos_<name> : ") because the exact
/// right-hand value is not kernel-evaluable (Lean's Float arithmetic is irreducible): the counterpart states the
/// constructor shape instead, which is what refutes the old wrong value.
[[nodiscard]] AlVal xal_st_fid_entry_shape(auto nm, auto lhs, auto wrong, auto posfull, auto tac) {
  return std::vector<AlVal>{nm, lhs, wrong, nullptr, tac, posfull};
}

/// Table of paired runtime-fidelity assertions proving current semantics and refuting old erroneous model outputs.
[[nodiscard]] AlVal xal_st_fid_table() {
  const auto td = xal_st_fid_tac_decide();
  const auto sub_ok = ".str [104, 195]";
  const auto sub_lhs = "FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 2)";
  const auto mp = "(.map [(.int 3, .int 4), (.int 1, .int 2)])";
  return al_list(
    xal_st_fid_entry(
      "sym_nofold",
      "FidTest.aSym (.str \"ABC\")",
      ".sym \"ABC\"",
      ".sym \"abc\"",
      td
    ),
    xal_st_fid_entry("int_nil", "FidTest.aInt (.str \"abc\")", ".nil", ".int 0", td),
    xal_st_fid_entry("int_lenient", "FidTest.aInt (.str \"12abc\")", ".nil", ".int 12", td),
    xal_st_fid_entry(
      "sym_bar_raw",
      "FidTest.aStr (FidTest.aList [.sym \"a b\"])",
      ".str \"(a b)\"",
      ".str \"(|a b|)\"",
      td
    ),
    xal_st_fid_entry(
      "str_empty",
      "FidTest.aStr (FidTest.aList [.int 1, .int 2])",
      ".str \"\"",
      ".str \"(1 2)\"",
      td
    ),
    xal_st_fid_entry(
      "sub_err",
      sub_lhs,
      "FidTest.aUnmodelled \"non-utf8-sub\" (.pair (.str \"h\\u00e9llo\") (.pair (.int 0) (.int 2)))",
      sub_ok,
      td
    ),
    xal_st_fid_entry("sub_str", sub_lhs, ".str \"h\"", sub_ok, td),
    xal_st_fid_entry("symstr_nil", "FidTest.aSymToStr .nil", ".nil", ".str \"nil\"", td),
    xal_st_fid_entry_shape(
      "f32_add_nil",
      "FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0))",
      ".nil",
      "∃ b, FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0)) = FidTest.AVal.float b := ⟨_, rfl⟩",
      td
    ),
    xal_st_fid_entry(
      "map_key_get",
      "FidTest.mkey",
      ".nil",
      ".sym \"found\"",
      "simp [FidTest.mkey]"
    ),
    xal_st_fid_entry(
      "map_key_len",
      "FidTest.mlen",
      ".int 2",
      ".int 1",
      "simp [FidTest.mlen]"
    ),
    xal_st_fid_entry(
      "map_key_assoc",
      "FidTest.masc",
      ".nil",
      al_cat(".pair ", mp, " (.sym \"v\")"),
      "simp [FidTest.masc]"
    ),
    xal_st_fid_entry(
      "map_key_has",
      "FidTest.mhas",
      ".sym \"no\"",
      ".sym \"yes\"",
      "simp [FidTest.mhas]"
    ),
    xal_st_fid_entry(
      "map_key_member",
      "FidTest.mmem",
      ".nil",
      al_cat(".pair ", mp, " (.pair (.int 9) .nil)"),
      "simp [FidTest.mmem]"
    ),
    xal_st_fid_entry(
      "map_key_del",
      "FidTest.mdel",
      ".int 1",
      ".int 0",
      "simp [FidTest.mdel]"
    )
  );
}

/// Renders positive `theorem pos_<name>` lines from a fidelity table to confirm tactics prove the true values.
[[nodiscard]] AlVal xal_st_fid_pos_lines(auto tab) {
  if (al_is_null(tab)) {
    return nullptr;
  } else {
    const auto e = al_head(tab);
    return al_cons(al_if(al_is_null(al_at_c<5>(e)), [&]() { return al_cat("theorem pos_", al_at_c<0>(e), " : ", al_at_c<1>(e), " = ", al_at_c<3>(e), " := by ", al_at_c<4>(e)); }, [&]() { return al_cat("theorem pos_", al_at_c<0>(e), " : ", al_at_c<5>(e)); }), xal_st_fid_pos_lines(al_tail(tab)));
  }
}

/// Renders negative `theorem neg_<name>` lines from a fidelity table that the Lean kernel must refute.
[[nodiscard]] AlVal xal_st_fid_neg_lines(auto tab) {
  if (al_is_null(tab)) {
    return nullptr;
  } else {
    const auto e = al_head(tab);
    return al_cons(al_cat("theorem neg_", al_at_c<0>(e), " : ", al_at_c<1>(e), " = ", al_at_c<2>(e), " := by ", al_at_c<4>(e)), xal_st_fid_neg_lines(al_tail(tab)));
  }
}

/// Counts newline bytes in a string prefix to compute exact 1-based line numbers for negative theorem files.
[[nodiscard]] AlVal xal_st_count_nl(auto s, auto i, auto n, auto acc) {
  const auto j = al_bytes_find_byte(s, i, int64_t{10});
  if ((j < int64_t{0}) || (j >= n)) {
    return acc;
  } else {
    return xal_st_count_nl(s, al_fx_add(j, int64_t{1}), n, al_fx_add(acc, int64_t{1}));
  }
}

/// Line numbers (1-based) of every Lean ": error" diagnostic in `out` ("<file>:<line>:<col>: error: ...").
/// Tests whether a byte is an ASCII decimal digit (`0`..`9`) while parsing Lean diagnostic line numbers.
[[nodiscard]] AlVal xal_st_digit_p(auto c) {
  return ((c >= int64_t{48}) && (c <= int64_t{57}));
}

/// Scans backwards over contiguous ASCII digits to locate the start of a line or column number in Lean diagnostics.
[[nodiscard]] AlVal xal_st_digits_back(auto s, auto j) {
  if ((j >= int64_t{0}) && al_truthy(xal_st_digit_p(al_at(s, j)))) {
    return xal_st_digits_back(s, al_fx_sub(j, int64_t{1}));
  } else {
    return j;
  }
}

/// Parses every `<file>:<line>:<col>: error` diagnostic in Lean output into a list of 1-based error line numbers.
[[nodiscard]] AlVal xal_st_err_lines_loop(auto out, auto i, auto n, auto acc) {
  const auto j = al_string_find(out, ": error", i);
  if (j < int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto cend = al_fx_sub(j, int64_t{1});
    const auto cstart = xal_st_digits_back(out, cend);
    const auto lend = al_fx_sub(cstart, int64_t{1});
    const auto lstart = xal_st_digits_back(out, lend);
    const auto ok = ((cstart < cend) &&
      (cstart >= int64_t{0}) &&
      (al_at(out, cstart) == int64_t{58}) &&
      (lstart < lend) &&
      (lstart >= int64_t{0}) &&
      (al_at(out, lstart) == int64_t{58}));
    return xal_st_err_lines_loop(
      out,
      al_fx_add(j, int64_t{7}),
      n,
      al_cons((al_truthy(ok) ? al_int(al_sub(out, al_fx_add(lstart, int64_t{1}), al_fx_add(lend, int64_t{1}))) : int64_t{-1}), acc)
    );
  }
}

/// Extracts all 1-based line numbers carrying `: error` diagnostics from Lean kernel output.
[[nodiscard]] AlVal xal_st_err_lines(auto out) {
  return xal_st_err_lines_loop(out, int64_t{0}, al_len(out), nullptr);
}

/// Checks whether every element of `xs` occurs in `ys` (used to verify exact line-set equality on negative tests).
[[nodiscard]] AlVal xal_st_sublist_p(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_truthy(al_member(al_head(xs), ys))) {
    return xal_st_sublist_p(al_tail(xs), ys);
  } else {
    return nullptr;
  }
}

/// Builds the consecutive list of expected 1-based line numbers for a block of one-line negative theorems.
[[nodiscard]] AlVal xal_st_seq_lines(auto start, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xal_st_seq_lines(
      al_fx_add(start, int64_t{1}),
      al_fx_sub(n, int64_t{1}),
      al_cons(start, acc)
    );
  }
}

/// LOW-3: a negative theorem only counts as REFUTED when Lean reports a refutation-kind error (decide proved the
/// proposition false / rfl failed / simp left an unsolved goal), never an elaboration error (unknown identifier or
/// constructor, parse error, failed instance, ill-typed statement) -- those would "refute" the old value vacuously.
/// Finds the byte offset of the next `: error` marker in Lean output to slice per-diagnostic chunks.
[[nodiscard]] AlVal xal_st_next_err(auto out, auto i, auto n) {
  const auto j = al_string_find(out, ": error", i);
  if (j < int64_t{0}) {
    return n;
  } else {
    return j;
  }
}

/// Reports whether a diagnostic chunk contains any substring from a list of error-pattern markers.
[[nodiscard]] AlVal xal_st_any_contains_p(auto hay, auto needles) {
  if (al_is_null(needles)) {
    return nullptr;
  } else if (al_truthy(xal_str_contains_p(hay, al_head(needles)))) {
    return true;
  } else {
    return xal_st_any_contains_p(hay, al_tail(needles));
  }
}

/// Ensures a Lean error is a genuine proof refutation rather than a vacuous parse, name, or type-elaboration failure.
/// A failed `_h_reqN` auto-parameter counts: Lean only reports it after the whole `first | ...` tactic block failed
/// to discharge a real precondition at a call site, and its companion diagnostic is the losing tactic's own
/// "could not prove the goal". Neither can be produced by an unknown name, a parse error or an ill-typed statement.
[[nodiscard]] AlVal xal_st_refutation_kind_p(auto chunk) {
  return al_and(
    (!(al_truthy(xal_st_any_contains_p(
      chunk,
      al_list(
        "nknown identifier",
        "nknown constant",
        "nknown constructor",
        "nknown namespace",
        "lean.unknown",
        "lean.invalid",
        "nexpected token",
        "failed to synthesize",
        "Invalid dotted",
        "Type mismatch",
        "application type mismatch"
      )
    )))),
    [&]() -> AlVal {
      return xal_st_any_contains_p(
        chunk,
        al_list(
          "proved that the proposition",
          "made no progress",
          "unsolved goals",
          "`rfl` failed",
          "rfl' failed",
          "decide` failed",
          "failed to reduce",
          "could not synthesize default value for parameter",
          "could not prove the goal"
        )
      );
    }
  );
}

/// Validates that every `: error` diagnostic chunk in Lean output satisfies `xal-st-refutation-kind-p`.
[[nodiscard]] AlVal xal_st_kinds_loop(auto out, auto i, auto n) {
  const auto j = xal_st_next_err(out, i, n);
  if (j >= n) {
    return true;
  } else {
    const auto k = xal_st_next_err(out, al_fx_add(j, int64_t{7}), n);
    return al_and(
      xal_st_refutation_kind_p(al_sub(out, j, k)),
      [&]() -> AlVal {
        return xal_st_kinds_loop(out, al_fx_add(j, int64_t{7}), n);
      }
    );
  }
}

/// Verifies that all errors reported on a negative fidelity file are genuine proof refutations.
[[nodiscard]] AlVal xal_st_err_kinds_ok(auto out) {
  return xal_st_kinds_loop(out, int64_t{0}, al_len(out));
}

/// Prepares and writes the generated negative theorems (one per line, each starting at a known line)
/// and returns (vec neg-path want).
// effects: !fs
[[nodiscard]] AlVal xal_st_fid_prep_neg(auto tmp_dir, auto name, auto lean_code, auto neg_lines) {
  const auto prefix = al_cat(lean_code, "\n-- Old (wrong) model values: the kernel must refuse every one of these\n");
  const auto base = xal_st_count_nl(prefix, int64_t{0}, al_len(prefix), int64_t{0});
  const auto neg_path = al_cat(tmp_dir, "/", name, "_neg.lean");
  const auto txt = al_cat(prefix, xal_join(neg_lines, "\n"), "\n");
  const auto want = xal_st_seq_lines(al_fx_add(base, int64_t{1}), xal_proper_list_len(neg_lines), nullptr);
  (void)(al_write_file(neg_path, txt));
  return std::vector<AlVal>{neg_path, want};
}

/// Evaluates a negative theorem run result `nx` against expected error lines `want`,
/// returning (vec ok detail): ok iff the kernel reports an error on EVERY negative line and on NO other line.
[[nodiscard]] AlVal xal_st_fid_eval_neg(auto nx, auto want) {
  const auto nout = al_cat(al_nth(int64_t{1}, nx), al_nth(int64_t{2}, nx));
  const auto got = xal_st_err_lines(nout);
  const auto ok = al_and(
    (!(al_head(nx) == int64_t{0})),
    [&]() -> AlVal {
      return al_and(
        xal_st_sublist_p(want, got),
        [&]() -> AlVal {
          return al_and(xal_st_sublist_p(got, want), [&]() -> AlVal { return xal_st_err_kinds_ok(nout); });
        }
      );
    }
  );
  return std::vector<AlVal>{
    ok,
    al_if(al_truthy(ok), [&]() { return al_cat("refused=", al_str(xal_proper_list_len(want))); }, [&]() { return al_cat("neg_rc=", al_str(al_head(nx)), " expected_error_lines=", al_str(want), " got=", al_str(got), " neg_out=", nout); }),
  };
}

/// Prepares the positive and paired-negative Lean files testing runtime-observed `sym`, `int`, `str`, `sub`, and map-key fidelity.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_model_fidelity(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat("(defun f-sym (s) (sym s))\n", "(defun f-int (s) (int s))\n", "(defun f-ston (s) (string-to-number s))\n", "(defun f-str (x) (str x))\n", "(defun f-sub (s i j) (sub s i j))\n", "(defun f-sym-eq () (equal (sym \"ABC\") 'abc))\n", "(defun f-symstr () (symbol-to-string (sym \"ABC\")))\n", "(defun f-pr () (str (list 1 2)))\n", "(def mkey () (map-get (map (map 1 2 3 4) 'found) (map 3 4 1 2)))\n", "(def mlen () (map-len (map-put (map-put (map) (map 1 2 3 4) 'a) (map 3 4 1 2) 'b)))\n", "(def masc () (assoc (map 3 4 1 2) (list (cons (map 1 2 3 4) 'v))))\n", "(def mhas () (if (map-has (map (map 1 2 3 4) 1) (map 3 4 1 2)) 'yes 'no))\n", "(def mmem () (member (map 3 4 1 2) (list 7 (map 1 2 3 4) 9)))\n", "(def mdel () (map-len (map-del (map (map 1 2 3 4) 'a) (map 3 4 1 2))))\n");
    const auto pres = xal_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, _dcnt, _lcnt] = xal_translate_program_opts(al_tail(pres), "FidTest", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto scoped = al_cat(lean_code, xal_st_lean_model_scope("FidTest"));
        const auto tab = xal_st_fid_table();
        const auto pos_path = al_cat(tmp_dir, "/fid_pos.lean");
        const auto pos_lean = al_cat(scoped, "\ntheorem st_fid_ext : FidTest.f_sym_eq = FidTest.aTrue ∧ FidTest.f_symstr = .str \"abc\" ∧ FidTest.f_pr = .str \"(1 2)\" := by first | model_decide | (simp [FidTest.f_sym_eq, FidTest.f_symstr, FidTest.f_pr] <;> model_decide)\n", xal_st_fid_pos_checks(), "\n-- TRUE counterparts of every negative below (same tactic): the negatives fail only because they are false\n", xal_join(xal_st_fid_pos_lines(tab), "\n"), "\n");
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(pos_lean, "sorry"))));
        const auto neg_prep = xal_st_fid_prep_neg(tmp_dir, "fid", scoped, xal_st_fid_neg_lines(tab));
        const auto neg_path = al_at_c<0>(neg_prep);
        const auto want = al_at_c<1>(neg_prep);
        (void)(al_write_file(pos_path, pos_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("fid_pos", pos_path), al_list("fid_neg", neg_path)),
          std::vector<AlVal>{pos_path, neg_path, want, no_sorry_src},
        };
      }
    }
  }
}

/// Verifies positive fidelity proofs pass Lean and every old wrong assertion is refuted on its exact line.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_model_fidelity(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("model-fidelity-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("model-fidelity-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto pos_path = al_at_c<0>(st);
    const auto neg_path = al_at_c<1>(st);
    const auto want = al_at_c<2>(st);
    const auto no_sorry_src = al_at_c<3>(st);
    const auto px = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "fid_pos", pos_path, use_pre);
    const auto nx = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "fid_neg", neg_path, use_pre);
    const auto nr = xal_st_fid_eval_neg(nx, want);
    const auto prc = al_nth(int64_t{0}, px);
    const auto pout = al_nth(int64_t{1}, px);
    const auto perr = al_nth(int64_t{2}, px);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(pout, perr);
    const auto no_warn = xal_st_no_warn_p(pout, perr);
    const auto pass = al_and(
      (prc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_at_c<0>(nr),
          [&]() -> AlVal {
            return al_and(
              no_sorry_src,
              [&]() -> AlVal {
                return al_and(no_sorry_ax, [&]() -> AlVal { return no_warn; });
              }
            );
          }
        );
      }
    );
    return xal_st_report(
      "model-fidelity-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 old_wrong_values_each_refused (true counterparts proved) ", al_at_c<1>(nr)); }, [&]() { return al_cat("pos_rc=", al_str(prc), " pos_err=", perr, " pos_out=", pout, " ", al_at_c<1>(nr)); })
    );
  }
}

/// t iff the program translates and the emitted Lean contains `needle` ("" = any).
[[nodiscard]] AlVal xal_st_translates_with_p(auto forms, auto mod, auto needle) {
  const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program(forms, mod);
  if (al_is_null(ok)) {
    return nullptr;
  } else {
    return xal_str_contains_p(lean_code, needle);
  }
}

/// Reader parity + fail-closed constructor forms (no lean needed).
/// Corpus of tricky Alien syntax (bar-escaped symbols, strings, dotted pairs, vectors, comments) for reader parity checks.
[[nodiscard]] AlVal xal_st_reader_corpus() {
  return al_list(
    "(eq (quote |\"|) (quote |\"|))",
    "'|a b| '|a\\|b| |Mixed Case|",
    "\"x\\qy\\n\" \"tab\\there\" \"\"",
    "(a . b) (a b . c) (a |.| b)",
    "#(1 2 #(3)) '#(a)",
    "; comment with |bar and \"quote\n (x) ; trailing",
    "ABC aBc 'XyZ",
    "'''x ''(a)",
    "-5 +5 007 - -x 1/2 1e 1. .5 0x1f a.b e5",
    "'|1.5| '|-0.0| '|nil| '|| (quote |t|)"
  );
}

/// Corpus of float literals (bare, quoted, nested in vectors/pairs) that `xal-parse-lisp` must reject.
[[nodiscard]] AlVal xal_st_reader_float_bad() {
  return al_list(
    "1.5",
    "-0.0",
    "'(a 1e5)",
    "#(1 2.5e3)",
    "(f (list 2E-3 +1.25 1.0e+22))",
    "'(a . 1.5)"
  );
}

/// Verifies `xal-parse-lisp` returns ASTs `equal` to the compiler's builtin `parse-lisp` on every corpus snippet.
[[nodiscard]] bool xal_st_reader_all_agree_p(XalStrlist srcs) {
  return al_truthy(xal_list_all_p(
    [=](auto s) -> AlVal {
      const auto r = xal_parse_lisp(s);
      return al_and(al_head(r), [&]() -> AlVal { return al_equal(al_tail(r), al_parse_lisp(s)); });
    },
    srcs
  ));
}

/// Offline self-test verifying reader parity with `parse-lisp`, bar-escaped symbol extraction, and f64 literal rejection.
// effects: !io
[[nodiscard]] AlVal xal_st_reader_parity() {
  const auto agree = xal_st_reader_all_agree_p(xal_st_reader_corpus());
  const auto bad_rej = xal_st_all_parse_fail_p(xal_st_reader_float_bad());
  const auto r1 = xal_parse_lisp("(eq (quote |\"|) (quote |\"|))");
  const auto eq_form = al_head(al_tail(r1));
  const auto two_args = (xal_proper_list_len(al_tail(eq_form)) == int64_t{2});
  const auto qsym = al_head(al_tail(al_head(al_tail(eq_form))));
  const auto sym_ok = al_equal(al_str(qsym), "\"");
  const auto r2 = xal_parse_lisp("'|a\\|b|");
  const auto esc_ok = al_equal(al_str(al_head(al_tail(al_head(al_tail(r2))))), "a|b");
  const auto r3 = xal_parse_lisp("(def f (x) (if (eq (quote |\"|) (quote |\"|)) 111 222))");
  const auto lean_ok = [&]() -> AlVal {
    if (al_truthy(al_head(r3))) {
      return xal_st_translates_with_p(
        al_tail(r3),
        "RdrTest",
        "(aEq (AVal.sym \"\\\"\") (AVal.sym \"\\\"\"))"
      );
    } else {
      return nullptr;
    }
  }();
  const auto pass = al_and(
    agree,
    [&]() -> AlVal {
      return al_and(
        bad_rej,
        [&]() -> AlVal {
          return al_and(
            two_args,
            [&]() -> AlVal {
              return al_and(
                sym_ok,
                [&]() -> AlVal {
                  return al_and(esc_ok, [&]() -> AlVal { return lean_ok; });
                }
              );
            }
          );
        }
      );
    }
  );
  return xal_st_report(
    "reader-parity-parse-lisp",
    pass,
    al_if(al_truthy(pass), [&]() { return al_cat("corpus=", al_str(xal_proper_list_len(xal_st_reader_corpus())), " agrees with builtin parse-lisp; |\"| and |a\\|b| symbols; float literals rejected"); }, [&]() { return al_cat("agree=", (al_truthy(agree) ? "t" : "nil"), " bad_rej=", (al_truthy(bad_rej) ? "t" : "nil"), " two_args=", (al_truthy(two_args) ? "t" : "nil"), " sym=", (al_truthy(sym_ok) ? "t" : "nil"), " esc=", (al_truthy(esc_ok) ? "t" : "nil"), " lean=", (al_truthy(lean_ok) ? "t" : "nil")); })
  );
}

/// Offline self-test confirming the Lean kernel-output gate rejects every compiler-trust escape hatch, not only sorry.
// effects: !io
[[nodiscard]] AlVal xal_st_kernel_trust_reject() {
  const auto clean = xal_st_no_sorry_ax_p("'st_ok' does not depend on any axioms\n", "");
  const auto sorry_rej = (!(al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [sorryAx]\n", ""))));
  const auto nat_rej = (!(al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [st_bad._native.decide.ax_1_1]\n", ""))));
  const auto nd_rej = (!(al_truthy(xal_st_no_sorry_ax_p(
    "",
    "'st_bad' depends on axioms: [st_bad._native.native_decide.ax_1_1]\n"
  ))));
  const auto orb_rej = (!(al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [Lean.ofReduceBool]\n", ""))));
  const auto tc_rej = (!(al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [Lean.trustCompiler]\n", ""))));
  const auto allow_ok = xal_st_no_sorry_ax_p(
    "'st_ok' depends on axioms: [propext,\n Classical.choice,\n Quot.sound]\n",
    ""
  );
  const auto other_rej = (!(al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [propext, Evil.ax]\n", ""))));
  const auto pass = al_and(
    clean,
    [&]() -> AlVal {
      return al_and(
        sorry_rej,
        [&]() -> AlVal {
          return al_and(
            nat_rej,
            [&]() -> AlVal {
              return al_and(
                nd_rej,
                [&]() -> AlVal {
                  return al_and(
                    orb_rej,
                    [&]() -> AlVal {
                      return al_and(
                        tc_rej,
                        [&]() -> AlVal {
                          return al_and(allow_ok, [&]() -> AlVal { return other_rej; });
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
  return xal_st_report(
    "kernel-trust-axioms-rejected",
    pass,
    al_if(al_truthy(pass), [&]() { return "sorryAx, _native.decide, native_decide, ofReduceBool and trustCompiler rejected; only propext/Classical.choice/Quot.sound allowed"; }, [&]() { return al_cat("clean=", (al_truthy(clean) ? "t" : "nil"), " sorry=", (al_truthy(sorry_rej) ? "t" : "nil"), " native=", (al_truthy(nat_rej) ? "t" : "nil"), " native_decide=", (al_truthy(nd_rej) ? "t" : "nil"), " ofReduceBool=", (al_truthy(orb_rej) ? "t" : "nil"), " trustCompiler=", (al_truthy(tc_rej) ? "t" : "nil"), " allowlist=", (al_truthy(allow_ok) ? "t" : "nil"), " other_axiom=", (al_truthy(other_rej) ? "t" : "nil")); })
  );
}

/// Offline self-test confirming bare nullary ADT constructors fail closed in expression position while `(None)` works.
// effects: !io
[[nodiscard]] AlVal xal_st_bare_ctor_reject() {
  const auto bad = al_list(
    "(data Opt (Some (v i64)) None) (def m () (str None))",
    "(data Opt (Some (v i64)) None) (def m () (match None ((Some z) z) (None 0)))",
    "(data Opt (Some (v i64)) None) (def m () (equal None None))",
    "(data Opt (Some (v i64)) None) (def m () (list None (Some 1)))"
  );
  const auto good = xal_parse_lisp("(data Opt (Some (v i64)) None) (def m () (str (None))) (def n () (match (None) ((Some z) z) (None 0)))");
  const auto good_ok = al_if(al_truthy(al_head(good)), [&]() { return xal_st_translates_with_p(al_tail(good), "BareTest", ""); }, [&]() { return nullptr; });
  const auto rej = xal_st_all_rejected_p(bad);
  const auto pass = al_and(rej, [&]() -> AlVal { return good_ok; });
  return xal_st_report(
    "bare-nullary-ctor-fail-closed",
    pass,
    al_if(al_truthy(pass), [&]() { return "bare nullary constructor in expression position rejected (function value at runtime); (None) and the pattern None accepted"; }, [&]() { return al_cat("rejected=", (al_truthy(rej) ? "t" : "nil"), " good=", (al_truthy(good_ok) ? "t" : "nil")); })
  );
}

/// One negative source per primitive name: a call with the parameter list `params` (also the argument list) when
/// `call` is true, else a bare reference as a value.
// local
[[nodiscard]] std::vector<std::string> xal_st_native_prim_srcs(std::vector<std::string> ops, bool call, std::string params, std::vector<std::string> acc) {
  if (al_list_empty(ops)) {
    return acc;
  } else {
    return xal_st_native_prim_srcs(
      al_tail(ops),
      call,
      params,
      al_cons(al_if(call, [&]() { return al_cat("(def f (", params, ") (", al_head(ops), " ", params, "))"); }, [&]() { return al_cat("(def g () ", al_head(ops), ")"); }), acc)
    );
  }
}

/// Offline self-test confirming every native byte/word primitive without a Lean model fails closed in call and in value
/// position (a first-class reference would otherwise extract to an unbound or user-aliased Lean name), while a local
/// binding that reuses a primitive's name is still an ordinary variable. A constrained generic returning a native byte
/// scan's i64 as its type variable fails in the T9C audit itself, with the trait error.
// effects: !io
[[nodiscard]] AlVal xal_st_native_prim_reject() {
  const auto ops = al_list(
    "bytes-find-non-ascii",
    "bytes-find-html-special",
    "u8-vec-copy-str",
    "u8-vec-copy-str-2d",
    "u8-vec-blit-2d",
    "strbuf-push-backref!",
    "bytes-f64-at",
    "bytes-f32-at",
    "bytes-f64be-at",
    "bytes-ascii-upcase",
    "bytes-ascii-downcase",
    "strbuf-push-f64!",
    "strbuf-push-f32!"
  );
  const auto ops4 = al_list("bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low");
  const auto ops1 = al_list("f64->bits", "bits->f64");
  const auto calls = xal_st_native_prim_srcs(
    ops,
    true,
    "a b",
    xal_st_native_prim_srcs(
      ops4,
      true,
      "s a b k",
      xal_st_native_prim_srcs(ops1, true, "a", {})
    )
  );
  const auto values = xal_st_native_prim_srcs(
    ops,
    false,
    "",
    xal_st_native_prim_srcs(ops4, false, "", xal_st_native_prim_srcs(ops1, false, "", {}))
  );
  const auto alias = al_list(
    "(def bytes_ascii_upcase () 42) (def h () bytes-ascii-upcase)",
    "(def h ((xs (list i64))) -> (list i64) (cons bytes-f64-at xs))"
  );
  const auto good = xal_parse_lisp("(def ok-p (bytes-f64-at) bytes-f64-at) (def ok-l () (let ((fxmulhi 3)) (+ fxmulhi 1)))");
  const auto good_ok = al_if(al_truthy(al_head(good)), [&]() { return xal_st_translates_with_p(al_tail(good), "NativeOk", ""); }, [&]() { return nullptr; });
  const auto needle = "No Lean model for native primitive ";
  const auto call_rej = xal_st_all_rejected_with_p(calls, needle);
  const auto val_rej = xal_st_all_rejected_with_p(al_append(values, alias), needle);
  const auto sh = "(trait (Sh a) (shw ((x a)) -> str)) (impl (Sh i64) (def shw ((x i64)) -> str \"i\")) (def (bad (a Sh)) ((x a) (s str)) -> a ";
  const auto t9c_rej = al_and(
    xal_st_all_rejected_with_p(
      al_list(
        al_cat(sh, "(bytes-find-byte s 0 60))"),
        al_cat(sh, "(bytes-find-html-special s 0))"),
        al_cat(sh, "(crc32-ieee-str 0 s 0 0))"),
        al_cat(sh, "(crc32-ieee-u8-vec 0 (u8-vec-make 0 0) 0 0))"),
        al_cat(sh, "(adler32-update 1 s 0 0))"),
        al_cat(sh, "(adler32-combine 1 1 0))"),
        al_cat(sh, "(u8-vec-u16-at (u8-vec-make 8 0) 0))"),
        al_cat(sh, "(u8-vec-u32-at (u8-vec-make 8 0) 0))"),
        al_cat(sh, "(u8-vec-u56-at (u8-vec-make 8 0) 0))")
      ),
      "Trait error: return in constrained generic bad expected a, got i64"
    ),
    [&]() -> AlVal {
      return xal_st_all_rejected_with_p(
        al_list(
          al_cat(sh, "(u8-vec-set-u16 (u8-vec-make 8 0) 0 1))"),
          al_cat(sh, "(u8-vec-set-u32 (u8-vec-make 8 0) 0 1))"),
          al_cat(sh, "(u8-vec-set-u56 (u8-vec-make 8 0) 0 1))"),
          al_cat(sh, "(u8-vec-copy (u8-vec-make 8 0) 0 (u8-vec-make 8 0) 0 0))"),
          al_cat(sh, "(u8-vec-fill (u8-vec-make 8 0) 0 0 0))")
        ),
        "Trait error: return in constrained generic bad expected a, got u8-vec"
      );
    }
  );
  const auto pass = al_and(
    call_rej,
    [&]() -> AlVal {
      return al_and(
        val_rej,
        [&]() -> AlVal {
          return al_and(good_ok, [&]() -> AlVal { return t9c_rej; });
        }
      );
    }
  );
  return xal_st_report(
    "native-primitive-fail-closed",
    pass,
    al_if(al_truthy(pass), [&]() { return al_cat("15 unmodeled native primitives rejected in call and value position; bound locals with their names accepted; ", "i64 byte-scan results returned as a type variable fail the T9C audit"); }, [&]() { return al_cat("calls=", (al_truthy(call_rej) ? "t" : "nil"), " values=", (al_truthy(val_rej) ? "t" : "nil"), " good=", (al_truthy(good_ok) ? "t" : "nil"), " t9c=", (al_truthy(t9c_rej) ? "t" : "nil")); })
  );
}

/// Findings HIGH-1 (data-constructor representation), HIGH-2 (typed i64 range), LOW (bare nullary constructor).
/// Every expected value was observed from the COMPILED runtime (build/alien --run); the runtime's numeric ADT tag ids
/// (printed as numbers, compilation dependent) are unmodelled, and out-of-range typed i64 values trap (-> AVal.err).
/// Paired fidelity table pinning opaque ADT tags, 61/64-bit typed i64 overflow guards, injective tags, and bigint literal shifts.
[[nodiscard]] AlVal xal_st_sound2_entries() {
  const auto td = xal_st_fid_tac_decide();
  const auto tagv = "Fid2.AVal.vec [.err \"__data_3:opt:some\", .int 5]";
  const auto ovf = "Fid2.aUnmodelled \"vec-ref-err\" (.pair (.err \"i64-range\") (.int 1))";
  return al_list(
    xal_st_fid_entry(
      "data_str",
      "Fid2.dstr",
      ".str \"(#(__data_3:opt:some 5) #(__data_3:opt:none) #(__struct_pt 1 2))\"",
      al_cat("Fid2.aUnmodelled \"str\" (Fid2.aList [", tagv, ", .vec [.err \"__data_3:opt:none\"], .rawStruct 0 \"__struct_pt\" [.int 1, .int 2]])"),
      td
    ),
    xal_st_fid_entry(
      "data_tag",
      "Fid2.dtag",
      ".sym \"__data_3:opt:some\"",
      al_cat("Fid2.aUnmodelled \"vec-ref-err\" (.pair (", tagv, ") (.int 0))"),
      td
    ),
    xal_st_fid_entry(
      "i64_ret_ovf",
      "Fid2.fovf",
      ".int 1152921504606846976",
      ".err \"i64-range\"",
      td
    ),
    xal_st_fid_entry(
      "i64_param_ovf",
      "Fid2.fnegovf",
      ".int (-1152921504606846977)",
      ".err \"i64-range\"",
      td
    ),
    xal_st_fid_entry("raw_struct_ovf", "Fid2.prawovf", ".int 9223372036854775808", ovf, td),
    xal_st_fid_entry("mixed_struct_ovf", "Fid2.mixovf", ".int 1152921504606846976", ovf, td),
    xal_st_fid_entry("struct_with_ovf", "Fid2.mixwith", ".int 1152921504606846976", ovf, td),
    xal_st_fid_entry("data_ctor_ovf", "Fid2.optovf", ".int 0", ".err \"i64-range\"", td),
    xal_st_fid_entry("tag_collision_equal", "Fid2.tce", "Fid2.aTrue", ".nil", td),
    xal_st_fid_entry("tag_collision_match", "Fid2.tcm", ".int 1", ".int 0", td),
    xal_st_fid_entry("fxshl_big_equal", "Fid2.fsl", ".nil", "Fid2.aTrue", td),
    xal_st_fid_entry("fxshl_big_val", "Fid2.fsl2", ".err \"not-fixnum\"", ".int 2", td),
    xal_st_fid_entry("fxshr_big_val", "Fid2.fsr", ".err \"not-fixnum\"", ".int 4", td),
    xal_st_fid_entry("fxshl_negbig_val", "Fid2.fsn", ".err \"not-fixnum\"", ".int 0", td),
    xal_st_fid_entry("fxshl_big_if", "Fid2.fsb", ".int 8", ".int 7", td),
    xal_st_fid_entry("fxshl_big_null", "Fid2.fsnull", "Fid2.aTrue", ".nil", td),
    xal_st_fid_entry("match_fall_if", "(Fid2.mfall (.int 42))", ".int 100", ".int 200", td),
    xal_st_fid_entry(
      "match_fall_null",
      "(Fid2.mfallnull (.int 42))",
      ".nil",
      "Fid2.aTrue",
      td
    ),
    xal_st_fid_entry(
      "equal_f64_nan",
      "(Fid2.aEqual (.float 0x7FF8000000000000) (.float 0x7FF8000000000000))",
      ".nil",
      "(Fid2.aUnmodelled \"equal-nan\" (.pair (.float 0x7FF8000000000000) (.float 0x7FF8000000000000)))",
      td
    ),
    xal_st_fid_entry(
      "equal_f32v_nan",
      "(Fid2.aEqual (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000]))",
      ".nil",
      "(Fid2.aUnmodelled \"equal-nan\" (.pair (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000])))",
      td
    ),
    xal_st_fid_entry(
      "map_get_nan",
      "(Fid2.aMapGet (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))",
      ".nil",
      "(Fid2.aUnmodelled \"map-get-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))",
      td
    ),
    xal_st_fid_entry(
      "map_has_nan",
      "(Fid2.aMapHas (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))",
      ".nil",
      "(Fid2.aUnmodelled \"map-has-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))",
      td
    ),
    xal_st_fid_entry(
      "assoc_nan",
      "(Fid2.aAssoc (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)]))",
      ".nil",
      "(Fid2.aUnmodelled \"assoc-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)])))",
      td
    ),
    xal_st_fid_entry(
      "member_nan",
      "(Fid2.aMember (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000]))",
      ".nil",
      "(Fid2.aUnmodelled \"member-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000])))",
      td
    ),
    xal_st_fid_entry(
      "vec_lit_quoted",
      "(Fid2.veclit (.int 5))",
      ".vec [.int 6, .int 2]",
      ".vec [Fid2.aList [.sym \"+\", .sym \"x\", .int 1], .int 2]",
      td
    ),
    xal_st_fid_entry(
      "member_data_tag",
      "(Fid2.aMember (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]]))",
      ".nil",
      "(Fid2.aUnmodelled \"member-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]])))",
      td
    ),
    xal_st_fid_entry(
      "assoc_data_tag",
      "(Fid2.aAssoc (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)]))",
      ".nil",
      "(Fid2.aUnmodelled \"assoc-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)])))",
      td
    ),
    xal_st_fid_entry(
      "map_get_data_tag",
      "(Fid2.aMapGet (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
      ".nil",
      "(Fid2.aUnmodelled \"map-get-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
      td
    ),
    xal_st_fid_entry(
      "map_get_or_data_tag",
      "(Fid2.aMapGetOr (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 99))",
      ".int 99",
      "(Fid2.aUnmodelled \"map-get-or-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
      td
    ),
    xal_st_fid_entry(
      "map_has_data_tag",
      "(Fid2.aMapHas (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
      ".nil",
      "(Fid2.aUnmodelled \"map-has-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
      td
    ),
    xal_st_fid_entry(
      "map_put_data_tag",
      "(Fid2.aMapPut (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 2))",
      "(.map [(.vec [.int 402664, .int 5], .int 2), (.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])",
      "(Fid2.aUnmodelled \"map-put-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.pair (.vec [.int 402664, .int 5]) (.int 2))))",
      td
    ),
    xal_st_fid_entry(
      "map_del_data_tag",
      "(Fid2.aMapDel (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
      "(.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])",
      "(Fid2.aUnmodelled \"map-del-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
      td
    ),
    xal_st_fid_entry(
      "adt_guard_corrupt_arity",
      "(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.err \"__data_3:opt:some\"])))",
      ".nil",
      "Fid2.aTrue",
      td
    ),
    xal_st_fid_entry(
      "adt_guard_forged_int",
      "(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.int 402664, .int 5])))",
      ".nil",
      "(Fid2.aBool (Fid2.aIsUnmodelledTag \"data:__data_3:opt:some\" (.vec [.int 402664, .int 5])))",
      td
    ),
    xal_st_fid_entry(
      "sym_bar_upper",
      "(Fid2.aStr (Fid2.aList [.sym \"Foo\"]))",
      ".str \"(Foo)\"",
      ".str \"(|Foo|)\"",
      td
    )
  );
}

/// Positive-only theorems confirming valid ADT equality/matching, in-range i64 values, raw structs, and `_` identifiers.
[[nodiscard]] AlVal xal_st_sound2_plain() {
  const auto td = xal_st_fid_tac_decide();
  return al_list(
    std::vector<AlVal>{"data_eq", "Fid2.deq", "Fid2.aTrue", td},
    std::vector<AlVal>{"data_ne", "Fid2.dne", ".nil", td},
    std::vector<AlVal>{
      "data_len",
      "Fid2.dlen",
      "Fid2.aList [.int 2, .int 1, Fid2.aTrue]",
      td,
    },
    std::vector<AlVal>{"data_match", "Fid2.dmatch", ".int 5", td},
    std::vector<AlVal>{"data_match_none", "Fid2.dmatch2", ".int 0", td},
    std::vector<AlVal>{"i64_ok", "Fid2.fok", ".int 6", td},
    std::vector<AlVal>{"tag_collision_match2", "Fid2.tcm2", ".int 1", td},
    std::vector<AlVal>{"underscore_ident", "Fid2.usc", ".int 7", td},
    std::vector<AlVal>{"i64_min_ok", "Fid2.fmin", ".int (-1152921504606846975)", td},
    std::vector<AlVal>{
      "no_ret_annot_no_ret_check",
      "Fid2.gnr",
      ".int 1152921504606846976",
      td,
    },
    std::vector<AlVal>{"raw_struct_2p60_ok", "Fid2.praw", ".int 1152921504606846976", td},
    std::vector<AlVal>{
      "raw_struct_with_i64max_ok",
      "Fid2.ptwith",
      ".int 9223372036854775807",
      td,
    },
    std::vector<AlVal>{"reader_bar_quote", "Fid2.rdr", "Fid2.aTrue", td}
  );
}

/// Renders `theorem pos2_<name>` lines from the plain soundness2 positive theorem table.
[[nodiscard]] AlVal xal_st_sound2_plain_lines(auto items) {
  if (al_is_null(items)) {
    return nullptr;
  } else {
    const auto e = al_head(items);
    return al_cons(al_cat("theorem pos2_", al_at_c<0>(e), " : ", al_at_c<1>(e), " = ", al_at_c<2>(e), " := by ", al_at_c<3>(e)), xal_st_sound2_plain_lines(al_tail(items)));
  }
}

/// Prepares the positive and negative Lean files testing ADT tag opacity, i64 range guards, and literal bigint shifts.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_soundness2(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat("(data Opt (Some (v i64)) None)\n", "(struct pt (x i64) (y i64))\n", "(struct mix (x i64) (s str))\n", "(def f ((x i64)) -> i64 (+ x 1))\n", "(def idf ((x i64)) -> i64 x)\n", "(def g ((x i64)) (+ x 1))\n", "(def dstr () (str (list (Some 5) (None) (make-pt 1 2))))\n", "(def dtag () (vec-ref (Some 5) 0))\n", "(def deq () (equal (Some 5) (Some 5)))\n", "(def dne () (equal (Some 5) (None)))\n", "(def dlen () (list (vec-len (Some 5)) (vec-len (None)) (vecp (Some 5))))\n", "(def dmatch () (match (Some 5) ((Some z) z) ((None) 0)))\n", "(def dmatch2 () (match (None) ((Some z) z) ((None) 0)))\n", "(def fovf () (f 1152921504606846975))\n", "(def fok () (f 5))\n", "(def fmin () (f -1152921504606846976))\n", "(def fnegovf () (idf -1152921504606846977))\n", "(def gnr () (g 1152921504606846975))\n", "(def praw () (pt-x (make-pt 1152921504606846976 1)))\n", "(def prawovf () (pt-x (make-pt 9223372036854775808 1)))\n", "(def mixovf () (mix-x (make-mix 1152921504606846976 \"a\")))\n", "(def mixwith () (mix-x (mix-with-x (make-mix 1 \"a\") 1152921504606846976)))\n", "(def ptwith () (pt-x (pt-with-x (make-pt 1 1) 9223372036854775807)))\n", "(def optovf () (match (Some 1152921504606846976) ((Some z) z) ((None) 0)))\n", "(def rdr () (eq (quote |\"|) (quote |\"|)))\n", "(data a_b (c))\n(data a (b_c))\n", "(def tce () (equal (c) (b_c)))\n(def isc (x) (match x ((c) 1) (_ 0)))\n(def tcm () (isc (b_c)))\n(def tcm2 () (isc (c)))\n", "(def fsl () (equal (fxshl 1 1152921504606846977) 2))\n(def fsl2 () (fxshl 1 1152921504606846977))\n", "(def fsr () (fxshr 8 1152921504606846977))\n(def fsn () (fxshl 1 -1152921504606846977))\n", "(def fsb () (if (fxshl 1 1152921504606846977) 7 8))\n(def fsnull () (null (fxshl 1 1152921504606846977)))\n", "(def _ (x) x)\n(def usc () (_ 7))\n", "(def mfall (x) (if (match x (1 10)) 100 200))\n", "(def mfallnull (x) (null (match x (1 10))))\n", "(def veclit (x) #((+ x 1) 2))\n");
    const auto pres = xal_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, _dcnt, _lcnt] = xal_translate_program_opts(al_tail(pres), "Fid2", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto scoped = al_cat(lean_code, xal_st_lean_model_scope("Fid2"));
        const auto tab = xal_st_sound2_entries();
        const auto pos_path = al_cat(tmp_dir, "/sound2_pos.lean");
        const auto pos_lean = al_cat(scoped, "\n-- TRUE statements (runtime-observed values), same tactic as the negatives\n", xal_join(xal_st_sound2_plain_lines(xal_st_sound2_plain()), "\n"), "\n", xal_join(xal_st_fid_pos_lines(tab), "\n"), "\n", "-- R29: aPrint has no depth-256 vector truncation (length at depth 257 is 772, matching rt_b_format_sexp).\n", "def mkNestR29 : Nat -> Fid2.AVal | 0 => .int 0 | n + 1 => .vec [mkNestR29 n]\n", "theorem pos2_print_nest_len (n : Nat) : (Fid2.aPrint (mkNestR29 n)).utf8ByteSize = 3 * n + 1 := by\n", "  induction n with\n", "  | zero => simp [mkNestR29, Fid2.aPrint]; decide\n", "  | succ k ih =>\n", "    have h1 : \"#(\".utf8ByteSize = 2 := by decide\n", "    have h2 : \")\".utf8ByteSize = 1 := by decide\n", "    simp [mkNestR29, Fid2.aPrint, Fid2.aPrintItems, Fid2.aPrintItemsTail, String.utf8ByteSize_append, ih, h1, h2]; omega\n", "theorem pos2_print_depth_257 : (Fid2.aPrint (mkNestR29 257)).utf8ByteSize = 772 := by\n", "  simpa using pos2_print_nest_len 257\n", "#print axioms pos_data_str\n#print axioms pos_i64_ret_ovf\n#print axioms pos2_data_match\n#print axioms pos2_print_depth_257\n");
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(pos_lean, "sorry"))));
        const auto neg_prep = xal_st_fid_prep_neg(tmp_dir, "sound2", scoped, xal_st_fid_neg_lines(tab));
        const auto neg_path = al_at_c<0>(neg_prep);
        const auto want = al_at_c<1>(neg_prep);
        (void)(al_write_file(pos_path, pos_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("sound2_pos", pos_path), al_list("sound2_neg", neg_path)),
          std::vector<AlVal>{pos_path, neg_path, want, no_sorry_src},
        };
      }
    }
  }
}

/// Evaluates the Lean kernel results for the soundness2 positive proofs and paired negative refutations.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_soundness2(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("soundness-data-i64-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("soundness-data-i64-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto pos_path = al_at_c<0>(st);
    const auto neg_path = al_at_c<1>(st);
    const auto want = al_at_c<2>(st);
    const auto no_sorry_src = al_at_c<3>(st);
    const auto px = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "sound2_pos", pos_path, use_pre);
    const auto nx = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "sound2_neg", neg_path, use_pre);
    const auto nr = xal_st_fid_eval_neg(nx, want);
    const auto prc = al_nth(int64_t{0}, px);
    const auto pout = al_nth(int64_t{1}, px);
    const auto perr = al_nth(int64_t{2}, px);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(pout, perr);
    const auto no_warn = xal_st_no_warn_p(pout, perr);
    const auto pass = al_and(
      (prc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          al_at_c<0>(nr),
          [&]() -> AlVal {
            return al_and(
              no_sorry_src,
              [&]() -> AlVal {
                return al_and(no_sorry_ax, [&]() -> AlVal { return no_warn; });
              }
            );
          }
        );
      }
    );
    return xal_st_report(
      "soundness-data-i64-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 true runtime values proved; old false statements each refused: ", al_at_c<1>(nr)); }, [&]() { return al_cat("pos_rc=", al_str(prc), " pos_err=", perr, " pos_out=", pout, " ", al_at_c<1>(nr)); })
    );
  }
}

/// Prepares offline `->>` rejection checks and a live Lean kernel test verifying `->>` expansion and `cond` semantics.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_thread(auto lean_bin, auto tmp_dir, auto use_pre) {
  const auto bad_ok = xal_st_all_rejected_p(
    al_list(
      "(def b1 () (->>))",
      "(def b2 () (->> 1 42))",
      "(def b3 () (->> 1 quote))",
      "(def b4 () (->> 1 (let ((x 2)) x)))",
      "(def b5 () (->> 1 (->> 2)))",
      "(def b6 () (->> 1 (nil 2)))",
      "(def b7 () (->> 1 (42 2)))",
      "(def b8 () (->> 1 (+ 2) . 3))",
      "(def b9 () (->> 1 t))",
      "(def b10 (x) (case x ((1 . 2) 1) (else 0)))"
    )
  );
  const auto imp_res = [&]() -> AlVal {
    const auto pr = xal_parse_lisp("(def b8 () (->> 1 (+ 2) . 3))");
    if (al_truthy(al_head(pr))) {
      const auto [ok, msg, _d, _l] = xal_translate_program(al_tail(pr), "ImpTest");
      return al_and(al_is_null(ok), [&]() -> AlVal { return xal_str_contains_p(msg, "Malformed ->>"); });
    } else {
      return nullptr;
    }
  }();
  const auto cq_ok = [&]() -> AlVal {
    const auto pr = xal_parse_lisp("(def cq (x) (case x (quote (->> 1 (+ 2))) (else 0)))");
    if (al_truthy(al_head(pr))) {
      const auto [ok, _lc, _d, _l] = xal_translate_program(al_tail(pr), "CaseQuoteThread");
      return (!al_is_null(ok));
    } else {
      return nullptr;
    }
  }();
  const auto src = al_cat("(module mt (export run)\n", "  (def add1 ((n i64)) -> i64 (+ n 1))\n", "  (def run ((n i64)) -> i64 (->> n add1 (* 2))))\n", "(import mt)\n", "(def sub-from ((a i64) (b i64)) -> i64 (- a b))\n", "(def pipe-test ((x i64)) -> i64\n", "  (->> (->> x (+ 2)) (sub-from 20) mt/run))\n", "(def pipe-id ((x i64)) -> i64 (->> x))\n", "(def cond-t ((x i64)) -> i64 (cond ((= x 1) 10) (t 20)))\n", "(def cond-shadow-else () (let ((else nil)) (cond (else 1) (t 2))))\n");
  const auto pres = xal_parse_lisp(src);
  if (al_is_null(bad_ok) ||
    al_is_null(imp_res) ||
    al_is_null(cq_ok) ||
    al_is_null(al_head(pres))) {
    return std::vector<AlVal>{
      al_sym("done"),
      nullptr,
      [&]() -> AlVal {
        if (al_is_null(bad_ok)) {
          return "malformed ->> accepted";
        } else if (al_is_null(imp_res)) {
          return "improper ->> wrong error";
        } else if (al_is_null(cq_ok)) {
          return "case-quote ->> expansion skipped";
        } else {
          return al_tail(pres);
        }
      }(),
    };
  } else if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto [ok, lean_code, dcnt, _lcnt] = xal_translate_program_opts(al_tail(pres), "ThreadTest", use_pre);
    if (al_is_null(ok)) {
      return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
    } else {
      const auto p = al_cat(tmp_dir, "/thread_test.lean");
      const auto full = al_cat(lean_code, xal_st_lean_model_scope("ThreadTest"), "\ntheorem st_thread_eval : ThreadTest.pipe_test_typed 5 = 28 ∧ ThreadTest.pipe_id_typed 42 = 42 ∧ ThreadTest.mt_run_typed 3 = 8 ∧ ThreadTest.cond_t_typed 2 = 20 ∧ ThreadTest.cond_shadow_else = .int 2 := by model_decide\n", "#print axioms st_thread_eval\n");
      const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full, "sorry"))));
      (void)(al_write_file(p, full));
      return std::vector<AlVal>{
        al_sym("run"),
        al_list(al_list("thread_test", p)),
        std::vector<AlVal>{p, dcnt, no_sorry_src},
      };
    }
  }
}

/// Evaluates the Lean kernel result for the `->>` thread-last expansion self-test.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_thread(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("thread-last-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("thread-last-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto p = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto no_sorry_src = al_at_c<2>(st);
    const auto rx = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "thread_test", p, use_pre);
    const auto rc = al_nth(int64_t{0}, rx);
    const auto out = al_nth(int64_t{1}, rx);
    const auto err = al_nth(int64_t{2}, rx);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto no_warn = xal_st_no_warn_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          no_sorry_src,
          [&]() -> AlVal {
            return al_and(no_sorry_ax, [&]() -> AlVal { return no_warn; });
          }
        );
      }
    );
    return xal_st_report(
      "thread-last-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 bad_rejected=8 defuns=", al_str(dcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " err=", err, " out=", out); })
    );
  }
}

/// Prepares the W5 regression self-test covering (1) nested dependent-`if` auto-discharge
/// (`agent-check`, mirroring `tests/regress/w5_lean_dependent_if_spec.aln`) and (2) a
/// `requires`-only helper (`caller`/`helper`) that lives solely in `_h_req*` hypotheses.
/// Guards the W5 `unfold` -> per-callee guarded `(try unfold <c> at *);` fix so a helper
/// absent from the main goal never aborts the Lean 4 `_spec` tactic again.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_dep_if_req(auto lean_bin, auto tmp_dir, auto use_pre) {
  if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto src = al_cat(";; (1) Nested dependent-if (agent-check) auto-discharge.\n", "(def strict-eq ((x i64)) -> i64\n", "  (requires (and (>= x -2) (<= x 1)))\n", "  (ensures (and (>= result 0) (<= result 1)))\n", "  (if (= x 1) 1 0))\n", "(def strict-neq ((x i64)) -> i64\n", "  (requires (and (>= x -2) (<= x 1)))\n", "  (ensures (and (>= result 0) (<= result 1)))\n", "  (if (= x 0) 1 0))\n", "(def agent-check ((fw i64) (mode i64)) -> i64\n", "  (requires (and (and (>= fw -2) (<= fw 1)) (and (>= mode -2) (<= mode 1))))\n", "  (ensures (and (>= result 0) (<= result 1)))\n", "  (if (= (strict-eq fw) 1) (strict-neq mode) 0))\n", ";; (2) Helper called ONLY inside (requires ...), never in the body/ensures.\n", ";; With bare `unfold caller_typed helper_typed`, Lean 4 aborts because\n", ";; `helper_typed` does not occur in the main goal; guarded per-callee\n", ";; `(try unfold <c> at *);` emission must keep this `_spec` sorry-free.\n", "(def helper ((x i64)) -> i64 (+ x 1))\n", "(def caller ((x i64)) -> i64\n", "  (requires (> (helper x) 0))\n", "  (ensures (>= result 0))\n", "  (if (>= x 0) x 0))\n");
    const auto pres = xal_parse_lisp(src);
    if (al_is_null(al_head(pres))) {
      return std::vector<AlVal>{al_sym("done"), nullptr, al_tail(pres)};
    } else {
      const auto [ok, lean_code, dcnt, lcnt] = xal_translate_program_opts(al_tail(pres), "W5DepIfReq", use_pre);
      if (al_is_null(ok)) {
        return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
      } else {
        const auto lpath = al_cat(tmp_dir, "/w5_dep_if_req.lean");
        const auto has_agent = xal_str_contains_p(lean_code, "theorem agent_check_spec");
        const auto has_caller = xal_str_contains_p(lean_code, "theorem caller_spec");
        const auto has_try_unfold = xal_str_contains_p(lean_code, "try unfold");
        const auto extra_checks = al_cat("\n-- W5 dependent-if + requires-only helper axiom verification\n", "#print axioms W5DepIfReq.strict_eq_spec\n", "#print axioms W5DepIfReq.strict_neq_spec\n", "#print axioms W5DepIfReq.agent_check_spec\n", "#print axioms W5DepIfReq.caller_spec\n");
        const auto full_lean = al_cat(lean_code, xal_st_lean_model_scope("W5DepIfReq"), extra_checks);
        const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full_lean, "sorry"))));
        (void)(al_write_file(lpath, full_lean));
        return std::vector<AlVal>{
          al_sym("run"),
          al_list(al_list("w5_dep_if_req", lpath)),
          std::vector<AlVal>{
            lpath,
            dcnt,
            lcnt,
            has_agent,
            has_caller,
            has_try_unfold,
            no_sorry_src,
          },
        };
      }
    }
  }
}

/// Verifies the W5 nested-dependent-if and requires-only-helper `_spec` theorems pass Lean
/// with zero `sorryAx` and that the extractor emitted guarded `(try unfold ...);` tactics.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_dep_if_req(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("w5-dep-if-req-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("w5-dep-if-req-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto lpath = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto lcnt = al_at_c<2>(st);
    const auto has_agent = al_at_c<3>(st);
    const auto has_caller = al_at_c<4>(st);
    const auto has_try_unfold = al_at_c<5>(st);
    const auto no_sorry_src = al_at_c<6>(st);
    const auto ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "w5_dep_if_req", lpath, use_pre);
    const auto rc = al_nth(int64_t{0}, ex);
    const auto out = al_nth(int64_t{1}, ex);
    const auto err = al_nth(int64_t{2}, ex);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto no_warn = xal_st_no_warn_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          has_agent,
          [&]() -> AlVal {
            return al_and(
              has_caller,
              [&]() -> AlVal {
                return al_and(
                  has_try_unfold,
                  [&]() -> AlVal {
                    return al_and(
                      no_sorry_src,
                      [&]() -> AlVal {
                        return al_and(no_sorry_ax, [&]() -> AlVal { return no_warn; });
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
    return xal_st_report(
      "w5-dep-if-req-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 theorems=4 defuns=", al_str(dcnt), " lean_lines=", al_str(lcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " agent=", (al_truthy(has_agent) ? "t" : "nil"), " caller=", (al_truthy(has_caller) ? "t" : "nil"), " try_unfold=", (al_truthy(has_try_unfold) ? "t" : "nil"), " no_sorry=", (al_truthy(no_sorry_src) ? "t" : "nil"), " no_warn=", (al_truthy(no_warn) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Unit self-test for SCC and fuel membership across branching dependencies, cycles, and declaration orders.
// effects: !io
[[nodiscard]] AlVal xal_st_callgraph_cycles() {
  const auto diamond = al_list(
    std::vector<AlVal>{al_sym("root")},
    std::vector<AlVal>{al_sym("left")},
    std::vector<AlVal>{al_sym("right")},
    std::vector<AlVal>{al_sym("leaf")}
  );
  const auto cg = al_put(al_put(al_put(AlMap{}, al_sym("root"), sexp(al_sym("left"), al_sym("right"))), al_sym("left"), sexp(al_sym("leaf"))), al_sym("right"), sexp(al_sym("leaf")));
  const auto mixed = xal_append_fast(
    diamond,
    al_list(
      std::vector<AlVal>{al_sym("wrapper")},
      std::vector<AlVal>{al_sym("first")},
      std::vector<AlVal>{al_sym("second")},
      std::vector<AlVal>{al_sym("self")}
    )
  );
  const auto mixed_cg = al_put(al_put(al_put(al_put(cg, al_sym("wrapper"), sexp(al_sym("first"), al_sym("leaf"))), al_sym("first"), sexp(al_sym("second"))), al_sym("second"), sexp(al_sym("first"))), al_sym("self"), sexp(al_sym("self")));
  const auto forward = xal_find_cycles(mixed, mixed_cg);
  const auto backward = xal_find_cycles(al_reverse(mixed), mixed_cg);
  const auto fuel_cg = al_put(al_put(al_put(mixed_cg, al_sym("second"), sexp(al_sym("first"), al_sym("helper"))), al_sym("helper"), sexp(al_sym("self"), al_sym("leaf"))), al_sym("outer"), sexp(al_sym("wrapper")));
  const auto fuel_ok = [&]() -> AlVal {
    const auto [nf, mut] = xal_fuel_closures(fuel_cg, forward);
    return ((al_len(nf) == int64_t{6}) &&
      (al_len(mut) == int64_t{4}) &&
      al_has(nf, al_sym("outer")) &&
      al_has(nf, al_sym("wrapper")) &&
      al_has(mut, al_sym("helper")) &&
      (!(al_has(mut, al_sym("wrapper")))) &&
      (!(al_has(nf, al_sym("leaf")))) &&
      al_eq(al_get(nf, al_sym("first")), al_sym("mutual")) &&
      al_eq(al_get(mut, al_sym("self")), al_sym("self")));
  }();
  const auto pass = al_and(
    fuel_ok,
    [&]() -> AlVal {
      return ((al_len(xal_find_cycles(diamond, cg)) == int64_t{0}) &&
        (al_len(xal_find_cycles(al_reverse(diamond), cg)) == int64_t{0}) &&
        (al_len(forward) == int64_t{3}) &&
        al_eq(al_get(forward, al_sym("first")), al_sym("mutual")) &&
        al_eq(al_get(forward, al_sym("second")), al_sym("mutual")) &&
        al_eq(al_get(forward, al_sym("self")), al_sym("self")) &&
        al_is_null(al_get(forward, al_sym("wrapper"))) &&
        al_is_null(al_get(forward, al_sym("leaf"))) &&
        (al_len(backward) == int64_t{3}) &&
        al_eq(al_get(backward, al_sym("first")), al_sym("mutual")) &&
        al_eq(al_get(backward, al_sym("second")), al_sym("mutual")) &&
        al_eq(al_get(backward, al_sym("self")), al_sym("self")) &&
        al_is_null(al_get(backward, al_sym("wrapper"))) &&
        al_is_null(al_get(backward, al_sym("leaf"))));
    }
  );
  return xal_st_report(
    "callgraph-cycles",
    pass,
    (al_truthy(pass) ? "diamond, mutual and self recursion in both declaration orders; fuel closure stays in its partition" : "incorrect cycle or fuel membership")
  );
}

/// Regression suite covering R5 soundness fixes (match nil fallthrough, NaN equal/map guards, quoted #(...) vecs, and ->> parity).
// effects: !io
[[nodiscard]] AlVal xal_st_r5_soundness() {
  const auto src1 = "(def match-fall (x) (if (match x (1 10)) 100 200)) (def match-fall-null (x) (null (match x (1 10))))";
  const auto p1 = xal_parse_lisp(src1);
  const auto r1 = [&]() -> AlVal {
    if (al_truthy(al_head(p1))) {
      const auto [ok, lc, _dc, _lc] = xal_translate_program(al_tail(p1), "R5M");
      return al_and(
        ok,
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xal_str_contains_p(lc, "AVal.err \"match-failure\"")))),
            [&]() -> AlVal {
              return xal_str_contains_p(lc, "then (AVal.int 10) else AVal.nil");
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  }();
  const auto src2 = al_cat("(def nan-eq-self () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z))) (equal nan nan)))\n", "(def nan-f32v-eq () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z)) (v (f32-vec-from-list (list nan)))) (equal v v)))\n");
  const auto p2 = xal_parse_lisp(src2);
  const auto r2 = [&]() -> AlVal {
    if (al_truthy(al_head(p2))) {
      const auto [ok, lc, _dc, _lc] = xal_translate_program(al_tail(p2), "R5N");
      return al_and(
        ok,
        [&]() -> AlVal {
          return al_and(
            xal_str_contains_p(lc, "aF64IsNaN"),
            [&]() -> AlVal {
              return al_and(
                xal_str_contains_p(lc, "aF32IsNaN"),
                [&]() -> AlVal {
                  return al_and(
                    xal_str_contains_p(lc, "aHasNaN"),
                    [&]() -> AlVal {
                      return al_and(
                        xal_str_contains_p(lc, "aUnmodelled \"equal-nan\""),
                        [&]() -> AlVal {
                          return al_and(
                            xal_str_contains_p(lc, "aUnmodelled \"map-get-nan\""),
                            [&]() -> AlVal {
                              return al_and(
                                xal_str_contains_p(lc, "aUnmodelled \"map-put-nan\""),
                                [&]() -> AlVal {
                                  return al_and(
                                    xal_str_contains_p(lc, "aUnmodelled \"map-has-nan\""),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xal_str_contains_p(lc, "aUnmodelled \"map-del-nan\""),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xal_str_contains_p(lc, "aUnmodelled \"assoc-nan\""),
                                            [&]() -> AlVal {
                                              return xal_str_contains_p(lc, "aUnmodelled \"member-nan\"");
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
    } else {
      return nullptr;
    }
  }();
  const auto src3 = "(def vec-eval-test (x) #((+ x 1) 2)) (def vec-div0 () #((/ 1 0))) (def vec-impure () #((print 1)))";
  const auto p3 = xal_parse_lisp(src3);
  const auto r3 = [&]() -> AlVal {
    if (al_truthy(al_head(p3))) {
      const auto [ok, lc, _dc, _lc] = xal_translate_program(al_tail(p3), "R5V");
      return al_and(
        ok,
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xal_str_contains_p(lc, "aAdd __xal_var_x")))),
            [&]() -> AlVal {
              return xal_str_contains_p(
                lc,
                "(AVal.vec [(AVal.pair (AVal.sym \"+\") (AVal.pair (AVal.sym \"x\") (AVal.pair (AVal.int 1) AVal.nil))), (AVal.int 2)])"
              );
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  }();
  const auto r4 = xal_st_all_rejected_p(
    al_list(
      "(def f (x) (->> x t))",
      "(def f (x) (->> x (defmacro a)))",
      "(def f (x) (->> x (quasiquote a)))"
    )
  );
  const auto pass = al_and(
    r1,
    [&]() -> AlVal {
      return al_and(r2, [&]() -> AlVal { return al_and(r3, [&]() -> AlVal { return r4; }); });
    }
  );
  return xal_st_report(
    "r5-soundness-regression",
    pass,
    al_if(al_truthy(pass), [&]() { return "R5-1 match nil fallthrough, R5-2 NaN equal aUnmodelled, R5-3 quoted #(...) vec, R4-13 ->> parity"; }, [&]() { return al_cat("r1=", (al_truthy(r1) ? "t" : "nil"), " r2=", (al_truthy(r2) ? "t" : "nil"), " r3=", (al_truthy(r3) ? "t" : "nil"), " r4=", (al_truthy(r4) ? "t" : "nil")); })
  );
}

/// Verifies that every negative test snippet parses and fails translation with an error containing `needle`.
[[nodiscard]] AlVal xal_st_all_rejected_with_p(auto srcs, auto needle) {
  if (al_is_null(srcs)) {
    return true;
  } else {
    return xal_let_ok_nil(
      p(xal_parse_lisp(al_head(srcs)))(),
      [&]() -> AlVal {
        const auto [ok, msg, _dc, _lc] = xal_translate_program(p, "RejectTest");
        if (al_is_null(ok) && al_truthy(xal_str_contains_p(msg, needle))) {
          return xal_st_all_rejected_with_p(al_tail(srcs), needle);
        } else {
          return nullptr;
        }
      }()
    );
  }
}

/// Build the well-typed Wave 2 fixture for extraction and Lean kernel checking.
// local
[[nodiscard]] std::string xal_st_wave2_positive_src() {
  return al_cat("(type TopScore i64)\n", "(module TopRefMod\n", "  (export WrapTop make-WrapTop WrapTop-v get-top)\n", "  (struct WrapTop (v TopScore))\n", "  (def get-top ((w WrapTop)) -> TopScore (WrapTop-v w)))\n", "(module ResMod\n", "  (export mod-res-tp)\n", "  (def (mod-res-tp result) ((xs (list result))) -> (list result) xs))\n", "(module M\n", "  (export MScore MTable mswap mbump)\n", "  (type MScore i64)\n", "  (type (MTable v) (map str v))\n", "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n", "    (cons (cdr p) (car p)))\n", "  (def mbump ((s MScore (> s 0))) -> (MScore (> result 1))\n", "    (+ s 1)))\n", "(module N\n", "  (import M :as mm)\n", "  (export use-m MBox make-MBox MBox-v)\n", "  (struct MBox (v mm/MScore))\n", "  (def use-m ((s mm/MScore (> s 0))) -> (mm/MScore (> result 1))\n", "    (mm/mbump s)))\n", "(import M)\n", "(import N :only (use-m))\n", "(import TopRefMod :as tr)\n", "(import ResMod :as rm)\n", "(type Score i64)\n", "(type Env (map str i64))\n", "(type (Table v) (map str v))\n", "(type ScoreTable (Table Score))\n", "(type (Pair2 x) (pair x x))\n", "(type (Quad x) (Pair2 (Pair2 x)))\n", "(type Thunk (fn () Score))\n", "(type BinOp (fn (Score Score) Score))\n", "(struct Player (name str) (score Score) (bag (Table Score)))\n", "(struct SingleScore (val Score))\n", "(struct Hook (run (fn () i64)) (prio Score))\n", "(struct ShadowT (a i64))\n", "(data Outcome (Win (pts Score)) (Lose (env Env)))\n", "(data (WOpt a) (WNone) (WSome (v a)))\n", "(type (WWrap x) (WOpt x))\n", "(def (id a) ((x a)) -> a x)\n", "(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n", "(def (id-let a) ((x a)) -> a (let (((tmp a) x)) tmp))\n", "(def- (local-second a b) ((x a) (y b)) -> b y)\n", "(defun (dup a) ((x a)) -> (pair a a) (cons x x))\n", "(defun-local (snd-pair a b) ((p (pair a b))) -> b (cdr p))\n", "(def (quad-id a) ((q (Quad a))) -> (Quad a) q)\n", "(def (id-res-tp result) ((xs (list result))) -> (list result) xs)\n", "(def (len-shadow ShadowT) ((xs (list ShadowT))) -> (i64 (>= result 0)) (length xs))\n", "(def wrap-wopt ((w (WWrap a))) -> (WWrap (WOpt a)) (WSome w))\n", "(def is-nonempty ((xs list)) -> bool (not (null xs)))\n", "(def list-ref-pred ((xs list)) -> (list (is-nonempty result))\n", "  (requires (not (null xs)))\n", "  xs)\n", "(def add-scores ((a Score (> a 0)) (b Score (> b 0))) -> (Score (> result 0))\n", "  (let (((s Score) (+ a b))) s))\n", "(def outcome-pts ((o Outcome)) -> Score\n", "  (match o ((Win p) p) ((Lose _) 0)))\n", "(def env-get ((e Env)) -> Score (get-or e \"hp\" 0))\n", "(def tbl-get ((tb ScoreTable)) -> Score (get-or tb \"k\" 0))\n", "(def use-unqual ((s MScore) (tb (MTable MScore))) -> MScore (+ s (get-or tb \"x\" 0)))\n", "(def keep-thunk ((f (fn () i64))) -> (fn () i64) f)\n", "(def keep-binop ((f (fn (i64 i64) i64)) (x i64)) -> i64 (+ x 1))\n", "(def keep-alias-fn ((f Thunk) (g BinOp)) -> (pair Thunk BinOp) (cons f g))\n", "(def (keep-poly-fn a b) ((f (fn (a b) a))) -> (fn (a b) a) f)\n", "(def dyn-binop ((f (fn (i64 i64) i64)) (a i64) (b i64)) -> i64 !dyn (funcall f a b))\n", "(law id-self (x) (id x) x)\n", "(law swap-involutive (x y) (swap (swap (cons x y))) (cons x y))\n", "(law id-let-self (x) (id-let x) x)\n", "(law dup-swap (x) (swap (dup x)) (dup x))\n", "(law mod-swap-invol (x y) (mswap (mswap (cons x y))) (cons x y))\n");
}

/// Prepares offline Wave 2 negative checks and a live Lean 4.36.0 kernel suite for polymorphic defs, type aliases, and fn types.
// effects: !fs
[[nodiscard]] AlVal xal_st_prep_wave2(auto lean_bin, auto tmp_dir, auto use_pre) {
  const auto cyc_ok = xal_st_all_rejected_with_p(
    al_list(
      "(type A A) (def f ((x i64)) -> i64 x)",
      "(type A (list A)) (def f ((x i64)) -> i64 x)",
      "(type A B) (type B A) (def f ((x i64)) -> i64 x)",
      "(type (F a) (list (F a))) (def f ((x i64)) -> i64 x)",
      "(type (A x) (B x)) (type (B y) (list (A y))) (def f ((x i64)) -> i64 x)",
      "(type A (fn (A) i64)) (def f ((x i64)) -> i64 x)",
      "(module M (type A B) (type B A) (def f ((x i64)) -> i64 x))"
    ),
    "Type error: cyclic type alias"
  );
  const auto dos_ok = xal_st_all_rejected_with_p(
    al_list("(type (D0 x) (pair x x)) (type (D1 x) (D0 (D0 x))) (type (D2 x) (D1 (D1 x))) (type (D3 x) (D2 (D2 x))) (type (D4 x) (D3 (D3 x))) (type (D5 x) (D4 (D4 x))) (def f ((x (D5 i64))) -> i64 0)"),
    "Type error: type alias expansion limit exceeded"
  );
  const auto terr_ok = xal_st_all_rejected_with_p(
    al_list(
      "(type (Table v) (map str v)) (def f ((x Table)) -> i64 0)",
      "(type (Table v) (map str v)) (def f ((x (Table i64 str))) -> i64 0)",
      "(type (Table v) (map str v)) (def f ((x (Table))) -> i64 0)",
      "(type Score i64) (def f ((x (Score i64))) -> i64 0)",
      "(type Score i64) (def f ((x (Score))) -> i64 0)",
      "(type Score) (def f ((x i64)) -> i64 x)",
      "(type Score i64 str) (def f ((x i64)) -> i64 x)",
      "(type (Bad) i64) (def f ((x i64)) -> i64 x)",
      "(type (Bad a a) (pair a a)) (def f ((x i64)) -> i64 x)",
      "(type i64 str) (def f ((x i64)) -> i64 x)",
      "(type Foo i64) (type Foo str) (def f ((x i64)) -> i64 x)",
      "(type Foo i64) (struct Foo (x i64))",
      "(type Bad UnknownType) (def f ((x i64)) -> i64 x)",
      "(type BadNil nil) (def f ((x i64)) -> i64 x)",
      "(type BadT t) (def f ((x i64)) -> i64 x)",
      "(type BadWc _) (def f ((x i64)) -> i64 x)",
      "(def (bad) ((x i64)) -> i64 x)",
      "(def (bad a a) ((x a)) -> a x)",
      "(def (bad i64) ((x i64)) -> i64 x)",
      "(def (bad !io) ((x i64)) -> i64 x)",
      "(def (bad !vec) ((x i64)) -> i64 x)",
      "(type (Bad !io) i64)",
      "(def (bad a/b) ((x i64)) -> i64 x)",
      "(def (bad 123) ((x i64)) -> i64 x)",
      "(def (bad a . b) ((x a)) -> a x)",
      "(module M (def (bad) ((x i64)) -> i64 x))"
    ),
    "Type error:"
  );
  const auto leak_ok = xal_st_all_rejected_p(
    al_list(
      "(def (id q) ((x q)) -> q x) (def leaked ((x q)) -> q x)",
      "(def (id q) ((x q)) -> q x) (def leaked-let ((x i64)) -> i64 (let (((y q) x)) y))",
      "(type (Table v) (map str v)) (def leaked-tp ((x v)) -> v x)",
      "(def bad-fn1 ((f (fn i64 i64))) -> i64 0)",
      "(def bad-fn2 ((f (fn (i64)))) -> i64 0)",
      "(module M (export f) (type Secret i64) (def f ((x Secret)) -> Secret x)) (import M :as m) (def leak ((x m/Secret)) -> i64 x)",
      "(def bad-nb1 ((v (!vec (!map str i64)))) -> i64 0)",
      "(def bad-nb2 ((v (vec (!vec i64)))) -> i64 0)",
      "(def bad-nb3 ((v (vec !vec))) -> i64 0)",
      "(def bad-nb4 ((v (map str !map))) -> i64 0)",
      "(def bad-nb5 ((v (!list i64))) -> i64 0)",
      "(def bad-arg-nil ((v (vec nil))) -> i64 0)",
      "(def bad-arg-t ((v (list t))) -> i64 0)",
      "(def bad-arg-wc ((v (pair i64 _))) -> i64 0)",
      "(def bad-fn-nil ((f (fn (nil) i64))) -> i64 0)",
      "(struct BadBang1 (v (!vec i64)))",
      "(struct BadBang2 (m (!map str i64)))",
      "(struct BadBang3 (v !vec))",
      "(type UV (!vec i64)) (struct BadBangAlias (v UV))",
      "(struct Foo (a i64)) (def (id Foo) ((x Foo)) -> Foo (ensures (= (Foo-a result) (Foo-a x))) x)",
      "(data Foo (MkFoo (a i64))) (def (id Foo) ((x Foo)) -> Foo (ensures (equal result x)) x)",
      "(data BadDataBang1 (Mk (v (!vec i64))))",
      "(data BadDataBang2 (Mk (v !vec)))",
      "(type UV (!vec i64)) (data BadDataBangAlias (Mk (v UV)))",
      "(def bad-ret1 () -> (list (Bogus)) nil)",
      "(def bad-ret2 () -> (vec (Bogus)) (vec))",
      "(def bad-ret3 () -> (vec (!vec i64)) (vec))",
      "(def bad-ret4 () -> (map (Bogus)) (map))",
      "(type UV (!vec i64)) (def bad-ret5 () -> (vec UV) (vec))",
      "(module M (def bad-ret-mod () -> (vec (Bogus)) (vec)))",
      "(struct (Box a) (v a)) (def bad-ret6 () -> (Box (Bogus)) (make-Box 1))",
      "(def bad-val0 () -> (values) 0)",
      "(def bad-st1 ((x (struct (list i64)))) -> i64 0)",
      "(module M (def bad-val0-m () -> (values) 0))",
      "(module M (def bad-st1-m ((x (struct (list i64)))) -> i64 0))",
      "(data (Opt a) (OEmpty) (OSome (v a))) (def (f b) ((x a)) -> b x)"
    )
  );
  const auto src = xal_st_wave2_positive_src();
  const auto pres = xal_parse_lisp(src);
  if (al_is_null(cyc_ok) ||
    al_is_null(dos_ok) ||
    al_is_null(terr_ok) ||
    al_is_null(leak_ok) ||
    al_is_null(al_head(pres))) {
    return std::vector<AlVal>{
      al_sym("done"),
      nullptr,
      [&]() -> AlVal {
        if (al_is_null(cyc_ok)) {
          return "cyclic type alias not rejected with expected error";
        } else if (al_is_null(dos_ok)) {
          return "exponential type alias bomb not rejected with limit error";
        } else if (al_is_null(terr_ok)) {
          return "arity mismatch or malformed header not rejected with Type error";
        } else if (al_is_null(leak_ok)) {
          return "leaked type param, nested !, bad data !, bad ret, or malformed fn type not rejected";
        } else {
          return al_tail(pres);
        }
      }(),
    };
  } else if (al_is_null(lean_bin)) {
    return std::vector<AlVal>{al_sym("skip")};
  } else {
    const auto [ok, lean_code, dcnt, _lcnt] = xal_translate_program_opts(al_tail(pres), "Wave2Test", use_pre);
    if (al_is_null(ok)) {
      return std::vector<AlVal>{al_sym("done"), nullptr, lean_code};
    } else {
      const auto p = al_cat(tmp_dir, "/wave2_test.lean");
      const auto full = al_cat(lean_code, xal_st_lean_model_scope("Wave2Test"), "\ntheorem st_wave2_eval :\n", "    Wave2Test.id (.int 7) = .int 7 ∧\n", "    Wave2Test.swap (.pair (.int 1) (.str \"a\")) = .pair (.str \"a\") (.int 1) ∧\n", "    Wave2Test.add_scores_typed 3 4 (by omega) (by omega) = 7 ∧\n", "    Wave2Test.outcome_pts_typed (Wave2Test.Outcome.win 99) = 99 ∧\n", "    Wave2Test.m_mbump_typed 41 (by omega) = 42 ∧\n", "    Wave2Test.n_use_m_typed 41 (by omega) = 42 ∧\n", "    Wave2Test.toprefmod_get_top_typed (Wave2Test.ToprefmodWraptop.mk 77) = 77 ∧\n", "    Wave2Test.len_shadow_typed [.int 1, .str \"b\"] = 2 ∧\n", "    Wave2Test.m_mswap (.pair (.int 2) (.int 3)) = .pair (.int 3) (.int 2) := by model_decide\n", "#print axioms st_wave2_eval\n");
      const auto no_sorry_src = (!(al_truthy(xal_str_contains_p(full, "sorry"))));
      const auto has_specs = al_and(
        xal_str_contains_p(lean_code, "theorem add_scores_spec"),
        [&]() -> AlVal {
          return al_and(
            xal_str_contains_p(lean_code, "theorem m_mbump_spec"),
            [&]() -> AlVal {
              return al_and(
                xal_str_contains_p(lean_code, "theorem n_use_m_spec"),
                [&]() -> AlVal {
                  return al_and(
                    xal_str_contains_p(lean_code, "theorem len_shadow_spec"),
                    [&]() -> AlVal {
                      return al_and(
                        xal_str_contains_p(lean_code, "def len_shadow_typed (__xal_var_xs : List AVal) : Int"),
                        [&]() -> AlVal {
                          return al_and(
                            xal_str_contains_p(lean_code, "theorem law_swap_involutive"),
                            [&]() -> AlVal {
                              return xal_str_contains_p(lean_code, "theorem law_mod_swap_invol");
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
      (void)(al_write_file(p, full));
      return std::vector<AlVal>{
        al_sym("run"),
        al_list(al_list("wave2_test", p)),
        std::vector<AlVal>{p, dcnt, no_sorry_src, has_specs},
      };
    }
  }
}

/// Evaluates the Lean 4.36.0 kernel result for the Wave 2 Haskell-style typing parity self-test.
// effects: (!io !exec)
[[nodiscard]] AlVal xal_st_finish_wave2(auto lean_bin, auto tmp_dir, auto prep, auto res_map, auto use_pre) {
  const auto tag = al_at_c<0>(prep);
  if (al_eq(tag, al_sym("skip"))) {
    return xal_st_skip("wave2-typing-parity-lean4");
  } else if (al_eq(tag, al_sym("done"))) {
    return xal_st_report("wave2-typing-parity-lean4", al_at_c<1>(prep), al_at_c<2>(prep));
  } else {
    const auto st = al_at_c<2>(prep);
    const auto p = al_at_c<0>(st);
    const auto dcnt = al_at_c<1>(st);
    const auto no_sorry_src = al_at_c<2>(st);
    const auto has_specs = al_at_c<3>(st);
    const auto rx = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "wave2_test", p, use_pre);
    const auto rc = al_nth(int64_t{0}, rx);
    const auto out = al_nth(int64_t{1}, rx);
    const auto err = al_nth(int64_t{2}, rx);
    const auto no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
    const auto no_warn = xal_st_no_warn_p(out, err);
    const auto pass = al_and(
      (rc == int64_t{0}),
      [&]() -> AlVal {
        return al_and(
          no_sorry_src,
          [&]() -> AlVal {
            return al_and(
              no_sorry_ax,
              [&]() -> AlVal {
                return al_and(no_warn, [&]() -> AlVal { return has_specs; });
              }
            );
          }
        );
      }
    );
    return xal_st_report(
      "wave2-typing-parity-lean4",
      pass,
      al_if(al_truthy(pass), [&]() { return al_cat("exit=0 sorry=0 warns=0 neg_rejected=68 defuns=", al_str(dcnt)); }, [&]() { return al_cat("rc=", al_str(rc), " has_specs=", (al_truthy(has_specs) ? "t" : "nil"), " err=", err, " out=", out); })
    );
  }
}

/// Types-audit (V-01..V-10) sound positives: payload/field arithmetic with validated ints, guarded boundaries, bool
/// truthiness, explicit-ctor matches, non-negative decreases, inductive binder capture, double-paren structs.
[[nodiscard]] AlVal xal_st_ta_pos_src() {
  return al_cat("(data (Opt a) (ONone) (OSome (val a)))\n", "(struct (Bx a) (val a))\n", "(data Lst (Empty) (Link (h i64) (tl Lst)))\n", "(data Tk (TNum (n i64)) (TStr (s str)))\n", "(data (Res ok err) (ROk (val ok)) (RErr (err err)))\n", "(struct Pt2 ((x i64) (y i64)))\n", "(type (Wrap a) (list a))\n", "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n", "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n", "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n", "(def opt-add ((o (Opt i64)) (k i64 (and (>= k 0) (< k 10)))) -> (i64 (>= result 0))\n", "  (match o ((ONone) k) ((OSome n) (if (< n 0) k (+ n k)))))\n", "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (Bx-val b))) (if (< x 1) 1 x)))\n", "(def str-len-ok2 ((s str)) -> (i64 (>= result 0)) (len s))\n", "(def bx-str-len ((b (Bx str))) -> (i64 (>= result 0)) (str-len-ok2 (Bx-val b)))\n", "(def b-truth ((b bool) (x i64 (and (>= x 0) (< x 1000)))) -> (i64 (>= result 0)) (if b x (+ x 1)))\n", "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (+ 1 (lst-len tl)))))\n", "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n", "(def res-or ((r (Res i64 str))) -> (i64 (>= result 0)) (match r ((ROk v) (if (< v 0) 0 v)) ((RErr _) 0)))\n", "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n", "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n", "(def pt2-x0 ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0)) (pt2-x p))\n", "(def wrap-id ((xs (Wrap i64))) -> (Wrap i64) xs)\n", "(data P2or (Pr2 (a i64) (b i64)))\n", "(data Qor (QA (x i64) (y i64)) (QC))\n", "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n", "(def or-guard-multi () -> (i64 (= result 2))\n", "  (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n", "(def or-guard-g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0)))\n", "(law or-guard-g-59 () (or-guard-g (list 5 9)) 0)\n", "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n", "(data T2g (A2g (h i64) (tt T2g)) (B2g (h i64) (tt T2g)) (E2g))\n", "(def guard-shadow-pick ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))\n", "(def guard-shadow-ung-first ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))\n", "(def guard-shadow-scrut () -> (i64 (= result 3))\n", "  (let ((l (Link 5 (Link 6 (Empty)))))\n", "    (match l ((Link h l) :when (> h 100) 1) ((Link h l2) :when (> h 5) 2) (_ 3))))\n", "(def guard-shadow-or () -> (i64 (= result 3))\n", "  (let ((l (A2g 5 (B2g 6 (E2g)))))\n", "    (match l ((or (A2g h l) (B2g h l)) :when (> h 100) 1) ((or (A2g h l2) (B2g h l2)) :when (> h 5) 2) (_ 3))))\n", "(def guard-shadow-irref ((o i64) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match o (n :when (> n 1000) 0) (_ n)))\n", "(def guard-shadow-struct ((p Pt2) (x i64)) -> (i64 (or (= result 0) (= result x)))\n", "  (requires (and (>= x 2000) (< x 3000)))\n", "  (match p ((Pt2 x y) :when (> x 1000) 0) (_ x)))\n", "(def guard-shadow-nested ((a (Opt i64)) (b (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n", "  (requires (and (>= n 2000) (< n 3000)))\n", "  (match a ((OSome n) :when (match b ((OSome n) :when (> n 1000) t) (_ nil)) 0) ((OSome _) n) ((ONone) 0)))\n", "(def guard-shadow-aval (o n) (match o (n :when (> n 1000) 0) (_ n)))\n", "(law guard-shadow-aval-fall () (guard-shadow-aval 7 2500) 2500)\n", "(law guard-shadow-aval-hit () (guard-shadow-aval 1500 2500) 0)\n", "(def guard-shadow-aval-or (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n)))\n", "(law guard-shadow-aval-or-fall () (guard-shadow-aval-or (cons 7 9) 2500) 2500)\n", "(law guard-shadow-aval-or-hit () (guard-shadow-aval-or (cons 1500 9) 2500) 0)\n", "(def guard-let-rhs ((x i64)) -> (i64 (>= result 20))\n", "  (let ((v (match x (a :when (> a 100) 1) (_ 2)))) (if (= v 2) 20 30)))\n", "(def guard-outer-scrut ((x i64)) -> (i64 (>= result 10))\n", "  (match (match x (a :when (> a 100) 1) (_ 2)) (1 10) (_ 20)))\n", "(def guard-take-pos ((xs Lst)) -> (i64 (>= result 0))\n", "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ 1 (guard-take-pos tl))) ((Link _ _) 0)))\n", "(def guard-take-pos-rec ((xs Lst)) -> i64\n", "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ h (guard-take-pos-rec tl))) ((Link _ tl) (guard-take-pos-rec tl))))\n", "(data Tree3g (Leaf3g) (NodeAg (v i64) (s Tree3g)) (NodeBg (s Tree3g)))\n", "(def guard-count-a ((tr Tree3g)) -> (i64 (>= result 0))\n", "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a s))) ((NodeAg _ _) 0) ((NodeBg _) 0)))\n", "(def guard-count-a-rec ((tr Tree3g)) -> i64\n", "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a-rec s))) ((NodeAg _ s) (guard-count-a-rec s)) ((NodeBg s) (guard-count-a-rec s))))\n", "(def guard-cd ((m i64) (n i64)) -> (i64 (= result 0))\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (match m (k :when (> k 100) 0) (_ (if (> n 0) (guard-cd m (- n 1)) 0))))\n", "(def u8-ref-set ((buf !u8-vec) (b i64)) -> i64 (requires (and (> (u8-vec-len buf) 0) (>= b 0) (<= b 255))) (ensures (= result b)) (u8-vec-ref (u8-vec-set buf 0 b) 0))\n", "(def i32-ref-set ((buf !i32-vec) (v i64)) -> i64 (requires (and (> (i32-vec-len buf) 0) (>= v -2147483648) (<= v 2147483647))) (ensures (= result v)) (i32-vec-ref (i32-vec-set buf 0 v) 0))\n");
}

/// Types-audit negatives refused at extraction: equal/eq and two-unvalidated arithmetic on payloads/fields/bools,
/// catch-all arms and `len` on unvalidated values, compiler-split refinements mentioning `result` (V-03), literal
/// patterns (F1) and struct patterns (F3) on unvalidated values.
[[nodiscard]] AlVal xal_st_ta_extract_negs() {
  return al_list(
    "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
    "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
    "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
    "(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match v (0 1) (_ 1)))))",
    "(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
    "(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
    "(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
    "(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
    "(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
    "(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
    "(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
    "(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 1)) (if (equal (Bx-val b) (Bx-val b)) 1 0))",
    "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome n) (if (= n n) 1 0))))",
    "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64)) (p (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome a) (match p ((ONone) 1) ((OSome b) (if (= (+ a b) (+ b a)) 1 0))))))",
    "(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
    "(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
    "(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
    "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
    "(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
    "(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
    "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
    "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
    "(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
    "(struct (Bx a) (val a)) (def f ((b (Bx str))) -> (i64 (>= result 0)) (len (Bx-val b)))",
    "(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
    "(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
    "(data (Result o e) (Ok (v o)) (Err (e e))) (data (Opt a) (ONone) (OSome (val a))) (def f ((x i64)) -> (Opt (Result i64 str)) (ONone))",
    "(def boom ((m i64) (n i64)) -> (i64 (= result result)) (match m (n :when (= n 0) 0) (_ (/ 10 n))))",
    "(struct Pt (x i64) (y i64)) (def boom2 ((p Pt) (x i64)) -> (i64 (= result result)) (match p ((Pt x y) :when (= x 0) 0) (_ (/ 10 x))))"
  );
}

/// Negatives that extract but whose spec theorem the Lean kernel must refute: no fix61 range on payloads or generic
/// fields (V-02/V-05), decreases measures that are not provably non-negative on entry (V-06), a guarded `or` clause
/// retried per alternative (F2, typed and AVal/law models), no integer identity on two unvalidated ints (F1), and
/// shadowed `:when` guard continuations in typed and AVal models (single arm, unguarded-first, irrefutable var/struct,
/// scrutinee shadowing, and guarded `(or ...)` groups).
[[nodiscard]] AlVal xal_st_ta_kernel_negs() {
  return al_list(
    "(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
    "(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
    "(def g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0))) (law g-59 () (g (list 5 9)) 9)",
    "(data (Opt a) (ONone) (OSome (val a))) (def pick ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))",
    "(data (Opt a) (ONone) (OSome (val a))) (def pick2 ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))",
    "(data Lst (Nl) (Cns (h i64) (tl Lst))) (def f () -> (i64 (= result 2)) (let ((l (Cns 5 (Cns 6 (Nl))))) (match l ((Cns h l) :when (> h 100) 1) ((Cns h l2) :when (> h 5) 2) (_ 3))))",
    "(data T2 (A2 (h i64) (tt T2)) (B2 (h i64) (tt T2)) (E2)) (def k () -> (i64 (= result 2)) (let ((l (A2 5 (B2 6 (E2))))) (match l ((or (A2 h l) (B2 h l)) :when (> h 100) 1) ((or (A2 h l2) (B2 h l2)) :when (> h 5) 2) (_ 3))))",
    "(def f ((o i64) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o (n :when (> n 1000) 0) (_ n)))",
    "(struct Pt (x i64) (y i64)) (def spick ((p Pt) (x i64)) -> (i64 (<= result 1000)) (requires (and (>= x 2000) (< x 3000))) (match p ((Pt x y) :when (> x 1000) 0) (_ x)))",
    "(def k (o n) (match o (n :when (> n 1000) 0) (_ n))) (law k-capture () (k 7 2500) 7)",
    "(def ko (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n))) (law ko-capture () (ko (cons 7 9) 2500) 7)",
    "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
    "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 0)) (match o ((ONone) 0) ((OSome n) (if (> n 1152921504606846975) 1 0))))",
    "(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 0)) (if (> (Bx-val b) 1152921504606846975) 1 0))",
    "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
    "(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
    "(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
    "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)"
  );
}

/// Emit a few independently extracted negatives under distinct namespaces with a single prelude import.
/// Record half-open source line spans; a missing extraction invalidates the batch, not a kernel result.
// local
[[nodiscard]] std::optional<std::vector<AlVal>> xal_st_neg_chunk(std::vector<std::string> srcs, std::string prefix, int64_t idx, int64_t remaining, int64_t line, std::vector<std::string> texts, std::vector<std::pair<int64_t, int64_t>> spans) {
  if (al_list_empty(srcs) || (remaining == int64_t{0})) {
    return std::vector<AlVal>{srcs, idx, al_bytes_concat(al_reverse(texts)), al_reverse(spans)};
  } else {
    const auto pr = xal_parse_lisp(al_head(srcs));
    if (al_is_null(al_head(pr))) {
      return std::nullopt;
    } else {
      const auto [ok, code, _dc, _lc] = xal_translate_program_opts(al_tail(pr), al_cat(prefix, al_str(idx)), true);
      const auto start = (al_truthy(ok) ? al_string_find(code, "namespace ", int64_t{0}) : int64_t{-1});
      if (start < int64_t{0}) {
        return std::nullopt;
      } else {
        const auto text = al_cat(al_sub(code, start, al_len(code)), "\n");
        const auto next = xal_st_count_nl(text, int64_t{0}, al_len(text), line);
        return xal_st_neg_chunk(
          al_tail(srcs),
          prefix,
          al_fx_add(idx, int64_t{1}),
          al_fx_sub(remaining, int64_t{1}),
          next,
          al_cons(text, texts),
          al_cons(al_cons(line, next), spans)
        );
      }
    }
  }
}

/// Build N literal integer match arms `(0 0) ... (N-1 N-1)` tail-recursively for wide-match self-test fixtures.
// local
[[nodiscard]] std::string xal_st_wide_match_arms(int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_st_wide_match_arms(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cat("(", al_str(i), " ", al_str(i), ") "), acc)
    );
  }
}

/// Build N small typed defs `(def g0 ((x i64)) -> i64 (fx+ x 0)) ...` for O(N) `tsigs`-cache regression testing.
// local
[[nodiscard]] std::string xal_st_many_typed_defs(int64_t i, int64_t n, std::vector<std::string> acc) {
  if (i >= n) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_st_many_typed_defs(
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(al_cat("(def g", al_str(i), " ((x i64)) -> i64 (fx+ x ", al_str(i), "))\n"), acc)
    );
  }
}

/// Build a D-deep nested call string `open...open + leaf + close...close` in O(D) for regression tests.
// local
[[nodiscard]] std::string xal_st_nest_str(std::string open, int64_t d, std::string leaf, std::string close, std::vector<std::string> pfxs, std::vector<std::string> sfxs) {
  if (d <= int64_t{0}) {
    return al_bytes_concat(xal_rev_append(pfxs, al_cons(leaf, sfxs)));
  } else {
    return xal_st_nest_str(
      open,
      al_fx_sub(d, int64_t{1}),
      leaf,
      close,
      al_cons(open, pfxs),
      al_cons(close, sfxs)
    );
  }
}

/// Verify wide `match` extraction (1500 arms), 600 typed defs, and 1500-deep arithmetic/fix61 trees run in O(N).
// effects: !io
[[nodiscard]] AlVal xal_st_wide_match() {
  const auto arms = xal_st_wide_match_arms(int64_t{0}, int64_t{1500}, {});
  const auto s1 = al_cat("(def wm ((x i64)) -> i64 (match x ", arms, "(_ 0)))\n");
  const auto s2 = al_cat("(def wm ((x i64)) -> i64 (match x ", arms, "(_ 1)))\n");
  const auto s3 = xal_st_many_typed_defs(int64_t{0}, int64_t{600}, {});
  const auto s4 = al_cat("(def da (x) ", xal_st_nest_str("(+ 1 ", int64_t{1500}, "x", ")", {}, {}), ")\n", "(def dfx ((x i64)) -> i64 ", xal_st_nest_str("(fx+ 1 ", int64_t{1500}, "x", ")", {}, {}), ")\n");
  const auto s5 = "(def bad ((x int)) -> i64 (fx+ (+ x 1) 2))\n";
  const auto p1 = xal_parse_lisp(s1);
  const auto p2 = xal_parse_lisp(s2);
  const auto p3 = xal_parse_lisp(s3);
  const auto p4 = xal_parse_lisp(s4);
  const auto p5 = xal_parse_lisp(s5);
  const auto ok = [&]() -> AlVal {
    if (al_truthy(al_head(p1)) &&
      al_truthy(al_head(p2)) &&
      al_truthy(al_head(p3)) &&
      al_truthy(al_head(p4)) &&
      al_truthy(al_head(p5))) {
      const auto [ok1, c1, _d1, _l1] = xal_translate_program_opts(al_tail(p1), "WideMatch1", true);
      const auto [ok2, c2, _d2, _l2] = xal_translate_program_opts(al_tail(p2), "WideMatch2", true);
      const auto [ok3, c3, d3, _l3] = xal_translate_program_opts(al_tail(p3), "WideTyped", true);
      const auto [ok4, c4, _d4, _l4] = xal_translate_program_opts(al_tail(p4), "DeepArith", true);
      const auto [ok5, e5, _d5, _l5] = xal_translate_program_opts(al_tail(p5), "DeepArithNeg", true);
      const auto i1 = (al_truthy(ok1) ? al_string_find(c1, "match:", int64_t{0}) : int64_t{-1});
      const auto i2 = (al_truthy(ok2) ? al_string_find(c2, "match:", int64_t{0}) : int64_t{-1});
      return al_and(
        ok1,
        [&]() -> AlVal {
          return al_and(
            ok2,
            [&]() -> AlVal {
              return al_and(
                ok3,
                [&]() -> AlVal {
                  return al_and(
                    ok4,
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(ok5)),
                        [&]() -> AlVal {
                          return al_and(
                            xal_str_contains_p(e5, "fixnum-only operator fx+"),
                            [&]() -> AlVal {
                              return al_and(
                                (d3 == int64_t{600}),
                                [&]() -> AlVal {
                                  return al_and(
                                    xal_str_contains_p(c3, "def g599_typed"),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xal_str_contains_p(c4, "def dfx_typed"),
                                        [&]() -> AlVal {
                                          return ((i1 >= int64_t{0}) &&
                                            (i2 >= int64_t{0}) &&
                                            (!(al_equal(al_sub(c1, i1, al_fx_add(i1, int64_t{48})), al_sub(c2, i2, al_fx_add(i2, int64_t{48}))))));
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
  }();
  return xal_st_report(
    "wide-match-linear-digest",
    ok,
    (al_truthy(ok) ? "1500-arm match, 600 typed defs, and 1500-deep arith/fx trees extracted in O(N) with distinct Merkle digests" : "wide match, 600-def typed, or deep arith/fx extraction failed")
  );
}

/// Write bounded batches so Lean starts and imports fewer times without serializing all kernel negatives.
// local
// effects: !fs
[[nodiscard]] std::pair<std::vector<AlVal>, std::vector<AlVal>> xal_st_prep_neg_batches(std::vector<std::string> srcs, std::string tmp_dir, std::string prefix, int64_t idx, std::vector<std::vector<std::string>> jobs, std::vector<AlVal> keys) {
  if (al_list_empty(srcs)) {
    return std::pair<std::vector<AlVal>, std::vector<AlVal>>{al_reverse(jobs), al_reverse(keys)};
  } else {
    const auto chunk = xal_st_neg_chunk(srcs, prefix, idx, int64_t{10}, int64_t{3}, {}, {});
    if (al_is_null(chunk)) {
      return std::pair<std::vector<AlVal>, std::vector<AlVal>>{nullptr, al_list(nullptr)};
    } else {
      const auto key = al_cat(prefix, al_str(idx));
      const auto path = al_cat(tmp_dir, "/", key, ".lean");
      (void)(al_write_file(path, al_cat("import AlienPrelude\n\n", al_at_c<2>(chunk))));
      return xal_st_prep_neg_batches(
        al_at_c<0>(chunk),
        tmp_dir,
        prefix,
        al_at_c<1>(chunk),
        al_cons(al_list(key, path), jobs),
        al_cons(std::vector<AlVal>{key, path, al_at_c<3>(chunk)}, keys)
      );
    }
  }
}

