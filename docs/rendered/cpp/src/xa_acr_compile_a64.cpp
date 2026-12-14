// [Alien pure view (cpp) | 70 fns, 0 structs | 14 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<std::string> al_sys_argv() { return {}; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xa_acr_a64_skip_to_ret(auto ir);
[[nodiscard]] AlVal xa_acr_a64_local_lbl_p(auto lbl);
[[nodiscard]] AlVal xa_acr_a64_take_n(auto xs, auto n, auto acc);
[[nodiscard]] AlVal xa_acr_compile_a64_obj_td_fpc(auto forms, auto td, auto o2_p, auto preempt_p, auto lib_p, auto lib_pfx, auto nursery_bytes, auto fp_contract);

/// Compare AArch64 labels in place, as on x86-64.
// local
[[nodiscard]] AlVal xa_acr_a64_starts_with_p(auto s, auto pfx) {
  return (al_is_str(s) && al_string_eq_at(s, int64_t{0}, pfx));
}

/// Verify lowered SSA argument types match the exact expected native ABI parameter types.
// local
[[nodiscard]] AlVal xa_acr_a64_asm_args_match(auto args, auto types, auto table) {
  if (al_is_null(args)) {
    return al_is_null(types);
  } else if (al_is_null(types)) {
    return nullptr;
  } else if (al_equal(xa_air_v_op_type(al_head(args), table), al_head(types))) {
    return xa_acr_a64_asm_args_match(al_tail(args), al_tail(types), table);
  } else {
    return nullptr;
  }
}

/// Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
// local
[[nodiscard]] AlVal xa_acr_a64_asm_sig_ok(auto args, auto rets, auto table, auto roots_m) {
  const auto root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m);
  return al_or(
    al_is_null(root),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{2}, root), rets),
        [&]() -> AlVal {
          return xa_acr_a64_asm_args_match(al_tail(args), al_nth(int64_t{1}, root), table);
        }
      );
    }
  );
}

/// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
[[nodiscard]] AlVal xa_acr_a64_check_asm_insts(auto is, auto i, auto n, auto table, auto roots_m) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = xa_air_v_inst_at(is, i);
    const auto op = xa_air_inst_op(ins);
    if (al_truthy(xa_air_v_any_call_op_p(op)) &&
      (!(al_truthy(xa_acr_a64_asm_sig_ok(
        xa_air_inst_args(ins),
        xa_acr_param_types(xa_air_inst_dsts(ins), nullptr),
        table,
        roots_m
      ))))) {
      throw std::runtime_error(al_str(al_cat("acr-compile-a64: ASM call signature mismatch: ", xa_air_v_callee_name(xa_air_inst_args(ins)))));
    } else {
      return xa_acr_a64_check_asm_insts(is, al_fx_add(i, int64_t{1}), n, table, roots_m);
    }
  }
}

/// Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
// local
[[nodiscard]] AlVal xa_acr_a64_check_asm_blocks(auto bs, auto i, auto n, auto table, auto rets, auto roots_m) {
  if (i >= n) {
    return true;
  } else {
    const auto b = xa_air_v_blk_at(bs, i);
    const auto is = xa_air_blk_insts(b);
    const auto term = xa_air_blk_term(b);
    const auto op = xa_air_term_op(term);
    (void)(xa_acr_a64_check_asm_insts(is, int64_t{0}, xa_air_v_ninsts(is), table, roots_m));
    if ((al_equal(op, "tailcall.rt") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      (!(al_truthy(xa_acr_a64_asm_sig_ok(xa_air_term_args(term), rets, table, roots_m))))) {
      throw std::runtime_error(al_str(al_cat("acr-compile-a64: ASM tailcall signature mismatch: ", xa_air_v_callee_name(xa_air_term_args(term)))));
    } else {
      return xa_acr_a64_check_asm_blocks(bs, al_fx_add(i, int64_t{1}), n, table, rets, roots_m);
    }
  }
}

/// Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
// local
[[nodiscard]] AlVal xa_acr_a64_check_asm_calls_m(auto fs, auto roots_m) {
  if (al_is_null(fs)) {
    return true;
  } else {
    const auto f = al_head(fs);
    const auto bs = xa_air_fn_blocks(f);
    (void)(xa_acr_a64_check_asm_blocks(
      bs,
      int64_t{0},
      xa_air_v_nblks(bs),
      xa_air_fn_valtbl(f),
      xa_air_fn_rets(f),
      roots_m
    ));
    return xa_acr_a64_check_asm_calls_m(al_tail(fs), roots_m);
  }
}

/// Check every lowered optional runtime routine against declared handwritten ASM root signatures.
// local
[[nodiscard]] AlVal xa_acr_a64_check_asm_calls(auto fs, auto roots) {
  return xa_acr_a64_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, AlMap{}));
}

/// Scan an AArch64 IR instruction list for all (lbl name) definitions, failing closed on duplicates
/// and returning normalized label-only placeholders ((label name) ...) for xa-acr-validate-manifest.
// local
[[nodiscard]] AlVal xa_acr_a64_scan_asm_lbls(auto insts, auto seen, auto acc) {
  if (al_is_null(insts)) {
    return xa_acr_ok(al_reverse(acc));
  } else {
    const auto ins = al_head(insts);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    if (al_eq(op, al_sym("lbl"))) {
      const auto nm = al_nth(int64_t{1}, ins);
      if (!al_is_str(nm)) {
        return xa_acr_err("acr-compile-a64: non-string label in AArch64 ASM IR");
      } else if (!(al_is_null(xa_sb_get(nm, seen)))) {
        return xa_acr_err(al_cat("acr-compile-a64: duplicate AArch64 ASM label: ", nm));
      } else {
        return xa_acr_a64_scan_asm_lbls(
          al_tail(insts),
          xa_sb_put(nm, true, seen),
          al_cons(al_list(int64_t{0}, nm), acc)
        );
      }
    } else {
      return xa_acr_a64_scan_asm_lbls(al_tail(insts), seen, acc);
    }
  }
}

/// Rewrite Linux svc 0 traps/stubs in xa-acr-a64-switch-runtime-ir to public libSystem calls for Apple targets (zero svc).
// local
[[nodiscard]] AlVal xa_acr_a64_strip_svc_apple(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ir), al_list(al_sym("lbl"), "rt_acr_madvise"))) {
    return xa_acr_a64_strip_svc_apple(
      xa_acr_a64_skip_to_ret(al_tail(ir)),
      xa_rev_prepend(
        al_list(
          al_list(al_sym("lbl"), "rt_acr_madvise"),
          al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          al_list(al_sym("movz"), int64_t{2}, int64_t{5}, int64_t{0}),
          al_list(al_sym("bl"), "madvise"),
          al_list(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{31}),
          al_list(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          al_list(al_sym("ret"))
        ),
        acc
      )
    );
  } else if (al_equal(al_head(ir), al_list(al_sym("lbl"), "rt_acr_sys_mremap"))) {
    return xa_acr_a64_strip_svc_apple(
      xa_acr_a64_skip_to_ret(al_tail(ir)),
      al_cons(al_list(al_sym("ret")), al_cons(al_list(al_sym("movn"), int64_t{0}, int64_t{21}, int64_t{0}), al_cons(al_list(al_sym("lbl"), "rt_acr_sys_mremap"), acc)))
    );
  } else if (al_equal(al_head(ir), al_list(al_sym("movz"), int64_t{8}, int64_t{94}, int64_t{0})) &&
    al_is_pair(al_tail(ir)) &&
    al_equal(al_head(al_tail(ir)), al_list(al_sym("svc"), int64_t{0}))) {
    return xa_acr_a64_strip_svc_apple(
      al_tail(al_tail(ir)),
      al_cons(al_list(al_sym("bl"), "_exit"), acc)
    );
  } else {
    return xa_acr_a64_strip_svc_apple(al_tail(ir), al_cons(al_head(ir), acc));
  }
}

/// Skip instructions up to and including the next (ret) instruction.
// local
[[nodiscard]] AlVal xa_acr_a64_skip_to_ret(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), al_list(al_sym("ret")))) {
    return al_tail(ir);
  } else {
    return xa_acr_a64_skip_to_ret(al_tail(ir));
  }
}

/// Drop every `msr TPIDR_EL0` from AArch64 ACR ASM IR for Android: Bionic owns TPIDR_EL0 (its TLS, errno and
/// pthread_self), and the green-context switch only needs x28 to name the incoming TC.
// local
[[nodiscard]] AlVal xa_acr_a64_strip_tpidr(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ir)) && al_eq(al_head(al_head(ir)), al_sym("msr-tpidr"))) {
    return xa_acr_a64_strip_tpidr(al_tail(ir), acc);
  } else {
    return xa_acr_a64_strip_tpidr(al_tail(ir), al_cons(al_head(ir), acc));
  }
}

/// Build the combined AArch64 ACR runtime + dirty-I/O + optional Linux epoll reactor handwritten ASM IR.
/// Emits the raw Linux svc reactor stubs ONLY when td is nil or a Linux-kernel target (zero svc on Apple); Android keeps
/// the Linux epoll stubs (io_uring / epoll_pwait2 stubbed to -ENOSYS) but never writes TPIDR_EL0.
// local
[[nodiscard]] AlVal xa_acr_a64_full_asm_ir_for(auto td) {
  if ((!al_is_null(td)) && al_truthy(xa_tgt_android_p(td))) {
    return xa_acr_a64_strip_tpidr(
      xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir_android()),
      nullptr
    );
  } else if (al_is_null(td) || al_truthy(xa_tgt_linux_kernel_p(td))) {
    return xa_append_fast(xa_acr_a64_switch_runtime_ir(), xa_acr_reactor_a64_asm_ir());
  } else {
    return xa_acr_a64_strip_svc_apple(xa_acr_a64_switch_runtime_ir(), nullptr);
  }
}

/// Build the default Linux AArch64 ACR handwritten ASM IR (context switch + Linux epoll svc stubs).
// local
[[nodiscard]] AlVal xa_acr_a64_full_asm_ir() {
  return xa_acr_a64_full_asm_ir_for(nullptr);
}

/// Build the validated AArch64 ACR runtime + dirty-I/O + reactor manifest for target descriptor td (nil = Linux).
[[nodiscard]] AlVal xa_acr_a64_manifest_for(auto a64_asm_ir, auto td) {
  const auto chk = xa_be_a64_check_ir_opts(a64_asm_ir, nullptr, int64_t{0}, true);
  if (al_is_null(al_head(chk))) {
    throw std::runtime_error(al_str(al_cat("acr-compile-a64: AArch64 ASM IR check failed: ", xa_be_a64_join_errs(al_tail(chk)))));
  } else {
    const auto lsr = xa_acr_a64_scan_asm_lbls(a64_asm_ir, AlMap{}, nullptr);
    if (!al_truthy(xa_acr_ok_p(lsr))) {
      throw std::runtime_error(al_str(al_tail(lsr)));
    } else {
      const auto linux_k = al_or(al_is_null(td), [&]() -> AlVal { return xa_tgt_linux_kernel_p(td); });
      const auto asm_roots = al_if(al_truthy(linux_k), [&]() { return xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(nullptr)); }, [&]() { return xa_acr_rt_asm_roots(); });
      return xa_acr_mk_manifest(
        "xa_acr_runtime_dio_reactor_par_a64",
        xa_append_fast(
          xa_acr_rt_forms(),
          xa_append_fast(
            xa_acr_dio_forms(),
            xa_append_fast(
              xa_acr_reactor_forms(),
              xa_append_fast(
                xa_acr_reactor_apple_forms_for(td),
                xa_append_fast(xa_acr_par_forms(), xa_acr_lib_forms())
              )
            )
          )
        ),
        xa_append_fast(
          xa_acr_rt_expected_sigs(),
          xa_append_fast(
            xa_acr_dio_expected_sigs(),
            xa_append_fast(
              xa_acr_reactor_expected_sigs(),
              xa_append_fast(
                xa_acr_reactor_apple_sigs_for(td),
                xa_append_fast(xa_acr_par_expected_sigs(), xa_acr_lib_expected_sigs())
              )
            )
          )
        ),
        nullptr,
        al_tail(lsr),
        asm_roots,
        xa_append_fast(
          xa_acr_rt_data_ir(),
          xa_append_fast(
            xa_acr_dio_data_ir(),
            xa_append_fast(
              xa_acr_reactor_data_ir(),
              xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
            )
          )
        ),
        xa_append_fast(
          xa_acr_rt_data_labels(),
          xa_append_fast(
            xa_acr_dio_data_labels(),
            xa_append_fast(
              xa_acr_reactor_data_labels(),
              xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
            )
          )
        ),
        xa_append_fast(
          xa_acr_rt_reloc_targets(),
          xa_append_fast(
            xa_acr_dio_reloc_targets(),
            xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
          )
        )
      );
    }
  }
}

/// Build the validated AArch64 ACR runtime + dirty-I/O + epoll reactor manifest record for Linux AArch64.
[[nodiscard]] AlVal xa_acr_a64_manifest(auto a64_asm_ir) {
  return xa_acr_a64_manifest_for(a64_asm_ir, nullptr);
}

