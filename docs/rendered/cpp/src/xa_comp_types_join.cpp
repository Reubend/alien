// [Alien pure view (cpp) | 149 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_gtyp_join_tp_tp(auto d1, auto d2, auto subst);
[[nodiscard]] AlVal xa_gtyp_join_eval_fallback(auto d1, auto d2, auto subst, auto dyn, auto strict_p);
[[nodiscard]] AlVal xa_gtyp_join_het_keep(auto h, auto r, auto subst);
[[nodiscard]] AlVal xa_gtyp_join_cont(auto val, auto kstk, auto dyn, auto n, auto strict_p);
[[nodiscard]] AlVal xa_gtyp_member_kind(auto m);
[[nodiscard]] AlVal xa_gtyp_u_members(auto stk, auto acc);
[[nodiscard]] AlVal xa_gtyp_u_unk_member_p(auto ms);
[[nodiscard]] AlVal xa_gtyp_arg_pairs_fit_loop(auto args, auto exps, auto dyn, auto i);
[[nodiscard]] AlVal xa_gtyp_nth_front_loop(auto i, auto xs, auto acc);
[[nodiscard]] AlVal xa_gtyp_chk_arg_pairs_raise(auto hn, auto args, auto exps, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_chk_arg_pairs_raise_loop(auto hn, auto args, auto exps, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_lit_elem_fit(auto te, auto u, auto dyn);
[[nodiscard]] AlVal xa_gtyp_lit_fit_obl_list(auto e, auto da, auto dk, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_lit_fit_obl(auto es, auto u, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_lam_arg_provisional(auto e, auto ta, auto tk, auto dyn);
[[nodiscard]] AlVal xa_gtyp_typed_pids_p(auto d);
[[nodiscard]] AlVal xa_gtyp_typed_pid_all_p(auto ms);
[[nodiscard]] AlVal xa_gtyp_join_list_keep_neg(auto xs, auto jr);
[[nodiscard]] AlVal xa_gtyp_eff_nonempty_p(auto ef);
[[nodiscard]] AlVal xa_gtyp_has_err_p(auto ts);
[[nodiscard]] AlVal xa_gtyp_quote_join_elem(auto acc, auto hasany, auto hds, auto hn, auto todo, auto rem, auto val, auto dyn, auto jr);
[[nodiscard]] AlVal xa_gtyp_quote_cont(auto val, auto kstk, auto dyn);
[[nodiscard]] AlVal xa_gtyp_append_keep_neg(auto r, auto ts, auto subst);
[[nodiscard]] AlVal xa_gtyp_append_obl(auto ts, auto subst, auto acc);
[[nodiscard]] AlVal xa_gtyp_non_pair_any_p(auto ms);
[[nodiscard]] AlVal xa_gtyp_non_pair_p(auto t0);
[[nodiscard]] AlVal xa_gtyp_non_num_all_p(auto ms);
[[nodiscard]] AlVal xa_gtyp_non_num_p(auto t0);

/// Joins opaque `"__unk__"` with `other`, preserving closed union only when `other` carries a negative effect obligation or typed pid.
[[nodiscard]] AlVal xa_gtyp_join_unk(auto d1, auto d2, auto subst) {
  if (al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst)) ||
    al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst)) ||
    al_truthy(xa_gtyp_type_has_typed_pid_p(d1, subst)) ||
    al_truthy(xa_gtyp_type_has_typed_pid_p(d2, subst))) {
    return xa_gtyp_mk_or_in(al_list(d1, d2), subst);
  } else {
    return "__unk__";
  }
}

/// True when two `"fn"` types should route through `xa-gtyp-join-fn`: always for matching arities, and under
/// `--strict-types` for mismatched arities so incompatible joins fail closed instead of erasing to `any`.
// local
[[nodiscard]] AlVal xa_gtyp_join_fn_ok_p(auto d1, auto d2, auto subst) {
  return al_and(
    al_is_pair(d1),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(d2),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_head(d1), "fn"),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_head(d2), "fn"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(xa_list_len(al_nth(int64_t{1}, d1)), xa_list_len(al_nth(int64_t{1}, d2))),
                    [&]() -> AlVal {
                      return xa_gtyp_subst_strict_p(subst);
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

/// Explicit-stack gradual join of two types (bounded by 4x `xa-gtyp-size-lim` visited nodes): widens `(any, T)` to `any`,
/// preserves explicit `(? T)`, joins `"nil"` via `xa-gtyp-join-nil-with`, joins `"values"`, `"g"`, `"fn"` and same-length
/// heterogeneous vector literal slots element-wise, unifies `"uv"`s, rejects two differing nominal effect arguments outright
/// (invariant), splits differing `(pid M)` to a closed union (`xa-gtyp-pid-split-p`), merges heterogeneous list literal
/// element types (`xa-gtyp-het-list-join`), and otherwise keeps the side the other unifies into, bottom-filled.
[[nodiscard]] AlVal xa_gtyp_join_eval(auto t1, auto t2, auto kstk, auto dyn, auto n, auto strict_p) {
  const auto n1 = (n + int64_t{1});
  [[maybe_unused]] const auto _c = xa_gtyp_size_chk_in(n1, (int64_t{4} * xa_gtyp_size_lim()), al_head(dyn));
  const auto subst = al_head(dyn);
  const auto d1 = xa_gtyp_deref_raw(t1, subst);
  const auto d2 = xa_gtyp_deref_raw(t2, subst);
  if (al_equal(d1, "__err__")) {
    return xa_gtyp_join_cont(d2, kstk, dyn, n1, strict_p);
  } else if (al_equal(d2, "__err__")) {
    return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p);
  } else if (al_equal(d1, "__unk__") || al_equal(d2, "__unk__")) {
    return xa_gtyp_join_cont(xa_gtyp_join_unk(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if ((al_is_null(d1) || al_truthy(xa_gtyp_ea_p(d1))) &&
    al_is_pair(d2) &&
    al_equal(al_head(d2), "eff")) {
    return xa_gtyp_join_cont(d2, kstk, dyn, n1, strict_p);
  } else if ((al_is_null(d2) || al_truthy(xa_gtyp_ea_p(d2))) &&
    al_is_pair(d1) &&
    al_equal(al_head(d1), "eff")) {
    return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_ea_p(d1)) || al_truthy(xa_gtyp_ea_p(d2))) {
    return xa_gtyp_join_cont(xa_gtyp_join_ea(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_is_null(d1) || al_is_null(d2)) {
    return xa_gtyp_join_cont(xa_gtyp_join_any_claim(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_ja_p(d1)) || al_truthy(xa_gtyp_ja_p(d2))) {
    return xa_gtyp_join_cont(xa_gtyp_join_ja(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_equal(d1, "nil")) {
    return xa_gtyp_join_cont(
      xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(d2, strict_p), d1, d2, subst),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_equal(d2, "nil")) {
    return xa_gtyp_join_cont(
      xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(d1, strict_p), d1, d2, subst),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_equal(al_head(d1), "?") &&
    al_is_pair(d2) &&
    al_equal(al_head(d2), "?")) {
    return xa_gtyp_join_eval(
      al_nth(int64_t{1}, d1),
      al_nth(int64_t{1}, d2),
      al_cons(al_list(
        int64_t{4},
        al_and(xa_nth_safe(int64_t{2}, d1), [&]() -> AlVal { return xa_nth_safe(int64_t{2}, d2); })
      ), kstk),
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) && al_equal(al_head(d1), "?")) {
    return xa_gtyp_join_eval(
      al_nth(int64_t{1}, d1),
      d2,
      al_cons(al_list(int64_t{4}, xa_nth_safe(int64_t{2}, d1)), kstk),
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d2) && al_equal(al_head(d2), "?")) {
    return xa_gtyp_join_eval(
      d1,
      al_nth(int64_t{1}, d2),
      al_cons(al_list(int64_t{4}, xa_nth_safe(int64_t{2}, d2)), kstk),
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_equal(al_head(d1), "values") &&
    al_is_pair(d2) &&
    al_equal(al_head(d2), "values")) {
    const auto a1 = al_nth(int64_t{1}, d1);
    const auto a2 = al_nth(int64_t{1}, d2);
    const auto expl = ((!(al_is_null(xa_nth_safe(int64_t{2}, d1)))) ||
      (!(al_is_null(xa_nth_safe(int64_t{2}, d2)))));
    if (al_is_null(a1) && al_is_null(a2)) {
      return xa_gtyp_join_cont(
        al_if(al_truthy(expl), [&]() { return al_list("values", nullptr, true); }, [&]() { return al_list("values", nullptr); }),
        kstk,
        dyn,
        n1,
        strict_p
      );
    } else if (al_is_pair(a1) && al_equal(xa_list_len(a1), xa_list_len(a2))) {
      return xa_gtyp_join_eval(
        al_head(a1),
        al_head(a2),
        al_cons(al_list(int64_t{3}, nullptr, al_tail(a1), al_tail(a2), expl), kstk),
        dyn,
        n1,
        strict_p
      );
    } else {
      return xa_gtyp_join_cont(
        xa_gtyp_join_keep_neg(nullptr, d1, d2, subst),
        kstk,
        dyn,
        n1,
        strict_p
      );
    }
  } else if ((al_is_pair(d1) && al_equal(al_head(d1), "values")) ||
    (al_is_pair(d2) && al_equal(al_head(d2), "values"))) {
    return xa_gtyp_join_cont(
      xa_gtyp_join_keep_neg(nullptr, d1, d2, subst),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if ((al_is_pair(d1) && al_equal(al_head(d1), "uv")) ||
    (al_is_pair(d2) && al_equal(al_head(d2), "uv"))) {
    const auto ur = xa_gtyp_unify_one(d1, d2, dyn);
    if (al_truthy(al_head(ur))) {
      return xa_gtyp_join_cont(
        xa_gtyp_resolve_eval(d1, al_head(al_tail(ur)), nullptr),
        kstk,
        al_tail(ur),
        n1,
        strict_p
      );
    } else {
      return xa_gtyp_join_cont(
        xa_gtyp_join_keep_neg(nullptr, d1, d2, subst),
        kstk,
        dyn,
        n1,
        strict_p
      );
    }
  } else if (al_truthy(xa_gtrec_term_p(d1)) || al_truthy(xa_gtrec_term_p(d2))) {
    const auto jr = xa_gtrec_join(d1, d2, dyn, strict_p);
    return xa_gtyp_join_cont(
      xa_gtyp_join_keep_neg(al_head(jr), d1, d2, al_head(al_tail(jr))),
      kstk,
      al_tail(jr),
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_equal(al_head(d1), "eff") &&
    al_is_pair(d2) &&
    al_equal(al_head(d2), "eff")) {
    if (al_equal(xa_gtyp_fmt_eff(d1), xa_gtyp_fmt_eff(d2))) {
      return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: branches disagree on the invariant effect argument ", al_cat(xa_gtyp_fmt_eff(d1), al_cat(" vs ", xa_gtyp_fmt_eff(d2))))));
    }
  } else if (al_truthy(strict_p) && al_truthy(xa_gtyp_pid_gradual_pair_p(d1, d2))) {
    return xa_gtyp_join_cont(xa_gtyp_pid_strict_join(d1, d2), kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_or_p(d1)) ||
    al_truthy(xa_gtyp_or_p(d2)) ||
    (!(al_is_null(xa_sym_join_gen(d1, d2))))) {
    return xa_gtyp_join_cont(xa_sym_join_or(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_vn_p(d1)) || al_truthy(xa_gtyp_vn_p(d2))) {
    return xa_gtyp_join_cont(
      xa_gtyp_join_keep_neg(xa_gtyp_join_vn(d1, d2, subst), d1, d2, subst),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_str(d1) && al_is_str(d2)) {
    return xa_gtyp_join_cont(xa_gtyp_join_strs_strict(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d1), "tp") &&
    al_equal(al_head(d2), "tp")) {
    return xa_gtyp_join_cont(
      xa_gtyp_join_keep_neg(xa_gtyp_join_tp_tp(d1, d2, subst), d1, d2, subst),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_null(xa_gtyp_subst_strict_p(subst)) &&
    ((al_truthy(xa_gtyp_vec_tp_p(d1)) && al_truthy(xa_gtyp_vec_any_p(d2, subst))) ||
      (al_truthy(xa_gtyp_vec_tp_p(d2)) && al_truthy(xa_gtyp_vec_any_p(d1, subst))))) {
    return xa_gtyp_join_cont(xa_gtyp_join_keep_neg("vec", d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(d1))) &&
    al_equal(xa_gtyp_tp_ref_kind(d1), d2)) {
    return xa_gtyp_join_cont(d2, kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(d2))) &&
    al_equal(xa_gtyp_tp_ref_kind(d2), d1)) {
    return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_pid_split_p(d1, d2, subst))) {
    return xa_gtyp_join_cont(xa_gtyp_mk_or_in(al_list(d1, d2), subst), kstk, dyn, n1, strict_p);
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    (al_equal(al_head(d1), "g") || al_equal(al_head(d1), "m")) &&
    (al_equal(al_head(d2), "g") || al_equal(al_head(d2), "m")) &&
    al_equal(al_nth(int64_t{1}, d1), al_nth(int64_t{1}, d2)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d1)), xa_list_len(al_nth(int64_t{2}, d2))) &&
    al_is_pair(al_nth(int64_t{2}, d1))) {
    const auto a1 = xa_gtyp_join_ev_args(
      al_nth(int64_t{1}, d1),
      al_nth(int64_t{2}, d1),
      al_nth(int64_t{2}, d2),
      int64_t{0},
      subst,
      nullptr
    );
    const auto a2 = xa_gtyp_join_ev_args(
      al_nth(int64_t{1}, d1),
      al_nth(int64_t{2}, d2),
      al_nth(int64_t{2}, d1),
      int64_t{0},
      subst,
      nullptr
    );
    const auto knd = ((al_equal(al_head(d1), "m") && al_equal(al_head(d2), "m")) ? int64_t{5} : int64_t{0});
    return xa_gtyp_join_eval(
      al_head(a1),
      al_head(a2),
      al_cons(al_list(knd, al_nth(int64_t{1}, d1), nullptr, al_tail(a1), al_tail(a2)), kstk),
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d1), "g") &&
    al_equal(al_head(d2), "g") &&
    al_equal(al_nth(int64_t{1}, d1), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d1)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, d2), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d2)), int64_t{2}) &&
    al_equal(xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, d2)), subst), "nil")) {
    return xa_gtyp_join_eval(
      al_head(al_nth(int64_t{2}, d1)),
      al_head(al_nth(int64_t{2}, d2)),
      al_cons(al_list(int64_t{0}, "list", nullptr, nullptr, nullptr), kstk),
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d1), "g") &&
    al_equal(al_head(d2), "g") &&
    al_equal(al_nth(int64_t{1}, d1), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d1)), int64_t{2}) &&
    al_equal(xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, d1)), subst), "nil") &&
    al_equal(al_nth(int64_t{1}, d2), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d2)), int64_t{1})) {
    return xa_gtyp_join_eval(
      al_head(al_nth(int64_t{2}, d1)),
      al_head(al_nth(int64_t{2}, d2)),
      al_cons(al_list(int64_t{0}, "list", nullptr, nullptr, nullptr), kstk),
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d1), "g") &&
    al_equal(al_head(d2), "g") &&
    al_equal(al_nth(int64_t{1}, d1), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d1)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, d2), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d2)), int64_t{2})) {
    return xa_gtyp_join_eval(
      al_list("g", "pair", al_list(al_head(al_nth(int64_t{2}, d1)), d1)),
      d2,
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d1), "g") &&
    al_equal(al_head(d2), "g") &&
    al_equal(al_nth(int64_t{1}, d1), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d1)), int64_t{2}) &&
    al_equal(al_nth(int64_t{1}, d2), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d2)), int64_t{1})) {
    return xa_gtyp_join_eval(
      d1,
      al_list("g", "pair", al_list(al_head(al_nth(int64_t{2}, d2)), d2)),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_truthy(xa_gtyp_join_fn_ok_p(d1, d2, subst))) {
    return xa_gtyp_join_fn(d1, d2, subst, kstk, dyn, n1, strict_p);
  } else if (al_is_str(d2) &&
    al_is_pair(d1) &&
    (al_equal(al_head(d1), "g") || al_equal(al_head(d1), "m")) &&
    al_truthy(xa_gtyp_gradual_compat_p(d1, d2))) {
    return xa_gtyp_join_cont(
      [&]() -> AlVal {
        if (al_truthy(xa_gtyp_eff_erase_bad_p(d1, subst))) {
          return xa_gtyp_mk_or_in(al_list(d1, xa_gtyp_norm_base(d2)), subst);
        } else if ((!al_is_null(strict_p)) &&
          al_eq(xa_gtyp_inv_mode(al_nth(int64_t{1}, d1)), al_sym("strict")) &&
          al_is_null(xa_gtyp_claim_bot_p(al_list(d1), subst))) {
          return d1;
        } else {
          return xa_gtyp_join_keep_neg(xa_gtyp_norm_base(d2), d1, d2, subst);
        }
      }(),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_str(d1) &&
    al_is_pair(d2) &&
    (al_equal(al_head(d2), "g") || al_equal(al_head(d2), "m")) &&
    al_truthy(xa_gtyp_gradual_compat_p(d2, d1))) {
    return xa_gtyp_join_cont(
      [&]() -> AlVal {
        if (al_truthy(xa_gtyp_eff_erase_bad_p(d2, subst))) {
          return xa_gtyp_mk_or_in(al_list(xa_gtyp_norm_base(d1), d2), subst);
        } else if ((!al_is_null(strict_p)) &&
          al_eq(xa_gtyp_inv_mode(al_nth(int64_t{1}, d2)), al_sym("strict")) &&
          al_is_null(xa_gtyp_claim_bot_p(al_list(d2), subst))) {
          return d2;
        } else {
          return xa_gtyp_join_keep_neg(xa_gtyp_norm_base(d1), d1, d2, subst);
        }
      }(),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_str(d2) &&
    al_is_pair(d1) &&
    al_equal(al_head(d1), "h") &&
    al_truthy(xa_gtyp_het_compat_str_p(d1, d2))) {
    return xa_gtyp_join_cont(
      xa_gtyp_join_het_keep(d1, xa_gtyp_norm_base(d2), subst),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_str(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d2), "h") &&
    al_truthy(xa_gtyp_het_compat_str_p(d2, d1))) {
    return xa_gtyp_join_cont(
      xa_gtyp_join_het_keep(d2, xa_gtyp_norm_base(d1), subst),
      kstk,
      dyn,
      n1,
      strict_p
    );
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d1), "h") &&
    (al_equal(al_head(d2), "g") || al_equal(al_head(d2), "m")) &&
    al_truthy(xa_gtyp_het_compat_g_p(d1, d2, al_head(dyn)))) {
    return xa_gtyp_join_cont(xa_gtyp_join_het_keep(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d2), "h") &&
    (al_equal(al_head(d1), "g") || al_equal(al_head(d1), "m")) &&
    al_truthy(xa_gtyp_het_compat_g_p(d2, d1, al_head(dyn)))) {
    return xa_gtyp_join_cont(xa_gtyp_join_het_keep(d2, d1, subst), kstk, dyn, n1, strict_p);
  } else if (al_is_pair(d1) &&
    al_is_pair(d2) &&
    al_equal(al_head(d1), "h") &&
    al_equal(al_head(d2), "h") &&
    al_equal(al_nth(int64_t{1}, d1), "list") &&
    al_equal(al_nth(int64_t{1}, d2), "list")) {
    return xa_gtyp_join_cont(xa_gtyp_het_list_join(d1, d2, subst), kstk, dyn, n1, strict_p);
  } else if (al_truthy(xa_gtyp_het_vec_slots_p(d1)) &&
    al_truthy(xa_gtyp_het_vec_slots_p(d2)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, d1)), xa_list_len(al_nth(int64_t{2}, d2)))) {
    const auto l1 = al_nth(int64_t{2}, d1);
    const auto l2 = al_nth(int64_t{2}, d2);
    return xa_gtyp_join_eval(
      al_head(l1),
      al_head(l2),
      al_cons(al_list(int64_t{6}, nullptr, al_tail(l1), al_tail(l2)), kstk),
      dyn,
      n1,
      strict_p
    );
  } else {
    const auto jr = xa_gtyp_join_eval_fallback(d1, d2, subst, dyn, strict_p);
    return xa_gtyp_join_cont(
      xa_gtyp_join_keep_neg(al_head(jr), d1, d2, subst),
      kstk,
      al_tail(jr),
      n1,
      strict_p
    );
  }
}

/// Join arm for two bare type names: numeric lattice, pair/list -> list, vec/struct -> vec, else nil.
// local
[[nodiscard]] AlVal xa_gtyp_join_strs(auto d1, auto d2) {
  const auto s1 = xa_gtyp_norm_base(d1);
  const auto s2 = xa_gtyp_norm_base(d2);
  if (al_equal(s1, s2)) {
    return s1;
  } else if (!(al_is_null(xa_gtyp_num_join_base(s1, s2)))) {
    return xa_gtyp_num_join_base(s1, s2);
  } else if ((al_equal(s1, "pair") && al_equal(s2, "list")) ||
    (al_equal(s2, "pair") && al_equal(s1, "list"))) {
    return "list";
  } else if ((al_equal(s1, "vec") &&
      al_truthy(xa_typ_is_struct_p(s2)) &&
      al_is_null(xa_trdyn_cty_name(s2))) ||
    (al_equal(s2, "vec") &&
      al_truthy(xa_typ_is_struct_p(s1)) &&
      al_is_null(xa_trdyn_cty_name(s1)))) {
    return "vec";
  } else {
    return nullptr;
  }
}

/// Join arm for two `(tp ...)` type parameters: identical name keeps matching refined kind, otherwise closes
/// to a union under `--strict-types` or bottoms to `nil` in gradual mode.
// local
[[nodiscard]] AlVal xa_gtyp_join_tp_tp(auto d1, auto d2, auto subst) {
  if (!(al_equal(al_nth(int64_t{1}, d1), al_nth(int64_t{1}, d2)))) {
    if (al_truthy(xa_gtyp_subst_strict_p(subst))) {
      return xa_gtyp_mk_or_in(al_list(xa_gtyp_strip_vec_tp(d1), xa_gtyp_strip_vec_tp(d2)), subst);
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(xa_gtyp_tp_ref_kind(d1))) &&
    al_equal(xa_gtyp_tp_ref_kind(d1), xa_gtyp_tp_ref_kind(d2))) {
    return d1;
  } else {
    return al_list("tp", al_nth(int64_t{1}, d1));
  }
}

/// Fallback join arm: try to unify each side into the other and keep the winner's bottom slots filled, or a closed
/// union under `--strict-types` when a typed pid or rigid type parameter would otherwise erase to `any`.
// local
[[nodiscard]] AlVal xa_gtyp_join_eval_fallback(auto d1, auto d2, auto subst, auto dyn, auto strict_p) {
  if (al_truthy(xa_gtyp_ja_wash_p(d1, d2, subst))) {
    return al_cons(nullptr, dyn);
  } else {
    const auto ur = xa_gtyp_unify_one(d1, d2, dyn);
    if (al_truthy(al_head(ur))) {
      return al_cons(xa_gtyp_bot_keep(d1, d2, al_head(al_tail(ur))), al_tail(ur));
    } else {
      const auto ur2 = xa_gtyp_unify_one(d2, d1, dyn);
      if (al_truthy(al_head(ur2))) {
        return al_cons(xa_gtyp_bot_keep(d2, d1, al_head(al_tail(ur2))), al_tail(ur2));
      } else {
        return al_cons([&]() -> AlVal {
          if ((al_truthy(strict_p) &&
              (al_truthy(xa_gtyp_type_has_typed_pid_p(d1, subst)) ||
                al_truthy(xa_gtyp_type_has_typed_pid_p(d2, subst)))) ||
            al_truthy(xa_gtyp_strict_nt_split_p(d1, d2, subst)) ||
            (al_truthy(xa_gtyp_subst_strict_p(subst)) &&
              (al_truthy(xa_gtyp_tp_closed_join_p(d1)) ||
                al_truthy(xa_gtyp_tp_closed_join_p(d2)) ||
                (al_truthy(xa_gtyp_type_has_tp_p(d1, subst)) &&
                  al_truthy(xa_gtyp_type_has_bare_pid_p(d2, subst))) ||
                (al_truthy(xa_gtyp_type_has_tp_p(d2, subst)) &&
                  al_truthy(xa_gtyp_type_has_bare_pid_p(d1, subst)))))) {
            return xa_gtyp_mk_or_in(al_list(xa_gtyp_strip_vec_tp(d1), xa_gtyp_strip_vec_tp(d2)), subst);
          } else {
            return nullptr;
          }
        }(), dyn);
      }
    }
  }
}

/// Branch join `r` of a heterogeneous type `h` with a bare or `any`-element container, kept when `h` owes a negative
/// effect obligation that `r` no longer does: a list joins as an element-less list owing both sides' obligations, any
/// other container as the closed union of both sides, so the obligation survives the join.
[[nodiscard]] AlVal xa_gtyp_join_het_keep(auto h, auto r, auto subst) {
  if (al_is_null(xa_gtyp_eff_claim_neg_p(h, subst)) ||
    al_truthy(xa_gtyp_eff_claim_neg_p(r, subst))) {
    return r;
  } else if (al_equal(al_nth(int64_t{1}, h), "list")) {
    return xa_gtyp_mk_h("list", nullptr, xa_gtyp_het_own_obl(h, subst));
  } else {
    return xa_gtyp_mk_or_in(al_list(h, r), subst);
  }
}

/// Continuation step of `xa-gtyp-join-eval` rebuilding joined `"g"`, `"m"`, `"fn"`, `"values"`, heterogeneous vector and
/// `"?"` type terms while threading node count `n`.
[[nodiscard]] AlVal xa_gtyp_join_cont(auto val, auto kstk, auto dyn, auto n, auto strict_p) {
  if (al_is_null(kstk)) {
    return al_cons(val, dyn);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0}) || al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto r1 = al_nth(int64_t{3}, fr);
      const auto r2 = al_nth(int64_t{4}, fr);
      if (al_is_null(r1)) {
        return xa_gtyp_join_cont(
          al_list(
            (al_equal(kind, int64_t{5}) ? "m" : "g"),
            al_nth(int64_t{1}, fr),
            al_reverse(ndone)
          ),
          rem,
          dyn,
          n,
          strict_p
        );
      } else {
        return xa_gtyp_join_eval(
          al_head(r1),
          al_head(r2),
          al_cons(al_list(kind, al_nth(int64_t{1}, fr), ndone, al_tail(r1), al_tail(r2)), rem),
          dyn,
          n,
          strict_p
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto r1 = al_nth(int64_t{2}, fr);
      const auto r2 = al_nth(int64_t{3}, fr);
      if (al_is_null(r1)) {
        return xa_gtyp_join_eval(
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{6}, fr)), rem),
          dyn,
          n,
          strict_p
        );
      } else {
        return xa_gtyp_join_eval(
          al_head(r1),
          al_head(r2),
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(r1),
            al_tail(r2),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr),
            al_nth(int64_t{6}, fr)
          ), rem),
          dyn,
          n,
          strict_p
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_join_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        rem,
        dyn,
        n,
        strict_p
      );
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto r1 = al_nth(int64_t{2}, fr);
      const auto r2 = al_nth(int64_t{3}, fr);
      const auto expl = al_nth(int64_t{4}, fr);
      if (al_is_null(r1)) {
        return xa_gtyp_join_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          rem,
          dyn,
          n,
          strict_p
        );
      } else {
        return xa_gtyp_join_eval(
          al_head(r1),
          al_head(r2),
          al_cons(al_list(int64_t{3}, ndone, al_tail(r1), al_tail(r2), expl), rem),
          dyn,
          n,
          strict_p
        );
      }
    } else if (al_equal(kind, int64_t{6})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto r1 = al_nth(int64_t{2}, fr);
      const auto r2 = al_nth(int64_t{3}, fr);
      if (al_is_null(r1)) {
        return xa_gtyp_join_cont(al_list("h", "vec", al_reverse(ndone)), rem, dyn, n, strict_p);
      } else {
        return xa_gtyp_join_eval(
          al_head(r1),
          al_head(r2),
          al_cons(al_list(int64_t{6}, ndone, al_tail(r1), al_tail(r2)), rem),
          dyn,
          n,
          strict_p
        );
      }
    } else {
      return xa_gtyp_join_cont(xa_gtyp_mk_opt_k(val, al_nth(int64_t{1}, fr)), rem, dyn, n, strict_p);
    }
  }
}

/// Joins two branch types during generic inference: ignores `"__err__"`, unifies UVs, and widens gradual mismatches,
/// except that a side owing a negative effect obligation keeps it (`xa-gtyp-join-top-keep-neg`).
[[nodiscard]] AlVal xa_gtyp_join2(auto t1, auto t2, auto dyn) {
  return xa_gtyp_join_top_keep_neg(
    t1,
    t2,
    xa_gtyp_join_eval(t1, t2, nullptr, dyn, int64_t{0}, nullptr)
  );
}

/// Joins two branch types with explicit strictness flag `strict-p` (`t` promotes `"nil"` + `T` to `(? T)`), keeping a
/// negative effect obligation as `xa-gtyp-join2` does.
[[nodiscard]] AlVal xa_gtyp_join2_strict(auto t1, auto t2, auto dyn, auto strict_p) {
  return xa_gtyp_join_top_keep_neg(
    t1,
    t2,
    xa_gtyp_join_eval(t1, t2, nullptr, dyn, int64_t{0}, strict_p)
  );
}

/// Rebinds a local and replaces its variant/alias facts while advancing the binding version; a fresh (non-shadowing)
/// name skips the metadata updates, but a shadowing rebind always advances the version so stale aliases stay dead.
[[nodiscard]] AlVal xa_gtyp_env_rebind(auto vn, auto tp, auto alias, auto env) {
  const auto tm0 = al_head(env);
  const auto shd = al_and((!al_is_null(tm0)), [&]() -> AlVal { return xa_sb_has_p(vn, tm0); });
  const auto tm = xa_avl_put(vn, tp, tm0);
  const auto vt0 = al_tail(env);
  const auto vempty = (al_is_null(vt0) || (al_len(vt0) == int64_t{0}));
  if (!al_truthy(shd)) {
    return al_cons(tm, [&]() -> AlVal {
      if (!al_is_null(alias)) {
        return xa_avl_put(al_cat(" ?al:", vn), alias, vt0);
      } else if (al_is_null(vt0)) {
        return AlMap{};
      } else {
        return vt0;
      }
    }());
  } else if (al_truthy(vempty)) {
    return al_cons(tm, al_put(al_if(al_is_null(alias), [&]() { return AlMap{}; }, [&]() { return xa_avl_put(al_cat(" ?al:", vn), alias, AlMap{}); }), al_cat(" ?ver:", vn), int64_t{1}));
  } else {
    const auto vkey = al_cat(" ?ver:", vn);
    const auto ver = xa_sb_get_val(vkey, vt0);
    const auto nver = al_if((al_truthy(ver) || al_truthy(xa_sb_has_p(vkey, vt0))), [&]() { return (ver + int64_t{1}); }, [&]() { return int64_t{1}; });
    const auto vt1 = al_if(al_truthy(xa_sb_has_p(vn, vt0)), [&]() { return al_put(vt0, vn, nullptr); }, [&]() { return vt0; });
    const auto akey = al_cat(" ?al:", vn);
    const auto vt2 = al_if(((!al_is_null(alias)) || al_truthy(xa_sb_has_p(akey, vt1))), [&]() { return al_put(vt1, akey, alias); }, [&]() { return vt1; });
    const auto lkey = al_cat(" ?le:", vn);
    const auto vt3 = al_if(al_truthy(xa_sb_has_p(lkey, vt2)), [&]() { return al_put(vt2, lkey, nullptr); }, [&]() { return vt2; });
    return al_cons(tm, al_put(vt3, vkey, nver));
  }
}

