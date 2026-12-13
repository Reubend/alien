// [Alien pure view (cpp) | 237 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_air_opt_licm_str_kind_p(auto facts);
[[nodiscard]] AlVal xa_air_opt_licm_var_p(auto opnd);
[[nodiscard]] AlVal xa_air_opt_licm_facts_of(auto vn, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_licm_cand_op(auto ins, auto dsts, auto dty, auto op, auto cx, auto sel, auto prefix_ok);
[[nodiscard]] AlVal xa_air_opt_licm_loop_info_dom(auto h, auto hm, auto preds_m, auto rn, auto rpo, auto idom, auto bm, auto blocks, auto blkidx, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_licm_args_use_p(auto args, auto vn);
[[nodiscard]] AlVal xa_air_opt_licm_drop_vl_late(auto insts, auto late, auto valtbl);
[[nodiscard]] AlVal xa_air_opt_licm_optional(auto kept, auto want, auto late);
[[nodiscard]] AlVal xa_air_opt_licm_optional_loop(auto ws, auto need, auto opt);
[[nodiscard]] AlVal xa_air_opt_licm_need_set(auto insts, auto need);
[[nodiscard]] AlVal xa_air_opt_licm_commit(auto pre, auto bids, auto dd, auto opt, auto bm, auto cx, auto gs);
[[nodiscard]] AlVal xa_air_opt_licm_vec_to_list(auto v, int64_t i, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_fns(auto fns, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_dedupe(auto kept, auto seen, auto subst, auto groups, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_dst_names(auto us, auto groups, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_name_set(auto names, auto m);
[[nodiscard]] AlVal xa_air_opt_licm_move_names(auto names, auto pre, auto dm);
[[nodiscard]] AlVal xa_air_opt_licm_merge_kept(auto us, auto groups, auto merged);
[[nodiscard]] AlVal xa_air_opt_licm_merge_dups(auto dups, auto dn, auto merged);
[[nodiscard]] AlVal xa_air_opt_licm_lv_add_uses(auto vs, auto msub, auto uses, auto defs);
[[nodiscard]] AlVal xa_air_opt_licm_lv_split(auto ss, auto body, auto in_p, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_lv_exits(auto es, auto bm, auto blocks, auto blkidx, auto body, auto msub, auto sums);
[[nodiscard]] AlVal xa_air_opt_licm_budget(auto us, auto groups, auto subst, auto opt, auto bids, auto bm, auto cx);
[[nodiscard]] AlVal xa_air_opt_licm_drop_opt(auto us, auto opt, auto dropped, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_budget_measure(auto us, auto groups, auto subst, auto opt, auto bids, auto bm, auto cx);
[[nodiscard]] AlVal xa_air_opt_licm_loop_reads(auto bids, auto bm, auto hs, auto msub, auto blocks, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_reads_insts(auto insts, int64_t i, int64_t n, auto hs, auto msub, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_merge_subst(auto subst, auto merged);
[[nodiscard]] AlVal xa_air_opt_licm_merge_subst_loop(auto ks, auto subst, auto m);
[[nodiscard]] AlVal xa_air_opt_licm_sink_alloc_op_p(auto opstr);
[[nodiscard]] AlVal xa_air_opt_licm_sink_pfact_ops(auto ps, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_sink_ptr_ok_p(auto c, auto um);
[[nodiscard]] AlVal xa_air_opt_licm_sink_entry_ok_p(auto blk, auto r);
[[nodiscard]] AlVal xa_air_opt_licm_sink_avoid_p(auto wl, int64_t d, int64_t b, auto seen, std::vector<AlVal> blocks, auto blkidx);
[[nodiscard]] AlVal xa_air_opt_licm_sink_ret_p(auto blk);
[[nodiscard]] AlVal xa_air_opt_licm_sink_leaders_loop(int64_t i, int64_t n, auto bm, int64_t ld, auto acc);
[[nodiscard]] int64_t xa_air_opt_licm_sink_pfx(std::vector<AlVal> insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_opt_licm_sink_push_tris(auto tris, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_sink_finish(auto fn, std::vector<AlVal> blocks, auto memo_p, int64_t nb, auto cands, auto um, auto pri, auto unsafe);
[[nodiscard]] AlVal xa_air_opt_licm_st_press_src();
[[nodiscard]] AlVal xa_air_opt_licm_st_chain(int64_t k, int64_t n, auto acc);
[[nodiscard]] AlVal xa_air_opt_licm_st_fdup_src();
[[nodiscard]] AlVal xa_air_opt_licm_st_at_p(auto m, auto fname, auto dn, auto bname);
[[nodiscard]] AlVal xa_air_ni_def_add_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto v, auto a, auto b);
[[nodiscard]] AlVal xa_air_ni_fast_store_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto idx, auto ak, auto found);
[[nodiscard]] AlVal xa_air_ni_ops_has_var_p(auto as, auto v);
[[nodiscard]] AlVal xa_air_ni_blk_pure_loop(std::vector<AlVal> insts, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_ni_vec_set_list(std::vector<AlVal> v, int64_t i, int64_t n, int64_t si, auto nv, auto acc);

/// Normalizes an AIR opcode (string or symbol) to its string spelling.
[[nodiscard]] AlVal xa_air_opt_licm_opstr(auto op) {
  if (al_is_str(op)) {
    return op;
  } else {
    return al_str(op);
  }
}

/// Linear string membership over a short constant list.
[[nodiscard]] AlVal xa_air_opt_licm_str_in_p(auto s, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xa_air_opt_licm_str_in_p(s, al_tail(xs));
  }
}

/// Total, effect-free, non-trapping opcodes whose speculative execution in a preheader is always safe.
[[nodiscard]] AlVal xa_air_opt_licm_pure_ops() {
  return sexp(
    "l.add",
    "l.sub",
    "l.mul",
    "l.and",
    "l.or",
    "l.xor",
    "l.shl",
    "l.shr",
    "l.sar",
    "l.neg",
    "l.not",
    "l.mulh",
    "l.umulh",
    "l.select",
    "l.zext",
    "l.sext",
    "l.trunc",
    "l.val.bits",
    "l.fix.word",
    "l.fadd",
    "l.fsub",
    "l.fmul",
    "l.fdiv",
    "l.fsqrt",
    "l.ffloor",
    "l.fceil",
    "l.ftrunc",
    "l.fma",
    "l.fmsub",
    "l.fmin",
    "l.fmax",
    "l.cvt.i64.f64",
    "l.cvt.f64.i64",
    "l.cvt.f32.f64",
    "l.cvt.f64.f32",
    "l.bitcast",
    "l.popcnt",
    "l.clz",
    "l.ctz",
    "l.bswap",
    "l.rotr32",
    "l.ptr.add",
    "l.ptr.from.i64",
    "l.i64.to.ptr",
    "l.ptr.to.i64",
    "l.sym.addr",
    "h.const"
  );
}

/// True when an AIR fact list proves a packed typed vector kind (whose +8 length word is immutable forever).
[[nodiscard]] AlVal xa_air_opt_licm_pvec_kind_p(auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "kind") &&
    al_is_pair(al_tail(al_head(facts)))) {
    const auto k = al_nth(int64_t{1}, al_head(facts));
    if (al_equal(k, "i64-vec") ||
      al_equal(k, "f64-vec") ||
      al_equal(k, "i32-vec") ||
      al_equal(k, "f32-vec") ||
      al_equal(k, "u8-vec")) {
      return true;
    } else {
      return xa_air_opt_licm_pvec_kind_p(al_tail(facts));
    }
  } else {
    return xa_air_opt_licm_pvec_kind_p(al_tail(facts));
  }
}

/// True when `l.tc.load` reads the immutable process-wide `sandbox` slot.
[[nodiscard]] AlVal xa_air_opt_licm_sandbox_tc_p(auto op, auto args) {
  return (al_equal(op, "l.tc.load") &&
    al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_eq(al_head(al_nth(int64_t{1}, args)), al_sym("imm-sym")) &&
    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{1}, args))), "sandbox"));
}

/// True when `l.load` reads an immutable length word: offset 3 (+8 untagged) of a `val` with proven packed-vector
/// kind, or offset 6 (+8 under the string tag) of a `val` with proven string kind.
[[nodiscard]] AlVal xa_air_opt_licm_vec_len_args_p(auto args, auto valtbl) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(args)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_tail(args))),
            [&]() -> AlVal {
              return al_and(
                al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("imm-type")),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(al_nth(int64_t{1}, al_nth(int64_t{0}, args))), "i64"),
                    [&]() -> AlVal {
                      return al_and(
                        xa_air_opt_licm_var_p(al_nth(int64_t{1}, args)),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(al_head(al_nth(int64_t{2}, args)), al_sym("imm-i")),
                            [&]() -> AlVal {
                              return al_and(
                                al_is_int(al_nth(int64_t{1}, al_nth(int64_t{2}, args))),
                                [&]() -> AlVal {
                                  return [&]() -> AlVal {
                                    const auto off = al_nth(int64_t{1}, al_nth(int64_t{2}, args));
                                    const auto facts = xa_air_opt_licm_facts_of(al_nth(int64_t{1}, al_nth(int64_t{1}, args)), valtbl);
                                    if (al_equal(off, int64_t{3})) {
                                      return xa_air_opt_licm_pvec_kind_p(facts);
                                    } else if (al_equal(off, int64_t{6})) {
                                      return xa_air_opt_licm_str_kind_p(facts);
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
              );
            }
          );
        }
      );
    }
  );
}

/// True when an AIR fact list proves a string (whose +8 length word never changes once the object is a string).
[[nodiscard]] AlVal xa_air_opt_licm_str_kind_p(auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "kind") &&
    al_is_pair(al_tail(al_head(facts))) &&
    al_equal(al_nth(int64_t{1}, al_head(facts)), "string")) {
    return true;
  } else {
    return xa_air_opt_licm_str_kind_p(al_tail(facts));
  }
}

/// Classifies an opcode as 'pure, 'div (traps only on a zero divisor), 'load (may fault), 'tc-load or nil.
[[nodiscard]] AlVal xa_air_opt_licm_op_class(auto op) {
  if (al_truthy(xa_air_opt_licm_str_in_p(op, xa_air_opt_licm_pure_ops()))) {
    return al_sym("pure");
  } else if (al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem")) {
    return al_sym("div");
  } else if (al_equal(op, "l.load") || al_equal(op, "l.load.imm")) {
    return al_sym("load");
  } else if (al_equal(op, "l.tc.load")) {
    return al_sym("tc-load");
  } else {
    return nullptr;
  }
}

/// Free re-tags that cost no machine work; like constants they move only to feed another hoisted instruction.
[[nodiscard]] AlVal xa_air_opt_licm_free_op_p(auto op) {
  return (al_equal(op, "h.const") || al_equal(op, "l.val.bits") || al_equal(op, "l.fix.word"));
}

/// True when an operand is an SSA variable reference.
[[nodiscard]] AlVal xa_air_opt_licm_var_p(auto opnd) {
  return (al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("var")));
}

/// True when an operand list holds no SSA variable reference (an all-immediate constant computation).
[[nodiscard]] AlVal xa_air_opt_licm_no_vars_p(auto args) {
  if (al_is_null(args)) {
    return true;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(args)))) {
    return nullptr;
  } else {
    return xa_air_opt_licm_no_vars_p(al_tail(args));
  }
}

/// Bit mask of an integer type narrower than 64 bits, 0 for `i64` (full width) and -1 for any other type.
[[nodiscard]] AlVal xa_air_opt_licm_width_mask(auto dty) {
  if (al_equal(dty, "i8")) {
    return int64_t{255};
  } else if (al_equal(dty, "i16")) {
    return int64_t{65535};
  } else if (al_equal(dty, "i32")) {
    return int64_t{4294967295LL};
  } else if (al_equal(dty, "i64")) {
    return int64_t{0};
  } else {
    return int64_t{-1};
  }
}

/// True when the divisor operand of a `dty` division is an integer immediate that stays non-zero after truncation
/// to the `dty` width (so `(i 256)` divides an `i8` by zero and is rejected). Non-integer types, float immediates
/// and narrow-type immediates outside +-2^32 are conservatively rejected.
[[nodiscard]] AlVal xa_air_opt_licm_nonzero_imm_p(auto opnd, auto dty) {
  const auto mask = xa_air_opt_licm_width_mask(dty);
  const auto n = al_if((al_is_pair(opnd) && al_eq(al_head(opnd), al_sym("imm-i")) && al_is_pair(al_tail(opnd))), [&]() { return al_nth(int64_t{1}, opnd); }, [&]() { return nullptr; });
  if ((!al_is_int(n)) || al_is_f64(n) || (mask == int64_t{-1})) {
    return nullptr;
  } else if (mask == int64_t{0}) {
    return (!(n == int64_t{0}));
  } else if ((n < int64_t{-4294967296LL}) || (n > int64_t{4294967296LL})) {
    return nullptr;
  } else {
    return (!((n & mask) == int64_t{0}));
  }
}

/// True when an item list (attributes, facts) contains a bare or keyed entry named `key`.
[[nodiscard]] AlVal xa_air_opt_licm_tag_p(auto items, auto key) {
  if (!al_is_pair(items)) {
    return nullptr;
  } else if (al_equal(al_str(al_if(al_is_pair(al_head(items)), [&]() { return al_head(al_head(items)); }, [&]() { return al_head(items); })), key)) {
    return true;
  } else {
    return xa_air_opt_licm_tag_p(al_tail(items), key);
  }
}

/// Fact list of an SSA value from the value table, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_facts_of(auto vn, auto valtbl) {
  const auto e = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, vn); });
  if (al_is_pair(e)) {
    return al_nth(int64_t{2}, e);
  } else {
    return nullptr;
  }
}

/// Type of an SSA value from the value table, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_type_of(auto vn, auto valtbl) {
  const auto e = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, vn); });
  if (al_is_pair(e)) {
    return al_nth(int64_t{1}, e);
  } else {
    return nullptr;
  }
}

/// True when every fact of `need` also appears in `have` (structural equality).
[[nodiscard]] AlVal xa_air_opt_licm_facts_sub_p(auto need, auto have) {
  if (al_is_null(need)) {
    return true;
  } else if (al_truthy(xa_air_opt_list_has_eq_p(have, al_head(need)))) {
    return xa_air_opt_licm_facts_sub_p(al_tail(need), have);
  } else {
    return nullptr;
  }
}

/// True when a fact list proves its value a non-pointer word (fixnum, or tag 0 / tag 7 immediate).
[[nodiscard]] AlVal xa_air_opt_licm_nonptr_facts_p(auto facts) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_equal(al_head(facts), "fix")) {
    return true;
  } else if (al_equal(al_head(facts), al_list("tag", int64_t{0}))) {
    return true;
  } else if (al_equal(al_head(facts), al_list("tag", int64_t{7}))) {
    return true;
  } else {
    return xa_air_opt_licm_nonptr_facts_p(al_tail(facts));
  }
}

/// Fresh name `base` + `sfx` + n (n >= 0) not present in valtbl or the `taken` map.
[[nodiscard]] AlVal xa_air_opt_licm_fresh(auto base, auto sfx, int64_t n, auto valtbl, auto taken) {
  const auto cand = al_cat(base, al_cat(sfx, al_str(n)));
  if (al_has(valtbl, cand) || al_has(taken, cand)) {
    return xa_air_opt_licm_fresh(base, sfx, al_fx_add(n, int64_t{1}), valtbl, taken);
  } else {
    return cand;
  }
}

/// Fresh block name `pfx` + n not present in the block-name index.
[[nodiscard]] AlVal xa_air_opt_licm_fresh_blk(auto pfx, int64_t n, auto blkidx) {
  const auto cand = al_cat(pfx, al_str(n));
  if (al_has(blkidx, cand)) {
    return xa_air_opt_licm_fresh_blk(pfx, al_fx_add(n, int64_t{1}), blkidx);
  } else {
    return cand;
  }
}

/// True when an instruction defines a word that is never a heap pointer: `l.fix.word`, or `h.const` of an integer
/// or nil immediate.
[[nodiscard]] AlVal xa_air_opt_licm_nonptr_def_p(auto op, auto args) {
  if (al_equal(op, "l.fix.word")) {
    return true;
  } else if (al_equal(op, "h.const")) {
    const auto a = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
    return (al_is_pair(a) &&
      (al_eq(al_head(a), al_sym("imm-i")) || al_eq(al_head(a), al_sym("imm-nil"))));
  } else {
    return nullptr;
  }
}

/// True when some id in a successor list is at or before block `b` (every CFG cycle has such an edge).
[[nodiscard]] AlVal xa_air_opt_licm_any_le_p(auto ss, int64_t b) {
  if (al_is_null(ss)) {
    return nullptr;
  } else if (al_head(ss) <= b) {
    return true;
  } else {
    return xa_air_opt_licm_any_le_p(al_tail(ss), b);
  }
}

/// Cheap necessary condition for a natural loop: some terminator edge retreats in block order.
[[nodiscard]] AlVal xa_air_opt_licm_has_retreat_p(auto blocks, int64_t b, int64_t nb, auto blkidx) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_any_le_p(
    xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, nullptr),
    b
  ))) {
    return true;
  } else {
    return xa_air_opt_licm_has_retreat_p(blocks, al_fx_add(b, int64_t{1}), nb, blkidx);
  }
}

/// Adds the backedges `b -> s` (s dominates b) of one block to the header -> latches map.
[[nodiscard]] AlVal xa_air_opt_licm_be_succs(auto ss, auto b, auto idom, auto hm) {
  if (al_is_null(ss)) {
    return hm;
  } else if (al_truthy(xa_air_v_dom_p(al_head(ss), b, idom))) {
    const auto h = al_head(ss);
    return xa_air_opt_licm_be_succs(al_tail(ss), b, idom, al_put(hm, h, al_cons(b, al_get(hm, h))));
  } else {
    return xa_air_opt_licm_be_succs(al_tail(ss), b, idom, hm);
  }
}

/// Collects the header -> latches map over all reachable blocks in RPO.
[[nodiscard]] AlVal xa_air_opt_licm_backedges(auto rpo, auto blocks, auto blkidx, auto idom, auto hm) {
  if (al_is_null(rpo)) {
    return hm;
  } else {
    const auto b = al_head(rpo);
    return xa_air_opt_licm_backedges(
      al_tail(rpo),
      blocks,
      blkidx,
      idom,
      xa_air_opt_licm_be_succs(
        xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, nullptr),
        b,
        idom,
        hm
      )
    );
  }
}

/// Loop headers in reverse RPO, so inner loops are processed before the loops that contain them.
[[nodiscard]] AlVal xa_air_opt_licm_headers(auto rpo, auto hm, auto acc) {
  if (al_is_null(rpo)) {
    return acc;
  } else if (al_has(hm, al_head(rpo))) {
    return xa_air_opt_licm_headers(al_tail(rpo), hm, al_cons(al_head(rpo), acc));
  } else {
    return xa_air_opt_licm_headers(al_tail(rpo), hm, acc);
  }
}

/// Pushes the reachable predecessors of a block onto a worklist.
[[nodiscard]] AlVal xa_air_opt_licm_push_preds(auto ps, auto rn, auto wl) {
  if (al_is_null(ps)) {
    return wl;
  } else if (al_has(rn, al_head(ps))) {
    return xa_air_opt_licm_push_preds(al_tail(ps), rn, al_cons(al_head(ps), wl));
  } else {
    return xa_air_opt_licm_push_preds(al_tail(ps), rn, wl);
  }
}

/// Grows a loop body backwards from its latches, stopping at blocks already in the body (the header first).
[[nodiscard]] AlVal xa_air_opt_licm_body_wl(auto wl, auto body, auto preds_m, auto rn) {
  if (al_is_null(wl)) {
    return body;
  } else if (al_has(body, al_head(wl))) {
    return xa_air_opt_licm_body_wl(al_tail(wl), body, preds_m, rn);
  } else {
    const auto b = al_head(wl);
    return xa_air_opt_licm_body_wl(
      xa_air_opt_licm_push_preds(al_get(preds_m, b), rn, al_tail(wl)),
      al_put(body, b, true),
      preds_m,
      rn
    );
  }
}

/// Body blocks in RPO order.
[[nodiscard]] AlVal xa_air_opt_licm_body_order(auto rpo, auto body, auto acc) {
  if (al_is_null(rpo)) {
    return al_reverse(acc);
  } else if (al_has(body, al_head(rpo))) {
    return xa_air_opt_licm_body_order(al_tail(rpo), body, al_cons(al_head(rpo), acc));
  } else {
    return xa_air_opt_licm_body_order(al_tail(rpo), body, acc);
  }
}

/// Predecessors of the header that lie outside the loop body (reachable or not).
[[nodiscard]] AlVal xa_air_opt_licm_outside_preds(auto ps, auto body, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else if (al_has(body, al_head(ps))) {
    return xa_air_opt_licm_outside_preds(al_tail(ps), body, acc);
  } else {
    return xa_air_opt_licm_outside_preds(al_tail(ps), body, al_cons(al_head(ps), acc));
  }
}

/// Folds one opcode into a loop summary `(sp mem bar call)`: safepoint/alloc, memory write/call/volatile, region
/// barrier, and any call (including the safepoint-free raw C calls, which still clobber every caller-saved register).
/// A three-element summary (the counted-loop pass's) reads its missing `call` slot as nil.
[[nodiscard]] AlVal xa_air_opt_licm_sum_op(auto op, auto sum) {
  const auto info = xa_air_op_info(op);
  const auto call = al_or(
    al_nth(int64_t{3}, sum),
    [&]() -> AlVal {
      return ((al_len(op) >= int64_t{4}) &&
        (al_at_c<0>(op) == int64_t{99}) &&
        (al_at_c<1>(op) == int64_t{97}) &&
        (al_at_c<2>(op) == int64_t{108}) &&
        (al_at_c<3>(op) == int64_t{108}));
    }
  );
  if (al_is_null(info)) {
    return al_list(al_nth(int64_t{0}, sum), al_nth(int64_t{1}, sum), true, call);
  } else {
    const auto eff = al_nth(int64_t{4}, info);
    const auto fl = al_nth(int64_t{5}, info);
    const auto sp = ((!((fl & int64_t{1}) == int64_t{0})) || (!((eff & int64_t{28}) == int64_t{0})));
    const auto mem = ((!((eff & int64_t{130}) == int64_t{0})) || (!((fl & int64_t{514}) == int64_t{0})));
    const auto bar = (!((fl & int64_t{480}) == int64_t{0}));
    return al_list(
      al_or(sp, [&]() -> AlVal { return al_nth(int64_t{0}, sum); }),
      al_or(mem, [&]() -> AlVal { return al_nth(int64_t{1}, sum); }),
      al_or(bar, [&]() -> AlVal { return al_nth(int64_t{2}, sum); }),
      call
    );
  }
}

/// Folds every instruction of one block into a loop summary (`rt_w1d_hash_seed` is an inline pure read).
[[nodiscard]] AlVal xa_air_opt_licm_sum_insts(auto insts, int64_t i, int64_t n, auto sum) {
  if (i >= n) {
    return sum;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    return xa_air_opt_licm_sum_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if (al_equal(op, "call.rt") &&
          al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_hash_seed")) {
          return sum;
        } else {
          return xa_air_opt_licm_sum_op(op, sum);
        }
      }()
    );
  }
}

/// Summary `(sp mem bar call hot-call)` of all loop body blocks; a terminator with effects counts as a barrier, and
/// `hot-call` marks a call outside the `cold` blocks (whose calls save the caller-saved registers around themselves).
[[nodiscard]] AlVal xa_air_opt_licm_summary(auto bids, auto bm, auto blocks, auto sum) {
  if (al_is_null(bids)) {
    return sum;
  } else {
    const auto b = al_head(bids);
    const auto insts = al_get(bm, b);
    const auto blk = al_vec_ref(blocks, b);
    const auto term = xa_air_blk_term(blk);
    const auto tinfo = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(term))); });
    const auto tbar = (al_is_null(tinfo) || (!(al_nth(int64_t{4}, tinfo) == int64_t{0})));
    const auto s1 = xa_air_opt_licm_sum_insts(
      insts,
      int64_t{0},
      al_len(insts),
      al_list(
        al_nth(int64_t{0}, sum),
        al_nth(int64_t{1}, sum),
        al_nth(int64_t{2}, sum),
        nullptr
      )
    );
    const auto hot = al_or(
      al_nth(int64_t{4}, sum),
      [&]() -> AlVal {
        return al_and(
          al_nth(int64_t{3}, s1),
          [&]() -> AlVal {
            return (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))));
          }
        );
      }
    );
    return xa_air_opt_licm_summary(
      al_tail(bids),
      bm,
      blocks,
      al_list(
        al_nth(int64_t{0}, s1),
        al_nth(int64_t{1}, s1),
        al_or(tbar, [&]() -> AlVal { return al_nth(int64_t{2}, s1); }),
        al_or(al_nth(int64_t{3}, sum), [&]() -> AlVal { return al_nth(int64_t{3}, s1); }),
        hot
      )
    );
  }
}

/// Edge-argument lists of every `blk-ref` / `sw-arm` operand of a terminator that targets block `hname`.
[[nodiscard]] AlVal xa_air_opt_licm_refs_to(auto args, auto hname, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    const auto r = [&]() -> AlVal {
      if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
        return a;
      } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("sw-arm"))) {
        return al_nth(int64_t{2}, a);
      } else {
        return nullptr;
      }
    }();
    if (al_is_pair(r) &&
      al_eq(al_head(r), al_sym("blk-ref")) &&
      al_equal(al_nth(int64_t{1}, r), hname)) {
      return xa_air_opt_licm_refs_to(al_tail(args), hname, al_cons(al_nth(int64_t{2}, r), acc));
    } else {
      return xa_air_opt_licm_refs_to(al_tail(args), hname, acc);
    }
  }
}

/// Edge-argument lists of every edge from the blocks `bids` into the header `hname`.
[[nodiscard]] AlVal xa_air_opt_licm_edge_args(auto bids, auto blocks, auto hname, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, al_head(bids)));
    return xa_air_opt_licm_edge_args(
      al_tail(bids),
      blocks,
      hname,
      al_if(al_is_null(term), [&]() { return acc; }, [&]() { return xa_air_opt_licm_refs_to(xa_air_term_args(term), hname, acc); })
    );
  }
}

/// True when argument `k` of every edge-argument list is exactly the variable `pname`.
[[nodiscard]] AlVal xa_air_opt_licm_all_pass_p(auto arg_lists, int64_t k, auto pname) {
  if (al_is_null(arg_lists)) {
    return true;
  } else if (al_equal(al_nth(k, al_head(arg_lists)), al_list(al_sym("var"), pname))) {
    return xa_air_opt_licm_all_pass_p(al_tail(arg_lists), k, pname);
  } else {
    return nullptr;
  }
}

/// True when argument `k` of every edge-argument list equals the operand `x`.
[[nodiscard]] AlVal xa_air_opt_licm_all_same_p(auto arg_lists, int64_t k, auto x) {
  if (al_is_null(arg_lists)) {
    return true;
  } else if (al_equal(al_nth(k, al_head(arg_lists)), x)) {
    return xa_air_opt_licm_all_same_p(al_tail(arg_lists), k, x);
  } else {
    return nullptr;
  }
}