/// Return t iff external target label lbl is a known noreturn error trap or unwind/guard exit.
// local
[[nodiscard]] AlVal xa_acr_a64_known_trap_p(auto lbl) {
  return al_and(
    al_is_str(lbl),
    [&]() -> AlVal {
      return al_and(
        (!(al_equal(lbl, "rt_err_i64_msg"))),
        [&]() -> AlVal {
          return al_or(
            xa_acr_a64_starts_with_p(lbl, "rt_err_"),
            [&]() -> AlVal {
              return al_or(
                xa_acr_a64_starts_with_p(lbl, "rt_prim_oob"),
                [&]() -> AlVal {
                  return al_or(
                    xa_acr_a64_starts_with_p(lbl, "rt_tail_guard"),
                    [&]() -> AlVal {
                      return (al_equal(lbl, "rt_div_zero") ||
                        al_equal(lbl, "rt_fatal_str") ||
                        al_equal(lbl, "rt_gc_oom") ||
                        al_equal(lbl, "rt_sb_stack_err") ||
                        al_equal(lbl, "rt_sb_cap_err") ||
                        al_equal(lbl, "rt_sandbox_fuel_err") ||
                        al_equal(lbl, "rt_b_error") ||
                        al_equal(lbl, "rt_unwind_return"));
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

/// Update jump-table register tracking state across one non-terminating AArch64 instruction,
/// matching xa-be-a64-emit-switch-jtbl (`adr-lbl r xjtbl_*` -> `ldr-rx r r idx 1` -> `br r`).
// local
[[nodiscard]] AlVal xa_acr_a64_step_jtbl(auto op, auto ins, auto jst) {
  if (al_eq(op, al_sym("adr-lbl"))) {
    const auto rd = al_nth(int64_t{1}, ins);
    const auto lbl = al_nth(int64_t{2}, ins);
    if (al_is_str(lbl) && al_truthy(xa_acr_a64_starts_with_p(lbl, "xjtbl_"))) {
      return al_list(al_sym("base"), rd, lbl);
    } else {
      return nullptr;
    }
  } else if (al_eq(op, al_sym("ldr-rx"))) {
    const auto rd = al_nth(int64_t{1}, ins);
    const auto rn = al_nth(int64_t{2}, ins);
    if (al_is_pair(jst) &&
      al_eq(al_nth(int64_t{0}, jst), al_sym("base")) &&
      (rn == al_nth(int64_t{1}, jst))) {
      return al_list(al_sym("loaded"), rd, al_nth(int64_t{2}, jst));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Construct a raw AArch64 machine basic block record:
/// (list bid icnt poll-p tkind targ fall-p lbls-rev).
// local
[[nodiscard]] AlVal xa_acr_a64_mk_raw(auto bid, auto icnt, auto poll_p, auto tkind, auto targ, auto fall_p, auto lbls_rev) {
  return al_list(bid, icnt, poll_p, tkind, targ, fall_p, lbls_rev);
}

/// Record any address-taken label operand from one non-terminating AArch64 instruction into refs.
// local
[[nodiscard]] AlVal xa_acr_a64_add_addr_ref(auto op, auto ins, auto refs) {
  if (al_eq(op, al_sym("adr-lbl")) ||
    al_eq(op, al_sym("adr-lbl-add")) ||
    al_eq(op, al_sym("adr-ldr-x"))) {
    return xa_sb_put(al_nth(int64_t{2}, ins), true, refs);
  } else if (al_eq(op, al_sym("adr-str-x"))) {
    return xa_sb_put(al_nth(int64_t{3}, ins), true, refs);
  } else if (al_eq(op, al_sym("u64-lbl")) || al_eq(op, al_sym("addr"))) {
    return xa_sb_put(al_nth(int64_t{1}, ins), true, refs);
  } else {
    return refs;
  }
}

/// Pre-scan AArch64 IR for exact cold poll stubs: (lbl .L...) (bl "rt_acr_poll_slow") (b|b-far resume-lbl).
/// Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
// local
[[nodiscard]] AlVal xa_acr_a64_scan_cold_stubs(auto xs, auto cm) {
  if (al_is_null(xs)) {
    return cm;
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    if (al_is_pair(ins) && al_eq(al_head(ins), al_sym("lbl")) && al_is_pair(al_tail(ins))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (al_truthy(xa_sb_has_p(lbl, cm))) {
        return xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, al_sym("bad"), cm));
      } else if (al_is_str(lbl) &&
        al_truthy(xa_acr_a64_starts_with_p(lbl, ".L")) &&
        al_is_pair(rest) &&
        al_is_pair(al_tail(rest)) &&
        al_equal(al_head(rest), al_list(al_sym("bl"), "rt_acr_poll_slow")) &&
        al_is_pair(al_head(al_tail(rest))) &&
        (al_eq(al_head(al_head(al_tail(rest))), al_sym("b")) ||
          al_eq(al_head(al_head(al_tail(rest))), al_sym("b-far"))) &&
        al_is_pair(al_tail(al_head(al_tail(rest)))) &&
        al_truthy(xa_acr_a64_local_lbl_p(al_nth(int64_t{1}, al_head(al_tail(rest)))))) {
        return xa_acr_a64_scan_cold_stubs(
          rest,
          xa_sb_put(lbl, al_cons(al_sym("ok"), al_nth(int64_t{1}, al_head(al_tail(rest)))), cm)
        );
      } else {
        return xa_acr_a64_scan_cold_stubs(rest, xa_sb_put(lbl, al_sym("bad"), cm));
      }
    } else {
      return xa_acr_a64_scan_cold_stubs(rest, cm);
    }
  }
}

/// Collect address-taken AArch64 label refs in one pre-pass so cold poll stubs cannot be address-taken.
// local
[[nodiscard]] AlVal xa_acr_a64_scan_addr_refs(auto xs, auto refs) {
  if (al_is_null(xs)) {
    return refs;
  } else {
    const auto ins = al_head(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    return xa_acr_a64_scan_addr_refs(
      al_tail(xs),
      al_if(al_eq(op, al_sym("bl")), [&]() { return xa_sb_put(al_nth(int64_t{1}, ins), true, refs); }, [&]() { return xa_acr_a64_add_addr_ref(op, ins, refs); })
    );
  }
}

/// Match an exact verified AArch64 inline poll sequence starting at ins/rest:
/// (add-i12 16 28 30) (ldr-x 17 16 0) (subs-i 17 17 1) (str-x 17 16 0) (bcond|bcond-far "le" cold) (lbl resume)
/// where cold is not address-taken and resolves in cold-map to (ok . resume). Returns (cons resume tail) or nil.
// local
[[nodiscard]] AlVal xa_acr_a64_match_inline_poll(auto ins, auto rest, auto cold_map, auto addr_refs) {
  if (al_equal(ins, al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{30})) &&
    al_is_pair(rest) &&
    al_equal(al_head(rest), al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}))) {
    const auto r1 = al_tail(rest);
    if (al_is_pair(r1) &&
      al_equal(al_head(r1), al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1})) &&
      al_is_pair(al_tail(r1)) &&
      al_equal(al_head(al_tail(r1)), al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}))) {
      const auto r2 = al_tail(al_tail(r1));
      if (al_is_pair(r2) && al_is_pair(al_tail(r2))) {
        const auto bi = al_head(r2);
        const auto li = al_head(al_tail(r2));
        if (al_is_pair(bi) &&
          (al_eq(al_head(bi), al_sym("bcond")) || al_eq(al_head(bi), al_sym("bcond-far"))) &&
          al_is_pair(al_tail(bi)) &&
          al_equal(al_nth(int64_t{1}, bi), "le") &&
          al_is_pair(al_tail(al_tail(bi))) &&
          al_is_pair(li) &&
          al_eq(al_head(li), al_sym("lbl")) &&
          al_is_pair(al_tail(li))) {
          const auto cold_lbl = al_nth(int64_t{2}, bi);
          const auto res_lbl = al_nth(int64_t{1}, li);
          const auto st = xa_sb_get_val(cold_lbl, cold_map);
          if ((!(al_truthy(xa_sb_has_p(cold_lbl, addr_refs)))) &&
            al_is_pair(st) &&
            al_eq(al_head(st), al_sym("ok")) &&
            al_equal(al_tail(st), res_lbl)) {
            return al_cons(res_lbl, al_tail(al_tail(r2)));
          } else {
            return nullptr;
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Partition compiled AArch64 IR into machine basic blocks while simultaneously collecting address-taken
/// label refs in one pass, splitting immediately after every `(bl "rt_acr_poll")` or verified inline poll.
// local
[[nodiscard]] AlVal xa_acr_a64_cfg_split(auto xs, auto bid, auto icnt, auto jst, auto lbls_rev, auto lbl_map, auto raw_acc, auto refs, auto cold_map, auto addr_refs) {
  if (al_is_null(xs)) {
    if ((icnt > int64_t{0}) || (!al_is_null(lbls_rev))) {
      return al_list(
        al_reverse(al_cons(xa_acr_a64_mk_raw(bid, icnt, nullptr, al_sym("none"), nullptr, nullptr, lbls_rev), raw_acc)),
        lbl_map,
        refs
      );
    } else {
      return al_list(al_reverse(raw_acc), lbl_map, refs);
    }
  } else {
    const auto ins = al_head(xs);
    const auto rest = al_tail(xs);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto in_hit = al_if(al_eq(op, al_sym("add-i12")), [&]() { return xa_acr_a64_match_inline_poll(ins, rest, cold_map, addr_refs); }, [&]() { return nullptr; });
    if (!al_is_null(in_hit)) {
      const auto blk = xa_acr_a64_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{5}),
        true,
        al_sym("poll"),
        nullptr,
        nullptr,
        lbls_rev
      );
      const auto nbid = al_fx_add(bid, int64_t{1});
      const auto res_lbl = al_head(in_hit);
      return xa_acr_a64_cfg_split(
        al_tail(in_hit),
        nbid,
        int64_t{0},
        nullptr,
        al_list(res_lbl),
        xa_sb_put(res_lbl, nbid, lbl_map),
        al_cons(blk, raw_acc),
        refs,
        cold_map,
        addr_refs
      );
    } else if (al_eq(op, al_sym("lbl"))) {
      const auto lbl = al_nth(int64_t{1}, ins);
      if (icnt > int64_t{0}) {
        const auto blk = xa_acr_a64_mk_raw(bid, icnt, nullptr, al_sym("fall"), nullptr, true, lbls_rev);
        const auto nbid = al_fx_add(bid, int64_t{1});
        return xa_acr_a64_cfg_split(
          rest,
          nbid,
          int64_t{0},
          nullptr,
          al_list(lbl),
          xa_sb_put(lbl, nbid, lbl_map),
          al_cons(blk, raw_acc),
          refs,
          cold_map,
          addr_refs
        );
      } else {
        return xa_acr_a64_cfg_split(
          rest,
          bid,
          int64_t{0},
          nullptr,
          al_cons(lbl, lbls_rev),
          xa_sb_put(lbl, bid, lbl_map),
          raw_acc,
          refs,
          cold_map,
          addr_refs
        );
      }
    } else if (al_eq(op, al_sym("bl"))) {
      const auto tgt = al_nth(int64_t{1}, ins);
      const auto nic = al_fx_add(icnt, int64_t{1});
      const auto refs1 = xa_sb_put(al_nth(int64_t{1}, ins), true, refs);
      if (al_equal(tgt, "rt_acr_poll")) {
        const auto blk = xa_acr_a64_mk_raw(bid, nic, true, al_sym("poll"), nullptr, nullptr, lbls_rev);
        return xa_acr_a64_cfg_split(
          rest,
          al_fx_add(bid, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          lbl_map,
          al_cons(blk, raw_acc),
          refs1,
          cold_map,
          addr_refs
        );
      } else if (al_truthy(xa_acr_a64_known_trap_p(tgt))) {
        const auto has_brk = (al_is_pair(rest) &&
          al_is_pair(al_head(rest)) &&
          al_eq(al_head(al_head(rest)), al_sym("brk")));
        const auto rest1 = al_if(al_truthy(has_brk), [&]() { return al_tail(rest); }, [&]() { return rest; });
        const auto nic1 = al_if(al_truthy(has_brk), [&]() { return al_fx_add(nic, int64_t{1}); }, [&]() { return nic; });
        const auto blk = xa_acr_a64_mk_raw(bid, nic1, nullptr, al_sym("trap"), tgt, nullptr, lbls_rev);
        return xa_acr_a64_cfg_split(
          rest1,
          al_fx_add(bid, int64_t{1}),
          int64_t{0},
          nullptr,
          nullptr,
          lbl_map,
          al_cons(blk, raw_acc),
          refs1,
          cold_map,
          addr_refs
        );
      } else {
        return xa_acr_a64_cfg_split(
          rest,
          bid,
          nic,
          nullptr,
          lbls_rev,
          lbl_map,
          raw_acc,
          refs1,
          cold_map,
          addr_refs
        );
      }
    } else if (al_eq(op, al_sym("bcond")) ||
      al_eq(op, al_sym("bcond-far")) ||
      al_eq(op, al_sym("cbz")) ||
      al_eq(op, al_sym("cbnz")) ||
      al_eq(op, al_sym("cbz-far")) ||
      al_eq(op, al_sym("cbnz-far"))) {
      const auto blk = xa_acr_a64_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("jcc"),
        al_nth(int64_t{2}, ins),
        true,
        lbls_rev
      );
      return xa_acr_a64_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        refs,
        cold_map,
        addr_refs
      );
    } else if (al_eq(op, al_sym("tbz")) ||
      al_eq(op, al_sym("tbnz")) ||
      al_eq(op, al_sym("tbz-far")) ||
      al_eq(op, al_sym("tbnz-far"))) {
      const auto blk = xa_acr_a64_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("jcc"),
        al_nth(int64_t{3}, ins),
        true,
        lbls_rev
      );
      return xa_acr_a64_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        refs,
        cold_map,
        addr_refs
      );
    } else if (al_eq(op, al_sym("b")) || al_eq(op, al_sym("b-far"))) {
      const auto blk = xa_acr_a64_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("jmp"),
        al_nth(int64_t{1}, ins),
        nullptr,
        lbls_rev
      );
      return xa_acr_a64_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        refs,
        cold_map,
        addr_refs
      );
    } else if (al_eq(op, al_sym("ret"))) {
      const auto blk = xa_acr_a64_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("ret"),
        nullptr,
        nullptr,
        lbls_rev
      );
      return xa_acr_a64_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        refs,
        cold_map,
        addr_refs
      );
    } else if (al_eq(op, al_sym("brk"))) {
      const auto blk = xa_acr_a64_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        al_sym("trap"),
        "brk",
        nullptr,
        lbls_rev
      );
      return xa_acr_a64_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        refs,
        cold_map,
        addr_refs
      );
    } else if (al_eq(op, al_sym("br"))) {
      const auto r = al_nth(int64_t{1}, ins);
      const auto is_jtbl = (al_is_pair(jst) &&
        al_eq(al_nth(int64_t{0}, jst), al_sym("loaded")) &&
        (al_nth(int64_t{1}, jst) == r));
      const auto blk = xa_acr_a64_mk_raw(
        bid,
        al_fx_add(icnt, int64_t{1}),
        nullptr,
        (al_truthy(is_jtbl) ? al_sym("jtbl") : al_sym("br-ind")),
        al_if(al_truthy(is_jtbl), [&]() { return al_nth(int64_t{2}, jst); }, [&]() { return r; }),
        nullptr,
        lbls_rev
      );
      return xa_acr_a64_cfg_split(
        rest,
        al_fx_add(bid, int64_t{1}),
        int64_t{0},
        nullptr,
        nullptr,
        lbl_map,
        al_cons(blk, raw_acc),
        refs,
        cold_map,
        addr_refs
      );
    } else {
      return xa_acr_a64_cfg_split(
        rest,
        bid,
        al_fx_add(icnt, int64_t{1}),
        xa_acr_a64_step_jtbl(op, ins, jst),
        lbls_rev,
        lbl_map,
        raw_acc,
        xa_acr_a64_add_addr_ref(op, ins, refs),
        cold_map,
        addr_refs
      );
    }
  }
}

/// True iff any label in lbls starts with prefix pfx.
// local
[[nodiscard]] AlVal xa_acr_a64_lbls_has_pfx_p(auto lbls, auto pfx) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if (al_truthy(xa_acr_a64_starts_with_p(al_head(lbls), pfx))) {
    return true;
  } else {
    return xa_acr_a64_lbls_has_pfx_p(al_tail(lbls), pfx);
  }
}

/// Fallback scanner for jump-table trampoline blocks (xjta_* .. xjtd_*) immediately after a br block.
// local
[[nodiscard]] AlVal xa_acr_a64_scan_local_jtbl(auto raw_vec, auto i, auto nb, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto lbls = al_nth(int64_t{6}, al_at(raw_vec, i));
    if (al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjta_"))) {
      return xa_acr_a64_scan_local_jtbl(raw_vec, al_fx_add(i, int64_t{1}), nb, al_cons(i, acc));
    } else if (al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjtd_"))) {
      return al_reverse(al_cons(i, acc));
    } else {
      return al_reverse(acc);
    }
  }
}