/// Updates a variable's generic type and invalidates variant facts or aliases from its old binding.
[[nodiscard]] AlVal xa_gtyp_env_put(auto vn, auto tp, auto env) {
  return xa_gtyp_env_rebind(vn, tp, nullptr, env);
}

/// Binds `vn` to `tp` and records a version-checked immutable alias to `rhs` when `rhs` is an unmutated local symbol.
[[nodiscard]] AlVal xa_gtyp_env_put_alias(auto vn, auto tp, auto rhs, auto evalenv, auto mset, auto cenv) {
  const auto alias = [&]() -> AlVal {
    if (al_is_sym(rhs) && (!al_is_null(rhs)) && al_is_null(xa_sb_has_p(vn, mset))) {
      const auto rnm = al_str(rhs);
      if ((!(al_equal(rnm, vn))) &&
        al_is_null(xa_sb_has_p(rnm, mset)) &&
        al_truthy(xa_sb_has_p(rnm, al_head(evalenv)))) {
        const auto vt = al_tail(evalenv);
        if (al_is_null(vt) || (al_len(vt) == int64_t{0})) {
          return al_cons(rnm, int64_t{0});
        } else {
          const auto evh = xa_sb_get(al_cat(" ?ver:", rnm), vt);
          return al_cons(rnm, al_if(al_is_null(evh), [&]() { return int64_t{0}; }, [&]() { return al_tail(evh); }));
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }();
  return xa_gtyp_env_rebind(vn, tp, alias, cenv);
}

/// Propagates an ADT variant refinement along version-checked immutable `let` aliases (e.g., `match` scrutinee temps).
[[nodiscard]] AlVal xa_gtyp_refine_alias_chain(auto cur, auto rt, auto vfields, auto env1, auto vt1, auto steps) {
  const auto env2 = al_if(al_is_null(rt), [&]() { return env1; }, [&]() { return xa_avl_put(cur, rt, env1); });
  const auto vt2 = xa_avl_put(cur, vfields, vt1);
  const auto ahit = al_if((steps <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat(" ?al:", cur), vt2); });
  if (al_is_null(ahit) || al_is_null(al_tail(ahit))) {
    return al_cons(env2, vt2);
  } else {
    const auto tgt = al_head(al_tail(ahit));
    const auto ever = al_tail(al_tail(ahit));
    const auto vh = xa_avl_get(al_cat(" ?ver:", tgt), vt2);
    const auto aver = al_if(al_is_null(vh), [&]() { return int64_t{0}; }, [&]() { return al_tail(vh); });
    if (al_equal(aver, ever)) {
      return xa_gtyp_refine_alias_chain(tgt, rt, vfields, env2, vt2, (steps - int64_t{1}));
    } else {
      return al_cons(env2, vt2);
    }
  }
}

/// In-place `!map` fast builder for initial function parameter environments when `env` starts empty.
// local
// !unique: tm: !map, -> !map
[[nodiscard]] AlMap xa_gtyp_env_bind_params_u(auto params, auto ptypes, AlMap tm) {
  if (al_is_null(params)) {
    return tm;
  } else {
    return xa_gtyp_env_bind_params_u(
      al_tail(params),
      al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_tail(ptypes); }),
      al_put(tm, al_str(al_head(params)), al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_head(ptypes); }))
    );
  }
}

/// Binds formal parameters to their instantiated generic types in the local generic type environment.
[[nodiscard]] AlVal xa_gtyp_env_bind_params(auto params, auto ptypes, auto env) {
  if (al_is_null(params)) {
    return env;
  } else if (al_is_null(al_head(env)) && al_is_null(al_tail(env))) {
    return al_cons(xa_gtyp_env_bind_params_u(params, ptypes, {}), AlMap{});
  } else {
    const auto tp = al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_head(ptypes); });
    const auto rp = al_if(al_is_null(ptypes), [&]() { return nullptr; }, [&]() { return al_tail(ptypes); });
    return xa_gtyp_env_bind_params(
      al_tail(params),
      rp,
      xa_gtyp_env_put(al_str(al_head(params)), tp, env)
    );
  }
}

/// Tests whether union member `m` is an instance of the ADT `dstr` (`"struct:<name>"`) a variant tag belongs to.
[[nodiscard]] AlVal xa_gtyp_adt_of_tag_p(auto m, auto dstr) {
  return ((al_is_str(m) && al_equal(m, dstr)) ||
    (al_is_pair(m) &&
      al_equal(al_head(m), "g") &&
      al_equal(al_cat("struct:", al_nth(int64_t{1}, m)), dstr)));
}

/// Tests whether a closed-union member other than the matched ADT can never pass that ADT's `match` discriminant
/// test (a vector holding the variant's tag fixnum in slot 0): non-vectors fail `vecp`, a struct keeps a header symbol
/// in slot 0, and another ADT's variants carry other tags. A plain vector or tuple may hold that fixnum and a `pvec` is
/// opaque to the test's flat-vector reads (rejected on it), so they (or a member of unknown kind) block narrowing.
[[nodiscard]] AlVal xa_gtyp_adt_tag_other_safe_p(auto m) {
  const auto k = xa_gtyp_member_kind(m);
  return ((!al_is_null(k)) && (!(al_truthy(xa_str_in(k, "vec", "tuple", "pvec")))));
}

/// Scans a closed union's members for the single instance of ADT `dstr`, returning it when every other member
/// is safe per `xa-gtyp-adt-tag-other-safe-p`, else nil. A newtype member is judged by its erased base, so one over
/// `dstr` itself (which passes the discriminant test) keeps the union whole.
[[nodiscard]] AlVal xa_gtyp_adt_tag_member_loop(auto ms, auto dstr, auto subst, auto hit, auto st0) {
  if (al_is_null(ms)) {
    return hit;
  } else {
    const auto m = xa_gtyp_deref(al_head(ms), subst);
    const auto nt = xa_mty_nt_member_p(m, st0);
    const auto rm = al_if(al_truthy(nt), [&]() { return xa_mty_nt_rt_member(m, st0); }, [&]() { return m; });
    if (al_truthy(nt) && al_truthy(xa_gtyp_adt_of_tag_p(rm, dstr))) {
      return nullptr;
    } else if (al_truthy(xa_gtyp_adt_of_tag_p(m, dstr))) {
      if (al_is_null(hit)) {
        return xa_gtyp_adt_tag_member_loop(al_tail(ms), dstr, subst, m, st0);
      } else {
        return nullptr;
      }
    } else if (al_truthy(al_if(al_truthy(nt), [&]() { return xa_gtyp_adt_tag_other_safe_p(xa_mty_nt_base_str(rm)); }, [&]() { return xa_gtyp_adt_tag_other_safe_p(m); }))) {
      return xa_gtyp_adt_tag_member_loop(al_tail(ms), dstr, subst, hit, st0);
    } else {
      return nullptr;
    }
  }
}

/// Member of a closed-union or nullable scrutinee type `vt` that a passed discriminant test for variant tag
/// `tagk` proves the value has (`(? (Opt i64))` or `(or (Opt i64) str)` -> `(Opt i64)`), or nil when `vt`
/// is neither or the tag cannot single one member out soundly.
[[nodiscard]] AlVal xa_gtyp_adt_tag_member(auto vt, auto tagk, auto st0, auto subst) {
  const auto dstr = xa_sb_get_val(al_cat("datatag:", al_str(tagk)), st0);
  const auto isopt = (al_is_pair(vt) && al_equal(al_head(vt), "?"));
  const auto inner = al_if(al_truthy(isopt), [&]() { return xa_gtyp_deref(al_nth(int64_t{1}, vt), subst); }, [&]() { return vt; });
  if (!al_is_str(dstr)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_or_p(inner))) {
    return xa_gtyp_adt_tag_member_loop(al_nth(int64_t{1}, inner), dstr, subst, nullptr, st0);
  } else if (al_truthy(isopt) && al_truthy(xa_gtyp_adt_of_tag_p(inner, dstr))) {
    return inner;
  } else {
    return nullptr;
  }
}

/// Refines a generic or concrete ADT variable's per-field types in `env` for discriminant `tagk` via `__xa_data_meta`.
/// A nullable or closed-union variable is first narrowed to the ADT member the passed tag test proves.
[[nodiscard]] AlVal xa_gtyp_refine_adt_var(auto vnm, auto tagk, auto env0, auto state, auto dyn) {
  const auto vhit = xa_avl_get(vnm, al_head(env0));
  if (al_is_null(vhit)) {
    return env0;
  } else {
    const auto vt0 = xa_gtyp_deref(al_tail(vhit), al_head(dyn));
    const auto um = xa_gtyp_adt_tag_member(vt0, tagk, al_at_c<3>(state), al_head(dyn));
    const auto vt = al_if(al_is_null(um), [&]() { return vt0; }, [&]() { return um; });
    const auto env = al_if(al_is_null(um), [&]() { return env0; }, [&]() { return xa_gtyp_env_put(vnm, um, env0); });
    if ((al_is_pair(vt) && al_equal(al_head(vt), "g")) ||
      (al_is_str(vt) && al_truthy(xa_typ_is_struct_p(vt)))) {
      const auto isgen = (al_is_pair(vt) && al_equal(al_head(vt), "g"));
      const auto tname = al_if(al_truthy(isgen), [&]() { return al_nth(int64_t{1}, vt); }, [&]() { return al_sub(vt, int64_t{7}, al_len(vt)); });
      const auto targs = al_if(al_truthy(isgen), [&]() { return al_nth(int64_t{2}, vt); }, [&]() { return nullptr; });
      const auto st0 = al_at_c<3>(state);
      const auto dthit = xa_sb_get_val(al_cat("datatag:", al_str(tagk)), st0);
      if ((!al_is_null(dthit)) && al_equal(dthit, al_cat("struct:", tname))) {
        const auto dhit = xa_sb_get_val(al_cat("data:", tname), st0);
        const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", tname), st0);
        if ((!al_is_null(dhit)) && (!al_is_null(tm))) {
          const auto base = al_head(dhit);
          const auto idx = (tagk - base);
          const auto tparams = al_nth(int64_t{1}, tm);
          const auto rawvars = al_nth(int64_t{2}, tm);
          if ((idx >= int64_t{0}) && (idx < xa_list_len(rawvars))) {
            const auto rawfields = al_tail(al_nth(idx, rawvars));
            const auto tmap = al_if(al_truthy(isgen), [&]() { return xa_gtyp_bind_tmap(tparams, targs, nullptr); }, [&]() { return nullptr; });
            const auto vfields = xa_gtyp_raw_list(rawfields, tmap, st0, nullptr);
            const auto rt = [&]() -> AlVal {
              if (al_truthy(isgen)) {
                const auto vtmap = xa_gtyp_variant_tmap(tparams, rawfields, tmap);
                const auto ntargs = xa_gtyp_uvs_from_tmap(tparams, vtmap, nullptr);
                return al_list("g", tname, ntargs);
              } else {
                return nullptr;
              }
            }();
            return xa_gtyp_refine_alias_chain(vnm, rt, vfields, al_head(env), al_tail(env), int64_t{16});
          } else {
            return env;
          }
        } else {
          return env;
        }
      } else {
        return env;
      }
    } else {
      return env;
    }
  }
}

/// Verifies a builtin operator symbol in a refinement guard is unshadowed (either a `__xa_b_` alias or absent
/// from lexical `env` and module `funs`).
[[nodiscard]] AlVal xa_gtyp_unshadowed_bi_p(auto raw_hn, auto env, auto state) {
  return al_or(
    xa_bi_alias_p(raw_hn),
    [&]() -> AlVal {
      return (al_is_null(xa_avl_get(raw_hn, al_head(env))) &&
        al_is_null(xa_sb_get(raw_hn, al_at_c<1>(state))));
    }
  );
}