/// Maps each header parameter that every latch passes back unchanged to its preheader value: the variable on every
/// preheader edge (same type, facts holding at `pre`), or the parameter itself for a new entry preheader.
[[nodiscard]] AlVal xa_air_opt_licm_inv_params(auto params, int64_t k, auto latch_args, auto pre_args, auto entry_p, auto pre, auto blocks, auto blkidx, auto preds_m, auto idom, auto valtbl, auto ps) {
  if (al_is_null(params)) {
    return ps;
  } else {
    const auto p = al_head(params);
    const auto pn = al_nth(int64_t{0}, p);
    const auto pass = xa_air_opt_licm_all_pass_p(latch_args, k, pn);
    const auto x = [&]() -> AlVal {
      if (!al_truthy(pass)) {
        return nullptr;
      } else if (al_truthy(entry_p)) {
        return al_list(al_sym("var"), pn);
      } else if (al_is_null(pre_args)) {
        return nullptr;
      } else {
        return al_nth(k, al_head(pre_args));
      }
    }();
    const auto ok = al_and(
      (!al_is_null(x)),
      [&]() -> AlVal {
        return al_or(
          entry_p,
          [&]() -> AlVal {
            return al_and(
              xa_air_opt_licm_var_p(x),
              [&]() -> AlVal {
                return al_and(
                  xa_air_opt_licm_all_same_p(pre_args, k, x),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, x), valtbl), al_nth(int64_t{1}, p)),
                      [&]() -> AlVal {
                        return xa_air_opt_licm_facts_at_pre_p(
                          al_nth(int64_t{2}, p),
                          al_nth(int64_t{1}, x),
                          pre,
                          blocks,
                          blkidx,
                          preds_m,
                          idom,
                          valtbl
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
    return xa_air_opt_licm_inv_params(
      al_tail(params),
      al_fx_add(k, int64_t{1}),
      latch_args,
      pre_args,
      entry_p,
      pre,
      blocks,
      blkidx,
      preds_m,
      idom,
      valtbl,
      al_if(al_truthy(ok), [&]() { return al_put(ps, pn, x); }, [&]() { return ps; })
    );
  }
}

/// Loop context: (vec body hoist-overrides param-subst valtbl blocks sp mem jump-p merged blkidx call hot-call), where
/// `merged` maps every hoisted duplicate merged so far (section 6b) to the operand of the copy that replaced it, `call`
/// marks a loop with any call and `hot-call` one with a call outside its `cold` blocks.
/// Loop context with optional immutable-string in-bounds context `cstr-cx` (`(cons ib-m slen-m)`).
[[nodiscard]] AlVal xa_air_opt_licm_mk_cx_ex(auto body, auto ovr, auto ps, auto valtbl, auto blocks, auto sp, auto mem, auto jump_p, auto merged, auto blkidx, auto call, auto hot_call, auto cstr_cx) {
  return std::vector<AlVal>{
    body,
    ovr,
    ps,
    valtbl,
    blocks,
    sp,
    mem,
    jump_p,
    merged,
    blkidx,
    call,
    hot_call,
    cstr_cx,
  };
}

[[nodiscard]] AlVal xa_air_opt_licm_mk_cx(auto body, auto ovr, auto ps, auto valtbl, auto blocks, auto sp, auto mem, auto jump_p, auto merged, auto blkidx, auto call, auto hot_call) {
  return std::vector<AlVal>{
    body,
    ovr,
    ps,
    valtbl,
    blocks,
    sp,
    mem,
    jump_p,
    merged,
    blkidx,
    call,
    hot_call,
    nullptr,
  };
}

/// Name `vn` resolved through the merged-duplicate map (at most 64 hops, as xa-air-opt-subst-resolve).
[[nodiscard]] AlVal xa_air_opt_licm_resolve(auto vn, auto merged, int64_t k) {
  if ((k >= int64_t{64}) || (!(al_has(merged, vn)))) {
    return vn;
  } else {
    return xa_air_opt_licm_resolve(
      al_nth(int64_t{1}, al_get(merged, vn)),
      merged,
      al_fx_add(k, int64_t{1})
    );
  }
}

/// True when a block parameter list declares `vn`.
[[nodiscard]] AlVal xa_air_opt_licm_param_has_p(auto params, auto vn) {
  if (al_is_null(params)) {
    return nullptr;
  } else if (al_equal(al_nth(int64_t{0}, al_head(params)), vn)) {
    return true;
  } else {
    return xa_air_opt_licm_param_has_p(al_tail(params), vn);
  }
}

/// Validated definition site `(blk inst-or-nil)` of `vn`: the value-table coordinates, accepted only when the
/// parameter list or instruction found there in the original blocks really defines `vn`; nil otherwise.
[[nodiscard]] AlVal xa_air_opt_licm_site(auto vn, auto valtbl, auto blocks) {
  const auto e = al_if(al_is_null(valtbl), [&]() { return nullptr; }, [&]() { return al_get(valtbl, vn); });
  if (!(al_is_pair(e) &&
    al_is_int(al_nth(int64_t{3}, e)) &&
    al_is_int(al_nth(int64_t{4}, e)) &&
    (al_nth(int64_t{3}, e) >= int64_t{0}) &&
    (al_nth(int64_t{3}, e) < al_len(blocks)))) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, al_nth(int64_t{3}, e));
    const auto i = al_nth(int64_t{4}, e);
    if (i < int64_t{0}) {
      if (al_truthy(xa_air_opt_licm_param_has_p(xa_air_blk_params(blk), vn))) {
        return al_list(al_nth(int64_t{3}, e), nullptr);
      } else {
        return nullptr;
      }
    } else if (i >= al_len(xa_air_blk_insts(blk))) {
      return nullptr;
    } else {
      const auto ins = al_vec_ref(xa_air_blk_insts(blk), i);
      if (al_truthy(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(ins), vn))) {
        return al_list(al_nth(int64_t{3}, e), ins);
      } else {
        return nullptr;
      }
    }
  }
}

/// Defining block of `vn`: the preheader it was hoisted into, else its validated site, else nil (loop variant).
[[nodiscard]] AlVal xa_air_opt_licm_dblk(auto vn, auto cx) {
  if (al_has(al_at_c<1>(cx), vn)) {
    return al_get(al_at_c<1>(cx), vn);
  } else {
    const auto site = xa_air_opt_licm_site(vn, al_at_c<3>(cx), al_at_c<4>(cx));
    if (al_is_null(site)) {
      return nullptr;
    } else {
      return al_nth(int64_t{0}, site);
    }
  }
}

/// True when `vn` is defined outside the loop body.
[[nodiscard]] AlVal xa_air_opt_licm_outside_p(auto vn, auto cx) {
  const auto db = xa_air_opt_licm_dblk(vn, cx);
  return (al_is_int(db) && (!(al_has(al_at_c<0>(cx), db))));
}

/// True when the instruction defining `vn` yields a non-pointer word (see xa-air-opt-licm-nonptr-def-p).
[[nodiscard]] AlVal xa_air_opt_licm_nonptr_vn_p(auto vn, auto cx) {
  const auto site = xa_air_opt_licm_site(vn, al_at_c<3>(cx), al_at_c<4>(cx));
  const auto ins = al_if(al_is_null(site), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{1}, site); });
  return al_and(
    (!al_is_null(ins)),
    [&]() -> AlVal {
      return xa_air_opt_licm_nonptr_def_p(
        xa_air_opt_licm_opstr(xa_air_inst_op(ins)),
        xa_air_inst_args(ins)
      );
    }
  );
}

/// Rewrites one operand through the merged-duplicate and invariant-parameter maps, or returns 'no when it is not
/// loop invariant.
[[nodiscard]] AlVal xa_air_opt_licm_map_opnd(auto a, auto cx, auto sel) {
  if (!al_truthy(xa_air_opt_licm_var_p(a))) {
    return a;
  } else {
    const auto vn0 = al_nth(int64_t{1}, a);
    const auto merged = al_at_c<8>(cx);
    const auto vn = al_if((al_len(merged) == int64_t{0}), [&]() { return vn0; }, [&]() { return xa_air_opt_licm_resolve(vn0, merged, int64_t{0}); });
    const auto a1 = al_if(al_eq(vn, vn0), [&]() { return a; }, [&]() { return al_list(al_sym("var"), vn); });
    const auto ps = al_at_c<2>(cx);
    if (al_has(ps, vn)) {
      return al_get(ps, vn);
    } else if (al_has(sel, vn)) {
      return a1;
    } else if (al_truthy(xa_air_opt_licm_outside_p(vn, cx))) {
      return a1;
    } else {
      return al_sym("no");
    }
  }
}

/// Rewrites an operand list for the preheader, or returns 'no when any operand varies inside the loop.
[[nodiscard]] AlVal xa_air_opt_licm_map_args(auto args, auto cx, auto sel, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto m = xa_air_opt_licm_map_opnd(al_head(args), cx, sel);
    if (al_eq(m, al_sym("no"))) {
      return al_sym("no");
    } else {
      return xa_air_opt_licm_map_args(al_tail(args), cx, sel, al_cons(m, acc));
    }
  }
}

/// True when every `len-of` fact names a value available in the preheader.
[[nodiscard]] AlVal xa_air_opt_licm_facts_ok_p(auto facts, auto cx, auto sel) {
  if (al_is_null(facts)) {
    return true;
  } else if (al_is_pair(al_head(facts)) && al_equal(al_head(al_head(facts)), "len-of")) {
    const auto vn = al_nth(int64_t{1}, al_head(facts));
    if (al_has(sel, vn) ||
      (al_truthy(xa_air_opt_licm_outside_p(vn, cx)) && (!(al_has(al_at_c<2>(cx), vn))))) {
      return xa_air_opt_licm_facts_ok_p(al_tail(facts), cx, sel);
    } else {
      return nullptr;
    }
  } else {
    return xa_air_opt_licm_facts_ok_p(al_tail(facts), cx, sel);
  }
}

/// True when an operand of type `val` is a proven non-pointer, so its raw bits survive a moving GC.
[[nodiscard]] AlVal xa_air_opt_licm_stable_p(auto orig, auto mapped, auto cx) {
  const auto valtbl = al_at_c<3>(cx);
  return al_or(
    (!al_truthy(xa_air_opt_licm_var_p(mapped))),
    [&]() -> AlVal {
      return al_or(
        (!(al_equal(xa_air_opt_licm_type_of(al_nth(int64_t{1}, mapped), valtbl), "val"))),
        [&]() -> AlVal {
          return al_or(
            xa_air_opt_licm_nonptr_vn_p(al_nth(int64_t{1}, mapped), cx),
            [&]() -> AlVal {
              return al_or(
                xa_air_opt_licm_nonptr_vn_p(al_nth(int64_t{1}, orig), cx),
                [&]() -> AlVal {
                  return al_or(
                    xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(al_nth(int64_t{1}, orig), valtbl)),
                    [&]() -> AlVal {
                      return xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(al_nth(int64_t{1}, mapped), valtbl));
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

/// True when every original/mapped operand pair is GC-stable (see xa-air-opt-licm-stable-p).
[[nodiscard]] AlVal xa_air_opt_licm_all_stable_p(auto origs, auto mapped, auto cx) {
  if (al_is_null(origs)) {
    return true;
  } else if (al_truthy(xa_air_opt_licm_stable_p(al_head(origs), al_head(mapped), cx))) {
    return xa_air_opt_licm_all_stable_p(al_tail(origs), al_tail(mapped), cx);
  } else {
    return nullptr;
  }
}

/// True when the opcode class and loop summary allow executing the instruction once in the preheader.
[[nodiscard]] AlVal xa_air_opt_licm_class_ok_p(auto cls, auto args, auto dty, auto cx, auto prefix_ok) {
  if (al_eq(cls, al_sym("pure"))) {
    return true;
  } else if (al_eq(cls, al_sym("div"))) {
    return al_and(
      al_is_pair(args),
      [&]() -> AlVal {
        return al_and(
          al_is_pair(al_tail(args)),
          [&]() -> AlVal {
            return xa_air_opt_licm_nonzero_imm_p(al_nth(int64_t{1}, args), dty);
          }
        );
      }
    );
  } else if (al_eq(cls, al_sym("load"))) {
    return al_and(
      prefix_ok,
      [&]() -> AlVal {
        return al_and(
          al_at_c<7>(cx),
          [&]() -> AlVal {
            return ((!al_truthy(al_at_c<5>(cx))) && (!al_truthy(al_at_c<6>(cx))));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// The preheader copy of a loop-invariant instruction (operands rewritten through invariant parameters), or nil.
/// The cheap destination test runs before the opcode classification.
[[nodiscard]] AlVal xa_air_opt_licm_cand(auto ins, auto cx, auto sel, auto prefix_ok) {
  const auto dsts = xa_air_inst_dsts(ins);
  const auto d0 = al_if((al_is_pair(dsts) && al_is_null(al_tail(dsts))), [&]() { return al_head(dsts); }, [&]() { return nullptr; });
  const auto dty = al_if(al_is_pair(d0), [&]() { return al_nth(int64_t{1}, d0); }, [&]() { return nullptr; });
  if ((!al_is_str(dty)) ||
    al_equal(dty, "b1") ||
    (al_equal(dty, "ptr") && al_truthy(al_at_c<5>(cx)))) {
    return nullptr;
  } else {
    return xa_air_opt_licm_cand_op(
      ins,
      dsts,
      dty,
      xa_air_opt_licm_opstr(xa_air_inst_op(ins)),
      cx,
      sel,
      prefix_ok
    );
  }
}

/// Second half of xa-air-opt-licm-cand for a single-result, non-`b1` instruction with opcode string `op`.
/// Also hoists `(l.tc.load i64 sandbox)` when the loop has no non-nogc calls (so sandbox mode cannot toggle),
/// and immutable length words (xa-air-opt-licm-vec-len-args-p) of invariant packed vectors and strings: from the
/// header's load prefix, or from any block of a loop without calls outside its cold blocks (across a hot call the
/// moved length would only trade the load from the object for a reload of its spill slot).
[[nodiscard]] AlVal xa_air_opt_licm_cand_op(auto ins, auto dsts, auto dty, auto op, auto cx, auto sel, auto prefix_ok) {
  const auto cls = xa_air_opt_licm_op_class(op);
  const auto args = xa_air_inst_args(ins);
  const auto hs_p = (al_equal(op, "call.rt") &&
    al_equal(dty, "i64") &&
    (xa_list_len(args) == int64_t{1}) &&
    al_equal(xa_air_v_callee_name(args), "rt_w1d_hash_seed"));
  const auto sb_p = al_and(
    (!al_truthy(al_at_c<5>(cx))),
    [&]() -> AlVal {
      return al_and(
        al_eq(cls, al_sym("tc-load")),
        [&]() -> AlVal {
          return xa_air_opt_licm_sandbox_tc_p(op, args);
        }
      );
    }
  );
  const auto vl_p = al_and(
    al_equal(op, "l.load"),
    [&]() -> AlVal {
      return al_and(
        al_equal(dty, "i64"),
        [&]() -> AlVal {
          return al_and(
            xa_air_opt_licm_vec_len_args_p(args, al_at_c<3>(cx)),
            [&]() -> AlVal {
              return ((!al_truthy(al_at_c<11>(cx))) ||
                ((xa_list_len(args) == int64_t{3}) &&
                  al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, args)), al_sym("imm-i")) &&
                  al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, args)), int64_t{6})));
            }
          );
        }
      );
    }
  );
  const auto clx_p = al_and(
    al_equal(op, "l.loadx"),
    [&]() -> AlVal {
      return al_and(
        al_equal(dty, "i8"),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_inst_attrs(ins), "volatile")))),
            [&]() -> AlVal {
              return xa_air_opt_licm_cstr_loadx_ok_p(args, cx);
            }
          );
        }
      );
    }
  );
  if ((al_is_null(cls) && (!al_truthy(hs_p)) && (!al_truthy(clx_p))) ||
    ((!al_truthy(hs_p)) &&
      (!al_truthy(sb_p)) &&
      (!al_truthy(vl_p)) &&
      (!al_truthy(clx_p)) &&
      (!(al_truthy(xa_air_opt_licm_class_ok_p(cls, args, dty, cx, prefix_ok))))) ||
    (!(al_truthy(xa_air_opt_licm_facts_ok_p(xa_air_inst_facts(ins), cx, sel))))) {
    return nullptr;
  } else {
    const auto nargs = xa_air_opt_licm_map_args(args, cx, sel, nullptr);
    if (al_eq(nargs, al_sym("no"))) {
      return nullptr;
    } else if (al_truthy(vl_p) &&
      (!(al_truthy(xa_air_opt_licm_vec_len_args_p(nargs, al_at_c<3>(cx))))) &&
      (!(al_has(al_at_c<2>(cx), al_nth(int64_t{1}, al_nth(int64_t{1}, args)))))) {
      return nullptr;
    } else if ((!al_truthy(hs_p)) &&
      (!al_truthy(sb_p)) &&
      (!al_truthy(vl_p)) &&
      (!al_truthy(clx_p)) &&
      al_truthy(al_at_c<5>(cx)) &&
      (!(al_equal(dty, "val"))) &&
      (!(al_truthy(xa_air_opt_licm_all_stable_p(args, nargs, cx))))) {
      return nullptr;
    } else {
      return xa_air_mk_inst(
        dsts,
        xa_air_inst_op(ins),
        nargs,
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
      );
    }
  }
}

/// True when an instruction cannot fault or have effects, so a later header load may still be hoisted past it.
[[nodiscard]] AlVal xa_air_opt_licm_prefix_safe_p(auto ins) {
  const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
  const auto info = xa_air_op_info(op);
  return ((!al_is_null(info)) &&
    (al_nth(int64_t{4}, info) == int64_t{0}) &&
    (!(al_eq(xa_air_opt_licm_op_class(op), al_sym("load")))));
}

/// Walks one body block's instructions, collecting preheader copies of invariant instructions in order.
/// State `st` is (list sel-rev sel-set want-set late-set); `skip-p` marks a cold block (only constant computations
/// considered). `want-set` collects the `f64` constants that move on their own (xa-air-opt-licm-fconst-p) out of a
/// non-cold block of a loop without calls or safepoints, `late-set` the length loads moved from outside the header's
/// load prefix; both kinds are optional under the register budget (xa-air-opt-licm-budget).
[[nodiscard]] AlVal xa_air_opt_licm_sel_insts(auto insts, int64_t i, int64_t n, auto cx, auto st, auto prefix_ok, auto skip_p) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto const_p = xa_air_opt_licm_no_vars_p(xa_air_inst_args(ins));
    const auto c = al_if((al_truthy(skip_p) && (!al_truthy(const_p))), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_cand(ins, cx, al_nth(int64_t{1}, st), prefix_ok); });
    const auto dn = al_if(al_is_null(c), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins))); });
    const auto want = xa_air_opt_licm_want_p(c, skip_p, cx);
    const auto late = ((!al_is_null(c)) &&
      (!al_truthy(prefix_ok)) &&
      al_eq(xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(c))), al_sym("load")));
    const auto st1 = [&]() -> AlVal {
      if (al_is_null(c)) {
        return st;
      } else {
        return al_list(
          al_cons(c, al_nth(int64_t{0}, st)),
          al_put(al_nth(int64_t{1}, st), dn, true),
          al_if(al_truthy(want), [&]() { return al_put(al_nth(int64_t{2}, st), dn, true); }, [&]() { return al_nth(int64_t{2}, st); }),
          al_if(al_truthy(late), [&]() { return al_put(al_nth(int64_t{3}, st), dn, true); }, [&]() { return al_nth(int64_t{3}, st); })
        );
      }
    }();
    const auto pok = al_and(
      prefix_ok,
      [&]() -> AlVal {
        return al_or((!al_is_null(c)), [&]() -> AlVal { return xa_air_opt_licm_prefix_safe_p(ins); });
      }
    );
    return xa_air_opt_licm_sel_insts(insts, al_fx_add(i, int64_t{1}), n, cx, st1, pok, skip_p);
  }
}

/// True for an `f64` constant materialization `(l.bitcast (type f64) (i bits))`: a two-instruction immediate load on
/// x86-64 (`movabs` + `movq`) that a loop repeats on every iteration unless it moves to the preheader.
[[nodiscard]] AlVal xa_air_opt_licm_fconst_p(auto ins) {
  const auto dsts = xa_air_inst_dsts(ins);
  return al_and(
    al_is_pair(dsts),
    [&]() -> AlVal {
      return al_and(
        al_equal(al_nth(int64_t{1}, al_head(dsts)), "f64"),
        [&]() -> AlVal {
          return al_and(
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.bitcast"),
            [&]() -> AlVal {
              return xa_air_opt_licm_no_vars_p(xa_air_inst_args(ins));
            }
          );
        }
      );
    }
  );
}

/// Walks the loop body in RPO; only the header starts with an open load prefix.
[[nodiscard]] AlVal xa_air_opt_licm_sel_blks(auto bids, auto hdr, auto bm, auto blocks, auto cx, auto st) {
  if (al_is_null(bids)) {
    return st;
  } else {
    const auto b = al_head(bids);
    const auto insts = al_get(bm, b);
    const auto cold = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold");
    return xa_air_opt_licm_sel_blks(
      al_tail(bids),
      hdr,
      bm,
      blocks,
      cx,
      xa_air_opt_licm_sel_insts(insts, int64_t{0}, al_len(insts), cx, st, (b == hdr), cold)
    );
  }
}

/// Adds the variable operands of an instruction to a name set.
[[nodiscard]] AlVal xa_air_opt_licm_add_uses(auto args, auto need) {
  if (al_is_null(args)) {
    return need;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(args)))) {
    return xa_air_opt_licm_add_uses(
      al_tail(args),
      al_put(need, al_nth(int64_t{1}, al_head(args)), true)
    );
  } else {
    return xa_air_opt_licm_add_uses(al_tail(args), need);
  }
}

/// Adds the variables named by `len-of` facts to a name set (a hoisted fact must keep its referent dominating it).
[[nodiscard]] AlVal xa_air_opt_licm_add_fact_uses(auto facts, auto need) {
  if (al_is_null(facts)) {
    return need;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "len-of") &&
    al_is_pair(al_tail(al_head(facts)))) {
    return xa_air_opt_licm_add_fact_uses(
      al_tail(facts),
      al_put(need, al_nth(int64_t{1}, al_head(facts)), true)
    );
  } else {
    return xa_air_opt_licm_add_fact_uses(al_tail(facts), need);
  }
}

/// Cost filter over the selection in reverse order (users before defs): constants and free re-tags stay only when a
/// kept instruction uses them as an operand or `len-of` fact, or when they are wanted on their own (`want`, see
/// xa-air-opt-licm-sel-insts). Loads are never free, since dropping one would let a later kept load move ahead of it.
/// Returns the kept instructions in original order.
[[nodiscard]] AlVal xa_air_opt_licm_keep(auto sel_rev, auto need, auto acc, auto want) {
  if (al_is_null(sel_rev)) {
    return acc;
  } else {
    const auto ins = al_head(sel_rev);
    const auto args = xa_air_inst_args(ins);
    const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins)));
    const auto free = al_and(
      (!(al_eq(xa_air_opt_licm_op_class(op), al_sym("load")))),
      [&]() -> AlVal {
        return al_and(
          (!(al_eq(xa_air_opt_licm_op_class(op), al_sym("tc-load")))),
          [&]() -> AlVal {
            return al_and(
              al_or(
                xa_air_opt_licm_no_vars_p(args),
                [&]() -> AlVal {
                  return xa_air_opt_licm_free_op_p(op);
                }
              ),
              [&]() -> AlVal {
                return (!(al_has(want, dn)));
              }
            );
          }
        );
      }
    );
    if (al_truthy(free) && (!(al_has(need, dn)))) {
      return xa_air_opt_licm_keep(al_tail(sel_rev), need, acc, want);
    } else {
      return xa_air_opt_licm_keep(
        al_tail(sel_rev),
        xa_air_opt_licm_add_fact_uses(
          xa_air_inst_facts(ins),
          xa_air_opt_licm_add_uses(args, need)
        ),
        al_cons(ins, acc),
        want
      );
    }
  }
}

/// Copies the instructions of a block whose single destination is not in the hoisted set.
[[nodiscard]] AlVal xa_air_opt_licm_drop_insts(auto insts, int64_t i, int64_t n, auto hs, auto acc, auto changed) {
  if (i >= n) {
    if (al_truthy(changed)) {
      return xa_air_list_to_vec(al_reverse(acc));
    } else {
      return insts;
    }
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto hit = (al_is_pair(dsts) &&
      al_is_null(al_tail(dsts)) &&
      al_has(hs, al_nth(int64_t{0}, al_head(dsts))));
    return xa_air_opt_licm_drop_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      hs,
      al_if(al_truthy(hit), [&]() { return acc; }, [&]() { return al_cons(ins, acc); }),
      al_or(changed, [&]() -> AlVal { return hit; })
    );
  }
}

/// Removes hoisted instructions from every body block in the block -> instructions map.
[[nodiscard]] AlVal xa_air_opt_licm_drop_blks(auto bids, auto bm, auto hs) {
  if (al_is_null(bids)) {
    return bm;
  } else {
    const auto insts = al_get(bm, al_head(bids));
    return xa_air_opt_licm_drop_blks(
      al_tail(bids),
      al_put(bm, al_head(bids), xa_air_opt_licm_drop_insts(insts, int64_t{0}, al_len(insts), hs, nullptr, nullptr)),
      hs
    );
  }
}

/// Appends a list to the elements of a vector, returning a new vector.
[[nodiscard]] AlVal xa_air_opt_licm_vec_append(auto v, int64_t i, int64_t n, auto tail, auto acc) {
  if (i >= n) {
    return xa_air_list_to_vec(xa_rev_prepend(acc, tail));
  } else {
    return xa_air_opt_licm_vec_append(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      tail,
      al_cons(al_vec_ref(v, i), acc)
    );
  }
}

/// Loop analysis for header `h` (9-arg wrapper without dominator-guard fact recovery).
[[nodiscard]] AlVal xa_air_opt_licm_loop_info(auto h, auto hm, auto preds_m, auto rn, auto rpo, auto bm, auto blocks, auto blkidx, auto valtbl) {
  return xa_air_opt_licm_loop_info_dom(
    h,
    hm,
    preds_m,
    rn,
    rpo,
    nullptr,
    bm,
    blocks,
    blkidx,
    valtbl
  );
}

/// Loop analysis for header `h` with dominator tree `idom`: `(body bids pre ps sp mem call hot-call)`.
[[nodiscard]] AlVal xa_air_opt_licm_loop_info_dom(auto h, auto hm, auto preds_m, auto rn, auto rpo, auto idom, auto bm, auto blocks, auto blkidx, auto valtbl) {
  const auto body = xa_air_opt_licm_body_wl(al_get(hm, h), al_put(AlMap{}, h, true), preds_m, rn);
  const auto bids = xa_air_opt_licm_body_order(rpo, body, nullptr);
  const auto outs = xa_air_opt_licm_outside_preds(al_get(preds_m, h), body, nullptr);
  const auto entry_p = (h == int64_t{0});
  const auto pre = [&]() -> AlVal {
    if (al_truthy(entry_p)) {
      if (al_is_null(outs)) {
        return al_sym("entry");
      } else {
        return nullptr;
      }
    } else if (al_is_pair(outs) && al_is_null(al_tail(outs))) {
      return al_head(outs);
    } else {
      return nullptr;
    }
  }();
  const auto sum = xa_air_opt_licm_summary(
    bids,
    bm,
    blocks,
    al_list(nullptr, nullptr, nullptr, nullptr, nullptr)
  );
  const auto hblk = al_vec_ref(blocks, h);
  const auto hname = xa_air_blk_name(hblk);
  const auto latch_args = xa_air_opt_licm_edge_args(al_get(hm, h), blocks, hname, nullptr);
  const auto pre_args = al_if(al_is_int(pre), [&]() { return xa_air_opt_licm_edge_args(al_list(pre), blocks, hname, nullptr); }, [&]() { return nullptr; });
  const auto ps = [&]() -> AlVal {
    if (al_is_null(pre) || al_truthy(al_nth(int64_t{2}, sum))) {
      return AlMap{};
    } else {
      return xa_air_opt_licm_inv_params(
        xa_air_blk_params(hblk),
        int64_t{0},
        latch_args,
        pre_args,
        entry_p,
        pre,
        blocks,
        blkidx,
        preds_m,
        idom,
        valtbl,
        AlMap{}
      );
    }
  }();
  return al_list(
    body,
    bids,
    al_if(al_truthy(al_nth(int64_t{2}, sum)), [&]() { return nullptr; }, [&]() { return pre; }),
    ps,
    al_nth(int64_t{0}, sum),
    al_nth(int64_t{1}, sum),
    al_nth(int64_t{3}, sum),
    al_nth(int64_t{4}, sum)
  );
}

/// True when the preheader's terminator is an unconditional `jump` (so its only successor is the header).
[[nodiscard]] AlVal xa_air_opt_licm_pre_jump_p(auto pre, auto blocks) {
  if (al_eq(pre, al_sym("entry"))) {
    return true;
  } else {
    const auto term = xa_air_blk_term(al_vec_ref(blocks, pre));
    return ((!al_is_null(term)) && al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump"));
  }
}

/// True when any instruction in list `xs` references SSA var `vn`.
// local
[[nodiscard]] AlVal xa_air_opt_licm_list_uses_p(auto xs, auto vn) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_args_use_p(xa_air_inst_args(al_head(xs)), vn))) {
    return true;
  } else {
    return xa_air_opt_licm_list_uses_p(al_tail(xs), vn);
  }
}

/// True when operand list `args` mentions SSA var `vn`.
// local
[[nodiscard]] AlVal xa_air_opt_licm_args_use_p(auto args, auto vn) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(args))) &&
    al_equal(al_nth(int64_t{1}, al_head(args)), vn)) {
    return true;
  } else {
    return xa_air_opt_licm_args_use_p(al_tail(args), vn);
  }
}

/// Appends `kept` to preheader vector `pv`, placing it before a final `b1` compare that feeds `blk`'s `br` so
/// backend `cmp + br` fusion is never split by hoisted instructions.
// local
[[nodiscard]] AlVal xa_air_opt_licm_append_pre(auto pv, auto blk, auto kept) {
  const auto n = al_len(pv);
  const auto tm = xa_air_blk_term(blk);
  const auto br_var = [&]() -> AlVal {
    if ((n > int64_t{0}) &&
      (!al_is_null(tm)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") &&
      al_is_pair(xa_air_term_args(tm)) &&
      al_truthy(xa_air_opt_licm_var_p(al_head(xa_air_term_args(tm))))) {
      return al_nth(int64_t{1}, al_head(xa_air_term_args(tm)));
    } else {
      return nullptr;
    }
  }();
  const auto last = al_if(al_is_null(br_var), [&]() { return nullptr; }, [&]() { return al_vec_ref(pv, al_fx_sub(n, int64_t{1})); });
  const auto ldsts = al_if(al_is_null(last), [&]() { return nullptr; }, [&]() { return xa_air_inst_dsts(last); });
  const auto keep_last = ((!al_is_null(br_var)) &&
    al_is_pair(ldsts) &&
    al_is_null(al_tail(ldsts)) &&
    al_equal(al_nth(int64_t{0}, al_head(ldsts)), br_var) &&
    al_equal(al_str(al_nth(int64_t{1}, al_head(ldsts))), "b1") &&
    (!(al_truthy(xa_air_opt_licm_list_uses_p(kept, br_var)))));
  if (al_truthy(keep_last)) {
    return xa_air_opt_licm_vec_append(
      pv,
      int64_t{0},
      al_fx_sub(n, int64_t{1}),
      xa_append_fast(kept, al_list(last)),
      nullptr
    );
  } else {
    return xa_air_opt_licm_vec_append(pv, int64_t{0}, n, kept, nullptr);
  }
}

/// Processes one loop. State `gs` is (vec bm overrides entry-hoisted count merged); returns the updated state.
[[nodiscard]] AlVal xa_air_opt_licm_one(auto h, auto hm, auto preds_m, auto rn, auto rpo, auto idom, auto blocks, auto blkidx, auto valtbl, auto gs) {
  const auto bm = al_at_c<0>(gs);
  const auto dm = al_at_c<1>(gs);
  const auto li = xa_air_opt_licm_loop_info_dom(h, hm, preds_m, rn, rpo, idom, bm, blocks, blkidx, valtbl);
  const auto pre = al_nth(int64_t{2}, li);
  if (al_is_null(pre)) {
    return gs;
  } else {
    const auto cstr_cx = xa_air_opt_licm_cstr_ctx(pre, al_nth(int64_t{1}, li), preds_m, blocks, bm);
    const auto cx = xa_air_opt_licm_mk_cx_ex(
      al_nth(int64_t{0}, li),
      dm,
      al_nth(int64_t{3}, li),
      valtbl,
      blocks,
      al_nth(int64_t{4}, li),
      al_nth(int64_t{5}, li),
      xa_air_opt_licm_pre_jump_p(pre, blocks),
      al_at_c<4>(gs),
      blkidx,
      al_nth(int64_t{6}, li),
      al_nth(int64_t{7}, li),
      cstr_cx
    );
    const auto st = xa_air_opt_licm_sel_blks(
      al_nth(int64_t{1}, li),
      h,
      bm,
      blocks,
      cx,
      al_list(nullptr, AlMap{}, AlMap{}, AlMap{})
    );
    const auto kept = xa_air_opt_licm_keep(al_nth(int64_t{0}, st), AlMap{}, nullptr, al_nth(int64_t{2}, st));
    if (al_is_null(kept)) {
      return gs;
    } else {
      const auto dd = xa_air_opt_licm_dedupe(kept, AlMap{}, AlMap{}, AlMap{}, nullptr);
      const auto nomv = al_and(
        (al_len(gs) > int64_t{5}),
        [&]() -> AlVal {
          return al_and(al_at_c<5>(gs), [&]() -> AlVal { return (!al_truthy(al_at_c<11>(cx))); });
        }
      );
      const auto late1 = [&]() -> AlVal {
        if (al_truthy(nomv)) {
          return xa_air_opt_licm_drop_vl_late(
            al_nth(int64_t{0}, dd),
            al_nth(int64_t{3}, st),
            al_at_c<3>(cx)
          );
        } else {
          return al_nth(int64_t{3}, st);
        }
      }();
      return xa_air_opt_licm_commit(
        pre,
        al_nth(int64_t{1}, li),
        dd,
        xa_air_opt_licm_optional(al_nth(int64_t{0}, dd), al_nth(int64_t{2}, st), late1),
        bm,
        cx,
        gs
      );
    }
  }
}

/// Removes immutable vector/string length loads from the optional `late` set in call-free `sv-nomv` loops.
// local
[[nodiscard]] AlVal xa_air_opt_licm_drop_vl_late(auto insts, auto late, auto valtbl) {
  if (al_is_null(insts) || (al_len(late) == int64_t{0})) {
    return late;
  } else {
    const auto ins = al_head(insts);
    const auto ds = xa_air_inst_dsts(ins);
    const auto dn = al_if(al_is_pair(ds), [&]() { return al_nth(int64_t{0}, al_head(ds)); }, [&]() { return nullptr; });
    const auto is_vl = al_and(
      (!al_is_null(dn)),
      [&]() -> AlVal {
        return al_and(
          al_has(late, dn),
          [&]() -> AlVal {
            return al_and(
              al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load"),
              [&]() -> AlVal {
                return xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(ins), valtbl);
              }
            );
          }
        );
      }
    );
    return xa_air_opt_licm_drop_vl_late(
      al_tail(insts),
      al_if(al_truthy(is_vl), [&]() { return al_del(late, dn); }, [&]() { return late; }),
      valtbl
    );
  }
}