/// Fallback scanner collecting all block IDs carrying any xjta_* or xjtd_* label in the function.
// local
[[nodiscard]] AlVal xa_acr_a64_all_jtbl_targets(auto raw_vec, auto i, auto nb, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto lbls = al_nth(int64_t{6}, al_at(raw_vec, i));
    if (al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjta_")) ||
      al_truthy(xa_acr_a64_lbls_has_pfx_p(lbls, "xjtd_"))) {
      return xa_acr_a64_all_jtbl_targets(raw_vec, al_fx_add(i, int64_t{1}), nb, al_cons(i, acc));
    } else {
      return xa_acr_a64_all_jtbl_targets(raw_vec, al_fx_add(i, int64_t{1}), nb, acc);
    }
  }
}

/// Append block ID dst to succs if not already present.
// local
[[nodiscard]] AlVal xa_acr_a64_add_succ(auto dst, auto succs) {
  if (al_truthy(xa_air_v_in_list_p(dst, succs))) {
    return succs;
  } else {
    return al_cons(dst, succs);
  }
}

/// Resolve local jump-table targets with one membership lookup per slot, keeping AArch64's edge order.
// local
[[nodiscard]] AlVal xa_acr_a64_resolve_jtbl_lbls(auto lbls, auto lbl_map, auto fn_name, auto seen, auto acc) {
  if (al_is_null(lbls)) {
    return acc;
  } else {
    const auto l = al_head(lbls);
    const auto bid = xa_sb_get_val(l, lbl_map);
    if (al_is_null(bid)) {
      throw std::runtime_error(al_str(xa_cat4("acr-cfg-a64: jump table target not local in ", fn_name, ": ", al_str(l))));
    } else if (al_truthy(xa_sb_has_p(bid, seen))) {
      return xa_acr_a64_resolve_jtbl_lbls(al_tail(lbls), lbl_map, fn_name, seen, acc);
    } else {
      return xa_acr_a64_resolve_jtbl_lbls(
        al_tail(lbls),
        lbl_map,
        fn_name,
        xa_sb_put(bid, true, seen),
        al_cons(bid, acc)
      );
    }
  }
}

/// Resolve raw AArch64 machine blocks into (list icnt-vec succs-vec ext-vec) for the poll-free CFG.
// local
[[nodiscard]] AlVal xa_acr_a64_cfg_resolve(auto raw_vec, auto i, auto nb, auto lbl_map, auto jtbl_map, auto fn_name, auto ic_acc, auto sc_acc, auto ex_acc) {
  if (i >= nb) {
    return al_list(
      xa_air_list_to_vec(al_reverse(ic_acc)),
      xa_air_list_to_vec(al_reverse(sc_acc)),
      xa_air_list_to_vec(al_reverse(ex_acc))
    );
  } else {
    const auto rb = al_at(raw_vec, i);
    const auto icnt = al_nth(int64_t{1}, rb);
    const auto poll_p = al_nth(int64_t{2}, rb);
    const auto tkind = al_nth(int64_t{3}, rb);
    const auto targ = al_nth(int64_t{4}, rb);
    const auto fall_p = al_nth(int64_t{5}, rb);
    const auto succs0 = al_if((al_truthy(fall_p) && (al_fx_add(i, int64_t{1}) < nb)), [&]() { return al_list(al_fx_add(i, int64_t{1})); }, [&]() { return nullptr; });
    const auto res = [&]() -> AlVal {
      if (al_truthy(poll_p)) {
        return al_cons(nullptr, nullptr);
      } else if (al_eq(tkind, al_sym("ret")) ||
        al_eq(tkind, al_sym("trap")) ||
        al_eq(tkind, al_sym("none"))) {
        return al_cons(nullptr, nullptr);
      } else if (al_eq(tkind, al_sym("fall"))) {
        return al_cons(succs0, nullptr);
      } else if (al_eq(tkind, al_sym("jcc"))) {
        const auto hit = xa_sb_get(targ, lbl_map);
        if (!al_is_null(hit)) {
          return al_cons(xa_acr_a64_add_succ(al_tail(hit), succs0), nullptr);
        } else if (al_truthy(xa_acr_a64_known_trap_p(targ))) {
          return al_cons(succs0, nullptr);
        } else {
          throw std::runtime_error(al_str(xa_cat4("acr-cfg-a64: unresolved cond branch in ", fn_name, " -> ", al_str(targ))));
        }
      } else if (al_eq(tkind, al_sym("jmp"))) {
        const auto hit = xa_sb_get(targ, lbl_map);
        if (!al_is_null(hit)) {
          return al_cons(al_list(al_tail(hit)), nullptr);
        } else if (al_truthy(xa_acr_a64_known_trap_p(targ))) {
          return al_cons(nullptr, nullptr);
        } else {
          return al_cons(nullptr, targ);
        }
      } else if (al_eq(tkind, al_sym("jtbl"))) {
        const auto jhit = al_if(al_is_null(jtbl_map), [&]() { return nullptr; }, [&]() { return xa_sb_get(targ, jtbl_map); });
        if (!al_is_null(jhit)) {
          const auto ts = xa_acr_a64_resolve_jtbl_lbls(al_tail(jhit), lbl_map, fn_name, nullptr, nullptr);
          if (al_is_null(ts)) {
            throw std::runtime_error(al_str(al_cat("acr-cfg-a64: empty jump table in ", fn_name)));
          } else {
            return al_cons(ts, nullptr);
          }
        } else if (!al_is_null(jtbl_map)) {
          throw std::runtime_error(al_str(xa_cat4(
      "acr-cfg-a64: jump table ",
      al_str(targ),
      " missing from .data metadata in ",
      fn_name
    )));
        } else {
          const auto t1 = xa_acr_a64_scan_local_jtbl(raw_vec, al_fx_add(i, int64_t{1}), nb, nullptr);
          const auto ts = al_if(al_is_null(t1), [&]() { return xa_acr_a64_all_jtbl_targets(raw_vec, int64_t{0}, nb, nullptr); }, [&]() { return t1; });
          if (al_is_null(ts)) {
            throw std::runtime_error(al_str(al_cat("acr-cfg-a64: unresolved jump table in ", fn_name)));
          } else {
            return al_cons(ts, nullptr);
          }
        }
      } else if (al_eq(tkind, al_sym("br-ind"))) {
        return al_cons(nullptr, "indirect:br");
      } else {
        throw std::runtime_error(al_str(al_cat("acr-cfg-a64: unexpected terminator in ", fn_name)));
      }
    }();
    return xa_acr_a64_cfg_resolve(
      raw_vec,
      al_fx_add(i, int64_t{1}),
      nb,
      lbl_map,
      jtbl_map,
      fn_name,
      al_cons(icnt, ic_acc),
      al_cons(al_head(res), sc_acc),
      al_cons(al_tail(res), ex_acc)
    );
  }
}

/// True iff an AArch64 label is function-local: a number or a ".L" string (as xa-be-a64-peep-local-lbl-p);
/// any other string label is global and can be entered from outside the function.
// local
[[nodiscard]] AlVal xa_acr_a64_local_lbl_p(auto lbl) {
  return al_or(al_is_int(lbl), [&]() -> AlVal { return xa_acr_a64_starts_with_p(lbl, ".L"); });
}

/// True iff a block's labels include a global entry label other than a jump-table target (xjta_/xjtd_ trampolines and
/// xjtb_ direct targets), which is entered only through a jtbl edge.
// local
[[nodiscard]] AlVal xa_acr_a64_lbls_global_p(auto lbls) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if ((!al_truthy(xa_acr_a64_local_lbl_p(al_head(lbls)))) &&
    (!(al_truthy(xa_acr_a64_starts_with_p(al_head(lbls), "xjta_")))) &&
    (!(al_truthy(xa_acr_a64_starts_with_p(al_head(lbls), "xjtd_")))) &&
    (!(al_truthy(xa_acr_a64_starts_with_p(al_head(lbls), "xjtb_"))))) {
    return true;
  } else {
    return xa_acr_a64_lbls_global_p(al_tail(lbls));
  }
}

/// True iff any label in lbls is in the address-taken label set refs.
// local
[[nodiscard]] AlVal xa_acr_a64_lbls_in_refs_p(auto lbls, auto refs) {
  if (al_is_null(lbls)) {
    return nullptr;
  } else if (al_truthy(xa_sb_has_p(al_head(lbls), refs))) {
    return true;
  } else {
    return xa_acr_a64_lbls_in_refs_p(al_tail(lbls), refs);
  }
}

/// Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
/// address-taken label, regardless of incoming edges (an edge from a dead block or a polled path never shields a
/// landing pad that runtime unwind enters directly). An unreferenced local label never executes: not a root.
// local
[[nodiscard]] AlVal xa_acr_a64_collect_roots(auto raw_vec, auto i, auto nb, auto refs, auto acc) {
  if (i >= nb) {
    return al_reverse(acc);
  } else {
    const auto lbls = al_nth(int64_t{6}, al_at(raw_vec, i));
    if ((i == int64_t{0}) ||
      al_truthy(xa_acr_a64_lbls_global_p(lbls)) ||
      al_truthy(xa_acr_a64_lbls_in_refs_p(lbls, refs))) {
      return xa_acr_a64_collect_roots(raw_vec, al_fx_add(i, int64_t{1}), nb, refs, al_cons(i, acc));
    } else {
      return xa_acr_a64_collect_roots(raw_vec, al_fx_add(i, int64_t{1}), nb, refs, acc);
    }
  }
}

/// Reject any path from an entry root to an external tail-jump without an intervening rt_acr_poll.
// local
[[nodiscard]] AlVal xa_acr_a64_check_entry_tail(auto stk, auto seen, auto succs_v, auto ext_v, auto fn_name) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto u = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_truthy(xa_sb_has_p(u, seen))) {
      return xa_acr_a64_check_entry_tail(rest, seen, succs_v, ext_v, fn_name);
    } else {
      const auto ext = al_at(ext_v, u);
      if (!al_is_null(ext)) {
        throw std::runtime_error(al_str(xa_cat4("acr-cfg-a64: unpolled external tail-jump in ", fn_name, " -> ", al_str(ext))));
      } else {
        return xa_acr_a64_check_entry_tail(
          xa_append_fast(al_at(succs_v, u), rest),
          xa_sb_put(u, true, seen),
          succs_v,
          ext_v,
          fn_name
        );
      }
    }
  }
}

/// Verify post-RA AArch64 machine CFG of one user function using optional jump-table map jtbl-map:
/// reject any poll-free cycle or unpolled external tail-jump, returning (cons t max-nonpoll-insts).
[[nodiscard]] AlVal xa_acr_verify_post_ra_cfg_a64_opts(auto fn_name, auto ir_list, auto jtbl_map) {
  if (al_is_null(ir_list)) {
    throw std::runtime_error(al_str(al_cat("acr-cfg-a64: empty IR for ", fn_name)));
  } else {
    const auto cold_map = xa_acr_a64_scan_cold_stubs(ir_list, AlMap{});
    const auto addr_refs0 = xa_acr_a64_scan_addr_refs(ir_list, AlMap{});
    const auto sr = xa_acr_a64_cfg_split(
      ir_list,
      int64_t{0},
      int64_t{0},
      nullptr,
      nullptr,
      AlMap{},
      nullptr,
      AlMap{},
      cold_map,
      addr_refs0
    );
    const auto raw_blks = al_nth(int64_t{0}, sr);
    const auto lbl_map = al_nth(int64_t{1}, sr);
    const auto addr_refs = al_nth(int64_t{2}, sr);
    const auto raw_vec = xa_air_list_to_vec(raw_blks);
    const auto nb = al_len(raw_vec);
    if (nb <= int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("acr-cfg-a64: no machine blocks for ", fn_name)));
    } else {
      const auto rr = xa_acr_a64_cfg_resolve(
        raw_vec,
        int64_t{0},
        nb,
        lbl_map,
        jtbl_map,
        fn_name,
        nullptr,
        nullptr,
        nullptr
      );
      const auto icnt_v = al_nth(int64_t{0}, rr);
      const auto succs_v = al_nth(int64_t{1}, rr);
      const auto ext_v = al_nth(int64_t{2}, rr);
      const auto roots = xa_acr_a64_collect_roots(raw_vec, int64_t{0}, nb, addr_refs, nullptr);
      [[maybe_unused]] const auto _e = xa_acr_a64_check_entry_tail(roots, AlMap{}, succs_v, ext_v, fn_name);
      const auto mx = xa_acr_cfg_all_paths(
        int64_t{0},
        nb,
        nullptr,
        int64_t{0},
        icnt_v,
        succs_v,
        fn_name,
        "acr-cfg-a64: poll-free cycle detected in "
      );
      if (mx > int64_t{100000}) {
        throw std::runtime_error(al_str(xa_cat4(
  "acr-cfg-a64: straight-line non-poll bound exceeded in ",
  fn_name,
  " max=",
  al_str(mx)
)));
      } else {
        return al_cons(true, mx);
      }
    }
  }
}

/// Verify post-RA AArch64 machine CFG of one user function without an external jump-table map.
[[nodiscard]] AlVal xa_acr_verify_post_ra_cfg_a64(auto fn_name, auto ir_list) {
  return xa_acr_verify_post_ra_cfg_a64_opts(fn_name, ir_list, nullptr);
}

/// Returns t when v is an exact integer (not an f64 float, NaN, or non-number).
// local
[[nodiscard]] AlVal xa_acr_a64_int_p(auto v) {
  return (al_is_int(v) && (!al_is_f64(v)));
}