/// Extracts `(var-name . tag-int)` from an unshadowed ADT discriminant equality test `(eq|fx=|= (vec-ref v 0) k)`.
[[nodiscard]] AlVal xa_gtyp_tag_eq_pair(auto condexpr, auto env, auto state) {
  if (al_is_pair(condexpr) &&
    al_is_sym(al_head(condexpr)) &&
    al_equal(xa_list_len(al_tail(condexpr)), int64_t{2})) {
    const auto rhn = al_str(al_head(condexpr));
    const auto hn = xa_bi_name(rhn);
    if ((al_equal(hn, "eq") || al_equal(hn, "fx=") || al_equal(hn, "=")) &&
      al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state))) {
      const auto a = al_nth(int64_t{1}, condexpr);
      const auto b = al_nth(int64_t{2}, condexpr);
      if (al_is_pair(a) &&
        al_is_sym(al_head(a)) &&
        al_equal(xa_bi_name(al_str(al_head(a))), "vec-ref") &&
        al_truthy(xa_gtyp_unshadowed_bi_p(al_str(al_head(a)), env, state)) &&
        al_equal(xa_list_len(al_tail(a)), int64_t{2}) &&
        al_is_sym(al_nth(int64_t{1}, a)) &&
        al_equal(al_nth(int64_t{2}, a), int64_t{0}) &&
        al_is_int(b)) {
        return al_cons(al_str(al_nth(int64_t{1}, a)), b);
      } else if (al_is_pair(b) &&
        al_is_sym(al_head(b)) &&
        al_equal(xa_bi_name(al_str(al_head(b))), "vec-ref") &&
        al_truthy(xa_gtyp_unshadowed_bi_p(al_str(al_head(b)), env, state)) &&
        al_equal(xa_list_len(al_tail(b)), int64_t{2}) &&
        al_is_sym(al_nth(int64_t{1}, b)) &&
        al_equal(al_nth(int64_t{2}, b), int64_t{0}) &&
        al_is_int(a)) {
        return al_cons(al_str(al_nth(int64_t{1}, b)), a);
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

/// Tests whether a type is a function type with at least one parameter (never a valid `xa-try` thunk).
[[nodiscard]] AlVal xa_gtyp_fn_arity_pos_p(auto tp, auto dyn) {
  const auto d = xa_gtyp_deref(tp, al_head(dyn));
  return (al_is_pair(d) &&
    al_equal(al_head(d), "fn") &&
    al_is_pair(al_tail(d)) &&
    al_is_pair(al_nth(int64_t{1}, d)));
}

/// A call head still names the builtin (no local binding or module function shadows it), so a type test through it
/// may narrow its argument.
[[nodiscard]] AlVal xa_gtyp_builtin_head_p(auto hs, auto env, auto state) {
  return (al_is_null(xa_sb_has_p(hs, al_head(env))) &&
    al_is_null(xa_sb_has_p(hs, al_at_c<1>(state))));
}

/// Maps a canonical union member type to the runtime kind name predicate narrowing reasons about (a record is a
/// `map`), or `nil` when the member's runtime kind is not statically known (rigid type parameters, unification variables).
[[nodiscard]] AlVal xa_gtyp_member_kind(auto m) {
  if (al_equal(m, "__unk__")) {
    return nullptr;
  } else if (al_is_str(m)) {
    if (al_truthy(xa_typ_is_struct_p(m))) {
      return "struct";
    } else if (al_truthy(xa_sym_lit_p(m))) {
      return "sym";
    } else if (al_equal(m, "i64b")) {
      return "int";
    } else {
      return m;
    }
  } else if (al_is_null(al_is_pair(m))) {
    return nullptr;
  } else if (al_equal(al_head(m), "fn")) {
    return "fn";
  } else if (al_equal(al_head(m), "vn")) {
    return al_nth(int64_t{1}, m);
  } else if (al_truthy(xa_gtrec_term_p(m))) {
    return "map";
  } else if (al_equal(al_head(m), "g") || al_equal(al_head(m), "m") || al_equal(al_head(m), "h")) {
    const auto c = al_nth(int64_t{1}, m);
    if (al_truthy(xa_str_in(c, "list", "vec", "pvec", "map", "pair", "future", "pid", "tuple"))) {
      return c;
    } else {
      return "struct";
    }
  } else {
    return nullptr;
  }
}

/// `xa-gtyp-member-kind` as the runtime tests see a member: a newtype member (`xa-mty-nt-member-p`) has the kind of
/// its erased base (resolved through `st0`, a record base a `map` and a tuple a `tuple` by `xa-mty-nt-base-str`; `nil`
/// when the base is not known), since every test of the base passes the newtype's values as it passes the base's own.
[[nodiscard]] AlVal xa_gtyp_member_kind_st(auto m, auto st0) {
  if (al_truthy(xa_mty_nt_member_p(m, st0))) {
    const auto s = xa_mty_nt_base_str(xa_mty_nt_rt_member(m, st0));
    if (al_is_null(s)) {
      return nullptr;
    } else {
      return xa_gtyp_member_kind(s);
    }
  } else {
    return xa_gtyp_member_kind(m);
  }
}

/// Tests whether 1-arg builtin predicate `bn` is GUARANTEED true for every value of runtime kind `k`; the
/// conservative gaps (`numberp` vs `f64`, `fixnump` vs a 61..64-bit `allowbig` `i64`, `symbolp` vs `bool`, `pairp`
/// vs a `list`/`pair` that may be the empty list, `vecp` vs `pvec`, `__xa_plain_vec_p` vs raw `f64`/`i64` structs)
/// are what keeps false-branch union narrowing sound.
[[nodiscard]] AlVal xa_gtyp_pred_kind_must_p(auto bn, auto k) {
  if (al_is_null(k)) {
    return nullptr;
  } else if (al_equal(bn, "stringp")) {
    return al_equal(k, "str");
  } else if (al_equal(bn, "f64p")) {
    return al_equal(k, "f64");
  } else if (al_equal(bn, "numberp")) {
    return (al_equal(k, "i64") || al_equal(k, "int"));
  } else if (al_equal(bn, "integerp")) {
    return (al_equal(k, "i64") || al_equal(k, "int"));
  } else if (al_equal(bn, "symbolp")) {
    return al_equal(k, "sym");
  } else if (al_equal(bn, "slicep")) {
    return al_equal(k, "slice");
  } else if (al_equal(bn, "strbufp")) {
    return al_equal(k, "strbuf");
  } else if (al_equal(bn, "ext-bytes-p")) {
    return al_equal(k, "ext-bytes");
  } else if (al_equal(bn, "mut-bytes-p")) {
    return al_equal(k, "mut-bytes");
  } else if (al_equal(bn, "pidp")) {
    return al_equal(k, "pid");
  } else if (al_equal(bn, "pairp")) {
    return nullptr;
  } else if (al_equal(bn, "mapp")) {
    return al_equal(k, "map");
  } else if (al_equal(bn, "pvecp")) {
    return al_equal(k, "pvec");
  } else if (al_equal(bn, "functionp")) {
    return al_equal(k, "fn");
  } else if (al_equal(bn, "futurep")) {
    return al_equal(k, "future");
  } else if (al_equal(bn, "vecp")) {
    return xa_str_in(k, "vec", "tuple", "struct");
  } else if (al_equal(bn, "__xa_plain_vec_p")) {
    return xa_str_in(k, "vec", "tuple");
  } else if (al_truthy(xa_str_in(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"))) {
    return al_equal(k, al_sub(bn, int64_t{0}, (al_len(bn) - int64_t{1})));
  } else {
    return nullptr;
  }
}

/// Tests whether 1-arg builtin predicate `bn` CAN hold for some value of runtime kind `k` (unknown kinds always can).
[[nodiscard]] AlVal xa_gtyp_pred_kind_may_p(auto bn, auto k) {
  if (al_is_null(k)) {
    return true;
  } else if (al_equal(bn, "numberp")) {
    return xa_str_in(k, "i64", "int", "num", "f64");
  } else if (al_equal(bn, "integerp")) {
    return xa_str_in(k, "i64", "int", "num");
  } else if (al_equal(bn, "fixnump")) {
    return xa_str_in(k, "i64", "int", "num");
  } else if (al_equal(bn, "f64p")) {
    return (al_equal(k, "f64") || al_equal(k, "num"));
  } else if (al_equal(bn, "symbolp")) {
    return (al_equal(k, "sym") || al_equal(k, "bool"));
  } else if (al_equal(bn, "pairp")) {
    return (al_equal(k, "pair") || al_equal(k, "list"));
  } else if (al_equal(bn, "vecp") || al_equal(bn, "__xa_plain_vec_p")) {
    return xa_str_in(k, "vec", "tuple", "struct", "pvec");
  } else {
    return xa_gtyp_pred_kind_must_p(bn, k);
  }
}

/// Keeps every union member whose runtime kind (`xa-gtyp-member-kind-st`) can satisfy `bn` (the true-branch partition).
[[nodiscard]] AlVal xa_gtyp_or_filter_may(auto bn, auto ms, auto st0, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_or_filter_may(
      bn,
      al_tail(ms),
      st0,
      al_if(al_truthy(xa_gtyp_pred_kind_may_p(bn, xa_gtyp_member_kind_st(al_head(ms), st0))), [&]() { return al_cons(xa_gtyp_or_refine_mem(bn, al_head(ms), true), acc); }, [&]() { return acc; })
    );
  }
}

/// Keeps every union member for which `bn` is not guaranteed true (the sound false-branch partition), refining a kept
/// `num` member to the half a failed numeric predicate leaves.
[[nodiscard]] AlVal xa_gtyp_or_filter_keep(auto bn, auto ms, auto st0, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_or_filter_keep(
      bn,
      al_tail(ms),
      st0,
      al_if(al_truthy(xa_gtyp_pred_kind_must_p(bn, xa_gtyp_member_kind_st(al_head(ms), st0))), [&]() { return acc; }, [&]() { return al_cons(xa_gtyp_or_refine_mem(bn, al_head(ms), nullptr), acc); })
    );
  }
}

/// Narrows a closed-union local through a 1-arg builtin predicate, returning `(t . narrowed)` or `nil` when
/// the branch learns nothing; `isopt` re-adds `"nil"` on the false branch because no such predicate holds for `nil`.
[[nodiscard]] AlVal xa_gtyp_narrow_or_pred(auto bn, auto ms, auto isopt, auto truth, auto st0) {
  if (al_truthy(truth)) {
    const auto sel = xa_gtyp_or_filter_may(bn, ms, st0, nullptr);
    if (al_is_null(sel)) {
      return nullptr;
    } else if (al_is_null(al_tail(sel)) &&
      al_is_pair(al_head(sel)) &&
      al_equal(al_head(al_head(sel)), "tp")) {
      const auto rk = xa_gtyp_tp_pred_kind(bn);
      return al_cons(true, al_if(al_is_null(rk), [&]() { return al_head(sel); }, [&]() { return al_list("tp", al_nth(int64_t{1}, al_head(sel)), rk); }));
    } else {
      return al_cons(true, xa_gtyp_mk_or(sel));
    }
  } else {
    const auto sel = xa_gtyp_or_filter_keep(bn, ms, st0, nullptr);
    if (al_equal(sel, ms)) {
      return nullptr;
    } else if (al_is_null(sel) && al_is_null(isopt)) {
      return nullptr;
    } else {
      return al_cons(true, xa_gtyp_mk_or(al_if(al_truthy(isopt), [&]() { return al_cons("nil", sel); }, [&]() { return sel; })));
    }
  }
}

/// Tests whether a union member is exactly the concrete or generic struct/ADT named `base`.
[[nodiscard]] AlVal xa_gtyp_sp_member_must_p(auto base, auto m) {
  return (al_equal(m, al_cat("struct:", base)) ||
    (al_is_pair(m) && al_equal(al_head(m), "g") && al_equal(al_nth(int64_t{1}, m), base)));
}

/// Tests whether a union member could be the struct/ADT named `base`: an exact match (a newtype over `base`
/// included, read through its erased base), an unknown runtime kind, or (for a BOXED struct only) a vector/tuple
/// member whose slot-0 header kind can actually hold `base`'s tag (`xa-mty-vec-sym-p`).
[[nodiscard]] AlVal xa_gtyp_sp_member_may_p(auto base, auto m, auto boxed, auto subst, auto st0) {
  const auto k = xa_gtyp_member_kind_st(m, st0);
  const auto rm = xa_mty_nt_rt_member(m, st0);
  return al_or(
    xa_gtyp_sp_member_must_p(base, rm),
    [&]() -> AlVal {
      return al_or(
        al_is_null(k),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(boxed)),
            [&]() -> AlVal {
              return al_and(
                (al_equal(k, "vec") || al_equal(k, "tuple")),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto cx = al_list(subst, st0);
                    return xa_mty_vec_sym_p(rm, xa_mty_hdr_kind(base, cx), cx);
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

/// Reports whether the struct/ADT named `base` is BOXED (a tagged vector) rather than an unboxed raw
/// all-`i64` / all-`f64` struct; unknown names stay boxed, the conservative answer.
[[nodiscard]] AlVal xa_gtyp_struct_boxed_p(auto base, auto st0) {
  const auto srec = xa_sb_get_val(al_cat("struct:", base), st0);
  if (al_is_null(srec) || al_is_null(al_is_int(al_head(srec)))) {
    return true;
  } else {
    const auto isgen = (!(al_is_null(xa_sb_get_val(al_cat(" ?gstruct:", base), st0))));
    const auto isf64 = al_and(al_is_null(isgen), [&]() -> AlVal { return xa_typ_all_f64_fields_p(al_tail(srec)); });
    const auto isi64 = al_and(
      al_is_null(isgen),
      [&]() -> AlVal {
        return al_and(al_is_null(isf64), [&]() -> AlVal { return xa_typ_all_i64_fields_p(al_tail(srec)); });
      }
    );
    return (al_is_null(isf64) && al_is_null(isi64));
  }
}

/// True-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate. On an unboxed raw struct, which no
/// plain vector can spoof, an opaque `"__unk__"` member becomes the struct itself: the test proves its value is one,
/// but not that it is a value of a newtype member over the struct, so it must not merge into one.
[[nodiscard]] AlVal xa_gtyp_or_filter_sp_may(auto base, auto ms, auto boxed, auto subst, auto st0, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_or_filter_sp_may(
      base,
      al_tail(ms),
      boxed,
      subst,
      st0,
      [&]() -> AlVal {
        if (al_is_null(boxed) && al_equal(al_head(ms), "__unk__")) {
          return al_cons(al_cat("struct:", base), acc);
        } else if (al_truthy(xa_gtyp_sp_member_may_p(base, al_head(ms), boxed, subst, st0))) {
          return al_cons(al_head(ms), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// False-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate.
[[nodiscard]] AlVal xa_gtyp_or_filter_sp_keep(auto base, auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_or_filter_sp_keep(
      base,
      al_tail(ms),
      al_if(al_truthy(xa_gtyp_sp_member_must_p(base, al_head(ms))), [&]() { return acc; }, [&]() { return al_cons(al_head(ms), acc); })
    );
  }
}

/// Narrows a closed-union local through a compiler-generated struct/ADT predicate; `boxed` says whether
/// the struct is a tagged vector, which decides if anonymous vector-shaped members survive the true branch.
[[nodiscard]] AlVal xa_gtyp_narrow_or_sp(auto base, auto ms, auto isopt, auto truth, auto boxed, auto subst, auto st0) {
  if (al_truthy(truth)) {
    const auto sel = xa_gtyp_or_filter_sp_may(base, ms, boxed, subst, st0, nullptr);
    if (al_is_null(sel)) {
      return nullptr;
    } else {
      return al_cons(true, xa_gtyp_mk_or(sel));
    }
  } else {
    const auto sel = xa_gtyp_or_filter_sp_keep(base, ms, nullptr);
    if (al_equal(xa_list_len(sel), xa_list_len(ms))) {
      return nullptr;
    } else if (al_is_null(sel) && al_is_null(isopt)) {
      return nullptr;
    } else {
      return al_cons(true, xa_gtyp_mk_or(al_if(al_truthy(isopt), [&]() { return al_cons("nil", sel); }, [&]() { return sel; })));
    }
  }
}

/// Narrows a local's generic type under a genuine `<Struct>-p` / `<Data>-p` test, covering nullable, closed-union (a
/// fold's two-sided union included, member by member), and rigid `("tp" a)` / `("tp" a "vec")` locals; `strict`
/// requires an admissible source-level positive narrowing, `boxed` marks a tagged-vector layout (which does not narrow
/// rigid params under `--strict-types` because `<base>-p` is a tag-and-length check), and structs with effect claims
/// (or pids/closures/generics for rigid params) are never narrowed into.
[[nodiscard]] AlVal xa_gtyp_narrow_struct_type(auto base, auto cur, auto truth, auto strict, auto boxed, auto subst, auto st0) {
  const auto isopt = (al_is_pair(cur) && al_equal(al_head(cur), "?"));
  const auto inner0 = al_if(al_truthy(isopt), [&]() { return al_nth(int64_t{1}, cur); }, [&]() { return cur; });
  const auto inner = al_if(al_truthy(xa_gtyp_ea_p(inner0)), [&]() { return nullptr; }, [&]() { return inner0; });
  if (al_truthy(xa_gtyp_or_p(inner))) {
    return xa_gtyp_narrow_or_sp(base, al_nth(int64_t{1}, inner), isopt, truth, boxed, subst, st0);
  } else if (al_truthy(xa_gtyp_ja_p(inner))) {
    if (al_truthy(xa_gtyp_nom_claim_p(al_cat("struct:", base), subst)) ||
      al_truthy(xa_gtyp_nom_negclaim_p(al_cat("struct:", base), subst))) {
      return nullptr;
    } else {
      return xa_gtyp_narrow_struct_type(base, nullptr, truth, strict, boxed, subst, st0);
    }
  } else if (al_is_pair(inner) && al_equal(al_head(inner), "u")) {
    const auto ms = xa_gtyp_u_members(al_list(inner), nullptr);
    if (al_truthy(xa_gtyp_u_unk_member_p(ms))) {
      return nullptr;
    } else {
      return xa_gtyp_narrow_or_sp(base, ms, isopt, truth, boxed, subst, st0);
    }
  } else if (al_truthy(truth)) {
    if (al_truthy(xa_gtyp_sp_member_must_p(base, inner))) {
      return al_cons(true, inner);
    } else if (al_is_pair(inner) && al_equal(al_head(inner), "tp")) {
      const auto rk = xa_gtyp_tp_ref_kind(inner);
      const auto sstr = al_cat("struct:", base);
      if (al_equal(rk, sstr)) {
        return al_cons(true, inner);
      } else if ((al_is_null(rk) || al_equal(rk, "vec")) &&
        al_is_null(xa_gtyp_nom_claim_p(sstr, subst)) &&
        (al_is_null(strict) ||
          ((al_is_null(boxed) || al_is_null(xa_gtyp_subst_strict_p(subst))) &&
            al_truthy(xa_gtyp_struct_tp_narrow_ok_p(base, st0, subst))))) {
        return al_cons(true, al_list("tp", al_nth(int64_t{1}, inner), sstr));
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_gtyp_nom_claim_p(al_cat("struct:", base), subst)) ||
      al_truthy(xa_gtyp_nom_negclaim_p(al_cat("struct:", base), subst))) {
      return nullptr;
    } else if (al_truthy(boxed) &&
      (!al_is_null(strict)) &&
      al_truthy(xa_gtyp_subst_strict_p(subst)) &&
      (!(al_equal(inner, "__err__")))) {
      return nullptr;
    } else if (al_is_null(strict) ||
      al_is_null(inner) ||
      (al_is_null(boxed) && al_equal(inner, "__unk__")) ||
      al_equal(inner, "vec") ||
      al_equal(inner, "__err__") ||
      (al_is_pair(inner) && (al_equal(al_head(inner), "uv") || al_equal(al_head(inner), "u")))) {
      return al_cons(true, al_cat("struct:", base));
    } else {
      return nullptr;
    }
  } else if (al_truthy(isopt) && al_truthy(xa_gtyp_sp_member_must_p(base, inner))) {
    return al_cons(true, "nil");
  } else {
    return nullptr;
  }
}

/// Reports whether `inner` is unknown (`any`/`__unk__`/`uv`/`u`/`__err__`) or already equal to `target` for safe positive narrowing.
[[nodiscard]] AlVal xa_gtyp_narrow_scalar_ok_p(auto inner, auto target) {
  return (al_is_null(inner) ||
    al_equal(inner, target) ||
    al_equal(inner, "__err__") ||
    al_equal(inner, "__unk__") ||
    (al_is_pair(inner) && (al_equal(al_head(inner), "uv") || al_equal(al_head(inner), "u"))));
}

/// Tests whether 1-arg builtin predicate `bn` is exactly the kind test of a length-indexed vector term, so
/// narrowing keeps the length index instead of collapsing to the unindexed kind.
[[nodiscard]] AlVal xa_gtyp_vn_pred_match_p(auto bn, auto inner) {
  return al_and(
    xa_gtyp_vn_p(inner),
    [&]() -> AlVal {
      return (al_equal(bn, al_cat(al_nth(int64_t{1}, inner), "p")) ||
        (al_equal(al_nth(int64_t{1}, inner), "vec") && al_equal(bn, "__xa_plain_vec_p")));
    }
  );
}

/// Names the 1-argument builtins `xa-gtyp-narrow-pred-type` actually narrows on. Every other builtin
/// (`len`, `f64-vec-len`, `vec-len`, ...) only reads its argument, so a truthy result says nothing about
/// the argument's type and must never narrow it (least of all to the bottom type `"__err__"`).
[[nodiscard]] AlVal xa_gtyp_narrow_pred_bn_p(auto bn) {
  return al_or(
    al_equal(bn, "strbufp"),
    [&]() -> AlVal {
      return al_or(
        xa_str_in(
          bn,
          "stringp",
          "f64p",
          "numberp",
          "integerp",
          "fixnump",
          "symbolp",
          "slicep",
          "pidp"
        ),
        [&]() -> AlVal {
          return al_or(
            xa_str_in(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
            [&]() -> AlVal {
              return al_or(
                xa_str_in(bn, "pvecp", "mapp", "pairp", "functionp", "futurep"),
                [&]() -> AlVal {
                  return xa_str_in(bn, "vecp", "__xa_plain_vec_p");
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Members of the two-sided union `("u" a b)` a fold builds (`map-fold`, `pfold`), nested two-sided and closed unions
/// flattened in order.
[[nodiscard]] AlVal xa_gtyp_u_members(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(stk)) && al_equal(al_head(al_head(stk)), "u")) {
    return xa_gtyp_u_members(
      al_cons(al_nth(int64_t{1}, al_head(stk)), al_cons(al_nth(int64_t{2}, al_head(stk)), al_tail(stk))),
      acc
    );
  } else if (al_truthy(xa_gtyp_or_p(al_head(stk)))) {
    return xa_gtyp_u_members(
      xa_rev_prepend(al_reverse(al_nth(int64_t{1}, al_head(stk))), al_tail(stk)),
      acc
    );
  } else {
    return xa_gtyp_u_members(al_tail(stk), al_cons(al_head(stk), acc));
  }
}

/// True when a member list holds an unknown member (`any`), which would absorb a narrowed union into `any`.
[[nodiscard]] AlVal xa_gtyp_u_unk_member_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_is_null(al_head(ms))) {
    return true;
  } else {
    return xa_gtyp_u_unk_member_p(al_tail(ms));
  }
}

/// Narrows a fold's two-sided union `u` through 1-arg builtin predicate `bn` member by member, as a closed union narrows
/// (`xa-gtyp-narrow-or-pred`): a held `functionp` keeps `(fn (Port) i64)` rather than the bare `fn` that accepts every
/// argument, and a held test no member can pass leaves the branch dead (bottom). A union with an unknown member stays
/// as it is, so every use still checks it member by member.
[[nodiscard]] AlVal xa_gtyp_narrow_u_pred(auto bn, auto u, auto isopt, auto truth, auto st0) {
  const auto ms = xa_gtyp_u_members(al_list(u), nullptr);
  if (al_truthy(xa_gtyp_u_unk_member_p(ms))) {
    return nullptr;
  } else if (al_truthy(truth) && al_is_null(xa_gtyp_or_filter_may(bn, ms, st0, nullptr))) {
    return al_cons(true, "__err__");
  } else {
    return xa_gtyp_narrow_or_pred(bn, ms, isopt, truth, st0);
  }
}

/// Narrows a nominal newtype local `inner` (`"nt:<n>:<rk>"` or a generic newtype term) through 1-arg builtin predicate
/// `bn` by the runtime kind of its erased base (`xa-gtyp-member-kind-st`), as a closed union narrows a newtype member: a
/// held test keeps the newtype, its identity and the obligations its base owes, unless no base value can pass the test,
/// which leaves the branch dead (bottom); a failed test on `(? N)` leaves `nil` only when every base value passes it.
[[nodiscard]] AlVal xa_gtyp_narrow_nt_pred(auto bn, auto inner, auto isopt, auto truth, auto st0) {
  const auto k = xa_gtyp_member_kind_st(inner, st0);
  if (al_truthy(truth)) {
    return al_cons(true, al_if(al_truthy(xa_gtyp_pred_kind_may_p(bn, k)), [&]() { return inner; }, [&]() { return "__err__"; }));
  } else if (al_truthy(isopt) && al_truthy(xa_gtyp_pred_kind_must_p(bn, k))) {
    return al_cons(true, "nil");
  } else {
    return nullptr;
  }
}

/// Narrows a local variable's type `cur` when a 1-arg builtin predicate `bn` holds (`truth=t`) or fails (`truth=nil` on `(? T)`
/// or a closed union), refining rigid `("tp" a)` to `("tp" a kind)` under non-`pid` positive predicates (through a nullable
/// `(? ("tp" a))` too) while keeping `pidp` closed against `(pid M)` erasure. A fold's two-sided union is filtered
/// member by member and a newtype is read through its erased base (`xa-gtyp-narrow-u-pred`, `xa-gtyp-narrow-nt-pred`),
/// never traded for the predicate's bare kind. A non-predicate builtin narrows nothing.
[[nodiscard]] AlVal xa_gtyp_narrow_pred_type(auto bn, auto cur, auto truth, auto st0) {
  const auto isopt = (al_is_pair(cur) && al_equal(al_head(cur), "?"));
  const auto inner0 = al_if(al_truthy(isopt), [&]() { return al_nth(int64_t{1}, cur); }, [&]() { return cur; });
  const auto inner = al_if(al_truthy(xa_gtyp_ea_p(inner0)), [&]() { return nullptr; }, [&]() { return inner0; });
  if (al_is_null(xa_gtyp_narrow_pred_bn_p(bn))) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_or_p(inner))) {
    return xa_gtyp_narrow_or_pred(bn, al_nth(int64_t{1}, inner), isopt, truth, st0);
  } else if (al_truthy(xa_gtyp_ja_p(inner))) {
    return xa_gtyp_narrow_ja_pred(bn, inner, isopt, truth, st0);
  } else if (al_is_pair(inner) && al_equal(al_head(inner), "u")) {
    return xa_gtyp_narrow_u_pred(bn, inner, isopt, truth, st0);
  } else if (al_truthy(xa_mty_nt_member_p(inner, st0))) {
    return xa_gtyp_narrow_nt_pred(bn, inner, isopt, truth, st0);
  } else if (al_is_pair(inner) && al_equal(al_head(inner), "tp")) {
    const auto rk = al_if(al_truthy(truth), [&]() { return xa_gtyp_tp_pred_kind(bn); }, [&]() { return nullptr; });
    if (!al_is_null(rk)) {
      return al_cons(true, al_list("tp", al_nth(int64_t{1}, inner), rk));
    } else {
      return nullptr;
    }
  } else if (al_is_null(truth)) {
    if (al_truthy(isopt) &&
      ((al_equal(bn, "stringp") && al_equal(inner, "str")) ||
        (al_equal(bn, "f64p") && al_equal(inner, "f64")) ||
        (al_equal(bn, "numberp") && al_truthy(xa_str_in(inner, "i64", "i64b", "int"))) ||
        (al_equal(bn, "integerp") && al_truthy(xa_str_in(inner, "i64", "i64b", "int"))) ||
        (al_equal(bn, "symbolp") && (al_equal(inner, "sym") || al_truthy(xa_sym_lit_p(inner)))) ||
        (al_equal(bn, "slicep") && al_equal(inner, "slice")) ||
        (al_equal(bn, "strbufp") && al_equal(inner, "strbuf")) ||
        (al_equal(bn, "ext-bytes-p") && al_equal(inner, "ext-bytes")) ||
        (al_equal(bn, "mut-bytes-p") && al_equal(inner, "mut-bytes")) ||
        (al_equal(bn, "pidp") &&
          (al_equal(inner, "pid") ||
            (al_is_pair(inner) &&
              al_equal(al_head(inner), "g") &&
              al_equal(al_nth(int64_t{1}, inner), "pid")))) ||
        al_truthy(xa_gtyp_vn_pred_match_p(bn, inner)) ||
        (al_equal(bn, "i64-vecp") && al_equal(inner, "i64-vec")) ||
        (al_equal(bn, "f64-vecp") && al_equal(inner, "f64-vec")) ||
        (al_equal(bn, "f32-vecp") && al_equal(inner, "f32-vec")) ||
        (al_equal(bn, "i32-vecp") && al_equal(inner, "i32-vec")) ||
        (al_equal(bn, "u8-vecp") && al_equal(inner, "u8-vec")) ||
        (al_equal(bn, "pvecp") &&
          (al_equal(inner, "pvec") ||
            (al_is_pair(inner) &&
              al_equal(al_head(inner), "g") &&
              al_equal(al_nth(int64_t{1}, inner), "pvec")))) ||
        (al_equal(bn, "mapp") &&
          (al_equal(inner, "map") ||
            al_truthy(xa_gtrec_term_p(inner)) ||
            (al_is_pair(inner) &&
              (al_equal(al_head(inner), "g") || al_equal(al_head(inner), "m")) &&
              al_equal(al_nth(int64_t{1}, inner), "map")))) ||
        (al_equal(bn, "pairp") &&
          (al_equal(inner, "pair") ||
            (al_is_pair(inner) &&
              al_equal(al_head(inner), "g") &&
              al_equal(al_nth(int64_t{1}, inner), "pair")))) ||
        (al_equal(bn, "functionp") &&
          (al_equal(inner, "fn") || (al_is_pair(inner) && al_equal(al_head(inner), "fn")))) ||
        (al_equal(bn, "futurep") &&
          (al_equal(inner, "future") ||
            (al_is_pair(inner) &&
              al_equal(al_head(inner), "g") &&
              al_equal(al_nth(int64_t{1}, inner), "future")))) ||
        (al_equal(bn, "vecp") &&
          (al_equal(inner, "vec") ||
            (al_is_str(inner) && al_truthy(xa_typ_is_struct_p(inner))) ||
            (al_is_pair(inner) &&
              al_equal(al_head(inner), "h") &&
              al_equal(al_nth(int64_t{1}, inner), "vec")) ||
            (al_is_pair(inner) &&
              al_equal(al_head(inner), "g") &&
              (!(al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, inner))))) &&
              (!(al_truthy(xa_str_in(al_nth(int64_t{1}, inner), "list", "pair", "map", "pvec", "future", "pid"))))))))) {
      return al_cons(true, "nil");
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_gtyp_vn_p(inner))) {
    if (al_truthy(xa_gtyp_vn_pred_match_p(bn, inner))) {
      return al_cons(true, inner);
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "stringp")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "str"))) {
      return al_cons(true, "str");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "f64p")) {
    if (al_equal(inner, "num") || al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "f64"))) {
      return al_cons(true, "f64");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "numberp")) {
    if (al_truthy(xa_str_in(inner, "i64", "i64b", "int", "num", "f64"))) {
      return al_cons(true, inner);
    } else if (al_equal(inner, "__unk__")) {
      return al_cons(true, "int");
    } else {
      return nullptr;
    }
  } else if (al_equal(bn, "integerp")) {
    if (al_equal(inner, "i64")) {
      return al_cons(true, "i64");
    } else if (al_truthy(xa_str_in(inner, "i64b", "int", "num"))) {
      return al_cons(true, "int");
    } else if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "int"))) {
      return al_cons(true, "int");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "fixnump")) {
    if (al_truthy(xa_str_in(inner, "i64", "i64b", "int", "num")) ||
      al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "i64"))) {
      return al_cons(true, "i64");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "symbolp")) {
    if (al_equal(inner, "bool") || al_equal(inner, "nil")) {
      return nullptr;
    } else if (al_truthy(xa_sym_lit_p(inner))) {
      return al_cons(true, inner);
    } else if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "sym"))) {
      return al_cons(true, "sym");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "slicep")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "slice"))) {
      return al_cons(true, "slice");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "strbufp")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "strbuf"))) {
      return al_cons(true, "strbuf");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "ext-bytes-p")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "ext-bytes"))) {
      return al_cons(true, "ext-bytes");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "mut-bytes-p")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "mut-bytes"))) {
      return al_cons(true, "mut-bytes");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "pidp")) {
    if (al_equal(inner, "__unk__")) {
      return al_cons(true, "__unk__");
    } else if (al_is_pair(inner) &&
      al_equal(al_head(inner), "g") &&
      al_equal(al_nth(int64_t{1}, inner), "pid")) {
      return al_cons(true, inner);
    } else if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "pid"))) {
      return al_cons(true, "pid");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "i64-vecp")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "i64-vec"))) {
      return al_cons(true, "i64-vec");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "f64-vecp")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "f64-vec"))) {
      return al_cons(true, "f64-vec");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "f32-vecp")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "f32-vec"))) {
      return al_cons(true, "f32-vec");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "i32-vecp")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "i32-vec"))) {
      return al_cons(true, "i32-vec");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "u8-vecp")) {
    if (al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "u8-vec"))) {
      return al_cons(true, "u8-vec");
    } else {
      return al_cons(true, "__err__");
    }
  } else if (al_equal(bn, "pvecp")) {
    if (al_equal(inner, "__unk__")) {
      return al_cons(true, al_list("g", "pvec", al_list("__unk__")));
    } else if (al_equal(inner, "pvec") ||
      (al_is_pair(inner) &&
        al_equal(al_head(inner), "g") &&
        al_equal(al_nth(int64_t{1}, inner), "pvec"))) {
      return al_cons(true, inner);
    } else if (al_is_null(inner0)) {
      return nullptr;
    } else {
      return al_cons(true, "pvec");
    }
  } else if (al_equal(bn, "mapp")) {
    if (al_equal(inner, "__unk__")) {
      return al_cons(true, al_list("g", "map", al_list("__unk__", "__unk__")));
    } else if (al_equal(inner, "map") ||
      al_truthy(xa_gtrec_term_p(inner)) ||
      (al_is_pair(inner) &&
        (al_equal(al_head(inner), "g") || al_equal(al_head(inner), "m")) &&
        al_equal(al_nth(int64_t{1}, inner), "map"))) {
      return al_cons(true, inner);
    } else if (al_is_null(inner0)) {
      return nullptr;
    } else {
      return al_cons(true, "map");
    }
  } else if (al_equal(bn, "pairp")) {
    if (al_equal(inner, "__unk__")) {
      return al_cons(true, al_list("g", "pair", al_list("__unk__", "__unk__")));
    } else if (al_equal(inner, "pair") ||
      al_equal(inner, "list") ||
      (al_is_pair(inner) &&
        (al_equal(al_head(inner), "g") || al_equal(al_head(inner), "h")) &&
        (al_equal(al_nth(int64_t{1}, inner), "pair") || al_equal(al_nth(int64_t{1}, inner), "list")))) {
      return al_cons(true, inner);
    } else if (al_is_null(inner0)) {
      return nullptr;
    } else {
      return al_cons(true, "pair");
    }
  } else if (al_equal(bn, "functionp")) {
    if (al_equal(inner, "__unk__")) {
      return al_cons(true, "__unk__");
    } else if (al_equal(inner, "fn") || (al_is_pair(inner) && al_equal(al_head(inner), "fn"))) {
      return al_cons(true, inner);
    } else if (al_is_null(inner0)) {
      return nullptr;
    } else {
      return al_cons(true, "fn");
    }
  } else if (al_equal(bn, "futurep")) {
    if (al_equal(inner, "__unk__")) {
      return al_cons(true, al_list("g", "future", al_list("__unk__")));
    } else if (al_equal(inner, "future") ||
      (al_is_pair(inner) &&
        al_equal(al_head(inner), "g") &&
        al_equal(al_nth(int64_t{1}, inner), "future"))) {
      return al_cons(true, inner);
    } else if (al_is_null(inner0)) {
      return nullptr;
    } else {
      return al_cons(true, "future");
    }
  } else if (al_equal(bn, "vecp") || al_equal(bn, "__xa_plain_vec_p")) {
    if (al_equal(inner, "__unk__")) {
      return al_cons(true, al_list("g", "vec", al_list("__unk__")));
    } else if (al_equal(inner, "vec") ||
      al_equal(inner, "pvec") ||
      (al_is_str(inner) && al_truthy(xa_typ_is_struct_p(inner))) ||
      (al_is_pair(inner) &&
        al_equal(al_head(inner), "h") &&
        al_equal(al_nth(int64_t{1}, inner), "vec")) ||
      (al_is_pair(inner) &&
        al_equal(al_head(inner), "g") &&
        (!(al_truthy(xa_gtrec_name_p(al_nth(int64_t{1}, inner))))) &&
        (!(al_truthy(xa_str_in(al_nth(int64_t{1}, inner), "list", "pair", "map", "future", "pid")))))) {
      return al_cons(true, inner);
    } else if (al_is_null(inner0)) {
      return nullptr;
    } else {
      return al_cons(true, "vec");
    }
  } else {
    return nullptr;
  }
}

/// Verifies that top-level `<base>-p` is the unmodified compiler-generated struct or ADT predicate (not a user redef).
[[nodiscard]] AlVal xa_gtyp_gen_pred_p(auto rhn, auto base, auto funs, auto st0) {
  const auto frec = xa_sb_get_val(rhn, funs);
  if (al_is_null(frec) ||
    (!(al_equal(al_nth(int64_t{1}, frec), int64_t{1}))) ||
    al_is_null(al_is_pair(al_nth(int64_t{3}, frec))) ||
    (!(al_is_null(al_tail(al_nth(int64_t{3}, frec)))))) {
    return nullptr;
  } else {
    const auto b0 = al_head(al_nth(int64_t{3}, frec));
    const auto srec = xa_sb_get_val(al_cat("struct:", base), st0);
    if ((!al_is_null(srec)) && al_is_int(al_head(srec)) && (al_head(srec) >= int64_t{0})) {
      const auto nf = al_head(srec);
      const auto tag = al_sym(al_cat("__struct_", base));
      const auto isgen = (!(al_is_null(xa_sb_get_val(al_cat(" ?gstruct:", base), st0))));
      const auto isf64 = al_and(al_is_null(isgen), [&]() -> AlVal { return xa_typ_all_f64_fields_p(al_tail(srec)); });
      const auto isi64 = al_and(
        al_is_null(isgen),
        [&]() -> AlVal {
          return al_and(al_is_null(isf64), [&]() -> AlVal { return xa_typ_all_i64_fields_p(al_tail(srec)); });
        }
      );
      if (al_truthy(isf64)) {
        return al_equal(b0, al_list(al_sym("__xa_raw_f64_struct_p"), al_sym("v"), nf, al_list(al_sym("quote"), tag)));
      } else if (al_truthy(isi64)) {
        return al_equal(b0, al_list(al_sym("__xa_raw_i64_struct_p"), al_sym("v"), nf, al_list(al_sym("quote"), tag)));
      } else {
        return al_and(
          al_is_pair(b0),
          [&]() -> AlVal {
            return al_and(
              al_equal(al_head(b0), al_sym("and")),
              [&]() -> AlVal {
                return al_and(
                  al_equal(xa_list_len(al_tail(b0)), int64_t{2}),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      const auto p1 = al_nth(int64_t{1}, b0);
                      const auto p2 = al_nth(int64_t{2}, b0);
                      return al_and(
                        al_is_pair(p1),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_sym(al_head(p1)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_list_len(al_tail(p1)), int64_t{1}),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_nth(int64_t{1}, p1), al_sym("v")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (al_equal(al_str(al_head(p1)), "__xa_plain_vec_p") ||
                                          al_equal(xa_bi_name(al_str(al_head(p1))), "vecp")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_pair(p2),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(al_head(p2), al_sym("and")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(xa_list_len(al_tail(p2)), int64_t{2}),
                                                    [&]() -> AlVal {
                                                      return [&]() -> AlVal {
                                                        const auto p2a = al_nth(int64_t{1}, p2);
                                                        const auto p2b = al_nth(int64_t{2}, p2);
                                                        return (al_is_pair(p2a) &&
                                                          al_is_sym(al_head(p2a)) &&
                                                          al_equal(xa_bi_name(al_str(al_head(p2a))), "fx=") &&
                                                          al_equal(xa_list_len(al_tail(p2a)), int64_t{2}) &&
                                                          al_equal(al_nth(int64_t{2}, p2a), (nf + int64_t{1})) &&
                                                          al_is_pair(al_nth(int64_t{1}, p2a)) &&
                                                          al_is_sym(al_head(al_nth(int64_t{1}, p2a))) &&
                                                          al_equal(xa_bi_name(al_str(al_head(al_nth(int64_t{1}, p2a)))), "vec-len") &&
                                                          al_equal(xa_list_len(al_tail(al_nth(int64_t{1}, p2a))), int64_t{1}) &&
                                                          al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, p2a)), al_sym("v")) &&
                                                          al_is_pair(p2b) &&
                                                          al_is_sym(al_head(p2b)) &&
                                                          al_equal(xa_bi_name(al_str(al_head(p2b))), "eq") &&
                                                          al_equal(xa_list_len(al_tail(p2b)), int64_t{2}) &&
                                                          al_equal(al_nth(int64_t{2}, p2b), al_list(al_sym("quote"), tag)) &&
                                                          al_is_pair(al_nth(int64_t{1}, p2b)) &&
                                                          al_is_sym(al_head(al_nth(int64_t{1}, p2b))) &&
                                                          al_equal(xa_bi_name(al_str(al_head(al_nth(int64_t{1}, p2b)))), "vec-ref") &&
                                                          al_equal(xa_list_len(al_tail(al_nth(int64_t{1}, p2b))), int64_t{2}) &&
                                                          al_equal(al_nth(int64_t{1}, al_nth(int64_t{1}, p2b)), al_sym("v")) &&
                                                          al_equal(al_nth(int64_t{2}, al_nth(int64_t{1}, p2b)), int64_t{0}));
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
                      );
                    }();
                  }
                );
              }
            );
          }
        );
      }
    } else if ((!al_is_null(srec)) &&
      al_is_int(al_head(srec)) &&
      al_equal(al_head(srec), int64_t{-1}) &&
      al_is_pair(al_tail(srec))) {
      const auto drec = al_tail(srec);
      const auto dbase = al_head(drec);
      const auto dhi = (dbase + xa_list_len(al_nth(int64_t{1}, drec)));
      return al_equal(b0, al_list(
        al_sym("if"),
        al_list(al_sym("vecp"), al_sym("x")),
        al_list(
          al_sym("if"),
          al_list(al_sym(">="), al_list(al_sym("vec-len"), al_sym("x")), int64_t{1}),
          al_list(
            al_sym("let"),
            al_list(al_list(al_sym("__dt"), al_list(al_sym("vec-ref"), al_sym("x"), int64_t{0}))),
            al_list(
              al_sym("if"),
              al_list(al_sym("numberp"), al_sym("__dt")),
              al_list(
                al_sym("if"),
                al_list(al_sym(">="), al_sym("__dt"), dbase),
                al_list(al_sym("<"), al_sym("__dt"), dhi),
                nullptr
              ),
              nullptr
            )
          ),
          nullptr
        ),
        nullptr
      ));
    } else {
      return nullptr;
    }
  }
}

/// Pushes every condition in `xs` paired with polarity `truth` onto narrowing worklist `stk`.
[[nodiscard]] AlVal xa_gtyp_narrow_push(auto xs, auto truth, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_gtyp_narrow_push(al_tail(xs), truth, al_cons(al_cons(al_head(xs), truth), stk));
  }
}