/// Names of the optional moves of a deduplicated kept list: the new-kind length loads (`late`) and the wanted `f64`
/// constants (`want`) that no other kept instruction reads (after merging, so a constant whose duplicate is read is
/// not optional), i.e. those the original cost model would have left in the loop.
[[nodiscard]] AlVal xa_air_opt_licm_optional(auto kept, auto want, auto late) {
  const auto need = xa_air_opt_licm_need_set(kept, AlMap{});
  return xa_air_opt_licm_optional_loop(
    al_map_keys(want),
    need,
    al_if((al_len(late) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_opt_licm_name_set(al_map_keys(late), AlMap{}); })
  );
}

/// Adds every wanted constant not in `need` to the optional set.
[[nodiscard]] AlVal xa_air_opt_licm_optional_loop(auto ws, auto need, auto opt) {
  if (al_is_null(ws)) {
    return opt;
  } else if (al_has(need, al_head(ws))) {
    return xa_air_opt_licm_optional_loop(al_tail(ws), need, opt);
  } else {
    return xa_air_opt_licm_optional_loop(al_tail(ws), need, al_put(opt, al_head(ws), true));
  }
}

/// Names read (as operands or `len-of` facts) by the instructions of a list.
[[nodiscard]] AlVal xa_air_opt_licm_need_set(auto insts, auto need) {
  if (al_is_null(insts)) {
    return need;
  } else {
    return xa_air_opt_licm_need_set(
      al_tail(insts),
      xa_air_opt_licm_add_fact_uses(
        xa_air_inst_facts(al_head(insts)),
        xa_air_opt_licm_add_uses(xa_air_inst_args(al_head(insts)), need)
      )
    );
  }
}

/// Applies one loop's budgeted hoist (xa-air-opt-licm-budget over the merged list `dd` of xa-air-opt-licm-dedupe,
/// with the optional names `opt`): drops the moved instructions and their merged duplicates from the body, appends
/// the moved ones to the preheader (or records them for the new entry preheader), points their def-block overrides at
/// it and records the merges.
[[nodiscard]] AlVal xa_air_opt_licm_commit(auto pre, auto bids, auto dd, auto opt, auto bm, auto cx, auto gs) {
  const auto groups = al_nth(int64_t{2}, dd);
  const auto opt1 = xa_air_opt_licm_trim_opt(
    al_nth(int64_t{0}, dd),
    groups,
    al_nth(int64_t{1}, dd),
    opt,
    bids,
    bm,
    cx
  );
  const auto us = xa_air_opt_licm_budget(
    al_nth(int64_t{0}, dd),
    groups,
    al_nth(int64_t{1}, dd),
    opt1,
    bids,
    bm,
    cx
  );
  if (al_is_null(us)) {
    return gs;
  } else {
    const auto names = xa_air_opt_licm_dst_names(us, groups, nullptr);
    const auto bm1 = xa_air_opt_licm_drop_blks(bids, bm, xa_air_opt_licm_name_set(names, AlMap{}));
    const auto merged = xa_air_opt_licm_merge_kept(us, groups, al_at_c<4>(gs));
    const auto cnt = al_fx_add(al_at_c<3>(gs), xa_list_len(names));
    if (al_eq(pre, al_sym("entry"))) {
      return std::vector<AlVal>{
        bm1,
        al_at_c<1>(gs),
        us,
        cnt,
        merged,
        al_if((al_len(gs) > int64_t{5}), [&]() { return al_at_c<5>(gs); }, [&]() { return nullptr; }),
      };
    } else {
      const auto pv = al_get(bm1, pre);
      return std::vector<AlVal>{
        al_put(bm1, pre, xa_air_opt_licm_append_pre(pv, al_vec_ref(al_at_c<4>(cx), pre), us)),
        xa_air_opt_licm_move_names(names, pre, al_at_c<1>(gs)),
        al_at_c<2>(gs),
        cnt,
        merged,
        al_if((al_len(gs) > int64_t{5}), [&]() { return al_at_c<5>(gs); }, [&]() { return nullptr; }),
      };
    }
  }
}

/// Runs xa-air-opt-licm-one over the headers (inner loops first, the entry loop last).
[[nodiscard]] AlVal xa_air_opt_licm_loops(auto hdrs, auto hm, auto preds_m, auto rn, auto rpo, auto idom, auto blocks, auto blkidx, auto valtbl, auto gs) {
  if (al_is_null(hdrs)) {
    return gs;
  } else {
    return xa_air_opt_licm_loops(
      al_tail(hdrs),
      hm,
      preds_m,
      rn,
      rpo,
      idom,
      blocks,
      blkidx,
      valtbl,
      xa_air_opt_licm_one(
        al_head(hdrs),
        hm,
        preds_m,
        rn,
        rpo,
        idom,
        blocks,
        blkidx,
        valtbl,
        gs
      )
    );
  }
}

/// Initial block -> instructions map.
// !unique: bm: !map, -> !map
[[nodiscard]] AlMap xa_air_opt_licm_bm_init(auto blocks, int64_t b, int64_t nb, AlMap bm) {
  if (b >= nb) {
    return bm;
  } else {
    return xa_air_opt_licm_bm_init(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      al_put(bm, b, xa_air_blk_insts(al_vec_ref(blocks, b)))
    );
  }
}

/// Rebuilds the block vector from the instruction map (blocks whose instructions did not change are reused).
[[nodiscard]] AlVal xa_air_opt_licm_blks_from_bm(auto blocks, int64_t b, int64_t nb, auto bm, auto acc) {
  if (b >= nb) {
    return al_reverse(acc);
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = al_get(bm, b);
    const auto nblk = [&]() -> AlVal {
      if (al_eq(insts, xa_air_blk_insts(blk))) {
        return blk;
      } else {
        return xa_air_mk_blk(
          xa_air_blk_id(blk),
          xa_air_blk_name(blk),
          xa_air_blk_params(blk),
          insts,
          xa_air_blk_term(blk),
          xa_air_blk_attrs(blk)
        );
      }
    }();
    return xa_air_opt_licm_blks_from_bm(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      bm,
      al_cons(nblk, acc)
    );
  }
}

/// Renames the old entry parameters to fresh names: returns `(new-params subst taken)`.
[[nodiscard]] AlVal xa_air_opt_licm_rename_params(auto params, auto valtbl, auto taken, auto subst, auto acc) {
  if (al_is_null(params)) {
    return al_list(al_reverse(acc), subst, taken);
  } else {
    const auto p = al_head(params);
    const auto pn = al_nth(int64_t{0}, p);
    const auto nn = xa_air_opt_licm_fresh(pn, "_lh", int64_t{0}, valtbl, taken);
    return xa_air_opt_licm_rename_params(
      al_tail(params),
      valtbl,
      al_put(taken, nn, true),
      al_put(subst, pn, al_list(al_sym("var"), nn)),
      al_cons(al_cons(nn, al_tail(p)), acc)
    );
  }
}

/// Variable operands passing each entry parameter unchanged (the new preheader's jump arguments).
[[nodiscard]] AlVal xa_air_opt_licm_param_vars(auto params, auto acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_licm_param_vars(
      al_tail(params),
      al_cons(al_list(al_sym("var"), al_nth(int64_t{0}, al_head(params))), acc)
    );
  }
}

/// Creates the entry preheader holding `kept`: the new block 0 takes the function parameters and jumps to the old
/// entry, whose parameters (and every use of them) are renamed. Returns the new block list.
[[nodiscard]] AlVal xa_air_opt_licm_entry_pre(auto blks, auto kept, auto blkidx, auto valtbl) {
  const auto old = al_head(blks);
  const auto params = xa_air_blk_params(old);
  const auto rn = xa_air_opt_licm_rename_params(params, valtbl, AlMap{}, AlMap{}, nullptr);
  const auto renamed = xa_air_mk_blk(
    xa_air_blk_id(old),
    xa_air_blk_name(old),
    al_nth(int64_t{0}, rn),
    xa_air_blk_insts(old),
    xa_air_blk_term(old),
    xa_air_blk_attrs(old)
  );
  const auto bv = xa_air_list_to_vec(al_cons(renamed, al_tail(blks)));
  const auto sv = xa_air_opt_apply_subst_blks(bv, int64_t{0}, al_len(bv), al_nth(int64_t{1}, rn), nullptr);
  const auto pname = xa_air_opt_licm_fresh_blk("licm_pre", int64_t{0}, blkidx);
  const auto pterm = xa_air_mk_term(
    "jump",
    al_list(
      al_list(
        al_sym("blk-ref"),
        xa_air_blk_name(old),
        xa_air_opt_licm_param_vars(params, nullptr)
      )
    ),
    nullptr,
    nullptr
  );
  const auto pblk = xa_air_mk_blk(int64_t{-1}, pname, params, xa_air_list_to_vec(kept), pterm, nullptr);
  return al_cons(pblk, xa_air_opt_licm_vec_to_list(sv, al_fx_sub(al_len(sv), int64_t{1}), nullptr));
}

/// Converts a vector to a list.
[[nodiscard]] AlVal xa_air_opt_licm_vec_to_list(auto v, int64_t i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_air_opt_licm_vec_to_list(v, al_fx_sub(i, int64_t{1}), al_cons(al_vec_ref(v, i), acc));
  }
}

/// Full analysis and rewrite of a multi-block function known to contain a retreating edge.
[[nodiscard]] AlVal xa_air_opt_licm_run(auto fn, auto blocks, auto blkidx, auto valtbl) {
  const auto nb = al_len(blocks);
  const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
  const auto preds_m = al_nth(int64_t{0}, pri);
  const auto rpo = al_nth(int64_t{1}, pri);
  const auto idom = al_nth(int64_t{2}, pri);
  const auto hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, AlMap{});
  if (al_len(hm) == int64_t{0}) {
    return fn;
  } else {
    const auto rn = xa_air_opt_build_rpo_num(rpo, int64_t{0}, AlMap{});
    const auto gs = xa_air_opt_licm_loops(
      xa_air_opt_licm_headers(rpo, hm, nullptr),
      hm,
      preds_m,
      rn,
      rpo,
      idom,
      blocks,
      blkidx,
      valtbl,
      std::vector<AlVal>{
        xa_air_opt_licm_bm_init(blocks, int64_t{0}, nb, {}),
        AlMap{},
        nullptr,
        int64_t{0},
        AlMap{},
        xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv"),
      }
    );
    if (al_at_c<3>(gs) == int64_t{0}) {
      return fn;
    } else {
      const auto blks = xa_air_opt_licm_blks_from_bm(blocks, int64_t{0}, nb, al_at_c<0>(gs), nullptr);
      const auto blks2 = al_if(al_is_null(al_at_c<2>(gs)), [&]() { return blks; }, [&]() { return xa_air_opt_licm_entry_pre(blks, al_at_c<2>(gs), blkidx, valtbl); });
      const auto bv = xa_air_list_to_vec(blks2);
      const auto merged = al_at_c<4>(gs);
      return xa_air_opt_rebuild_fn(
        fn,
        al_if((al_len(merged) == int64_t{0}), [&]() { return bv; }, [&]() { return xa_air_opt_apply_subst_blks(bv, int64_t{0}, al_len(bv), merged, nullptr); })
      );
    }
  }
}

/// Zero-alloc scan for `h.case` in one block's instruction vector.
// local
[[nodiscard]] bool xa_air_opt_licm_insts_hcase_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto op = xa_air_inst_op(al_vec_ref(insts, i));
    if (al_equal(op, "h.case") || al_eq(op, al_sym("h.case"))) {
      return true;
    } else {
      return xa_air_opt_licm_insts_hcase_p(insts, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Zero-alloc scan for `h.case` across blocks `b..nb-1` (avoids allocating `iota` list in `xa-air-opt-licm-fn`).
// local
[[nodiscard]] bool xa_air_opt_licm_blks_hcase_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto is = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_licm_insts_hcase_p(is, int64_t{0}, al_len(is));
  }())) {
    return true;
  } else {
    return xa_air_opt_licm_blks_hcase_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// Public AIR-L LICM entry point: hoists loop-invariant, speculation-safe instructions into loop preheaders.
/// Returns the input function unchanged when nothing moves; skips handler and `h.case` functions entirely.
[[nodiscard]] AlVal xa_air_opt_licm_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto blkidx = xa_air_fn_blkidx(fn);
  if (nb <= int64_t{1}) {
    return fn;
  } else if (al_is_null(blkidx)) {
    return fn;
  } else if (!(al_truthy(xa_air_opt_licm_has_retreat_p(blocks, int64_t{0}, nb, blkidx)))) {
    return fn;
  } else if (al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else if (xa_air_opt_licm_blks_hcase_p(blocks, int64_t{0}, nb)) {
    return fn;
  } else {
    return xa_air_opt_licm_run(fn, blocks, blkidx, xa_air_fn_valtbl(fn));
  }
}

/// Block id list `[i, n)` in descending construction order (reversed back to ascending).
[[nodiscard]] AlVal xa_air_opt_licm_iota(int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_licm_iota(al_fx_add(i, int64_t{1}), n, al_cons(i, acc));
  }
}

/// Applies xa-air-opt-licm-fn to every function of an AIR-L module record (verification is the caller's job).
[[nodiscard]] AlVal xa_air_opt_licm_mod(auto lmod) {
  return xa_air_mk_mod(
    xa_air_mod_name(lmod),
    xa_air_mod_data(lmod),
    xa_air_opt_licm_fns(xa_air_mod_funcs(lmod), nullptr),
    xa_air_mod_attrs(lmod)
  );
}

/// Tail-recursive function-list loop backing xa-air-opt-licm-mod.
[[nodiscard]] AlVal xa_air_opt_licm_fns(auto fns, auto acc) {
  if (al_is_null(fns)) {
    return al_reverse(acc);
  } else {
    return xa_air_opt_licm_fns(al_tail(fns), al_cons(xa_air_opt_licm_fn(al_head(fns)), acc));
  }
}

/// Merge key of a hoisted instruction: opcode, preheader operands (GVN fragments, xa-air-opt-gvn-arith-key), result
/// type, facts and attributes; nil (never merged) when an operand is neither a variable nor a plain immediate.
[[nodiscard]] AlVal xa_air_opt_licm_dd_key(auto ins) {
  const auto k = xa_air_opt_gvn_arith_key(
    xa_air_inst_args(ins),
    al_cat(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "|")
  );
  const auto ty = al_nth(int64_t{1}, al_head(xa_air_inst_dsts(ins)));
  const auto facts = xa_air_inst_facts(ins);
  const auto attrs = xa_air_inst_attrs(ins);
  if (al_is_null(k)) {
    return nullptr;
  } else {
    return al_cat(k, "|", al_if(al_is_str(ty), [&]() { return ty; }, [&]() { return al_format_sexp(ty); }), "|", al_if(al_is_null(facts), [&]() { return ""; }, [&]() { return al_format_sexp(facts); }), "|", al_if(al_is_null(attrs), [&]() { return ""; }, [&]() { return al_format_sexp(attrs); }));
  }
}

/// Merges identical instructions of the kept list in order (operands first rewritten through the merges so far):
/// returns `(unique subst groups)`, where `subst` maps each merged duplicate to `(var first-copy)` and `groups` maps a
/// first copy to its duplicates. Both copies compute the same invariant value in the same preheader.
[[nodiscard]] AlVal xa_air_opt_licm_dedupe(auto kept, auto seen, auto subst, auto groups, auto acc) {
  if (al_is_null(kept)) {
    return al_list(al_reverse(acc), subst, groups);
  } else {
    const auto ins = al_if((al_len(subst) == int64_t{0}), [&]() { return al_head(kept); }, [&]() { return xa_air_opt_subst_inst(al_head(kept), subst); });
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins)));
    const auto key = xa_air_opt_licm_dd_key(ins);
    const auto first = al_if(al_is_null(key), [&]() { return nullptr; }, [&]() { return al_get(seen, key); });
    if (al_is_null(first)) {
      return xa_air_opt_licm_dedupe(
        al_tail(kept),
        al_if(al_is_null(key), [&]() { return seen; }, [&]() { return al_put(seen, key, dn); }),
        subst,
        groups,
        al_cons(ins, acc)
      );
    } else {
      return xa_air_opt_licm_dedupe(
        al_tail(kept),
        seen,
        al_put(subst, dn, al_list(al_sym("var"), first)),
        al_put(groups, first, al_cons(dn, al_get(groups, first))),
        acc
      );
    }
  }
}

/// Destination names of the moved instructions `us` followed by their merged duplicates (from `groups`).
[[nodiscard]] AlVal xa_air_opt_licm_dst_names(auto us, auto groups, auto acc) {
  if (al_is_null(us)) {
    return acc;
  } else {
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_head(us))));
    return xa_air_opt_licm_dst_names(
      al_tail(us),
      groups,
      al_cons(dn, xa_append_fast(al_get(groups, dn), acc))
    );
  }
}

/// Name set of a list of names.
[[nodiscard]] AlVal xa_air_opt_licm_name_set(auto names, auto m) {
  if (al_is_null(names)) {
    return m;
  } else {
    return xa_air_opt_licm_name_set(al_tail(names), al_put(m, al_head(names), true));
  }
}

/// Points the def-block overrides of every name at the preheader `pre`.
[[nodiscard]] AlVal xa_air_opt_licm_move_names(auto names, auto pre, auto dm) {
  if (al_is_null(names)) {
    return dm;
  } else {
    return xa_air_opt_licm_move_names(al_tail(names), pre, al_put(dm, al_head(names), pre));
  }
}

/// Adds the duplicates of every moved instruction of `us` to the function-wide merge map (duplicate -> `(var copy)`).
[[nodiscard]] AlVal xa_air_opt_licm_merge_kept(auto us, auto groups, auto merged) {
  if (al_is_null(us)) {
    return merged;
  } else {
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_head(us))));
    return xa_air_opt_licm_merge_kept(
      al_tail(us),
      groups,
      xa_air_opt_licm_merge_dups(al_get(groups, dn), dn, merged)
    );
  }
}

/// Maps each duplicate name to `(var dn)`.
[[nodiscard]] AlVal xa_air_opt_licm_merge_dups(auto dups, auto dn, auto merged) {
  if (al_is_null(dups)) {
    return merged;
  } else {
    return xa_air_opt_licm_merge_dups(
      al_tail(dups),
      dn,
      al_put(merged, al_head(dups), al_list(al_sym("var"), dn))
    );
  }
}

/// Peak live-value caps of a loop for optional moves: x86-64 keeps hot-loop values in its 8 caller-saved GPRs (the
/// 3 callee-saved root registers serve values live across calls, and cold calls save caller-saved registers around
/// themselves), and has 15 SysV XMMs but only 6 on Win64, so both caps keep a margin on every target.
[[nodiscard]] int64_t xa_air_opt_licm_gp_cap() {
  return int64_t{9};
}

/// FP register cap (see xa-air-opt-licm-gp-cap).
[[nodiscard]] int64_t xa_air_opt_licm_fp_cap() {
  return int64_t{8};
}

/// Register class of a value type: 'fp for floats and SIMD vectors, nil for `b1` (flags) and unknown types, 'gp else.
[[nodiscard]] AlVal xa_air_opt_licm_rclass(auto ty) {
  if (al_is_pair(ty)) {
    return al_sym("fp");
  } else if (!al_is_str(ty)) {
    return nullptr;
  } else if (al_equal(ty, "f64") || al_equal(ty, "f32")) {
    return al_sym("fp");
  } else if (al_equal(ty, "b1")) {
    return nullptr;
  } else {
    return al_sym("gp");
  }
}

/// Variable names read by terminator operands: the condition and every edge argument (a worklist, so edge argument
/// lists are scanned without recursion).
[[nodiscard]] AlVal xa_air_opt_licm_term_vars(auto args, auto acc) {
  if (al_is_null(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    if (al_truthy(xa_air_opt_licm_var_p(a))) {
      return xa_air_opt_licm_term_vars(al_tail(args), al_cons(al_nth(int64_t{1}, a), acc));
    } else if (al_is_pair(a) && al_eq(al_head(a), al_sym("blk-ref"))) {
      return xa_air_opt_licm_term_vars(xa_append_fast(al_nth(int64_t{2}, a), al_tail(args)), acc);
    } else if (al_is_pair(a) &&
      al_eq(al_head(a), al_sym("sw-arm")) &&
      al_is_pair(al_nth(int64_t{2}, a)) &&
      al_eq(al_head(al_nth(int64_t{2}, a)), al_sym("blk-ref"))) {
      return xa_air_opt_licm_term_vars(
        xa_append_fast(al_nth(int64_t{2}, al_nth(int64_t{2}, a)), al_tail(args)),
        acc
      );
    } else {
      return xa_air_opt_licm_term_vars(al_tail(args), acc);
    }
  }
}

/// True when an instruction moves out of the loop (its single destination is in the hoisted set `hs`).
[[nodiscard]] AlVal xa_air_opt_licm_moved_p(auto ins, auto hs) {
  const auto dsts = xa_air_inst_dsts(ins);
  return (al_is_pair(dsts) &&
    al_is_null(al_tail(dsts)) &&
    al_has(hs, al_nth(int64_t{0}, al_head(dsts))));
}

/// Names of a destination or parameter list.
[[nodiscard]] AlVal xa_air_opt_licm_dst_list(auto dsts, auto acc) {
  if (al_is_null(dsts)) {
    return acc;
  } else {
    return xa_air_opt_licm_dst_list(al_tail(dsts), al_cons(al_nth(int64_t{0}, al_head(dsts)), acc));
  }
}

/// Forward scan of a block's staying instructions: names read before any definition in the block are added to
/// `uses` (resolved through the merge map `msub`), destinations to `defs`. Returns `(uses defs)`.
[[nodiscard]] AlVal xa_air_opt_licm_lv_insts(auto insts, int64_t i, int64_t n, auto hs, auto msub, auto uses, auto defs) {
  if (i >= n) {
    return al_list(uses, defs);
  } else {
    const auto ins = al_vec_ref(insts, i);
    if (al_truthy(xa_air_opt_licm_moved_p(ins, hs))) {
      return xa_air_opt_licm_lv_insts(insts, al_fx_add(i, int64_t{1}), n, hs, msub, uses, defs);
    } else {
      return xa_air_opt_licm_lv_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        hs,
        msub,
        xa_air_opt_licm_lv_add_uses(
          xa_air_opt_licm_term_vars(xa_air_inst_args(ins), nullptr),
          msub,
          uses,
          defs
        ),
        xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), nullptr), defs)
      );
    }
  }
}

/// Adds the names of `vs` (resolved through `msub`) that `defs` does not define to `uses`.
[[nodiscard]] AlVal xa_air_opt_licm_lv_add_uses(auto vs, auto msub, auto uses, auto defs) {
  if (al_is_null(vs)) {
    return uses;
  } else {
    const auto v = xa_air_opt_licm_resolve(al_head(vs), msub, int64_t{0});
    return xa_air_opt_licm_lv_add_uses(
      al_tail(vs),
      msub,
      al_if(al_has(defs, v), [&]() { return uses; }, [&]() { return al_put(uses, v, true); }),
      defs
    );
  }
}

/// Liveness summary `(vec uses defs succs exits)` of block `b` with the instructions of `hs` moved out: the names it
/// reads before defining them, its parameters and staying destinations, and its successor ids inside and outside the
/// loop `body`.
[[nodiscard]] AlVal xa_air_opt_licm_lv_blk(auto b, auto bm, auto blocks, auto blkidx, auto body, auto hs, auto msub) {
  const auto blk = al_vec_ref(blocks, b);
  const auto insts = al_get(bm, b);
  const auto term = xa_air_blk_term(blk);
  const auto r = xa_air_opt_licm_lv_insts(
    insts,
    int64_t{0},
    al_len(insts),
    hs,
    msub,
    AlMap{},
    xa_air_opt_licm_name_set(
      xa_air_opt_licm_dst_list(xa_air_blk_params(blk), nullptr),
      AlMap{}
    )
  );
  const auto uses = xa_air_opt_licm_lv_add_uses(
    al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_term_vars(xa_air_term_args(term), nullptr); }),
    msub,
    al_nth(int64_t{0}, r),
    al_nth(int64_t{1}, r)
  );
  const auto ss = xa_air_opt_blk_succs_opt(blk, blkidx, nullptr);
  return std::vector<AlVal>{
    uses,
    al_nth(int64_t{1}, r),
    xa_air_opt_licm_lv_split(ss, body, true, nullptr),
    xa_air_opt_licm_lv_split(ss, body, nullptr, nullptr),
  };
}

/// Successor ids inside (`in-p`) or outside the loop body.
[[nodiscard]] AlVal xa_air_opt_licm_lv_split(auto ss, auto body, auto in_p, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else if (al_eq(al_has(body, al_head(ss)), in_p)) {
    return xa_air_opt_licm_lv_split(al_tail(ss), body, in_p, al_cons(al_head(ss), acc));
  } else {
    return xa_air_opt_licm_lv_split(al_tail(ss), body, in_p, acc);
  }
}

/// Liveness summaries of the body blocks `bids` (map id -> summary), plus the exit blocks' read-before-definition
/// sets under 'exit keys (map id -> uses), one level of the code after the loop.
[[nodiscard]] AlVal xa_air_opt_licm_lv_sums(auto bids, auto bm, auto blocks, auto blkidx, auto body, auto hs, auto msub, auto sums) {
  if (al_is_null(bids)) {
    return sums;
  } else {
    const auto s = xa_air_opt_licm_lv_blk(al_head(bids), bm, blocks, blkidx, body, hs, msub);
    return xa_air_opt_licm_lv_sums(
      al_tail(bids),
      bm,
      blocks,
      blkidx,
      body,
      hs,
      msub,
      xa_air_opt_licm_lv_exits(
        al_at_c<3>(s),
        bm,
        blocks,
        blkidx,
        body,
        msub,
        al_put(sums, al_head(bids), s)
      )
    );
  }
}

/// Records the read-before-definition set of every exit block not yet summarized (negative key -1 - id).
[[nodiscard]] AlVal xa_air_opt_licm_lv_exits(auto es, auto bm, auto blocks, auto blkidx, auto body, auto msub, auto sums) {
  if (al_is_null(es)) {
    return sums;
  } else if (al_has(sums, al_fx_sub(int64_t{-1}, al_head(es)))) {
    return xa_air_opt_licm_lv_exits(al_tail(es), bm, blocks, blkidx, body, msub, sums);
  } else {
    return xa_air_opt_licm_lv_exits(
      al_tail(es),
      bm,
      blocks,
      blkidx,
      body,
      msub,
      al_put(sums, al_fx_sub(int64_t{-1}, al_head(es)), al_at_c<0>(xa_air_opt_licm_lv_blk(al_head(es), bm, blocks, blkidx, body, AlMap{}, msub)))
    );
  }
}

/// Adds every key of `src` to the set `dst` unless `minus` holds it.
[[nodiscard]] AlVal xa_air_opt_licm_lv_union(auto ks, auto src, auto minus, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else if (al_has(minus, al_head(ks)) || al_has(dst, al_head(ks))) {
    return xa_air_opt_licm_lv_union(al_tail(ks), src, minus, dst);
  } else {
    return xa_air_opt_licm_lv_union(al_tail(ks), src, minus, al_put(dst, al_head(ks), true));
  }
}