/// Conservative upper bound on the stack bytes one compiled AArch64 function claims below its entry sp:
/// stp-pre to sp, sub-i/sub-i12 from sp. Fails closed on unresolvable SP decrements (sub-ext/sub-r/subs-*)
/// or malformed/non-integer/out-of-range immediates or >1 GiB frame accumulation so no entry can bypass the guard page.
// local
[[nodiscard]] AlVal xa_acr_a64_user_frame_bytes(auto ir_list, auto acc) {
  if (al_is_null(ir_list)) {
    return acc;
  } else {
    const auto ins = al_head(ir_list);
    const auto op = al_if(al_is_pair(ins), [&]() { return al_head(ins); }, [&]() { return nullptr; });
    const auto add = [&]() -> AlVal {
      if (al_eq(op, al_sym("stp-pre")) && al_equal(al_nth(int64_t{3}, ins), int64_t{31})) {
        const auto imm = al_nth(int64_t{4}, ins);
        if ((!al_truthy(xa_acr_a64_int_p(imm))) || (imm < int64_t{-64}) || (imm > int64_t{63})) {
          throw std::runtime_error(al_str("acr-compile-a64: malformed stp-pre sp immediate"));
        } else if (imm < int64_t{0}) {
          return ((int64_t{0} - imm) * int64_t{8});
        } else {
          return int64_t{0};
        }
      } else if (al_eq(op, al_sym("sub-i")) && al_equal(al_nth(int64_t{1}, ins), int64_t{31})) {
        const auto imm = al_nth(int64_t{3}, ins);
        if ((!(al_equal(al_nth(int64_t{2}, ins), int64_t{31}))) ||
          (!al_truthy(xa_acr_a64_int_p(imm))) ||
          (imm < int64_t{0}) ||
          (imm > int64_t{4095})) {
          throw std::runtime_error(al_str("acr-compile-a64: malformed sub-i sp immediate"));
        } else {
          return imm;
        }
      } else if (al_eq(op, al_sym("sub-i12")) && al_equal(al_nth(int64_t{1}, ins), int64_t{31})) {
        const auto pg = al_nth(int64_t{3}, ins);
        if ((!(al_equal(al_nth(int64_t{2}, ins), int64_t{31}))) ||
          (!al_truthy(xa_acr_a64_int_p(pg))) ||
          (pg < int64_t{0}) ||
          (pg > int64_t{4095})) {
          throw std::runtime_error(al_str("acr-compile-a64: malformed sub-i12 sp immediate"));
        } else {
          return (pg * int64_t{4096});
        }
      } else if ((al_eq(op, al_sym("sub-ext")) ||
          al_eq(op, al_sym("add-ext")) ||
          al_eq(op, al_sym("sub-r")) ||
          al_eq(op, al_sym("subs-i")) ||
          al_eq(op, al_sym("subs-i12"))) &&
        al_equal(al_nth(int64_t{1}, ins), int64_t{31})) {
        throw std::runtime_error(al_str(al_cat("acr-compile-a64: unresolvable dynamic sp update: ", al_str(op))));
      } else {
        return int64_t{0};
      }
    }();
    const auto next = (acc + add);
    if (next > int64_t{1073741824}) {
      throw std::runtime_error(al_str("acr-compile-a64: frame stack claim exceeds 1 GiB limit"));
    } else {
      return xa_acr_a64_user_frame_bytes(al_tail(ir_list), next);
    }
  }
}

/// Larger of the running maximum frame claim mf and the claim of one compiled AArch64 function IR.
// local
[[nodiscard]] AlVal xa_acr_a64_max_frame(auto mf, auto ir_list) {
  const auto fb = xa_acr_a64_user_frame_bytes(ir_list, int64_t{16});
  if (fb > mf) {
    return fb;
  } else {
    return mf;
  }
}

/// Rewrite normalized ACR .data so the quad after (label "acr_max_frame") holds mf; fails closed
/// when the label or its quad is missing (the runtime would otherwise size the guard for a 0 frame).
// local
[[nodiscard]] AlVal xa_acr_a64_patch_max_frame(auto xs, auto mf, auto acc) {
  if (al_is_null(xs)) {
    throw std::runtime_error(al_str("acr-compile-a64: acr_max_frame missing from the ACR runtime .data"));
  } else if (al_is_pair(al_head(xs)) &&
    al_equal(al_head(al_head(xs)), int64_t{0}) &&
    al_equal(al_nth(int64_t{1}, al_head(xs)), "acr_max_frame")) {
    if (al_is_pair(al_tail(xs)) &&
      al_is_pair(al_head(al_tail(xs))) &&
      al_equal(al_head(al_head(al_tail(xs))), int64_t{46})) {
      return xa_append_fast(
        al_reverse(acc),
        al_cons(al_head(xs), al_cons(al_list(int64_t{46}, mf), al_tail(al_tail(xs))))
      );
    } else {
      throw std::runtime_error(al_str("acr-compile-a64: acr_max_frame is not followed by a quad"));
    }
  } else {
    return xa_acr_a64_patch_max_frame(al_tail(xs), mf, al_cons(al_head(xs), acc));
  }
}

/// Walk newly prepended cmod data entries (from cur down to stop-tail) and map each xjtbl_* label
/// to its list of target label strings for exact post-RA AArch64 jump-table CFG verification.
// local
[[nodiscard]] AlVal xa_acr_a64_extract_jtbls(auto cur, auto stop_tail, auto tgts, auto acc) {
  if (al_is_null(cur) || al_eq(cur, stop_tail)) {
    return acc;
  } else {
    const auto it = al_head(cur);
    const auto op = al_if(al_is_pair(it), [&]() { return al_head(it); }, [&]() { return int64_t{-1}; });
    if (op == int64_t{47}) {
      return xa_acr_a64_extract_jtbls(
        al_tail(cur),
        stop_tail,
        al_cons(al_nth(int64_t{1}, it), tgts),
        acc
      );
    } else if ((op == int64_t{0}) &&
      al_is_str(al_nth(int64_t{1}, it)) &&
      al_truthy(xa_acr_a64_starts_with_p(al_nth(int64_t{1}, it), "xjtbl_"))) {
      return xa_acr_a64_extract_jtbls(
        al_tail(cur),
        stop_tail,
        nullptr,
        xa_sb_put(al_nth(int64_t{1}, it), tgts, acc)
      );
    } else {
      return xa_acr_a64_extract_jtbls(al_tail(cur), stop_tail, nullptr, acc);
    }
  }
}

/// Run post-RA AArch64 preemption CFG verification on one compiled user function when preempt-p is truthy.
// local
[[nodiscard]] AlVal xa_acr_a64_verify_user_ir(auto fname, auto ir_list, auto jtbl_map, auto preempt_p) {
  if (al_is_null(preempt_p)) {
    return true;
  } else {
    const auto vr = xa_acr_verify_post_ra_cfg_a64_opts(fname, ir_list, jtbl_map);
    if (al_is_pair(vr) && al_truthy(al_head(vr))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("acr-compile-a64: post-RA AArch64 CFG verification failed in ", fname)));
    }
  }
}

/// Compile a list of user AIR-L functions to AArch64 IR via stock xa-be-a64-compile-fn-with-tgt-sv,
/// verify post-RA CFG when preempt-p is truthy, track the max frame size, and stream into one chunk.
// local
[[nodiscard]] AlVal xa_acr_a64_compile_user_loop(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto preempt_p, auto target, auto sst, auto mf, auto sv_m) {
  if (al_is_null(funcs)) {
    return al_list(xa_be_a64_stream_finish_chunk(sst), cmod, mf);
  } else {
    const auto afn = al_head(funcs);
    const auto fname = xa_air_fn_name(afn);
    const auto old_data = xa_cmod_xcmdata(cmod);
    const auto res = xa_be_a64_compile_fn_with_tgt_sv(
      afn,
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      nullptr,
      target,
      sv_m
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list0 = al_nth(int64_t{0}, payload);
      const auto ir_list = al_if(al_truthy(preempt_p), [&]() { return xa_acr_inline_poll_a64(ir_list0, fname); }, [&]() { return ir_list0; });
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto jtbl_map = al_if(al_truthy(preempt_p), [&]() { return xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, nullptr, AlMap{}); }, [&]() { return nullptr; });
      (void)(xa_acr_a64_verify_user_ir(fname, ir_list, jtbl_map, preempt_p));
      return xa_acr_a64_compile_user_loop(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        xa_be_a64_cmod_reset_code(new_cmod),
        preempt_p,
        target,
        xa_be_a64_stream_add_fn_ir(
          xa_be_a64_qs_guard_fn_ir(ir_list, new_cmod, cmod),
          int64_t{0},
          sst
        ),
        xa_acr_a64_max_frame(mf, ir_list),
        sv_m
      );
    }
  }
}

/// Parallel AArch64 ACR user codegen worker: compiles, post-RA verifies, tracks max frame, and packs one chunk.
[[nodiscard]] AlVal xa_acr_a64_par_compile_user_chunk(auto task) {
  const auto base_id = al_nth(int64_t{0}, task);
  const auto chunk_funcs = al_nth(int64_t{1}, task);
  const auto cmod = al_nth(int64_t{2}, task);
  const auto fn_lbl_map = al_nth(int64_t{3}, task);
  const auto data_map = al_nth(int64_t{4}, task);
  const auto preempt_p = al_nth(int64_t{5}, task);
  const auto sv_m = al_nth(int64_t{6}, task);
  const auto m0 = xa_be_a64_cmod_chunk_init(cmod, base_id);
  const auto r = xa_acr_a64_compile_user_loop(
    chunk_funcs,
    fn_lbl_map,
    data_map,
    m0,
    preempt_p,
    xa_air_ra_target_a64(),
    xa_be_a64_stream_new(int64_t{0}, nullptr),
    int64_t{0},
    sv_m
  );
  return xa_air_ok(r);
}

/// Fold the maximum frame byte claim across all parallel AArch64 worker chunk results.
// local
[[nodiscard]] AlVal xa_acr_a64_fold_chunk_mf(auto res_vec, auto i, auto n, auto mf) {
  if (i >= n) {
    return mf;
  } else {
    const auto cr = al_at(res_vec, i);
    if (al_truthy(xa_air_err_p(cr))) {
      throw std::runtime_error(al_str(al_tail(cr)));
    } else {
      const auto cmf = al_nth(int64_t{2}, al_tail(cr));
      return xa_acr_a64_fold_chunk_mf(
        res_vec,
        al_fx_add(i, int64_t{1}),
        n,
        al_if((cmf > mf), [&]() { return cmf; }, [&]() { return mf; })
      );
    }
  }
}