/// Polarity-aware flow-sensitive type narrowing for `if`, `cond`, `and`, `or` handling nullable vars,
/// `(null x)`, `(not c)`, builtin type predicates, genuine `<struct>-p`/`<data>-p` predicates, and ADT tags.
[[nodiscard]] AlVal xa_gtyp_narrow_env_loop(auto stk, auto env, auto state, auto dyn) {
  if (al_is_null(stk)) {
    return env;
  } else {
    const auto it = al_head(stk);
    const auto c = al_head(it);
    const auto truth = al_tail(it);
    const auto rem = al_tail(stk);
    const auto mset = al_at_c<4>(state);
    if (al_is_sym(c) && (!al_is_null(c))) {
      const auto vnm = al_str(c);
      const auto hit = al_if(al_truthy(xa_sb_has_p(vnm, mset)), [&]() { return nullptr; }, [&]() { return xa_avl_get(vnm, al_head(env)); });
      if (al_is_null(hit)) {
        return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
      } else {
        const auto cur = xa_gtyp_deref(al_tail(hit), al_head(dyn));
        if (al_is_pair(cur) && al_equal(al_head(cur), "?")) {
          return xa_gtyp_narrow_env_loop(
            rem,
            xa_gtyp_env_put(
              vnm,
              al_if(al_truthy(truth), [&]() { return al_nth(int64_t{1}, cur); }, [&]() { return "nil"; }),
              env
            ),
            state,
            dyn
          );
        } else {
          return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
        }
      }
    } else if (!(al_is_pair(c) && al_is_sym(al_head(c)))) {
      return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
    } else {
      const auto hd = al_head(c);
      const auto args = al_tail(c);
      const auto xar_case_k = hd;
      if (al_equal(xar_case_k, al_sym("and"))) {
        if (al_truthy(truth)) {
          return xa_gtyp_narrow_env_loop(
            xa_gtyp_narrow_push(al_reverse(args), true, rem),
            env,
            state,
            dyn
          );
        } else {
          return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
        }
      } else if (al_equal(xar_case_k, al_sym("or"))) {
        if (al_is_null(truth)) {
          return xa_gtyp_narrow_env_loop(
            xa_gtyp_narrow_push(al_reverse(args), nullptr, rem),
            env,
            state,
            dyn
          );
        } else if (al_is_pair(args) && al_is_null(al_tail(args))) {
          return xa_gtyp_narrow_env_loop(al_cons(al_cons(al_head(args), true), rem), env, state, dyn);
        } else {
          return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
        }
      } else if (al_equal(xar_case_k, al_sym("not"))) {
        if (al_truthy(xa_gtyp_unshadowed_bi_p("not", env, state)) &&
          al_is_pair(args) &&
          al_is_null(al_tail(args))) {
          return xa_gtyp_narrow_env_loop(
            al_cons(al_cons(al_head(args), (!al_truthy(truth))), rem),
            env,
            state,
            dyn
          );
        } else {
          return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
        }
      } else if (al_equal(xar_case_k, al_sym("null"))) {
        if (al_truthy(xa_gtyp_unshadowed_bi_p("null", env, state)) &&
          al_is_pair(args) &&
          al_is_null(al_tail(args)) &&
          al_is_sym(al_head(args)) &&
          (!al_is_null(al_head(args)))) {
          const auto vnm = al_str(al_head(args));
          const auto hit = al_if(al_truthy(xa_sb_has_p(vnm, mset)), [&]() { return nullptr; }, [&]() { return xa_avl_get(vnm, al_head(env)); });
          if (al_is_null(hit)) {
            return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
          } else {
            const auto cur = xa_gtyp_deref(al_tail(hit), al_head(dyn));
            if (al_truthy(truth) &&
              (al_is_null(cur) ||
                al_equal(cur, "nil") ||
                al_equal(cur, "bool") ||
                al_equal(cur, "__err__") ||
                (al_is_pair(cur) &&
                  (al_equal(al_head(cur), "?") || al_equal(al_head(cur), "uv") || al_equal(al_head(cur), "u"))))) {
              return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, "nil", env), state, dyn);
            } else if (al_truthy(truth) && al_is_pair(cur) && al_equal(al_head(cur), "tp")) {
              return xa_gtyp_narrow_env_loop(
                rem,
                xa_gtyp_env_put(vnm, al_list("tp", al_nth(int64_t{1}, cur), "nil"), env),
                state,
                dyn
              );
            } else if (al_is_null(truth) && al_is_pair(cur) && al_equal(al_head(cur), "?")) {
              return xa_gtyp_narrow_env_loop(
                rem,
                xa_gtyp_env_put(vnm, al_nth(int64_t{1}, cur), env),
                state,
                dyn
              );
            } else {
              return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
            }
          }
        } else {
          return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
        }
      } else {
        const auto rhn = al_str(hd);
        const auto bn = xa_bi_name(rhn);
        if (al_equal(bn, "not") &&
          al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) &&
          al_is_pair(args) &&
          al_is_null(al_tail(args))) {
          return xa_gtyp_narrow_env_loop(
            al_cons(al_cons(al_head(args), (!al_truthy(truth))), rem),
            env,
            state,
            dyn
          );
        } else if (al_equal(bn, "null") &&
          al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) &&
          al_is_pair(args) &&
          al_is_null(al_tail(args)) &&
          al_is_sym(al_head(args)) &&
          (!al_is_null(al_head(args)))) {
          const auto vnm = al_str(al_head(args));
          const auto hit = al_if(al_truthy(xa_sb_has_p(vnm, mset)), [&]() { return nullptr; }, [&]() { return xa_avl_get(vnm, al_head(env)); });
          if (al_is_null(hit)) {
            return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
          } else {
            const auto cur = xa_gtyp_deref(al_tail(hit), al_head(dyn));
            if (al_truthy(truth) &&
              (al_is_null(cur) ||
                al_equal(cur, "nil") ||
                al_equal(cur, "bool") ||
                al_equal(cur, "__err__") ||
                (al_is_pair(cur) &&
                  (al_equal(al_head(cur), "?") || al_equal(al_head(cur), "uv") || al_equal(al_head(cur), "u"))))) {
              return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, "nil", env), state, dyn);
            } else if (al_truthy(truth) && al_is_pair(cur) && al_equal(al_head(cur), "tp")) {
              return xa_gtyp_narrow_env_loop(
                rem,
                xa_gtyp_env_put(vnm, al_list("tp", al_nth(int64_t{1}, cur), "nil"), env),
                state,
                dyn
              );
            } else if (al_is_null(truth) && al_is_pair(cur) && al_equal(al_head(cur), "?")) {
              return xa_gtyp_narrow_env_loop(
                rem,
                xa_gtyp_env_put(vnm, al_nth(int64_t{1}, cur), env),
                state,
                dyn
              );
            } else {
              return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
            }
          }
        } else if (al_is_pair(args) &&
          al_is_null(al_tail(args)) &&
          al_is_sym(al_head(args)) &&
          (!al_is_null(al_head(args)))) {
          const auto vnm = al_str(al_head(args));
          const auto hit = al_if(al_truthy(xa_sb_has_p(vnm, mset)), [&]() { return nullptr; }, [&]() { return xa_avl_get(vnm, al_head(env)); });
          if (al_is_null(hit)) {
            return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
          } else {
            const auto cur = xa_gtyp_deref_raw(al_tail(hit), al_head(dyn));
            const auto is_std_pvecp = (al_equal(rhn, "pvecp") &&
              al_is_null(xa_avl_get("pvecp", al_head(env))) &&
              (al_is_null(al_at_c<13>(state)) ||
                al_is_null(xa_sb_get_val(" ?user_std:pvecp", al_at_c<3>(state)))));
            const auto bi_res = al_if((al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) || al_truthy(is_std_pvecp)), [&]() { return xa_gtyp_narrow_pred_num(bn, cur, truth, al_at_c<3>(state)); }, [&]() { return nullptr; });
            if (!al_is_null(bi_res)) {
              return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, al_tail(bi_res), env), state, dyn);
            } else {
              const auto rlen = al_len(rhn);
              if (al_truthy(al_at_c<14>(state)) &&
                (rlen > int64_t{2}) &&
                (al_at(rhn, al_fx_sub(rlen, int64_t{2})) == int64_t{45}) &&
                ((al_at(rhn, al_fx_sub(rlen, int64_t{1})) == int64_t{112}) ||
                  (al_at(rhn, al_fx_sub(rlen, int64_t{1})) == int64_t{80})) &&
                al_is_null(xa_avl_get(rhn, al_head(env)))) {
                const auto low = al_string_downcase(rhn);
                const auto st0 = al_at_c<3>(state);
                const auto base = al_sub(low, int64_t{0}, al_fx_sub(rlen, int64_t{2}));
                if ((al_truthy(xa_sb_has_p(al_cat("struct:", base), st0)) ||
                    al_truthy(xa_sb_has_p(al_cat("data:", base), st0))) &&
                  al_truthy(xa_gtyp_gen_pred_p(rhn, base, al_at_c<1>(state), st0))) {
                  const auto sres = xa_gtyp_narrow_struct_type(
                    base,
                    cur,
                    truth,
                    true,
                    xa_gtyp_struct_boxed_p(base, st0),
                    al_head(dyn),
                    st0
                  );
                  if (al_is_null(sres)) {
                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
                  } else {
                    return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, al_tail(sres), env), state, dyn);
                  }
                } else {
                  return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
                }
              } else {
                return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
              }
            }
          }
        } else if (al_truthy(truth) &&
          al_truthy(xa_str_in(bn, "has", "map-has")) &&
          al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_is_null(al_tail(al_tail(args))) &&
          al_is_sym(al_head(args)) &&
          (!al_is_null(al_head(args))) &&
          al_truthy(xa_rec_kw_lit_p(al_nth(int64_t{1}, args))) &&
          al_is_null(xa_sb_has_p(al_str(al_head(args)), mset))) {
          return xa_gtyp_narrow_env_loop(
            rem,
            xa_gtrec_narrow_has_env(
              al_str(al_head(args)),
              al_str(al_nth(int64_t{1}, al_nth(int64_t{1}, args))),
              env,
              dyn
            ),
            state,
            dyn
          );
        } else if (al_truthy(xa_str_in(bn, "eq", "equal")) &&
          al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) &&
          al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_is_null(al_tail(al_tail(args))) &&
          (!(al_is_null(xa_sym_eq_test_pair(args, al_at_c<4>(state)))))) {
          return xa_gtyp_narrow_env_loop(
            rem,
            xa_sym_narrow_eq_env(args, env, state, dyn, truth),
            state,
            dyn
          );
        } else if (al_equal(rhn, "__xa_raw_f64_struct_p") || al_equal(rhn, "__xa_raw_i64_struct_p")) {
          const auto spr = xa_struct_match_test_pair(c);
          if (al_is_null(spr) || al_truthy(xa_sb_has_p(al_head(spr), mset))) {
            return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
          } else {
            const auto vnm = al_head(spr);
            const auto base = al_tail(spr);
            const auto hit = xa_avl_get(vnm, al_head(env));
            if (al_is_null(hit)) {
              return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
            } else {
              const auto cur = xa_gtyp_deref_raw(al_tail(hit), al_head(dyn));
              const auto sres = xa_gtyp_narrow_struct_type(
                base,
                cur,
                truth,
                nullptr,
                nullptr,
                al_head(dyn),
                al_at_c<3>(state)
              );
              if (al_is_null(sres)) {
                return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
              } else {
                return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, al_tail(sres), env), state, dyn);
              }
            }
          }
        } else if (al_truthy(truth) && (al_truthy(al_at_c<14>(state)) || al_equal(bn, "eq"))) {
          const auto pr = al_if(al_truthy(al_at_c<14>(state)), [&]() { return xa_gtyp_tag_eq_pair(c, env, state); }, [&]() { return nullptr; });
          if (!al_is_null(pr)) {
            return xa_gtyp_narrow_env_loop(
              rem,
              xa_gtyp_refine_adt_var(al_head(pr), al_tail(pr), env, state, dyn),
              state,
              dyn
            );
          } else {
            return xa_gtyp_narrow_env_loop(
              rem,
              xa_gtyp_narrow_struct_tag_env(c, mset, env, state, dyn),
              state,
              dyn
            );
          }
        } else {
          return xa_gtyp_narrow_env_loop(rem, env, state, dyn);
        }
      }
    }
  }
}

/// Entry point refining `env` along the truthy branch of `condexpr`.
[[nodiscard]] AlVal xa_gtyp_if_then_env(auto condexpr, auto env, auto state, auto dyn) {
  return xa_gtyp_narrow_env_loop(al_list(al_cons(condexpr, true)), env, state, dyn);
}

/// Entry point refining `env` along the falsy branch of `condexpr` (else-branch of `if`, subsequent `cond` arms, later `or` operands).
[[nodiscard]] AlVal xa_gtyp_if_else_env(auto condexpr, auto env, auto state, auto dyn) {
  return xa_gtyp_narrow_env_loop(al_list(al_cons(condexpr, nullptr)), env, state, dyn);
}

/// Refines a generic or concrete ADT scrutinee's per-field types inside a `case` arm (supporting unshadowed
/// `(vec-ref v 0)` and `match`-generated `(if _ (__xa_b_vec-ref v 0) -1)` scrutinees with non-negative tag).
[[nodiscard]] AlVal xa_gtyp_case_arm_env(auto scrut, auto cl, auto env, auto state, auto dyn) {
  if (al_is_pair(al_head(cl)) &&
    al_is_null(al_tail(al_head(cl))) &&
    al_is_int(al_head(al_head(cl)))) {
    const auto tagk = al_head(al_head(cl));
    const auto is_if = (al_is_pair(scrut) &&
      al_is_sym(al_head(scrut)) &&
      al_equal(al_str(al_head(scrut)), "if") &&
      al_equal(xa_list_len(al_tail(scrut)), int64_t{3}));
    const auto s0 = [&]() -> AlVal {
      if (al_truthy(is_if)) {
        if ((tagk >= int64_t{0}) && al_equal(al_nth(int64_t{3}, scrut), int64_t{-1})) {
          return al_nth(int64_t{2}, scrut);
        } else {
          return nullptr;
        }
      } else {
        return scrut;
      }
    }();
    const auto rhn = al_if((al_is_pair(s0) && al_is_sym(al_head(s0))), [&]() { return al_str(al_head(s0)); }, [&]() { return ""; });
    const auto shn = xa_bi_name(rhn);
    if (al_equal(shn, "vec-ref") &&
      al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) &&
      al_equal(xa_list_len(al_tail(s0)), int64_t{2}) &&
      al_is_sym(al_nth(int64_t{1}, s0)) &&
      al_equal(al_nth(int64_t{2}, s0), int64_t{0})) {
      return xa_gtyp_refine_adt_var(al_str(al_nth(int64_t{1}, s0)), tagk, env, state, dyn);
    } else {
      return env;
    }
  } else {
    return env;
  }
}

/// True when any type-argument position `idx .. n-1` of `name` is non-covariant (`'strict`, `'inv`, or `'contra`).
[[nodiscard]] AlVal xa_gtyp_has_noncov_pos_p(auto name, auto mode, auto idx, auto n, auto subst) {
  if (idx >= n) {
    return nullptr;
  } else if (!(al_eq(xa_gtyp_inv_mode_at(name, mode, idx, subst), al_sym("cov")))) {
    return true;
  } else {
    return xa_gtyp_has_noncov_pos_p(name, mode, (idx + int64_t{1}), n, subst);
  }
}

/// Non-raising pass of `xa-gtyp-chk-arg-pairs` wrapped in a call-level length transaction: returns
/// `(-1 . dyn')` when every argument fits and the length system commits, else `(i . dyn)` rolled back.
[[nodiscard]] AlVal xa_gtyp_arg_pairs_fit(auto args, auto exps, auto dyn, auto i) {
  const auto r = xa_gtyp_arg_pairs_fit_loop(args, exps, xa_vlu_tx_open(dyn), i);
  if (al_head(r) < int64_t{0}) {
    const auto cr = xa_vlu_tx_commit(al_tail(r));
    if (al_truthy(al_head(cr))) {
      return al_cons(int64_t{-1}, al_tail(cr));
    } else {
      return al_cons(int64_t{0}, dyn);
    }
  } else {
    return al_cons(al_head(r), dyn);
  }
}

/// Worker of `xa-gtyp-arg-pairs-fit` collecting length equations and gradual absorptions per argument.
[[nodiscard]] AlVal xa_gtyp_arg_pairs_fit_loop(auto args, auto exps, auto dyn, auto i) {
  if (al_is_null(args) || al_is_null(exps)) {
    return al_cons(int64_t{-1}, dyn);
  } else {
    const auto ta = al_head(args);
    const auto tk = al_head(exps);
    if (al_truthy(xa_gtyp_arg_skip_p(ta, tk, dyn))) {
      return xa_gtyp_arg_pairs_fit_loop(
        al_tail(args),
        al_tail(exps),
        al_if(al_is_null(ta), [&]() { return al_cons(xa_vlu_tx_absorb_type(tk, xa_gtyp_absorb_unk_deep(tk, al_head(dyn))), al_tail(dyn)); }, [&]() { return dyn; }),
        (i + int64_t{1})
      );
    } else {
      const auto ur = xa_gtyp_compat_one(ta, tk, dyn);
      if (al_truthy(al_head(ur))) {
        return xa_gtyp_arg_pairs_fit_loop(al_tail(args), al_tail(exps), al_tail(ur), (i + int64_t{1}));
      } else {
        return al_cons(i, dyn);
      }
    }
  }
}

/// Moves the 0-based element `i` of `xs` to the front while keeping all other elements in their original order.
[[nodiscard]] AlVal xa_gtyp_nth_front(auto i, auto xs) {
  return xa_gtyp_nth_front_loop(i, xs, nullptr);
}

/// Tail-recursive worker of `xa-gtyp-nth-front`.
[[nodiscard]] AlVal xa_gtyp_nth_front_loop(auto i, auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return xa_rev_prepend(acc, xs);
  } else if (i <= int64_t{0}) {
    return al_cons(al_head(xs), xa_rev_prepend(acc, al_tail(xs)));
  } else {
    return xa_gtyp_nth_front_loop((i - int64_t{1}), al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Unifies actual call argument types against expected parameter types during generic checking, raising capability
/// errors on function sub-effect mismatches and type errors on all other mismatches. A gradual `any` argument skips
/// the check unless the parameter makes a definite effect claim (`xa-gtyp-eff-cast-bad-p`), which it never satisfies;
/// the open parameter variables it meets become `any` (`xa-gtyp-absorb-unk-deep`). Arguments unify left to right; when
/// a failing argument's expected type contains an invariant, contravariant, or function parameter (directly or inside
/// `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, `(values ...)`), the call is retried from the
/// original substitution first with the failing argument moved to the front (handling e.g. `(two-s (Sink (? i64)) (Sink i64))`)
/// and then with all non-covariant arguments partitioned first. Under `--strict-types` a successful fit then goes through
/// `xa-gtyp-strict-pid-fix`, so a type variable bound to `(self)` first still takes a later `(pid M)` protocol. Message
/// 18 (`xa-nt-gchk-refined-args`) runs on the original substitution and again on the one the left-to-right fit reaches,
/// so an `any` argument also meets the refined newtype a later argument binds its parameter's variable to.
[[nodiscard]] AlVal xa_gtyp_chk_arg_pairs(auto hn, auto args, auto exps, auto state, auto dyn) {
  const auto r = al_if(al_truthy(xa_nt_gchk_refined_args(args, exps, state, dyn)), [&]() { return xa_gtyp_arg_pairs_fit(args, exps, dyn, int64_t{0}); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _nt = xa_nt_gchk_refined_args(args, exps, state, al_tail(r));
  if (al_head(r) < int64_t{0}) {
    return xa_gtyp_strict_pid_fix(hn, args, exps, state, al_tail(r));
  } else {
    const auto r2 = [&]() -> AlVal {
      if ((al_head(r) > int64_t{0}) &&
        al_truthy(xa_gtyp_has_inv_container_p(al_nth(al_head(r), exps), al_head(al_tail(r))))) {
        const auto rf = xa_gtyp_arg_pairs_fit(
          xa_gtyp_nth_front(al_head(r), args),
          xa_gtyp_nth_front(al_head(r), exps),
          dyn,
          int64_t{0}
        );
        if (al_head(rf) < int64_t{0}) {
          return rf;
        } else {
          const auto part = xa_gtyp_partition_inv_args(args, exps, al_head(dyn), nullptr, nullptr, nullptr, nullptr);
          return xa_gtyp_arg_pairs_fit(al_head(part), al_tail(part), dyn, int64_t{0});
        }
      } else {
        return r;
      }
    }();
    if (al_head(r2) < int64_t{0}) {
      return xa_gtyp_strict_pid_fix(hn, args, exps, state, al_tail(r2));
    } else {
      return xa_gtyp_chk_arg_pairs_raise(hn, args, exps, state, dyn);
    }
  }
}

/// Raising left-to-right pass of `xa-gtyp-chk-arg-pairs`: raises capability errors on function sub-effect
/// mismatches, type errors on argument mismatches (message 18 first, on the substitution the earlier arguments
/// reached), and C4/C5/C6/C7 diagnostics on length transaction failure.
[[nodiscard]] AlVal xa_gtyp_chk_arg_pairs_raise(auto hn, auto args, auto exps, auto state, auto dyn) {
  return xa_gtyp_chk_arg_pairs_raise_loop(hn, args, exps, state, xa_vlu_tx_open(dyn));
}

/// Worker of `xa-gtyp-chk-arg-pairs-raise` running inside the opened call length transaction.
[[nodiscard]] AlVal xa_gtyp_chk_arg_pairs_raise_loop(auto hn, auto args, auto exps, auto state, auto dyn) {
  if (al_is_null(args) || al_is_null(exps)) {
    return xa_vlu_tx_commit_or_raise(dyn);
  } else {
    const auto ta = al_head(args);
    const auto tk = al_head(exps);
    if (al_truthy(xa_gtyp_arg_skip_p(ta, tk, dyn))) {
      return xa_gtyp_chk_arg_pairs_raise_loop(
        hn,
        al_tail(args),
        al_tail(exps),
        state,
        al_if(al_is_null(ta), [&]() { return al_cons(xa_vlu_tx_absorb_type(tk, xa_gtyp_absorb_unk_deep(tk, al_head(dyn))), al_tail(dyn)); }, [&]() { return dyn; })
      );
    } else {
      const auto ur = xa_gtyp_compat_one(ta, tk, dyn);
      if (al_truthy(al_head(ur))) {
        return xa_gtyp_chk_arg_pairs_raise_loop(hn, al_tail(args), al_tail(exps), state, al_tail(ur));
      } else {
        const auto da = xa_gtyp_deref(ta, al_head(dyn));
        const auto dk = xa_gtyp_deref(tk, al_head(dyn));
        if (al_is_pair(da) &&
          al_equal(al_head(da), "fn") &&
          al_is_pair(dk) &&
          al_equal(al_head(dk), "fn") &&
          al_equal(xa_list_len(al_nth(int64_t{1}, da)), xa_list_len(al_nth(int64_t{1}, dk))) &&
          (!(al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(da), xa_gtyp_fn_eff(dk)))))) {
          throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(al_at_c<0>(state), al_cat(": function effect ", al_cat(xa_gtyp_fmt_eff(xa_gtyp_fn_eff(da)), al_cat(" exceeds expected ", xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dk)))))))));
        } else {
          [[maybe_unused]] const auto _nt = xa_nt_gchk_refined(ta, tk, state, dyn);
          [[maybe_unused]] const auto _w = xa_gtrec_raise_why(state, ta, tk, al_head(dyn));
          throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(tk, al_head(dyn), nullptr), al_cat(", got ", al_cat(xa_gtyp_fmt_eval(ta, al_head(dyn), nullptr), xa_vecn_arg_len_note(da, dk, al_head(dyn))))))))))));
        }
      }
    }
  }
}

/// Recognizes an unshadowed list/vector literal constructor (`(list ...)`, `(vec ...)`, a quoted proper list or
/// vector, or a `#(...)` literal). The type the checker infers for such an expression lists exactly the element
/// types it is built from, so a heterogeneous one may be checked element by element against its expected type.
[[nodiscard]] AlVal xa_gtyp_lit_ctor_expr_p(auto e, auto env, auto state) {
  return al_and(
    al_is_pair(e),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(e),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(e)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(e))),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto hs = al_string_downcase(al_str(al_head(e)));
                    if (al_equal(hs, "list") || al_equal(hs, "vec")) {
                      return xa_gtyp_builtin_head_p(hs, env, state);
                    } else if (al_equal(hs, "quote")) {
                      return al_and(
                        al_is_pair(al_tail(e)),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_nth(int64_t{1}, e)),
                            [&]() -> AlVal {
                              return xa_proper_list_p(al_nth(int64_t{1}, e));
                            }
                          );
                        }
                      );
                    } else if (al_equal(hs, "__xa_vec_lit")) {
                      return true;
                    } else {
                      return nullptr;
                    }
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

/// Checks a heterogeneous literal's element types `es` one by one against the element type `u` of its expected
/// immutable `(list u)` / `(vec u)` container, returning `(ok . dyn)`.
[[nodiscard]] AlVal xa_gtyp_lit_elems_fit(auto es, auto u, auto dyn) {
  if (al_is_null(es)) {
    return al_cons(true, dyn);
  } else {
    const auto ur = xa_gtyp_lit_elem_fit(al_head(es), u, dyn);
    if (al_truthy(al_head(ur))) {
      return xa_gtyp_lit_elems_fit(al_tail(es), u, al_tail(ur));
    } else {
      return al_cons(nullptr, dyn);
    }
  }
}

/// One literal element type `te` against the expected element type `u` (`(ok . dyn)`): an element owing a negative
/// effect obligation fits only an element type that owes one too (never `any`, a bare container or a bare `fn`, which
/// would erase it); any other element meets `u` as usual (`xa-gtyp-compat-one`).
[[nodiscard]] AlVal xa_gtyp_lit_elem_fit(auto te, auto u, auto dyn) {
  if (al_truthy(xa_gtyp_eff_claim_neg_p(te, al_head(dyn))) &&
    al_is_null(xa_gtyp_eff_claim_neg_p(u, al_head(dyn)))) {
    return al_cons(nullptr, dyn);
  } else {
    return xa_gtyp_compat_one(te, u, dyn);
  }
}

/// Accepts the list/vector literal `e`, whose inferred heterogeneous type is `ta`, as the expected `(list U)` /
/// `(vec U)` type `tk` of the same constructor when every element fits `U`, so `(list 1 "a")` is a
/// `(list (or i64 str))`. Only a literal qualifies: a bound variable's heterogeneous type may come from a join
/// that kept one branch's element types. Returns `(ok . dyn)`, `ok` nil when the rule does not apply.
[[nodiscard]] AlVal xa_gtyp_lit_fit(auto e, auto ta, auto tk, auto env, auto state, auto dyn) {
  const auto da = xa_gtyp_deref(ta, al_head(dyn));
  const auto dk = xa_gtyp_deref(tk, al_head(dyn));
  if (al_is_pair(da) &&
    al_equal(al_head(da), "h") &&
    (!al_is_null(xa_gtyp_het_elems(da))) &&
    al_is_pair(dk) &&
    al_equal(al_head(dk), "g") &&
    al_equal(al_nth(int64_t{1}, da), al_nth(int64_t{1}, dk)) &&
    (al_equal(al_nth(int64_t{1}, da), "list") ||
      (al_equal(al_nth(int64_t{1}, da), "vec") &&
        (!(al_is_null(xa_gtyp_het_distinct(xa_gtyp_het_elems(da), al_head(dyn), nullptr, int64_t{0})))))) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, dk)), int64_t{1}) &&
    al_truthy(xa_gtyp_lit_ctor_expr_p(e, env, state))) {
    return xa_gtyp_lit_elems_fit(xa_gtyp_het_elems(da), al_head(al_nth(int64_t{2}, dk)), dyn);
  } else {
    return xa_gtyp_lit_fit_obl_list(e, da, dk, env, state, dyn);
  }
}

/// `xa-gtyp-lit-fit` for a `(list ...)` literal `e` whose inferred type `da` is an element-less heterogeneous list
/// owing obligations (slot 3) against an expected `(list U)` `dk` (xa-gtyp-lit-fit-obl), else `(nil . dyn)`.
[[nodiscard]] AlVal xa_gtyp_lit_fit_obl_list(auto e, auto da, auto dk, auto env, auto state, auto dyn) {
  if (al_is_pair(da) &&
    al_equal(al_head(da), "h") &&
    al_equal(al_nth(int64_t{1}, da), "list") &&
    al_is_pair(xa_gtyp_het_obl(da)) &&
    al_is_pair(dk) &&
    al_equal(al_head(dk), "g") &&
    al_equal(al_nth(int64_t{1}, dk), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, dk)), int64_t{1}) &&
    al_truthy(xa_gtyp_lit_ctor_expr_p(e, env, state)) &&
    al_equal(xa_bi_name(al_string_downcase(al_str(al_head(e)))), "list")) {
    return xa_gtyp_lit_fit_obl(al_tail(e), al_head(al_nth(int64_t{2}, dk)), env, state, dyn);
  } else {
    return al_cons(nullptr, dyn);
  }
}

/// `xa-gtyp-lit-fit` for an element-less `(list e1 ... en)` literal owing obligations (`("h" "list" nil obl)`): the
/// element forms `es` are typed again one by one and each must fit `u`, so a declared `(list (or i64 (fn ...)))`
/// binder keeps the claim of every element. Returns `(ok . dyn)`.
[[nodiscard]] AlVal xa_gtyp_lit_fit_obl(auto es, auto u, auto env, auto state, auto dyn) {
  if (al_is_null(es)) {
    return al_cons(true, dyn);
  } else {
    const auto er = xa_gtyp_eval(al_head(es), env, nullptr, state, dyn);
    const auto ur = xa_gtyp_lit_elem_fit(al_head(er), u, al_tail(er));
    if (al_truthy(al_head(ur))) {
      return xa_gtyp_lit_fit_obl(al_tail(es), u, env, state, al_tail(ur));
    } else {
      return al_cons(nullptr, dyn);
    }
  }
}

/// Replaces the type of every list/vector literal argument that `xa-gtyp-lit-fit` accepts with its expected type,
/// so the ordinary argument check that follows sees a fitting container (under `--strict-types` any typed `(pid M)`
/// inside the literal still updates bare-`pid` type variables before replacement and keeps the original literal type
/// when an un-rebound bare `pid` erasure remains so the call check rejects it), and gives an inline `lambda` argument
/// a provisional result variable (`xa-gtyp-lam-arg-provisional`); returns `(arg-types . dyn)`.
[[nodiscard]] AlVal xa_gtyp_lit_args(auto exprs, auto tas, auto tks, auto env, auto state, auto dyn, auto acc) {
  if (al_is_null(al_is_pair(exprs)) || al_is_null(tas) || al_is_null(tks)) {
    return al_cons(xa_append_fast(al_reverse(acc), tas), dyn);
  } else {
    const auto fr = xa_gtyp_lit_fit(al_head(exprs), al_head(tas), al_head(tks), env, state, dyn);
    if (al_truthy(al_head(fr))) {
      const auto dyn1 = al_tail(fr);
      const auto dyn2 = [&]() -> AlVal {
        if (al_truthy(al_at_c<10>(state)) &&
          al_truthy(xa_gtyp_type_has_typed_pid_p(al_head(tas), al_head(dyn1)))) {
          const auto rb = xa_gtyp_strict_pid_rebind_loop(
            al_list(al_cons(al_head(tas), al_head(tks))),
            dyn1,
            int64_t{0},
            nullptr
          );
          if (al_truthy(al_head(rb))) {
            return al_tail(rb);
          } else {
            return dyn1;
          }
        } else {
          return dyn1;
        }
      }();
      const auto keep_orig = al_and(
        al_at_c<10>(state),
        [&]() -> AlVal {
          return xa_gtyp_strict_pid_bare_erasure_loop(
            al_list(al_cons(al_head(tas), al_head(tks))),
            dyn2,
            int64_t{0}
          );
        }
      );
      return xa_gtyp_lit_args(
        al_tail(exprs),
        al_tail(tas),
        al_tail(tks),
        env,
        state,
        dyn2,
        al_cons(al_if(al_truthy(keep_orig), [&]() { return al_head(tas); }, [&]() { return al_head(tks); }), acc)
      );
    } else {
      const auto pr = xa_gtyp_lam_arg_provisional(al_head(exprs), al_head(tas), al_head(tks), dyn);
      return xa_gtyp_lit_args(
        al_tail(exprs),
        al_tail(tas),
        al_tail(tks),
        env,
        state,
        al_tail(pr),
        al_cons(al_head(pr), acc)
      );
    }
  }
}

/// Gives an inline `lambda` argument `e` without a declared return type, whose body's type is still unknown (`nil`),
/// a fresh result variable while it meets an expected function type `tk` of its arity: `xa-gtyp-refine-lambda-args`
/// re-checks that body against the expected result right after the call's arguments unify, so the provisional `nil`
/// must not absorb the expected result's variables into `any` (`xa-gtyp-absorb-unk-deep`) the way a function value
/// of unknown result type does. Returns `(type . dyn)`.
[[nodiscard]] AlVal xa_gtyp_lam_arg_provisional(auto e, auto ta, auto tk, auto dyn) {
  const auto da = xa_gtyp_deref(ta, al_head(dyn));
  const auto dk = xa_gtyp_unwrap_opt(tk, al_head(dyn));
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_str(al_head(e)), "lambda") &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_tail(al_tail(e))) &&
    al_is_pair(da) &&
    al_equal(al_head(da), "fn") &&
    al_is_null(al_nth(int64_t{2}, da)) &&
    al_is_pair(dk) &&
    al_equal(al_head(dk), "fn") &&
    al_equal(xa_list_len(al_nth(int64_t{1}, e)), xa_list_len(al_nth(int64_t{1}, dk))) &&
    al_is_null(al_nth(int64_t{2}, xa_parse_lambda_hdr(al_tail(e))))) {
    const auto gid = al_tail(dyn);
    return al_cons(xa_gtyp_mk_fn(al_nth(int64_t{1}, da), al_list("uv", gid), xa_gtyp_fn_eff(da)), al_cons(al_head(dyn), (gid + int64_t{1})));
  } else {
    return al_cons(ta, dyn);
  }
}

/// Unifies builtin call arguments, skipping unconstrained actuals before consulting the signature table.
/// `symbol-to-string` also accepts the bool and nil singletons alongside symbols, and open unification
/// variables stay unbound against widening numeric supertypes (`int`/`num`) so they are not over-widened.
[[nodiscard]] AlVal xa_gtyp_chk_bi_args(auto hn, auto argc, auto args, auto idx, auto state, auto dyn) {
  if (al_is_null(args)) {
    return dyn;
  } else {
    const auto ta = al_head(args);
    const auto tk = al_if(al_is_null(ta), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(xa_typ_builtin_arg_type(hn, argc, idx)); });
    const auto da = al_if(al_is_null(tk), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(ta, al_head(dyn)); });
    if (al_is_null(tk) ||
      ((al_equal(tk, "int") || al_equal(tk, "num")) &&
        al_is_pair(da) &&
        al_equal(al_head(da), "uv")) ||
      (al_equal(hn, "symbol-to-string") &&
        al_equal(argc, int64_t{1}) &&
        (al_equal(da, "bool") || al_equal(da, "nil")))) {
      return xa_gtyp_chk_bi_args(hn, argc, al_tail(args), (idx + int64_t{1}), state, dyn);
    } else {
      const auto ur = xa_gtyp_compat_one(ta, tk, dyn);
      if (al_truthy(al_head(ur))) {
        return xa_gtyp_chk_bi_args(hn, argc, al_tail(args), (idx + int64_t{1}), state, al_tail(ur));
      } else {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(tk, al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(ta, al_head(dyn), nullptr))))))))));
      }
    }
  }
}