/// Live-out set of a block: the live-in sets of its body successors and the uses of its exit blocks.
[[nodiscard]] AlVal xa_air_opt_licm_lv_out(auto succs, auto exits, auto sums, auto lin, auto acc) {
  if (!al_is_null(succs)) {
    const auto li = al_get(lin, al_head(succs));
    return xa_air_opt_licm_lv_out(
      al_tail(succs),
      exits,
      sums,
      lin,
      al_if(al_is_null(li), [&]() { return acc; }, [&]() { return xa_air_opt_licm_lv_union(al_map_keys(li), li, AlMap{}, acc); })
    );
  } else if (!al_is_null(exits)) {
    const auto eu = al_get(sums, al_fx_sub(int64_t{-1}, al_head(exits)));
    return xa_air_opt_licm_lv_out(
      nullptr,
      al_tail(exits),
      sums,
      lin,
      al_if(al_is_null(eu), [&]() { return acc; }, [&]() { return xa_air_opt_licm_lv_union(al_map_keys(eu), eu, AlMap{}, acc); })
    );
  } else {
    return acc;
  }
}

/// One backward pass over the body (`rbids`, reverse RPO): live-in = uses + (live-out - defs). Returns
/// `(lin changed)`; sets only grow, so a size change is a change.
[[nodiscard]] AlVal xa_air_opt_licm_lv_pass(auto rbids, auto sums, auto lin, auto chg) {
  if (al_is_null(rbids)) {
    return al_list(lin, chg);
  } else {
    const auto b = al_head(rbids);
    const auto s = al_get(sums, b);
    const auto old = al_get(lin, b);
    const auto out = xa_air_opt_licm_lv_out(al_at_c<2>(s), al_at_c<3>(s), sums, lin, AlMap{});
    const auto li = xa_air_opt_licm_lv_union(
      al_map_keys(out),
      out,
      al_at_c<1>(s),
      xa_air_opt_licm_lv_union(al_map_keys(al_at_c<0>(s)), al_at_c<0>(s), AlMap{}, AlMap{})
    );
    const auto grew = (al_is_null(old) || (!(al_len(li) == al_len(old))));
    return xa_air_opt_licm_lv_pass(
      al_tail(rbids),
      sums,
      al_put(lin, b, li),
      al_or(chg, [&]() -> AlVal { return grew; })
    );
  }
}

/// Iterates xa-air-opt-licm-lv-pass to a fixpoint (at most 24 passes).
[[nodiscard]] AlVal xa_air_opt_licm_lv_fix(auto rbids, auto sums, auto lin, int64_t k) {
  const auto r = xa_air_opt_licm_lv_pass(rbids, sums, lin, nullptr);
  if ((!(al_truthy(al_nth(int64_t{1}, r)))) || (k >= int64_t{24})) {
    return al_nth(int64_t{0}, r);
  } else {
    return xa_air_opt_licm_lv_fix(rbids, sums, al_nth(int64_t{0}, r), al_fx_add(k, int64_t{1}));
  }
}

/// Pressure counters `(vec live gp fp gpk fpk)` after making the names `vs` (resolved through `msub`) live.
[[nodiscard]] AlVal xa_air_opt_licm_pk_add(auto vs, auto msub, auto valtbl, auto pk) {
  if (al_is_null(vs)) {
    return pk;
  } else {
    const auto v = xa_air_opt_licm_resolve(al_head(vs), msub, int64_t{0});
    return xa_air_opt_licm_pk_add(
      al_tail(vs),
      msub,
      valtbl,
      [&]() -> AlVal {
        if (al_has(al_at_c<0>(pk), v)) {
          return pk;
        } else {
          const auto c = xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(v, valtbl));
          return std::vector<AlVal>{
            al_put(al_at_c<0>(pk), v, true),
            al_if(al_eq(c, al_sym("gp")), [&]() { return al_fx_add(al_at_c<1>(pk), int64_t{1}); }, [&]() { return al_at_c<1>(pk); }),
            al_if(al_eq(c, al_sym("fp")), [&]() { return al_fx_add(al_at_c<2>(pk), int64_t{1}); }, [&]() { return al_at_c<2>(pk); }),
            al_at_c<3>(pk),
            al_at_c<4>(pk),
          };
        }
      }()
    );
  }
}

/// Pressure counters after killing the destinations `ds` (not live above their definition).
[[nodiscard]] AlVal xa_air_opt_licm_pk_kill(auto ds, auto valtbl, auto pk) {
  if (al_is_null(ds)) {
    return pk;
  } else {
    return xa_air_opt_licm_pk_kill(
      al_tail(ds),
      valtbl,
      [&]() -> AlVal {
        if (!(al_has(al_at_c<0>(pk), al_head(ds)))) {
          return pk;
        } else {
          const auto c = xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(al_head(ds), valtbl));
          return std::vector<AlVal>{
            al_del(al_at_c<0>(pk), al_head(ds)),
            al_if(al_eq(c, al_sym("gp")), [&]() { return al_fx_sub(al_at_c<1>(pk), int64_t{1}); }, [&]() { return al_at_c<1>(pk); }),
            al_if(al_eq(c, al_sym("fp")), [&]() { return al_fx_sub(al_at_c<2>(pk), int64_t{1}); }, [&]() { return al_at_c<2>(pk); }),
            al_at_c<3>(pk),
            al_at_c<4>(pk),
          };
        }
      }()
    );
  }
}

/// Records the current counts in the peaks.
[[nodiscard]] AlVal xa_air_opt_licm_pk_mark(auto pk) {
  return std::vector<AlVal>{
    al_at_c<0>(pk),
    al_at_c<1>(pk),
    al_at_c<2>(pk),
    al_if((al_at_c<1>(pk) > al_at_c<3>(pk)), [&]() { return al_at_c<1>(pk); }, [&]() { return al_at_c<3>(pk); }),
    al_if((al_at_c<2>(pk) > al_at_c<4>(pk)), [&]() { return al_at_c<2>(pk); }, [&]() { return al_at_c<4>(pk); }),
  };
}

/// Backward walk over a block's staying instructions from index `i`, measuring the live counts above each one.
[[nodiscard]] AlVal xa_air_opt_licm_pk_back(auto insts, int64_t i, auto hs, auto msub, auto valtbl, auto pk) {
  if (i < int64_t{0}) {
    return pk;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_licm_pk_back(
      insts,
      al_fx_sub(i, int64_t{1}),
      hs,
      msub,
      valtbl,
      [&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_moved_p(ins, hs))) {
          return pk;
        } else {
          return xa_air_opt_licm_pk_mark(
            xa_air_opt_licm_pk_add(
              xa_air_opt_licm_term_vars(xa_air_inst_args(ins), nullptr),
              msub,
              valtbl,
              xa_air_opt_licm_pk_kill(
                xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), nullptr),
                valtbl,
                pk
              )
            )
          );
        }
      }()
    );
  }
}

/// Peak GP/FP live counts `(gp . fp)` over the non-cold body blocks, from each block's live-out set backwards.
[[nodiscard]] AlVal xa_air_opt_licm_pk_blks(auto bids, auto bm, auto blocks, auto sums, auto lin, auto hs, auto msub, auto valtbl, int64_t gpk, int64_t fpk) {
  if (al_is_null(bids)) {
    return al_cons(gpk, fpk);
  } else {
    const auto b = al_head(bids);
    const auto blk = al_vec_ref(blocks, b);
    if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
      return xa_air_opt_licm_pk_blks(
        al_tail(bids),
        bm,
        blocks,
        sums,
        lin,
        hs,
        msub,
        valtbl,
        gpk,
        fpk
      );
    } else {
      const auto s = al_get(sums, b);
      const auto out = xa_air_opt_licm_lv_out(al_at_c<2>(s), al_at_c<3>(s), sums, lin, AlMap{});
      const auto term = xa_air_blk_term(blk);
      const auto pk0 = xa_air_opt_licm_pk_mark(
        xa_air_opt_licm_pk_add(
          al_map_keys(out),
          AlMap{},
          valtbl,
          xa_air_opt_licm_pk_add(
            al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_term_vars(xa_air_term_args(term), nullptr); }),
            msub,
            valtbl,
            std::vector<AlVal>{AlMap{}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}}
          )
        )
      );
      const auto insts = al_get(bm, b);
      const auto pk = xa_air_opt_licm_pk_back(
        insts,
        al_fx_sub(al_len(insts), int64_t{1}),
        hs,
        msub,
        valtbl,
        pk0
      );
      return xa_air_opt_licm_pk_blks(
        al_tail(bids),
        bm,
        blocks,
        sums,
        lin,
        hs,
        msub,
        valtbl,
        al_if((al_at_c<3>(pk) > gpk), [&]() { return al_at_c<3>(pk); }, [&]() { return gpk; }),
        al_if((al_at_c<4>(pk) > fpk), [&]() { return al_at_c<4>(pk); }, [&]() { return fpk; })
      );
    }
  }
}

/// Peak register pressure `(gp . fp)` of a loop whose instructions named in `hs` move out: a backward liveness
/// fixpoint over the body (an invariant read anywhere in the loop is live around the whole cycle) and the largest
/// number of simultaneously live GP and FP values at any point of a non-cold block.
[[nodiscard]] AlVal xa_air_opt_licm_pressure(auto bids, auto bm, auto blocks, auto blkidx, auto body, auto hs, auto msub, auto valtbl) {
  const auto amap = xa_air_opt_licm_alias_map(bids, bm, blocks, hs, msub);
  const auto sums = xa_air_opt_licm_lv_sums(bids, bm, blocks, blkidx, body, hs, amap, AlMap{});
  const auto lin = xa_air_opt_licm_lv_fix(al_reverse(bids), sums, AlMap{}, int64_t{0});
  return xa_air_opt_licm_pk_blks(
    bids,
    bm,
    blocks,
    sums,
    lin,
    hs,
    amap,
    valtbl,
    int64_t{0},
    int64_t{0}
  );
}

/// Indices (from the front) of the last `want` optional instructions of `rev` (the moved list reversed, `i` the index
/// of its head) whose register class is `cls` and whose value the loop still reads (`need`), latest first.
[[nodiscard]] AlVal xa_air_opt_licm_victims(auto rev, int64_t i, auto cls, int64_t want, auto opt, auto need, auto valtbl, auto acc) {
  if (al_is_null(rev) || (want <= int64_t{0})) {
    return acc;
  } else {
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(al_head(rev))));
    const auto hit = (al_has(opt, dn) &&
      al_has(need, dn) &&
      al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(dn, valtbl)), cls));
    return xa_air_opt_licm_victims(
      al_tail(rev),
      al_fx_sub(i, int64_t{1}),
      cls,
      al_if(al_truthy(hit), [&]() { return al_fx_sub(want, int64_t{1}); }, [&]() { return want; }),
      opt,
      need,
      valtbl,
      al_if(al_truthy(hit), [&]() { return al_put(acc, i, true); }, [&]() { return acc; })
    );
  }
}

/// True when an instruction reads a name of the set `dropped`.
[[nodiscard]] AlVal xa_air_opt_licm_reads_p(auto args, auto dropped) {
  if (al_is_null(args)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_var_p(al_head(args))) &&
    al_has(dropped, al_nth(int64_t{1}, al_head(args)))) {
    return true;
  } else {
    return xa_air_opt_licm_reads_p(al_tail(args), dropped);
  }
}

/// True when a fact list carries a `(len-of vn)` naming a value in `dropped`.
[[nodiscard]] AlVal xa_air_opt_licm_facts_read_p(auto facts, auto dropped) {
  if (al_is_null(facts)) {
    return nullptr;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_head(al_head(facts)), "len-of") &&
    al_is_pair(al_tail(al_head(facts))) &&
    al_has(dropped, al_nth(int64_t{1}, al_head(facts)))) {
    return true;
  } else {
    return xa_air_opt_licm_facts_read_p(al_tail(facts), dropped);
  }
}

/// True when an instruction names a value in `dropped` as an operand or through a `len-of` fact: a moved
/// instruction must never name a value that stays in the loop, which would not dominate it.
[[nodiscard]] AlVal xa_air_opt_licm_uses_dropped_p(auto ins, auto dropped) {
  return al_or(
    xa_air_opt_licm_reads_p(xa_air_inst_args(ins), dropped),
    [&]() -> AlVal {
      return xa_air_opt_licm_facts_read_p(xa_air_inst_facts(ins), dropped);
    }
  );
}

/// The moved list without the instructions whose index is in `idx` and every later instruction that reads a dropped
/// value (an instruction can move only with all its moved operands).
[[nodiscard]] AlVal xa_air_opt_licm_drop_idx(auto us, int64_t i, auto idx, auto dropped, auto acc) {
  if (al_is_null(us)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(us);
    const auto drop = al_or(
      al_has(idx, i),
      [&]() -> AlVal {
        return xa_air_opt_licm_uses_dropped_p(ins, dropped);
      }
    );
    return xa_air_opt_licm_drop_idx(
      al_tail(us),
      al_fx_add(i, int64_t{1}),
      idx,
      al_if(al_truthy(drop), [&]() { return al_put(dropped, al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins))), true); }, [&]() { return dropped; }),
      al_if(al_truthy(drop), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Register-pressure budget over the merged hoist list `us`: the loop's peak GP and FP pressure with `us` and its
/// duplicates moved out (xa-air-opt-licm-pressure) is compared with the caps, and for each register over a cap the
/// latest optional move (`opt`: a new-kind length load or a constant moved on its own) of that class whose value the
/// loop reads stays in the loop instead (each one moved back frees a register around the whole cycle), together with
/// every later move reading it. The other moves always happen: an invariant chain moved out saves its work on every
/// iteration even when its result is spilled (one reload per use). Loops over the size bound
/// (xa-air-opt-licm-small-p) drop every optional move without measuring: their pressure is high and one saved load
/// is little next to their body. Returns the instructions to move, in order.
[[nodiscard]] AlVal xa_air_opt_licm_budget(auto us, auto groups, auto subst, auto opt, auto bids, auto bm, auto cx) {
  if (al_is_null(us) || (al_len(opt) == int64_t{0})) {
    return us;
  } else if (!(al_truthy(xa_air_opt_licm_small_hot_p(bids, bm, al_at_c<4>(cx), int64_t{0}, int64_t{0})))) {
    return xa_air_opt_licm_drop_opt(us, opt, AlMap{}, nullptr);
  } else {
    return xa_air_opt_licm_budget_measure(us, groups, subst, opt, bids, bm, cx);
  }
}

/// True for a loop of at most 32 blocks and 320 instructions, the size the pressure liveness is computed for.
[[nodiscard]] AlVal xa_air_opt_licm_small_p(auto bids, auto bm, int64_t nb, int64_t ni) {
  if ((nb > int64_t{32}) || (ni > int64_t{320})) {
    return nullptr;
  } else if (al_is_null(bids)) {
    return true;
  } else {
    return xa_air_opt_licm_small_p(
      al_tail(bids),
      bm,
      al_fx_add(nb, int64_t{1}),
      al_fx_add(ni, al_len(al_get(bm, al_head(bids))))
    );
  }
}

/// The moved list without optional instructions (retaining immutable `(kind string)` length loads) and their dependents.
[[nodiscard]] AlVal xa_air_opt_licm_drop_opt(auto us, auto opt, auto dropped, auto acc) {
  if (al_is_null(us)) {
    return al_reverse(acc);
  } else {
    const auto ins = al_head(us);
    const auto dn = al_nth(int64_t{0}, al_head(xa_air_inst_dsts(ins)));
    const auto slen_p = al_and(
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load"),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto as = xa_air_inst_args(ins);
          return ((xa_list_len(as) == int64_t{3}) &&
            al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("imm-i")) &&
            al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), int64_t{6}));
        }();
      }
    );
    const auto drop = al_or(
      (al_has(opt, dn) && (!al_truthy(slen_p))),
      [&]() -> AlVal {
        return xa_air_opt_licm_uses_dropped_p(ins, dropped);
      }
    );
    return xa_air_opt_licm_drop_opt(
      al_tail(us),
      opt,
      al_if(al_truthy(drop), [&]() { return al_put(dropped, dn, true); }, [&]() { return dropped; }),
      al_if(al_truthy(drop), [&]() { return acc; }, [&]() { return al_cons(ins, acc); })
    );
  }
}

/// Measuring half of xa-air-opt-licm-budget for a small loop.
[[nodiscard]] AlVal xa_air_opt_licm_budget_measure(auto us, auto groups, auto subst, auto opt, auto bids, auto bm, auto cx) {
  const auto us0 = [&]() -> AlVal {
    if (al_truthy(al_at_c<5>(cx)) &&
      (xa_air_opt_licm_cnt_opt_dconst(us, opt, AlMap{}) > int64_t{2})) {
      return xa_air_opt_licm_drop_opt_dconst(us, opt, AlMap{}, nullptr);
    } else {
      return us;
    }
  }();
  const auto valtbl = al_at_c<3>(cx);
  const auto msub = xa_air_opt_licm_merge_subst(subst, al_at_c<8>(cx));
  const auto hs = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_names(us0, groups, nullptr), AlMap{});
  const auto pk = xa_air_opt_licm_pressure(
    bids,
    bm,
    al_at_c<4>(cx),
    al_at_c<9>(cx),
    al_at_c<0>(cx),
    hs,
    msub,
    valtbl
  );
  const auto gpx = al_fx_sub(al_head(pk), xa_air_opt_licm_gp_cap());
  const auto fpx = al_fx_sub(al_tail(pk), xa_air_opt_licm_fp_cap());
  if ((gpx <= int64_t{0}) && (fpx <= int64_t{0})) {
    return us0;
  } else {
    const auto need = xa_air_opt_licm_loop_reads(bids, bm, hs, msub, al_at_c<4>(cx), AlMap{});
    const auto rev = al_reverse(us0);
    const auto top = al_fx_sub(xa_list_len(us0), int64_t{1});
    const auto vi = xa_air_opt_licm_victims(
      rev,
      top,
      al_sym("fp"),
      fpx,
      opt,
      need,
      valtbl,
      xa_air_opt_licm_victims(rev, top, al_sym("gp"), gpx, opt, need, valtbl, AlMap{})
    );
    if (al_len(vi) == int64_t{0}) {
      return us0;
    } else {
      return xa_air_opt_licm_drop_idx(us0, int64_t{0}, vi, AlMap{}, nullptr);
    }
  }
}

/// Names read (resolved through `msub`) by the staying instructions and terminators of the non-cold body blocks.
[[nodiscard]] AlVal xa_air_opt_licm_loop_reads(auto bids, auto bm, auto hs, auto msub, auto blocks, auto acc) {
  if (al_is_null(bids)) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, al_head(bids));
    const auto insts = al_get(bm, al_head(bids));
    const auto term = xa_air_blk_term(blk);
    return xa_air_opt_licm_loop_reads(
      al_tail(bids),
      bm,
      hs,
      msub,
      blocks,
      [&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) {
          return acc;
        } else {
          return xa_air_opt_licm_lv_add_uses(
            al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_term_vars(xa_air_term_args(term), nullptr); }),
            msub,
            xa_air_opt_licm_reads_insts(insts, int64_t{0}, al_len(insts), hs, msub, acc),
            AlMap{}
          );
        }
      }()
    );
  }
}

/// Adds the names read by a block's staying instructions to `acc`.
[[nodiscard]] AlVal xa_air_opt_licm_reads_insts(auto insts, int64_t i, int64_t n, auto hs, auto msub, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_licm_reads_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      hs,
      msub,
      [&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_moved_p(ins, hs))) {
          return acc;
        } else {
          return xa_air_opt_licm_lv_add_uses(
            xa_air_opt_licm_term_vars(xa_air_inst_args(ins), nullptr),
            msub,
            acc,
            AlMap{}
          );
        }
      }()
    );
  }
}

/// The merge map of this loop's duplicates (`subst`) layered over the function-wide one.
[[nodiscard]] AlVal xa_air_opt_licm_merge_subst(auto subst, auto merged) {
  if (al_len(subst) == int64_t{0}) {
    return merged;
  } else {
    return xa_air_opt_licm_merge_subst_loop(al_map_keys(subst), subst, merged);
  }
}

/// Tail-recursive key loop backing xa-air-opt-licm-merge-subst.
[[nodiscard]] AlVal xa_air_opt_licm_merge_subst_loop(auto ks, auto subst, auto m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xa_air_opt_licm_merge_subst_loop(
      al_tail(ks),
      subst,
      al_put(m, al_head(ks), al_get(subst, al_head(ks)))
    );
  }
}

/// True when an operand is `(var name)`.
[[nodiscard]] AlVal xa_air_opt_licm_sink_var_is_p(auto op, auto name) {
  return (al_eq(xa_air_v_op_tag(op), al_sym("var")) && al_equal(xa_air_v_op_arg1(op), name));
}

/// True when an operand is the integer immediate `(i k)`.
[[nodiscard]] AlVal xa_air_opt_licm_sink_imm_is_p(auto op, auto k) {
  return (al_eq(xa_air_v_op_tag(op), al_sym("imm-i")) && al_equal(xa_air_v_op_arg1(op), k));
}

/// Single destination `(name type ...)` of an instruction, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_sink_dst(auto ins) {
  const auto ds = xa_air_inst_dsts(ins);
  if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
    return al_head(ds);
  } else {
    return nullptr;
  }
}

/// Box triple starting at insts[j] (see the section header): returns `(R . P)`, the box and its raw pointer, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_sink_box_at(std::vector<AlVal> insts, int64_t j, int64_t n) {
  const auto a = al_if((al_fx_add(j, int64_t{3}) > n), [&]() { return nullptr; }, [&]() { return al_vec_ref(insts, j); });
  const auto ad = al_if(al_is_null(a), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_sink_dst(a); });
  const auto aa = al_if(al_is_null(ad), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(a); });
  if (!((!al_is_null(ad)) &&
    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(a)), "l.alloc") &&
    al_equal(al_str(xa_air_v_dst_type(ad)), "ptr") &&
    al_is_null(xa_air_inst_facts(a)) &&
    (xa_list_len(aa) == int64_t{2}) &&
    al_truthy(xa_air_opt_licm_sink_imm_is_p(al_head(aa), int64_t{16})) &&
    al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, aa), int64_t{4312})))) {
    return nullptr;
  } else {
    const auto p = xa_air_v_dst_name(ad);
    const auto s = al_vec_ref(insts, al_fx_add(j, int64_t{1}));
    const auto sa = xa_air_inst_args(s);
    const auto tg = al_vec_ref(insts, al_fx_add(j, int64_t{2}));
    const auto td = xa_air_opt_licm_sink_dst(tg);
    const auto ta = xa_air_inst_args(tg);
    if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(s)), "l.store") &&
      al_is_null(xa_air_inst_dsts(s)) &&
      (xa_list_len(sa) == int64_t{4}) &&
      al_eq(xa_air_v_op_tag(al_head(sa)), al_sym("imm-type")) &&
      al_equal(al_str(xa_air_v_op_arg1(al_head(sa))), "f64") &&
      al_truthy(xa_air_opt_licm_sink_var_is_p(al_nth(int64_t{1}, sa), p)) &&
      al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{2}, sa), int64_t{8})) &&
      (!al_is_null(td)) &&
      al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tg)), "l.tag") &&
      al_equal(al_str(xa_air_v_dst_type(td)), "val") &&
      (xa_list_len(ta) == int64_t{2}) &&
      al_truthy(xa_air_opt_licm_sink_var_is_p(al_head(ta), p)) &&
      al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{1}, ta), int64_t{5}))) {
      return al_cons(xa_air_v_dst_name(td), p);
    } else {
      return nullptr;
    }
  }
}

/// True for an op that opens, closes or dispatches a region the sinking pass must not cross (`h.case`, catch, arena).
[[nodiscard]] AlVal xa_air_opt_licm_sink_bad_op_p(auto opstr) {
  return (al_string_eq_at(opstr, int64_t{0}, "h.case") ||
    al_string_eq_at(opstr, int64_t{0}, "h.catch") ||
    al_string_eq_at(opstr, int64_t{0}, "h.arena"));
}

/// Adds every `ptr`-typed destination of dsts to pm (name -> defining block b).
[[nodiscard]] AlVal xa_air_opt_licm_sink_pdefs(auto dsts, int64_t b, auto pm) {
  if (!al_is_pair(dsts)) {
    return pm;
  } else if (al_equal(al_str(xa_air_v_dst_type(al_head(dsts))), "ptr")) {
    return xa_air_opt_licm_sink_pdefs(
      al_tail(dsts),
      b,
      al_put(pm, xa_air_v_dst_name(al_head(dsts)), b)
    );
  } else {
    return xa_air_opt_licm_sink_pdefs(al_tail(dsts), b, pm);
  }
}

/// Scan of insts[i..n) of block b; st = `(cands bad pm)`: prepends `(R P b j)` for each box triple to cands, records
/// `ptr` definitions in pm, and sets bad on a region op or a `young` fact.
[[nodiscard]] AlVal xa_air_opt_licm_sink_scan_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto st) {
  if ((i >= n) || al_truthy(al_nth(int64_t{1}, st))) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto opstr = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    const auto bx = al_if(al_truthy(xa_air_opt_licm_sink_alloc_op_p(opstr)), [&]() { return xa_air_opt_licm_sink_box_at(insts, i, n); }, [&]() { return nullptr; });
    return xa_air_opt_licm_sink_scan_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      al_list(
        al_if(al_is_null(bx), [&]() { return al_nth(int64_t{0}, st); }, [&]() { return al_cons(al_list(al_head(bx), al_tail(bx), b, i), al_nth(int64_t{0}, st)); }),
        al_or(
          al_and(
            (al_len(opstr) > int64_t{2}),
            [&]() -> AlVal {
              return al_and(
                (al_at_c<0>(opstr) == int64_t{104}),
                [&]() -> AlVal {
                  return xa_air_opt_licm_sink_bad_op_p(opstr);
                }
              );
            }
          ),
          [&]() -> AlVal {
            return xa_air_opt_licm_tag_p(xa_air_inst_facts(ins), "young");
          }
        ),
        xa_air_opt_licm_sink_pdefs(xa_air_inst_dsts(ins), b, al_nth(int64_t{2}, st))
      )
    );
  }
}

/// True for the `l.alloc` opcode, tested by length and third character before the string comparison.
[[nodiscard]] AlVal xa_air_opt_licm_sink_alloc_op_p(auto opstr) {
  return ((al_len(opstr) == int64_t{7}) &&
    (al_at_c<2>(opstr) == int64_t{97}) &&
    al_equal(opstr, "l.alloc"));
}

/// True when insts[i..n) hold a box triple (see xa-air-opt-licm-sink-box-at).
[[nodiscard]] AlVal xa_air_opt_licm_sink_has_box_insts_p(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_sink_alloc_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))))) &&
    (!(al_is_null(xa_air_opt_licm_sink_box_at(insts, i, n))))) {
    return true;
  } else {
    return xa_air_opt_licm_sink_has_box_insts_p(insts, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when some block of blocks[b..nb) holds a box triple: the cheap gate before the full scan.
[[nodiscard]] AlVal xa_air_opt_licm_sink_has_box_p(std::vector<AlVal> blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_licm_sink_has_box_insts_p(insts, int64_t{0}, al_len(insts));
  }())) {
    return true;
  } else {
    return xa_air_opt_licm_sink_has_box_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when a parameter list carries a `young` fact.
[[nodiscard]] AlVal xa_air_opt_licm_sink_young_params_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_tag_p(xa_air_v_param_facts(al_head(ps)), "young"))) {
    return true;
  } else {
    return xa_air_opt_licm_sink_young_params_p(al_tail(ps));
  }
}

/// Function-wide scan of blocks[b..nb) (see xa-air-opt-licm-sink-scan-insts); block parameters add `ptr`
/// definitions and `young` facts.
[[nodiscard]] AlVal xa_air_opt_licm_sink_scan(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto st) {
  if ((b >= nb) || al_truthy(al_nth(int64_t{1}, st))) {
    return st;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto insts = xa_air_blk_insts(blk);
    const auto st1 = al_list(
      al_nth(int64_t{0}, st),
      xa_air_opt_licm_sink_young_params_p(ps),
      xa_air_opt_licm_sink_pdefs(ps, b, al_nth(int64_t{2}, st))
    );
    return xa_air_opt_licm_sink_scan(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_opt_licm_sink_scan_insts(insts, int64_t{0}, al_len(insts), b, st1)
    );
  }
}

/// Operands naming the referents of the `len-of` facts of a fact list, prepended to acc.
[[nodiscard]] AlVal xa_air_opt_licm_sink_fact_ops(auto facts, auto acc) {
  if (!al_is_pair(facts)) {
    return acc;
  } else if (al_is_pair(al_head(facts)) &&
    al_equal(al_str(al_head(al_head(facts))), "len-of") &&
    al_is_pair(al_tail(al_head(facts)))) {
    return xa_air_opt_licm_sink_fact_ops(
      al_tail(facts),
      al_cons(al_list(al_sym("var"), al_nth(int64_t{1}, al_head(facts))), acc)
    );
  } else {
    return xa_air_opt_licm_sink_fact_ops(al_tail(facts), acc);
  }
}

/// Records the reads in block b of the names of `want` among operands ops (nested `blk-ref` and `sw-arm` arguments
/// included) into um (name -> list of reading blocks), and flags a `ptr` of pm read outside its defining block.
/// Returns `(um . bad)`.
[[nodiscard]] AlVal xa_air_opt_licm_sink_ops(auto ops, int64_t b, auto want, auto pm, auto um, auto bad) {
  if (al_is_null(ops)) {
    return al_cons(um, bad);
  } else {
    const auto op = al_head(ops);
    if (!al_is_pair(op)) {
      return xa_air_opt_licm_sink_ops(al_tail(ops), b, want, pm, um, bad);
    } else if (al_eq(al_head(op), al_sym("var"))) {
      const auto v = al_nth(int64_t{1}, op);
      return xa_air_opt_licm_sink_ops(
        al_tail(ops),
        b,
        want,
        pm,
        al_if(al_has(want, v), [&]() { return al_put(um, v, al_cons(b, al_get(um, v))); }, [&]() { return um; }),
        al_or(bad, [&]() -> AlVal { return (al_has(pm, v) && (!(al_equal(al_get(pm, v), b)))); })
      );
    } else if (al_eq(al_head(op), al_sym("blk-ref"))) {
      return xa_air_opt_licm_sink_ops(
        xa_rev_prepend(al_nth(int64_t{2}, op), al_tail(ops)),
        b,
        want,
        pm,
        um,
        bad
      );
    } else if (al_eq(al_head(op), al_sym("sw-arm"))) {
      return xa_air_opt_licm_sink_ops(
        al_cons(al_nth(int64_t{2}, op), al_tail(ops)),
        b,
        want,
        pm,
        um,
        bad
      );
    } else {
      return xa_air_opt_licm_sink_ops(al_tail(ops), b, want, pm, um, bad);
    }
  }
}