/// Compile a possibly empty list of user AIR-L functions into (list chunks cmod max-frame-bytes),
/// parallelizing across pmap-vec workers when >= 16 functions exist.
// local
[[nodiscard]] AlVal xa_acr_a64_compile_user_chunks(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto preempt_p, auto target, auto mf, auto sv_m) {
  if (al_is_null(funcs)) {
    return al_list(nullptr, cmod, mf);
  } else {
    const auto nfuncs = xa_list_len(funcs);
    if ((nfuncs >= int64_t{16}) && al_is_null(xa_cmod_sandbox_p(cmod))) {
      const auto nworkers = ((nfuncs >= int64_t{24}) ? int64_t{8} : int64_t{4});
      const auto cmodw = xa_air_strip_cmod_worker(cmod, xa_cmod_xcmprof(cmod));
      const auto id0 = xa_cmod_xcmid(cmod);
      const auto id_step = int64_t{10000000};
      const auto tasks = xa_air_split_chunks_rr(
        funcs,
        nworkers,
        id0,
        id_step,
        cmodw,
        fn_lbl_map,
        data_map,
        preempt_p,
        sv_m
      );
      const auto res_vec = al_pmap(xa_acr_a64_par_compile_user_chunk, tasks);
      const auto mf1 = xa_acr_a64_fold_chunk_mf(res_vec, int64_t{0}, nworkers, mf);
      const auto new_id = (id0 + ((nworkers + int64_t{1}) * id_step));
      const auto mres = xa_be_a64_par_merge_packed_res(
        res_vec,
        int64_t{0},
        nworkers,
        cmod,
        new_id,
        nullptr,
        xa_cmod_xcmsyms(cmod),
        xa_cmod_xcmsymord(cmod),
        xa_cmod_xcmstrs(cmod),
        xa_cmod_xcmstrord(cmod),
        xa_cmod_xcmbigs(cmod),
        xa_cmod_xcmbigord(cmod),
        xa_cmod_xcmquos(cmod),
        xa_cmod_xcmdata(cmod)
      );
      if (al_truthy(xa_air_err_p(mres))) {
        throw std::runtime_error(al_str(al_tail(mres)));
      } else {
        const auto pl = al_tail(mres);
        return al_list(al_nth(int64_t{0}, pl), al_nth(int64_t{1}, pl), mf1);
      }
    } else {
      const auto r = xa_acr_a64_compile_user_loop(
        funcs,
        fn_lbl_map,
        data_map,
        cmod,
        preempt_p,
        target,
        xa_be_a64_stream_new(int64_t{0}, nullptr),
        mf,
        sv_m
      );
      return al_list(al_list(al_nth(int64_t{0}, r)), al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
    }
  }
}

/// Route AArch64 rt_gc_entry's bl from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
// local
[[nodiscard]] AlVal xa_acr_a64_gc_run_gate(auto ir, auto seen, auto acc) {
  if (al_is_null(ir)) {
    if (al_truthy(seen)) {
      return al_reverse(acc);
    } else {
      throw std::runtime_error(al_str("acr-compile-a64: rt_gc_entry bl to rt_gc_run missing"));
    }
  } else if (al_equal(al_head(ir), al_list(al_sym("bl"), "rt_gc_run"))) {
    return xa_acr_a64_gc_run_gate(
      al_tail(ir),
      true,
      al_cons(al_list(al_sym("bl"), "rt_acr_gc_run"), acc)
    );
  } else {
    return xa_acr_a64_gc_run_gate(al_tail(ir), seen, al_cons(al_head(ir), acc));
  }
}

/// Compile user Alien forms with the bundled ACR green-actor runtime into a packed Linux AArch64
/// static ELF64 binary. Runs the shared ACR front half (stage 1 + audit/rewrite/preempt pass), validates
/// the AArch64 ACR manifest + ASM IR, live-lowers only reachable optional Alien-S v2 routines for "aarch64",
/// verifies AIR + ASM call signatures + post-RA AArch64 CFG, tree-shakes stock AArch64 RT, and links packed ELF64.
/// caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-a64-link` capture.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_user_forms_a64(auto forms, auto o2_p, auto preempt_p, auto caps_str, auto contracts, auto dbg) {
  const auto fr = xa_acr_front_opts(
    forms,
    o2_p,
    preempt_p,
    "acr-compile-a64: JIT-host compilation is not supported by the ACR runtime",
    caps_str,
    contracts,
    dbg
  );
  const auto top_fn = al_nth(int64_t{0}, fr);
  const auto fn_lbl_map0 = al_nth(int64_t{1}, fr);
  const auto cmod0b = al_nth(int64_t{2}, fr);
  const auto data_map = al_nth(int64_t{3}, fr);
  const auto lmod1 = al_nth(int64_t{4}, fr);
  const auto bclo_refs1 = al_nth(int64_t{5}, fr);
  const auto fn_lbl_map = xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map0))));
  const auto a64_asm_ir = xa_acr_a64_full_asm_ir();
  const auto man = xa_acr_a64_manifest(a64_asm_ir);
  const auto manifest = xa_acr_prepare_manifest(man);
  const auto stock_raw = al_tail(manifest);
  const auto vr = al_head(manifest);
  if (!al_truthy(xa_acr_ok_p(vr))) {
    throw std::runtime_error(al_str(al_tail(vr)));
  } else if (!al_is_null(xa_acr_man_bridge_map(man))) {
    throw std::runtime_error(al_str("acr-compile-a64: unexpected bridge-map in bundled AArch64 ACR runtime manifest"));
  } else {
    const auto vv = al_tail(vr);
    const auto opt_data = al_nth(int64_t{0}, vv);
    const auto opt_rforms0 = al_nth(int64_t{1}, vv);
    const auto opt_sigs = al_nth(int64_t{2}, vv);
    const auto opt_lbls = al_nth(int64_t{3}, vv);
    const auto data_norm0 = al_nth(int64_t{5}, vv);
    const auto user_lfuncs = xa_air_mod_funcs(lmod1);
    const auto u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, nullptr);
    const auto has_st_put = xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs0);
    const auto has_st_take = xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs0);
    const auto opt_user_refs0 = xa_acr_add_stash_opt_refs(
      u_refs0,
      al_if(al_is_null(bclo_refs1), [&]() { return u_refs0; }, [&]() { return xa_rev_prepend(bclo_refs1, u_refs0); })
    );
    const auto opt_user_refs1 = al_cons("rt_acr_gc_run", opt_user_refs0);
    const auto opt_user_refs = al_if(al_truthy(preempt_p), [&]() { return al_cons("rt_acr_poll_slow", opt_user_refs1); }, [&]() { return opt_user_refs1; });
    const auto asm_opt_refs = xa_acr_scan_a64_asm_refs(a64_asm_ir, nullptr);
    const auto shaken = xa_acr_shake_opt_bundle(
      opt_rforms0,
      data_norm0,
      asm_opt_refs,
      opt_user_refs,
      fn_lbl_map,
      "aarch64"
    );
    const auto opt_rforms = al_nth(int64_t{0}, shaken);
    const auto data_norm = al_nth(int64_t{1}, shaken);
    const auto merged_sigs = xa_acr_merge_map(opt_sigs, al_nth(int64_t{2}, stock_raw));
    const auto merged_lbls = xa_acr_merge_map(opt_lbls, al_nth(int64_t{3}, stock_raw));
    const auto opt_fns0 = xa_air_rt_lower_routines(opt_rforms, al_nth(int64_t{3}, shaken), merged_sigs);
    const auto opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
    [[maybe_unused]] const auto _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
    const auto opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, al_list("privileged"));
    const auto ver = xa_acr_verify_mod_par(opt_lmod, true);
    if (al_is_null(al_nth(int64_t{0}, ver))) {
      throw std::runtime_error(al_str(al_cat("acr-compile-a64: optional AIR verification failed: ", xa_be_a64_join_errs(al_nth(int64_t{1}, ver)))));
    } else {
      const auto cmod0p = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
          xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b),
          xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
      );
      const auto f_sp = xa_air_split_top_fn(user_lfuncs, top_fn, xa_cmod_xcmfuns(cmod0p), nullptr, nullptr);
      const auto ra_tgt = xa_air_ra_target_a64();
      const auto sv_m = xa_be_a64_compute_sv_lbls(user_lfuncs, fn_lbl_map);
      const auto u_pr = xa_acr_a64_compile_user_chunks(
        al_head(f_sp),
        fn_lbl_map,
        data_map,
        cmod0p,
        preempt_p,
        ra_tgt,
        int64_t{0},
        sv_m
      );
      const auto u_chunks = al_nth(int64_t{0}, u_pr);
      const auto cmod0c1 = al_nth(int64_t{1}, u_pr);
      const auto t_pr = xa_acr_a64_compile_user_chunks(
        al_tail(f_sp),
        fn_lbl_map,
        data_map,
        cmod0c1,
        preempt_p,
        ra_tgt,
        al_nth(int64_t{2}, u_pr),
        sv_m
      );
      const auto top_chunks = al_nth(int64_t{0}, t_pr);
      const auto cmod0c = al_nth(int64_t{1}, t_pr);
      const auto mf = al_nth(int64_t{2}, t_pr);
      const auto bclo_tbl = xa_air_rt_bclo_table();
      const auto bclo_refs2 = xa_be_a64_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c));
      const auto bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, nullptr);
      const auto u_refs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0), nullptr);
      const auto asm_refs = xa_acr_rt_stock_asm_refs();
      const auto u_refs = al_if(al_is_null(asm_refs), [&]() { return u_refs1; }, [&]() { return xa_append_fast(asm_refs, u_refs1); });
      const auto extra_roots = xa_append_fast(u_refs, xa_be_a64_extra_roots(cmod0c, bclo_flbls, nullptr));
      const auto rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts("aarch64", nullptr, extra_roots, nullptr);
      const auto rt_mod = al_head(rt_pr);
      const auto rt_fn_lbl_map = al_tail(rt_pr);
      const auto bclo_refs3 = xa_be_a64_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c));
      const auto rt_mod_data = xa_air_mod_data(rt_mod);
      const auto rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, AlMap{});
      const auto cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
      const auto rt_res = xa_be_a64_compile_mod_packed_par(
        xa_air_mod_funcs(rt_mod),
        rt_fn_lbl_map,
        rt_dm,
        cmod0r,
        nullptr,
        nullptr
      );
      const auto rt_pl = [&]() -> AlVal {
        if (al_truthy(xa_air_err_p(rt_res))) {
          throw std::runtime_error(al_str(al_tail(rt_res)));
        } else {
          return al_tail(rt_res);
        }
      }();
      const auto rt_chunks = al_nth(int64_t{0}, rt_pl);
      const auto cmod1 = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, rt_pl));
      const auto opt_dm = xa_be_a64_build_data_map_loop(opt_data, AlMap{});
      const auto cmod1p = xa_air_preintern_data_loop(opt_data, cmod1);
      const auto opt_res = xa_be_a64_compile_mod_packed_par(opt_fns, merged_lbls, opt_dm, cmod1p, nullptr, nullptr);
      const auto opt_pl = [&]() -> AlVal {
        if (al_truthy(xa_air_err_p(opt_res))) {
          throw std::runtime_error(al_str(al_tail(opt_res)));
        } else {
          return al_tail(opt_res);
        }
      }();
      const auto opt_chunks = al_nth(int64_t{0}, opt_pl);
      const auto cmod2 = xa_be_a64_cmod_reset_code(al_nth(int64_t{1}, opt_pl));
      const auto st_a64_0 = [&]() -> AlVal {
        if (al_truthy(has_st_put)) {
          return sexp(
            sexp(al_sym("lbl"), "rt_b_recv_stash_put"),
            sexp(al_sym("b"), "rt_acr_recv_stash_put")
          );
        } else {
          return nullptr;
        }
      }();
      const auto st_a64 = [&]() -> AlVal {
        if (al_truthy(has_st_take)) {
          return xa_append_fast(
            st_a64_0,
            sexp(
              sexp(al_sym("lbl"), "rt_b_recv_stash_take"),
              sexp(al_sym("b"), "rt_acr_recv_stash_take")
            )
          );
        } else {
          return st_a64_0;
        }
      }();
      const auto asm_chunk = xa_be_a64_stream_finish_chunk(
        xa_be_a64_stream_add_fn_ir(
          xa_append_fast(st_a64, xa_acr_shake_asm(a64_asm_ir, al_sym("lbl"), shaken)),
          int64_t{0},
          xa_be_a64_stream_new(int64_t{0}, nullptr)
        )
      );
      const auto ipr = xa_be_a64_init_program_ir(cmod2, top_fn, fn_lbl_map);
      const auto modf = al_head(ipr);
      const auto init_ir = al_tail(ipr);
      const auto bclo_refs_f = xa_be_a64_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(nullptr, modf));
      const auto jit_stubs = xa_be_a64_unused_jit_cli_stubs(rt_mod);
      const auto pfx_ir = xa_append_fast(
        xa_acr_a64_gc_run_gate(xa_be_a64_trampoline_ir(), nullptr, nullptr),
        jit_stubs
      );
      const auto pfx_chunk = xa_be_a64_stream_finish_chunk(
        xa_be_a64_stream_add_fn_ir(
          pfx_ir,
          int64_t{0},
          xa_be_a64_stream_new(int64_t{0}, nullptr)
        )
      );
      const auto init_chunk = xa_be_a64_stream_finish_chunk(
        xa_be_a64_stream_add_fn_ir(
          init_ir,
          int64_t{0},
          xa_be_a64_stream_new(int64_t{0}, nullptr)
        )
      );
      const auto code_chunks = al_cons(pfx_chunk, xa_append_fast(
        rt_chunks,
        xa_append_fast(
          opt_chunks,
          al_cons(asm_chunk, xa_append_fast(u_chunks, al_cons(init_chunk, top_chunks)))
        )
      ));
      const auto rt_data = xa_be_a64_rt_data_for_opts(bclo_refs_f, nullptr);
      const auto data_split = xa_acr_uring_split_data(data_norm);
      const auto acr_data = al_cons(al_list(al_sym("align8")), xa_be_a64_x86data_to_a64_loop(
        xa_acr_a64_patch_max_frame(al_head(data_split), mf, nullptr),
        nullptr
      ));
      const auto udata = xa_be_a64_x86data_to_a64_loop(
        xa_append_fast(xa_build_user_data(modf), al_tail(data_split)),
        nullptr
      );
      return xa_dwarf_a64_link(modf, code_chunks, rt_data, xa_append_fast(acr_data, udata), nullptr);
    }
  }
}

/// Compile user Alien forms with the preemptive AArch64 ACR runtime at -O1 into a packed ELF64.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_elf_packed(auto forms) {
  return xa_acr_compile_user_forms_a64(forms, nullptr, true, "all", nullptr, nullptr);
}

/// Compile user Alien forms with the preemptive AArch64 ACR runtime at -O2 into a packed ELF64.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_elf_o2_packed(auto forms) {
  return xa_acr_compile_user_forms_a64(forms, true, true, "all", nullptr, nullptr);
}

/// Compile user Alien forms with the cooperative (no-preempt ablation) AArch64 ACR runtime at -O1.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_elf_coop_packed(auto forms) {
  return xa_acr_compile_user_forms_a64(forms, nullptr, nullptr, "all", nullptr, nullptr);
}

/// Options entry of the AArch64 ACR ELF build, with the arguments of `xa-acr-compile-elf-opts`; `-g` flags the module
/// `:dbg` as the stock AArch64 `-g` build does and returns the ELF bytes with DWARF 4, AArch64 CFI and `.symtab`.
// effects: (!jit !io !fs-ro !try)
[[nodiscard]] AlVal xa_acr_compile_a64_elf_opts(auto forms, auto o2_p, auto preempt_p, auto rt_qos_p, auto caps_str, auto contracts, auto dbg) {
  const auto r = xa_acr_compile_user_forms_a64(
    al_if(al_truthy(rt_qos_p), [&]() { return xa_acr_rt_qos_stamp_forms(forms); }, [&]() { return forms; }),
    o2_p,
    preempt_p,
    al_if(al_is_str(caps_str), [&]() { return caps_str; }, [&]() { return "all"; }),
    contracts,
    (!al_is_null(dbg))
  );
  if (al_is_null(dbg)) {
    return r;
  } else if (al_is_vec(r) && al_eq(al_at_c<0>(r), al_sym("xa-dwarf-capture"))) {
    return xa_dwarf_elf_from_capture(r, dbg, true);
  } else {
    throw std::runtime_error(al_str("-g: internal error: the ACR AArch64 pipeline dropped the debug-info request"));
  }
}

/// Assert that xa-acr-verify-post-ra-cfg-a64 rejects a mutant AArch64 IR list fail-closed.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_a64_st_expect_cfg_err(auto label, auto fn_name, auto ir) {
  const auto r = al_try([=]() -> AlVal {
    return xa_acr_verify_post_ra_cfg_a64(fn_name, ir);
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    throw std::runtime_error(al_str(al_cat("acr-a64-selftest: expected CFG reject for ", label, ", but passed")));
  } else {
    return true;
  }
}

/// Like xa-acr-a64-st-expect-cfg-err, verifying with the exact jump-table map jm and requiring an acr-cfg-a64 reject
/// whose message contains needle.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_a64_st_expect_cfg_err_jt(auto label, auto fn_name, auto ir, auto jm, auto needle) {
  const auto r = al_try([=]() -> AlVal {
    return xa_acr_verify_post_ra_cfg_a64_opts(fn_name, ir, jm);
  });
  if (al_eq(al_at_c<0>(r), al_sym("err")) &&
    al_truthy(xa_acr_a64_starts_with_p(al_at_c<1>(r), "acr-cfg-a64:")) &&
    (al_string_find(al_at_c<1>(r), needle, int64_t{0}) >= int64_t{0})) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("acr-a64-selftest: expected CFG reject containing \"", needle, "\" for ", label, ": ", al_format_sexp(r))));
  }
}

/// Lower optional ACR routines for target td and verify AIR together with PAL routines when td uses PAL syscall bridges.
// local
[[nodiscard]] AlVal xa_acr_a64_lower_and_verify_opt(auto man, auto opt_data, auto opt_rforms, auto merged_sigs, auto td) {
  const auto opt_fns0 = xa_air_rt_lower_routines(opt_rforms, td, merged_sigs);
  const auto pal_fns = al_if(al_truthy(xa_air_rt_target_pal_sys_p(td)), [&]() { return xa_air_rt_lower_routines(xa_air_rt_pal_routines(), td, merged_sigs); }, [&]() { return nullptr; });
  const auto all_fns = xa_air_l_fix_effects_opts(xa_append_fast(opt_fns0, pal_fns), true);
  const auto opt_fns = xa_acr_a64_take_n(all_fns, xa_list_len(opt_fns0), nullptr);
  [[maybe_unused]] const auto _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
  const auto vdata = [&]() -> AlVal {
    if (al_truthy(xa_air_rt_target_pal_sys_p(td))) {
      return xa_append_fast(
        opt_data,
        al_head(xa_air_rt_split_mod_items(
          xa_append_fast(
            xa_air_rt_pal_data(),
            xa_append_fast(xa_air_rt_w1s_data(), xa_air_rt_w2s_data())
          ),
          nullptr,
          nullptr
        ))
      );
    } else {
      return opt_data;
    }
  }();
  const auto vmod = xa_air_mk_mod(xa_acr_man_name(man), vdata, all_fns, al_list("privileged"));
  const auto ver = xa_air_verify_mod_opts(vmod, true);
  if (al_is_null(al_nth(int64_t{0}, ver))) {
    throw std::runtime_error(al_str(al_cat("acr-compile-a64: optional AIR verification failed: ", xa_be_a64_join_errs(al_nth(int64_t{1}, ver)))));
  } else {
    return al_cons(opt_fns, xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, al_list("privileged")));
  }
}