/// Tests whether a dereferenced type term is any kind of list (`"list"`, `("g" "list" _)`, `("h" "list")`).
[[nodiscard]] AlVal xa_gtyp_is_list_like_p(auto t0) {
  return (al_equal(t0, "list") ||
    (al_is_pair(t0) &&
      (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "h")) &&
      al_equal(al_nth(int64_t{1}, t0), "list")));
}

/// Tests whether a dereferenced type term is any kind of vector (`"vec"`, `("g" "vec"|"tuple" _)`, `("h" "vec" _)`).
[[nodiscard]] AlVal xa_gtyp_is_vec_like_p(auto t0) {
  return (al_equal(t0, "vec") ||
    (al_is_pair(t0) && al_equal(al_head(t0), "h") && al_equal(al_nth(int64_t{1}, t0), "vec")) ||
    (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      (al_equal(al_nth(int64_t{1}, t0), "vec") || al_equal(al_nth(int64_t{1}, t0), "tuple"))));
}

/// Joins a non-empty list of element types under `dyn`, promoting `nil` + `T` to `(? T)`, widening mixed
/// list-of-lists / vec-of-vecs to `"list"` / `"vec"`, keeping typed pids of differing protocols apart as their
/// closed union, and returning `"__het__"` on unrelated concrete conflicts. A kept element type has its bottom slots
/// filled from the other (`xa-gtyp-bot-keep`), and under `--strict-types` (`strict-p`) a typed pid joined with a bare
/// lifecycle-only `pid` keeps its protocol at top level and recursively across nested containers whichever comes first.
[[nodiscard]] AlVal xa_gtyp_join_list_loop(auto xs, auto acc, auto hasany, auto dyn, auto strict_p) {
  if (al_is_null(xs)) {
    return al_cons([&]() -> AlVal {
      if (al_eq(hasany, al_sym("ea"))) {
        return al_list("ea");
      } else if (al_truthy(hasany)) {
        return nullptr;
      } else {
        return acc;
      }
    }(), dyn);
  } else {
    const auto subst = al_head(dyn);
    const auto d1 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(acc, subst)));
    const auto d2 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(al_head(xs), subst)));
    if (al_equal(d2, "__err__")) {
      return xa_gtyp_join_list_loop(al_tail(xs), d1, hasany, dyn, strict_p);
    } else if (al_equal(d1, "__err__")) {
      return xa_gtyp_join_list_loop(al_tail(xs), d2, hasany, dyn, strict_p);
    } else if (al_truthy(xa_gtyp_ea_p(d2))) {
      return xa_gtyp_join_list_loop(al_tail(xs), d1, al_sym("ea"), dyn, strict_p);
    } else if (al_truthy(xa_gtyp_ea_p(d1))) {
      return xa_gtyp_join_list_loop(al_tail(xs), d2, al_sym("ea"), dyn, strict_p);
    } else if (al_is_null(d2)) {
      return xa_gtyp_join_list_loop(
        al_tail(xs),
        d1,
        al_if(al_eq(hasany, al_sym("ea")), [&]() { return al_sym("ea"); }, [&]() { return true; }),
        dyn,
        strict_p
      );
    } else if (al_is_null(d1)) {
      return xa_gtyp_join_list_loop(
        al_tail(xs),
        d2,
        al_if(al_eq(hasany, al_sym("ea")), [&]() { return al_sym("ea"); }, [&]() { return true; }),
        dyn,
        strict_p
      );
    } else if (al_truthy(xa_gtyp_ja_wash_p(d1, d2, subst))) {
      const auto jr = xa_gtyp_join2_strict(d1, d2, dyn, strict_p);
      if (al_is_null(al_head(jr)) || al_truthy(xa_gtyp_ja_p(al_head(jr)))) {
        return al_cons("__het__", al_tail(jr));
      } else {
        return xa_gtyp_join_list_loop(al_tail(xs), al_head(jr), hasany, al_tail(jr), strict_p);
      }
    } else if (al_truthy(xa_gtyp_ja_p(d1)) || al_truthy(xa_gtyp_ja_p(d2))) {
      return xa_gtyp_join_list_loop(
        al_tail(xs),
        xa_gtyp_mk_ja(al_list(d1, d2)),
        hasany,
        dyn,
        strict_p
      );
    } else if (al_equal(d1, "nil") && al_equal(d2, "nil")) {
      return xa_gtyp_join_list_loop(al_tail(xs), "nil", hasany, dyn, strict_p);
    } else if (al_equal(d1, "nil")) {
      return xa_gtyp_join_list_loop(al_tail(xs), xa_gtyp_mk_opt_k(d2, true), hasany, dyn, strict_p);
    } else if (al_equal(d2, "nil")) {
      return xa_gtyp_join_list_loop(al_tail(xs), xa_gtyp_mk_opt_k(d1, true), hasany, dyn, strict_p);
    } else if (((al_is_pair(d1) && al_equal(al_head(d1), "uv")) ||
        (al_is_pair(d2) && al_equal(al_head(d2), "uv"))) &&
      (!(al_equal(d1, d2)))) {
      return xa_gtyp_join_list_loop(
        al_tail(xs),
        d1,
        al_if(al_eq(hasany, al_sym("ea")), [&]() { return al_sym("ea"); }, [&]() { return true; }),
        dyn,
        strict_p
      );
    } else if (al_truthy(strict_p) && al_truthy(xa_gtyp_pid_gradual_pair_p(d1, d2))) {
      return xa_gtyp_join_list_loop(
        al_tail(xs),
        xa_gtyp_pid_strict_join(d1, d2),
        hasany,
        dyn,
        strict_p
      );
    } else {
      const auto ur = xa_gtyp_unify_one(d1, d2, dyn);
      if (al_truthy(al_head(ur))) {
        const auto mr = xa_gtyp_strict_pid_merge2(d1, d2, d2, al_tail(ur), strict_p);
        return xa_gtyp_join_list_loop(al_tail(xs), al_head(mr), hasany, al_tail(mr), strict_p);
      } else {
        const auto ur2 = xa_gtyp_unify_one(d2, d1, dyn);
        if (al_truthy(al_head(ur2))) {
          const auto mr = xa_gtyp_strict_pid_merge2(d1, d2, d1, al_tail(ur2), strict_p);
          return xa_gtyp_join_list_loop(al_tail(xs), al_head(mr), hasany, al_tail(mr), strict_p);
        } else if (al_truthy(strict_p) &&
          al_truthy(xa_gtyp_type_has_typed_pid_p(d1, subst)) &&
          al_truthy(xa_gtyp_type_has_typed_pid_p(d2, subst))) {
          const auto jr = xa_gtyp_join_eval(d1, d2, nullptr, dyn, int64_t{0}, true);
          if ((!al_is_null(al_head(jr))) &&
            (!al_truthy(xa_gtyp_ja_p(al_head(jr)))) &&
            al_truthy(xa_gtyp_type_has_typed_pid_p(al_head(jr), al_head(al_tail(jr))))) {
            return xa_gtyp_join_list_loop(al_tail(xs), al_head(jr), hasany, al_tail(jr), strict_p);
          } else if (al_truthy(xa_gtyp_is_list_like_p(d1)) && al_truthy(xa_gtyp_is_list_like_p(d2))) {
            return xa_gtyp_join_list_loop(al_tail(xs), "list", hasany, dyn, strict_p);
          } else if (al_truthy(xa_gtyp_is_vec_like_p(d1)) && al_truthy(xa_gtyp_is_vec_like_p(d2))) {
            return xa_gtyp_join_list_loop(al_tail(xs), "vec", hasany, dyn, strict_p);
          } else {
            return al_cons("__het__", dyn);
          }
        } else if (al_truthy(xa_gtyp_is_list_like_p(d1)) && al_truthy(xa_gtyp_is_list_like_p(d2))) {
          return xa_gtyp_join_list_loop(al_tail(xs), "list", hasany, dyn, strict_p);
        } else if (al_truthy(xa_gtyp_is_vec_like_p(d1)) && al_truthy(xa_gtyp_is_vec_like_p(d2))) {
          return xa_gtyp_join_list_loop(al_tail(xs), "vec", hasany, dyn, strict_p);
        } else if (al_truthy(xa_gtyp_typed_pids_p(d1)) && al_truthy(xa_gtyp_typed_pids_p(d2))) {
          return xa_gtyp_join_list_loop(
            al_tail(xs),
            xa_gtyp_mk_or_in(al_list(d1, d2), subst),
            hasany,
            dyn,
            strict_p
          );
        } else {
          return al_cons("__het__", dyn);
        }
      }
    }
  }
}

/// Tests whether a dereferenced type is a typed pid `(pid M)`, a closed union of typed pids, or a nullable one
/// (a `nil` element joined first), so a container literal mixing protocols types its elements as their union
/// instead of the gradual heterogeneous `any`.
[[nodiscard]] AlVal xa_gtyp_typed_pids_p(auto d) {
  if (al_truthy(xa_gtyp_or_p(d))) {
    return xa_gtyp_typed_pid_all_p(al_nth(int64_t{1}, d));
  } else if (al_is_pair(d) && al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
    return xa_gtyp_typed_pids_p(al_nth(int64_t{1}, d));
  } else {
    return (al_is_pair(d) && al_equal(al_head(d), "g") && al_equal(al_nth(int64_t{1}, d), "pid"));
  }
}

/// Tests whether every closed-union member is a typed pid `(pid M)`.
[[nodiscard]] AlVal xa_gtyp_typed_pid_all_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_is_pair(al_head(ms)) &&
    al_equal(al_head(al_head(ms)), "g") &&
    al_equal(al_nth(int64_t{1}, al_head(ms)), "pid")) {
    return xa_gtyp_typed_pid_all_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Entry point joining element types of a container literal into a single element type, `nil`, or `"__het__"`;
/// `strict-p` is the module's `--strict-types` flag (see `xa-gtyp-join-list-loop`).
[[nodiscard]] AlVal xa_gtyp_join_list(auto xs, auto dyn, auto strict_p) {
  if (al_is_null(xs)) {
    return al_cons(nullptr, dyn);
  } else {
    const auto d0 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(al_head(xs), al_head(dyn))));
    return xa_gtyp_join_list_keep_neg(
      xs,
      xa_gtyp_join_list_loop(
        al_tail(xs),
        d0,
        [&]() -> AlVal {
          if (al_truthy(xa_gtyp_ea_p(d0))) {
            return al_sym("ea");
          } else if (al_is_null(d0)) {
            return true;
          } else {
            return nullptr;
          }
        }(),
        dyn,
        strict_p
      )
    );
  }
}

/// Join answer `jr` of the element types `xs`, made `"__het__"` when an element owes a negative effect obligation the
/// joined type no longer owes (an `any` sibling, or two list-like or vec-like elements widened to a bare container),
/// so the literal keeps each element's type (`xa-gtyp-mk-het-list` collects the obligation, a vector its slots).
[[nodiscard]] AlVal xa_gtyp_join_list_keep_neg(auto xs, auto jr) {
  const auto r = al_head(jr);
  const auto subst = al_head(al_tail(jr));
  if (al_equal(r, "__het__") ||
    al_equal(r, "__err__") ||
    al_truthy(xa_gtyp_eff_claim_neg_p(r, subst)) ||
    al_is_null(xa_gtyp_any_neg_p(xs, subst))) {
    return jr;
  } else {
    return al_cons("__het__", al_tail(jr));
  }
}

/// Infers the container type of an untagged `(vec ...)` call from its element types (`("g" "vec" (T) arg_vals)`
/// or `("h" "vec" arg_vals)`), preserving per-slot literal types for fixed-arity `(tuple ...)` checking; `strict-p`
/// is the `--strict-types` flag of the element join.
[[nodiscard]] AlVal xa_gtyp_eval_vec_elems(auto arg_vals, auto dyn, auto strict_p) {
  if (al_is_null(arg_vals)) {
    const auto gid = al_tail(dyn);
    return al_cons(al_list("g", "vec", al_list(al_list("uv", gid)), al_sym("empty")), al_cons(al_head(dyn), (gid + int64_t{1})));
  } else {
    const auto jr = xa_gtyp_join_list(arg_vals, dyn, strict_p);
    const auto jt = al_head(jr);
    const auto dyn1 = al_tail(jr);
    if (al_equal(jt, "__het__")) {
      return al_cons(al_list("h", "vec", arg_vals), dyn1);
    } else if (al_equal(jt, "__err__")) {
      const auto gid = al_tail(dyn1);
      return al_cons(al_list("g", "vec", al_list(al_list("uv", gid)), arg_vals), al_cons(al_head(dyn1), (gid + int64_t{1})));
    } else if (al_is_null(jt)) {
      return al_cons(al_list("g", "vec", al_list(nullptr), arg_vals), dyn1);
    } else {
      return al_cons(al_list("g", "vec", al_list(jt), arg_vals), dyn1);
    }
  }
}

/// Replaces any unbound unification variables `("uv" ...)` left after constructor argument unification with
/// `nil` (`any`) while preserving phantom bottom `"__err__"` slots (e.g. `None`) and concrete types.
[[nodiscard]] AlVal xa_gtyp_erase_unbound_uvs(auto uvs, auto subst, auto acc) {
  if (al_is_null(uvs)) {
    return al_reverse(acc);
  } else {
    const auto d = xa_gtyp_deref(al_head(uvs), subst);
    return xa_gtyp_erase_unbound_uvs(
      al_tail(uvs),
      subst,
      al_cons(al_if((al_is_pair(d) && al_equal(al_head(d), "uv")), [&]() { return nullptr; }, [&]() { return d; }), acc)
    );
  }
}

/// Checks element-wise whether a candidate `(vec tag ...)` argument type list statically satisfies expected
/// field types without throwing on mismatch; returns `(ok . updated-dyn)`.
[[nodiscard]] AlVal xa_gtyp_vec_fields_fit_loop(auto vals, auto exps, auto dyn) {
  if (al_is_null(vals)) {
    return al_cons(true, dyn);
  } else {
    const auto subst = al_head(dyn);
    const auto da = xa_gtyp_deref(al_head(vals), subst);
    const auto dk = xa_gtyp_deref(al_head(exps), subst);
    if (al_is_null(dk) || al_equal(dk, "bool")) {
      return xa_gtyp_vec_fields_fit_loop(al_tail(vals), al_tail(exps), dyn);
    } else if (al_is_pair(dk) && al_equal(al_head(dk), "uv")) {
      if (al_is_null(da)) {
        return xa_gtyp_vec_fields_fit_loop(
          al_tail(vals),
          al_tail(exps),
          al_cons(xa_gtyp_absorb_unk_deep(dk, subst), al_tail(dyn))
        );
      } else {
        const auto ur = xa_gtyp_unify_one(da, dk, dyn);
        if (al_truthy(al_head(ur))) {
          return xa_gtyp_vec_fields_fit_loop(al_tail(vals), al_tail(exps), al_tail(ur));
        } else {
          return al_cons(nullptr, dyn);
        }
      }
    } else if (al_is_null(da) || al_equal(da, "__err__")) {
      return al_cons(nullptr, dyn);
    } else if (al_is_str(dk) && al_is_str(da) && (!(al_equal(dk, da)))) {
      return al_cons(nullptr, dyn);
    } else {
      const auto ur = xa_gtyp_compat_one(da, dk, dyn);
      if (al_truthy(al_head(ur))) {
        return xa_gtyp_vec_fields_fit_loop(al_tail(vals), al_tail(exps), al_tail(ur));
      } else {
        return al_cons(nullptr, dyn);
      }
    }
  }
}

/// Verifies length parity and element-wise static type fit for a candidate struct/ADT `(vec ...)` call.
[[nodiscard]] AlVal xa_gtyp_vec_fields_fit_p(auto vals, auto exps, auto dyn) {
  if (!(al_equal(xa_list_len(vals), xa_list_len(exps)))) {
    return al_cons(nullptr, dyn);
  } else {
    return xa_gtyp_vec_fields_fit_loop(vals, exps, dyn);
  }
}

/// Infers struct/ADT/`pvec` types for `(vec tag ...)` and raw struct constructors only when arity, layout,
/// and every element statically fit declared field types; otherwise infers untagged vector element types.
[[nodiscard]] AlVal xa_gtyp_eval_vec(auto hn, auto args_orig, auto arg_vals, auto state, auto dyn) {
  const auto st0 = al_at_c<3>(state);
  const auto fb = al_if(al_equal(hn, "vec"), [&]() { return "vec"; }, [&]() { return nullptr; });
  if (al_is_pair(args_orig) &&
    al_is_pair(al_head(args_orig)) &&
    al_is_sym(al_head(al_head(args_orig))) &&
    al_equal(al_str(al_head(al_head(args_orig))), "quote") &&
    al_is_pair(al_tail(al_head(args_orig))) &&
    al_is_null(al_tail(al_tail(al_head(args_orig)))) &&
    al_is_sym(al_nth(int64_t{1}, al_head(args_orig)))) {
    const auto qs = al_string_downcase(al_str(al_nth(int64_t{1}, al_head(args_orig))));
    if (al_equal(qs, "__pvec") &&
      al_equal(hn, "vec") &&
      al_equal(xa_list_len(args_orig), int64_t{5})) {
      return al_cons("pvec", dyn);
    } else if ((al_len(qs) >= int64_t{10}) && al_equal(al_sub(qs, int64_t{0}, int64_t{9}), "__struct_")) {
      const auto sname = al_sub(qs, int64_t{9}, al_len(qs));
      const auto st = al_cat("struct:", sname);
      const auto rec = xa_sb_get_val(st, st0);
      const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", sname), st0);
      if (al_is_null(rec) || (al_head(rec) < int64_t{0}) || al_is_null(tm)) {
        if (al_equal(hn, "vec")) {
          return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
        } else {
          return al_cons(nullptr, dyn);
        }
      } else {
        const auto nt = al_nth(int64_t{0}, tm);
        const auto isgen = (nt > int64_t{0});
        const auto israwf64 = al_and(al_is_null(isgen), [&]() -> AlVal { return xa_typ_all_f64_fields_p(al_tail(rec)); });
        const auto israwi64 = al_and(
          al_is_null(israwf64),
          [&]() -> AlVal {
            return al_and(al_is_null(isgen), [&]() -> AlVal { return xa_typ_all_i64_fields_p(al_tail(rec)); });
          }
        );
        const auto repok = [&]() -> AlVal {
          if (al_equal(hn, "vec")) {
            return (al_is_null(israwf64) && al_is_null(israwi64));
          } else if (al_equal(hn, "__xa_raw_f64_struct")) {
            return israwf64;
          } else {
            return israwi64;
          }
        }();
        if (al_is_null(repok)) {
          if (al_equal(hn, "vec")) {
            return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
          } else {
            return al_cons(nullptr, dyn);
          }
        } else if (al_is_null(isgen)) {
          const auto exps = xa_gtyp_raw_list(al_nth(int64_t{2}, tm), nullptr, st0, nullptr);
          const auto fit = xa_gtyp_vec_fields_fit_p(al_tail(arg_vals), exps, dyn);
          if (al_truthy(al_head(fit))) {
            return al_cons(st, al_tail(fit));
          } else if (al_equal(hn, "vec")) {
            return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
          } else {
            return al_cons(nullptr, dyn);
          }
        } else {
          const auto tps = al_nth(int64_t{1}, tm);
          const auto fr = xa_gtyp_fresh_from_list(tps, nullptr, al_tail(dyn));
          const auto tmap1 = al_head(fr);
          const auto dyn1 = al_cons(al_head(dyn), al_tail(fr));
          const auto uvs = xa_gtyp_uvs_from_tmap(
            tps,
            xa_gtyp_variant_tmap(tps, al_nth(int64_t{2}, tm), tmap1),
            nullptr
          );
          const auto exps = xa_gtyp_raw_list(al_nth(int64_t{2}, tm), tmap1, st0, nullptr);
          const auto fit0 = xa_gtyp_vec_fields_fit_p(al_tail(arg_vals), exps, dyn1);
          const auto fit = [&]() -> AlVal {
            if (al_truthy(al_head(fit0)) &&
              al_truthy(al_at_c<10>(state)) &&
              al_truthy(xa_gtyp_any_typed_pid_p(al_tail(arg_vals), al_head(al_tail(fit0))))) {
              const auto rb = xa_gtyp_strict_pid_rebind_loop(
                al_reverse(xa_gtyp_push_pairs(al_tail(arg_vals), exps, nullptr)),
                al_tail(fit0),
                int64_t{0},
                nullptr
              );
              if (al_truthy(al_head(rb))) {
                return xa_gtyp_vec_fields_fit_p(al_tail(arg_vals), exps, al_tail(rb));
              } else {
                return fit0;
              }
            } else {
              return fit0;
            }
          }();
          if (al_truthy(al_head(fit))) {
            const auto dyn2 = al_tail(fit);
            const auto euvs = xa_gtyp_erase_unbound_uvs(uvs, al_head(dyn2), nullptr);
            return al_cons(xa_gtyp_resolve_eval(al_list("g", sname, euvs), al_head(dyn2), nullptr), dyn2);
          } else if (al_equal(hn, "vec")) {
            return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
          } else {
            return al_cons(nullptr, dyn);
          }
        }
      }
    } else {
      if (al_equal(hn, "vec")) {
        return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
      } else {
        return al_cons(nullptr, dyn);
      }
    }
  } else if (al_equal(hn, "vec") && al_is_pair(args_orig) && al_is_int(al_head(args_orig))) {
    const auto tagk = al_head(args_orig);
    const auto dstr = xa_sb_get_val(al_cat("datatag:", al_str(tagk)), st0);
    if (al_is_null(dstr)) {
      return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
    } else {
      const auto tname = al_sub(dstr, int64_t{7}, al_len(dstr));
      const auto dhit = xa_sb_get_val(al_cat("data:", tname), st0);
      const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", tname), st0);
      if (al_is_null(dhit) || al_is_null(tm)) {
        return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
      } else {
        const auto base = al_head(dhit);
        const auto vmeta = al_nth(int64_t{1}, dhit);
        const auto idx = (tagk - base);
        const auto rawvars = al_nth(int64_t{2}, tm);
        if ((idx < int64_t{0}) || (idx >= xa_list_len(vmeta)) || (idx >= xa_list_len(rawvars))) {
          return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
        } else {
          const auto nt = al_nth(int64_t{0}, tm);
          if (nt <= int64_t{0}) {
            const auto exps = xa_gtyp_raw_list(al_tail(al_nth(idx, rawvars)), nullptr, st0, nullptr);
            const auto fit = xa_gtyp_vec_fields_fit_p(al_tail(arg_vals), exps, dyn);
            if (al_truthy(al_head(fit))) {
              return al_cons(dstr, al_tail(fit));
            } else {
              return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
            }
          } else {
            const auto tps = al_nth(int64_t{1}, tm);
            const auto fr = xa_gtyp_fresh_from_list(tps, nullptr, al_tail(dyn));
            const auto tmap1 = al_head(fr);
            const auto dyn1 = al_cons(al_head(dyn), al_tail(fr));
            const auto fields = al_tail(al_nth(idx, rawvars));
            const auto uvs = xa_gtyp_uvs_from_tmap(tps, xa_gtyp_variant_tmap(tps, fields, tmap1), nullptr);
            const auto exps = xa_gtyp_raw_list(fields, tmap1, st0, nullptr);
            const auto fit0 = xa_gtyp_vec_fields_fit_p(al_tail(arg_vals), exps, dyn1);
            const auto fit = [&]() -> AlVal {
              if (al_truthy(al_head(fit0)) &&
                al_truthy(al_at_c<10>(state)) &&
                al_truthy(xa_gtyp_any_typed_pid_p(al_tail(arg_vals), al_head(al_tail(fit0))))) {
                const auto rb = xa_gtyp_strict_pid_rebind_loop(
                  al_reverse(xa_gtyp_push_pairs(al_tail(arg_vals), exps, nullptr)),
                  al_tail(fit0),
                  int64_t{0},
                  nullptr
                );
                if (al_truthy(al_head(rb))) {
                  return xa_gtyp_vec_fields_fit_p(al_tail(arg_vals), exps, al_tail(rb));
                } else {
                  return fit0;
                }
              } else {
                return fit0;
              }
            }();
            if (al_truthy(al_head(fit))) {
              const auto dyn2 = al_tail(fit);
              const auto euvs = xa_gtyp_erase_unbound_uvs(uvs, al_head(dyn2), nullptr);
              return al_cons(xa_gtyp_resolve_eval(al_list("g", tname, euvs), al_head(dyn2), nullptr), dyn2);
            } else {
              return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
            }
          }
        }
      }
    }
  } else {
    if (al_equal(hn, "vec")) {
      return xa_gtyp_eval_vec_elems(arg_vals, dyn, al_at_c<10>(state));
    } else {
      return al_cons(fb, dyn);
    }
  }
}

/// Returns the element type (`"i64"` or `"f64"`) for `at`/`vec-ref` on primitive indexable types
/// (`str`, `slice`, and packed typed vectors), `("ja" slots)` for dynamic reads of heterogeneous vector literals,
/// or `nil` otherwise.
[[nodiscard]] AlVal xa_gtyp_eval_vecref_prim(auto t0, auto dyn) {
  if (al_is_str(t0) &&
    (al_equal(t0, "str") ||
      al_equal(t0, "slice") ||
      al_equal(t0, "i64-vec") ||
      al_equal(t0, "i32-vec") ||
      al_equal(t0, "u8-vec"))) {
    return al_cons("i64", dyn);
  } else if (al_equal(t0, "f64-vec") || al_equal(t0, "f32-vec")) {
    return al_cons("f64", dyn);
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "h") &&
    al_equal(al_nth(int64_t{1}, t0), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{2}, t0))) {
    return al_cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(al_nth(int64_t{2}, t0), al_head(dyn), nullptr)), dyn);
  } else {
    return al_cons(nullptr, dyn);
  }
}

/// Merges one key or value slot `t0` into an inferred map builder slot `m0`, preserving join-synthesized `"ja"`
/// provenance on an empty builder's open variable and closing any `"ja"`-vs-negative-obligation slot via join.
// local
[[nodiscard]] AlVal xa_gtyp_put_inferred_slot(auto t0, auto m0, auto dyn, auto strict_p) {
  const auto subst = al_head(dyn);
  const auto dm = xa_gtyp_deref_raw(m0, subst);
  if (al_equal(m0, "__het__")) {
    return al_cons("__het__", dyn);
  } else if (al_truthy(xa_gtyp_open_uv_p(dm)) &&
    (al_truthy(xa_gtyp_ja_p(t0)) || al_truthy(xa_gtyp_ea_p(t0)))) {
    return al_cons(t0, al_cons(xa_avl_put(xa_gtyp_uv_key(al_nth(int64_t{1}, dm)), t0, subst), al_tail(dyn)));
  } else if (al_truthy(xa_gtyp_ja_wash_p(t0, m0, subst))) {
    const auto jr = xa_gtyp_join2_strict(t0, m0, dyn, true);
    if (al_is_null(al_head(jr)) || al_truthy(xa_gtyp_ja_p(al_head(jr)))) {
      return al_cons("__het__", al_tail(jr));
    } else {
      return jr;
    }
  } else {
    const auto ur = xa_gtyp_unify_one(t0, m0, dyn);
    if (al_truthy(al_head(ur))) {
      return xa_gtyp_strict_pid_merge2(t0, m0, m0, al_tail(ur), strict_p);
    } else {
      const auto jr = xa_gtyp_join2_strict(t0, m0, dyn, true);
      if (al_is_null(al_head(jr)) || al_truthy(xa_gtyp_ja_p(al_head(jr)))) {
        return al_cons("__het__", al_tail(jr));
      } else {
        return jr;
      }
    }
  }
}

/// Widens an inferred map-literal builder `("m" "map" (K V))` on `put`/`map-put`, promoting `nil` + `T` to `(? T)`,
/// preserving typed `(pid M)` protocols recursively under `--strict-types` (`strict-p`), and marking concrete
/// mismatches as `"__het__"` so heterogeneous option maps remain valid as `map` / `(map K any)`.
[[nodiscard]] AlVal xa_gtyp_put_inferred_map(auto margs, auto tk0, auto tv0, auto dyn, auto strict_p) {
  const auto tk = xa_sym_widen_deep(xa_gtyp_deref_raw(tk0, al_head(dyn)));
  const auto tv = xa_sym_widen_deep(xa_gtyp_deref_raw(tv0, al_head(dyn)));
  const auto rk = xa_gtyp_put_inferred_slot(tk, al_nth(int64_t{0}, margs), dyn, strict_p);
  const auto nk = al_head(rk);
  const auto dyn1 = al_tail(rk);
  const auto rv = xa_gtyp_put_inferred_slot(tv, al_nth(int64_t{1}, margs), dyn1, strict_p);
  const auto nv = al_head(rv);
  const auto dyn2 = al_tail(rv);
  return al_cons(xa_gtyp_resolve_eval(al_list("m", "map", al_list(nk, nv)), al_head(dyn2), nullptr), dyn2);
}

/// Tests whether a dereferenced type term is bare `"pvec"` or parameterized `("g" "pvec" ...)`.
[[nodiscard]] AlVal xa_gtyp_is_pvec_type_p(auto t0) {
  return (al_equal(t0, "pvec") ||
    (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "pvec")));
}

/// Tests whether a base type string names a packed flat vector (`i64-vec`, `f64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
[[nodiscard]] AlVal xa_gtyp_packed_vec_str_p(auto t0) {
  return al_and(
    al_is_str(t0),
    [&]() -> AlVal {
      return xa_str_in(t0, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec");
    }
  );
}

/// Tests whether a base type string names a non-container scalar type rejected by `vec-set`/`put`.
[[nodiscard]] AlVal xa_gtyp_scalar_str_p(auto t0) {
  return al_and(
    al_is_str(t0),
    [&]() -> AlVal {
      return al_or(
        xa_sym_lit_p(t0),
        [&]() -> AlVal {
          return xa_str_in(
            t0,
            "i64",
            "f64",
            "bool",
            "str",
            "sym",
            "slice",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "fn",
            "future",
            "nil"
          );
        }
      );
    }
  );
}

/// Length of a literal list argument (`(list e ...)`, `'(e ...)`, `nil`) written at a call site, or `nil`
/// when the argument is anything else or `list` is shadowed by a local or user definition.
[[nodiscard]] AlVal xa_gtyp_lit_list_len(auto x, auto env, auto state) {
  if (al_is_null(x)) {
    return int64_t{0};
  } else if (al_equal(x, sexp(al_sym("quote"), nullptr))) {
    return int64_t{0};
  } else if (al_is_null(al_is_pair(x))) {
    return nullptr;
  } else if (al_is_sym(al_head(x)) &&
    al_equal(al_str(al_head(x)), "quote") &&
    al_equal(xa_list_len(al_tail(x)), int64_t{1})) {
    const auto q = al_nth(int64_t{1}, x);
    if (al_is_pair(q) && al_truthy(xa_proper_list_p(q))) {
      return xa_list_len(q);
    } else {
      return nullptr;
    }
  } else if (al_is_sym(al_head(x)) &&
    al_truthy(xa_proper_list_p(x)) &&
    al_equal(xa_bi_name(al_str(al_head(x))), "list") &&
    al_truthy(xa_gtyp_unshadowed_bi_p(al_str(al_head(x)), env, state))) {
    return xa_list_len(al_tail(x));
  } else {
    return nullptr;
  }
}

/// Explicit-stack test for effect information anywhere inside an instantiated type term: a function type
/// carrying a non-empty effect annotation, or a bare effect argument. Only such a slot needs the precise
/// closed union below; every other slot keeps the gradual `any` the checker already produced, so inference
/// elsewhere is untouched.
[[nodiscard]] AlVal xa_gtyp_type_has_eff_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(t0))) {
      return xa_gtyp_type_has_eff_p(rem);
    } else if (al_equal(al_head(t0), "eff")) {
      return true;
    } else if (al_equal(al_head(t0), "fn") && al_truthy(xa_gtyp_eff_nonempty_p(xa_gtyp_fn_eff(t0)))) {
      return true;
    } else {
      return xa_gtyp_type_has_eff_p(al_cons(al_head(t0), al_cons(al_tail(t0), rem)));
    }
  }
}