/// xa-air-opt-licm-sink-ops over the operands and `len-of` facts of insts[i..n) of block b; st = `(um . bad)`.
[[nodiscard]] AlVal xa_air_opt_licm_sink_use_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto want, auto pm, auto st) {
  if ((i >= n) || al_truthy(al_tail(st))) {
    return st;
  } else {
    const auto ins = al_vec_ref(insts, i);
    return xa_air_opt_licm_sink_use_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      want,
      pm,
      xa_air_opt_licm_sink_ops(
        xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(ins), xa_air_inst_args(ins)),
        b,
        want,
        pm,
        al_head(st),
        nullptr
      )
    );
  }
}

/// Reads of the `want` names over every block's parameter facts, instructions and terminator; st = `(um . bad)`.
[[nodiscard]] AlVal xa_air_opt_licm_sink_uses(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto want, auto pm, auto st) {
  if ((b >= nb) || al_truthy(al_tail(st))) {
    return st;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    const auto term = xa_air_blk_term(blk);
    const auto st1 = xa_air_opt_licm_sink_use_insts(
      insts,
      int64_t{0},
      al_len(insts),
      b,
      want,
      pm,
      xa_air_opt_licm_sink_ops(
        xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), nullptr),
        b,
        want,
        pm,
        al_head(st),
        nullptr
      )
    );
    const auto st2 = al_if((al_truthy(al_tail(st1)) || al_is_null(term)), [&]() { return st1; }, [&]() { return xa_air_opt_licm_sink_ops(xa_air_term_args(term), b, want, pm, al_head(st1), nullptr); });
    return xa_air_opt_licm_sink_uses(blocks, al_fx_add(b, int64_t{1}), nb, want, pm, st2);
  }
}

/// Operands naming the `len-of` referents of a parameter list's facts, prepended to acc.
[[nodiscard]] AlVal xa_air_opt_licm_sink_pfact_ops(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return acc;
  } else {
    return xa_air_opt_licm_sink_pfact_ops(
      al_tail(ps),
      xa_air_opt_licm_sink_fact_ops(xa_air_v_param_facts(al_head(ps)), acc)
    );
  }
}

/// Nearest common dominator of block d and the blocks of us (all reachable), or -1.
[[nodiscard]] int64_t xa_air_opt_licm_sink_nca(int64_t d, auto us, auto idom, auto rn, int64_t fuel) {
  if (al_is_null(us) || (d < int64_t{0})) {
    return d;
  } else if (al_is_null(xa_air_opt_rn_get(rn, al_head(us)))) {
    return int64_t{-1};
  } else {
    return xa_air_opt_licm_sink_nca(
      xa_air_opt_jt_isect(d, al_head(us), idom, rn, fuel),
      al_tail(us),
      idom,
      rn,
      fuel
    );
  }
}

/// True when a worklist walk over successors from wl reaches block d without entering block b: some cycle through d
/// avoids b.
[[nodiscard]] AlVal xa_air_opt_licm_sink_cyc_p(auto wl, int64_t d, int64_t b, auto seen, std::vector<AlVal> blocks, auto blkidx) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if (al_head(wl) == d) {
    return true;
  } else if ((al_head(wl) == b) || al_has(seen, al_head(wl))) {
    return xa_air_opt_licm_sink_cyc_p(al_tail(wl), d, b, seen, blocks, blkidx);
  } else {
    return xa_air_opt_licm_sink_cyc_p(
      xa_rev_prepend(
        xa_air_opt_blk_succs_opt(al_vec_ref(blocks, al_head(wl)), blkidx, nullptr),
        al_tail(wl)
      ),
      d,
      b,
      al_put(seen, al_head(wl), true),
      blocks,
      blkidx
    );
  }
}

/// Sink target of box candidate c = `(R P b j)` under the use map um: the nearest common dominator D of R's reading
/// blocks when P has exactly its store and tag reads, D lies strictly below b, D can take the box at its top (no raw
/// pointer bits live there: D is not in the set unsafe, see xa-air-pwf-gc-unsafe), some hot path from b avoids
/// D, and every cycle through D passes through b; else -1.
[[nodiscard]] int64_t xa_air_opt_licm_sink_target(auto c, auto um, auto idom, auto rn, std::vector<AlVal> blocks, auto blkidx, int64_t fuel, auto unsafe) {
  const auto us = al_get(um, al_nth(int64_t{0}, c));
  const auto b = al_nth(int64_t{2}, c);
  const auto d = [&]() -> AlVal {
    if (al_is_null(us) ||
      (!(al_truthy(xa_air_opt_licm_sink_ptr_ok_p(c, um)))) ||
      al_is_null(xa_air_opt_rn_get(rn, al_head(us)))) {
      return int64_t{-1};
    } else {
      return xa_air_opt_licm_sink_nca(al_head(us), al_tail(us), idom, rn, fuel);
    }
  }();
  if ((d < int64_t{0}) || (d == b) || al_is_null(xa_air_opt_rn_get(rn, b)) || al_has(unsafe, d)) {
    return int64_t{-1};
  } else if (!(al_truthy(xa_air_opt_jt_dom_p(b, d, idom, fuel)))) {
    return int64_t{-1};
  } else if (!(al_truthy(xa_air_opt_licm_sink_entry_ok_p(al_vec_ref(blocks, d), al_nth(int64_t{0}, c))))) {
    return int64_t{-1};
  } else if (!(al_truthy(xa_air_opt_licm_sink_avoid_p(
    xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, nullptr),
    d,
    b,
    AlMap{},
    blocks,
    blkidx
  )))) {
    return int64_t{-1};
  } else if (al_truthy(xa_air_opt_licm_sink_cyc_p(
    xa_air_opt_blk_succs_opt(al_vec_ref(blocks, d), blkidx, nullptr),
    d,
    b,
    AlMap{},
    blocks,
    blkidx
  ))) {
    return int64_t{-1};
  } else {
    return d;
  }
}

/// True when the raw pointer of candidate c has exactly its two reads (the store and the tag), both in c's block.
[[nodiscard]] AlVal xa_air_opt_licm_sink_ptr_ok_p(auto c, auto um) {
  const auto pu = al_get(um, al_nth(int64_t{1}, c));
  return ((xa_list_len(pu) == int64_t{2}) &&
    (al_head(pu) == al_nth(int64_t{2}, c)) &&
    (al_nth(int64_t{1}, pu) == al_nth(int64_t{2}, c)));
}

/// True when block blk can receive box r at its top: no parameter fact and no instruction of its pinned `h.refine`
/// prefix reads r (the triple goes after that prefix).
[[nodiscard]] AlVal xa_air_opt_licm_sink_entry_ok_p(auto blk, auto r) {
  const auto insts = xa_air_blk_insts(blk);
  const auto k = xa_air_opt_licm_sink_pfx(insts, int64_t{0}, al_len(insts));
  const auto w = al_put(AlMap{}, r, true);
  return (al_is_null(al_get(al_head(xa_air_opt_licm_sink_ops(
      xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), nullptr),
      int64_t{0},
      w,
      AlMap{},
      AlMap{},
      nullptr
    )), r)) &&
    al_is_null(al_get(al_head(xa_air_opt_licm_sink_use_insts(
      insts,
      int64_t{0},
      k,
      int64_t{0},
      w,
      AlMap{},
      al_cons(AlMap{}, nullptr)
    )), r)));
}

/// True when some hot path from the successors wl of block b avoids block d and either returns to b or leaves the
/// function through a `ret` or tail call: only then does moving b's box into d save allocations. `cold` blocks and
/// paths ending in a trap do not count, since they rarely run; when every hot path from b passes through d, the box
/// is still made on (nearly) every run of b, and moving it would only reorder the code.
[[nodiscard]] AlVal xa_air_opt_licm_sink_avoid_p(auto wl, int64_t d, int64_t b, auto seen, std::vector<AlVal> blocks, auto blkidx) {
  if (al_is_null(wl)) {
    return nullptr;
  } else if (al_head(wl) == b) {
    return true;
  } else if ((al_head(wl) == d) || al_has(seen, al_head(wl))) {
    return xa_air_opt_licm_sink_avoid_p(al_tail(wl), d, b, seen, blocks, blkidx);
  } else {
    const auto blk = al_vec_ref(blocks, al_head(wl));
    const auto ss = al_if(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")), [&]() { return nullptr; }, [&]() { return xa_air_opt_blk_succs_opt(blk, blkidx, nullptr); });
    if (al_is_null(ss) &&
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")))) &&
      al_truthy(xa_air_opt_licm_sink_ret_p(blk))) {
      return true;
    } else {
      return xa_air_opt_licm_sink_avoid_p(
        xa_rev_prepend(ss, al_tail(wl)),
        d,
        b,
        al_put(seen, al_head(wl), true),
        blocks,
        blkidx
      );
    }
  }
}

/// True when a block leaves the function normally (`ret` or a tail call), not through a trap.
[[nodiscard]] AlVal xa_air_opt_licm_sink_ret_p(auto blk) {
  const auto term = xa_air_blk_term(blk);
  const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
  return (al_equal(top, "ret") || al_string_eq_at(top, int64_t{0}, "tailcall"));
}

/// rm (block -> index -> count of instructions removed from that index) with n instructions removed at block b, index i.
[[nodiscard]] AlVal xa_air_opt_licm_sink_rm_add(auto rm, int64_t b, int64_t i, int64_t n) {
  return al_put(rm, b, al_put([&]() -> AlVal {
    const auto bm = al_get(rm, b);
    if (al_is_null(bm)) {
      return AlMap{};
    } else {
      return bm;
    }
  }(), i, n));
}

/// Targets of the candidates, in order: `(c . d)` with d the block c's box moves to, -2 when the box is deleted (each
/// of its reads is a forwarded unboxing read, set fw, or it has none) and -1 when it stays.
[[nodiscard]] AlVal xa_air_opt_licm_sink_targets(auto cands, auto um, auto fw, auto idom, auto rn, std::vector<AlVal> blocks, auto blkidx, int64_t fuel, auto unsafe, auto acc) {
  if (al_is_null(cands)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cands);
    const auto r = al_nth(int64_t{0}, c);
    const auto d = [&]() -> AlVal {
      if ((al_has(fw, r) || al_is_null(al_get(um, r))) &&
        al_truthy(xa_air_opt_licm_sink_ptr_ok_p(c, um))) {
        return int64_t{-2};
      } else if (al_has(fw, r)) {
        return int64_t{-1};
      } else {
        return xa_air_opt_licm_sink_target(c, um, idom, rn, blocks, blkidx, fuel, unsafe);
      }
    }();
    return xa_air_opt_licm_sink_targets(
      al_tail(cands),
      um,
      fw,
      idom,
      rn,
      blocks,
      blkidx,
      fuel,
      unsafe,
      al_cons(al_cons(c, d), acc)
    );
  }
}

/// Allocation index -> batch leader index of the coalesced allocation runs of insts (xa-air-opt-l-scan-coalesce): the
/// allocations of one batch share one heap-limit check. An allocation outside every batch has no entry.
[[nodiscard]] AlVal xa_air_opt_licm_sink_leaders(std::vector<AlVal> insts) {
  const auto n = al_len(insts);
  return xa_air_opt_licm_sink_leaders_loop(
    int64_t{0},
    n,
    xa_air_opt_l_scan_coalesce(
      insts,
      int64_t{0},
      n,
      int64_t{-1},
      nullptr,
      int64_t{0},
      nullptr
    ),
    int64_t{-1},
    AlMap{}
  );
}

/// Tail-recursive walk backing xa-air-opt-licm-sink-leaders over the batch map bm (leader -> size, follower -> member).
[[nodiscard]] AlVal xa_air_opt_licm_sink_leaders_loop(int64_t i, int64_t n, auto bm, int64_t ld, auto acc) {
  const auto v = al_if((al_is_null(bm) || (i >= n)), [&]() { return nullptr; }, [&]() { return al_get(bm, i); });
  if (i >= n) {
    return acc;
  } else if (al_is_null(v)) {
    return xa_air_opt_licm_sink_leaders_loop(al_fx_add(i, int64_t{1}), n, bm, ld, acc);
  } else if (al_eq(v, al_sym("member"))) {
    return xa_air_opt_licm_sink_leaders_loop(
      al_fx_add(i, int64_t{1}),
      n,
      bm,
      ld,
      al_put(acc, i, ld)
    );
  } else {
    return xa_air_opt_licm_sink_leaders_loop(al_fx_add(i, int64_t{1}), n, bm, i, al_put(acc, i, i));
  }
}

/// Per-block maps of the targets tg: `(tm . lms)`, tm block -> allocation index -> target and lms block -> batch
/// leaders (xa-air-opt-licm-sink-leaders).
[[nodiscard]] AlVal xa_air_opt_licm_sink_tmaps(auto tg, std::vector<AlVal> blocks, auto tm, auto lms) {
  if (al_is_null(tg)) {
    return al_cons(tm, lms);
  } else {
    const auto c = al_head(al_head(tg));
    const auto b = al_nth(int64_t{2}, c);
    const auto bm = al_get(tm, b);
    return xa_air_opt_licm_sink_tmaps(
      al_tail(tg),
      blocks,
      al_put(tm, b, al_put(al_if(al_is_null(bm), [&]() { return AlMap{}; }, [&]() { return bm; }), al_nth(int64_t{3}, c), al_tail(al_head(tg)))),
      al_if(al_has(lms, b), [&]() { return lms; }, [&]() { return al_put(lms, b, xa_air_opt_licm_sink_leaders(xa_air_blk_insts(al_vec_ref(blocks, b)))); })
    );
  }
}

/// Allocation indices among ks whose batch leader in lm is ld, prepended to acc.
[[nodiscard]] AlVal xa_air_opt_licm_sink_batch_of(auto ks, auto lm, int64_t ld, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_get(lm, al_head(ks)) == ld) {
    return xa_air_opt_licm_sink_batch_of(al_tail(ks), lm, ld, al_cons(al_head(ks), acc));
  } else {
    return xa_air_opt_licm_sink_batch_of(al_tail(ks), lm, ld, acc);
  }
}

/// True when every allocation index of ks is a candidate box that is deleted or also moves to d (index -> target map bt).
[[nodiscard]] AlVal xa_air_opt_licm_sink_batch_with_p(auto ks, int64_t d, auto bt) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto x = al_get(bt, al_head(ks));
    return ((!al_is_null(x)) && ((x == d) || (x == int64_t{-2})));
  }())) {
    return xa_air_opt_licm_sink_batch_with_p(al_tail(ks), d, bt);
  } else {
    return nullptr;
  }
}

/// True when block d surely runs less often than block b: d is `cold`, ends in a trap, or lies off every cycle while b
/// is on one (a loop exit; every cycle through d would pass through b).
[[nodiscard]] AlVal xa_air_opt_licm_sink_colder_p(int64_t b, int64_t d, std::vector<AlVal> blocks, auto blkidx) {
  const auto blk = al_vec_ref(blocks, d);
  return al_or(
    xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"),
    [&]() -> AlVal {
      return al_or(
        (al_is_null(xa_air_opt_blk_succs_opt(blk, blkidx, nullptr)) &&
          (!al_truthy(xa_air_opt_licm_sink_ret_p(blk)))),
        [&]() -> AlVal {
          return al_and(
            xa_air_opt_licm_sink_cyc_p(
              xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, nullptr),
              b,
              int64_t{-1},
              AlMap{},
              blocks,
              blkidx
            ),
            [&]() -> AlVal {
              return (!(al_truthy(xa_air_opt_licm_sink_cyc_p(
                xa_air_opt_blk_succs_opt(blk, blkidx, nullptr),
                d,
                int64_t{-1},
                AlMap{},
                blocks,
                blkidx
              ))));
            }
          );
        }
      );
    }
  );
}

/// Batch rule for moving candidate c's box to d: kept when the box is not coalesced with another allocation of its
/// block (leaders lm), when d surely runs less often (xa-air-opt-licm-sink-colder-p), or when its whole batch is deleted
/// or moves to d (block target map bt). Otherwise the move would split the batch: the block keeps its heap-limit check
/// and d pays a second one on each run that still takes it.
[[nodiscard]] AlVal xa_air_opt_licm_sink_batch_ok_p(auto c, int64_t d, auto lm, auto bt, std::vector<AlVal> blocks, auto blkidx) {
  const auto ld = al_get(lm, al_nth(int64_t{3}, c));
  const auto ks = al_if(al_is_null(ld), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_sink_batch_of(al_map_keys(lm), lm, ld, nullptr); });
  return al_or(
    al_is_null(al_tail(ks)),
    [&]() -> AlVal {
      return al_or(
        xa_air_opt_licm_sink_colder_p(al_nth(int64_t{2}, c), d, blocks, blkidx),
        [&]() -> AlVal {
          return xa_air_opt_licm_sink_batch_with_p(ks, d, bt);
        }
      );
    }
  );
}

/// Plan of the moves and deletions over the targets tg: `(rm . ins)`, rm removing each moved or deleted triple (see
/// xa-air-opt-licm-sink-rm-add) and ins mapping each target block to its reversed list of arriving triples (allocation
/// marks stripped), in candidate order; tms = `(tm . lms)` from xa-air-opt-licm-sink-tmaps.
[[nodiscard]] AlVal xa_air_opt_licm_sink_plan(auto tg, auto tms, std::vector<AlVal> blocks, auto blkidx, auto rm, auto ins) {
  if (al_is_null(tg)) {
    return al_cons(rm, ins);
  } else {
    const auto c = al_head(al_head(tg));
    const auto d = al_tail(al_head(tg));
    const auto b = al_nth(int64_t{2}, c);
    const auto j = al_nth(int64_t{3}, c);
    if (d == int64_t{-2}) {
      return xa_air_opt_licm_sink_plan(
        al_tail(tg),
        tms,
        blocks,
        blkidx,
        xa_air_opt_licm_sink_rm_add(rm, b, j, int64_t{3}),
        ins
      );
    } else if ((d < int64_t{0}) ||
      (!(al_truthy(xa_air_opt_licm_sink_batch_ok_p(
        c,
        d,
        al_get(al_tail(tms), b),
        al_get(al_head(tms), b),
        blocks,
        blkidx
      ))))) {
      return xa_air_opt_licm_sink_plan(al_tail(tg), tms, blocks, blkidx, rm, ins);
    } else {
      const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
      const auto tri = al_list(
        xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, j)),
        al_vec_ref(insts, al_fx_add(j, int64_t{1})),
        al_vec_ref(insts, al_fx_add(j, int64_t{2}))
      );
      return xa_air_opt_licm_sink_plan(
        al_tail(tg),
        tms,
        blocks,
        blkidx,
        xa_air_opt_licm_sink_rm_add(rm, b, j, int64_t{3}),
        al_put(ins, d, al_cons(tri, al_get(ins, d)))
      );
    }
  }
}

/// Number of leading pinned instructions (such as `h.refine`) of insts[i..n).
[[nodiscard]] int64_t xa_air_opt_licm_sink_pfx(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if ((i < n) && al_truthy(xa_air_r1_pinned_inst_p(al_vec_ref(insts, i)))) {
    return xa_air_opt_licm_sink_pfx(insts, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// insts[i..n), reversed onto acc, without the instructions bm (index -> count) removes and with the triples tris (in
/// order) placed at index k (after the refinement prefix). Allocation marks are stripped for recoalescing.
[[nodiscard]] AlVal xa_air_opt_licm_sink_rw_insts(std::vector<AlVal> insts, int64_t i, int64_t n, auto bm, int64_t k, auto tris, auto acc) {
  const auto cnt = al_if((al_is_null(bm) || (i >= n)), [&]() { return nullptr; }, [&]() { return al_get(bm, i); });
  if (i == k) {
    return xa_air_opt_licm_sink_rw_insts(
      insts,
      i,
      n,
      bm,
      int64_t{-1},
      nullptr,
      xa_air_opt_licm_sink_push_tris(tris, acc)
    );
  } else if (i >= n) {
    return acc;
  } else if (!al_is_null(cnt)) {
    return xa_air_opt_licm_sink_rw_insts(insts, al_fx_add(i, cnt), n, bm, k, tris, acc);
  } else {
    return xa_air_opt_licm_sink_rw_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      bm,
      k,
      tris,
      al_cons(xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, i)), acc)
    );
  }
}

/// Prepends the instructions of the triples tris, in order, to the reversed list acc.
[[nodiscard]] AlVal xa_air_opt_licm_sink_push_tris(auto tris, auto acc) {
  if (al_is_null(tris)) {
    return acc;
  } else {
    const auto t3 = al_head(tris);
    return xa_air_opt_licm_sink_push_tris(
      al_tail(tris),
      al_cons(al_nth(int64_t{2}, t3), al_cons(al_nth(int64_t{1}, t3), al_cons(al_nth(int64_t{0}, t3), acc)))
    );
  }
}

/// Rewritten block: the instructions bm removes dropped, arriving triples placed after its refinement prefix, and its
/// allocation batches recomputed.
[[nodiscard]] AlVal xa_air_opt_licm_sink_rw_blk(auto blk, auto bm, auto tris) {
  const auto insts = xa_air_blk_insts(blk);
  const auto n = al_len(insts);
  const auto k = al_if(al_is_null(tris), [&]() { return int64_t{-1}; }, [&]() { return xa_air_opt_licm_sink_pfx(insts, int64_t{0}, n); });
  const auto ni = xa_air_list_to_vec(al_reverse(xa_air_opt_licm_sink_rw_insts(insts, int64_t{0}, n, bm, k, tris, nullptr)));
  return al_head(xa_air_opt_l_coalesce_blk(
    xa_air_mk_blk(
      xa_air_blk_id(blk),
      xa_air_blk_name(blk),
      xa_air_blk_params(blk),
      ni,
      xa_air_blk_term(blk),
      xa_air_blk_attrs(blk)
    )
  ));
}

/// Applies `(rm . ins)` to blocks[b..nb): only the blocks losing or gaining instructions change.
[[nodiscard]] AlVal xa_air_opt_licm_sink_apply(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto rm, auto ins, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto bm = al_get(rm, b);
    const auto tris = al_reverse(al_get(ins, b));
    return xa_air_opt_licm_sink_apply(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      rm,
      ins,
      al_cons(al_if(((!al_is_null(bm)) || (!al_is_null(tris))), [&]() { return xa_air_opt_licm_sink_rw_blk(blk, bm, tris); }, [&]() { return blk; }), acc)
    );
  }
}

/// Name set of the boxes and raw pointers of the candidates.
[[nodiscard]] AlVal xa_air_opt_licm_sink_want(auto cands, auto acc) {
  if (al_is_null(cands)) {
    return acc;
  } else {
    return xa_air_opt_licm_sink_want(
      al_tail(cands),
      al_put(al_put(acc, al_nth(int64_t{0}, al_head(cands)), true), al_nth(int64_t{1}, al_head(cands)), true)
    );
  }
}

/// Box -> raw payload operand map of the candidates whose stored value is an SSA variable.
[[nodiscard]] AlVal xa_air_opt_licm_sink_xmap(auto cands, std::vector<AlVal> blocks, auto acc) {
  if (al_is_null(cands)) {
    return acc;
  } else {
    const auto c = al_head(cands);
    const auto x = al_nth(int64_t{3}, xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{2}, c))), al_fx_add(al_nth(int64_t{3}, c), int64_t{1}))));
    return xa_air_opt_licm_sink_xmap(
      al_tail(cands),
      blocks,
      al_if(al_eq(xa_air_v_op_tag(x), al_sym("var")), [&]() { return al_put(acc, al_nth(int64_t{0}, c), x); }, [&]() { return acc; })
    );
  }
}

/// Box R of xm an instruction unboxes, `(= (U f64) (l.load (type f64) R (i 3)))` (or `l.load.imm`), or nil.
[[nodiscard]] AlVal xa_air_opt_licm_sink_unbox_of(auto ins, auto xm) {
  const auto ds = xa_air_opt_licm_sink_dst(ins);
  const auto args = al_if(al_is_null(ds), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ins); });
  const auto op = al_if(al_is_null(ds), [&]() { return ""; }, [&]() { return xa_air_opt_licm_opstr(xa_air_inst_op(ins)); });
  if ((al_equal(op, "l.load") || al_equal(op, "l.load.imm")) &&
    al_equal(al_str(xa_air_v_dst_type(ds)), "f64") &&
    (xa_list_len(args) == int64_t{3}) &&
    al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type")) &&
    al_equal(al_str(xa_air_v_op_arg1(al_head(args))), "f64") &&
    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, args)), al_sym("var")) &&
    al_truthy(xa_air_opt_licm_sink_imm_is_p(al_nth(int64_t{2}, args), int64_t{3})) &&
    al_has(xm, xa_air_v_op_arg1(al_nth(int64_t{1}, args)))) {
    return xa_air_v_op_arg1(al_nth(int64_t{1}, args));
  } else {
    return nullptr;
  }
}

/// Unboxing-read scan of insts[i..n) of block b: prepends `(R U b i)` to acc for each read U of a box R of xm.
[[nodiscard]] AlVal xa_air_opt_licm_sink_fwd_insts(std::vector<AlVal> insts, int64_t i, int64_t n, int64_t b, auto xm, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto r = xa_air_opt_licm_sink_unbox_of(ins, xm);
    return xa_air_opt_licm_sink_fwd_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      b,
      xm,
      al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_list(r, xa_air_v_dst_name(xa_air_opt_licm_sink_dst(ins)), b, i), acc); })
    );
  }
}

/// xa-air-opt-licm-sink-fwd-insts over blocks[b..nb).
[[nodiscard]] AlVal xa_air_opt_licm_sink_fwd(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto xm, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_opt_licm_sink_fwd(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xm,
      xa_air_opt_licm_sink_fwd_insts(insts, int64_t{0}, al_len(insts), b, xm, acc)
    );
  }
}

/// Number of reads of each box among the unboxing reads rs, as a box -> count map.
[[nodiscard]] AlVal xa_air_opt_licm_sink_fwd_counts(auto rs, auto acc) {
  if (al_is_null(rs)) {
    return acc;
  } else {
    return xa_air_opt_licm_sink_fwd_counts(
      al_tail(rs),
      al_put(acc, al_head(al_head(rs)), [&]() -> AlVal {
        const auto k = al_get(acc, al_head(al_head(rs)));
        if (al_is_null(k)) {
          return int64_t{1};
        } else {
          return al_fx_add(k, int64_t{1});
        }
      }())
    );
  }
}

/// Forwarding plan over the unboxing reads rs: `(fw subst rm)`. A box every read of which (per the use map um) is an
/// unboxing read joins fw; each of its reads is removed in rm and its result maps to the raw payload in subst (exact:
/// the box is immutable and holds those very bits), so the box itself becomes dead. A box with any other read keeps its
/// reads: forwarding them would only stretch the raw value's live range, across calls included.
[[nodiscard]] AlVal xa_air_opt_licm_sink_fwd_plan(auto rs, auto cnt, auto um, auto xm, auto st) {
  if (al_is_null(rs)) {
    return st;
  } else {
    const auto r = al_head(rs);
    const auto box = al_nth(int64_t{0}, r);
    return xa_air_opt_licm_sink_fwd_plan(
      al_tail(rs),
      cnt,
      um,
      xm,
      [&]() -> AlVal {
        if (al_get(cnt, box) == xa_list_len(al_get(um, box))) {
          return al_list(
            al_put(al_nth(int64_t{0}, st), box, true),
            al_put(al_nth(int64_t{1}, st), al_nth(int64_t{1}, r), al_get(xm, box)),
            xa_air_opt_licm_sink_rm_add(
              al_nth(int64_t{2}, st),
              al_nth(int64_t{2}, r),
              al_nth(int64_t{3}, r),
              int64_t{1}
            )
          );
        } else {
          return st;
        }
      }()
    );
  }
}