/// Return the first n elements of xs tail-recursively.
// local
[[nodiscard]] AlVal xa_acr_a64_take_n(auto xs, auto n, auto acc) {
  if ((n <= int64_t{0}) || al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_acr_a64_take_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Compile user AIR-L functions to AArch64 IR lists for an ACR object, verifying the post-RA preemption CFG
/// when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
// local
[[nodiscard]] AlVal xa_acr_a64_obj_compile_user(auto funcs, auto fn_lbl_map, auto data_map, auto cmod, auto preempt_p, auto ra_tgt, auto sv_m, auto irs, auto mf) {
  if (al_is_null(funcs)) {
    return al_list(cmod, irs, mf);
  } else {
    const auto afn = al_head(funcs);
    const auto fname = xa_air_fn_name(afn);
    const auto old_data = xa_cmod_xcmdata(cmod);
    const auto res = xa_be_a64_compile_fn_with_tgt_sv(
      afn,
      fn_lbl_map,
      data_map,
      cmod,
      nullptr,
      nullptr,
      ra_tgt,
      sv_m
    );
    if (al_truthy(xa_air_err_p(res))) {
      throw std::runtime_error(al_str(al_tail(res)));
    } else {
      const auto payload = al_tail(res);
      const auto ir_list0 = al_nth(int64_t{0}, payload);
      const auto ir_list = al_if(al_truthy(preempt_p), [&]() { return xa_acr_inline_poll_a64(ir_list0, fname); }, [&]() { return ir_list0; });
      const auto new_cmod = al_nth(int64_t{1}, payload);
      const auto jtbl_map = al_if(al_truthy(preempt_p), [&]() { return xa_acr_a64_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, nullptr, AlMap{}); }, [&]() { return nullptr; });
      (void)(xa_acr_a64_verify_user_ir(fname, ir_list, jtbl_map, preempt_p));
      return xa_acr_a64_obj_compile_user(
        al_tail(funcs),
        fn_lbl_map,
        data_map,
        xa_be_a64_cmod_reset_code(new_cmod),
        preempt_p,
        ra_tgt,
        sv_m,
        al_cons(ir_list, irs),
        xa_acr_a64_max_frame(mf, ir_list)
      );
    }
  }
}

/// Point the AArch64 `<pfx>alien_lib_shutdown` lifecycle wrapper at rt_acr_lib_shutdown when gate-p (every ACR library),
/// which stops and joins every ACR thread before the stock teardown (or fails closed with -1).
[[nodiscard]] AlVal xa_acr_lib_shutdown_gate_a64(auto gate_p, auto ir, auto acc) {
  if (!al_truthy(gate_p)) {
    return ir;
  } else if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(ir), al_list(al_sym("b"), "rt_lib_shutdown"))) {
    return xa_acr_lib_shutdown_gate_a64(
      gate_p,
      al_tail(ir),
      al_cons(al_list(al_sym("b"), "rt_acr_lib_shutdown"), acc)
    );
  } else {
    return xa_acr_lib_shutdown_gate_a64(gate_p, al_tail(ir), al_cons(al_head(ir), acc));
  }
}

/// Validate and resolve a target descriptor for AArch64 ACR .o emission, rejecting unknown and non-AArch64 targets.
[[nodiscard]] AlVal xa_acr_a64_check_obj_target(auto td) {
  const auto td1 = al_if(al_is_str(td), [&]() { return xa_tgt_lookup(td); }, [&]() { return td; });
  if (al_is_null(td1)) {
    throw std::runtime_error(al_str(al_cat("acr-compile-a64-obj: unknown target: ", al_str(td))));
  } else if (!(al_equal(xa_tgt_isa(td1), "aarch64"))) {
    throw std::runtime_error(al_str(al_cat("acr-compile-a64-obj: not an AArch64 target: ", al_str(td))));
  } else if (!(al_truthy(xa_tgt_apple_p(td1)) ||
    al_truthy(xa_tgt_linux_p(td1)) ||
    al_truthy(xa_tgt_android_p(td1)))) {
    throw std::runtime_error(al_str(al_cat("acr-compile-a64-obj: ACR is not supported on target ", xa_tgt_name(td1), " (supported AArch64 ACR targets: aarch64-linux, aarch64-linux-android, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)")));
  } else {
    return td1;
  }
}

/// Compile user Alien forms with the AArch64 ACR runtime into a relocatable .o (Mach-O on Apple with the kqueue
/// reactor, pthread trampoline and zero svc; ELF64 on Linux; ELF64 on Android with the Linux epoll reactor, Bionic
/// pthread_create threads and zero TPIDR_EL0 writes). Mirrors xa-acr-compile-user-forms-a64 (optional
/// routine shaking, post-RA CFG checks, acr_max_frame patch) and xa-obj-finish-a64 (object layout, .bss split);
/// nursery-bytes (--gc-size, xa-obj-main-nursery-bytes-td) sizes the main TC nursery of a non-library entry point.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_obj_td(auto forms, auto td, auto o2_p, auto preempt_p, auto lib_p, auto lib_pfx, auto nursery_bytes) {
  return xa_acr_compile_a64_obj_td_fpc(
    forms,
    td,
    o2_p,
    preempt_p,
    lib_p,
    lib_pfx,
    nursery_bytes,
    nullptr
  );
}

/// `xa-acr-compile-a64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_compile_a64_obj_td_fpc(auto forms, auto td, auto o2_p, auto preempt_p, auto lib_p, auto lib_pfx, auto nursery_bytes, auto fp_contract) {
  const auto td0 = xa_acr_a64_check_obj_target(td);
  const auto td1 = xa_acr_lib_td(td0, al_or(lib_p, [&]() -> AlVal { return xa_tgt_ios_p(td0); }));
  const auto apple_p = xa_tgt_apple_p(td1);
  const auto android_p = xa_tgt_android_p(td1);
  const auto pthread_p = al_or(apple_p, [&]() -> AlVal { return android_p; });
  const auto lib_p1 = al_or(lib_p, [&]() -> AlVal { return xa_tgt_ios_p(td1); });
  const auto pfx = al_if(al_is_str(lib_pfx), [&]() { return lib_pfx; }, [&]() { return ""; });
  const auto s1 = xa_air_m4b_stage1_user_mt_fpc(
    forms,
    "all",
    true,
    true,
    o2_p,
    xa_mt_opts_mk_cli(td1, true, lib_p1, pfx, nullptr, nullptr, xa_be_a64_cli_lse_p()),
    preempt_p,
    fp_contract
  );
  const auto top_fn = al_nth(int64_t{0}, s1);
  const auto fn_lbl_map0 = al_nth(int64_t{1}, s1);
  const auto cmod0b = al_nth(int64_t{2}, s1);
  const auto data_map = al_nth(int64_t{3}, s1);
  const auto lmod0 = al_nth(int64_t{4}, s1);
  const auto uses_jit_p = al_nth(int64_t{5}, s1);
  const auto bclo_refs0 = al_nth(int64_t{6}, s1);
  if (al_truthy(uses_jit_p)) {
    throw std::runtime_error(al_str("acr-compile-a64-obj: JIT-host compilation is not supported by the ACR runtime"));
  } else {
    const auto pass_res = xa_acr_audit_and_rewrite_mod(lmod0, cmod0b, bclo_refs0, preempt_p);
    const auto lmod1 = al_nth(int64_t{0}, pass_res);
    const auto bclo_refs1 = al_nth(int64_t{1}, pass_res);
    const auto fn_lbl_map = xa_acr_all_bclo_fn_lbls(fn_lbl_map0);
    const auto a64_asm_ir = xa_acr_a64_full_asm_ir_for(td1);
    const auto man = xa_acr_a64_manifest_for(a64_asm_ir, td1);
    const auto manifest = xa_acr_prepare_manifest(man);
    const auto stock_raw = al_tail(manifest);
    const auto vr = al_head(manifest);
    if (!al_truthy(xa_acr_ok_p(vr))) {
      throw std::runtime_error(al_str(al_tail(vr)));
    } else if (!al_is_null(xa_acr_man_bridge_map(man))) {
      throw std::runtime_error(al_str("acr-compile-a64-obj: unexpected bridge-map in bundled AArch64 ACR runtime manifest"));
    } else {
      const auto vv = al_tail(vr);
      const auto opt_data = al_nth(int64_t{0}, vv);
      const auto opt_rforms0 = al_nth(int64_t{1}, vv);
      const auto opt_sigs = al_nth(int64_t{2}, vv);
      const auto opt_lbls = al_nth(int64_t{3}, vv);
      const auto data_norm0 = al_nth(int64_t{5}, vv);
      const auto user_lfuncs = xa_air_mod_funcs(lmod1);
      const auto u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, nullptr);
      const auto opt_user_refs = xa_acr_lib_user_refs(
        lib_p1,
        xa_acr_add_core_opt_roots(
          preempt_p,
          al_if(al_is_null(bclo_refs1), [&]() { return u_refs0; }, [&]() { return xa_rev_prepend(bclo_refs1, u_refs0); })
        )
      );
      const auto asm_opt_refs = xa_acr_scan_a64_asm_refs(a64_asm_ir, nullptr);
      const auto shaken = xa_acr_shake_opt_bundle(
        opt_rforms0,
        data_norm0,
        asm_opt_refs,
        opt_user_refs,
        fn_lbl_map,
        td1
      );
      const auto opt_rforms = al_nth(int64_t{0}, shaken);
      const auto data_norm = al_nth(int64_t{1}, shaken);
      const auto merged_sigs = xa_acr_merge_map(opt_sigs, al_nth(int64_t{2}, stock_raw));
      const auto merged_lbls = xa_acr_lib_lbls(lib_p1, xa_acr_merge_map(opt_lbls, al_nth(int64_t{3}, stock_raw)));
      const auto lv_pr = xa_acr_a64_lower_and_verify_opt(man, opt_data, opt_rforms, merged_sigs, td1);
      const auto opt_fns = al_head(lv_pr);
      const auto opt_lmod = al_tail(lv_pr);
      const auto cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b);
      const auto ra_tgt = xa_air_ra_target_a64();
      const auto sv_m = xa_be_a64_compute_sv_lbls(user_lfuncs, fn_lbl_map);
      const auto ur = xa_acr_a64_obj_compile_user(
        user_lfuncs,
        fn_lbl_map,
        data_map,
        cmod0p,
        preempt_p,
        ra_tgt,
        sv_m,
        nullptr,
        int64_t{0}
      );
      const auto cmod0c = al_nth(int64_t{0}, ur);
      const auto u_irs = al_reverse(al_nth(int64_t{1}, ur));
      const auto mf = al_nth(int64_t{2}, ur);
      const auto bclo_tbl = xa_air_rt_bclo_table();
      const auto bclo_refs2 = xa_be_a64_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c));
      const auto bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, nullptr);
      const auto u_refs1 = xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0);
      const auto asm_refs = xa_acr_rt_stock_asm_refs();
      const auto u_refs = al_if(al_is_null(asm_refs), [&]() { return u_refs1; }, [&]() { return xa_append_fast(asm_refs, u_refs1); });
      const auto ffi = xa_cmod_ffi(cmod0b);
      const auto exts = al_if(al_is_pair(ffi), [&]() { return al_head(ffi); }, [&]() { return nullptr; });
      const auto exps = al_if(al_is_pair(ffi), [&]() { return al_tail(ffi); }, [&]() { return nullptr; });
      const auto cbs = xa_ffi_collect_callbacks(cmod0b);
      const auto has_ffi = ((!al_is_null(exps)) || (!al_is_null(exts)) || (!al_is_null(cbs)));
      const auto eb_roots = al_if(al_truthy(lib_p1), [&]() { return xa_ffi_eb_rt_roots(); }, [&]() { return nullptr; });
      const auto extra_roots = xa_obj_a64_darwin_main_roots(
        apple_p,
        lib_p1,
        xa_append_fast(
          eb_roots,
          xa_append_fast(u_refs, xa_obj_rt_roots_for(cmod0c, lib_p1, has_ffi, bclo_flbls))
        )
      );
      const auto rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts(td1, nullptr, extra_roots, nullptr);
      const auto rt_mod = al_head(rt_pr);
      const auto rt_fn_lbl_map = xa_acr_lib_rt_lbls(lib_p1, merged_lbls, al_tail(rt_pr));
      const auto bclo_refs3 = xa_be_a64_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c));
      const auto rt_mod_data = xa_air_mod_data(rt_mod);
      const auto rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, AlMap{});
      const auto cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c);
      const auto pswap = xa_obj_a64_apple_pthread_swap(pthread_p, xa_air_mod_funcs(rt_mod));
      const auto rt_fns = al_head(pswap);
      const auto rr = xa_obj_a64_compile_fns(rt_fns, rt_fn_lbl_map, rt_dm, cmod0r, ra_tgt, nullptr);
      const auto cmod1 = al_head(rr);
      const auto rt_irs = al_tail(rr);
      const auto opt_dm = xa_be_a64_build_data_map_loop(opt_data, AlMap{});
      const auto cmod1p = xa_air_preintern_data_loop(opt_data, cmod1);
      const auto or1 = xa_obj_a64_compile_fns(opt_fns, merged_lbls, opt_dm, cmod1p, ra_tgt, nullptr);
      const auto cmod2 = al_head(or1);
      const auto opt_irs = al_tail(or1);
      const auto ipr = xa_be_a64_init_program_ir(cmod2, top_fn, fn_lbl_map);
      const auto modf = al_head(ipr);
      const auto init_ir = al_tail(ipr);
      const auto bclo_refs_f = xa_be_a64_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(nullptr, modf));
      const auto tramp_ir = xa_append_fast(
        xa_acr_a64_gc_run_gate(
          xa_obj_a64_rt_tramps(pthread_p, al_or(lib_p1, [&]() -> AlVal { return has_ffi; })),
          nullptr,
          nullptr
        ),
        al_tail(pswap)
      );
      const auto exp_ir = xa_obj_a64_emit_tramps_indexed(
        exps,
        pfx,
        td1,
        fn_lbl_map,
        lib_p1,
        nullptr,
        xa_be_a64_use_lse_p(cmod0b),
        nullptr
      );
      const auto cb_ir = xa_be_a64_emit_callback_tramps_lse(
        cbs,
        lib_p1,
        td1,
        fn_lbl_map,
        xa_be_a64_use_lse_p(cmod0b)
      );
      const auto sa_p = xa_obj_sa_anchor_p(lib_p1, exps, cbs);
      const auto main_ir0 = [&]() -> AlVal {
        if (al_truthy(lib_p1)) {
          return nullptr;
        } else if (al_truthy(apple_p)) {
          return xa_be_a64_emit_darwin_main_sized(xa_obj_pick_entry_lbl(fn_lbl_map), td1, nursery_bytes);
        } else {
          return xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(fn_lbl_map), nursery_bytes);
        }
      }();
      const auto entry_ir = [&]() -> AlVal {
        if (al_truthy(lib_p1)) {
          return xa_acr_lib_shutdown_gate_a64(true, xa_be_a64_emit_lib_lifecycle_wrappers(pfx), nullptr);
        } else if (al_truthy(sa_p)) {
          return xa_obj_a64_sa_anchor_main(main_ir0);
        } else {
          return main_ir0;
        }
      }();
      const auto code_all = xa_obj_flatten_irs_rev(
        al_list(
          entry_ir,
          exp_ir,
          cb_ir,
          tramp_ir,
          al_if(al_truthy(apple_p), [&]() { return nullptr; }, [&]() { return xa_be_a64_emit_pthread_start_tramp(); }),
          a64_asm_ir,
          xa_obj_flatten_irs_rev(rt_irs, nullptr),
          xa_obj_flatten_irs_rev(opt_irs, nullptr),
          xa_obj_flatten_irs_rev(u_irs, nullptr),
          init_ir
        ),
        nullptr
      );
      const auto rt_split = xa_rt_bss_split(
        xa_append_fast(
          xa_be_a64_rt_data_for_opts_tgt(bclo_refs_f, nullptr, td1, nullptr),
          xa_be_a64_rt_data_pal(apple_p)
        ),
        al_sym("lbl"),
        al_sym("zeros")
      );
      const auto data_split = xa_acr_uring_split_data(data_norm);
      const auto acr_data = al_cons(al_list(al_sym("align8")), xa_be_a64_x86data_to_a64_loop(
        xa_acr_a64_patch_max_frame(
          al_head(data_split),
          al_if((mf > int64_t{4096}), [&]() { return mf; }, [&]() { return int64_t{4096}; }),
          nullptr
        ),
        nullptr
      ));
      const auto udata0 = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(modf), nullptr);
      const auto udata = xa_append_fast(
        al_if(al_truthy(sa_p), [&]() { return xa_append_fast(udata0, xa_obj_a64_sa_anchor_data()); }, [&]() { return udata0; }),
        xa_be_a64_x86data_to_a64_loop(al_tail(data_split), nullptr)
      );
      const auto data_all = xa_append_fast(al_head(rt_split), xa_append_fast(acr_data, udata));
      const auto exp_csyms = xa_obj_export_c_syms(exps, nullptr);
      const auto gdefs = al_if(al_truthy(lib_p1), [&]() { return xa_append_fast(xa_ffi_lifecycle_names_for_tgt(pfx, td1), exp_csyms); }, [&]() { return al_cons("main", exp_csyms); });
      const auto opts = al_list(
        al_cons(al_sym("lib-p"), lib_p1),
        al_cons(al_sym("lib-pfx"), pfx),
        al_cons(al_sym("minos"), nullptr),
        al_cons(al_sym("sdk"), nullptr),
        al_cons(al_sym("bss-lbls"), al_tail(al_tail(rt_split)))
      );
      const auto bundle = xa_be_a64_emit_obj_bundle(
        code_all,
        data_all,
        al_head(al_tail(rt_split)),
        gdefs,
        nullptr,
        td1,
        opts
      );
      const auto acr_exts = xa_air_rt_pal_ext_names_loop(opt_rforms0, al_list("madvise", "_exit"));
      [[maybe_unused]] const auto _xchk = xa_obj_check_exts(
        xa_obj_b_exts(bundle),
        xa_obj_str_set_loop(acr_exts, xa_obj_allowed_exts_td(exts, td1))
      );
      return al_cons(al_if(al_truthy(apple_p), [&]() { return xa_obj_macho_emit(bundle); }, [&]() { return xa_obj_elf_emit(bundle); }), ffi);
    }
  }
}