/// Reports whether a parsed `("eff" mask evars)` record constrains anything at all (a capability bit or an
/// effect variable); `!pure` and a missing annotation both constrain nothing.
[[nodiscard]] AlVal xa_gtyp_eff_nonempty_p(auto ef) {
  return (al_is_pair(ef) &&
    ((!(al_equal(al_nth(int64_t{1}, ef), int64_t{0}))) || al_is_pair(al_nth(int64_t{2}, ef))));
}

/// Slot-`idx` raw field type of every ADT variant, instantiated under `tmap`; `nil` when any variant lacks
/// that slot, because then the read says nothing at all about the value.
[[nodiscard]] AlVal xa_gtyp_adt_slot_types(auto vars, auto idx, auto tmap, auto st0, auto acc) {
  if (al_is_null(vars)) {
    return al_reverse(acc);
  } else if (al_is_null(al_is_pair(al_head(vars)))) {
    return nullptr;
  } else if (xa_list_len(al_tail(al_head(vars))) < idx) {
    return nullptr;
  } else {
    return xa_gtyp_adt_slot_types(
      al_tail(vars),
      idx,
      tmap,
      st0,
      al_cons(xa_gtyp_raw_eval(al_nth((idx - int64_t{1}), al_tail(al_head(vars))), tmap, st0, nullptr), acc)
    );
  }
}

/// Type of `(at adt idx)` when the variant is not statically known: the closed union of that slot across
/// every variant, so a callback read out of an effect-parameterized ADT keeps its effect instead of
/// decaying to gradual `any` and smuggling the capability past the checker. Slots that carry no effect at
/// all stay `any`, exactly as before, because `match` already refines them far more precisely.
[[nodiscard]] AlVal xa_gtyp_adt_slot_type(auto vars, auto idx, auto tmap, auto st0) {
  const auto ts = xa_gtyp_adt_slot_types(vars, idx, tmap, st0, nullptr);
  if (al_is_null(ts) || al_is_null(xa_gtyp_type_has_eff_p(ts))) {
    return nullptr;
  } else {
    return xa_gtyp_mk_or(ts);
  }
}

/// Tests whether a dereferenced type can never hold a flat vector, tuple, struct or ADT value (the only values the
/// runtime `vec-len` accepts), so the call is rejected statically; unknown and rigid types stay gradual.
[[nodiscard]] AlVal xa_gtyp_nonvec_known_p(auto t0) {
  if (al_is_str(t0)) {
    return (!(al_equal(t0, "vec") ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "__het__") ||
      al_truthy(xa_typ_is_struct_p(t0))));
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
    return true;
  } else if (al_is_pair(t0) && (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m"))) {
    return xa_str_in(al_nth(int64_t{1}, t0), "list", "pair", "map", "pvec", "future", "pid");
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "h")) {
    return (!(al_equal(al_nth(int64_t{1}, t0), "vec")));
  } else if (al_truthy(xa_gtyp_vn_p(t0))) {
    return (!(al_equal(al_nth(int64_t{1}, t0), "vec")));
  } else {
    return nullptr;
  }
}

/// Tests whether a dereferenced type (or a nullable type's payload) is a scalar, function, future or pid, or a closed
/// union with such a member, which the runtime `len` may reject; strings, slices, lists, maps, vectors and packed
/// vectors stay legal.
[[nodiscard]] AlVal xa_gtyp_nolen_known_p(auto t0) {
  if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
    return xa_gtyp_nolen_known_p(al_nth(int64_t{1}, t0));
  } else if (al_is_str(t0)) {
    return xa_str_in(
      t0,
      "i64",
      "f64",
      "bool",
      "sym",
      "strbuf",
      "ext-bytes",
      "mut-bytes",
      "pid",
      "fn",
      "future"
    );
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
    return true;
  } else if (al_is_pair(t0) && (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m"))) {
    return xa_str_in(al_nth(int64_t{1}, t0), "future", "pid");
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    return xa_gtyp_or_non_len_p(al_nth(int64_t{1}, t0));
  } else {
    return nullptr;
  }
}

/// Tests whether a dereferenced type is a scalar, function, future, pid or map, or a closed union with a member the
/// runtime `at` never indexes (see `xa-gtyp-or-non-idx-p`); strings, slices, lists, pairs, vectors and packed
/// vectors stay legal.
[[nodiscard]] AlVal xa_gtyp_noidx_known_p(auto t0) {
  if (al_is_str(t0)) {
    return xa_str_in(
      t0,
      "i64",
      "f64",
      "bool",
      "sym",
      "strbuf",
      "ext-bytes",
      "mut-bytes",
      "pid",
      "fn",
      "future",
      "map"
    );
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
    return true;
  } else if (al_is_pair(t0) && (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m"))) {
    return xa_str_in(al_nth(int64_t{1}, t0), "map", "future", "pid");
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    return xa_gtyp_or_non_idx_p(al_nth(int64_t{1}, t0));
  } else {
    return nullptr;
  }
}

/// Tests whether the module runs full generic checking (`--strict-types` or any parameterized annotation), where a
/// builtin argument of a statically known wrong kind is rejected instead of left to the runtime check; untyped
/// modules stay gradual even when inference derives a precise type.
[[nodiscard]] AlVal xa_gtyp_gen_ctx_p(auto state) {
  return (!(al_is_null(xa_sb_has_p(" ?has_gen", al_at_c<3>(state)))));
}

/// Infers element/field types of `vec-ref`/`at`, handling `(tuple T1 ... TN)` constant-index bounds and slot types,
/// rejecting nullable `(? T)` and `pvec` (and non-vec targets on `vec-ref`), plus structs/ADTs/containers.
[[nodiscard]] AlVal xa_gtyp_eval_vecref(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto st0 = al_at_c<3>(state);
  const auto arg0 = al_head(args_orig);
  const auto idx = al_nth(int64_t{1}, args_orig);
  const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn));
  [[maybe_unused]] const auto _dop = xa_trdyn_opaque_chk(hn, t0, state);
  if (al_equal(t0, "__err__")) {
    return al_cons("__err__", dyn);
  } else if (al_truthy(xa_gtyp_is_pvec_type_p(t0))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" does not support pvec (use pvec-ref), got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected non-nullable container, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
  } else if (al_truthy(xa_gtyp_vn_p(t0))) {
    if (al_equal(hn, "vec-ref") && al_is_null(al_equal(al_nth(int64_t{1}, t0), "vec"))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-ref expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      [[maybe_unused]] const auto _b = xa_gtyp_chk_vecn_idx(
        hn,
        al_if(al_truthy(xa_gtyp_vn_inferred_p(t0)), [&]() { return nullptr; }, [&]() { return idx; }),
        al_nth(int64_t{3}, t0),
        state
      );
      return al_cons(xa_gtyp_resolve_eval(al_nth(int64_t{2}, t0), al_head(dyn1), nullptr), dyn1);
    }
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "tuple")) {
    return xa_gtyp_eval_vecref_tuple(hn, idx, al_nth(int64_t{2}, t0), arg_vals, state, dyn);
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, t0), "vec")) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    return al_cons(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, t0)), al_head(dyn1), nullptr), dyn1);
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, t0), "list")) {
    if (al_equal(hn, "at")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, t0)), al_head(dyn1), nullptr), dyn1);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-ref expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    }
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "h")) {
    if (al_equal(al_nth(int64_t{1}, t0), "vec") ||
      (al_equal(hn, "at") && al_equal(al_nth(int64_t{1}, t0), "list"))) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      const auto lits = xa_nth_safe(int64_t{2}, t0);
      return xa_gtyp_vecref_neg_chk(
        hn,
        t0,
        idx,
        state,
        [&]() -> AlVal {
          if (al_equal(al_nth(int64_t{1}, t0), "vec") &&
            al_is_pair(lits) &&
            al_is_int(idx) &&
            (!al_is_f64(idx))) {
            const auto n = xa_list_len(lits);
            const auto ridx = al_if((idx < int64_t{0}), [&]() { return (n + idx); }, [&]() { return idx; });
            if ((ridx >= int64_t{0}) && (ridx < n)) {
              return al_cons(xa_gtyp_resolve_eval(al_nth(ridx, lits), al_head(dyn1), nullptr), dyn1);
            } else {
              return al_cons(nullptr, dyn1);
            }
          } else {
            return xa_gtyp_vecref_het_dyn(lits, state, dyn1);
          }
        }()
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
    }
  } else if (al_equal(hn, "at") && al_equal(t0, "nil")) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    return al_cons("nil", dyn1);
  } else if (al_equal(t0, "vec")) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, al_cons(nullptr, dyn1));
  } else if (al_truthy(xa_gtyp_vec_tp_p(t0))) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    return xa_gtyp_vecref_neg_chk(
      hn,
      t0,
      idx,
      state,
      al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(t0, "#e"); }, [&]() { return nullptr; }), dyn1)
    );
  } else if (al_is_str(xa_gtyp_tp_ref_kind(t0)) &&
    al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0)))) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    const auto rk = xa_gtyp_tp_ref_kind(t0);
    if (al_is_int(idx) && (idx >= int64_t{1})) {
      const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", al_sub(rk, int64_t{7}, al_len(rk))), st0);
      if ((!al_is_null(tm)) &&
        al_is_null(al_nth(int64_t{3}, tm)) &&
        (idx <= xa_list_len(al_nth(int64_t{2}, tm)))) {
        return al_cons(xa_gtyp_raw_eval(
          al_nth((idx - int64_t{1}), al_nth(int64_t{2}, tm)),
          xa_gtyp_tm_own_tmap(tm),
          st0,
          nullptr
        ), dyn1);
      } else {
        return al_cons(xa_gtyp_norm_base(xa_typ_st_field(rk, idx, st0)), dyn1);
      }
    } else {
      return xa_gtyp_vecref_neg_chk(
        hn,
        t0,
        idx,
        state,
        al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(t0, "#e"); }, [&]() { return nullptr; }), dyn1)
      );
    }
  } else if (al_equal(hn, "at") && al_equal(xa_gtyp_tp_ref_kind(t0), "pair")) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    return xa_gtyp_vecref_neg_chk(
      hn,
      t0,
      idx,
      state,
      al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_elem(t0, "#e"); }, [&]() { return nullptr; }), dyn1)
    );
  } else if (al_equal(hn, "at") &&
    al_truthy(xa_str_in(
      xa_gtyp_tp_ref_kind(t0),
      "nil",
      "str",
      "slice",
      "i64-vec",
      "f64-vec",
      "f32-vec",
      "i32-vec",
      "u8-vec"
    ))) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    const auto rk = xa_gtyp_tp_ref_kind(t0);
    if (al_equal(rk, "nil")) {
      return al_cons("nil", dyn1);
    } else {
      return xa_gtyp_eval_vecref_prim(rk, dyn1);
    }
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "tp")) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat((al_equal(hn, "at") ? " expected indexable, got " : " expected vec, got "), xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
  } else if (al_equal(hn, "at") &&
    ((al_is_pair(t0) && al_equal(al_head(t0), "fn")) ||
      al_truthy(xa_gtyp_no_len_p(t0)) ||
      (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_or_non_len_p(al_nth(int64_t{1}, t0)))) ||
      (al_truthy(xa_gtyp_noidx_known_p(t0)) && al_truthy(xa_gtyp_gen_ctx_p(state))))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to at expected str, list, vec, typed vec, or slice, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
  } else if (al_equal(hn, "vec-ref") &&
    ((al_is_pair(t0) && al_equal(al_head(t0), "fn")) ||
      (al_is_pair(t0) &&
        (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) &&
        al_truthy(xa_str_in(al_nth(int64_t{1}, t0), "map", "pair", "future", "pid"))) ||
      (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_or_non_vec_p(al_nth(int64_t{1}, t0)))) ||
      (al_is_str(t0) && (!al_truthy(xa_typ_is_struct_p(t0)))))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-ref expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
  } else if (al_is_int(idx) && (idx >= int64_t{1})) {
    return xa_gtyp_eval_vecref_slot(hn, arg0, idx, t0, args_orig, arg_vals, env, st0, state, dyn);
  } else {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{1}, arg_vals)),
      al_list("i64"),
      state,
      dyn
    );
    if (al_truthy(xa_gtyp_or_p(t0))) {
      return xa_gtyp_eval_vecref_or(
        hn,
        al_nth(int64_t{1}, t0),
        t0,
        idx,
        args_orig,
        arg_vals,
        env,
        state,
        dyn1
      );
    } else {
      return xa_gtyp_vecref_nom_dyn(hn, t0, idx, state, dyn1);
    }
  }
}

/// Preserves a nominal struct only for a literal, in-bounds data slot and a value compatible with its field.
/// `vec any` carries no nominal type or field information, including for ADTs whose variant is unknown, and is also
/// the result when the field's type has a bottom slot (a phantom type argument) the stored value may fill.
[[nodiscard]] AlVal xa_gtyp_eval_vecset_struct(auto hn, auto tp, auto name, auto targs, auto idx, auto tidx, auto tval, auto state, auto dyn) {
  const auto st0 = al_at_c<3>(state);
  const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", name), st0);
  [[maybe_unused]] const auto _seal = al_if(al_is_null(tm), [&]() { return true; }, [&]() { return xa_ref_vecset_seal(hn, name); });
  const auto dyn1 = xa_gtyp_chk_arg_pairs(hn, al_list(tidx), al_list("i64"), state, dyn);
  const auto wide = al_list("g", "vec", al_list(nullptr));
  if ((!al_is_null(tm)) &&
    al_is_null(al_nth(int64_t{3}, tm)) &&
    al_is_int(idx) &&
    al_truthy(xa_fixnum_fits(idx)) &&
    (idx >= int64_t{1}) &&
    (idx <= xa_list_len(al_nth(int64_t{2}, tm)))) {
    const auto tmap = xa_gtyp_bind_tmap(al_nth(int64_t{1}, tm), targs, nullptr);
    const auto expf = xa_gtyp_raw_eval(al_nth((idx - int64_t{1}), al_nth(int64_t{2}, tm)), tmap, st0, nullptr);
    if ((!(al_is_null(xa_gtyp_deref(expf, al_head(dyn1))))) &&
      al_is_null(xa_gtyp_deref(tval, al_head(dyn1)))) {
      return al_cons(wide, dyn1);
    } else {
      const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, al_list(tval), al_list(expf), state, dyn1);
      return al_cons(al_if(al_truthy(xa_gtyp_has_bot_p(expf, al_head(dyn2))), [&]() { return wide; }, [&]() { return xa_gtyp_resolve_eval(tp, al_head(dyn2), nullptr); }), dyn2);
    }
  } else {
    return al_cons(wide, dyn1);
  }
}

/// Explicit-stack strict-fit check for variable-index tuple updates: ensures `tval` does not rely on gradual `any` or
/// unparameterized container wildcards (`vec`, `list`, `fn`, `(vec any)`, etc.) to satisfy a more specific slot type.
[[nodiscard]] AlVal xa_gtyp_slot_strict_fit_p(auto stk, auto subst) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto pr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto a = xa_gtyp_deref(al_head(pr), subst);
    const auto b = xa_gtyp_deref(al_tail(pr), subst);
    if (al_is_null(b) || al_equal(b, "__err__") || al_equal(a, "__err__")) {
      return xa_gtyp_slot_strict_fit_p(rem, subst);
    } else if (al_is_null(a)) {
      return nullptr;
    } else if (al_is_pair(a) && al_equal(al_head(a), "uv")) {
      return xa_gtyp_slot_strict_fit_p(rem, subst);
    } else if (al_is_pair(b) && al_equal(al_head(b), "uv")) {
      return xa_gtyp_slot_strict_fit_p(rem, subst);
    } else if (al_is_pair(a) && al_equal(al_head(a), "u")) {
      return xa_gtyp_slot_strict_fit_p(
        al_cons(al_cons(al_nth(int64_t{1}, a), b), al_cons(al_cons(al_nth(int64_t{2}, a), b), rem)),
        subst
      );
    } else if (al_is_pair(b) && al_equal(al_head(b), "u")) {
      return xa_gtyp_slot_strict_fit_p(
        al_cons(al_cons(a, al_nth(int64_t{1}, b)), al_cons(al_cons(a, al_nth(int64_t{2}, b)), rem)),
        subst
      );
    } else if (al_is_pair(b) && al_equal(al_head(b), "?")) {
      if (al_equal(a, "nil")) {
        return xa_gtyp_slot_strict_fit_p(rem, subst);
      } else if (al_is_pair(a) && al_equal(al_head(a), "?")) {
        return xa_gtyp_slot_strict_fit_p(
          al_cons(al_cons(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)), rem),
          subst
        );
      } else {
        return xa_gtyp_slot_strict_fit_p(al_cons(al_cons(a, al_nth(int64_t{1}, b)), rem), subst);
      }
    } else if (al_is_pair(a) && al_equal(al_head(a), "?")) {
      return nullptr;
    } else if (al_is_str(a) &&
      al_is_pair(b) &&
      (al_equal(al_head(b), "g") || al_equal(al_head(b), "m") || al_equal(al_head(b), "fn"))) {
      if (al_equal(a, "nil") && al_equal(al_head(b), "g") && al_equal(al_nth(int64_t{1}, b), "list")) {
        return xa_gtyp_slot_strict_fit_p(rem, subst);
      } else if (al_truthy(xa_typ_is_struct_p(a)) &&
        al_equal(al_head(b), "g") &&
        al_equal(al_nth(int64_t{1}, b), "vec") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, b)), int64_t{1}) &&
        al_is_null(xa_gtyp_deref(al_head(al_nth(int64_t{2}, b)), subst))) {
        return xa_gtyp_slot_strict_fit_p(rem, subst);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(a) && al_equal(al_head(a), "h") && al_is_pair(b) && al_equal(al_head(b), "g")) {
      if (al_equal(al_nth(int64_t{1}, a), "vec") && al_equal(al_nth(int64_t{1}, b), "tuple")) {
        const auto lits = xa_nth_safe(int64_t{2}, a);
        const auto es = al_nth(int64_t{2}, b);
        if (al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))) {
          return xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(lits, es, rem), subst);
        } else {
          return nullptr;
        }
      } else if (al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)) &&
        al_equal(xa_list_len(al_nth(int64_t{2}, b)), int64_t{1}) &&
        al_is_null(xa_gtyp_deref(al_head(al_nth(int64_t{2}, b)), subst))) {
        return xa_gtyp_slot_strict_fit_p(rem, subst);
      } else {
        return nullptr;
      }
    } else if (al_is_pair(a) && al_equal(al_head(a), "fn") && al_is_pair(b) && al_equal(al_head(b), "fn")) {
      if (al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, b)))) {
        return xa_gtyp_slot_strict_fit_p(
          al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), xa_gtyp_push_pairs(al_nth(int64_t{1}, b), al_nth(int64_t{1}, a), rem)),
          subst
        );
      } else {
        return nullptr;
      }
    } else if (al_is_pair(a) &&
      al_is_pair(b) &&
      (al_equal(al_head(a), "g") || al_equal(al_head(a), "m")) &&
      (al_equal(al_head(b), "g") || al_equal(al_head(b), "m"))) {
      if (al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)) &&
        al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
        return xa_gtyp_slot_strict_fit_p(
          xa_gtyp_push_g_args(
            al_nth(int64_t{1}, a),
            xa_gtyp_inv_mode(al_nth(int64_t{1}, a)),
            al_nth(int64_t{2}, a),
            al_nth(int64_t{2}, b),
            subst,
            int64_t{0},
            rem
          ),
          subst
        );
      } else if (al_equal(al_nth(int64_t{1}, a), "vec") && al_equal(al_nth(int64_t{1}, b), "tuple")) {
        const auto lits = xa_nth_safe(int64_t{3}, a);
        const auto es = al_nth(int64_t{2}, b);
        if (al_is_pair(lits) && al_equal(xa_list_len(lits), xa_list_len(es))) {
          return xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(lits, es, rem), subst);
        } else {
          return nullptr;
        }
      } else if (al_equal(al_nth(int64_t{1}, a), "tuple") &&
        al_equal(al_nth(int64_t{1}, b), "vec") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, b)), int64_t{1})) {
        return xa_gtyp_slot_strict_fit_p(
          xa_gtyp_push_all_to_one(al_nth(int64_t{2}, a), al_head(al_nth(int64_t{2}, b)), rem),
          subst
        );
      } else if (al_equal(al_nth(int64_t{1}, a), "pair") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, a)), int64_t{2}) &&
        al_equal(al_nth(int64_t{1}, b), "list") &&
        al_equal(xa_list_len(al_nth(int64_t{2}, b)), int64_t{1})) {
        return xa_gtyp_slot_strict_fit_p(
          al_cons(al_cons(al_nth(int64_t{0}, al_nth(int64_t{2}, a)), al_nth(int64_t{0}, al_nth(int64_t{2}, b))), al_cons(al_cons(al_nth(int64_t{1}, al_nth(int64_t{2}, a)), b), rem)),
          subst
        );
      } else {
        return nullptr;
      }
    } else {
      return xa_gtyp_slot_strict_fit_p(rem, subst);
    }
  }
}

/// Non-constant-index `vec-set`/`put` on a tuple: `(t . dyn')` when the value strictly fits every slot type without
/// gradual wildcard downcasting (so no slot can be silently retyped), else `(nil . dyn)` to widen to `(vec any)`.
[[nodiscard]] AlVal xa_gtyp_fits_all_slots(auto ts, auto tval, auto dyn) {
  if (al_is_null(ts)) {
    return al_cons(true, dyn);
  } else if (al_is_null(xa_gtyp_slot_strict_fit_p(al_list(al_cons(tval, al_head(ts))), al_head(dyn)))) {
    return al_cons(nullptr, dyn);
  } else {
    const auto ur = xa_gtyp_compat_one(tval, xa_gtyp_bot_exp(tval, al_head(ts), al_head(dyn)), dyn);
    if (al_truthy(al_head(ur))) {
      return xa_gtyp_fits_all_slots(al_tail(ts), tval, al_tail(ur));
    } else {
      return al_cons(nullptr, dyn);
    }
  }
}

/// Obligations a vector update keeps: those of the container `t0` (a heterogeneous vector's own, a tuple's obligated
/// slots, or `t0` itself, as a type parameter marked owing one in a generic re-check) and of the stored value `tval`
/// (`xa-gtyp-het-obl-collect`); nil when none owes a negative effect claim.
[[nodiscard]] AlVal xa_gtyp_vecset_obl(auto t0, auto tval, auto subst) {
  const auto own = [&]() -> AlVal {
    if (al_is_pair(t0) && al_equal(al_head(t0), "h")) {
      return xa_gtyp_het_own_obl(t0, subst);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "tuple")) {
      return xa_gtyp_het_obl_collect(al_nth(int64_t{2}, t0), subst, nullptr);
    } else {
      return xa_gtyp_het_obl_collect(al_list(t0), subst, nullptr);
    }
  }();
  return xa_gtyp_het_obl_union(own, xa_gtyp_het_obl_collect(al_list(tval), subst, nullptr));
}

/// Type of a `vec-set`/`put` that widens `t0` to the bare vector `wide`: an element-less heterogeneous vector owing
/// the obligations `xa-gtyp-vecset-obl` collects, so `(vec-set (vec 1 "a") 0 pure-g)` reads back no `any`.
[[nodiscard]] AlVal xa_gtyp_vecset_widen(auto t0, auto tval, auto wide, auto subst) {
  const auto obl = xa_gtyp_vecset_obl(t0, tval, subst);
  if (al_is_pair(obl)) {
    return xa_gtyp_mk_h("vec", nullptr, obl);
  } else {
    return wide;
  }
}

/// First type of `ts` owing a negative effect obligation (`xa-gtyp-eff-claim-neg-p`), else nil.
[[nodiscard]] AlVal xa_gtyp_first_neg(auto ts, auto subst) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_eff_claim_neg_p(al_head(ts), subst))) {
    return al_head(ts);
  } else {
    return xa_gtyp_first_neg(al_tail(ts), subst);
  }
}

/// Refuses a container update `hn` storing the types `ts` into a slot of type `r` when one of them owes a negative
/// effect obligation that `r` does not (a bare `map`, an `any` container or a `"__het__"` slot reads it back as `any`).
/// A slot demanding bottom where the obligation was owed accepts nothing there, so it stands (`xa-gtyp-join-keep-neg`).
[[nodiscard]] AlVal xa_gtyp_neg_kept_chk(auto hn, auto ts, auto r, auto state, auto subst) {
  const auto bad = xa_gtyp_first_neg(ts, subst);
  if (al_is_null(bad) ||
    al_truthy(xa_gtyp_eff_claim_neg_p(r, subst)) ||
    al_truthy(xa_gtyp_bot_pos_loop(al_list(al_cons(r, nullptr)), subst, int64_t{0}, nullptr))) {
    return true;
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": ", al_cat(hn, al_cat(" would widen ", al_cat(xa_gtyp_fmt_eval(bad, subst, nullptr), ", which owes an effect obligation, to any (give the container a precise element type)"))))))));
  }
}