/// Candidates whose raw pointer has exactly its store and tag reads (xa-air-opt-licm-sink-ptr-ok-p) and whose payload
/// is not tainted: only such a box holds its payload for good and has no alias, so it may move, die or be forwarded.
[[nodiscard]] AlVal xa_air_opt_licm_sink_clean_cands(auto cands, auto um, auto tm, std::vector<AlVal> blocks, auto acc) {
  if (al_is_null(cands)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cands);
    const auto x = al_nth(int64_t{3}, xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, al_nth(int64_t{2}, c))), al_fx_add(al_nth(int64_t{3}, c), int64_t{1}))));
    return xa_air_opt_licm_sink_clean_cands(
      al_tail(cands),
      um,
      tm,
      blocks,
      [&]() -> AlVal {
        if (al_truthy(xa_air_opt_licm_sink_ptr_ok_p(c, um)) &&
          (!(al_truthy(xa_air_pwf_gc_tainted_opnd_p(x, tm))))) {
          return al_cons(c, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Analysis and rewrite of a function with box candidates (see the section header). Only clean candidates count
/// (xa-air-opt-licm-sink-clean-cands); memo edges that need not carry a box pass nil (xa-air-pwf-memo-run), then
/// xa-air-opt-licm-sink-finish forwards, deletes and moves boxes. No new allocation lands where raw pointer bits are
/// live (xa-air-pwf-gc-unsafe).
[[nodiscard]] AlVal xa_air_opt_licm_sink_run(auto fn, std::vector<AlVal> blocks0, int64_t nb, auto cands0, auto pm) {
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto us0 = xa_air_opt_licm_sink_uses(
    blocks0,
    int64_t{0},
    nb,
    xa_air_opt_licm_sink_want(cands0, AlMap{}),
    pm,
    al_cons(AlMap{}, nullptr)
  );
  if (al_truthy(al_tail(us0))) {
    return fn;
  } else {
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks0, blkidx);
    const auto tm = xa_air_pwf_gc_taint(
      blocks0,
      nb,
      xa_air_pwf_gc_np_blks(blocks0, int64_t{0}, nb, AlMap{}),
      valtbl,
      blkidx,
      AlMap{}
    );
    const auto unsafe = al_if((al_len(tm) == int64_t{0}), [&]() { return AlMap{}; }, [&]() { return xa_air_pwf_gc_unsafe(al_nth(int64_t{1}, pri), blocks0, blkidx, tm); });
    const auto cands = xa_air_opt_licm_sink_clean_cands(cands0, al_head(us0), tm, blocks0, nullptr);
    const auto blocks = al_if(al_is_null(cands), [&]() { return blocks0; }, [&]() { return xa_air_pwf_memo_run(blocks0, nb, cands, blkidx, valtbl, unsafe); });
    const auto us = [&]() -> AlVal {
      if (al_eq(blocks, blocks0)) {
        return us0;
      } else {
        return xa_air_opt_licm_sink_uses(
          blocks,
          int64_t{0},
          nb,
          xa_air_opt_licm_sink_want(cands, AlMap{}),
          pm,
          al_cons(AlMap{}, nullptr)
        );
      }
    }();
    if (al_is_null(cands) || al_truthy(al_tail(us))) {
      return fn;
    } else {
      return xa_air_opt_licm_sink_finish(
        fn,
        blocks,
        (!(al_eq(blocks, blocks0))),
        nb,
        cands,
        al_head(us),
        pri,
        unsafe
      );
    }
  }
}

/// Rewrite stage of xa-air-opt-licm-sink-run over blocks (memo edges already applied, memo-p when that changed
/// them) and the use map um: a box read only by unboxing reads is deleted with its reads forwarded to the raw payload
/// (xa-air-opt-licm-sink-fwd-plan), then the other boxes are deleted (no read) or moved. The rewrite is kept only when
/// every reachable use is still dominated by its definition (xa-air-opt-loop-fn-ok-p, a structural net).
[[nodiscard]] AlVal xa_air_opt_licm_sink_finish(auto fn, std::vector<AlVal> blocks, auto memo_p, int64_t nb, auto cands, auto um, auto pri, auto unsafe) {
  const auto blkidx = xa_air_fn_blkidx(fn);
  const auto xm = xa_air_opt_licm_sink_xmap(cands, blocks, AlMap{});
  const auto rs = xa_air_opt_licm_sink_fwd(blocks, int64_t{0}, nb, xm, nullptr);
  const auto fp = xa_air_opt_licm_sink_fwd_plan(
    rs,
    xa_air_opt_licm_sink_fwd_counts(rs, AlMap{}),
    um,
    xm,
    al_list(AlMap{}, AlMap{}, AlMap{})
  );
  const auto rn = xa_air_opt_build_rpo_num(al_nth(int64_t{1}, pri), int64_t{0}, AlMap{});
  const auto tg = xa_air_opt_licm_sink_targets(
    cands,
    um,
    al_nth(int64_t{0}, fp),
    al_nth(int64_t{2}, pri),
    rn,
    blocks,
    blkidx,
    al_fx_add(nb, int64_t{2}),
    unsafe,
    nullptr
  );
  const auto pl = xa_air_opt_licm_sink_plan(
    tg,
    xa_air_opt_licm_sink_tmaps(tg, blocks, AlMap{}, AlMap{}),
    blocks,
    blkidx,
    al_nth(int64_t{2}, fp),
    AlMap{}
  );
  if ((al_len(al_head(pl)) == int64_t{0}) && (!al_truthy(memo_p))) {
    return fn;
  } else {
    const auto nfn = xa_air_opt_rebuild_fn_bi(
      fn,
      xa_air_opt_apply_subst_blks(
        xa_air_opt_licm_sink_apply(blocks, int64_t{0}, nb, al_head(pl), al_tail(pl), nullptr),
        int64_t{0},
        nb,
        al_nth(int64_t{1}, fp),
        nullptr
      ),
      blkidx
    );
    if (al_truthy(xa_air_opt_loop_fn_ok_p(nfn))) {
      return nfn;
    } else {
      return fn;
    }
  }
}

/// Public cold-path `f64` box sinking over one function (see the section header): returns the rewritten function,
/// or fn itself when it is not `loop-opt`, has no box triple, or nothing changes.
[[nodiscard]] AlVal xa_air_opt_licm_sink_fn(auto fn) {
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto st = [&]() -> AlVal {
    if ((nb <= int64_t{1}) ||
      al_is_null(xa_air_fn_blkidx(fn)) ||
      (!(al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")))) ||
      (!(al_truthy(xa_air_opt_licm_sink_has_box_p(blocks, int64_t{0}, nb))))) {
      return nullptr;
    } else {
      return xa_air_opt_licm_sink_scan(blocks, int64_t{0}, nb, al_list(nullptr, nullptr, AlMap{}));
    }
  }();
  if (al_is_null(st) ||
    al_is_null(al_nth(int64_t{0}, st)) ||
    al_truthy(al_nth(int64_t{1}, st)) ||
    al_truthy(xa_air_opt_has_handler_p(blocks, int64_t{0}, nb))) {
    return fn;
  } else {
    return xa_air_opt_licm_sink_run(
      fn,
      blocks,
      nb,
      al_reverse(al_nth(int64_t{0}, st)),
      al_nth(int64_t{2}, st)
    );
  }
}

/// Self-test assertion: nil on pass, the check name on failure.
[[nodiscard]] AlVal xa_air_opt_licm_st_check(auto ok, auto name) {
  if (al_truthy(ok)) {
    return nullptr;
  } else {
    return name;
  }
}

/// Failing check names of a self-test result list, in order.
[[nodiscard]] AlVal xa_air_opt_licm_st_fails(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_head(xs))) {
    return xa_air_opt_licm_st_fails(al_tail(xs), acc);
  } else {
    return xa_air_opt_licm_st_fails(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Function record named `fname` in a module's function list, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_st_find_fn_loop(auto fns, auto fname) {
  if (al_is_null(fns)) {
    return nullptr;
  } else if (al_equal(xa_air_fn_name(al_head(fns)), fname)) {
    return al_head(fns);
  } else {
    return xa_air_opt_licm_st_find_fn_loop(al_tail(fns), fname);
  }
}

/// Function record named `fname` in an AIR module, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_st_find_fn(auto mod, auto fname) {
  return xa_air_opt_licm_st_find_fn_loop(xa_air_mod_funcs(mod), fname);
}

/// True when an instruction vector defines `dn`.
[[nodiscard]] AlVal xa_air_opt_licm_st_insts_def_p(auto insts, int64_t i, int64_t n, auto dn) {
  if (i >= n) {
    return nullptr;
  } else if (al_truthy(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(al_vec_ref(insts, i)), dn))) {
    return true;
  } else {
    return xa_air_opt_licm_st_insts_def_p(insts, al_fx_add(i, int64_t{1}), n, dn);
  }
}

/// Name of the block defining SSA value `dn` (parameter or instruction) among blocks `b..nb-1`, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_st_def_loop(auto blocks, int64_t b, int64_t nb, auto dn) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto insts = xa_air_blk_insts(blk);
    if (al_truthy(xa_air_opt_licm_param_has_p(xa_air_blk_params(blk), dn)) ||
      al_truthy(xa_air_opt_licm_st_insts_def_p(insts, int64_t{0}, al_len(insts), dn))) {
      return xa_air_blk_name(blk);
    } else {
      return xa_air_opt_licm_st_def_loop(blocks, al_fx_add(b, int64_t{1}), nb, dn);
    }
  }
}

/// Name of the block defining SSA value `dn` in a function, or nil.
[[nodiscard]] AlVal xa_air_opt_licm_st_def_blk(auto fn, auto dn) {
  const auto blocks = xa_air_fn_blocks(fn);
  return xa_air_opt_licm_st_def_loop(blocks, int64_t{0}, al_len(blocks), dn);
}

/// Positive fixtures: simple, entry-header, nested, constant-divisor, header-load and fixnum-bits hoisting.
[[nodiscard]] AlVal xa_air_opt_licm_st_pos_src() {
  return al_cat("  (func licm_simple ((n i64) (k i64)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((n i64) (k i64))\n", "      (= (k3 i64) (l.mul k (i 3)))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (kk i64) (l.mul k (i 7)))\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (t1 i64) (l.add kk k3))\n", "      (= (q5 i64) (l.sdiv t1 (i 5)))\n", "      (= (t2 i64) (l.add acc q5))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 t2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_entry ((i i64) (n i64) (a i64) (acc i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((i i64) (n i64) (a i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (a2 i64) (l.mul a a))\n", "      (= (a3 i64) (l.add a2 (i 5)))\n", "      (= (s i64) (l.add acc a3))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (entry i2 n a s)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_nested ((n i64) (m i64) (k i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((n i64) (m i64) (k i64))\n", "      (jump (oh (i 0) (i 0))))\n", "    (block oh ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c opre done))\n", "    (block opre ()\n", "      (jump (ih (i 0) acc)))\n", "    (block ih ((j i64) (acc2 i64)) (attrs loop-header)\n", "      (= (c2 b1) (l.lt j m))\n", "      (br c2 ibody olatch))\n", "    (block ibody ()\n", "      (= (kk i64) (l.mul k (i 9)))\n", "      (= (ik i64) (l.mul i kk))\n", "      (= (s i64) (l.add acc2 ik))\n", "      (= (j2 i64) (l.add j (i 1)))\n", "      (jump (ih j2 s)))\n", "    (block olatch ()\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (oh i2 acc2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_load ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (ln i64) (l.load (type i64) p (i 8)))\n", "      (= (q ptr) (l.ptr.add p (i 16)))\n", "      (= (c b1) (l.lt i ln))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (w i64) (l.load (type i64) q (i 0)))\n", "      (= (s i64) (l.add acc w))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 s)))\n", "    (block done ()\n", "      (ret acc)))\n");
}

/// Negative fixtures: guarded/zero division, loads across a store or call, missing preheader, GC-moved pointer bits.
[[nodiscard]] AlVal xa_air_opt_licm_st_neg_src() {
  return al_cat("  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n", "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n", "  (func licm_div ((n i64) (d i64)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((n i64) (d i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c chk done))\n", "    (block chk ()\n", "      (= (nz b1) (l.ne d (i 0)))\n", "      (br nz dv skip))\n", "    (block dv ()\n", "      (= (qd i64) (l.sdiv n d))\n", "      (= (q0 i64) (l.sdiv n (i 0)))\n", "      (= (s i64) (l.add qd q0))\n", "      (jump (lt s)))\n", "    (block skip ()\n", "      (jump (lt acc)))\n", "    (block lt ((a2 i64))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_store ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read write div))\n", "    (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (ln i64) (l.load (type i64) p (i 8)))\n", "      (= (c b1) (l.lt i ln))\n", "      (br c body done))\n", "    (block body ()\n", "      (l.store (type i64) p (i 8) i)\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n", "  (func licm_call ((x val) (fx val (fix)) (n i64)) -> (i64)\n", "    (attrs (effects read alloc move hp trap div))\n", "    (block entry ((x val) (fx val (fix)) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (ln i64) (l.load (type i64) x (i 7)))\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (xb i64) (l.val.bits x))\n", "      (= (xm i64) (l.and xb (i 4095)))\n", "      (= (fb i64) (l.val.bits fx))\n", "      (= (fm i64) (l.sar fb (i 3)))\n", "      (= (r val) (call helper x))\n", "      (= (s1 i64) (l.add acc xm))\n", "      (= (s2 i64) (l.add s1 fm))\n", "      (= (s i64) (l.add s2 ln))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 s)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_nopre ((n i64) (k i64) (f b1)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((n i64) (k i64) (f b1))\n", "      (br f a b))\n", "    (block a ()\n", "      (jump (hdr (i 0))))\n", "    (block b ()\n", "      (jump (hdr (i 1))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (kk i64) (l.mul k (i 7)))\n", "      (= (i2 i64) (l.add i kk))\n", "      (= (c b1) (l.lt i2 n))\n", "      (br c (hdr i2) done))\n", "    (block done ()\n", "      (ret i)))\n");
}

/// Round-2 regression fixtures: narrow divisors that truncate to zero, a hoisted `len-of` fact whose referent is a
/// free re-tag, and an all-immediate header load ahead of a variable header load.
[[nodiscard]] AlVal xa_air_opt_licm_st_r2_src() {
  return al_cat("  (func licm_divw ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (q8 i8) (l.sdiv x8 (i 256)))\n", "      (= (q16 i16) (l.udiv x16 (i 65536)))\n", "      (= (q32 i32) (l.srem x32 (i 4294967296)))\n", "      (= (q8n i8) (l.urem x8 (i -256)))\n", "      (= (q8ok i8) (l.sdiv x8 (i 3)))\n", "      (= (q64ok i64) (l.sdiv x64 (i 4294967296)))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n", "  (func licm_lenof ((x val) (k i64) (n i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((x val) (k i64) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (xb i64) (l.val.bits x))\n", "      (= (y i64) (l.and k (i 7)) (facts (len-of xb)))\n", "      (= (i2 i64) (l.add i y))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n", "  (func licm_ldimm ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (g i64) (l.load (type i64) (data licm_d) (i 0)))\n", "      (= (ln i64) (l.load (type i64) p (i 8)))\n", "      (= (c b1) (l.lt i ln))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2)))\n", "    (block done ()\n", "      (ret i)))\n");
}

/// Round-3 fixtures: `f64` constants moved on their own (and kept in loops with calls), merged duplicates, length
/// words of packed vectors and strings moved from body blocks (kept across hot calls and for non-length offsets), and
/// a register-pressure-bound loop whose optional length load stays.
[[nodiscard]] AlVal xa_air_opt_licm_st_r3_src() {
  return al_cat("  (func licm_fc ((n i64) (x f64)) -> (f64)\n", "    (attrs (effects div))\n", "    (block entry ((n i64) (x f64))\n", "      (jump (hdr (i 0) x)))\n", "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (a1 f64) (l.fmul acc k1))\n", "      (= (c2 b1) (l.lt i (i 7)))\n", "      (br c2 two (lt a1)))\n", "    (block two ()\n", "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (a2 f64) (l.fadd a1 k2))\n", "      (jump (lt a2)))\n", "    (block lt ((a3 f64))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a3)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_fc_call ((n i64) (v val) (x f64)) -> (f64)\n", "    (attrs (effects read alloc move hp trap div))\n", "    (block entry ((n i64) (v val) (x f64))\n", "      (jump (hdr (i 0) x)))\n", "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (kc f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (a1 f64) (l.fmul acc kc))\n", "      (= (r val) (call helper v))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a1)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_len ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (lv i64) (l.load (type i64) v (i 3)))\n", "      (= (ls i64) (l.load (type i64) s (i 6)))\n", "      (= (dw i64) (l.load (type i64) w (i 11)))\n", "      (= (t1 i64) (l.add lv ls))\n", "      (= (t2 i64) (l.add t1 dw))\n", "      (= (a2 i64) (l.add acc t2))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func licm_len_call ((v val ((kind f64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read alloc move hp trap div))\n", "    (block entry ((v val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (lc i64) (l.load (type i64) v (i 3)))\n", "      (= (r val) (call helper v))\n", "      (= (a2 i64) (l.add acc lc))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", xa_air_opt_licm_st_press_src());
}

/// A loop carrying nine `i64` values next to an invariant vector: its optional length load would push the GP pressure
/// past the cap (xa-air-opt-licm-gp-cap), so it stays in the body.
[[nodiscard]] AlVal xa_air_opt_licm_st_press_src() {
  return al_cat("  (func licm_press ((v val ((kind f64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n", "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (lp i64) (l.load (type i64) v (i 3)))\n", "      (= (b2 i64) (l.add b lp))\n", "      (= (c2 i64) (l.add c b))\n", "      (= (d2 i64) (l.add d c))\n", "      (= (e2 i64) (l.add e d))\n", "      (= (f2 i64) (l.add f e))\n", "      (= (g2 i64) (l.add g f))\n", "      (= (h2 i64) (l.add h g))\n", "      (= (j2 i64) (l.add j h))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n", "    (block done ()\n", "      (ret j)))\n");
}

/// Round-3 checks over the transformed module `m`.
[[nodiscard]] AlVal xa_air_opt_licm_st_r3_checks(auto m) {
  const auto fc = xa_air_opt_licm_st_find_fn(m, "licm_fc");
  return al_list(
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_fc", "k1", "entry"),
      "licm-fconst-hoisted"
    ),
    xa_air_opt_licm_st_check(
      ((!al_is_null(fc)) && al_is_null(xa_air_opt_licm_st_def_blk(fc, "k2"))),
      "licm-fconst-merged"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_fc_call", "kc", "body"),
      "licm-fconst-call-stays"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_len", "lv", "entry"),
      "licm-vlen-late"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_len", "ls", "entry"),
      "licm-slen-late"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_len", "dw", "body"),
      "licm-vdata-stays"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_len", "t1", "entry"),
      "licm-vlen-user"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_len_call", "lc", "body"),
      "licm-vlen-hot-call"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_press", "lp", "body"),
      "licm-budget-keeps"
    )
  );
}

/// Round-4 fixtures (budget drops and `len-of` facts): a moved instruction whose only link to a length load the
/// budget leaves in the loop is a `(len-of ..)` fact, once under register pressure and once in a loop over the size
/// bound; and an `f64` constant whose merged duplicate a moved addition reads, under FP pressure.
[[nodiscard]] AlVal xa_air_opt_licm_st_r4_src() {
  return al_cat("  (func licm_press_lenof ((v val ((kind string))) (k i64) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind string))) (k i64) (n i64))\n", "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n", "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (lp i64) (l.load (type i64) v (i 6)))\n", "      (= (y i64) (l.add k (i 7)) (facts (len-of lp)))\n", "      (= (b2 i64) (l.add b lp))\n", "      (= (c2 i64) (l.add c y))\n", "      (= (d2 i64) (l.add d c))\n", "      (= (e2 i64) (l.add e d))\n", "      (= (f2 i64) (l.add f e))\n", "      (= (g2 i64) (l.add g f))\n", "      (= (h2 i64) (l.add h g))\n", "      (= (j2 i64) (l.add j h))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n", "    (block done ()\n", "      (ret j)))\n", "  (func licm_big_lenof ((v val ((kind f64-vec))) (k i64) (n i64)) -> (i64)\n", "    (attrs (effects read div))\n", "    (block entry ((v val ((kind f64-vec))) (k i64) (n i64))\n", "      (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (lq i64) (l.load (type i64) v (i 3)))\n", "      (= (yq i64) (l.add k (i 7)) (facts (len-of lq)))\n", "      (= (a2 i64) (l.add acc yq))\n", "      (jump (c0)))\n", xa_air_opt_licm_st_chain(int64_t{0}, int64_t{65}, ""), "    (block c65 ()\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", xa_air_opt_licm_st_fdup_src());
}

/// Blocks `c<k>` .. `c<n-1>` of a straight chain, each jumping to the next (so `c<n>` closes it).
[[nodiscard]] AlVal xa_air_opt_licm_st_chain(int64_t k, int64_t n, auto acc) {
  if (k >= n) {
    return acc;
  } else {
    return xa_air_opt_licm_st_chain(
      al_fx_add(k, int64_t{1}),
      n,
      al_cat(acc, "    (block c", al_str(k), " ()\n      (jump (c", al_str(al_fx_add(k, int64_t{1})), ")))\n")
    );
  }
}

/// Nine `f64` values carried around a loop that reads a constant twice: once by itself, once through an invariant
/// addition; the merged constant is read by a moved instruction, so it is not an optional move.
[[nodiscard]] AlVal xa_air_opt_licm_st_fdup_src() {
  return al_cat("  (func licm_fdup ((x f64) (n i64)) -> (f64)\n", "    (attrs (effects div))\n", "    (block entry ((x f64) (n i64))\n", "      (jump (hdr (i 0) x x x x x x x x x)))\n", "    (block hdr ((i i64) (p0 f64) (p1 f64) (p2 f64) (p3 f64) (p4 f64) (p5 f64) (p6 f64) (p7 f64) (p8 f64))\n", "      (attrs loop-header)\n", "      (= (cc b1) (l.lt i n))\n", "      (br cc body done))\n", "    (block body ()\n", "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (q0 f64) (l.fmul p0 k1))\n", "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (fa f64) (l.fadd x k2))\n", "      (= (q1 f64) (l.fadd p1 fa))\n", "      (= (q2 f64) (l.fadd p2 p1))\n", "      (= (q3 f64) (l.fadd p3 p2))\n", "      (= (q4 f64) (l.fadd p4 p3))\n", "      (= (q5 f64) (l.fadd p5 p4))\n", "      (= (q6 f64) (l.fadd p6 p5))\n", "      (= (q7 f64) (l.fadd p7 p6))\n", "      (= (q8 f64) (l.fadd p8 p7))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 q0 q1 q2 q3 q4 q5 q6 q7 q8)))\n", "    (block done ()\n", "      (ret p8)))\n", xa_air_opt_licm_st_cstr_src());
}

/// Round-4 checks over the transformed module `m`.
[[nodiscard]] AlVal xa_air_opt_licm_st_r4_checks(auto m) {
  return al_list(
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_press_lenof", "lp", "body"),
      "licm-press-lenof-victim"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_press_lenof", "y", "body"),
      "licm-press-lenof-fact"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_big_lenof", "lq", "body"),
      "licm-big-lenof-stays"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_big_lenof", "yq", "body"),
      "licm-big-lenof-fact"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_fdup", "fa", "entry"),
      "licm-fdup-merged-need"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_cstr_ok", "b", "pre"),
      "licm-cstr-ok-hoists"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_cstr_both", "b", "body"),
      "licm-cstr-both-arms-stays"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_cstr_pre0", "b", "body"),
      "licm-cstr-pre0-stays"
    )
  );
}

/// AIR-L GVN fixtures for arithmetic: a duplicate untag in one block, a dominating add reused by a later block, a
/// duplicate kept across a call (raw bits die at a barrier), a pre-loop untag recomputed inside a loop and an untag a
/// `cold` block recomputes rather than stretching the hot one across the hot path.
[[nodiscard]] AlVal xa_air_opt_licm_st_gvn_src() {
  return al_cat("(air-module licm_gvn_st (attrs privileged)\n", "  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n", "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n", "  (func g_dup ((x i64) (f b1)) -> (i64)\n", "    (block entry ((x i64) (f b1))\n", "      (= (s1 i64) (l.sar x (i 3)))\n", "      (= (s2 i64) (l.sar x (i 3)))\n", "      (= (a1 i64) (l.add x (i 8)))\n", "      (= (m i64) (l.mul s1 s2))\n", "      (br f yes no))\n", "    (block yes ()\n", "      (= (a2 i64) (l.add x (i 8)))\n", "      (= (r1 i64) (l.add a2 m))\n", "      (ret r1))\n", "    (block no ()\n", "      (= (r2 i64) (l.add a1 m))\n", "      (ret r2)))\n", "  (func g_call ((x i64) (v val)) -> (i64)\n", "    (attrs (effects alloc move hp trap))\n", "    (block entry ((x i64) (v val))\n", "      (= (s1 i64) (l.shl x (i 3)))\n", "      (= (r val) (call helper v))\n", "      (= (s2 i64) (l.shl x (i 3)))\n", "      (= (tt i64) (l.add s1 s2))\n", "      (ret tt)))\n", "  (func g_loop ((x i64) (n i64)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((x i64) (n i64))\n", "      (= (s0 i64) (l.sar x (i 2)))\n", "      (jump (hdr (i 0) s0)))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n", "      (br c body done))\n", "    (block body ()\n", "      (= (s3 i64) (l.sar x (i 2)))\n", "      (= (a2 i64) (l.xor acc s3))\n", "      (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2)))\n", "    (block done ()\n", "      (ret acc)))\n", "  (func g_cold ((x i64) (f b1)) -> (i64)\n", "    (block entry ((x i64) (f b1))\n", "      (= (s1 i64) (l.sar x (i 3)))\n", "      (= (n1 i64) (l.neg x))\n", "      (= (f1 f64) (l.cvt.f64.i64 x))\n", "      (br f hot slow))\n", "    (block hot ()\n", "      (= (h1 i64) (l.cvt.i64.f64 f1))\n", "      (= (h2 i64) (l.add s1 n1))\n", "      (= (h3 i64) (l.add h2 h1))\n", "      (ret h3))\n", "    (block slow () (attrs cold)\n", "      (= (s2 i64) (l.sar x (i 3)))\n", "      (= (n2 i64) (l.neg x))\n", "      (= (f2 f64) (l.cvt.f64.i64 x))\n", "      (= (k2 i64) (l.cvt.i64.f64 f2))\n", "      (= (r1 i64) (l.add s2 n2))\n", "      (= (r i64) (l.add r1 k2))\n", "      (ret r))))\n");
}

/// Runs the GVN fixtures through the AIR-L pipeline: returns failing check names (nil on success).
[[nodiscard]] AlVal xa_air_opt_licm_gvn_selftest() {
  const auto pr = xa_air_parse_str(xa_air_opt_licm_st_gvn_src());
  const auto lr = al_if(al_truthy(xa_air_err_p(pr)), [&]() { return pr; }, [&]() { return xa_air_opt_l_mod(al_tail(pr)); });
  const auto m = al_if(al_truthy(xa_air_err_p(lr)), [&]() { return nullptr; }, [&]() { return al_tail(lr); });
  const auto v = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return al_head(xa_air_verify_mod_opts(m, true)); });
  const auto fd = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "g_dup"); });
  const auto fc = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "g_call"); });
  const auto fl = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "g_loop"); });
  const auto fk = al_if(al_is_null(m), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_st_find_fn(m, "g_cold"); });
  if (al_is_null(m)) {
    return al_list("gvn-arith-parse");
  } else {
    return xa_air_opt_licm_st_fails(
      al_list(
        xa_air_opt_licm_st_check((!al_is_null(v)), "gvn-arith-verify"),
        xa_air_opt_licm_st_check(
          ((!al_is_null(fd)) && (xa_air_opt_st_count_op(fd, "l.sar") == int64_t{1})),
          "gvn-arith-same-blk"
        ),
        xa_air_opt_licm_st_check(
          ((!al_is_null(fd)) && al_is_null(xa_air_opt_licm_st_def_blk(fd, "a2"))),
          "gvn-arith-dom"
        ),
        xa_air_opt_licm_st_check(
          ((!al_is_null(fc)) && (xa_air_opt_st_count_op(fc, "l.shl") == int64_t{2})),
          "gvn-arith-barrier"
        ),
        xa_air_opt_licm_st_check(
          ((!al_is_null(fl)) && (xa_air_opt_st_count_op(fl, "l.sar") == int64_t{2})),
          "gvn-arith-loop-hdr"
        ),
        xa_air_opt_licm_st_check(
          ((!al_is_null(fk)) && (xa_air_opt_st_count_op(fk, "l.sar") == int64_t{2})),
          "gvn-arith-cold"
        ),
        xa_air_opt_licm_st_check(
          ((!al_is_null(fk)) &&
            (xa_air_opt_st_count_op(fk, "l.neg") == int64_t{2}) &&
            (xa_air_opt_st_count_op(fk, "l.cvt.f64.i64") == int64_t{2})),
          "gvn-arith-cold-1arg"
        )
      ),
      nullptr
    );
  }
}

/// Parses, hoists and verifies the privileged fixture module, returning `(fn-or-nil verify-ok)` lookups by name.
[[nodiscard]] AlVal xa_air_opt_licm_st_mod() {
  const auto src = al_cat("(air-module licm_st (attrs privileged) (data licm_d string \"abcdefgh\")\n", al_cat(xa_air_opt_licm_st_pos_src(), al_cat(xa_air_opt_licm_st_neg_src(), al_cat(xa_air_opt_licm_st_r2_src(), al_cat(xa_air_opt_licm_st_r3_src(), al_cat(xa_air_opt_licm_st_r4_src(), ")\n"))))));
  const auto pr = xa_air_parse_str(src);
  if (al_truthy(xa_air_err_p(pr))) {
    return nullptr;
  } else {
    const auto m = xa_air_opt_licm_mod(al_tail(pr));
    const auto v0 = xa_air_verify_mod_opts(al_tail(pr), true);
    const auto v1 = xa_air_verify_mod_opts(m, true);
    return al_list(m, (!al_is_null(al_head(v0))), (!al_is_null(al_head(v1))));
  }
}

/// True when SSA value `dn` of function `fname` is defined in a block named `bname` (nil `bname`: any block 0).
[[nodiscard]] AlVal xa_air_opt_licm_st_at_p(auto m, auto fname, auto dn, auto bname) {
  const auto fn = xa_air_opt_licm_st_find_fn(m, fname);
  return ((!al_is_null(fn)) &&
    al_equal(xa_air_opt_licm_st_def_blk(fn, dn), al_if(al_is_null(bname), [&]() { return xa_air_blk_name(al_at_c<0>(xa_air_fn_blocks(fn))); }, [&]() { return bname; })));
}

/// Round-2 checks over the transformed module `m`: truncated-zero divisors stay, non-zero ones move, a `len-of`
/// referent moves with its user, and an immediate header load stays ordered before the variable load it precedes.
[[nodiscard]] AlVal xa_air_opt_licm_st_r2_checks(auto m) {
  return al_list(
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_divw", "q8", "body"),
      "licm-div-i8-256"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_divw", "q16", "body"),
      "licm-div-i16-65536"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_divw", "q32", "body"),
      "licm-div-i32-2^32"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_divw", "q8n", "body"),
      "licm-div-i8-neg256"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_divw", "q8ok", "entry"),
      "licm-div-i8-3"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_divw", "q64ok", "entry"),
      "licm-div-i64-2^32"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_lenof", "y", "entry"),
      "licm-lenof-user"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_lenof", "xb", "entry"),
      "licm-lenof-referent"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_ldimm", "g", "entry"),
      "licm-ldimm-kept"
    ),
    xa_air_opt_licm_st_check(
      xa_air_opt_licm_st_at_p(m, "licm_ldimm", "ln", "entry"),
      "licm-ldimm-next"
    )
  );
}