/// CLI entrypoint compiling an AArch64 ACR source file to a relocatable .o (e.g. Apple Mach-O with kqueue reactor);
/// --gc-size sets the entry point's main nursery (16 KiB aligned on Apple).
// effects: (!io !fs !try !jit)
[[nodiscard]] AlVal xa_acr_compile_a64_obj_cli() {
  const auto av = xa_obj_cli_after_dd(al_sys_argv());
  const auto defaults = al_put(al_put(AlMap{}, "target", "aarch64-apple-darwin"), "lib-prefix", "");
  const auto opts = xa_obj_cli_parse(av, defaults);
  const auto tgt = al_get(opts, "target");
  const auto out_obj = al_get(opts, "out-obj");
  const auto file_path = al_get(opts, "file");
  const auto lib_p = (!(al_is_null(al_get(opts, "lib"))));
  const auto lib_pfx = al_get(opts, "lib-prefix");
  const auto o2 = al_get(opts, "o2");
  [[maybe_unused]] const auto _chk1 = [&]() -> AlVal {
    if (al_is_str(out_obj) && (al_len(out_obj) > int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str("xa-acr-compile-a64-obj-cli: missing --out-obj <path.o>"));
    }
  }();
  [[maybe_unused]] const auto _chk2 = [&]() -> AlVal {
    if (al_is_str(file_path) && (al_len(file_path) > int64_t{0})) {
      return true;
    } else {
      throw std::runtime_error(al_str("xa-acr-compile-a64-obj-cli: missing --file <path.aln>"));
    }
  }();
  [[maybe_unused]] const auto _chk_ltc = [&]() -> AlVal {
    if (!(al_is_null(al_get(opts, "lib-tc")))) {
      throw std::runtime_error(al_str(al_cat("Target error: --acr cannot be combined with --lib-tc=", al_get(opts, "lib-tc"))));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _chk_w64 = [&]() -> AlVal {
    if (al_truthy(al_get(opts, "win64-leaf-tier2"))) {
      throw std::runtime_error(al_str("Target error: --acr cannot be combined with --win64-leaf-tier2"));
    } else {
      return true;
    }
  }();
  [[maybe_unused]] const auto _chk3 = xa_acr_a64_check_obj_target(tgt);
  const auto forms = xa_obj_read_forms_loop(al_list(file_path), nullptr);
  return xa_acr_obj_write_outputs(
    opts,
    out_obj,
    xa_acr_compile_a64_obj_td_fpc(
      forms,
      _chk3,
      o2,
      true,
      lib_p,
      lib_pfx,
      xa_obj_main_nursery_bytes_td(al_get(opts, "gc-size"), _chk3),
      al_get(opts, "fp-contract")
    )
  );
}

/// Check that an AArch64 ASM IR list contains zero raw svc instructions.
// local
[[nodiscard]] AlVal xa_acr_a64_ir_has_svc_p(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) && al_eq(al_head(al_head(ir)), al_sym("svc"))) {
    return true;
  } else {
    return xa_acr_a64_ir_has_svc_p(al_tail(ir));
  }
}

/// True when AArch64 ASM IR contains an `msr TPIDR_EL0` or an svc preceded by `movz x8, #n` for n in nums.
// local
[[nodiscard]] AlVal xa_acr_a64_ir_bad_android_p(auto ir, auto nums, auto prev) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_is_pair(al_head(ir)) && al_eq(al_head(al_head(ir)), al_sym("msr-tpidr"))) {
    return true;
  } else if (al_is_pair(al_head(ir)) &&
    al_eq(al_head(al_head(ir)), al_sym("svc")) &&
    al_is_pair(prev) &&
    al_eq(al_head(prev), al_sym("movz")) &&
    al_equal(al_nth(int64_t{1}, prev), int64_t{8}) &&
    (!(al_is_null(al_member(al_nth(int64_t{2}, prev), nums))))) {
    return true;
  } else {
    return xa_acr_a64_ir_bad_android_p(al_tail(ir), nums, al_head(ir));
  }
}

/// Check that Android uses permitted instructions and passes manifest and AIR verification.
// local
[[nodiscard]] AlVal xa_acr_a64_st_android() {
  const auto and_td = xa_tgt_lookup("aarch64-linux-android");
  const auto and_asm_ir = xa_acr_a64_full_asm_ir_for(and_td);
  [[maybe_unused]] const auto _and_ir = [&]() -> AlVal {
    if (al_truthy(xa_acr_a64_ir_bad_android_p(
      and_asm_ir,
      al_list(
        int64_t{220},
        int64_t{435},
        int64_t{425},
        int64_t{426},
        int64_t{427},
        int64_t{441}
      ),
      nullptr
    ))) {
      throw std::runtime_error(al_str("acr-a64-selftest: Android ACR ASM IR writes TPIDR_EL0 or issues a seccomp-blocked svc"));
    } else {
      return true;
    }
  }();
  const auto and_man = xa_acr_a64_manifest_for(and_asm_ir, and_td);
  const auto and_vr = xa_acr_validate_manifest(and_man);
  [[maybe_unused]] const auto _and_ok = [&]() -> AlVal {
    if (!al_truthy(xa_acr_ok_p(and_vr))) {
      throw std::runtime_error(al_str(al_cat("acr-a64-selftest: Android manifest failed: ", al_tail(and_vr))));
    } else {
      const auto avv = al_tail(and_vr);
      const auto araw = xa_air_rt_full_raw_and_lbl_map();
      const auto asigs = xa_acr_merge_map(al_nth(int64_t{2}, avv), al_nth(int64_t{2}, araw));
      [[maybe_unused]] const auto _alv = xa_acr_a64_lower_and_verify_opt(
        and_man,
        al_nth(int64_t{0}, avv),
        al_nth(int64_t{1}, avv),
        asigs,
        and_td
      );
      return true;
    }
  }();
  return _and_ok;
}

/// Check that Darwin uses no svc instructions and passes manifest and AIR verification.
// local
[[nodiscard]] AlVal xa_acr_a64_st_darwin() {
  const auto darwin_td = xa_tgt_lookup("aarch64-apple-darwin");
  const auto darwin_asm_ir = xa_acr_a64_full_asm_ir_for(darwin_td);
  [[maybe_unused]] const auto _no_svc = [&]() -> AlVal {
    if (al_truthy(xa_acr_a64_ir_has_svc_p(darwin_asm_ir))) {
      throw std::runtime_error(al_str("acr-a64-selftest: Apple ACR ASM IR must contain zero svc instructions"));
    } else {
      return true;
    }
  }();
  const auto darwin_man = xa_acr_a64_manifest_for(darwin_asm_ir, darwin_td);
  const auto darwin_vr = xa_acr_validate_manifest(darwin_man);
  [[maybe_unused]] const auto _d_ok = [&]() -> AlVal {
    if (!al_truthy(xa_acr_ok_p(darwin_vr))) {
      throw std::runtime_error(al_str(al_cat("acr-a64-selftest: Darwin manifest failed: ", al_tail(darwin_vr))));
    } else {
      const auto dvv = al_tail(darwin_vr);
      const auto stock_raw = xa_air_rt_full_raw_and_lbl_map();
      const auto dsigs = xa_acr_merge_map(al_nth(int64_t{2}, dvv), al_nth(int64_t{2}, stock_raw));
      [[maybe_unused]] const auto _dlv = xa_acr_a64_lower_and_verify_opt(
        darwin_man,
        al_nth(int64_t{0}, dvv),
        al_nth(int64_t{1}, dvv),
        dsigs,
        darwin_td
      );
      return true;
    }
  }();
  return _d_ok;
}

/// Check that polled CFGs verify and that poll bypasses fail closed.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_a64_st_cfg_cases() {
  const auto pos_ir = al_list(
    al_list(al_sym("lbl"), "f_pos"),
    al_list(al_sym("bl"), "rt_acr_poll"),
    al_list(al_sym("lbl"), ".Lloop"),
    al_list(al_sym("bl"), "rt_acr_poll"),
    al_list(al_sym("subs-i"), int64_t{0}, int64_t{0}, int64_t{1}),
    al_list(al_sym("bcond"), "gt", ".Lloop"),
    al_list(al_sym("ret"))
  );
  const auto p_ok = xa_acr_verify_post_ra_cfg_a64("f_pos", pos_ir);
  [[maybe_unused]] const auto _m1 = xa_acr_a64_st_expect_cfg_err(
    "poll-free-loop",
    "f_bad_loop",
    al_list(
      al_list(al_sym("lbl"), "f_bad_loop"),
      al_list(al_sym("bl"), "rt_acr_poll"),
      al_list(al_sym("lbl"), ".Lloop"),
      al_list(al_sym("subs-i"), int64_t{0}, int64_t{0}, int64_t{1}),
      al_list(al_sym("bcond"), "gt", ".Lloop"),
      al_list(al_sym("ret"))
    )
  );
  [[maybe_unused]] const auto _m2 = xa_acr_a64_st_expect_cfg_err(
    "unpolled-tail",
    "f_bad_tail",
    al_list(al_list(al_sym("lbl"), "f_bad_tail"), al_list(al_sym("b"), "other_fn"))
  );
  [[maybe_unused]] const auto _m3 = xa_acr_a64_st_expect_cfg_err(
    "shield-bypass-dead-edge-into-pad",
    "f_shield",
    al_list(
      al_list(al_sym("lbl"), "f_shield"),
      al_list(al_sym("adr-lbl"), int64_t{0}, int64_t{90000002}),
      al_list(al_sym("bl"), "rt_acr_poll"),
      al_list(al_sym("ret")),
      al_list(al_sym("lbl"), int64_t{90000001}),
      al_list(al_sym("b"), int64_t{90000002}),
      al_list(al_sym("lbl"), int64_t{90000002}),
      al_list(al_sym("b"), "other_fn")
    )
  );
  [[maybe_unused]] const auto _m4 = xa_acr_a64_st_expect_cfg_err(
    "polled-edge-into-pad",
    "f_polled_pad",
    al_list(
      al_list(al_sym("lbl"), "f_polled_pad"),
      al_list(al_sym("adr-lbl"), int64_t{0}, int64_t{90000002}),
      al_list(al_sym("bl"), "rt_acr_poll"),
      al_list(al_sym("b"), int64_t{90000002}),
      al_list(al_sym("lbl"), int64_t{90000002}),
      al_list(al_sym("b"), "other_fn")
    )
  );
  const auto m5_ir = al_list(
    al_list(al_sym("lbl"), "f_jt_missing"),
    al_list(al_sym("bl"), "rt_acr_poll"),
    al_list(al_sym("lbl"), ".Ldisp"),
    al_list(al_sym("adr-lbl"), int64_t{16}, "xjtbl_9"),
    al_list(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
    al_list(al_sym("br"), int64_t{16}),
    al_list(al_sym("lbl"), "xjta_1"),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "xjtb_2"),
    al_list(al_sym("b"), ".Ldisp")
  );
  [[maybe_unused]] const auto _m5 = xa_acr_a64_st_expect_cfg_err_jt(
    "jtbl-missing-table",
    "f_jt_missing",
    m5_ir,
    xa_sb_put("xjtbl_1", al_list("xjtb_2"), AlMap{}),
    "missing from .data metadata"
  );
  [[maybe_unused]] const auto _m5e = xa_acr_a64_st_expect_cfg_err_jt(
    "jtbl-missing-table-empty-map",
    "f_jt_missing",
    m5_ir,
    AlMap{},
    "missing from .data metadata"
  );
  const auto dt_ok = xa_acr_verify_post_ra_cfg_a64(
    "f_dead_tramp",
    al_list(
      al_list(al_sym("lbl"), "f_dead_tramp"),
      al_list(al_sym("bl"), "rt_acr_poll"),
      al_list(al_sym("subs-i"), int64_t{0}, int64_t{0}, int64_t{7}),
      al_list(al_sym("bcond"), "ne", int64_t{90000040}),
      al_list(al_sym("b"), int64_t{90000042}),
      al_list(al_sym("lbl"), int64_t{90000039}),
      al_list(al_sym("b"), int64_t{90000040}),
      al_list(al_sym("lbl"), int64_t{90000042}),
      al_list(al_sym("b"), "other_fn"),
      al_list(al_sym("lbl"), int64_t{90000040}),
      al_list(al_sym("bl"), "rt_b_map_get_raw"),
      al_list(al_sym("b"), int64_t{90000042})
    )
  );
  const auto jt_ok = xa_acr_verify_post_ra_cfg_a64_opts(
    "f_jt",
    al_list(
      al_list(al_sym("lbl"), "f_jt"),
      al_list(al_sym("bl"), "rt_acr_poll"),
      al_list(al_sym("adr-lbl"), int64_t{16}, "xjtbl_1"),
      al_list(al_sym("ldr-rx"), int64_t{16}, int64_t{16}, int64_t{0}, int64_t{1}),
      al_list(al_sym("br"), int64_t{16}),
      al_list(al_sym("lbl"), "xjtb_2"),
      al_list(al_sym("b"), "other_fn"),
      al_list(al_sym("lbl"), "xjtb_3"),
      al_list(al_sym("ret"))
    ),
    xa_sb_put("xjtbl_1", al_list("xjtb_2", "xjtb_3"), AlMap{})
  );
  if (!(al_is_pair(p_ok) &&
    al_truthy(al_head(p_ok)) &&
    al_is_pair(dt_ok) &&
    al_truthy(al_head(dt_ok)) &&
    al_is_pair(jt_ok) &&
    al_truthy(al_head(jt_ok)))) {
    throw std::runtime_error(al_str("acr-a64-selftest: positive CFG check failed"));
  } else {
    return true;
  }
}