/// Answer `res` (`(type . dyn)`) of a container update `hn` storing `ts`, checked by `xa-gtyp-neg-kept-chk` against
/// the answer's own type (an `"__err__"` answer stands).
[[nodiscard]] AlVal xa_gtyp_upd_keep_neg(auto hn, auto ts, auto res, auto state) {
  if (al_equal(al_head(res), "__err__") || al_truthy(xa_gtyp_has_err_p(ts))) {
    return res;
  } else {
    [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(hn, ts, al_head(res), state, al_head(al_tail(res)));
    return res;
  }
}

/// True when a type of `ts` is the diverging `"__err__"`: the update never returns, so nothing is stored.
[[nodiscard]] AlVal xa_gtyp_has_err_p(auto ts) {
  if (al_is_null(ts)) {
    return nullptr;
  } else if (al_equal(al_head(ts), "__err__")) {
    return true;
  } else {
    return xa_gtyp_has_err_p(al_tail(ts));
  }
}

/// Record-site answer `res`: a `put`/`map-put`/`map-merge` is checked by `xa-gtyp-upd-keep-neg` over every argument, so
/// a record widened to a bare `map` keeps no obligation it cannot owe, and a `get`/`get-or` read (dynamic key into an
/// open record) by `xa-gtyp-neg-kept-chk` over the record and default, so neither is read back as `any`.
[[nodiscard]] AlVal xa_gtyp_rec_upd_keep_neg(auto hn, auto arg_vals, auto res, auto state) {
  if (al_truthy(xa_str_in(hn, "put", "map-put", "map-merge"))) {
    return xa_gtyp_upd_keep_neg(hn, arg_vals, res, state);
  } else if (al_truthy(xa_str_in(hn, "get", "map-get", "get-or", "map-get-or")) &&
    al_is_null(al_head(res))) {
    [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
      hn,
      al_cons(al_head(arg_vals), al_tail(al_tail(arg_vals))),
      al_head(res),
      state,
      al_head(al_tail(res))
    );
    return res;
  } else {
    return res;
  }
}

/// `xa-gtyp-put-inferred-map` with each new key and value slot checked (`xa-gtyp-neg-kept-chk`) against the stored
/// key or value and the builder's old slot, so neither obligation is widened to `"__het__"`.
[[nodiscard]] AlVal xa_gtyp_put_inferred_map_chk(auto hn, auto margs, auto tk, auto tv, auto state, auto dyn) {
  const auto res = xa_gtyp_put_inferred_map(margs, tk, tv, dyn, al_at_c<10>(state));
  const auto r = al_head(res);
  const auto subst = al_head(al_tail(res));
  const auto sl = [&]() -> AlVal {
    if (al_is_pair(r) &&
      al_truthy(xa_str_in(al_head(r), "m", "g")) &&
      al_equal(xa_list_len(al_nth(int64_t{2}, r)), int64_t{2})) {
      return al_nth(int64_t{2}, r);
    } else {
      return al_list(r, r);
    }
  }();
  [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
    hn,
    al_list(tk, al_nth(int64_t{0}, margs)),
    al_nth(int64_t{0}, sl),
    state,
    subst
  );
  [[maybe_unused]] const auto _v = xa_gtyp_neg_kept_chk(
    hn,
    al_list(tv, al_nth(int64_t{1}, margs)),
    al_nth(int64_t{1}, sl),
    state,
    subst
  );
  return res;
}

/// `map-merge` of two inferred map builders with slot types `a0`/`a1` (key, value): joins each slot (`"__het__"`
/// when the join fails) and refuses (`xa-gtyp-neg-kept-chk`) a slot whose join drops an obligation one side owes.
[[nodiscard]] AlVal xa_gtyp_merge_inferred_maps(auto hn, auto a0, auto a1, auto state, auto dyn) {
  const auto jk = xa_gtyp_join2_strict(al_nth(int64_t{0}, a0), al_nth(int64_t{0}, a1), dyn, true);
  const auto nk = al_if((al_is_null(al_head(jk)) || al_truthy(xa_gtyp_ja_p(al_head(jk)))), [&]() { return "__het__"; }, [&]() { return al_head(jk); });
  const auto dyn1 = al_tail(jk);
  const auto jv = xa_gtyp_join2_strict(al_nth(int64_t{1}, a0), al_nth(int64_t{1}, a1), dyn1, true);
  const auto nv = al_if((al_is_null(al_head(jv)) || al_truthy(xa_gtyp_ja_p(al_head(jv)))), [&]() { return "__het__"; }, [&]() { return al_head(jv); });
  const auto dyn2 = al_tail(jv);
  [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
    hn,
    al_list(al_nth(int64_t{0}, a0), al_nth(int64_t{0}, a1)),
    nk,
    state,
    al_head(dyn2)
  );
  [[maybe_unused]] const auto _v = xa_gtyp_neg_kept_chk(
    hn,
    al_list(al_nth(int64_t{1}, a0), al_nth(int64_t{1}, a1)),
    nv,
    state,
    al_head(dyn2)
  );
  return al_cons(xa_gtyp_resolve_eval(al_list("m", "map", al_list(nk, nv)), al_head(dyn2), nullptr), dyn2);
}

/// Types `vec-set`/`put` updates by collection kind, checking parameterized element types and struct fields; an updated
/// element, slot, key or value type keeps its bottom slots filled from the stored value (`xa-gtyp-bot-keep`).
[[nodiscard]] AlVal xa_gtyp_eval_vecset(auto hn, auto args_orig, auto arg_vals, auto state, auto dyn) {
  const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
  [[maybe_unused]] const auto _dop = xa_trdyn_opaque_chk(hn, t0, state);
  [[maybe_unused]] const auto _useal = xa_ref_vecset_or_seal(hn, t0, al_at_c<3>(state));
  const auto idx = al_nth(int64_t{1}, args_orig);
  const auto t1 = al_nth(int64_t{1}, arg_vals);
  const auto tval = al_nth(int64_t{2}, arg_vals);
  if (al_equal(t0, "__err__")) {
    return al_cons("__err__", dyn);
  } else if (al_truthy(xa_gtyp_is_pvec_type_p(t0))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" does not support pvec (use pvec-set), got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "?")) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected non-nullable container, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
  } else if (al_truthy(xa_gtyp_vn_p(t0))) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(hn, al_list(t1), al_list("i64"), state, dyn);
    [[maybe_unused]] const auto _b = xa_gtyp_chk_vecn_idx(
      hn,
      al_if(al_truthy(xa_gtyp_vn_inferred_p(t0)), [&]() { return nullptr; }, [&]() { return idx; }),
      al_nth(int64_t{3}, t0),
      state
    );
    const auto dyn2 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(tval),
      al_list(xa_gtyp_bot_exp(tval, al_nth(int64_t{2}, t0), al_head(dyn1))),
      state,
      dyn1
    );
    if (al_equal(hn, "vec-set") && al_is_null(al_equal(al_nth(int64_t{1}, t0), "vec"))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-set expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    } else {
      return al_cons(xa_gtyp_resolve_eval(
        xa_gtyp_mk_vn_k(
          al_nth(int64_t{1}, t0),
          xa_gtyp_bot_keep(tval, al_nth(int64_t{2}, t0), al_head(dyn2)),
          al_nth(int64_t{3}, t0),
          xa_nth_safe(int64_t{4}, t0)
        ),
        al_head(dyn2),
        nullptr
      ), dyn2);
    }
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "tuple")) {
    return xa_gtyp_eval_vecset_tuple(hn, t0, idx, t1, tval, state, dyn);
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, t0), "vec")) {
    const auto el0 = al_head(al_nth(int64_t{2}, t0));
    const auto dyn2 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(t1, tval),
      al_list("i64", xa_gtyp_bot_exp(tval, el0, al_head(dyn))),
      state,
      dyn
    );
    const auto mr = xa_gtyp_strict_pid_merge2(tval, el0, el0, dyn2, al_at_c<10>(state));
    return al_cons(al_list("g", "vec", al_list(al_head(mr))), al_tail(mr));
  } else if (al_equal(t0, "vec") ||
    (al_is_pair(t0) && al_equal(al_head(t0), "h") && al_equal(al_nth(int64_t{1}, t0), "vec"))) {
    return xa_gtyp_vecset_het_arm(hn, t0, t1, tval, state, dyn);
  } else if (al_truthy(xa_gtyp_vec_tp_p(t0)) ||
    (al_is_str(xa_gtyp_tp_ref_kind(t0)) &&
      al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0))))) {
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, al_list(t1), al_list("i64"), state, dyn);
    return al_cons(al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_tp_derived(t0, "#s", "vec"); }, [&]() { return xa_gtyp_vecset_widen(t0, tval, al_list("g", "vec", al_list(nullptr)), al_head(dyn2)); }), dyn2);
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "m") &&
    al_equal(al_nth(int64_t{1}, t0), "map") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{2})) {
    if (al_equal(hn, "put")) {
      return xa_gtyp_put_inferred_map_chk(hn, al_nth(int64_t{2}, t0), t1, tval, state, dyn);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-set expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    }
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(al_nth(int64_t{1}, t0), "map") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{2})) {
    if (al_equal(hn, "put")) {
      const auto dyn2 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(t1, tval),
        al_list(
          xa_gtyp_bot_exp(t1, al_nth(int64_t{0}, al_nth(int64_t{2}, t0)), al_head(dyn)),
          xa_gtyp_bot_exp(tval, al_nth(int64_t{1}, al_nth(int64_t{2}, t0)), al_head(dyn))
        ),
        state,
        dyn
      );
      return al_cons(al_list(
        "g",
        "map",
        al_list(
          xa_gtyp_bot_keep(t1, al_nth(int64_t{0}, al_nth(int64_t{2}, t0)), al_head(dyn2)),
          xa_gtyp_bot_keep(tval, al_nth(int64_t{1}, al_nth(int64_t{2}, t0)), al_head(dyn2))
        )
      ), dyn2);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-set expected vec, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))));
    }
  } else if (al_equal(t0, "map")) {
    if (al_equal(hn, "put")) {
      return al_cons("map", dyn);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": argument to vec-set expected vec, got map"))));
    }
  } else if (al_equal(hn, "put") && al_equal(xa_gtyp_tp_ref_kind(t0), "map")) {
    return al_cons(xa_gtyp_tp_derived(t0, "#p", "map"), dyn);
  } else if (al_equal(hn, "put") && al_truthy(xa_gtyp_packed_vec_str_p(xa_gtyp_tp_ref_kind(t0)))) {
    const auto rk = xa_gtyp_tp_ref_kind(t0);
    const auto el = ((al_equal(rk, "f64-vec") || al_equal(rk, "f32-vec")) ? "f64" : "i64");
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, al_list(t1, tval), al_list("i64", el), state, dyn);
    return al_cons(rk, dyn2);
  } else if (al_equal(t0, "list") ||
    al_equal(t0, "pair") ||
    (al_is_pair(t0) && al_equal(al_head(t0), "tp")) ||
    (al_is_pair(t0) && al_equal(al_head(t0), "fn")) ||
    (al_is_pair(t0) && al_equal(al_head(t0), "h") && al_equal(al_nth(int64_t{1}, t0), "list")) ||
    (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_truthy(xa_str_in(al_nth(int64_t{1}, t0), "list", "pair", "future", "pid"))) ||
    (al_truthy(xa_gtyp_or_p(t0)) && al_truthy(xa_gtyp_or_non_vec_p(al_nth(int64_t{1}, t0)))) ||
    al_truthy(xa_gtyp_scalar_str_p(t0))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat((al_equal(hn, "put") ? " expected vec/map/packed-vec, got " : " expected vec, got "), xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    return xa_gtyp_eval_vecset_or(hn, al_nth(int64_t{1}, t0), args_orig, arg_vals, state, dyn);
  } else if (al_truthy(xa_gtyp_packed_vec_str_p(t0))) {
    if (al_equal(hn, "put")) {
      const auto el = ((al_equal(t0, "f64-vec") || al_equal(t0, "f32-vec")) ? "f64" : "i64");
      const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, al_list(t1, tval), al_list("i64", el), state, dyn);
      return al_cons(t0, dyn2);
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to vec-set expected vec, got ", t0)))));
    }
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "g")) {
    return xa_gtyp_eval_vecset_struct(
      hn,
      t0,
      al_nth(int64_t{1}, t0),
      al_nth(int64_t{2}, t0),
      idx,
      t1,
      tval,
      state,
      dyn
    );
  } else if (al_truthy(xa_typ_is_struct_p(t0))) {
    return xa_gtyp_eval_vecset_struct(
      hn,
      t0,
      al_sub(t0, int64_t{7}, al_len(t0)),
      nullptr,
      idx,
      t1,
      tval,
      state,
      dyn
    );
  } else {
    return al_cons(al_if(al_equal(hn, "vec-set"), [&]() { return xa_gtyp_vecset_widen(t0, tval, "vec", al_head(dyn)); }, [&]() { return t0; }), dyn);
  }
}

/// Maps a non-pair, non-vector quoted atom to its static type tag (`nil` for non-fixnum bignums or unknown atoms).
[[nodiscard]] AlVal xa_gtyp_quote_atom_type(auto x) {
  if (al_is_null(x)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "bool";
  } else if (al_is_f64(x)) {
    return "f64";
  } else if (al_is_int(x)) {
    return xa_gtyp_int_lit_type(x);
  } else if (al_is_str(x)) {
    return "str";
  } else if (al_is_sym(x)) {
    return "sym";
  } else {
    return nullptr;
  }
}

/// Single-pass zero-frame type inference for a quoted proper list of atoms; returns `'fallback` if any element is
/// compound (`pairp`/`vecp`) or the list is improper.
[[nodiscard]] AlVal xa_gtyp_quote_flat_list(auto cur, auto acc, auto hasany, auto hds) {
  if (al_is_null(cur)) {
    if (al_equal(acc, "__het__")) {
      if (al_eq(hds, al_sym("bad"))) {
        return al_list("h", "list");
      } else {
        return al_list("h", "list", al_reverse(hds));
      }
    } else if (al_truthy(hasany)) {
      return "list";
    } else {
      return al_list("g", "list", al_list(acc));
    }
  } else if (!al_is_pair(cur)) {
    return al_sym("fallback");
  } else {
    const auto el = al_head(cur);
    if (al_is_pair(el) || al_is_vec(el)) {
      return al_sym("fallback");
    } else {
      const auto t1 = xa_gtyp_quote_atom_type(el);
      const auto nhds = [&]() -> AlVal {
        if (al_eq(hds, al_sym("bad"))) {
          return al_sym("bad");
        } else if (al_is_null(t1)) {
          return al_sym("bad");
        } else if (al_truthy(xa_str_in_list_p(t1, hds))) {
          return hds;
        } else {
          return al_cons(t1, hds);
        }
      }();
      if (al_eq(acc, al_sym("init"))) {
        return xa_gtyp_quote_flat_list(al_tail(cur), t1, al_is_null(t1), nhds);
      } else if (al_equal(acc, "__het__")) {
        return xa_gtyp_quote_flat_list(al_tail(cur), "__het__", hasany, nhds);
      } else if (al_is_null(t1)) {
        return xa_gtyp_quote_flat_list(al_tail(cur), acc, true, nhds);
      } else if (al_is_null(acc)) {
        return xa_gtyp_quote_flat_list(al_tail(cur), t1, true, nhds);
      } else if (al_equal(acc, t1)) {
        return xa_gtyp_quote_flat_list(al_tail(cur), acc, hasany, nhds);
      } else if (al_equal(acc, "nil")) {
        return xa_gtyp_quote_flat_list(al_tail(cur), xa_gtyp_mk_opt_k(t1, true), hasany, nhds);
      } else if (al_equal(t1, "nil")) {
        return xa_gtyp_quote_flat_list(al_tail(cur), xa_gtyp_mk_opt_k(acc, true), hasany, nhds);
      } else if (al_is_pair(acc) && al_equal(al_head(acc), "?") && al_equal(al_nth(int64_t{1}, acc), t1)) {
        return xa_gtyp_quote_flat_list(al_tail(cur), acc, hasany, nhds);
      } else {
        return xa_gtyp_quote_flat_list(al_tail(cur), "__het__", hasany, nhds);
      }
    }
  }
}

/// Incrementally tracks distinct closed element types for heterogeneous quoted lists up to `xa-gtyp-or-lim`.
[[nodiscard]] AlVal xa_gtyp_quote_add_hds(auto val, auto subst, auto hds, auto hn) {
  if (al_eq(hds, al_sym("bad"))) {
    return al_cons(al_sym("bad"), hn);
  } else {
    const auto d = al_if(al_is_null(subst), [&]() { return val; }, [&]() { return xa_gtyp_deref(val, subst); });
    if (al_is_null(d)) {
      return al_cons(al_sym("bad"), hn);
    } else if (al_truthy(xa_gtyp_or_member_p(d, hds))) {
      return al_cons(hds, hn);
    } else if (hn >= xa_gtyp_or_lim()) {
      return al_cons(al_sym("bad"), hn);
    } else if ((!al_is_str(d)) && al_is_null(xa_gtyp_het_closed_p(al_list(d), subst, int64_t{0}))) {
      return al_cons(al_sym("bad"), hn);
    } else {
      return al_cons(al_cons(d, hds), al_fx_add(hn, int64_t{1}));
    }
  }
}

/// Widened, vec-tp-stripped and dereferenced form in which a quoted list element (or the running join) is joined.
[[nodiscard]] AlVal xa_gtyp_quote_wd(auto val, auto subst) {
  return xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref(val, subst)));
}

/// One incremental join step matching `xa-gtyp-join-list-loop` for a quoted proper list element already widened to
/// `d2` (xa-gtyp-quote-wd); `acc` is never `"__het__"` here. Returns `(nacc nhasany ndyn)`.
[[nodiscard]] AlVal xa_gtyp_quote_join1(auto acc, auto hasany, auto d2, auto dyn) {
  const auto subst = al_head(dyn);
  if (al_eq(acc, al_sym("init"))) {
    return al_list(d2, al_is_null(d2), dyn);
  } else if (al_equal(d2, "__err__")) {
    return al_list(acc, hasany, dyn);
  } else if (al_equal(acc, "__err__")) {
    return al_list(d2, hasany, dyn);
  } else if (al_is_null(d2)) {
    return al_list(acc, true, dyn);
  } else if (al_is_null(acc)) {
    return al_list(d2, true, dyn);
  } else {
    const auto d1 = xa_gtyp_quote_wd(acc, subst);
    if (al_equal(d1, "nil") && al_equal(d2, "nil")) {
      return al_list("nil", hasany, dyn);
    } else if (al_equal(d1, "nil")) {
      return al_list(xa_gtyp_mk_opt_k(d2, true), hasany, dyn);
    } else if (al_equal(d2, "nil")) {
      return al_list(xa_gtyp_mk_opt_k(d1, true), hasany, dyn);
    } else if (((al_is_pair(d1) && al_equal(al_head(d1), "uv")) ||
        (al_is_pair(d2) && al_equal(al_head(d2), "uv"))) &&
      (!(al_equal(d1, d2)))) {
      return al_list(d1, true, dyn);
    } else if (al_equal(d1, d2)) {
      return al_list(d1, hasany, dyn);
    } else {
      const auto ur = xa_gtyp_unify_one(d1, d2, dyn);
      if (al_truthy(al_head(ur))) {
        const auto dyn1 = al_tail(ur);
        return al_list(xa_gtyp_resolve_eval(d2, al_head(dyn1), nullptr), hasany, dyn1);
      } else {
        const auto ur2 = xa_gtyp_unify_one(d2, d1, dyn);
        if (al_truthy(al_head(ur2))) {
          const auto dyn1 = al_tail(ur2);
          return al_list(xa_gtyp_resolve_eval(d1, al_head(dyn1), nullptr), hasany, dyn1);
        } else if (al_truthy(xa_gtyp_is_list_like_p(d1)) && al_truthy(xa_gtyp_is_list_like_p(d2))) {
          return al_list("list", hasany, dyn);
        } else if (al_truthy(xa_gtyp_is_vec_like_p(d1)) && al_truthy(xa_gtyp_is_vec_like_p(d2))) {
          return al_list("vec", hasany, dyn);
        } else if (al_truthy(xa_gtyp_typed_pids_p(d1)) && al_truthy(xa_gtyp_typed_pids_p(d2))) {
          return al_list(xa_gtyp_mk_or(al_list(d1, d2)), hasany, dyn);
        } else {
          return al_list("__het__", hasany, dyn);
        }
      }
    }
  }
}

/// Explicit-stack type evaluator for quoted data literals (`'(...)`, `#(...)`, dotted pairs, atoms),
/// inferring parameterized `(list T)`/`(vec T)`/`(pair A B)` or heterogeneous `("h" C)` types with exact vector slots.
[[nodiscard]] AlVal xa_gtyp_quote_eval(auto qv, auto kstk, auto dyn) {
  if (al_is_null(qv)) {
    return xa_gtyp_quote_cont("nil", kstk, dyn);
  } else if (al_eq(qv, true)) {
    return xa_gtyp_quote_cont("bool", kstk, dyn);
  } else if (al_is_f64(qv)) {
    return xa_gtyp_quote_cont("f64", kstk, dyn);
  } else if (al_is_int(qv)) {
    return xa_gtyp_quote_cont(xa_gtyp_int_lit_type(qv), kstk, dyn);
  } else if (al_is_str(qv)) {
    return xa_gtyp_quote_cont("str", kstk, dyn);
  } else if (al_is_sym(qv)) {
    return xa_gtyp_quote_cont(xa_sym_mk(al_str(qv)), kstk, dyn);
  } else if (al_is_pair(qv)) {
    if (al_is_sym(al_head(qv)) && al_equal(al_str(al_head(qv)), "__xa_vec_lit")) {
      const auto elems = al_tail(qv);
      if (al_is_null(elems)) {
        const auto gid = al_tail(dyn);
        return xa_gtyp_quote_cont(
          al_list("g", "vec", al_list(al_list("uv", gid)), al_sym("empty")),
          kstk,
          al_cons(al_head(dyn), (gid + int64_t{1}))
        );
      } else {
        return xa_gtyp_quote_eval(
          al_head(elems),
          al_cons(al_list(int64_t{0}, "vec", nullptr, al_tail(elems)), kstk),
          dyn
        );
      }
    } else {
      const auto flat = xa_gtyp_quote_flat_list(qv, al_sym("init"), nullptr, nullptr);
      if (!(al_eq(flat, al_sym("fallback")))) {
        return xa_gtyp_quote_cont(flat, kstk, dyn);
      } else if (al_truthy(xa_proper_list_p(qv))) {
        return xa_gtyp_quote_eval(
          al_head(qv),
          al_cons(al_list(int64_t{3}, al_sym("init"), nullptr, nullptr, int64_t{0}, al_tail(qv), nullptr), kstk),
          dyn
        );
      } else {
        return xa_gtyp_quote_eval(al_head(qv), al_cons(al_list(int64_t{1}, al_tail(qv)), kstk), dyn);
      }
    }
  } else if (al_is_vec(qv)) {
    return xa_gtyp_quote_cont("vec", kstk, dyn);
  } else {
    return xa_gtyp_quote_cont(nullptr, kstk, dyn);
  }
}

/// Lazily tracks up to `xa-gtyp-or-lim` distinct element types of a quoted list without calling `xa-gtyp-het-closed-p`
/// until a conflict actually produces `"__het__"`.
[[nodiscard]] AlVal xa_gtyp_quote_add_hds_raw(auto val, auto subst, auto hds, auto hn) {
  if (al_eq(hds, al_sym("bad"))) {
    return al_cons(al_sym("bad"), hn);
  } else {
    const auto d = xa_gtyp_deref(val, subst);
    if (al_is_null(d)) {
      return al_cons(al_sym("bad"), hn);
    } else if (al_truthy(xa_gtyp_or_member_p(d, hds))) {
      return al_cons(hds, hn);
    } else if (hn >= xa_gtyp_or_lim()) {
      return al_cons(al_sym("bad"), hn);
    } else {
      return al_cons(al_cons(d, hds), al_fx_add(hn, int64_t{1}));
    }
  }
}

/// Validates every lazily collected distinct element type with `xa-gtyp-het-closed-p` once a quoted list turns `"__het__"`.
[[nodiscard]] AlVal xa_gtyp_quote_close_hds(auto xs, auto subst) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(xa_gtyp_het_closed_p(al_list(al_head(xs)), subst, int64_t{0}))) {
    return nullptr;
  } else {
    return xa_gtyp_quote_close_hds(al_tail(xs), subst);
  }
}

/// Next step after a quoted list element left the running join `acc` unchanged: finish the list type or evaluate the
/// next element. `nrm` is `(subst)` once `acc` is known to be its own xa-gtyp-quote-wd form under that substitution.
[[nodiscard]] AlVal xa_gtyp_quote_elem_next(auto acc, auto hasany, auto nhds, auto nhn, auto todo, auto rem, auto dyn, auto nrm) {
  if (al_is_null(todo)) {
    return xa_gtyp_quote_cont(
      [&]() -> AlVal {
        if (al_equal(acc, "__err__")) {
          return al_list("g", "list", al_list(al_list("uv", al_tail(dyn))));
        } else if (al_truthy(hasany) || al_is_null(acc)) {
          return "list";
        } else {
          return al_list("g", "list", al_list(acc));
        }
      }(),
      rem,
      al_if(al_equal(acc, "__err__"), [&]() { return al_cons(al_head(dyn), (al_tail(dyn) + int64_t{1})); }, [&]() { return dyn; })
    );
  } else {
    return xa_gtyp_quote_eval(
      al_head(todo),
      al_cons(al_list(int64_t{3}, acc, hasany, nhds, nhn, al_tail(todo), nrm), rem),
      dyn
    );
  }
}

/// Joins one quoted proper-list element `val` into frame `fr` = `(3 acc hasany hds hn todo nrm)`. An element whose
/// type already equals `acc`, or whose widened type does while `acc` is its own widened form (checked once per
/// substitution), keeps `acc` without a join; `"__het__"` skips widening the element.
[[nodiscard]] AlVal xa_gtyp_quote_cont_elem(auto fr, auto rem, auto val, auto dyn) {
  const auto acc = al_nth(int64_t{1}, fr);
  const auto hasany = al_nth(int64_t{2}, fr);
  const auto hds = al_nth(int64_t{3}, fr);
  const auto hn = al_nth(int64_t{4}, fr);
  const auto todo = al_nth(int64_t{5}, fr);
  const auto nrm = al_nth(int64_t{6}, fr);
  const auto was_het = al_equal(acc, "__het__");
  const auto sval = [&]() -> AlVal {
    if (al_eq(acc, al_sym("init")) || al_truthy(was_het) || al_is_null(val)) {
      return nullptr;
    } else if (al_is_str(val)) {
      return val;
    } else {
      return xa_gtyp_strip_vec_tp(val);
    }
  }();
  if ((!al_is_null(sval)) && al_equal(sval, acc)) {
    const auto hr = al_if((al_eq(hds, al_sym("bad")) || al_truthy(xa_gtyp_or_member_p(val, hds))), [&]() { return al_cons(hds, hn); }, [&]() { return xa_gtyp_quote_add_hds_raw(val, al_head(dyn), hds, hn); });
    return xa_gtyp_quote_elem_next(acc, hasany, al_head(hr), al_tail(hr), todo, rem, dyn, nrm);
  } else {
    const auto subst = al_head(dyn);
    const auto d2 = [&]() -> AlVal {
      if (al_truthy(was_het)) {
        return nullptr;
      } else if (al_is_str(val)) {
        return val;
      } else {
        return xa_gtyp_quote_wd(val, subst);
      }
    }();
    if ((!al_truthy(was_het)) &&
      (!(al_eq(acc, al_sym("init")))) &&
      (!al_is_null(acc)) &&
      (!(al_equal(acc, "__err__"))) &&
      al_equal(d2, acc) &&
      ((al_is_pair(nrm) && al_eq(al_head(nrm), subst)) ||
        al_equal(xa_gtyp_quote_wd(acc, subst), acc))) {
      const auto hr = al_if(al_eq(hds, al_sym("bad")), [&]() { return al_cons(al_sym("bad"), hn); }, [&]() { return xa_gtyp_quote_add_hds_raw(val, subst, hds, hn); });
      return xa_gtyp_quote_elem_next(
        acc,
        hasany,
        al_head(hr),
        al_tail(hr),
        todo,
        rem,
        dyn,
        al_list(subst)
      );
    } else {
      return xa_gtyp_quote_join_elem(
        acc,
        hasany,
        hds,
        hn,
        todo,
        rem,
        val,
        dyn,
        al_if(al_truthy(was_het), [&]() { return al_list("__het__", hasany, dyn); }, [&]() { return xa_gtyp_quote_join1(acc, hasany, d2, dyn); })
      );
    }
  }
}

/// Slow path of xa-gtyp-quote-cont-elem: folds the join result `jr` of one element into the distinct-type tracking
/// and finishes the list type or evaluates the next element.
[[nodiscard]] AlVal xa_gtyp_quote_join_elem(auto acc, [[maybe_unused]] auto hasany, auto hds, auto hn, auto todo, auto rem, auto val, [[maybe_unused]] auto dyn, auto jr) {
  const auto was_het = al_equal(acc, "__het__");
  const auto nacc = al_nth(int64_t{0}, jr);
  const auto nhasany = al_nth(int64_t{1}, jr);
  const auto dyn1 = al_nth(int64_t{2}, jr);
  const auto hr = [&]() -> AlVal {
    if (al_equal(nacc, "__het__")) {
      const auto h0 = [&]() -> AlVal {
        if (al_truthy(was_het) ||
          al_eq(hds, al_sym("bad")) ||
          al_truthy(xa_gtyp_quote_close_hds(hds, al_head(dyn1)))) {
          return hds;
        } else {
          return al_sym("bad");
        }
      }();
      return xa_gtyp_quote_add_hds(val, al_head(dyn1), h0, hn);
    } else if (al_eq(hds, al_sym("bad"))) {
      return al_cons(al_sym("bad"), hn);
    } else {
      return xa_gtyp_quote_add_hds_raw(val, al_head(dyn1), hds, hn);
    }
  }();
  const auto nhds = al_head(hr);
  const auto nhn = al_tail(hr);
  if (al_equal(nacc, "__het__") && al_eq(nhds, al_sym("bad"))) {
    return xa_gtyp_quote_cont(al_list("h", "list"), rem, dyn1);
  } else if (al_is_null(todo)) {
    if (al_equal(nacc, "__het__")) {
      return xa_gtyp_quote_cont(al_list("h", "list", al_reverse(nhds)), rem, dyn1);
    } else if (al_equal(nacc, "__err__")) {
      const auto gid = al_tail(dyn1);
      return xa_gtyp_quote_cont(
        al_list("g", "list", al_list(al_list("uv", gid))),
        rem,
        al_cons(al_head(dyn1), (gid + int64_t{1}))
      );
    } else if (al_truthy(nhasany) || al_is_null(nacc)) {
      return xa_gtyp_quote_cont("list", rem, dyn1);
    } else {
      return xa_gtyp_quote_cont(al_list("g", "list", al_list(nacc)), rem, dyn1);
    }
  } else {
    return xa_gtyp_quote_eval(
      al_head(todo),
      al_cons(al_list(int64_t{3}, nacc, nhasany, nhds, nhn, al_tail(todo), nullptr), rem),
      dyn1
    );
  }
}

/// Continuation step for `xa-gtyp-quote-eval` joining quoted list/vector elements and assembling pair types.
[[nodiscard]] AlVal xa_gtyp_quote_cont(auto val, auto kstk, auto dyn) {
  if (al_is_null(kstk)) {
    return al_cons(val, dyn);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{3})) {
      return xa_gtyp_quote_cont_elem(fr, rem, val, dyn);
    } else if (al_equal(kind, int64_t{0})) {
      const auto ctor = al_nth(int64_t{1}, fr);
      const auto ndone = al_cons(val, al_nth(int64_t{2}, fr));
      const auto todo = al_nth(int64_t{3}, fr);
      if (al_is_null(todo)) {
        const auto elems = al_reverse(ndone);
        const auto jr = xa_gtyp_join_list(elems, dyn, nullptr);
        const auto jt = al_head(jr);
        const auto dyn1 = al_tail(jr);
        if (al_equal(jt, "__het__")) {
          return xa_gtyp_quote_cont(
            al_if(al_equal(ctor, "vec"), [&]() { return al_list("h", ctor, elems); }, [&]() { return xa_gtyp_mk_het_list(elems, al_head(dyn1)); }),
            rem,
            dyn1
          );
        } else if (al_equal(jt, "__err__")) {
          const auto gid = al_tail(dyn1);
          return xa_gtyp_quote_cont(
            al_if(al_equal(ctor, "vec"), [&]() { return al_list("g", ctor, al_list(al_list("uv", gid)), elems); }, [&]() { return al_list("g", ctor, al_list(al_list("uv", gid))); }),
            rem,
            al_cons(al_head(dyn1), (gid + int64_t{1}))
          );
        } else if (al_is_null(jt)) {
          return xa_gtyp_quote_cont(
            al_if(al_equal(ctor, "vec"), [&]() { return al_list("g", ctor, al_list(nullptr), elems); }, [&]() { return ctor; }),
            rem,
            dyn1
          );
        } else {
          return xa_gtyp_quote_cont(
            al_if(al_equal(ctor, "vec"), [&]() { return al_list("g", ctor, al_list(jt), elems); }, [&]() { return al_list("g", ctor, al_list(jt)); }),
            rem,
            dyn1
          );
        }
      } else {
        return xa_gtyp_quote_eval(
          al_head(todo),
          al_cons(al_list(int64_t{0}, ctor, ndone, al_tail(todo)), rem),
          dyn
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_gtyp_quote_eval(al_nth(int64_t{1}, fr), al_cons(al_list(int64_t{2}, val), rem), dyn);
    } else {
      return xa_gtyp_quote_cont(al_list("g", "pair", al_list(al_nth(int64_t{1}, fr), val)), rem, dyn);
    }
  }
}

/// Predicate returning `t` when every element in a raw parameter type list is `nil` (unannotated).
[[nodiscard]] AlVal xa_gtyp_all_nil_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_null(al_head(xs))) {
    return nullptr;
  } else {
    return xa_gtyp_all_nil_p(al_tail(xs));
  }
}

/// Tests whether a recorded `" ?gfn:"` raw signature has no declared parameter or return type annotations.
[[nodiscard]] AlVal xa_gtyp_rawsig_untyped_p(auto ghit) {
  return al_or(
    al_is_null(ghit),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(ghit)),
        [&]() -> AlVal {
          return xa_gtyp_all_nil_p(al_head(ghit));
        }
      );
    }
  );
}

/// Erases a freshly allocated unification variable `("uv" gid)` to `nil` (`any`) when it remained unconstrained.
[[nodiscard]] AlVal xa_gtyp_own_uv_or_nil(auto rt, auto gid) {
  if (al_is_pair(rt) && al_equal(al_head(rt), "uv") && al_equal(al_nth(int64_t{1}, rt), gid)) {
    return nullptr;
  } else {
    return rt;
  }
}

/// Unifies each `append` argument against `("g" "list" (elem-uv))`, returning `(nil . dyn)` on element mismatch
/// or heterogeneous list input.
[[nodiscard]] AlVal xa_gtyp_eval_append_loop(auto xs, auto elem_uv, auto dyn) {
  if (al_is_null(xs)) {
    return al_cons(true, dyn);
  } else {
    const auto a0 = al_head(xs);
    const auto d0 = xa_gtyp_deref(a0, al_head(dyn));
    if (al_is_pair(d0) && al_equal(al_head(d0), "h")) {
      return al_cons(nullptr, dyn);
    } else {
      const auto ur = xa_gtyp_compat_one(a0, al_list("g", "list", al_list(elem_uv)), dyn);
      if (al_truthy(al_head(ur))) {
        return xa_gtyp_eval_append_loop(al_tail(xs), elem_uv, al_tail(ur));
      } else {
        return al_cons(nullptr, dyn);
      }
    }
  }
}