/// Runs the LICM self-test: positive hoists land in the expected preheaders, every negative stays put, and the
/// transformed module passes the privileged AIR verifier. Returns nil on success or a list of failing check names.
[[nodiscard]] AlVal xa_air_opt_licm_selftest() {
  const auto r = xa_air_opt_licm_st_mod();
  if (al_is_null(r)) {
    return al_list("licm-parse");
  } else {
    const auto m = al_nth(int64_t{0}, r);
    const auto entry_fn = xa_air_opt_licm_st_find_fn(m, "licm_entry");
    const auto checks = al_list(
      xa_air_opt_licm_st_check(al_nth(int64_t{1}, r), "licm-fixture-verify"),
      xa_air_opt_licm_st_check(al_nth(int64_t{2}, r), "licm-out-verify"),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_simple", "kk", "entry"),
        "licm-simple-kk"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_simple", "t1", "entry"),
        "licm-simple-t1"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_simple", "q5", "entry"),
        "licm-simple-div5"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_simple", "c", "hdr"),
        "licm-simple-b1-stays"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_simple", "i2", "body"),
        "licm-simple-iv-stays"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_entry", "a3", nullptr),
        "licm-entry-a3"
      ),
      xa_air_opt_licm_st_check(
        ((!al_is_null(entry_fn)) &&
          (!(al_equal(xa_air_blk_name(al_at_c<0>(xa_air_fn_blocks(entry_fn))), "entry")))),
        "licm-entry-preheader"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_nested", "kk", "entry"),
        "licm-nested-outer"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_nested", "ik", "opre"),
        "licm-nested-inner"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_load", "ln", "entry"),
        "licm-load-hdr"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_load", "q", "entry"),
        "licm-ptr-add"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_load", "w", "body"),
        "licm-load-body-stays"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_div", "qd", "dv"),
        "licm-div-guarded"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_div", "q0", "dv"),
        "licm-div-zero"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_store", "ln", "hdr"),
        "licm-load-store"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_call", "ln", "hdr"),
        "licm-load-call"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_call", "xm", "body"),
        "licm-gc-ptr-bits"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_call", "fm", "entry"),
        "licm-gc-fix-bits"
      ),
      xa_air_opt_licm_st_check(
        xa_air_opt_licm_st_at_p(m, "licm_nopre", "kk", "hdr"),
        "licm-no-preheader"
      )
    );
    return al_append(xa_air_opt_licm_st_fails(
      al_append(checks, al_append(xa_air_opt_licm_st_r2_checks(m), al_append(xa_air_opt_licm_st_r3_checks(m), xa_air_opt_licm_st_r4_checks(m)))),
      nullptr
    ), al_append(xa_air_opt_licm_gvn_selftest(), xa_air_opt_licm_sink_selftest()));
  }
}

/// True if every instruction in pure header `insts` is a single-dst trap-free scalar op safe to duplicate on entry.
// local
[[nodiscard]] AlVal xa_air_opt_l_hdr_pure_insts_p(auto insts, auto i, auto n) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto ds = xa_air_inst_dsts(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      (al_equal(op, "l.val.bits") ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "h.const") ||
        al_equal(op, "l.add") ||
        al_equal(op, "l.sub") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.or") ||
        al_equal(op, "l.xor") ||
        al_equal(op, "l.shl") ||
        al_equal(op, "l.shr") ||
        al_equal(op, "l.sar") ||
        al_equal(op, "l.lt") ||
        al_equal(op, "l.le") ||
        al_equal(op, "l.gt") ||
        al_equal(op, "l.ge") ||
        al_equal(op, "l.eq") ||
        al_equal(op, "l.ne") ||
        al_equal(op, "l.ult") ||
        al_equal(op, "l.ule") ||
        al_equal(op, "l.ugt") ||
        al_equal(op, "l.uge"))) {
      return xa_air_opt_l_hdr_pure_insts_p(insts, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// Clones pure header instructions with fresh SSA dst names and param/def substitution `sm`, returning `(vec . sm)`.
// local
[[nodiscard]] AlVal xa_air_opt_l_hdr_clone_insts(auto insts, auto i, auto n, auto dpfx, auto sm, auto acc) {
  if (i >= n) {
    return al_cons(xa_air_list_to_vec(al_reverse(acc)), sm);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto d0 = al_head(xa_air_inst_dsts(ins));
    const auto onm = xa_air_v_dst_name(d0);
    const auto nnm = al_cat(dpfx, al_str(i));
    const auto nargs = xa_air_opt_l_fd_subst_ops(xa_air_inst_args(ins), sm, nullptr);
    const auto nins = xa_air_mk_inst(
      al_list(al_list(nnm, xa_air_v_dst_type(d0))),
      xa_air_inst_op(ins),
      nargs,
      nullptr,
      xa_air_inst_src(ins),
      xa_air_inst_attrs(ins)
    );
    return xa_air_opt_l_hdr_clone_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      dpfx,
      al_put(sm, onm, al_list(al_sym("var"), nnm)),
      al_cons(nins, acc)
    );
  }
}

/// Checks if block `b-body` (with 0 params) ends with a Tier-1 sandbox guard `(tc.load sandbox == 2) -> trap`
/// preceded only by pure trap-free scalar ops (`xa-air-opt-l-hdr-pure-insts-p`).
// local
[[nodiscard]] AlVal xa_air_opt_l_hdr_sb_body_p(auto blocks, auto blkidx, auto b_body) {
  if (al_is_null(b_body) || (b_body <= int64_t{0})) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b_body);
    const auto insts = xa_air_blk_insts(blk);
    const auto ni = al_len(insts);
    const auto term = xa_air_blk_term(blk);
    if ((!al_is_null(xa_air_blk_params(blk))) ||
      (ni < int64_t{2}) ||
      (ni > int64_t{8}) ||
      al_is_null(term) ||
      (!(al_equal(al_str(xa_air_term_op(term)), "br"))) ||
      (!(al_truthy(xa_air_opt_l_hdr_pure_insts_p(insts, int64_t{0}, al_fx_sub(ni, int64_t{2})))))) {
      return nullptr;
    } else {
      const auto i0 = al_vec_ref(insts, al_fx_sub(ni, int64_t{2}));
      const auto i1 = al_vec_ref(insts, al_fx_sub(ni, int64_t{1}));
      const auto d0s = xa_air_inst_dsts(i0);
      const auto d1s = xa_air_inst_dsts(i1);
      const auto vsb = al_if((al_is_pair(d0s) && al_is_null(al_tail(d0s))), [&]() { return xa_air_v_dst_name(al_head(d0s)); }, [&]() { return nullptr; });
      const auto veq = al_if((al_is_pair(d1s) && al_is_null(al_tail(d1s))), [&]() { return xa_air_v_dst_name(al_head(d1s)); }, [&]() { return nullptr; });
      const auto ta = xa_air_term_args(term);
      const auto c0 = al_nth(int64_t{0}, ta);
      const auto bt = al_nth(int64_t{1}, ta);
      const auto bf = al_nth(int64_t{2}, ta);
      return al_and(
        (!al_is_null(vsb)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(veq)),
            [&]() -> AlVal {
              return al_and(
                xa_air_opt_l_sbpos_tc_sb_p(
                  al_str(xa_air_inst_op(i0)),
                  xa_air_inst_args(i0),
                  xa_air_inst_attrs(i0)
                ),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(al_str(xa_air_inst_op(i1)), "l.eq"),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(i1), int64_t{2}), vsb),
                        [&]() -> AlVal {
                          return al_and(
                            al_eq(xa_air_v_op_tag(c0), al_sym("var")),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xa_air_v_op_arg1(c0), veq),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(xa_air_v_op_tag(bt), al_sym("blk-ref")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_eq(xa_air_v_op_tag(bf), al_sym("blk-ref")),
                                        [&]() -> AlVal {
                                          return xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks, al_get(blkidx, xa_air_v_op_arg1(bt)));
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
  }
}

/// True if `b-exit` is a 0-inst 0-param `(ret v)` block safe to clone onto the peeled 0-trip exit edge.
// local
[[nodiscard]] AlVal xa_air_opt_l_hdr_simple_ret_p(auto blocks, auto b_exit) {
  if (al_is_null(b_exit) || (b_exit <= int64_t{0})) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b_exit);
    const auto tm = xa_air_blk_term(blk);
    return (al_is_null(xa_air_blk_params(blk)) &&
      (al_len(xa_air_blk_insts(blk)) == int64_t{0}) &&
      (!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "ret") &&
      (xa_list_len(xa_air_term_args(tm)) == int64_t{1}));
  }
}

/// W13B: 0-trip-safe 1-hop counted-loop sandbox peeling: when pure loop header `B_hdr` has mixed `sb=nil`/`sb=t`
/// preds and branches to a 0-inst `ret` exit vs a sandbox-checked loop body, peel `B_pre_hdr -> (ret | B_pre_sb -> B_hdr)`.
[[nodiscard]] AlVal xa_air_opt_l_sbpos_try_split_hdr(auto rpo, auto blocks, auto preds, auto in_m, auto out_m, auto blkidx, auto info, auto nb) {
  if (al_is_null(rpo)) {
    return nullptr;
  } else {
    const auto b = al_head(rpo);
    const auto st = al_get(in_m, b);
    const auto ps = al_get(preds, b);
    if ((b == int64_t{0}) ||
      al_is_null(st) ||
      al_truthy(al_nth(int64_t{0}, st)) ||
      al_eq(ps, al_sym("handler")) ||
      (!al_is_pair(ps)) ||
      (!al_is_pair(al_tail(ps)))) {
      return xa_air_opt_l_sbpos_try_split_hdr(
        al_tail(rpo),
        blocks,
        preds,
        in_m,
        out_m,
        blkidx,
        info,
        nb
      );
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto bn = xa_air_blk_name(blk);
      const auto insts = xa_air_blk_insts(blk);
      const auto ni = al_len(insts);
      const auto term = xa_air_blk_term(blk);
      const auto hnm = al_cat("__sbhdr_", al_str(nb));
      const auto pnm = al_cat("__sbpre_", al_str(nb));
      const auto tnm = al_cat("__sbtrp_", al_str(nb));
      const auto enm = al_cat("__sbex_", al_str(nb));
      const auto hpfx = al_cat("__sbh_", al_str(nb), "_");
      const auto ppfx = al_cat("__sbp_", al_str(nb), "_");
      const auto dpfx = al_cat("__sbd_", al_str(nb), "_");
      const auto vsb = al_cat("__sbv_", al_str(nb));
      const auto veq = al_cat("__sbe_", al_str(nb));
      if ((ni > int64_t{8}) ||
        al_is_null(term) ||
        (!(al_equal(al_str(xa_air_term_op(term)), "br"))) ||
        al_has(blkidx, hnm) ||
        al_has(blkidx, pnm) ||
        al_has(blkidx, tnm) ||
        al_has(blkidx, enm) ||
        al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, int64_t{0}, nb, hpfx, al_len(hpfx), vsb, veq)) ||
        al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, int64_t{0}, nb, ppfx, al_len(ppfx), vsb, veq)) ||
        al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, int64_t{0}, nb, dpfx, al_len(dpfx), vsb, veq)) ||
        (!(al_truthy(xa_air_opt_l_hdr_pure_insts_p(insts, int64_t{0}, ni)))) ||
        al_is_null(xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, nullptr, nullptr))) {
        return xa_air_opt_l_sbpos_try_split_hdr(
          al_tail(rpo),
          blocks,
          preds,
          in_m,
          out_m,
          blkidx,
          info,
          nb
        );
      } else {
        const auto ta = xa_air_term_args(term);
        const auto c_op = al_nth(int64_t{0}, ta);
        const auto bt_op = al_nth(int64_t{1}, ta);
        const auto bf_op = al_nth(int64_t{2}, ta);
        const auto bt = al_if(al_eq(xa_air_v_op_tag(bt_op), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bt_op)); }, [&]() { return nullptr; });
        const auto bf = al_if(al_eq(xa_air_v_op_tag(bf_op), al_sym("blk-ref")), [&]() { return al_get(blkidx, xa_air_v_op_arg1(bf_op)); }, [&]() { return nullptr; });
        const auto body_t = al_and(
          (!(al_equal(bt, b))),
          [&]() -> AlVal {
            return al_and(
              (!(al_equal(bf, b))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(bt, bf))),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_null(xa_air_v_op_arg2(bt_op)),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(xa_air_v_op_arg2(bf_op)),
                          [&]() -> AlVal {
                            return al_and(
                              xa_air_opt_l_hdr_sb_body_p(blocks, blkidx, bt),
                              [&]() -> AlVal {
                                return xa_air_opt_l_hdr_simple_ret_p(blocks, bf);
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
        const auto body_f = al_and(
          (!al_truthy(body_t)),
          [&]() -> AlVal {
            return al_and(
              (!(al_equal(bt, b))),
              [&]() -> AlVal {
                return al_and(
                  (!(al_equal(bf, b))),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_equal(bt, bf))),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_null(xa_air_v_op_arg2(bt_op)),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(xa_air_v_op_arg2(bf_op)),
                              [&]() -> AlVal {
                                return al_and(
                                  xa_air_opt_l_hdr_sb_body_p(blocks, blkidx, bf),
                                  [&]() -> AlVal {
                                    return xa_air_opt_l_hdr_simple_ret_p(blocks, bt);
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
        if (!(al_truthy(body_t) || al_truthy(body_f))) {
          return xa_air_opt_l_sbpos_try_split_hdr(
            al_tail(rpo),
            blocks,
            preds,
            in_m,
            out_m,
            blkidx,
            info,
            nb
          );
        } else {
          const auto b_ex = al_if(al_truthy(body_t), [&]() { return bf; }, [&]() { return bt; });
          const auto bps = xa_air_blk_params(blk);
          const auto hp = xa_air_opt_l_sbpos_mk_pre_params(bps, hpfx, int64_t{0}, nullptr, nullptr);
          const auto pp = xa_air_opt_l_sbpos_mk_pre_params(bps, ppfx, int64_t{0}, nullptr, nullptr);
          const auto sm0 = xa_air_opt_l_fd_subst_map(bps, al_tail(hp), AlMap{});
          const auto cl = xa_air_opt_l_hdr_clone_insts(insts, int64_t{0}, ni, dpfx, sm0, nullptr);
          const auto c_pre = xa_air_opt_subst_op(c_op, al_tail(cl));
          const auto ex_tm = xa_air_blk_term(al_vec_ref(blocks, b_ex));
          const auto ex_ret = xa_air_opt_subst_op(al_head(xa_air_term_args(ex_tm)), al_tail(cl));
          const auto ref_sb = al_list(al_sym("blk-ref"), pnm, al_tail(hp));
          const auto ref_ex = al_list(al_sym("blk-ref"), enm, nullptr);
          const auto b_phdr = xa_air_mk_blk(
            nb,
            hnm,
            al_head(hp),
            al_head(cl),
            xa_air_mk_term(
              "br",
              al_list(
                c_pre,
                al_if(al_truthy(body_t), [&]() { return ref_sb; }, [&]() { return ref_ex; }),
                al_if(al_truthy(body_t), [&]() { return ref_ex; }, [&]() { return ref_sb; })
              ),
              nullptr,
              nullptr
            ),
            nullptr
          );
          const auto b_psb = xa_air_mk_blk(
            al_fx_add(nb, int64_t{1}),
            pnm,
            al_head(pp),
            xa_air_list_to_vec(
              al_list(
                xa_air_mk_inst(
                  al_list(al_list(vsb, "i64")),
                  "l.tc.load",
                  al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("imm-sym"), "sandbox")),
                  nullptr,
                  nullptr,
                  nullptr
                ),
                xa_air_mk_inst(
                  al_list(al_list(veq, "b1")),
                  "l.eq",
                  al_list(al_list(al_sym("var"), vsb), al_list(al_sym("imm-i"), int64_t{2})),
                  nullptr,
                  nullptr,
                  nullptr
                )
              )
            ),
            xa_air_mk_term(
              "br",
              al_list(
                al_list(al_sym("var"), veq),
                al_list(al_sym("blk-ref"), tnm, nullptr),
                al_list(al_sym("blk-ref"), bn, al_tail(pp))
              ),
              nullptr,
              nullptr
            ),
            nullptr
          );
          const auto b_trp = xa_air_mk_blk(
            al_fx_add(nb, int64_t{2}),
            tnm,
            nullptr,
            xa_air_list_to_vec(nullptr),
            xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "cap")), nullptr, nullptr),
            al_list("cold")
          );
          const auto b_pex = xa_air_mk_blk(
            al_fx_add(nb, int64_t{3}),
            enm,
            nullptr,
            xa_air_list_to_vec(nullptr),
            xa_air_mk_term("ret", al_list(ex_ret), xa_air_term_src(ex_tm), xa_air_term_attrs(ex_tm)),
            nullptr
          );
          const auto bm0 = xa_air_opt_l_sbpos_redir_preds(ps, b, hnm, blocks, out_m, blkidx, info, AlMap{});
          const auto merged = xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, bm0, nullptr);
          return xa_air_opt_l_append_blks(
            merged,
            int64_t{0},
            nb,
            al_list(b_phdr, b_psb, b_trp, b_pex),
            nullptr
          );
        }
      }
    }
  }
}

/// Return `(idx . ln)` when variable `cn` is defined as `(l.ult (var idx) (var ln))`, else nil.
// local
[[nodiscard]] AlVal xa_air_ni_ult_pair(auto cn, auto valtbl, auto blocks) {
  const auto site = xa_air_opt_licm_site(cn, valtbl, blocks);
  if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
    return nullptr;
  } else {
    const auto ins = al_nth(int64_t{1}, site);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.ult") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    } else {
      return nullptr;
    }
  }
}

/// True when `v` is defined in `blk` as `(l.add (var a) (var b))` (either order).
// local
[[nodiscard]] AlVal xa_air_ni_def_add_in_p(auto v, auto a, auto b, auto blk) {
  const auto insts = xa_air_blk_insts(blk);
  const auto n = al_len(insts);
  return xa_air_ni_def_add_loop(insts, int64_t{0}, n, v, a, b);
}

// local
[[nodiscard]] AlVal xa_air_ni_def_add_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto v, auto a, auto b) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto ds = xa_air_inst_dsts(ins);
    const auto as = xa_air_inst_args(ins);
    if (al_is_pair(ds) &&
      al_is_null(al_tail(ds)) &&
      al_equal(xa_air_v_dst_name(al_head(ds)), v) &&
      al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
      al_truthy([&]() -> AlVal {
        const auto x = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
        const auto y = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
        return ((al_equal(x, a) && al_equal(y, b)) || (al_equal(x, b) && al_equal(y, a)));
      }())) {
      return true;
    } else {
      return xa_air_ni_def_add_loop(insts, al_fx_add(i, int64_t{1}), n, v, a, b);
    }
  }
}

/// True when block `p1` contains ONLY `idx2 = l.add idx ln` and `c1 = l.ult idx2 ln` (zero side effects)
/// and ends with `br c1 (jnm idx2) oob` (`oob != jnm`).
// local
[[nodiscard]] AlVal xa_air_ni_neg_step_p(auto p1, auto idx, auto ln, auto jnm, auto valtbl, auto blocks) {
  const auto tm = xa_air_blk_term(p1);
  const auto insts = xa_air_blk_insts(p1);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!(al_len(insts) == int64_t{2}))) {
    return nullptr;
  } else {
    const auto as = xa_air_term_args(tm);
    if ((!al_is_pair(as)) ||
      (!al_is_pair(al_tail(as))) ||
      (!al_is_pair(al_tail(al_tail(as)))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto cn = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto up = xa_air_ni_ult_pair(cn, valtbl, blocks);
      const auto tr = al_nth(int64_t{1}, as);
      const auto fr = al_nth(int64_t{2}, as);
      const auto ta = al_if(al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")), [&]() { return xa_air_v_op_arg2(tr); }, [&]() { return nullptr; });
      const auto i0 = al_at_c<0>(insts);
      const auto i1 = al_at_c<1>(insts);
      const auto d0 = [&]() -> AlVal {
        const auto ds = xa_air_inst_dsts(i0);
        if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
          return xa_air_v_dst_name(al_head(ds));
        } else {
          return nullptr;
        }
      }();
      const auto d1 = [&]() -> AlVal {
        const auto ds = xa_air_inst_dsts(i1);
        if (al_is_pair(ds) && al_is_null(al_tail(ds))) {
          return xa_air_v_dst_name(al_head(ds));
        } else {
          return nullptr;
        }
      }();
      return al_and(
        (!al_is_null(up)),
        [&]() -> AlVal {
          return al_and(
            al_equal(al_tail(up), ln),
            [&]() -> AlVal {
              return al_and(
                al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_v_op_arg1(tr), jnm),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(ta),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_tail(ta)),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xa_air_v_op_arg1(al_head(ta)), al_head(up)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_equal(xa_air_v_op_arg1(fr), jnm))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                ((al_equal(d0, al_head(up)) && al_equal(d1, cn)) ||
                                                  (al_equal(d1, al_head(up)) && al_equal(d0, cn))),
                                                [&]() -> AlVal {
                                                  return xa_air_ni_def_add_in_p(al_head(up), idx, ln, p1);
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
  }
}

/// Check if `(p0, p1)` forms a normalized-index join into `jblk` (`((jidx i64))`); returns `(list idx ln jidx)` or nil.
// local
[[nodiscard]] AlVal xa_air_ni_try_join_pair(auto p0_id, auto p1_id, auto jblk, auto pred_cnt, auto blocks, [[maybe_unused]] auto blkidx, auto valtbl) {
  const auto p0 = al_vec_ref(blocks, p0_id);
  const auto p1 = al_vec_ref(blocks, p1_id);
  const auto tm0 = xa_air_blk_term(p0);
  const auto jnm = xa_air_blk_name(jblk);
  const auto p1nm = xa_air_blk_name(p1);
  if (al_is_null(tm0) ||
    (!(al_equal(al_str(xa_air_term_op(tm0)), "br"))) ||
    (!(al_equal(al_get(pred_cnt, p1_id), int64_t{1})))) {
    return nullptr;
  } else {
    const auto as = xa_air_term_args(tm0);
    if ((!al_is_pair(as)) ||
      (!al_is_pair(al_tail(as))) ||
      (!al_is_pair(al_tail(al_tail(as)))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto up = xa_air_ni_ult_pair(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), valtbl, blocks);
      const auto tr = al_nth(int64_t{1}, as);
      const auto fr = al_nth(int64_t{2}, as);
      const auto ta = al_if(al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")), [&]() { return xa_air_v_op_arg2(tr); }, [&]() { return nullptr; });
      if ((!al_is_null(up)) &&
        al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")) &&
        al_equal(xa_air_v_op_arg1(tr), jnm) &&
        al_is_pair(ta) &&
        al_is_null(al_tail(ta)) &&
        al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_head(ta)), al_head(up)) &&
        al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")) &&
        al_equal(xa_air_v_op_arg1(fr), p1nm) &&
        al_is_null(xa_air_v_op_arg2(fr)) &&
        al_truthy(xa_air_ni_neg_step_p(p1, al_head(up), al_tail(up), jnm, valtbl, blocks))) {
        return al_list(al_head(up), al_tail(up), xa_air_v_dst_name(al_head(xa_air_blk_params(jblk))));
      } else {
        return nullptr;
      }
    }
  }
}

/// Scan all blocks for 2-pred normalized-index joins `bid -> (list idx ln jidx)`.
// local
[[nodiscard]] AlVal xa_air_ni_scan_joins(std::vector<AlVal> blocks, int64_t b, int64_t nb, auto preds_m, auto pred_cnt, auto blkidx, auto valtbl, auto acc) {
  if (b >= nb) {
    return acc;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ps = xa_air_blk_params(blk);
    const auto pr = [&]() -> AlVal {
      if (al_is_pair(ps) &&
        al_is_null(al_tail(ps)) &&
        al_equal(al_str(xa_air_v_dst_type(al_head(ps))), "i64") &&
        al_equal(al_get(pred_cnt, b), int64_t{2})) {
        return al_get(preds_m, b);
      } else {
        return nullptr;
      }
    }();
    const auto hit = [&]() -> AlVal {
      if (al_is_pair(pr) && al_is_pair(al_tail(pr)) && al_is_null(al_tail(al_tail(pr)))) {
        const auto h0 = xa_air_ni_try_join_pair(
          al_nth(int64_t{0}, pr),
          al_nth(int64_t{1}, pr),
          blk,
          pred_cnt,
          blocks,
          blkidx,
          valtbl
        );
        if (!al_is_null(h0)) {
          return h0;
        } else {
          return xa_air_ni_try_join_pair(
            al_nth(int64_t{1}, pr),
            al_nth(int64_t{0}, pr),
            blk,
            pred_cnt,
            blocks,
            blkidx,
            valtbl
          );
        }
      } else {
        return nullptr;
      }
    }();
    return xa_air_ni_scan_joins(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      preds_m,
      pred_cnt,
      blkidx,
      valtbl,
      al_if(al_is_null(hit), [&]() { return acc; }, [&]() { return al_put(acc, b, hit); })
    );
  }
}

/// Return `(sar-src)` when `v` is defined as `(l.sar (var x) (i 3))`, else nil.
// local
[[nodiscard]] AlVal xa_air_ni_sar3_src(auto v, auto valtbl, auto blocks) {
  const auto site = xa_air_opt_licm_site(v, valtbl, blocks);
  if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
    return nullptr;
  } else {
    const auto ins = al_nth(int64_t{1}, site);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.sar") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_is_null(al_tail(al_tail(as))) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{3})) {
      return xa_air_v_op_arg1(al_nth(int64_t{0}, as));
    } else {
      return nullptr;
    }
  }
}

/// True when `v` of type `T` (`"i32"`) is mathematically guaranteed to fit signed `i32`.
// local
[[nodiscard]] AlVal xa_air_ni_val_fits_p(auto v, auto ty, auto valtbl, auto blocks) {
  const auto site = xa_air_opt_licm_site(v, valtbl, blocks);
  if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
    return nullptr;
  } else {
    const auto ins = al_nth(int64_t{1}, site);
    const auto as = xa_air_inst_args(ins);
    if (!(al_equal(al_str(xa_air_inst_op(ins)), "l.trunc") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto src = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto ss = xa_air_opt_licm_site(src, valtbl, blocks);
      const auto sins = al_if(al_is_pair(ss), [&]() { return al_nth(int64_t{1}, ss); }, [&]() { return nullptr; });
      if (al_is_null(sins)) {
        return nullptr;
      } else {
        const auto sop = al_str(xa_air_inst_op(sins));
        const auto sas = xa_air_inst_args(sins);
        if (al_equal(ty, "i32")) {
          return al_or(
            al_and(
              al_equal(sop, "l.sext"),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(sas),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(sas)),
                      [&]() -> AlVal {
                        return al_and(
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("var")),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto st = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), valtbl);
                              return al_or(
                                xa_air_v_type_is_p(st, "i32"),
                                [&]() -> AlVal {
                                  return al_or(
                                    xa_air_v_type_is_p(st, "i16"),
                                    [&]() -> AlVal {
                                      return xa_air_v_type_is_p(st, "i8");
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
            ),
            [&]() -> AlVal {
              return al_or(
                al_and(
                  al_equal(sop, "l.zext"),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(sas),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(al_tail(sas)),
                          [&]() -> AlVal {
                            return al_and(
                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("var")),
                              [&]() -> AlVal {
                                return [&]() -> AlVal {
                                  const auto st = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), valtbl);
                                  return al_or(
                                    xa_air_v_type_is_p(st, "i16"),
                                    [&]() -> AlVal {
                                      return xa_air_v_type_is_p(st, "i8");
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
                ),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(sop, "l.sar"),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_pair(sas),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_pair(al_tail(sas)),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, sas)), al_sym("var")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sas)), al_sym("imm-i")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, sas)), int64_t{3}),
                                        [&]() -> AlVal {
                                          return [&]() -> AlVal {
                                            const auto ms = xa_air_opt_licm_site(xa_air_v_op_arg1(al_nth(int64_t{0}, sas)), valtbl, blocks);
                                            const auto mi = al_if(al_is_pair(ms), [&]() { return al_nth(int64_t{1}, ms); }, [&]() { return nullptr; });
                                            return al_and(
                                              (!al_is_null(mi)),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  al_equal(al_str(xa_air_inst_op(mi)), "l.and"),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_is_pair(xa_air_inst_args(mi)),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          al_is_pair(al_tail(xa_air_inst_args(mi))),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, xa_air_inst_args(mi))), al_sym("imm-i")),
                                                              [&]() -> AlVal {
                                                                return [&]() -> AlVal {
                                                                  const auto m = xa_air_v_op_arg1(al_nth(int64_t{1}, xa_air_inst_args(mi)));
                                                                  return (al_is_int(m) && (!al_is_f64(m)) && (m >= int64_t{0}) && (m <= int64_t{2147483640}));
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
        } else {
          return nullptr;
        }
      }
    }
  }
}

/// Canonical source key for a truncated value `v` (used to verify `B_fast` and `ptw_cv` store the exact same value).
// local
[[nodiscard]] AlVal xa_air_ni_trunc_key(auto v, auto valtbl, auto blocks) {
  const auto site = xa_air_opt_licm_site(v, valtbl, blocks);
  if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
    return al_cat("v:", v);
  } else {
    const auto ins = al_nth(int64_t{1}, site);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.trunc") &&
      al_is_pair(as) &&
      al_is_pair(al_tail(as)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var"))) {
      const auto src = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto s3 = xa_air_ni_sar3_src(src, valtbl, blocks);
      if (al_is_null(s3)) {
        return al_cat("t:", src);
      } else {
        return al_cat("s3:", s3);
      }
    } else {
      return al_cat("v:", v);
    }
  }
}

/// Extract `(base . k)` if `v` is defined by `(l.add (var base) (imm-i k))`, else nil.
// local
[[nodiscard]] AlVal xa_air_ni_addk(auto v, auto valtbl, auto blocks) {
  const auto site = xa_air_opt_licm_site(v, valtbl, blocks);
  if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
    return nullptr;
  } else {
    const auto ins = al_nth(int64_t{1}, site);
    const auto as = xa_air_inst_args(ins);
    if (al_equal(al_str(xa_air_inst_op(ins)), "l.add") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i"))) {
      return al_cons(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
    } else {
      return nullptr;
    }
  }
}

/// True when `ci` and `idx` denote the exact same i64 index expression (same var, same `sar3`, or same `l.add base k`).
// local
[[nodiscard]] AlVal xa_air_ni_same_idx_p(auto ci, auto idx, auto valtbl, auto blocks) {
  return al_or(
    al_equal(ci, idx),
    [&]() -> AlVal {
      return al_or(
        [&]() -> AlVal {
          const auto s1 = xa_air_ni_sar3_src(ci, valtbl, blocks);
          const auto s2 = xa_air_ni_sar3_src(idx, valtbl, blocks);
          return ((!al_is_null(s1)) && al_equal(s1, s2));
        }(),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto a1 = xa_air_ni_addk(ci, valtbl, blocks);
            const auto a2 = xa_air_ni_addk(idx, valtbl, blocks);
            return ((!al_is_null(a1)) && al_equal(a1, a2));
          }();
        }
      );
    }
  );
}

/// Inspect `B_fast` for a single pure `l.storex` using `idx` (or `idx = base + k` folded into `disp = disp0 + k*sc`).
// local
[[nodiscard]] AlVal xa_air_ni_fast_store(auto blk, auto idx, auto valtbl, auto blocks) {
  const auto insts = xa_air_blk_insts(blk);
  const auto ak = xa_air_ni_addk(idx, valtbl, blocks);
  return xa_air_ni_fast_store_loop(insts, int64_t{0}, al_len(insts), idx, ak, nullptr);
}

// local
[[nodiscard]] AlVal xa_air_ni_fast_store_loop(std::vector<AlVal> insts, int64_t i, int64_t n, auto idx, auto ak, auto found) {
  if (i >= n) {
    return found;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = al_str(xa_air_inst_op(ins));
    const auto as = xa_air_inst_args(ins);
    if (al_equal(op, "l.storex")) {
      if ((!al_is_null(found)) ||
        (!(xa_list_len(as) == int64_t{6})) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")))) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")))) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")))) ||
        (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{5}, as)), al_sym("var"))))) {
        return nullptr;
      } else {
        const auto iv = xa_air_v_op_arg1(al_nth(int64_t{2}, as));
        const auto sc = xa_air_v_op_arg1(al_nth(int64_t{3}, as));
        const auto dp = xa_air_v_op_arg1(al_nth(int64_t{4}, as));
        const auto ndp = [&]() -> AlVal {
          if (al_equal(iv, idx)) {
            return dp;
          } else if (al_is_pair(ak) &&
            al_equal(iv, al_head(ak)) &&
            al_is_int(sc) &&
            al_is_int(dp) &&
            al_is_int(al_tail(ak))) {
            return (dp - (al_tail(ak) * sc));
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(ndp)) {
          return nullptr;
        } else {
          return xa_air_ni_fast_store_loop(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            idx,
            ak,
            al_list(
              i,
              al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))),
              xa_air_v_op_arg1(al_nth(int64_t{1}, as)),
              sc,
              ndp,
              xa_air_v_op_arg1(al_nth(int64_t{5}, as))
            )
          );
        }
      }
    } else if (al_equal(op, "l.sar") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.val.bits")) {
      if (al_truthy(xa_air_ni_ops_has_var_p(as, idx))) {
        return nullptr;
      } else {
        return xa_air_ni_fast_store_loop(insts, al_fx_add(i, int64_t{1}), n, idx, ak, found);
      }
    } else {
      return nullptr;
    }
  }
}