/// Check frame-byte accounting, max-frame patching, and object target acceptance.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_a64_st_frame_guard() {
  const auto fg_ir = al_list(
    al_list(al_sym("lbl"), "xfn_fg"),
    al_list(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    al_list(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    al_list(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    al_list(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    al_list(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{4095}),
    al_list(al_sym("sub-i12"), int64_t{31}, int64_t{31}, int64_t{2}),
    al_list(al_sym("bl"), "rt_acr_poll"),
    al_list(al_sym("ret"))
  );
  const auto fb = xa_acr_a64_user_frame_bytes(fg_ir, int64_t{16});
  const auto expected_fb = (int64_t{16} + (int64_t{16} + (int64_t{4095} + int64_t{8192})));
  const auto mf = xa_acr_a64_max_frame(
    xa_acr_a64_max_frame(int64_t{0}, fg_ir),
    al_list(al_list(al_sym("ret")))
  );
  const auto dn = xa_norm_insts(xa_acr_rt_data_ir());
  const auto pd = xa_acr_a64_patch_max_frame(dn, int64_t{54321}, nullptr);
  const auto miss = al_try([=]() -> AlVal {
    return xa_acr_a64_patch_max_frame(
      al_list(al_list(int64_t{0}, "acr_other"), al_list(int64_t{46}, int64_t{0})),
      int64_t{1},
      nullptr
    );
  });
  const auto miss_nil = al_try([=]() -> AlVal {
    return xa_acr_a64_patch_max_frame(nullptr, int64_t{1}, nullptr);
  });
  const auto bad_q = al_try([=]() -> AlVal {
    return xa_acr_a64_patch_max_frame(
      al_list(al_list(int64_t{0}, "acr_max_frame"), al_list(int64_t{0}, "other")),
      int64_t{1},
      nullptr
    );
  });
  const auto bad_ext = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("sub-ext"), int64_t{31}, int64_t{31}, int64_t{16})),
      int64_t{16}
    );
  });
  const auto bad_aext = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("add-ext"), int64_t{31}, int64_t{31}, int64_t{16})),
      int64_t{16}
    );
  });
  const auto bad_subr = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("sub-r"), int64_t{31}, int64_t{31}, int64_t{16})),
      int64_t{16}
    );
  });
  const auto bad_subsi = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("subs-i"), int64_t{31}, int64_t{31}, int64_t{16})),
      int64_t{16}
    );
  });
  const auto bad_subsi12 = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("subs-i12"), int64_t{31}, int64_t{31}, int64_t{1})),
      int64_t{16}
    );
  });
  const auto bad_flt = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, 0.5)),
      int64_t{16}
    );
  });
  const auto bad_neg = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{-16})),
      int64_t{16}
    );
  });
  const auto bad_ovf = al_try([=]() -> AlVal {
    return xa_acr_a64_user_frame_bytes(
      al_list(al_list(al_sym("sub-i12"), int64_t{31}, int64_t{31}, int64_t{1})),
      int64_t{1073741824}
    );
  });
  const auto ok_and = al_try([=]() -> AlVal {
    return xa_acr_a64_check_obj_target("aarch64-linux-android");
  });
  const auto ok_and2 = al_try([=]() -> AlVal {
    return xa_acr_a64_check_obj_target("arm64-android");
  });
  const auto bad_x64 = al_try([=]() -> AlVal {
    return xa_acr_a64_check_obj_target("x86-64-linux");
  });
  const auto bad_wasm = al_try([=]() -> AlVal {
    return xa_acr_a64_check_obj_target("wasm32-wasi");
  });
  if (!(al_is_vec(ok_and) &&
    al_eq(al_at_c<0>(ok_and), al_sym("ok")) &&
    al_truthy(xa_tgt_android_p(al_at_c<1>(ok_and))))) {
    throw std::runtime_error(al_str("acr-a64-selftest: aarch64-linux-android rejected by xa-acr-a64-check-obj-target"));
  } else if (!(al_is_vec(ok_and2) &&
    al_eq(al_at_c<0>(ok_and2), al_sym("ok")) &&
    al_truthy(xa_tgt_android_p(al_at_c<1>(ok_and2))))) {
    throw std::runtime_error(al_str("acr-a64-selftest: arm64-android alias rejected by xa-acr-a64-check-obj-target"));
  } else if (al_is_vec(bad_x64) && al_eq(al_at_c<0>(bad_x64), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: x86-64-linux accepted by xa-acr-a64-check-obj-target"));
  } else if (al_is_vec(bad_wasm) && al_eq(al_at_c<0>(bad_wasm), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: wasm32-wasi accepted by xa-acr-a64-check-obj-target"));
  } else if (!(al_equal(fb, expected_fb))) {
    throw std::runtime_error(al_str(al_cat("acr-a64-selftest: frame bytes ", al_cat(al_str(fb), al_cat(" != ", al_str(expected_fb))))));
  } else if (!(al_equal(mf, expected_fb))) {
    throw std::runtime_error(al_str(al_cat("acr-a64-selftest: max frame ", al_cat(al_str(mf), al_cat(" != ", al_str(expected_fb))))));
  } else if (!(al_truthy(xa_acr_c_quad_after_p(pd, "acr_max_frame", int64_t{54321})))) {
    throw std::runtime_error(al_str("acr-a64-selftest: acr_max_frame was not patched"));
  } else if (al_is_vec(miss) && al_eq(al_at_c<0>(miss), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: missing acr_max_frame label accepted"));
  } else if (al_is_vec(miss_nil) && al_eq(al_at_c<0>(miss_nil), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: nil .data accepted"));
  } else if (al_is_vec(bad_q) && al_eq(al_at_c<0>(bad_q), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: non-quad successor accepted"));
  } else if (al_is_vec(bad_ext) && al_eq(al_at_c<0>(bad_ext), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: dynamic sub-ext sp update accepted"));
  } else if (al_is_vec(bad_aext) && al_eq(al_at_c<0>(bad_aext), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: dynamic add-ext sp update accepted"));
  } else if (al_is_vec(bad_subr) && al_eq(al_at_c<0>(bad_subr), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: dynamic sub-r sp update accepted"));
  } else if (al_is_vec(bad_subsi) && al_eq(al_at_c<0>(bad_subsi), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: dynamic subs-i sp update accepted"));
  } else if (al_is_vec(bad_subsi12) && al_eq(al_at_c<0>(bad_subsi12), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: dynamic subs-i12 sp update accepted"));
  } else if (al_is_vec(bad_flt) && al_eq(al_at_c<0>(bad_flt), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: fractional f64 immediate accepted"));
  } else if (al_is_vec(bad_neg) && al_eq(al_at_c<0>(bad_neg), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: negative sub-i immediate accepted"));
  } else if (al_is_vec(bad_ovf) && al_eq(al_at_c<0>(bad_ovf), al_sym("ok"))) {
    throw std::runtime_error(al_str("acr-a64-selftest: >1GiB frame overflow accepted"));
  } else {
    return true;
  }
}

/// Verify AArch64 inline preemption fast-path acceptance and fail-closed mutation rejection.
// local
// effects: !try
[[nodiscard]] AlVal xa_acr_a64_st_inline_poll() {
  const auto loop_src = al_list(
    al_list(al_sym("lbl"), "xfn_a64_ip"),
    al_list(al_sym("bl"), "rt_acr_poll"),
    al_list(al_sym("lbl"), ".Lhdr"),
    al_list(al_sym("bl"), "rt_acr_poll"),
    al_list(al_sym("subs-i"), int64_t{0}, int64_t{0}, int64_t{1}),
    al_list(al_sym("bcond"), "ne", ".Lhdr"),
    al_list(al_sym("ret"))
  );
  const auto in_ir = xa_acr_inline_poll_a64(loop_src, "a64_ip");
  const auto ok = xa_acr_verify_post_ra_cfg_a64("a64_ip", in_ir);
  if (!(al_is_pair(ok) && al_eq(al_head(ok), true))) {
    throw std::runtime_error(al_str("acr-a64-selftest: valid AArch64 inline poll loop rejected"));
  }
  (void)(xa_acr_a64_st_expect_cfg_err(
    "a64-inline-wrong-off",
    "a64_ip_off",
    al_list(
      al_list(al_sym("lbl"), "xfn_a64_bo"),
      al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{31}),
      al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1}),
      al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("bcond"), "le", ".Lacr_p_0"),
      al_list(al_sym("lbl"), ".Lacr_pr_0"),
      al_list(al_sym("b"), "xfn_other"),
      al_list(al_sym("lbl"), ".Lacr_p_0"),
      al_list(al_sym("bl"), "rt_acr_poll_slow"),
      al_list(al_sym("b"), ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_a64_st_expect_cfg_err(
    "a64-inline-wrong-cc",
    "a64_ip_cc",
    al_list(
      al_list(al_sym("lbl"), "xfn_a64_cc"),
      al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{30}),
      al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1}),
      al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("bcond"), "lt", ".Lacr_p_0"),
      al_list(al_sym("lbl"), ".Lacr_pr_0"),
      al_list(al_sym("b"), "xfn_other"),
      al_list(al_sym("lbl"), ".Lacr_p_0"),
      al_list(al_sym("bl"), "rt_acr_poll_slow"),
      al_list(al_sym("b"), ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_a64_st_expect_cfg_err(
    "a64-inline-wrong-callee",
    "a64_ip_cal",
    al_list(
      al_list(al_sym("lbl"), "xfn_a64_cal"),
      al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{30}),
      al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1}),
      al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("bcond"), "le", ".Lacr_p_0"),
      al_list(al_sym("lbl"), ".Lacr_pr_0"),
      al_list(al_sym("b"), "xfn_other"),
      al_list(al_sym("lbl"), ".Lacr_p_0"),
      al_list(al_sym("bl"), "rt_acr_self"),
      al_list(al_sym("b"), ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_a64_st_expect_cfg_err(
    "a64-inline-missing-str",
    "a64_ip_str",
    al_list(
      al_list(al_sym("lbl"), "xfn_a64_str"),
      al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{30}),
      al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1}),
      al_list(al_sym("bcond"), "le", ".Lacr_p_0"),
      al_list(al_sym("lbl"), ".Lacr_pr_0"),
      al_list(al_sym("b"), "xfn_other"),
      al_list(al_sym("lbl"), ".Lacr_p_0"),
      al_list(al_sym("bl"), "rt_acr_poll_slow"),
      al_list(al_sym("b"), ".Lacr_pr_0")
    )
  ));
  (void)(xa_acr_a64_st_expect_cfg_err(
    "a64-inline-wrong-res",
    "a64_ip_res",
    al_list(
      al_list(al_sym("lbl"), "xfn_a64_res"),
      al_list(al_sym("add-i12"), int64_t{16}, int64_t{28}, int64_t{30}),
      al_list(al_sym("ldr-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("subs-i"), int64_t{17}, int64_t{17}, int64_t{1}),
      al_list(al_sym("str-x"), int64_t{17}, int64_t{16}, int64_t{0}),
      al_list(al_sym("bcond"), "le", ".Lacr_p_0"),
      al_list(al_sym("lbl"), ".Lacr_pr_0"),
      al_list(al_sym("b"), "xfn_other"),
      al_list(al_sym("lbl"), ".Lacr_p_0"),
      al_list(al_sym("bl"), "rt_acr_poll_slow"),
      al_list(al_sym("b"), ".Lother"),
      al_list(al_sym("lbl"), ".Lother"),
      al_list(al_sym("ret"))
    )
  ));
  return true;
}

/// Verify AArch64 ACR manifests and runtime lowering, then check CFG and frame guards.
// effects: (!jit !io !try)
[[nodiscard]] AlVal xa_acr_selftest_a64() {
  (void)(xa_acr_a64_st_android());
  (void)(xa_acr_a64_st_darwin());
  const auto a64_asm_ir = xa_acr_a64_full_asm_ir();
  const auto man = xa_acr_a64_manifest(a64_asm_ir);
  const auto vr = xa_acr_validate_manifest(man);
  if (!al_truthy(xa_acr_ok_p(vr))) {
    throw std::runtime_error(al_str(al_cat("acr-a64-selftest: manifest validation failed: ", al_tail(vr))));
  } else {
    const auto vv = al_tail(vr);
    const auto opt_data = al_nth(int64_t{0}, vv);
    const auto opt_rforms = al_nth(int64_t{1}, vv);
    const auto opt_sigs = al_nth(int64_t{2}, vv);
    const auto stock_raw = xa_air_rt_full_raw_and_lbl_map();
    const auto merged_sigs = xa_acr_merge_map(opt_sigs, al_nth(int64_t{2}, stock_raw));
    const auto opt_fns0 = xa_air_rt_lower_routines(opt_rforms, "aarch64", merged_sigs);
    const auto opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
    [[maybe_unused]] const auto _asm_ok = xa_acr_a64_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
    const auto opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, al_list("privileged"));
    const auto ver = xa_air_verify_mod_opts(opt_lmod, true);
    if (al_is_null(al_nth(int64_t{0}, ver))) {
      throw std::runtime_error(al_str(al_cat("acr-a64-selftest: AIR verify failed: ", xa_be_a64_join_errs(al_nth(int64_t{1}, ver)))));
    } else {
      [[maybe_unused]] const auto _cfg = xa_acr_a64_st_cfg_cases();
      [[maybe_unused]] const auto _ip = xa_acr_a64_st_inline_poll();
      [[maybe_unused]] const auto _frame = xa_acr_a64_st_frame_guard();
      return al_cat("acr-a64-selftest ok (", al_str(xa_list_len(opt_fns)), " aarch64 routines, ", al_str(xa_list_len(xa_acr_man_asm_roots(man))), " asm roots, CFG + frame-guard verified)");
    }
  }
}