/// Infers the result type of `(append ...)`, returning `("g" "list" (T))` when homogeneous, `"list"` if
/// unconstrained, or an element-less `("h" "list")` when operand element types conflict, which owes the union of the
/// operands' obligations (`xa-gtyp-append-obl`). Under `--strict-types` (`strict-p`), typed `(pid M)` protocols and
/// rigid type parameters survive recursively across operands regardless of order.
[[nodiscard]] AlVal xa_gtyp_eval_append(auto arg_vals, auto dyn, auto strict_p) {
  if (al_is_null(arg_vals)) {
    return al_cons(nullptr, dyn);
  } else {
    const auto se = al_if(al_truthy(strict_p), [&]() { return xa_gtyp_append_strict_elems(arg_vals, al_head(dyn), nullptr, nullptr); }, [&]() { return nullptr; });
    if (al_is_pair(se) && al_is_pair(al_head(se))) {
      const auto elems = al_head(se);
      const auto jr = xa_gtyp_join_list(elems, dyn, true);
      const auto jt = al_head(jr);
      const auto dyn1 = al_tail(jr);
      if (al_equal(jt, "__het__")) {
        const auto uj = xa_gtyp_append_join_strict(al_tail(elems), al_head(elems), dyn);
        if (al_is_null(al_head(uj)) || al_truthy(xa_gtyp_ja_p(al_head(uj)))) {
          const auto closed = xa_gtyp_mk_or(xa_gtyp_resolve_list(elems, al_head(al_tail(uj)), nullptr));
          return al_cons(xa_gtyp_append_keep_neg(
            al_list("g", "list", al_list(closed)),
            arg_vals,
            al_head(al_tail(uj))
          ), al_tail(uj));
        } else {
          return al_cons(xa_gtyp_append_keep_neg(
            al_list("g", "list", al_list(al_head(uj))),
            arg_vals,
            al_head(al_tail(uj))
          ), al_tail(uj));
        }
      } else if (al_is_null(jt)) {
        return al_cons(xa_gtyp_append_keep_neg("list", arg_vals, al_head(dyn1)), dyn1);
      } else {
        return al_cons(xa_gtyp_append_keep_neg(al_list("g", "list", al_list(jt)), arg_vals, al_head(dyn1)), dyn1);
      }
    } else {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      const auto res = xa_gtyp_eval_append_loop(arg_vals, uv, dyn1);
      if (al_is_null(al_head(res))) {
        return al_cons(xa_gtyp_mk_h("list", nullptr, xa_gtyp_append_obl(arg_vals, al_head(dyn), nullptr)), dyn);
      } else {
        const auto dyn2 = al_tail(res);
        const auto rt = xa_gtyp_resolve_eval(uv, al_head(dyn2), nullptr);
        return al_cons(xa_gtyp_append_keep_neg(
          al_if((al_is_null(rt) || al_is_null(xa_gtyp_own_uv_or_nil(rt, gid))), [&]() { return "list"; }, [&]() { return al_list("g", "list", al_list(rt)); }),
          arg_vals,
          al_head(dyn2)
        ), dyn2);
      }
    }
  }
}

/// `append` result `r` kept as an element-less list owing the operands' obligations (`xa-gtyp-append-obl`) when an
/// operand owes one that `r` no longer does (an `any` element slot or a bare `list` absorbed it).
[[nodiscard]] AlVal xa_gtyp_append_keep_neg(auto r, auto ts, auto subst) {
  if (al_truthy(xa_gtyp_eff_claim_neg_p(r, subst))) {
    return r;
  } else {
    const auto obl = xa_gtyp_append_obl(ts, subst, nullptr);
    if (al_is_null(obl)) {
      return r;
    } else {
      return xa_gtyp_mk_h("list", nullptr, obl);
    }
  }
}

/// Union of the obligations the `append` operands `ts` owe: a heterogeneous operand's own (`xa-gtyp-het-own-obl`), the
/// element type of an obligated `(list E)`, or any other obligated operand type itself.
[[nodiscard]] AlVal xa_gtyp_append_obl(auto ts, auto subst, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    const auto d = xa_gtyp_deref(al_head(ts), subst);
    return xa_gtyp_append_obl(
      al_tail(ts),
      subst,
      [&]() -> AlVal {
        if (al_is_pair(d) && al_equal(al_head(d), "h")) {
          return xa_gtyp_het_obl_union(acc, xa_gtyp_het_own_obl(d, subst));
        } else if (al_is_null(xa_gtyp_eff_claim_neg_p(d, subst))) {
          return acc;
        } else if (al_is_pair(d) &&
          al_equal(al_head(d), "g") &&
          al_equal(al_nth(int64_t{1}, d), "list") &&
          al_equal(xa_list_len(al_nth(int64_t{2}, d)), int64_t{1})) {
          return xa_gtyp_het_obl_union(
            acc,
            al_list(xa_gtyp_resolve_eval(al_head(al_nth(int64_t{2}, d)), subst, nullptr))
          );
        } else {
          return xa_gtyp_het_obl_union(acc, al_list(xa_gtyp_resolve_eval(d, subst, nullptr)));
        }
      }()
    );
  }
}

[[nodiscard]] AlVal xa_gtyp_non_pair_loop(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto t0 = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(t0) ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "nil") ||
      al_equal(t0, "pair") ||
      al_equal(t0, "list")) {
      return nullptr;
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      return nullptr;
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "tp")) {
      if (al_equal(xa_gtyp_tp_ref_kind(t0), "pair") || al_equal(xa_gtyp_tp_ref_kind(t0), "nil")) {
        return nullptr;
      } else {
        return xa_gtyp_non_pair_loop(rem);
      }
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "?") && al_is_pair(al_tail(t0))) {
      return xa_gtyp_non_pair_loop(al_cons(al_nth(int64_t{1}, t0), rem));
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "h")) {
      if (al_equal(al_nth(int64_t{1}, t0), "list") || al_equal(al_nth(int64_t{1}, t0), "pair")) {
        return nullptr;
      } else {
        return xa_gtyp_non_pair_loop(rem);
      }
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "g")) {
      if (al_equal(al_nth(int64_t{1}, t0), "list") || al_equal(al_nth(int64_t{1}, t0), "pair")) {
        return nullptr;
      } else {
        return xa_gtyp_non_pair_loop(rem);
      }
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "u")) {
      return xa_gtyp_non_pair_loop(al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)));
    } else if (al_truthy(xa_gtyp_or_p(t0))) {
      if (al_truthy(xa_gtyp_non_pair_any_p(al_nth(int64_t{1}, t0)))) {
        return true;
      } else {
        return xa_gtyp_non_pair_loop(rem);
      }
    } else {
      return xa_gtyp_non_pair_loop(rem);
    }
  }
}

/// Tests whether any member of a closed union is statically known not to be a pair or list, so an
/// un-narrowed union never reaches `car` / `cdr`.
[[nodiscard]] AlVal xa_gtyp_non_pair_any_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_non_pair_p(al_head(ms)))) {
    return true;
  } else {
    return xa_gtyp_non_pair_any_p(al_tail(ms));
  }
}

/// Tests whether a dereferenced generic type term is statically known not to be a pair or list.
[[nodiscard]] AlVal xa_gtyp_non_pair_p(auto t0) {
  return xa_gtyp_non_pair_loop(al_list(t0));
}

/// Unwraps outer `("?" ...)` nullable wrappers through `subst`, returning `(inner . was-opt-p)`.
[[nodiscard]] AlVal xa_gtyp_unwrap_opt_loop(auto t0, auto subst, auto optp) {
  const auto d = xa_gtyp_deref(t0, subst);
  if (al_is_pair(d) && al_equal(al_head(d), "?") && al_is_pair(al_tail(d))) {
    return xa_gtyp_unwrap_opt_loop(al_nth(int64_t{1}, d), subst, true);
  } else {
    return al_cons(d, optp);
  }
}

/// Wraps a `car`/`cdr`/`cadr`/`cddr` element type with `nil` when its pair/list receiver was nullable (`optp`).
[[nodiscard]] AlVal xa_gtyp_opt_res(auto res, auto optp, auto subst) {
  if (al_truthy(optp)) {
    return xa_gtyp_join_nil_with(xa_gtyp_deref_raw(res, subst), true);
  } else {
    return res;
  }
}

/// Tail-recursive explicit-stack helper testing whether any branch of a union/type term is statically non-numeric.
[[nodiscard]] AlVal xa_gtyp_non_num_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto t0 = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(t0) ||
      al_equal(t0, "__err__") ||
      al_equal(t0, "i64") ||
      al_equal(t0, "i64b") ||
      al_equal(t0, "f64") ||
      al_equal(t0, "int") ||
      al_equal(t0, "num") ||
      al_truthy(xa_gtyp_num_base_p(xa_gtyp_tp_ref_kind(t0)))) {
      return xa_gtyp_non_num_loop(rem);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "uv")) {
      return xa_gtyp_non_num_loop(rem);
    } else if (al_is_pair(t0) && al_equal(al_head(t0), "u")) {
      return xa_gtyp_non_num_loop(al_cons(al_nth(int64_t{1}, t0), al_cons(al_nth(int64_t{2}, t0), rem)));
    } else if (al_truthy(xa_gtyp_or_p(t0))) {
      if (al_truthy(xa_gtyp_non_num_all_p(al_nth(int64_t{1}, t0)))) {
        return true;
      } else {
        return xa_gtyp_non_num_loop(rem);
      }
    } else {
      return true;
    }
  }
}

/// Tests whether any member of a closed union is statically known to be non-numeric, so an un-narrowed
/// union never reaches an arithmetic builtin.
[[nodiscard]] AlVal xa_gtyp_non_num_all_p(auto ms) {
  if (al_is_null(ms)) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_non_num_p(al_head(ms)))) {
    return true;
  } else {
    return xa_gtyp_non_num_all_p(al_tail(ms));
  }
}

/// Tests whether a dereferenced generic type term is statically known to be non-numeric.
[[nodiscard]] AlVal xa_gtyp_non_num_p(auto t0) {
  return xa_gtyp_non_num_loop(al_list(t0));
}

/// Rejects any known non-numeric argument (including rigid `"tp"` vars) to `+`/`-`/`*`/`/`/`<`/`<=`/`>`/`>=`.
[[nodiscard]] AlVal xa_gtyp_chk_num_args(auto hn, auto args, auto state, auto dyn) {
  if (al_is_null(args)) {
    return dyn;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(args), al_head(dyn));
    if (al_truthy(xa_gtyp_non_num_p(t0))) {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(hn, al_cat(" expected numeric, got ", xa_gtyp_fmt_eval(t0, al_head(dyn), nullptr))))))));
    } else {
      return xa_gtyp_chk_num_args(hn, al_tail(args), state, dyn);
    }
  }
}

/// Least upper bound of two numeric scalar result types; `i64` and `f64` keep their legacy `f64` join (f64
/// wins on `+`/`-`/`*`/`/`), while any `int`/`num` operand mixed with `f64` widens to the exact-or-float `num`.
[[nodiscard]] AlVal xa_gtyp_num_res_join(auto a, auto b) {
  if (al_equal(a, b)) {
    return a;
  } else if (al_truthy(xa_gtyp_num_widen_ok_p(a, b))) {
    return b;
  } else if (al_truthy(xa_gtyp_num_widen_ok_p(b, a))) {
    return a;
  } else if ((al_equal(a, "i64") && al_equal(b, "f64")) || (al_equal(a, "f64") && al_equal(b, "i64"))) {
    return "f64";
  } else {
    return "num";
  }
}

/// Infers the numeric result type by folding `xa-gtyp-num-res-join` over the argument types, starting from the
/// carried accumulator (`"i64"` for an empty argument list); any non-numeric argument makes the result gradual.
[[nodiscard]] AlVal xa_gtyp_num_res_type(auto args, auto subst, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto t0 = xa_gtyp_deref(al_head(args), subst);
    const auto b0 = al_if(al_truthy(xa_gtyp_num_base_p(t0)), [&]() { return t0; }, [&]() { return xa_gtyp_tp_ref_kind(t0); });
    if (al_truthy(xa_gtyp_num_base_p(b0))) {
      return xa_gtyp_num_res_type(al_tail(args), subst, xa_gtyp_num_res_join(acc, b0));
    } else {
      return nullptr;
    }
  }
}

/// Identifies stdlib helpers with built-in polymorphic signatures, avoiding unrelated name comparisons.
[[nodiscard]] AlVal xa_gtyp_std_poly_p(auto hn) {
  if (al_len(hn) < int64_t{5}) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<0>(hn);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{112}:
        {
          return xa_str_in(
            hn,
            "pvec-empty",
            "pvecp",
            "pvec-len",
            "pvec-ref",
            "pvec-set",
            "pvec-push",
            "pvec-get-or"
          );
        }
        case int64_t{109}:
        {
          return al_equal(hn, "map-get-or");
        }
        case int64_t{103}:
        {
          return al_equal(hn, "get-or");
        }
        case int64_t{118}:
        {
          return al_equal(hn, "vec-get-or");
        }
        case int64_t{108}:
        {
          return al_equal(hn, "list-head-or");
        }
        case int64_t{116}:
        {
          return al_equal(hn, "try-parse-lisp");
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Helper for `*-get-or` / `list-head-or`: checks whether container `t0` had a concrete element type (or was an
/// empty literal `nil` / fresh-uv container) vs a gradual `any`/bare/container-of-`any` whose return stays `any`.
[[nodiscard]] AlVal xa_gtyp_getor_elem_any_p(auto t0, auto uv, auto subst0, auto subst1) {
  const auto d1 = xa_gtyp_deref(uv, subst1);
  return (al_is_pair(d1) &&
    al_equal(al_head(d1), "uv") &&
    al_equal(al_nth(int64_t{1}, d1), al_nth(int64_t{1}, uv)) &&
    (!(al_equal(t0, "nil"))) &&
    (!(al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_is_pair(al_nth(int64_t{2}, t0)) &&
      al_truthy([&]() -> AlVal {
        const auto e0 = xa_gtyp_deref(al_head(al_nth(int64_t{2}, t0)), subst0);
        return (al_is_pair(e0) && al_equal(al_head(e0), "uv"));
      }()))));
}

/// Checks the fallback argument of `*-get-or` / `list-head-or` against container element type `ev`:
/// a `nil` fallback yields nullable `(? ev)` (via `xa-gtyp-join-nil-with`), while any other fallback
/// must unify with `ev` (preserving type-mismatch diagnostics), and the result keeps `ev` with its bottom slots
/// filled from the fallback (`xa-gtyp-bot-keep`), which the call returns when the element is missing.
[[nodiscard]] AlVal xa_gtyp_chk_getor_def(auto hn, auto tdef, auto ev, auto own_gid, auto state, auto dyn) {
  const auto ddef = xa_gtyp_deref(tdef, al_head(dyn));
  const auto dev = al_if(al_is_null(ev), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(ev, al_head(dyn)); });
  if (al_equal(ddef, "nil") &&
    (!al_is_null(dev)) &&
    (!(al_is_pair(dev) && al_equal(al_head(dev), "uv")))) {
    return al_cons(xa_gtyp_join_nil_with(xa_gtyp_resolve_eval(dev, al_head(dyn), nullptr), true), dyn);
  } else if ((!al_is_null(ev)) && al_truthy(xa_gtyp_ja_wash_p(tdef, ev, al_head(dyn)))) {
    const auto jr = xa_gtyp_join2_strict(ev, tdef, dyn, true);
    const auto rt = al_head(jr);
    return al_cons(al_if(al_is_null(own_gid), [&]() { return rt; }, [&]() { return xa_gtyp_own_uv_or_nil(rt, own_gid); }), al_tail(jr));
  } else {
    const auto dyn2 = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(tdef),
      al_list(xa_gtyp_bot_exp(tdef, ev, al_head(dyn))),
      state,
      dyn
    );
    const auto rt0 = al_if(al_is_null(ev), [&]() { return nullptr; }, [&]() { return xa_gtyp_bot_keep(tdef, ev, al_head(dyn2)); });
    const auto mr = al_if(al_is_null(rt0), [&]() { return al_cons(nullptr, dyn2); }, [&]() { return xa_gtyp_strict_pid_merge2(tdef, rt0, rt0, dyn2, al_at_c<10>(state)); });
    const auto rt = al_head(mr);
    return al_cons(al_if(al_is_null(own_gid), [&]() { return rt; }, [&]() { return xa_gtyp_own_uv_or_nil(rt, own_gid); }), al_tail(mr));
  }
}

/// Types an in-bounds constant-index tuple `vec-get-or` as the exact slot type `tk`: the exact-length tuple guard means
/// the default is never returned, but a non-`nil` default must still be compatible with `tk` (else a type error).
[[nodiscard]] AlVal xa_gtyp_tuple_getor_slot(auto hn, auto tdef, auto tk, auto state, auto dyn) {
  if (al_equal(xa_gtyp_deref(tdef, al_head(dyn)), "nil")) {
    return al_cons(xa_gtyp_resolve_eval(tk, al_head(dyn), nullptr), dyn);
  } else {
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, al_list(tdef), al_list(tk), state, dyn);
    return al_cons(xa_gtyp_resolve_eval(tk, al_head(dyn2), nullptr), dyn2);
  }
}

/// Polymorphic type inference and checking for embedded stdlib container helpers (`pvec-*`, `*-get-or`,
/// `list-head-or`, `try-parse-lisp`) when not shadowed by user code. An element read as `any` from a container owing a
/// negative effect obligation (a refined type parameter a generic re-check marks) is refused (`xa-gtyp-vecref-neg-chk`).
[[nodiscard]] AlVal xa_gtyp_eval_std_poly(auto hn, auto argc, auto args_orig, auto arg_vals, auto state, auto dyn) {
  if (al_equal(hn, "pvec-empty") && al_equal(argc, int64_t{0})) {
    const auto gid = al_tail(dyn);
    return al_cons(al_list("g", "pvec", al_list(al_list("uv", gid))), al_cons(al_head(dyn), (gid + int64_t{1})));
  } else if (al_equal(hn, "pvecp") && al_equal(argc, int64_t{1})) {
    return al_cons("bool", dyn);
  } else if (al_equal(hn, "pvec-len") && al_equal(argc, int64_t{1})) {
    const auto gid = al_tail(dyn);
    const auto uv = al_list("uv", gid);
    [[maybe_unused]] const auto _x_th_1 = al_cons(al_head(dyn), (gid + int64_t{1}));
    [[maybe_unused]] const auto _x_th_2 = xa_gtyp_chk_arg_pairs(
      hn,
      arg_vals,
      al_list(al_list("g", "pvec", al_list(uv))),
      state,
      _x_th_1
    );
    return al_cons("i64", _x_th_2);
  } else if (al_equal(hn, "pvec-push") && al_equal(argc, int64_t{2})) {
    const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_equal(xa_gtyp_tp_ref_kind(t0), "pvec")) {
      return al_cons(xa_gtyp_tp_derived(t0, "#p", "pvec"), dyn);
    } else {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      const auto pexp = al_list("g", "pvec", al_list(uv));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(pexp, uv), state, dyn1);
      const auto rt = xa_gtyp_resolve_eval(uv, al_head(dyn2), nullptr);
      const auto mr = xa_gtyp_strict_pid_merge2(
        rt,
        al_nth(int64_t{1}, arg_vals),
        rt,
        dyn2,
        al_at_c<10>(state)
      );
      return al_cons(al_list("g", "pvec", al_list(al_head(mr))), al_tail(mr));
    }
  } else if (al_equal(hn, "pvec-ref") && al_equal(argc, int64_t{2})) {
    const auto gid = al_tail(dyn);
    const auto uv = al_list("uv", gid);
    const auto pexp = al_list("g", "pvec", al_list(uv));
    const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(pexp, "i64"), state, dyn1);
    const auto rt = xa_gtyp_resolve_eval(uv, al_head(dyn2), nullptr);
    return xa_gtyp_vecref_neg_chk(
      hn,
      xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn)),
      nullptr,
      state,
      al_cons(xa_gtyp_own_uv_or_nil(rt, gid), dyn2)
    );
  } else if (al_equal(hn, "pvec-set") && al_equal(argc, int64_t{3})) {
    const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_equal(xa_gtyp_tp_ref_kind(t0), "pvec")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      return al_cons(xa_gtyp_tp_derived(t0, "#p", "pvec"), dyn1);
    } else {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      const auto pexp = al_list("g", "pvec", al_list(uv));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(pexp, "i64", uv), state, dyn1);
      const auto rt = xa_gtyp_resolve_eval(uv, al_head(dyn2), nullptr);
      const auto mr = xa_gtyp_strict_pid_merge2(
        rt,
        al_nth(int64_t{2}, arg_vals),
        rt,
        dyn2,
        al_at_c<10>(state)
      );
      return al_cons(al_list("g", "pvec", al_list(al_head(mr))), al_tail(mr));
    }
  } else if ((al_equal(hn, "map-get-or") || al_equal(hn, "get-or")) && al_equal(argc, int64_t{3})) {
    const auto tm = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_equal(xa_gtyp_tp_ref_kind(tm), "map")) {
      if (al_truthy(al_at_c<10>(state))) {
        const auto ev = xa_gtyp_tp_elem(tm, "#v");
        const auto tdef = xa_gtyp_deref(al_nth(int64_t{2}, arg_vals), al_head(dyn));
        if (al_equal(tdef, "nil")) {
          return al_cons(xa_gtyp_join_nil_with(ev, true), dyn);
        } else {
          return xa_gtyp_join2_strict(ev, tdef, dyn, true);
        }
      } else {
        [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
          hn,
          al_list(al_nth(int64_t{2}, arg_vals)),
          nullptr,
          state,
          al_head(dyn)
        );
        return xa_gtyp_vecref_neg_chk(hn, tm, nullptr, state, al_cons(nullptr, dyn));
      }
    } else if (al_is_pair(tm) &&
      (al_equal(al_head(tm), "m") || al_equal(al_head(tm), "g")) &&
      al_equal(al_nth(int64_t{1}, tm), "map") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, tm)), int64_t{2})) {
      const auto mk0 = xa_gtyp_deref(al_nth(int64_t{0}, al_nth(int64_t{2}, tm)), al_head(dyn));
      const auto mv0 = xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, tm)), al_head(dyn));
      const auto ek = al_if(al_equal(mk0, "__het__"), [&]() { return nullptr; }, [&]() { return mk0; });
      const auto ev = al_if(al_equal(mv0, "__het__"), [&]() { return nullptr; }, [&]() { return mv0; });
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list(ek),
        state,
        dyn
      );
      return xa_gtyp_chk_getor_def(hn, al_nth(int64_t{2}, arg_vals), ev, nullptr, state, dyn1);
    } else {
      const auto gid = al_tail(dyn);
      const auto uk = al_list("uv", gid);
      const auto uv = al_list("uv", (gid + int64_t{1}));
      const auto mexp = al_list("g", "map", al_list(uk, uv));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{2}));
      const auto dyn1a = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals), al_nth(int64_t{1}, arg_vals)),
        al_list(mexp, uk),
        state,
        dyn1
      );
      return xa_gtyp_vecref_neg_chk(
        hn,
        tm,
        nullptr,
        state,
        [&]() -> AlVal {
          if (al_truthy(xa_gtyp_getor_elem_any_p(tm, uv, al_head(dyn), al_head(dyn1a)))) {
            [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
              hn,
              al_list(al_nth(int64_t{2}, arg_vals)),
              nullptr,
              state,
              al_head(dyn1a)
            );
            return al_cons(nullptr, dyn1a);
          } else {
            return xa_gtyp_chk_getor_def(
              hn,
              al_nth(int64_t{2}, arg_vals),
              uv,
              (gid + int64_t{1}),
              state,
              dyn1a
            );
          }
        }()
      );
    }
  } else if (al_equal(hn, "vec-get-or") && al_equal(argc, int64_t{3})) {
    const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "tuple")) {
      const auto dyn1 = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{1}, arg_vals)),
        al_list("i64"),
        state,
        dyn
      );
      const auto ts = al_nth(int64_t{2}, t0);
      const auto n = xa_list_len(ts);
      const auto idx = al_nth(int64_t{1}, args_orig);
      const auto tdef = al_nth(int64_t{2}, arg_vals);
      if (al_is_int(idx) && (!al_is_f64(idx))) {
        const auto ridx = al_if((idx < int64_t{0}), [&]() { return (n + idx); }, [&]() { return idx; });
        if ((ridx < int64_t{0}) || (ridx >= n)) {
          return al_cons(xa_gtyp_resolve_eval(tdef, al_head(dyn1), nullptr), dyn1);
        } else {
          return xa_gtyp_tuple_getor_slot(hn, tdef, al_nth(ridx, ts), state, dyn1);
        }
      } else {
        return xa_gtyp_tuple_getor_dyn(hn, t0, ts, tdef, state, dyn1);
      }
    } else {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      const auto vexp = al_list("g", "vec", al_list(uv));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      const auto dyn1a = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals), al_nth(int64_t{1}, arg_vals)),
        al_list(vexp, "i64"),
        state,
        dyn1
      );
      return xa_gtyp_vecref_neg_chk(
        hn,
        t0,
        nullptr,
        state,
        [&]() -> AlVal {
          if (al_truthy(xa_gtyp_getor_elem_any_p(t0, uv, al_head(dyn), al_head(dyn1a)))) {
            [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
              hn,
              al_list(al_nth(int64_t{2}, arg_vals)),
              nullptr,
              state,
              al_head(dyn1a)
            );
            return al_cons(nullptr, dyn1a);
          } else {
            return xa_gtyp_chk_getor_def(hn, al_nth(int64_t{2}, arg_vals), uv, gid, state, dyn1a);
          }
        }()
      );
    }
  } else if (al_equal(hn, "pvec-get-or") && al_equal(argc, int64_t{3})) {
    const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    const auto gid = al_tail(dyn);
    const auto uv = al_list("uv", gid);
    const auto pexp = al_list("g", "pvec", al_list(uv));
    const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
    const auto dyn1a = xa_gtyp_chk_arg_pairs(
      hn,
      al_list(al_nth(int64_t{0}, arg_vals), al_nth(int64_t{1}, arg_vals)),
      al_list(pexp, "i64"),
      state,
      dyn1
    );
    return xa_gtyp_vecref_neg_chk(
      hn,
      t0,
      nullptr,
      state,
      [&]() -> AlVal {
        if (al_truthy(xa_gtyp_getor_elem_any_p(t0, uv, al_head(dyn), al_head(dyn1a)))) {
          [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
            hn,
            al_list(al_nth(int64_t{2}, arg_vals)),
            nullptr,
            state,
            al_head(dyn1a)
          );
          return al_cons(nullptr, dyn1a);
        } else {
          return xa_gtyp_chk_getor_def(hn, al_nth(int64_t{2}, arg_vals), uv, gid, state, dyn1a);
        }
      }()
    );
  } else if (al_equal(hn, "list-head-or") && al_equal(argc, int64_t{2})) {
    const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
    if (al_is_pair(t0) &&
      al_equal(al_head(t0), "g") &&
      al_equal(al_nth(int64_t{1}, t0), "pair") &&
      al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{2})) {
      return xa_gtyp_chk_getor_def(
        hn,
        al_nth(int64_t{1}, arg_vals),
        al_nth(int64_t{0}, al_nth(int64_t{2}, t0)),
        nullptr,
        state,
        dyn
      );
    } else {
      const auto gid = al_tail(dyn);
      const auto uv = al_list("uv", gid);
      const auto lexp = al_list("g", "list", al_list(uv));
      const auto dyn1 = al_cons(al_head(dyn), (gid + int64_t{1}));
      const auto dyn1a = xa_gtyp_chk_arg_pairs(
        hn,
        al_list(al_nth(int64_t{0}, arg_vals)),
        al_list(lexp),
        state,
        dyn1
      );
      return xa_gtyp_vecref_neg_chk(
        hn,
        t0,
        nullptr,
        state,
        [&]() -> AlVal {
          if (al_truthy(xa_gtyp_getor_elem_any_p(t0, uv, al_head(dyn), al_head(dyn1a)))) {
            [[maybe_unused]] const auto _k = xa_gtyp_neg_kept_chk(
              hn,
              al_list(al_nth(int64_t{1}, arg_vals)),
              nullptr,
              state,
              al_head(dyn1a)
            );
            return al_cons(nullptr, dyn1a);
          } else {
            return xa_gtyp_chk_getor_def(hn, al_nth(int64_t{1}, arg_vals), uv, gid, state, dyn1a);
          }
        }()
      );
    }
  } else if (al_equal(hn, "try-parse-lisp") && al_equal(argc, int64_t{1})) {
    const auto dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list("str"), state, dyn);
    return al_cons("vec", dyn1);
  } else {
    return al_cons(nullptr, dyn);
  }
}

/// Tests whether an AST expression is a literal empty list (`nil`, `'()`, or `(list)`).
[[nodiscard]] AlVal xa_gtyp_lit_nil_p(auto e) {
  return (al_is_null(e) ||
    (al_is_pair(e) &&
      al_equal(al_head(e), al_sym("quote")) &&
      al_is_pair(al_tail(e)) &&
      al_is_null(al_nth(int64_t{1}, e))) ||
    (al_is_pair(e) && al_equal(al_head(e), al_sym("list")) && al_is_null(al_tail(e))));
}

/// Tests whether every member of a closed union is a pid (bare or typed), so `send` / `monitor` accept it.
[[nodiscard]] AlVal xa_gtyp_all_pid_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_equal(al_head(ms), "pid") ||
    (al_is_pair(al_head(ms)) &&
      al_equal(al_head(al_head(ms)), "g") &&
      al_equal(al_nth(int64_t{1}, al_head(ms)), "pid"))) {
    return xa_gtyp_all_pid_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Checks a sent message against the message type of every typed pid member of a union target.
[[nodiscard]] AlVal xa_gtyp_send_or_msg(auto ms, auto msg, auto state, auto dyn) {
  if (al_is_null(ms)) {
    return dyn;
  } else if (al_is_pair(al_head(ms)) &&
    al_equal(al_head(al_head(ms)), "g") &&
    al_equal(al_nth(int64_t{1}, al_head(ms)), "pid") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, al_head(ms))), int64_t{1})) {
    return xa_gtyp_send_or_msg(
      al_tail(ms),
      msg,
      state,
      xa_gtyp_chk_arg_pairs(
        "send",
        al_list(msg),
        al_list(al_head(al_nth(int64_t{2}, al_head(ms)))),
        state,
        dyn
      )
    );
  } else {
    return xa_gtyp_send_or_msg(al_tail(ms), msg, state, dyn);
  }
}