// local
[[nodiscard]] AlVal xa_air_ni_ops_has_var_p(auto as, auto v) {
  if (al_is_null(as)) {
    return nullptr;
  } else if (al_eq(xa_air_v_op_tag(al_head(as)), al_sym("var")) &&
    al_equal(xa_air_v_op_arg1(al_head(as)), v)) {
    return true;
  } else {
    return xa_air_ni_ops_has_var_p(al_tail(as), v);
  }
}

/// Verify `ptw_st` matches `B_fast`'s `(ty base sc disp val)` store and exact same terminator.
// local
[[nodiscard]] AlVal xa_air_ni_check_ptw_st(auto st_blk, auto bi_nm, auto f_info, auto f_term, auto valtbl, auto blocks) {
  const auto insts = xa_air_blk_insts(st_blk);
  const auto tm = xa_air_blk_term(st_blk);
  return al_and(
    (al_len(insts) == int64_t{1}),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(tm)),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(f_term)),
            [&]() -> AlVal {
              return al_and(
                al_equal(al_str(xa_air_term_op(tm)), al_str(xa_air_term_op(f_term))),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xa_air_term_args(tm), xa_air_term_args(f_term)),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto ins = al_at_c<0>(insts);
                        const auto as = xa_air_inst_args(ins);
                        return (al_equal(al_str(xa_air_inst_op(ins)), "l.storex") &&
                          (xa_list_len(as) == int64_t{6}) &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("imm-type")) &&
                          al_equal(al_str(xa_air_v_op_arg1(al_nth(int64_t{0}, as))), al_nth(int64_t{1}, f_info)) &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")) &&
                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), al_nth(int64_t{2}, f_info)) &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("var")) &&
                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{2}, as)), bi_nm) &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{3}, as)), al_sym("imm-i")) &&
                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{3}, as)), al_nth(int64_t{3}, f_info)) &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{4}, as)), al_sym("imm-i")) &&
                          al_equal(xa_air_v_op_arg1(al_nth(int64_t{4}, as)), al_nth(int64_t{4}, f_info)) &&
                          al_eq(xa_air_v_op_tag(al_nth(int64_t{5}, as)), al_sym("var")) &&
                          al_equal(xa_air_ni_trunc_key(xa_air_v_op_arg1(al_nth(int64_t{5}, as)), valtbl, blocks), xa_air_ni_trunc_key(al_nth(int64_t{5}, f_info), valtbl, blocks)));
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

/// True when every instruction in `blk` is strictly pure (zero memory/call/trap side effects).
// local
[[nodiscard]] AlVal xa_air_ni_blk_pure_p(auto blk) {
  const auto insts = xa_air_blk_insts(blk);
  return xa_air_ni_blk_pure_loop(insts, int64_t{0}, al_len(insts));
}

// local
[[nodiscard]] AlVal xa_air_ni_blk_pure_loop(std::vector<AlVal> insts, int64_t i, int64_t n) {
  if (i >= n) {
    return true;
  } else {
    const auto op = al_str(xa_air_inst_op(al_vec_ref(insts, i)));
    if (al_equal(op, "l.sar") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.eq")) {
      return xa_air_ni_blk_pure_loop(insts, al_fx_add(i, int64_t{1}), n);
    } else {
      return nullptr;
    }
  }
}

/// True when `ng-blk`'s branch condition `cn` is literally `(l.lt (var ci) (i 0))`.
// local
[[nodiscard]] AlVal xa_air_ni_lt0_p(auto cn, auto ci, auto valtbl, auto blocks) {
  const auto site = xa_air_opt_licm_site(cn, valtbl, blocks);
  if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
    return nullptr;
  } else {
    const auto ins = al_nth(int64_t{1}, site);
    const auto as = xa_air_inst_args(ins);
    return (al_equal(al_str(xa_air_inst_op(ins)), "l.lt") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), ci) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("imm-i")) &&
      al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, as)), int64_t{0}));
  }
}

/// True when `cv-blk`'s branch condition `cn` is literally `(l.eq sx iv)` where `sx = (l.sext i64 tr)` and
/// `tr = (l.trunc i32 iv)` (exact i32 roundtrip range check on the stored value `st-val`).
// local
[[nodiscard]] AlVal xa_air_ni_i32_rok_p(auto cn, auto st_val, auto valtbl, auto blocks) {
  const auto site = xa_air_opt_licm_site(cn, valtbl, blocks);
  if (al_is_null(site) || al_is_null(al_nth(int64_t{1}, site))) {
    return nullptr;
  } else {
    const auto ins = al_nth(int64_t{1}, site);
    const auto as = xa_air_inst_args(ins);
    if (!(al_equal(al_str(xa_air_inst_op(ins)), "l.eq") &&
      (xa_list_len(as) == int64_t{2}) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var")) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("var")))) {
      return nullptr;
    } else {
      const auto v0 = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto v1 = xa_air_v_op_arg1(al_nth(int64_t{1}, as));
      const auto s0 = xa_air_opt_licm_site(v0, valtbl, blocks);
      const auto i0 = al_if(al_is_pair(s0), [&]() { return al_nth(int64_t{1}, s0); }, [&]() { return nullptr; });
      const auto s1 = xa_air_opt_licm_site(v1, valtbl, blocks);
      const auto i1 = al_if(al_is_pair(s1), [&]() { return al_nth(int64_t{1}, s1); }, [&]() { return nullptr; });
      const auto sxi = [&]() -> AlVal {
        if ((!al_is_null(i0)) && al_equal(al_str(xa_air_inst_op(i0)), "l.sext")) {
          return al_cons(i0, v1);
        } else if ((!al_is_null(i1)) && al_equal(al_str(xa_air_inst_op(i1)), "l.sext")) {
          return al_cons(i1, v0);
        } else {
          return nullptr;
        }
      }();
      const auto sx_as = al_if(al_is_null(sxi), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(al_head(sxi)); });
      const auto tr_nm = [&]() -> AlVal {
        if (al_is_pair(sx_as) &&
          al_is_pair(al_tail(sx_as)) &&
          al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, sx_as)), al_sym("var"))) {
          return xa_air_v_op_arg1(al_nth(int64_t{1}, sx_as));
        } else {
          return nullptr;
        }
      }();
      const auto ts = al_if(al_is_null(tr_nm), [&]() { return nullptr; }, [&]() { return xa_air_opt_licm_site(tr_nm, valtbl, blocks); });
      const auto ti = al_if(al_is_pair(ts), [&]() { return al_nth(int64_t{1}, ts); }, [&]() { return nullptr; });
      const auto tas = al_if(al_is_null(ti), [&]() { return nullptr; }, [&]() { return xa_air_inst_args(ti); });
      return ((!al_is_null(tr_nm)) &&
        al_equal(tr_nm, st_val) &&
        (!al_is_null(ti)) &&
        al_equal(al_str(xa_air_inst_op(ti)), "l.trunc") &&
        (xa_list_len(tas) == int64_t{2}) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, tas)), al_sym("var")) &&
        al_equal(xa_air_v_op_arg1(al_nth(int64_t{1}, tas)), al_tail(sxi)));
    }
  }
}

/// Verify `ptw_neg -> ptw_ng2 -> ptw_cv -> ptw_st` tail matches `B_fast` (shared by 2-hop `B_cold` and direct `ptw_neg`).
// local
[[nodiscard]] AlVal xa_air_ni_ptw_neg_tail_ok_p(auto ng_blk, auto ci, auto ln, auto cv_id0, auto f_info, auto f_term, auto blocks, auto blkidx, auto valtbl) {
  const auto ng_tm = xa_air_blk_term(ng_blk);
  const auto ng_as = al_if(al_is_null(ng_tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(ng_tm); });
  const auto ng2_id = [&]() -> AlVal {
    if (al_truthy(xa_air_ni_blk_pure_p(ng_blk)) &&
      (!al_is_null(ng_tm)) &&
      al_equal(al_str(xa_air_term_op(ng_tm)), "br") &&
      al_is_pair(ng_as) &&
      al_is_pair(al_tail(ng_as)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, ng_as)), al_sym("var")) &&
      al_truthy(xa_air_ni_lt0_p(xa_air_v_op_arg1(al_nth(int64_t{0}, ng_as)), ci, valtbl, blocks)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ng_as)), al_sym("blk-ref"))) {
      return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, ng_as)));
    } else {
      return nullptr;
    }
  }();
  const auto ng2_blk = al_if(al_is_null(ng2_id), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, ng2_id); });
  const auto ng2_tm = al_if(al_is_null(ng2_blk), [&]() { return nullptr; }, [&]() { return xa_air_blk_term(ng2_blk); });
  const auto ng2_as = al_if(al_is_null(ng2_tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(ng2_tm); });
  const auto cv_id = [&]() -> AlVal {
    if (!al_is_null(cv_id0)) {
      return cv_id0;
    } else if ((!al_is_null(ng2_tm)) &&
      al_equal(al_str(xa_air_term_op(ng2_tm)), "br") &&
      al_is_pair(ng2_as) &&
      al_is_pair(al_tail(ng2_as)) &&
      al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, ng2_as)), al_sym("blk-ref"))) {
      return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, ng2_as)));
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(ng2_blk) || al_is_null(cv_id)) {
    return nullptr;
  } else {
    const auto cv_blk = al_vec_ref(blocks, cv_id);
    const auto cv_ps = xa_air_blk_params(cv_blk);
    const auto bi_nm = al_if((al_is_pair(cv_ps) && al_is_null(al_tail(cv_ps))), [&]() { return xa_air_v_dst_name(al_head(cv_ps)); }, [&]() { return nullptr; });
    const auto cv_tm = xa_air_blk_term(cv_blk);
    const auto cv_op = al_if(al_is_null(cv_tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(cv_tm)); });
    const auto cv_as = al_if(al_is_null(cv_tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(cv_tm); });
    const auto st_id = [&]() -> AlVal {
      if (al_equal(cv_op, "br") &&
        al_is_pair(cv_as) &&
        al_is_pair(al_tail(cv_as)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cv_as)), al_sym("var")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, cv_as)), al_sym("blk-ref")) &&
        al_truthy(xa_air_ni_val_fits_p(
          al_nth(int64_t{5}, f_info),
          al_nth(int64_t{1}, f_info),
          valtbl,
          blocks
        ))) {
        return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, cv_as)));
      } else if (al_equal(cv_op, "jump") &&
        al_is_pair(cv_as) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, cv_as)), al_sym("blk-ref"))) {
        return al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{0}, cv_as)));
      } else {
        return nullptr;
      }
    }();
    const auto st_blk = al_if(al_is_null(st_id), [&]() { return nullptr; }, [&]() { return al_vec_ref(blocks, st_id); });
    return al_and(
      (!al_is_null(st_blk)),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(bi_nm)),
          [&]() -> AlVal {
            return al_and(
              xa_air_ni_blk_pure_p(cv_blk),
              [&]() -> AlVal {
                return al_and(
                  xa_air_ni_neg_step_p(ng2_blk, ci, ln, xa_air_blk_name(cv_blk), valtbl, blocks),
                  [&]() -> AlVal {
                    return al_and(
                      xa_air_ni_check_ptw_st(st_blk, bi_nm, f_info, f_term, valtbl, blocks),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(cv_op, "jump"),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto st_as = xa_air_inst_args(al_at_c<0>(xa_air_blk_insts(st_blk)));
                              return xa_air_ni_i32_rok_p(
                                xa_air_v_op_arg1(al_nth(int64_t{0}, cv_as)),
                                xa_air_v_op_arg1(al_nth(int64_t{5}, st_as)),
                                valtbl,
                                blocks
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
}

/// Verify cold PTW fallback chain (`B_cold -> ptw_neg -> ...` OR direct `ptw_neg -> ...`) is strictly pure & matches `B_fast`.
// local
[[nodiscard]] AlVal xa_air_ni_ptw_cold_ok_p(auto c_blk, auto idx, auto ln, auto f_info, auto f_term, auto blocks, auto blkidx, auto valtbl) {
  const auto tm = xa_air_blk_term(c_blk);
  if (al_is_null(tm) ||
    (!(al_equal(al_str(xa_air_term_op(tm)), "br"))) ||
    (!al_truthy(xa_air_ni_blk_pure_p(c_blk)))) {
    return nullptr;
  } else {
    const auto as = xa_air_term_args(tm);
    if ((!al_is_pair(as)) ||
      (!al_is_pair(al_tail(as))) ||
      (!al_is_pair(al_tail(al_tail(as)))) ||
      (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))))) {
      return nullptr;
    } else {
      const auto cn = xa_air_v_op_arg1(al_nth(int64_t{0}, as));
      const auto up = xa_air_ni_ult_pair(cn, valtbl, blocks);
      if ((!al_is_null(up)) &&
        al_equal(al_tail(up), ln) &&
        al_truthy(xa_air_ni_same_idx_p(al_head(up), idx, valtbl, blocks)) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{1}, as)), al_sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(al_nth(int64_t{2}, as)), al_sym("blk-ref"))) {
        const auto cv_id = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{1}, as)));
        const auto ng_id = al_get(blkidx, xa_air_v_op_arg1(al_nth(int64_t{2}, as)));
        return al_and(
          (!al_is_null(cv_id)),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(ng_id)),
              [&]() -> AlVal {
                return xa_air_ni_ptw_neg_tail_ok_p(
                  al_vec_ref(blocks, ng_id),
                  al_head(up),
                  ln,
                  cv_id,
                  f_info,
                  f_term,
                  blocks,
                  blkidx,
                  valtbl
                );
              }
            );
          }
        );
      } else if (al_truthy(xa_air_ni_lt0_p(cn, idx, valtbl, blocks))) {
        return xa_air_ni_ptw_neg_tail_ok_p(
          c_blk,
          idx,
          ln,
          nullptr,
          f_info,
          f_term,
          blocks,
          blkidx,
          valtbl
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Rewrite index (and canonical `disp`) of `l.storex` at `si` in `blk` to `jidx`.
// local
[[nodiscard]] AlVal xa_air_ni_rw_fast_blk(auto blk, int64_t si, auto jidx, auto disp) {
  const auto insts = xa_air_blk_insts(blk);
  const auto ins = al_vec_ref(insts, si);
  const auto as = xa_air_inst_args(ins);
  const auto nas = al_list(
    al_nth(int64_t{0}, as),
    al_nth(int64_t{1}, as),
    al_list(al_sym("var"), jidx),
    al_nth(int64_t{3}, as),
    al_list(al_sym("imm-i"), disp),
    al_nth(int64_t{5}, as)
  );
  const auto nins = xa_air_mk_inst(
    nullptr,
    "l.storex",
    nas,
    xa_air_inst_facts(ins),
    xa_air_inst_src(ins),
    xa_air_inst_attrs(ins)
  );
  const auto ninsts = xa_air_list_to_vec(xa_air_ni_vec_set_list(insts, int64_t{0}, al_len(insts), si, nins, nullptr));
  return xa_air_mk_blk(
    xa_air_blk_id(blk),
    xa_air_blk_name(blk),
    xa_air_blk_params(blk),
    ninsts,
    xa_air_blk_term(blk),
    xa_air_blk_attrs(blk)
  );
}

// local
[[nodiscard]] AlVal xa_air_ni_vec_set_list(std::vector<AlVal> v, int64_t i, int64_t n, int64_t si, auto nv, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_ni_vec_set_list(
      v,
      al_fx_add(i, int64_t{1}),
      n,
      si,
      nv,
      al_cons(al_if((i == si), [&]() { return nv; }, [&]() { return al_vec_ref(v, i); }), acc)
    );
  }
}

/// RPO dominator walk rewriting dominated `*-vec-ref` diamonds and `*-vec-set` fast+ptw_neg pairs.
// local
[[nodiscard]] AlVal xa_air_ni_rpo(auto rpo, auto blocks, auto blkidx, auto pred_cnt, auto idom, auto valtbl, auto join_m, auto env_m, auto edits) {
  if (al_is_null(rpo)) {
    return edits;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_if(al_has(edits, b), [&]() { return al_get(edits, b); }, [&]() { return al_vec_ref(blocks, b); });
    const auto id = al_if((b > int64_t{0}), [&]() { return al_get(idom, b); }, [&]() { return nullptr; });
    const auto env0 = [&]() -> AlVal {
      if (al_is_null(id)) {
        return AlMap{};
      } else {
        const auto ev = al_get(env_m, id);
        if (al_is_null(ev)) {
          return AlMap{};
        } else {
          return ev;
        }
      }
    }();
    const auto jh = al_get(join_m, b);
    const auto env = al_if(al_is_null(jh), [&]() { return env0; }, [&]() { return al_put(env0, al_cat(al_str(al_len(al_nth(int64_t{0}, jh))), ":", al_nth(int64_t{0}, jh), ":", al_nth(int64_t{1}, jh)), al_nth(int64_t{2}, jh)); });
    const auto tm = xa_air_blk_term(blk);
    const auto nedits = [&]() -> AlVal {
      if ((al_len(env) == int64_t{0}) ||
        al_is_null(tm) ||
        (!(al_equal(al_str(xa_air_term_op(tm)), "br")))) {
        return edits;
      } else {
        const auto as = xa_air_term_args(tm);
        if ((!al_is_pair(as)) ||
          (!al_is_pair(al_tail(as))) ||
          (!al_is_pair(al_tail(al_tail(as)))) ||
          (!(al_eq(xa_air_v_op_tag(al_nth(int64_t{0}, as)), al_sym("var"))))) {
          return edits;
        } else {
          const auto up = xa_air_ni_ult_pair(xa_air_v_op_arg1(al_nth(int64_t{0}, as)), valtbl, blocks);
          const auto jidx = al_if(al_is_null(up), [&]() { return nullptr; }, [&]() { return al_get(env, al_cat(al_str(al_len(al_head(up))), ":", al_head(up), ":", al_tail(up))); });
          const auto tr = al_nth(int64_t{1}, as);
          const auto fr = al_nth(int64_t{2}, as);
          if (al_is_null(jidx)) {
            return edits;
          } else if (al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")) &&
            al_is_null(xa_air_v_op_arg2(fr)) &&
            al_truthy([&]() -> AlVal {
              const auto ta = xa_air_v_op_arg2(tr);
              const auto fid = al_get(blkidx, xa_air_v_op_arg1(fr));
              return al_and(
                al_is_pair(ta),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(ta)),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("var")),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xa_air_v_op_arg1(al_head(ta)), al_head(up)),
                            [&]() -> AlVal {
                              return al_and(
                                (!al_is_null(fid)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(al_get(pred_cnt, fid), int64_t{1}),
                                    [&]() -> AlVal {
                                      return xa_air_ni_neg_step_p(
                                        al_vec_ref(blocks, fid),
                                        al_head(up),
                                        al_tail(up),
                                        xa_air_v_op_arg1(tr),
                                        valtbl,
                                        blocks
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
            }())) {
            const auto nt = xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), xa_air_v_op_arg1(tr), al_list(al_list(al_sym("var"), jidx)))),
              xa_air_term_src(tm),
              xa_air_term_attrs(tm)
            );
            return al_put(edits, b, xa_air_mk_blk(
              b,
              xa_air_blk_name(blk),
              xa_air_blk_params(blk),
              xa_air_blk_insts(blk),
              nt,
              xa_air_blk_attrs(blk)
            ));
          } else if (al_eq(xa_air_v_op_tag(tr), al_sym("blk-ref")) &&
            al_is_null(xa_air_v_op_arg2(tr)) &&
            al_eq(xa_air_v_op_tag(fr), al_sym("blk-ref")) &&
            al_is_null(xa_air_v_op_arg2(fr))) {
            const auto tid = al_get(blkidx, xa_air_v_op_arg1(tr));
            const auto fid = al_get(blkidx, xa_air_v_op_arg1(fr));
            const auto fblk = [&]() -> AlVal {
              if ((!al_is_null(tid)) &&
                al_equal(al_get(pred_cnt, tid), int64_t{1}) &&
                (!(al_has(edits, tid)))) {
                return al_vec_ref(blocks, tid);
              } else {
                return nullptr;
              }
            }();
            const auto cblk = al_if(((!al_is_null(fid)) && al_equal(al_get(pred_cnt, fid), int64_t{1})), [&]() { return al_vec_ref(blocks, fid); }, [&]() { return nullptr; });
            const auto finfo = al_if(((!al_is_null(fblk)) && (!al_is_null(cblk))), [&]() { return xa_air_ni_fast_store(fblk, al_head(up), valtbl, blocks); }, [&]() { return nullptr; });
            if ((!al_is_null(finfo)) &&
              al_truthy(xa_air_ni_ptw_cold_ok_p(
                cblk,
                al_head(up),
                al_tail(up),
                finfo,
                xa_air_blk_term(fblk),
                blocks,
                blkidx,
                valtbl
              ))) {
              const auto nt = xa_air_mk_term(
                "jump",
                al_list(al_list(al_sym("blk-ref"), xa_air_v_op_arg1(tr), nullptr)),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
              );
              return al_put(al_put(edits, tid, xa_air_ni_rw_fast_blk(fblk, al_nth(int64_t{0}, finfo), jidx, al_nth(int64_t{4}, finfo))), b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                nt,
                xa_air_blk_attrs(blk)
              ));
            } else {
              return edits;
            }
          } else {
            return edits;
          }
        }
      }
    }();
    return xa_air_ni_rpo(
      al_tail(rpo),
      blocks,
      blkidx,
      pred_cnt,
      idom,
      valtbl,
      join_m,
      al_put(env_m, b, env),
      nedits
    );
  }
}

/// Public entry: Normalized-index domination over `-O2` functions.
[[nodiscard]] AlVal xa_air_opt_l_norm_idx_fn(auto fn) {
  const auto attrs = xa_air_fn_attrs(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks);
  if ((nb < int64_t{4}) ||
    (!(al_truthy(xa_air_v_has_attr_p(attrs, "loop-opt")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")) ||
      al_truthy(xa_air_v_has_attr_p(attrs, "noguard"))))) {
    return fn;
  } else {
    const auto blkidx = xa_air_fn_blkidx(fn);
    const auto valtbl = xa_air_fn_valtbl(fn);
    const auto pri = xa_air_opt_blks_pri(blocks, blkidx);
    const auto preds_m = al_nth(int64_t{0}, pri);
    const auto rpo = al_nth(int64_t{1}, pri);
    const auto idom = al_nth(int64_t{2}, pri);
    const auto pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, int64_t{0}, nb, blkidx, AlMap{});
    const auto join_m = xa_air_ni_scan_joins(blocks, int64_t{0}, nb, preds_m, pred_cnt, blkidx, valtbl, AlMap{});
    if (al_len(join_m) == int64_t{0}) {
      return fn;
    } else {
      const auto edits = xa_air_ni_rpo(rpo, blocks, blkidx, pred_cnt, idom, valtbl, join_m, AlMap{}, AlMap{});
      if (al_len(edits) == int64_t{0}) {
        return fn;
      } else {
        return xa_air_opt_l_cfg_dce(
          xa_air_opt_rebuild_fn_bi(
            fn,
            xa_air_opt_h_merge_blks(blocks, int64_t{0}, nb, edits, nullptr),
            blkidx
          )
        );
      }
    }
  }
}

/// Stamp `"fix"` onto any `val` param whose closed-world KD seed is a singleton tagged-fixnum constant `(w . w)` with `(w & 7) == 0`.
// local
[[nodiscard]] AlVal xa_air_opt_kd_stamp_fix_ps(auto ps, auto tup, auto acc, auto chg) {
  if (al_is_null(ps) || al_is_null(tup)) {
    return al_cons(al_reverse(acc), chg);
  } else {
    const auto p = al_head(ps);
    const auto iv = al_head(tup);
    const auto fs = xa_air_v_param_facts(p);
    const auto add_p = (al_is_pair(iv) &&
      al_equal(al_str(xa_air_v_param_type(p)), "val") &&
      (al_head(iv) == al_tail(iv)) &&
      (xa_air_opt_kb_and(al_head(iv), int64_t{7}) == int64_t{0}) &&
      (!(al_truthy(xa_air_v_has_fact_p(fs, "fix")))));
    const auto np = al_if(al_truthy(add_p), [&]() { return al_list(xa_air_v_param_name(p), xa_air_v_param_type(p), al_cons("fix", fs)); }, [&]() { return p; });
    return xa_air_opt_kd_stamp_fix_ps(
      al_tail(ps),
      al_tail(tup),
      al_cons(np, acc),
      al_or(chg, [&]() -> AlVal { return add_p; })
    );
  }
}

/// Sync proven singleton-fixnum KD entry seeds onto `fn` and entry-block params when entry has no internal predecessors.
[[nodiscard]] AlVal xa_air_opt_kd_stamp_fix_fn(auto fn, auto tup) {
  const auto blks = xa_air_fn_blocks(fn);
  const auto nb = al_len(blks);
  if ((nb == int64_t{0}) ||
    al_truthy(xa_air_opt_h_inline_entry_has_pred_p(blks, int64_t{0}, nb, xa_air_fn_blkidx(fn)))) {
    return fn;
  } else {
    const auto b0 = al_at_c<0>(blks);
    const auto fp = xa_air_opt_kd_stamp_fix_ps(xa_air_fn_params(fn), tup, nullptr, nullptr);
    const auto bp = xa_air_opt_kd_stamp_fix_ps(xa_air_blk_params(b0), tup, nullptr, nullptr);
    if ((!al_truthy(al_tail(fp))) && (!al_truthy(al_tail(bp)))) {
      return fn;
    } else {
      const auto nb0 = xa_air_mk_blk(
        int64_t{0},
        xa_air_blk_name(b0),
        al_head(bp),
        xa_air_blk_insts(b0),
        xa_air_blk_term(b0),
        xa_air_blk_attrs(b0)
      );
      const auto nblks = xa_air_opt_h_merge_blks(blks, int64_t{0}, nb, al_put(AlMap{}, int64_t{0}, nb0), nullptr);
      const auto fn1 = xa_air_mk_fn(
        xa_air_fn_name(fn),
        al_head(fp),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        nblks,
        AlMap{},
        nullptr,
        AlMap{},
        xa_air_fn_attrs(fn)
      );
      return xa_air_opt_rebuild_fn(fn1, nblks);
    }
  }
}

