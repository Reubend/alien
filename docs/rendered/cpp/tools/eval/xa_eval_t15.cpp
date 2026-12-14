// [Alien pure view (cpp) | 228 fns, 0 structs | 1 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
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
inline AlVal al_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] AlVal xae_t15_add_cns_trait(std::string tp, std::string tr, auto cns);
[[nodiscard]] AlVal xae_t15_parse_where_loop(auto ps, std::string nstr, auto acc);
[[nodiscard]] bool xae_t15_chk_rec_fields_depth(auto fields, auto smap, auto tpset, int64_t depth);
[[nodiscard]] bool xae_t15_chk_list_depth(auto xs, auto smap, auto tpset, int64_t depth);
[[nodiscard]] bool xae_t15_rec_args_shape_p(auto args);
[[nodiscard]] AlVal xae_t15_alias_refs_rec_args(auto args, auto tpset, auto smap, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t15_expand_rec_args(auto args, auto smap, auto tpset, auto submap, auto visiting, auto budget, auto acc, auto sz);
[[nodiscard]] AlVal xae_t15_repeat_any(int64_t n, auto acc);
[[nodiscard]] AlVal xae_t15_pts_to_sexp(auto pts, auto acc);
[[nodiscard]] AlVal xae_t15_mod_add_assocs_loop(auto items, int64_t ar, auto typmap);
[[nodiscard]] AlVal xae_t15_mod_rw_rec_args(auto args, auto tpset, auto env, auto lex, auto acc);
[[nodiscard]] AlVal xae_t15_prescan_trait_assocs(auto items, std::string tname, int64_t ar, auto smap);
[[nodiscard]] AlVal xae_t15_parse_assoc_bounds(auto bs, std::string anm, std::string tname, auto smap, auto acc);
[[nodiscard]] AlVal xae_t15_expand_bare_assoc_list(auto xs, auto amap, auto tps, auto acc);
[[nodiscard]] AlVal xae_t15_syms_of_strs(auto ss, auto acc);
[[nodiscard]] bool xae_t15_quote_or_eff_p(auto x);
[[nodiscard]] bool xae_t15_rec_fields_mention_tp_p(auto fields, std::string tp, auto smap);
[[nodiscard]] bool xae_t15_list_mentions_tp_p(auto xs, std::string tp, auto smap);
[[nodiscard]] AlVal xae_t15_param_tys(auto ps, auto acc);
[[nodiscard]] bool xae_t15_list_has_uniq_p(auto xs);
[[nodiscard]] AlVal xae_t15_find_assoc(auto assocs, std::string nm);
[[nodiscard]] AlVal xae_t15_chk_all_assocs_bound(auto assocs, auto bmap, std::string tname, std::string key);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_parse_ctor_vars(auto args, auto tpset, std::string tname, auto seen, auto acc);
[[nodiscard]] bool xae_t15_chk_overlap_loop(auto entries, auto pats, std::string key, std::string tname);
[[nodiscard]] AlVal xae_t15_subst_many_list(auto xs, auto submap, auto acc);
[[nodiscard]] AlVal xae_t15_add_assoc_subs(auto ks, auto abinds, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_eval_impl_conc(auto targets, auto items, auto trec, std::string tname, auto smap, auto genv);
[[nodiscard]] AlVal xae_t15_conc_pats(auto tys, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_eval_impl_par(auto tpdecls, auto targets, auto items, auto trec, std::string tname, auto smap, auto genv);
[[nodiscard]] AlVal xae_t15_rt_bind_args(auto ps, auto args, auto tps, auto smap, auto acc);
[[nodiscard]] std::string xae_t15_rt_tuple_str(auto tps, auto vmap, auto smap, auto acc);
[[nodiscard]] AlVal xae_t15_rt_find_impl(auto entries, auto tps, auto vmap, auto smap);
[[nodiscard]] AlVal xae_t15_rt_find_best(auto entries, auto tps, auto vmap, auto smap, auto best, int64_t best_sc);
[[nodiscard]] bool xae_t15_chk_hdr_det_loop(auto tps, std::string fname, auto ptys, auto rawret, auto smap);
[[nodiscard]] bool xae_t15_form_uses_p(auto x);
[[nodiscard]] AlVal xae_t15_collect_prog_ctx(auto forms, auto smap);
[[nodiscard]] AlVal xae_t15_collect_loop(auto forms, auto smap, auto traits, auto impls, auto methods, auto fsigs);
[[nodiscard]] AlVal xae_t15_scan_trait_assocs(auto items, auto acc);
[[nodiscard]] AlVal xae_t15_scan_trait_ms(auto items, std::string tnm, auto tps, auto amap, auto acc);
[[nodiscard]] AlVal xae_t15_scan_trait_dflts(auto items, auto acc);
[[nodiscard]] AlVal xae_t15_reg_method_sigs(auto ms, std::string tnm, auto methods);
[[nodiscard]] AlVal xae_t15_scan_impl_rec(auto args, auto smap, auto impls);
[[nodiscard]] std::string xae_t15_raw_impl_key(auto targs, auto itpset, auto acc);
[[nodiscard]] AlVal xae_t15_scan_assoc_binds(auto items, auto acc);
[[nodiscard]] bool xae_t15_rec_audit_forms(auto forms, auto ctx);
[[nodiscard]] bool xae_t15_rec_audit_top(auto f, auto ctx);
[[nodiscard]] bool xae_t15_rec_audit_impl_items(auto items, auto ctx);
[[nodiscard]] AlVal xae_t15_fields_to_map(auto fields, auto smap, auto tpset, auto acc);
[[nodiscard]] bool xae_t15_rec_fields_have_eff_p(auto ks, auto fmap);
[[nodiscard]] bool xae_t15_chk_rec_sub(auto act, auto exp_);
[[nodiscard]] bool xae_t15_chk_rec_exp_keys(auto ks, auto a_cl, auto a_fm, auto e_fm);
[[nodiscard]] bool xae_t15_chk_rec_no_extra(auto ks, auto e_fm);
[[nodiscard]] AlVal xae_t15_infer_map_lit_loop(auto args, auto env, auto wfmap, auto ctx, auto acc);
[[nodiscard]] bool xae_t15_rec_audit_def(auto f, auto ctx);
[[nodiscard]] AlVal xae_t15_bind_rec_params(auto ps, auto smap, auto tpset, auto env);
[[nodiscard]] AlVal xae_t15_rec_seq_ty(auto es, auto env, auto want, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_expr_ty(auto e, auto env, auto want, auto ctx);
[[nodiscard]] bool xae_t15_builtin_head_p(std::string h, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_cont_lit(auto args, auto env, auto want, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_mv_prod_tys(auto prod, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_expr_list_tys(auto es, auto env, auto ctx, auto acc);
[[nodiscard]] AlVal xae_t15_rec_bind_vars(auto vs, auto ptys, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_op_get(auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_op_get_or(auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_op_put(auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_op_del(auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rec_op_merge(auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_merge_fmaps(auto ks, auto f1, auto f2);
[[nodiscard]] AlVal xae_t15_rec_walk_args(auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_rem_keys(auto ks, auto m);
[[nodiscard]] AlVal xae_t15_rec_audit_call(std::string h, auto args, auto env, auto ctx);
[[nodiscard]] AlVal xae_t15_subst_row_ret(auto rty, auto rmap);
[[nodiscard]] AlVal xae_t15_add_row_fields(auto ks, auto r_fm, auto out_fm);
[[nodiscard]] AlVal xae_t15_rec_audit_call_args(auto args, auto ptys, auto env, auto smap, auto tpset, auto ctx, auto rmap);
[[nodiscard]] AlVal xae_t15_stamp_forms(auto forms, auto ctx, auto acc);
[[nodiscard]] AlVal xae_t15_stamp_top(auto f, auto ctx);
[[nodiscard]] AlVal xae_t15_impl_synth_dflts(auto ihdr, auto items, auto ctx);
[[nodiscard]] AlVal xae_t15_impl_def_names(auto items, auto acc);
[[nodiscard]] AlVal xae_t15_subst_supers(auto sups, auto submap, auto acc);
[[nodiscard]] AlVal xae_t15_synth_dflts_loop(auto dflts, auto defined, auto submap, auto scope, auto ctx, auto acc);
[[nodiscard]] AlVal xae_t15_subst_param_specs(auto ps, auto submap, auto acc);
[[nodiscard]] AlVal xae_t15_stamp_impl_items(auto items, auto ctx, auto acc);
[[nodiscard]] AlVal xae_t15_stamp_def(auto f, auto ctx);
[[nodiscard]] AlVal xae_t15_stamp_bind_params(auto ps, auto env);
[[nodiscard]] AlVal xae_t15_stamp_seq(auto es, auto env, auto want, auto scope, auto ctx, auto acc);
[[nodiscard]] AlVal xae_t15_canon_ty(auto t0);
[[nodiscard]] AlVal xae_t15_canon_list(auto xs, auto acc);
[[nodiscard]] AlVal xae_t15_canon_fields(auto fields, auto acc);
[[nodiscard]] AlVal xae_t15_select_impl_loop(auto entries, auto targets);
[[nodiscard]] bool xae_t15_impl_tuple_match_p(auto itargs, auto targets, auto itpset);
[[nodiscard]] AlVal xae_t15_scope_matches(auto scope, std::string tnm, auto tps, auto binds, auto acc);
[[nodiscard]] bool xae_t15_tuple_agrees_p(auto tps, auto cargs, auto binds);
[[nodiscard]] AlVal xae_t15_bind_tuple(auto tps, auto cargs, auto binds);
[[nodiscard]] AlVal xae_t15_infer_arg_tys(auto args, auto env, auto ctx, auto acc);
[[nodiscard]] AlVal xae_t15_stamp_call_args(auto args, auto ptys, auto env, auto scope, auto ctx, auto acc);
[[nodiscard]] bool xae_t15_chk_cns_traits(auto trs, auto ty, auto ctx);
[[nodiscard]] bool xae_t15_wcons_mentions_tp_p(auto wcons, std::string tp);
[[nodiscard]] bool xae_t15_sexp_has_sym_p(auto x, std::string tp);
[[nodiscard]] AlVal xae_t15_subst_wcons_scope(auto wcons, auto binds, auto acc);
[[nodiscard]] bool xae_t15_body_has_mp_call_p(auto expr, auto ctx);
[[nodiscard]] bool xae_t15_body_calls_fn_p(auto expr, std::string fnm);
[[nodiscard]] AlVal xae_t15_zip_let_bnds(auto ps, auto sargs, auto acc);
[[nodiscard]] AlVal xae_t15_stamp_expr(auto e, auto env, auto want, auto scope, auto ctx);
[[nodiscard]] AlVal xae_t15_stamp_all_want(auto args, auto ewant, auto env, auto scope, auto ctx, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_stamp_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto scope, auto ctx, auto acc);

/// True when `s` is a keyword symbol name (`:foo`, length >= 2).
[[nodiscard]] bool xae_t15_kw_sym_p(std::string s) {
  return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{58}));
}

/// True when `s` is a structural record type head (`record` or `!record`).
[[nodiscard]] bool xae_t15_record_head_p(std::string s) {
  return (al_equal(s, "record") || al_equal(s, "!record"));
}

/// True when `texpr` is a `(record ...)` or `(!record ...)` list form.
[[nodiscard]] bool xae_t15_record_form_p(auto texpr) {
  return (al_is_pair(texpr) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    xae_t15_record_head_p(al_string_downcase(al_str(al_head(texpr)))));
}

/// True when `x` is a `(:type ...)` associated-type declaration or binding entry.
[[nodiscard]] bool xae_t15_assoc_form_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    al_equal(al_string_downcase(al_str(al_head(x))), ":type"));
}

/// Rejects a declared type, trait, or associated-type name whose raw spelling (or module base name) starts with a space.
[[nodiscard]] bool xae_t15_chk_no_lead_space(std::string raw) {
  const auto base = al_tail(xae_split_mod_prefix(raw));
  if (((al_len(raw) > int64_t{0}) && (al_at_c<0>(raw) == int64_t{32})) ||
    ((al_len(base) > int64_t{0}) && (al_at_c<0>(base) == int64_t{32}))) {
    return al_truthy(xae_raise(al_cat("Type error: type name |", raw, "| is reserved: names may not start with a space")));
  } else {
    return true;
  }
}

/// Validates a struct/data declared type name against leading spaces, keywords, and the reserved `record` builtin.
[[nodiscard]] bool xae_t15_chk_decl_type_name(std::string raw, std::string errpfx) {
  [[maybe_unused]] const auto _sp = xae_t15_chk_no_lead_space(raw);
  const auto low = al_string_downcase(raw);
  const auto base = al_tail(xae_split_mod_prefix(low));
  if (al_equal(base, "record") || al_equal(base, "dyn") || xae_t15_kw_sym_p(base)) {
    return al_truthy(xae_raise(al_cat(errpfx, ": invalid type name ", raw)));
  } else {
    return true;
  }
}

/// Shared Section 2.2 parameterized-impl predicate: parameterized iff the second element is a proper list
/// whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
[[nodiscard]] bool xae_t15_impl_par_form_p(auto args) {
  return (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_truthy(xae_proper_list_p(args)) &&
    al_truthy(xae_proper_list_p(al_head(args))) &&
    al_truthy([&]() -> AlVal {
      const auto y = al_head(al_tail(args));
      return al_and(
        al_is_pair(y),
        [&]() -> AlVal {
          return al_and(
            xae_proper_list_p(y),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_tail(y)),
                [&]() -> AlVal {
                  return al_and(
                    al_is_sym(al_head(y)),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(al_head(y))),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto bn = xae_base_name(al_string_downcase(al_str(al_head(y))));
                            return ((!al_truthy(xae_impl_def_head_p(al_sym(bn)))) && (!xae_t15_kw_sym_p(bn)));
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
    }()));
}

/// Parses one constraint inside a `:where` tail: `(Trait T1 ... Tn)` or `(= (Assoc T1 ... Tn) T)`.
// local
[[nodiscard]] AlVal xae_t15_parse_where_one(auto c, std::string nstr) {
  if (!(al_is_pair(c) &&
    al_truthy(xae_proper_list_p(c)) &&
    al_is_sym(al_head(c)) &&
    (!al_is_null(al_head(c))))) {
    return xae_raise(al_cat("Type error: malformed :where constraint ", xae_format_sexp(c), " in ", nstr));
  } else {
    const auto hd = al_string_downcase(al_str(al_head(c)));
    const auto n = xae_proper_list_len_loop(c, int64_t{0});
    if (al_equal(hd, "=")) {
      if ((n == int64_t{3}) &&
        al_is_pair(al_head(al_tail(c))) &&
        al_truthy(xae_proper_list_p(al_head(al_tail(c)))) &&
        al_is_sym(al_head(al_head(al_tail(c)))) &&
        (!al_is_null(al_head(al_head(al_tail(c))))) &&
        al_is_pair(al_tail(al_head(al_tail(c))))) {
        return std::vector<AlVal>{
          al_sym("eq"),
          al_string_downcase(al_str(al_head(al_head(al_tail(c))))),
          al_tail(al_head(al_tail(c))),
          al_nth(int64_t{2}, c),
        };
      } else {
        return xae_raise(al_cat("Type error: malformed equality constraint ", xae_format_sexp(c), " in ", nstr));
      }
    } else if ((n < int64_t{2}) || al_truthy(xae_sym_bang_p(al_head(c))) || xae_t15_kw_sym_p(hd)) {
      return xae_raise(al_cat("Type error: malformed :where constraint ", xae_format_sexp(c), " in ", nstr));
    } else {
      return std::vector<AlVal>{al_sym("trait"), hd, al_tail(c)};
    }
  }
}

/// Parses a non-empty `:where` tail inside a generic function header.
[[nodiscard]] AlVal xae_t15_parse_where_tail(auto ps, std::string nstr, [[maybe_unused]] auto seen) {
  if (!al_is_pair(ps)) {
    return xae_raise("Type error: :where needs at least one constraint");
  } else {
    return xae_t15_parse_where_loop(ps, nstr, nullptr);
  }
}

/// Merges single-parameter `:where (Trait a)` constraints on header type variables into the shorthand constraint alist `cns`.
[[nodiscard]] AlVal xae_t15_merge_unary_wcons(auto wcons, auto tpset, auto cns) {
  if (!al_is_pair(wcons)) {
    return cns;
  } else {
    const auto w = al_head(wcons);
    const auto tp = xae_t18b_unary_wcon_tp(w, tpset);
    return xae_t15_merge_unary_wcons(
      al_tail(wcons),
      tpset,
      al_if(al_is_null(tp), [&]() { return cns; }, [&]() { return xae_t15_add_cns_trait(tp, al_at_c<1>(w), cns); })
    );
  }
}

/// Adds trait `tr` to `tp`'s constraint list inside `cns`.
// local
[[nodiscard]] AlVal xae_t15_add_cns_trait(std::string tp, std::string tr, auto cns) {
  if (!al_is_pair(cns)) {
    return al_list(al_list(tp, tr));
  } else if (al_equal(al_head(al_head(cns)), tp)) {
    if (al_truthy(xae_eff_member_p(tr, al_tail(al_head(cns))))) {
      return cns;
    } else {
      return al_cons(al_cons(tp, al_cons(tr, al_tail(al_head(cns)))), al_tail(cns));
    }
  } else {
    return al_cons(al_head(cns), xae_t15_add_cns_trait(tp, tr, al_tail(cns)));
  }
}

/// Accumulates parsed `:where` constraints in declaration order.
// local
[[nodiscard]] AlVal xae_t15_parse_where_loop(auto ps, std::string nstr, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xae_t15_parse_where_loop(
      al_tail(ps),
      nstr,
      al_cons(xae_t15_parse_where_one(al_head(ps), nstr), acc)
    );
  }
}

/// Lexicographic byte comparison `a < b` on strings.
// local
[[nodiscard]] bool xae_t15_str_lt_loop(std::string a, std::string b, int64_t i, int64_t na, int64_t nb) {
  if (i >= na) {
    return (i < nb);
  } else if (i >= nb) {
    return false;
  } else if (al_at(a, i) == al_at(b, i)) {
    return xae_t15_str_lt_loop(a, b, al_fx_add(i, int64_t{1}), na, nb);
  } else {
    return (al_at(a, i) < al_at(b, i));
  }
}

/// True when string `a` sorts lexicographically before string `b`.
// local
[[nodiscard]] bool xae_t15_str_lt_p(std::string a, std::string b) {
  return xae_t15_str_lt_loop(a, b, int64_t{0}, al_len(a), al_len(b));
}

/// Inserts one parsed field `#(key opt-p ftype)` into an ascending-by-key sorted list.
// local
[[nodiscard]] AlVal xae_t15_insert_field(auto fld, auto sorted) {
  if (al_is_null(sorted)) {
    return al_list(fld);
  } else if (xae_t15_str_lt_p(al_at_c<0>(fld), al_at_c<0>(al_head(sorted)))) {
    return al_cons(fld, sorted);
  } else {
    return al_cons(al_head(sorted), xae_t15_insert_field(fld, al_tail(sorted)));
  }
}

/// Parses one field spec `(:key T)` or `(:key :opt T)` into `#(key-str opt-p ftype)`.
// local
[[nodiscard]] AlVal xae_t15_parse_rec_field(auto f) {
  const auto n = al_if(al_is_pair(f), [&]() { return xae_proper_list_len_loop(f, int64_t{0}); }, [&]() { return int64_t{-1}; });
  if ((n == int64_t{2}) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
    const auto ks = al_string_downcase(al_str(al_head(f)));
    if (!xae_t15_kw_sym_p(ks)) {
      return xae_raise(al_cat("Type error: record key must be a keyword symbol, got ", al_str(al_head(f))));
    } else {
      return std::vector<AlVal>{ks, nullptr, al_head(al_tail(f))};
    }
  } else if ((n == int64_t{3}) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_is_sym(al_head(al_tail(f))) &&
    (!al_is_null(al_head(al_tail(f)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(f)))), ":opt")) {
    const auto ks = al_string_downcase(al_str(al_head(f)));
    if (!xae_t15_kw_sym_p(ks)) {
      return xae_raise(al_cat("Type error: record key must be a keyword symbol, got ", al_str(al_head(f))));
    } else {
      return std::vector<AlVal>{ks, true, al_nth(int64_t{2}, f)};
    }
  } else {
    return xae_raise(al_cat("Type error: malformed record field ", xae_format_sexp(f), ", expected (:key T) or (:key :opt T)"));
  }
}

/// Walks record arguments after `record`/`!record`, collecting sorted fields, openness, and optional row variable.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t15_parse_rec_args(auto args, auto seen, auto sorted) {
  if (al_is_null(args)) {
    return std::make_tuple(true, sorted, nullptr);
  } else if (!al_is_pair(args)) {
    return xae_raise(al_cat("Type error: malformed record type tail ", xae_format_sexp(args)));
  } else {
    const auto a = al_head(args);
    const auto rest = al_tail(args);
    if (al_is_sym(a) && (!al_is_null(a)) && al_equal(al_string_downcase(al_str(a)), "&open")) {
      if (al_is_null(rest)) {
        return std::make_tuple(nullptr, sorted, nullptr);
      } else if (al_is_pair(rest) &&
        al_is_null(al_tail(rest)) &&
        al_is_sym(al_head(rest)) &&
        (!al_is_null(al_head(rest)))) {
        return std::make_tuple(nullptr, sorted, al_string_downcase(al_str(al_head(rest))));
      } else {
        return xae_raise("Type error: &open must end a record type");
      }
    } else if (al_is_pair(a)) {
      const auto fld = xae_t15_parse_rec_field(a);
      const auto ks = al_at_c<0>(fld);
      if (al_has(seen, ks)) {
        return xae_raise(al_cat("Type error: duplicate record key ", ks));
      } else {
        return xae_t15_parse_rec_args(rest, al_put(seen, ks, true), xae_t15_insert_field(fld, sorted));
      }
    } else {
      return xae_raise(al_cat("Type error: malformed record field ", xae_format_sexp(a), ", expected (:key T) or (:key :opt T)"));
    }
  }
}

/// Parses a `(record ...)` or `(!record ...)` form into `#(closed fields rowvar is-bang)`.
[[nodiscard]] AlVal xae_t15_parse_record(auto texpr) {
  const auto hd = al_head(texpr);
  const auto isb = xae_sym_bang_p(hd);
  const auto [closed, fields, rvar] = xae_t15_parse_rec_args(al_tail(texpr), AlMap{}, nullptr);
  return std::vector<AlVal>{closed, fields, rvar, isb};
}

/// Checks record nesting depth (including through expanded aliases) against the 16-level cap.
// local
[[nodiscard]] bool xae_t15_chk_rec_depth(auto texpr, auto smap, auto tpset, int64_t depth) {
  if (depth > int64_t{16}) {
    return al_truthy(xae_raise("Type error: record type nests deeper than 16 levels"));
  } else {
    const auto et = xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{});
    if (xae_t15_record_form_p(et)) {
      if (depth >= int64_t{16}) {
        return al_truthy(xae_raise("Type error: record type nests deeper than 16 levels"));
      } else {
        const auto rec = xae_t15_parse_record(et);
        return xae_t15_chk_rec_fields_depth(al_at_c<1>(rec), smap, tpset, al_fx_add(depth, int64_t{1}));
      }
    } else if (al_truthy(xae_t12_refine_p(et, smap, tpset))) {
      return xae_t15_chk_rec_depth(al_head(et), smap, tpset, depth);
    } else if (al_truthy(xae_t12_quote_type_p(et))) {
      return true;
    } else if (al_is_pair(et) &&
      al_truthy(xae_proper_list_p(et)) &&
      al_is_sym(al_head(et)) &&
      (!al_is_null(al_head(et))) &&
      al_truthy([&]() -> AlVal {
        const auto hs = al_string_downcase(al_str(al_head(et)));
        return (al_equal(hs, "fn") || al_equal(hs, "function"));
      }())) {
      if (al_is_pair(al_tail(et)) && al_is_pair(al_tail(al_tail(et)))) {
        if (al_is_pair(al_head(al_tail(et))) && al_truthy(xae_proper_list_p(al_head(al_tail(et))))) {
          (void)(xae_t15_chk_list_depth(al_head(al_tail(et)), smap, tpset, depth));
        } else {
          (void)(true);
        }
        return xae_t15_chk_rec_depth(al_nth(int64_t{2}, et), smap, tpset, depth);
      } else {
        return true;
      }
    } else if (al_is_pair(et) && al_truthy(xae_proper_list_p(et))) {
      return xae_t15_chk_list_depth(al_tail(et), smap, tpset, depth);
    } else {
      return true;
    }
  }
}

/// Checks nesting depth across all parsed field types of a record.
// local
[[nodiscard]] bool xae_t15_chk_rec_fields_depth(auto fields, auto smap, auto tpset, int64_t depth) {
  if (al_is_null(fields)) {
    return true;
  } else {
    (void)(xae_t15_chk_rec_depth(al_at_c<2>(al_head(fields)), smap, tpset, depth));
    return xae_t15_chk_rec_fields_depth(al_tail(fields), smap, tpset, depth);
  }
}

/// Checks nesting depth across elements of a compound non-record type expression.
// local
[[nodiscard]] bool xae_t15_chk_list_depth(auto xs, auto smap, auto tpset, int64_t depth) {
  if (al_is_null(xs)) {
    return true;
  } else {
    (void)(xae_t15_chk_rec_depth(al_head(xs), smap, tpset, depth));
    return xae_t15_chk_list_depth(al_tail(xs), smap, tpset, depth);
  }
}

/// Validates every field type inside a parsed record field list.
// local
[[nodiscard]] bool xae_t15_validate_rec_fields(auto fields, auto smap, auto tpset, auto effset, int64_t depth) {
  if (al_is_null(fields)) {
    return true;
  } else {
    const auto ft = al_at_c<2>(al_head(fields));
    (void)(xae_t21_chk_rec_field_no_lin(ft));
    (void)(xae_validate_type_expr(ft, smap, tpset, effset, true, nullptr));
    (void)(xae_t15_chk_rec_depth(ft, smap, tpset, al_fx_add(depth, int64_t{1})));
    return xae_t15_validate_rec_fields(al_tail(fields), smap, tpset, effset, depth);
  }
}

/// Validates `(record ...)` and `(!record ...)` syntax, uniqueness placement, row variable scope, field types, and depth.
[[nodiscard]] bool xae_t15_validate_record(auto texpr, auto smap, auto tpset, auto effset, auto intarg, auto isb, int64_t depth) {
  if (al_truthy(isb) && al_truthy(intarg)) {
    return al_truthy(xae_raise("Type error: uniqueness annotation ! is only allowed at top level"));
  } else {
    const auto rec = xae_t15_parse_record(texpr);
    const auto fields = al_at_c<1>(rec);
    const auto rvar = al_at_c<2>(rec);
    if ((!al_is_null(rvar)) && (!(al_truthy(xae_lr_tp_p(tpset, rvar))))) {
      return al_truthy(xae_raise(al_cat("Type error: row variable ", rvar, " is not declared in the header")));
    } else {
      return xae_t15_validate_rec_fields(fields, smap, tpset, effset, depth);
    }
  }
}

/// Shape predicate for `xae-type-expr-p` recognizing `(record ...)` and `(!record ...)` without raising.
[[nodiscard]] bool xae_t15_record_type_expr_p(auto expr, [[maybe_unused]] auto smap, [[maybe_unused]] auto tpset) {
  return xae_t15_rec_args_shape_p(al_tail(expr));
}

/// Checks whether record argument items have the syntactic shape of field specs plus optional trailing `&open [r]`.
// local
[[nodiscard]] bool xae_t15_rec_args_shape_p(auto args) {
  if (al_is_null(args)) {
    return true;
  } else if (al_is_sym(al_head(args)) &&
    (!al_is_null(al_head(args))) &&
    al_equal(al_string_downcase(al_str(al_head(args))), "&open")) {
    return (al_is_null(al_tail(args)) ||
      (al_is_null(al_tail(al_tail(args))) &&
        al_is_sym(al_head(al_tail(args))) &&
        (!al_is_null(al_head(al_tail(args))))));
  } else if (al_is_pair(al_head(args)) &&
    al_truthy(xae_proper_list_p(al_head(args))) &&
    al_is_sym(al_head(al_head(args))) &&
    (!al_is_null(al_head(al_head(args)))) &&
    xae_t15_kw_sym_p(al_string_downcase(al_str(al_head(al_head(args)))))) {
    const auto n = xae_proper_list_len_loop(al_head(args), int64_t{0});
    return (((n == int64_t{2}) ||
        ((n == int64_t{3}) &&
          al_is_sym(al_head(al_tail(al_head(args)))) &&
          al_equal(al_string_downcase(al_str(al_head(al_tail(al_head(args))))), ":opt"))) &&
      xae_t15_rec_args_shape_p(al_tail(args)));
  } else {
    return false;
  }
}

/// Collects alias references inside a `(record ...)` / `(!record ...)` type expression for cycle checks.
[[nodiscard]] AlVal xae_t15_alias_refs_record(auto texpr, auto tpset, auto smap, auto acc) {
  return xae_t15_alias_refs_rec_args(al_tail(texpr), tpset, smap, acc);
}

/// Walks record field specs collecting alias names from field value types.
// local
[[nodiscard]] AlVal xae_t15_alias_refs_rec_args(auto args, auto tpset, auto smap, auto acc) {
  if (!al_is_pair(args)) {
    return acc;
  } else {
    const auto a = al_head(args);
    if (al_is_pair(a) && al_truthy(xae_proper_list_p(a))) {
      const auto n = xae_proper_list_len_loop(a, int64_t{0});
      if (n == int64_t{2}) {
        return xae_t15_alias_refs_rec_args(
          al_tail(args),
          tpset,
          smap,
          xae_alias_refs_loop(al_head(al_tail(a)), tpset, smap, acc)
        );
      } else if (n == int64_t{3}) {
        return xae_t15_alias_refs_rec_args(
          al_tail(args),
          tpset,
          smap,
          xae_alias_refs_loop(al_nth(int64_t{2}, a), tpset, smap, acc)
        );
      } else {
        return xae_t15_alias_refs_rec_args(al_tail(args), tpset, smap, acc);
      }
    } else {
      return xae_t15_alias_refs_rec_args(al_tail(args), tpset, smap, acc);
    }
  }
}

/// Expands type aliases inside the field types of `(record ...)` / `(!record ...)` while keeping keys and `&open` intact.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t15_expand_record_in(auto texpr, auto smap, auto tpset, auto submap, auto visiting, auto budget) {
  const auto [eargs, asz, b1] = xae_t15_expand_rec_args(
    al_tail(texpr),
    smap,
    tpset,
    submap,
    visiting,
    budget,
    nullptr,
    int64_t{0}
  );
  return std::make_tuple(al_cons(al_head(texpr), eargs), al_fx_add(int64_t{1}, asz), b1);
}

/// Expands field types across the argument list of a record type expression.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t15_expand_rec_args(auto args, auto smap, auto tpset, auto submap, auto visiting, auto budget, auto acc, auto sz) {
  if (!al_is_pair(args)) {
    return std::make_tuple(al_reverse(acc), sz, budget);
  } else {
    const auto a = al_head(args);
    if (al_is_pair(a) &&
      al_truthy(xae_proper_list_p(a)) &&
      al_is_sym(al_head(a)) &&
      (!al_is_null(al_head(a))) &&
      xae_t15_kw_sym_p(al_string_downcase(al_str(al_head(a))))) {
      const auto n = xae_proper_list_len_loop(a, int64_t{0});
      if (n == int64_t{2}) {
        const auto [et, esz, b1] = xae_expand_type_in(al_head(al_tail(a)), smap, tpset, submap, visiting, budget);
        return xae_t15_expand_rec_args(
          al_tail(args),
          smap,
          tpset,
          submap,
          visiting,
          b1,
          al_cons(al_list(al_head(a), et), acc),
          al_fx_add(sz, al_fx_add(int64_t{1}, esz))
        );
      } else if ((n == int64_t{3}) &&
        al_is_sym(al_head(al_tail(a))) &&
        al_equal(al_string_downcase(al_str(al_head(al_tail(a)))), ":opt")) {
        const auto [et, esz, b1] = xae_expand_type_in(al_nth(int64_t{2}, a), smap, tpset, submap, visiting, budget);
        return xae_t15_expand_rec_args(
          al_tail(args),
          smap,
          tpset,
          submap,
          visiting,
          b1,
          al_cons(al_list(al_head(a), al_head(al_tail(a)), et), acc),
          al_fx_add(sz, al_fx_add(int64_t{2}, esz))
        );
      } else {
        return xae_t15_expand_rec_args(
          al_tail(args),
          smap,
          tpset,
          submap,
          visiting,
          budget,
          al_cons(a, acc),
          al_fx_add(sz, int64_t{1})
        );
      }
    } else {
      return xae_t15_expand_rec_args(
        al_tail(args),
        smap,
        tpset,
        submap,
        visiting,
        budget,
        al_cons(a, acc),
        al_fx_add(sz, int64_t{1})
      );
    }
  }
}

/// Converts a normalized field descriptor into a canonical printable type token for `"rec:..."` encoding.
// local
[[nodiscard]] AlVal xae_t15_pt_to_sexp(auto pt) {
  if (al_equal(pt, int64_t{0})) {
    return al_sym("any");
  } else if (al_equal(pt, int64_t{1})) {
    return al_sym("i64");
  } else if (al_truthy(xae_or_pt_p(pt))) {
    return al_cons(al_sym("or"), xae_t15_pts_to_sexp(al_tail(pt), nullptr));
  } else if (al_truthy(xae_opt_pt_p(pt))) {
    return al_list(al_sym("?"), xae_t15_pt_to_sexp(al_tail(pt)));
  } else if (al_is_pair(pt)) {
    return al_list(al_sym("struct"), al_head(pt));
  } else if (al_truthy(xae_str_pfx_p(pt, "rec:"))) {
    return al_head(al_parse_lisp(al_sub(pt, int64_t{4}, al_len(pt))));
  } else if (al_truthy(xae_str_pfx_p(pt, "sym:"))) {
    return al_list(al_sym("quote"), al_sym(al_sub(pt, int64_t{4}, al_len(pt))));
  } else if (al_truthy(xae_str_pfx_p(pt, "tup:"))) {
    return al_cons(al_sym("tuple"), xae_t15_repeat_any(xae_parse_uint_loop(pt, int64_t{4}, al_len(pt), int64_t{0}), nullptr));
  } else if (al_truthy(xae_str_pfx_p(pt, "vecn:"))) {
    return al_list(
      al_sym("vec"),
      al_sym("any"),
      xae_parse_uint_loop(pt, int64_t{5}, al_len(pt), int64_t{0})
    );
  } else if (al_truthy(xae_str_pfx_p(pt, "f64vn:"))) {
    return al_list(al_sym("f64-vec"), xae_parse_uint_loop(pt, int64_t{6}, al_len(pt), int64_t{0}));
  } else if (al_truthy(xae_str_pfx_p(pt, "i64vn:"))) {
    return al_list(al_sym("i64-vec"), xae_parse_uint_loop(pt, int64_t{6}, al_len(pt), int64_t{0}));
  } else if (al_truthy(xae_str_pfx_p(pt, "f32vn:"))) {
    return al_list(al_sym("f32-vec"), xae_parse_uint_loop(pt, int64_t{6}, al_len(pt), int64_t{0}));
  } else if (al_truthy(xae_str_pfx_p(pt, "i32vn:"))) {
    return al_list(al_sym("i32-vec"), xae_parse_uint_loop(pt, int64_t{6}, al_len(pt), int64_t{0}));
  } else if (al_truthy(xae_str_pfx_p(pt, "u8vn:"))) {
    return al_list(al_sym("u8-vec"), xae_parse_uint_loop(pt, int64_t{5}, al_len(pt), int64_t{0}));
  } else if (al_truthy(xae_t12_lenvar_pt_p(pt))) {
    return xae_t21_lenvar_to_sexp(pt);
  } else if (al_truthy(xae_str_pfx_p(pt, "opt:"))) {
    const auto inn = xae_opt_inner_pt(pt);
    return al_list(al_sym("?"), xae_t15_pt_to_sexp(inn));
  } else if (al_is_str(pt)) {
    return al_sym(pt);
  } else {
    return al_sym("any");
  }
}

/// Builds a list of `n` `'any` symbols for canonical `(tuple any ...)` field guard reconstruction.
// local
[[nodiscard]] AlVal xae_t15_repeat_any(int64_t n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xae_t15_repeat_any(al_fx_sub(n, int64_t{1}), al_cons(al_sym("any"), acc));
  }
}

/// Maps `xae-t15-pt-to-sexp` over a list of union member descriptors.
// local
[[nodiscard]] AlVal xae_t15_pts_to_sexp(auto pts, auto acc) {
  if (al_is_null(pts)) {
    return al_reverse(acc);
  } else {
    return xae_t15_pts_to_sexp(al_tail(pts), al_cons(xae_t15_pt_to_sexp(al_head(pts)), acc));
  }
}

/// Builds canonical sorted field sexps from parsed record fields for `"rec:<canon>"` runtime guard descriptors.
// local
[[nodiscard]] AlVal xae_t15_norm_rec_fields(auto fields, auto tpset, auto smap, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fields);
    const auto ksym = al_sym(al_at_c<0>(f));
    const auto optp = al_at_c<1>(f);
    const auto fpt = xae_norm_type(al_at_c<2>(f), tpset, smap);
    const auto fsexp = xae_t15_pt_to_sexp(fpt);
    const auto entry = al_if(al_truthy(optp), [&]() { return al_list(ksym, al_sym(":opt"), fsexp); }, [&]() { return al_list(ksym, fsexp); });
    return xae_t15_norm_rec_fields(al_tail(fields), tpset, smap, al_cons(entry, acc));
  }
}

/// Normalizes `(record ...)` / `(!record ...)` to its canonical runtime guard descriptor `"rec:(record ...)"`.
[[nodiscard]] std::string xae_t15_norm_record(auto typ, auto tpset, auto smap) {
  const auto rec = xae_t15_parse_record(typ);
  const auto closed = al_at_c<0>(rec);
  const auto fsexps = xae_t15_norm_rec_fields(al_at_c<1>(rec), tpset, smap, nullptr);
  const auto body = al_if(al_truthy(closed), [&]() { return fsexps; }, [&]() { return al_append(fsexps, al_list(al_sym("&open"))); });
  return al_cat("rec:", xae_format_sexp(al_cons(al_sym("record"), body)));
}

/// Checks all fields of a canonical record guard against map value `v`, counting required and present optional keys.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t15_rec_fields_ok_p(auto fields, auto v, auto smap, int64_t nreq, int64_t nopt) {
  if (al_is_null(fields)) {
    return std::make_tuple(true, nreq, nopt);
  } else {
    const auto f = al_head(fields);
    const auto ksym = al_sym(al_at_c<0>(f));
    const auto optp = al_at_c<1>(f);
    const auto fpt = xae_norm_type(al_at_c<2>(f), AlMap{}, smap);
    const auto present = al_has(v, ksym);
    if ((!al_truthy(optp)) && (!al_truthy(present))) {
      return std::make_tuple(nullptr, int64_t{0}, int64_t{0});
    } else if (!al_truthy(present)) {
      return xae_t15_rec_fields_ok_p(al_tail(fields), v, smap, nreq, nopt);
    } else if (!(al_truthy(xae_type_ok_p(fpt, al_get(v, ksym), smap)))) {
      return std::make_tuple(nullptr, int64_t{0}, int64_t{0});
    } else if (al_truthy(optp)) {
      return xae_t15_rec_fields_ok_p(al_tail(fields), v, smap, nreq, al_fx_add(nopt, int64_t{1}));
    } else {
      return xae_t15_rec_fields_ok_p(al_tail(fields), v, smap, al_fx_add(nreq, int64_t{1}), nopt);
    }
  }
}

/// Evaluates a `"rec:(record ...)"` runtime guard against `v`: checks `mapp`, required keys, present optional keys,
/// and exact key count for closed records (handling both host maps and wrapped nan-maps).
[[nodiscard]] bool xae_t15_rec_ok_p(std::string pt, auto v, auto smap) {
  if (!al_truthy(xae_mapp(v))) {
    return false;
  } else {
    const auto parsed = al_parse_lisp(al_sub(pt, int64_t{4}, al_len(pt)));
    const auto rec = al_if((al_is_pair(parsed) && xae_t15_record_form_p(al_head(parsed))), [&]() { return xae_t15_parse_record(al_head(parsed)); }, [&]() { return nullptr; });
    if (al_is_null(rec)) {
      return false;
    } else {
      const auto bv = al_if(al_truthy(xae_nan_map_p(v)), [&]() { return xae_nan_map_base(v); }, [&]() { return v; });
      const auto [ok, nreq, nopt] = xae_t15_rec_fields_ok_p(al_at_c<1>(rec), bv, smap, int64_t{0}, int64_t{0});
      return (al_truthy(ok) &&
        ((!al_truthy(al_at_c<0>(rec))) || (xae_map_len_val(v) == al_fx_add(nreq, nopt))));
    }
  }
}

/// Collects refinement predicates for every required and optional field of a record type bound to expression `to`.
// local
[[nodiscard]] AlVal xae_t15_rec_field_preds(auto fields, auto smap, auto tpset, auto to, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fields);
    const auto ksym = al_sym(al_at_c<0>(f));
    const auto optp = al_at_c<1>(f);
    const auto ft = al_at_c<2>(f);
    const auto get_e = al_list(al_sym("map-get"), to, al_list(al_sym("quote"), ksym));
    const auto fps = xae_t12_preds_for(ft, smap, tpset, get_e);
    if (al_is_null(fps)) {
      return xae_t15_rec_field_preds(al_tail(fields), smap, tpset, to, acc);
    } else if (al_truthy(optp)) {
      const auto guarded = al_list(
        al_sym("or"),
        al_list(al_sym("not"), al_list(al_sym("map-has"), to, al_list(al_sym("quote"), ksym))),
        xae_t12_conj(fps)
      );
      return xae_t15_rec_field_preds(al_tail(fields), smap, tpset, to, al_cons(guarded, acc));
    } else {
      return xae_t15_rec_field_preds(al_tail(fields), smap, tpset, to, xae_rev_append(fps, acc));
    }
  }
}

/// True when `texpr` can expand to a record type without raising on an under-applied generic alias.
// local
[[nodiscard]] bool xae_t15_maybe_rec_p(auto texpr, auto smap, auto tpset) {
  if (xae_t15_record_form_p(texpr)) {
    return true;
  } else if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    const auto low = al_string_downcase(al_str(texpr));
    const auto arec = al_if(al_has(tpset, low), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(low, smap); });
    return ((!al_is_null(arec)) && al_is_null(al_at_c<0>(arec)));
  } else if (al_is_pair(texpr) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_truthy(xae_proper_list_p(texpr))) {
    const auto low = al_string_downcase(al_str(al_head(texpr)));
    const auto arec = xae_lookup_alias(low, smap);
    return ((!al_is_null(arec)) &&
      (xae_proper_list_len_loop(al_at_c<0>(arec), int64_t{0}) == xae_proper_list_len_loop(al_tail(texpr), int64_t{0})));
  } else {
    return false;
  }
}

/// Extracts `--check-contracts` refinement predicates from a record type (including plain and nullable record aliases).
[[nodiscard]] AlVal xae_t15_rec_refine_preds(auto texpr, auto smap, auto tpset, auto to) {
  if (!(xae_t15_maybe_rec_p(texpr, smap, tpset))) {
    return nullptr;
  } else {
    const auto et = xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{});
    if (xae_t15_record_form_p(et)) {
      const auto rec = xae_t15_parse_record(et);
      return xae_t15_rec_field_preds(al_at_c<1>(rec), smap, tpset, to, nullptr);
    } else if (al_truthy(xae_t12_opt_type_p(et)) && xae_t15_record_form_p(xae_t12_unwrap_opt(et))) {
      const auto rec = xae_t15_parse_record(xae_t12_unwrap_opt(et));
      const auto fps = xae_t15_rec_field_preds(al_at_c<1>(rec), smap, tpset, to, nullptr);
      if (al_is_null(fps)) {
        return nullptr;
      } else {
        return al_list(al_list(al_sym("if"), al_list(al_sym("null"), to), true, xae_t12_conj(fps)));
      }
    } else {
      return nullptr;
    }
  }
}

/// Registers a module trait's associated type names in `typmap` (with the trait's arity) so module type rewriting
/// qualifies both bare `Elem` and `(Elem c)` projections to `m/Elem` inside and outside the module.
[[nodiscard]] AlVal xae_t15_mod_add_trait_assocs(auto f, auto typmap) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  const auto ar = al_if((al_is_pair(hdr) && al_truthy(xae_proper_list_p(hdr))), [&]() { return xae_t18b_hdr_tp_count(al_tail(hdr)); }, [&]() { return int64_t{1}; });
  const auto items = al_if(al_is_pair(al_tail(f)), [&]() { return xae_trait_body_items(al_tail(al_tail(f))); }, [&]() { return nullptr; });
  return xae_t15_mod_add_assocs_loop(items, ar, typmap);
}

/// Spine loop registering each `(:type Name ...)` entry into `typmap`.
// local
[[nodiscard]] AlVal xae_t15_mod_add_assocs_loop(auto items, int64_t ar, auto typmap) {
  if (!al_is_pair(items)) {
    return typmap;
  } else {
    const auto it = al_head(items);
    if (xae_t15_assoc_form_p(it) &&
      al_is_pair(al_tail(it)) &&
      al_is_sym(al_head(al_tail(it))) &&
      (!al_is_null(al_head(al_tail(it))))) {
      return xae_t15_mod_add_assocs_loop(
        al_tail(items),
        ar,
        al_put(typmap, al_string_downcase(al_str(al_head(al_tail(it)))), ar)
      );
    } else {
      return xae_t15_mod_add_assocs_loop(al_tail(items), ar, typmap);
    }
  }
}

/// Rewrites field types inside `(record ...)` / `(!record ...)` during module flattening, each through
/// `xae-mod-rw-type-lex` under the lexical scope `lex` the record's own check sees (a parameter `lim` stays the local).
[[nodiscard]] AlVal xae_t15_mod_rw_record(auto texpr, auto tpset, auto env, auto lex) {
  return al_cons(al_head(texpr), xae_t15_mod_rw_rec_args(al_tail(texpr), tpset, env, lex, nullptr));
}

/// Rewrites each record field entry while leaving keyword names, `:opt`, `&open`, and row variables unqualified.
// local
[[nodiscard]] AlVal xae_t15_mod_rw_rec_args(auto args, auto tpset, auto env, auto lex, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    if (al_is_pair(a) && al_truthy(xae_proper_list_p(a))) {
      const auto n = xae_proper_list_len_loop(a, int64_t{0});
      if (n == int64_t{2}) {
        return xae_t15_mod_rw_rec_args(
          al_tail(args),
          tpset,
          env,
          lex,
          al_cons(al_list(al_head(a), xae_mod_rw_type_lex(al_head(al_tail(a)), tpset, env, lex)), acc)
        );
      } else if ((n == int64_t{3}) &&
        al_is_sym(al_head(al_tail(a))) &&
        al_equal(al_string_downcase(al_str(al_head(al_tail(a)))), ":opt")) {
        return xae_t15_mod_rw_rec_args(
          al_tail(args),
          tpset,
          env,
          lex,
          al_cons(al_list(
            al_head(a),
            al_head(al_tail(a)),
            xae_mod_rw_type_lex(al_nth(int64_t{2}, a), tpset, env, lex)
          ), acc)
        );
      } else {
        return xae_t15_mod_rw_rec_args(al_tail(args), tpset, env, lex, al_cons(a, acc));
      }
    } else {
      return xae_t15_mod_rw_rec_args(al_tail(args), tpset, env, lex, al_cons(a, acc));
    }
  }
}

/// Rewrites a trait associated-type declaration `(:type Name Bound ...)` in module scope.
[[nodiscard]] AlVal xae_t15_mod_rw_assoc_decl(auto m, auto curmod, auto env, std::string tdisp) {
  if (!(al_truthy(xae_proper_list_p(m)) &&
    al_is_pair(al_tail(m)) &&
    al_is_sym(al_head(al_tail(m))) &&
    (!al_is_null(al_head(al_tail(m)))))) {
    return m;
  } else {
    const auto nm = xae_mod_qualify_trait_binder(al_head(al_tail(m)), curmod, tdisp);
    const auto bnds = xae_mod_rw_hdr_tnames(al_tail(al_tail(m)), env, nullptr);
    return al_cons(al_head(m), al_cons(nm, bnds));
  }
}

/// Rewrites an impl associated-type binding `(:type Name T)` in module scope.
[[nodiscard]] AlVal xae_t15_mod_rw_assoc_bind(auto d, auto env) {
  if (!(al_truthy(xae_proper_list_p(d)) &&
    (xae_proper_list_len_loop(d, int64_t{0}) == int64_t{3}) &&
    al_is_sym(al_head(al_tail(d))) &&
    (!al_is_null(al_head(al_tail(d)))))) {
    return d;
  } else {
    const auto nm = xae_mod_rw_sym(al_head(al_tail(d)), AlMap{}, nullptr, env);
    const auto ty = xae_mod_rw_type(al_nth(int64_t{2}, d), xae_mod_env_tpset(env), env);
    return al_list(al_head(d), nm, ty);
  }
}

/// Rewrites constraints after `:where` in a generic `def` header during module flattening.
[[nodiscard]] AlVal xae_t15_mod_rw_where_list(auto cs, auto env, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cs);
    return xae_t15_mod_rw_where_list(
      al_tail(cs),
      env,
      al_cons([&]() -> AlVal {
        if (al_is_pair(c) &&
          al_truthy(xae_proper_list_p(c)) &&
          al_is_sym(al_head(c)) &&
          (!al_is_null(al_head(c)))) {
          const auto h = al_string_downcase(al_str(al_head(c)));
          if (al_equal(h, "=") &&
            (xae_proper_list_len_loop(c, int64_t{0}) == int64_t{3}) &&
            al_is_pair(al_head(al_tail(c))) &&
            al_is_sym(al_head(al_head(al_tail(c))))) {
            return al_list(
              al_head(c),
              al_cons(xae_mod_rw_sym(al_head(al_head(al_tail(c))), AlMap{}, nullptr, env), xae_mod_rw_type_list(al_tail(al_head(al_tail(c))), xae_mod_env_tpset(env), env, nullptr)),
              xae_mod_rw_type(al_nth(int64_t{2}, c), xae_mod_env_tpset(env), env)
            );
          } else {
            return al_cons(xae_mod_rw_sym(al_head(c), AlMap{}, nullptr, env), xae_mod_rw_type_list(al_tail(c), xae_mod_env_tpset(env), env, nullptr));
          }
        } else {
          return c;
        }
      }(), acc)
    );
  }
}

/// True when a trait record has >= 2 type parameters (multi-parameter trait).
[[nodiscard]] bool xae_t15_mp_trait_p(auto trec) {
  return ((al_len(trec) >= int64_t{5}) &&
    al_is_pair(al_at_c<4>(trec)) &&
    al_is_pair(al_tail(al_at_c<4>(trec))));
}

/// Returns the full type parameter list of a trait record (compatible with Wave-T11 4-slot records).
[[nodiscard]] AlVal xae_t15_trec_tps(auto trec) {
  if (al_len(trec) >= int64_t{5}) {
    return al_at_c<4>(trec);
  } else {
    return al_list(al_at_c<1>(trec));
  }
}

/// Returns the associated type declarations list of a trait record, or nil.
[[nodiscard]] AlVal xae_t15_trec_assocs(auto trec) {
  if (al_len(trec) >= int64_t{6}) {
    return al_at_c<5>(trec);
  } else {
    return nullptr;
  }
}

/// Returns true when a trait body list contains any `(:type ...)` entry.
// local
[[nodiscard]] bool xae_t15_has_assoc_entry_p(auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t15_assoc_form_p(al_head(xs))) {
    return true;
  } else {
    return xae_t15_has_assoc_entry_p(al_tail(xs));
  }
}

/// True when a `(trait ...)` declaration uses Wave-T15 features (N >= 2 params, `(:type ...)`, or N-ary supertraits).
[[nodiscard]] bool xae_t15_trait_needs_mp_p(auto args) {
  const auto hdr = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
  const auto body = al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; });
  const auto has_sup = al_and(
    al_is_pair(body),
    [&]() -> AlVal {
      return al_and(xae_super_kw_p(al_head(body)), [&]() -> AlVal { return al_is_pair(al_tail(body)); });
    }
  );
  const auto items = al_if(al_truthy(has_sup), [&]() { return al_tail(al_tail(body)); }, [&]() { return body; });
  return ((al_is_pair(hdr) &&
      al_truthy(xae_proper_list_p(hdr)) &&
      (xae_proper_list_len_loop(hdr, int64_t{0}) >= int64_t{3})) ||
    xae_t15_has_assoc_entry_p(items));
}

/// True when an `(impl ...)` declaration must be handled by the Wave-T15 N-ary / associated-type impl evaluator.
[[nodiscard]] bool xae_t15_impl_needs_mp_p(auto args, auto smap) {
  if (!(al_is_pair(args) && al_truthy(xae_proper_list_p(args)))) {
    return false;
  } else {
    const auto isp = (xae_t15_impl_par_form_p(args) && (!(al_truthy(xae_impl_plain_hdr_p(al_head(args), smap)))));
    const auto hdr = al_if(al_truthy(isp), [&]() { return al_head(al_tail(args)); }, [&]() { return al_head(args); });
    const auto body = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
    const auto tname = al_if((al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))), [&]() { return al_string_downcase(al_str(al_head(hdr))); }, [&]() { return ""; });
    const auto trec = al_if(al_equal(tname, ""), [&]() { return nullptr; }, [&]() { return xae_lookup_trait(tname, smap); });
    return ((al_is_pair(hdr) &&
        al_truthy(xae_proper_list_p(hdr)) &&
        (xae_proper_list_len_loop(hdr, int64_t{0}) >= int64_t{3})) ||
      xae_t15_has_assoc_entry_p(body) ||
      ((!al_is_null(trec)) &&
        (xae_t15_mp_trait_p(trec) || (!al_is_null(xae_t15_trec_assocs(trec))))) ||
      ((!al_truthy(isp)) &&
        al_is_pair(hdr) &&
        al_is_pair(al_tail(hdr)) &&
        al_truthy([&]() -> AlVal {
          const auto et = xae_expand_type(al_head(al_tail(hdr)), smap, AlMap{}, AlMap{}, AlMap{});
          return xae_t15_record_form_p(et);
        }())));
  }
}

/// Prescans all `(:type Name ...)` declarations inside top-level traits so type validation knows projection heads.
[[nodiscard]] AlVal xae_t15_prescan_assocs(auto forms, auto smap) {
  if (!al_is_pair(forms)) {
    return smap;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "trait") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f))))) {
      const auto tname = al_string_downcase(al_str(al_head(al_head(al_tail(f)))));
      const auto ar = xae_t18b_hdr_tp_count(al_tail(al_head(al_tail(f))));
      const auto items = xae_trait_body_items(al_tail(al_tail(f)));
      return xae_t15_prescan_assocs(
        al_tail(forms),
        xae_t15_prescan_trait_assocs(items, tname, ar, smap)
      );
    } else {
      return xae_t15_prescan_assocs(al_tail(forms), smap);
    }
  }
}

/// Registers prescanned associated-type projection arities in `smap` under `__trait_at_pre:<name>`.
// local
[[nodiscard]] AlVal xae_t15_prescan_trait_assocs(auto items, std::string tname, int64_t ar, auto smap) {
  if (!al_is_pair(items)) {
    return smap;
  } else {
    const auto it = al_head(items);
    if (xae_t15_assoc_form_p(it) &&
      al_is_pair(al_tail(it)) &&
      al_is_sym(al_head(al_tail(it))) &&
      (!al_is_null(al_head(al_tail(it))))) {
      const auto anm = al_string_downcase(al_str(al_head(al_tail(it))));
      return xae_t15_prescan_trait_assocs(
        al_tail(items),
        tname,
        ar,
        al_put(smap, al_sym(al_cat("__trait_at_pre:", anm)), std::vector<AlVal>{tname, ar})
      );
    } else {
      return xae_t15_prescan_trait_assocs(al_tail(items), tname, ar, smap);
    }
  }
}

/// Looks up an associated-type projection record from live or prescanned metadata.
[[nodiscard]] AlVal xae_t15_lookup_assoc(std::string nm, auto smap) {
  const auto r = al_get(smap, al_sym(al_cat("__trait_at:", nm)));
  if (!al_is_null(r)) {
    return r;
  } else {
    return al_get(smap, al_sym(al_cat("__trait_at_pre:", nm)));
  }
}

/// Validates an associated-type projection `(Assoc T1 ... Tn)` in `xae-validate-type-expr`.
[[nodiscard]] bool xae_t15_assoc_proj_valid_p(std::string s, auto args, auto smap, auto tpset, auto effset) {
  const auto arec = xae_t15_lookup_assoc(s, smap);
  if (al_is_null(arec)) {
    return false;
  } else {
    const auto ar = al_at_c<1>(arec);
    const auto n = xae_proper_list_len_loop(args, int64_t{0});
    if (!(n == ar)) {
      return al_truthy(xae_raise(al_cat("Type error: associated type ", s, " expects ", al_str(ar), " arguments, got ", al_str(n))));
    } else if (al_len(tpset) == int64_t{0}) {
      return al_truthy(xae_raise(al_cat("Type error: projection ", xae_format_sexp(al_cons(al_sym(s), args)), " used outside a trait-constrained scope")));
    } else {
      (void)(xae_validate_type_list(args, smap, tpset, effset, true));
      return true;
    }
  }
}

/// Shape check for associated-type projections inside `xae-type-expr-p`.
[[nodiscard]] bool xae_t15_assoc_proj_shape_p(std::string s, auto args, auto smap, auto tpset) {
  const auto arec = xae_t15_lookup_assoc(s, smap);
  return ((!al_is_null(arec)) &&
    (xae_proper_list_len_loop(args, int64_t{0}) == al_at_c<1>(arec)) &&
    al_truthy(xae_type_expr_list_p(args, smap, tpset)));
}

/// Parses N >= 1 trait type parameters, rejecting duplicates, keywords, `!`-effects, builtins, and slashes.
// local
[[nodiscard]] AlVal xae_t15_parse_trait_tparams(auto ps, std::string tname, auto seen, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (!(al_is_sym(p) && (!al_is_null(p)))) {
      return xae_raise(al_cat("Trait error: invalid type parameter in trait ", tname));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if (al_truthy(xae_sym_bang_p(p))) {
        return xae_raise(al_cat("Trait error: effect parameters are not supported in the header of trait ", tname));
      } else if (xae_t15_kw_sym_p(low)) {
        return xae_raise(al_cat("Type error: keyword ", low, " is not a type parameter"));
      } else if (al_truthy(xae_known_type_sym_p(p)) || (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
        return xae_raise(al_cat("Trait error: invalid type parameter ", low, " in trait ", tname));
      } else if (al_has(seen, low)) {
        return xae_raise(al_cat("Trait error: trait ", tname, " declares type parameter ", low, " twice"));
      } else {
        return xae_t15_parse_trait_tparams(
          al_tail(ps),
          tname,
          al_put(seen, low, true),
          al_cons(low, acc)
        );
      }
    }
  }
}

/// Parses a multi-parameter trait header `(Name tp1 tp2 ...)` into `(values tname tps)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_parse_trait_hdr(auto hdr, auto smap) {
  if ((!al_is_pair(hdr)) ||
    (!al_truthy(xae_proper_list_p(hdr))) ||
    (!al_is_sym(al_head(hdr))) ||
    al_is_null(al_head(hdr)) ||
    (!al_is_pair(al_tail(hdr)))) {
    return xae_raise("Trait error: expected (trait (Name a ...) ...)");
  } else {
    const auto raw = al_str(al_head(hdr));
    [[maybe_unused]] const auto _sp = xae_t15_chk_no_lead_space(raw);
    const auto low = al_string_downcase(raw);
    if (al_truthy(xae_sym_bang_p(al_head(hdr))) ||
      al_truthy(xae_user_type_name_clash_p(al_sym(xae_base_name(low)))) ||
      xae_t15_kw_sym_p(xae_base_name(low)) ||
      (!al_truthy(xae_qual_name_ok_p(low)))) {
      return xae_raise(al_cat("Trait error: invalid trait name ", low));
    } else if (!(al_is_null(xae_lookup_trait(low, smap)))) {
      return xae_raise(al_cat("Trait error: duplicate trait ", low));
    } else if ((!(al_is_null(al_get(smap, al_sym(al_cat("__stype:", low)))))) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__dtype:", low)))))) ||
      (!(al_is_null(xae_lookup_alias(low, smap))))) {
      return xae_raise(al_cat("Trait error: trait ", low, " conflicts with an existing type"));
    } else {
      return std::make_tuple(low, xae_t15_parse_trait_tparams(al_tail(hdr), low, AlMap{}, nullptr));
    }
  }
}

/// Maps each argument symbol of a supertrait entry `(Super tp1 ...)` to its 0-based index in `tps`.
// local
[[nodiscard]] AlVal xae_t15_super_arg_idxs(auto args, auto tps, std::string sn, std::string tname, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(args);
    const auto alow = al_if((al_is_sym(a) && (!al_is_null(a))), [&]() { return al_string_downcase(al_str(a)); }, [&]() { return ""; });
    const auto idx = xae_str_index(alow, tps, int64_t{0});
    if (idx < int64_t{0}) {
      return xae_raise(al_cat("Trait error: supertrait ", sn, " of trait ", tname, " must be applied to type parameters of ", tname));
    } else {
      return xae_t15_super_arg_idxs(al_tail(args), tps, sn, tname, al_cons(idx, acc));
    }
  }
}

/// Parses multi-parameter `:super` entries into `(values super-names super-maps)` where each map is `(super . idx-list)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_parse_supers(auto es, std::string tname, auto tps, auto smap, auto seen, auto nacc, auto macc) {
  if (!al_is_pair(es)) {
    return std::make_tuple(al_reverse(nacc), al_reverse(macc));
  } else {
    const auto e = al_head(es);
    if (!(al_is_pair(e) &&
      al_truthy(xae_proper_list_p(e)) &&
      al_is_sym(al_head(e)) &&
      (!al_is_null(al_head(e))) &&
      al_is_pair(al_tail(e)))) {
      return xae_raise(al_cat("Trait error: malformed supertrait ", xae_format_sexp(e), " in trait ", tname));
    } else {
      const auto sn = al_string_downcase(al_str(al_head(e)));
      const auto strec = xae_lookup_trait(sn, smap);
      const auto want = al_if(al_is_null(strec), [&]() { return int64_t{0}; }, [&]() { return xae_proper_list_len_loop(xae_t15_trec_tps(strec), int64_t{0}); });
      const auto got = xae_proper_list_len_loop(al_tail(e), int64_t{0});
      if (al_equal(sn, tname)) {
        return xae_raise(al_cat("Trait error: supertrait cycle: ", tname, " -> ", tname));
      } else if (al_is_null(strec)) {
        return xae_raise(al_cat("Trait error: unknown supertrait ", sn, " of trait ", tname));
      } else if (!(want == got)) {
        return xae_raise(al_cat("Type error: trait ", sn, " expects ", al_str(want), " type arguments, got ", al_str(got)));
      } else {
        const auto idxs = xae_t15_super_arg_idxs(al_tail(e), tps, sn, tname, nullptr);
        const auto skey = al_cat(sn, ":", xae_format_sexp(idxs));
        if (al_has(seen, skey)) {
          return xae_raise(al_cat("Trait error: duplicate supertrait ", sn, " in trait ", tname));
        } else {
          return xae_t15_parse_supers(
            al_tail(es),
            tname,
            tps,
            smap,
            al_put(seen, skey, true),
            al_if(al_truthy(xae_eff_member_p(sn, nacc)), [&]() { return nacc; }, [&]() { return al_cons(sn, nacc); }),
            al_cons(al_cons(sn, idxs), macc)
          );
        }
      }
    }
  }
}

/// Splits a trait's body items into `(values assoc-entries method-entries)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_split_trait_items(auto items, auto aacc, auto macc) {
  if (!al_is_pair(items)) {
    return std::make_tuple(al_reverse(aacc), al_reverse(macc));
  } else if (xae_t15_assoc_form_p(al_head(items))) {
    return xae_t15_split_trait_items(al_tail(items), al_cons(al_head(items), aacc), macc);
  } else {
    return xae_t15_split_trait_items(al_tail(items), aacc, al_cons(al_head(items), macc));
  }
}

/// Parses and validates `(:type Name Bound ...)` entries against the program-wide trait member namespace.
// local
[[nodiscard]] AlVal xae_t15_parse_assocs(auto aes, std::string tname, auto tps, auto tpset, auto smap, auto seen, auto acc) {
  if (!al_is_pair(aes)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(aes);
    if (!(al_truthy(xae_proper_list_p(a)) &&
      al_is_pair(al_tail(a)) &&
      al_is_sym(al_head(al_tail(a))) &&
      (!al_is_null(al_head(al_tail(a)))))) {
      return xae_raise(al_cat("Trait error: malformed associated type ", xae_format_sexp(a), " in trait ", tname));
    } else {
      const auto raw = al_str(al_head(al_tail(a)));
      [[maybe_unused]] const auto _sp = xae_t15_chk_no_lead_space(raw);
      const auto anm = al_string_downcase(raw);
      const auto base = xae_base_name(anm);
      const auto bnds = xae_t15_parse_assoc_bounds(al_tail(al_tail(a)), anm, tname, smap, nullptr);
      if (al_truthy(xae_sym_bang_p(al_head(al_tail(a)))) ||
        xae_t15_kw_sym_p(base) ||
        (!al_truthy(xae_qual_name_ok_p(anm)))) {
        return xae_raise(al_cat("Trait error: invalid associated type name ", anm, " in trait ", tname));
      } else if (!(al_truthy(xae_t15r_assoc_clash(anm, tname, tpset, smap, seen)))) {
        return nullptr;
      } else {
        return xae_t15_parse_assocs(
          al_tail(aes),
          tname,
          tps,
          tpset,
          smap,
          al_put(seen, anm, true),
          al_cons(std::vector<AlVal>{anm, bnds}, acc)
        );
      }
    }
  }
}

/// Validates single-parameter trait bounds listed on `(:type Name Bound ...)`.
// local
[[nodiscard]] AlVal xae_t15_parse_assoc_bounds(auto bs, std::string anm, std::string tname, auto smap, auto acc) {
  if (!al_is_pair(bs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_sym(b) && (!al_is_null(b)))) {
      return xae_raise(al_cat("Trait error: invalid bound on associated type ", anm, " in trait ", tname));
    } else {
      const auto bn = al_string_downcase(al_str(b));
      const auto btrec = xae_lookup_trait(bn, smap);
      if (al_is_null(btrec) || xae_t15_mp_trait_p(btrec)) {
        return xae_raise(al_cat("Trait error: associated type bound ", bn, " on ", anm, " must be a 1-parameter trait"));
      } else {
        return xae_t15_parse_assoc_bounds(al_tail(bs), anm, tname, smap, al_cons(bn, acc));
      }
    }
  }
}

/// Rewrites bare associated type names `Elem` inside a trait into explicit projections `(Elem tp1 ... tpN)`.
// local
[[nodiscard]] AlVal xae_t15_expand_bare_assoc(auto texpr, auto amap, auto tps) {
  if (al_is_sym(texpr) &&
    (!al_is_null(texpr)) &&
    al_has(amap, al_string_downcase(al_str(texpr)))) {
    return al_cons(texpr, xae_t15_syms_of_strs(tps, nullptr));
  } else if (al_is_pair(texpr) && al_truthy(xae_proper_list_p(texpr))) {
    const auto h = al_head(texpr);
    if (al_is_sym(h) && (!al_is_null(h)) && al_has(amap, al_string_downcase(al_str(h)))) {
      return al_cons(h, xae_t15_expand_bare_assoc_list(al_tail(texpr), amap, tps, nullptr));
    } else {
      return al_cons(xae_t15_expand_bare_assoc(h, amap, tps), xae_t15_expand_bare_assoc_list(al_tail(texpr), amap, tps, nullptr));
    }
  } else {
    return texpr;
  }
}

/// Helper mapping `xae-t15-expand-bare-assoc` over a list.
// local
[[nodiscard]] AlVal xae_t15_expand_bare_assoc_list(auto xs, auto amap, auto tps, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_expand_bare_assoc_list(
      al_tail(xs),
      amap,
      tps,
      al_cons(xae_t15_expand_bare_assoc(al_head(xs), amap, tps), acc)
    );
  }
}

/// Converts a list of lowercase strings into symbols.
// local
[[nodiscard]] AlVal xae_t15_syms_of_strs(auto ss, auto acc) {
  if (al_is_null(ss)) {
    return al_reverse(acc);
  } else {
    return xae_t15_syms_of_strs(al_tail(ss), al_cons(al_sym(al_head(ss)), acc));
  }
}

/// Builds a lowercase-name map of associated types declared by a trait (plus its supertraits).
// local
[[nodiscard]] AlVal xae_t15_assoc_map(auto assocs, auto acc) {
  if (!al_is_pair(assocs)) {
    return acc;
  } else {
    return xae_t15_assoc_map(al_tail(assocs), al_put(acc, al_at_c<0>(al_head(assocs)), true));
  }
}

/// True when `tp` appears in `texpr` outside associated-type projection arguments.
// local
[[nodiscard]] bool xae_t15_mentions_tp_outside_proj_p(auto texpr, std::string tp, auto smap) {
  if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    return al_equal(al_string_downcase(al_str(texpr)), tp);
  } else if (xae_t15_quote_or_eff_p(texpr)) {
    return false;
  } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto hs = al_string_downcase(al_str(al_head(texpr)));
    if (!(al_is_null(xae_t15_lookup_assoc(hs, smap)))) {
      return false;
    } else if (xae_t15_record_head_p(hs)) {
      return xae_t15_rec_fields_mention_tp_p(al_at_c<1>(xae_t15_parse_record(texpr)), tp, smap);
    } else {
      return xae_t15_list_mentions_tp_p(al_tail(texpr), tp, smap);
    }
  } else if (al_is_pair(texpr)) {
    return (xae_t15_mentions_tp_outside_proj_p(al_head(texpr), tp, smap) ||
      xae_t15_mentions_tp_outside_proj_p(al_tail(texpr), tp, smap));
  } else {
    return false;
  }
}

/// True for a quoted singleton or capability list that carries no type variables.
// local
[[nodiscard]] bool xae_t15_quote_or_eff_p(auto x) {
  return (al_truthy(xae_t12_quote_type_p(x)) || al_truthy(xae_sym_bang_p(x)));
}

/// Checks whether any field type of a parsed record mentions `tp` outside projections.
// local
[[nodiscard]] bool xae_t15_rec_fields_mention_tp_p(auto fields, std::string tp, auto smap) {
  if (al_is_null(fields)) {
    return false;
  } else if (xae_t15_mentions_tp_outside_proj_p(al_at_c<2>(al_head(fields)), tp, smap)) {
    return true;
  } else {
    return xae_t15_rec_fields_mention_tp_p(al_tail(fields), tp, smap);
  }
}

/// Checks whether any element of `xs` mentions `tp` outside projections.
// local
[[nodiscard]] bool xae_t15_list_mentions_tp_p(auto xs, std::string tp, auto smap) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t15_mentions_tp_outside_proj_p(al_head(xs), tp, smap)) {
    return true;
  } else {
    return xae_t15_list_mentions_tp_p(al_tail(xs), tp, smap);
  }
}

/// Checks that a trait method mentions every trait type parameter outside projection arguments.
// local
[[nodiscard]] bool xae_t15_chk_method_mentions_all(auto tps, auto params, auto ret, std::string mlow, std::string tname, auto smap) {
  if (!al_is_pair(tps)) {
    return true;
  } else {
    const auto tp = al_head(tps);
    const auto ptys = xae_t15_param_tys(params, nullptr);
    const auto ok = (xae_t15_list_mentions_tp_p(ptys, tp, smap) ||
      xae_t15_mentions_tp_outside_proj_p(ret, tp, smap));
    if (!al_truthy(ok)) {
      return al_truthy(xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " does not mention type parameter ", tp)));
    } else {
      return xae_t15_chk_method_mentions_all(al_tail(tps), params, ret, mlow, tname, smap);
    }
  }
}

/// Extracts raw parameter type expressions from `((x T) ...)`.
// local
[[nodiscard]] AlVal xae_t15_param_tys(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xae_t15_param_tys(
      al_tail(ps),
      al_cons(al_if((al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))), [&]() { return al_head(al_tail(al_head(ps))); }, [&]() { return al_sym("any"); }), acc)
    );
  }
}

/// Rewrites bare associated type names across a `((x T) ...)` parameter list.
// local
[[nodiscard]] AlVal xae_t15_expand_params_assoc(auto ps, auto amap, auto tps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xae_t15_expand_params_assoc(
      al_tail(ps),
      amap,
      tps,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_list(al_head(p), xae_t15_expand_bare_assoc(al_head(al_tail(p)), amap, tps)); }, [&]() { return p; }), acc)
    );
  }
}

/// Parses one Wave-T15 trait method (signature or default body) under N >= 1 type parameters and associated types.
// local
[[nodiscard]] AlVal xae_t15_parse_trait_method(auto item, std::string tname, auto tps, auto tpset, auto amap, auto seen, auto smap) {
  const auto is_def = al_and(al_is_pair(item), [&]() -> AlVal { return xae_impl_def_head_p(al_head(item)); });
  const auto msig = al_if(al_truthy(is_def), [&]() { return al_tail(item); }, [&]() { return item; });
  const auto n = al_if(al_is_pair(msig), [&]() { return xae_proper_list_len_loop(msig, int64_t{0}); }, [&]() { return int64_t{-1}; });
  if ((!al_is_pair(msig)) || (!al_is_sym(al_head(msig))) || al_is_null(al_head(msig))) {
    return xae_raise(al_cat("Trait error: malformed method signature in trait ", tname));
  } else {
    const auto mraw = al_str(al_head(msig));
    const auto mlow = al_string_downcase(mraw);
    const auto params0 = al_if((n >= int64_t{2}), [&]() { return al_head(al_tail(msig)); }, [&]() { return nullptr; });
    const auto arrow = al_if((n >= int64_t{3}), [&]() { return al_nth(int64_t{2}, msig); }, [&]() { return nullptr; });
    const auto ret0 = al_if((n >= int64_t{4}), [&]() { return al_nth(int64_t{3}, msig); }, [&]() { return nullptr; });
    const auto tail = al_if((n >= int64_t{4}), [&]() { return al_tail(al_tail(al_tail(al_tail(msig)))); }, [&]() { return nullptr; });
    const auto has_eff = al_and(al_is_pair(tail), [&]() -> AlVal { return xae_trait_cap_form_p(al_head(tail)); });
    const auto eff = al_if(al_truthy(has_eff), [&]() { return al_head(tail); }, [&]() { return nullptr; });
    const auto rest = al_if(al_truthy(has_eff), [&]() { return al_tail(tail); }, [&]() { return tail; });
    const auto owner = xae_trait_of_method(mlow, smap);
    if ((al_len(mraw) == int64_t{0}) ||
      (!al_truthy(xae_qual_name_ok_p(mlow))) ||
      al_truthy(xae_sym_bang_p(al_head(msig)))) {
      return xae_raise(al_cat("Trait error: invalid method name ", mlow, " in trait ", tname));
    } else if (al_has(seen, mlow) ||
      (!al_is_null(owner)) ||
      (!(al_is_null(al_get(smap, al_sym(al_cat("__trait_at:", mlow))))))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " collides with an existing trait member"));
    } else if ((n < int64_t{4}) ||
      (!al_is_sym(arrow)) ||
      (!(al_equal(al_string_downcase(al_str(arrow)), "->")))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"));
    } else if (xae_proper_list_len_loop(params0, int64_t{0}) < int64_t{1}) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"));
    } else if (al_truthy(xae_params_bind_result_p(params0))) {
      return xae_raise(al_cat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result"));
    } else {
      [[maybe_unused]] const auto _rn = xae_chk_reserved_name(al_sym(mlow));
      [[maybe_unused]] const auto _ef = xae_t18b_chk_method_eff(eff, AlMap{}, mlow, tname);
      const auto params = xae_t15_expand_params_assoc(params0, amap, tps, nullptr);
      const auto ret = xae_t15_expand_bare_assoc(ret0, amap, tps);
      [[maybe_unused]] const auto _pc = xae_trait_chk_params(params, mlow, tname, smap, tpset);
      [[maybe_unused]] const auto _rc = xae_validate_and_expand_ret_type(ret, smap, tpset, AlMap{});
      [[maybe_unused]] const auto _uq = xae_trait_chk_unique(params, ret, mlow, tname);
      [[maybe_unused]] const auto _mn = xae_t15_chk_method_mentions_all(tps, params, ret, mlow, tname, smap);
      const auto self = [&]() -> AlVal {
        const auto si = xae_trait_self_idx(params, al_head(tps), int64_t{0});
        if (si < int64_t{0}) {
          return int64_t{0};
        } else {
          return si;
        }
      }();
      const auto ar = xae_proper_list_len_loop(params, int64_t{0});
      if (al_truthy(is_def)) {
        const auto [ctrs, body] = xae_trait_split_ctrs(rest, nullptr);
        if (!al_is_pair(body)) {
          return xae_raise(al_cat("Trait error: default method ", mlow, " of trait ", tname, " has an empty body"));
        } else {
          return std::vector<AlVal>{
            mlow,
            params,
            ret,
            eff,
            self,
            ar,
            ctrs,
            std::vector<AlVal>{al_head(item), body},
          };
        }
      } else {
        (void)(xae_trait_chk_contracts(rest, mlow, tname));
        return std::vector<AlVal>{mlow, params, ret, eff, self, ar, rest};
      }
    }
  }
}

/// Parses all method entries of a Wave-T15 trait.
// local
[[nodiscard]] AlVal xae_t15_parse_trait_methods(auto ms, std::string tname, auto tps, auto tpset, auto amap, auto seen, auto smap, auto acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else {
    const auto rec = xae_t15_parse_trait_method(al_head(ms), tname, tps, tpset, amap, seen, smap);
    return xae_t15_parse_trait_methods(
      al_tail(ms),
      tname,
      tps,
      tpset,
      amap,
      al_put(seen, al_at_c<0>(rec), true),
      smap,
      al_cons(rec, acc)
    );
  }
}

/// Registers each associated type of a trait in `smap` under `__trait_at:<name>`.
// local
[[nodiscard]] AlVal xae_t15_reg_assocs(auto assocs, std::string tname, int64_t ar, auto smap) {
  if (!al_is_pair(assocs)) {
    return smap;
  } else {
    const auto a = al_head(assocs);
    return xae_t15_reg_assocs(
      al_tail(assocs),
      tname,
      ar,
      al_put(smap, al_sym(al_cat("__trait_at:", al_at_c<0>(a))), std::vector<AlVal>{tname, ar, al_at_c<1>(a)})
    );
  }
}

/// Evaluates a Wave-T15 multi-parameter or associated-type `(trait (Name tp1 ...) [:super ...] ...)` declaration.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_eval_trait(auto args, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto [tname, tps] = xae_t15_parse_trait_hdr(al_head(args), smap);
  const auto tpset = xae_tparam_set(tps, AlMap{});
  const auto body = al_tail(args);
  const auto has_sup = al_and(al_is_pair(body), [&]() -> AlVal { return xae_super_kw_p(al_head(body)); });
  const auto sup_es = [&]() -> AlVal {
    if (al_truthy(has_sup)) {
      if (!al_is_pair(al_tail(body))) {
        return xae_raise(al_cat("Trait error: :super of trait ", tname, " names no supertrait"));
      } else {
        const auto es = xae_super_spec_entries(al_head(al_tail(body)));
        if (al_is_null(es)) {
          return xae_raise(al_cat("Trait error: malformed :super clause in trait ", tname));
        } else {
          return es;
        }
      }
    } else {
      return nullptr;
    }
  }();
  const auto raw_items = al_if(al_truthy(has_sup), [&]() { return al_tail(al_tail(body)); }, [&]() { return body; });
  const auto [sups, smaps] = xae_t15_parse_supers(sup_es, tname, tps, smap, AlMap{}, nullptr, nullptr);
  const auto [aes, mitems] = xae_t15_split_trait_items(raw_items, nullptr, nullptr);
  if (al_is_null(mitems) && al_is_null(sups) && al_is_null(aes)) {
    return xae_raise(al_cat("Trait error: trait ", tname, " declares no methods"));
  } else {
    const auto assocs = xae_t15_parse_assocs(aes, tname, tps, tpset, smap, AlMap{}, nullptr);
    const auto smap1 = xae_t15_reg_assocs(assocs, tname, xae_proper_list_len_loop(tps, int64_t{0}), smap);
    const auto amap = xae_t15_assoc_map(assocs, AlMap{});
    const auto ms = xae_t15_parse_trait_methods(mitems, tname, tps, tpset, amap, AlMap{}, smap1, nullptr);
    [[maybe_unused]] const auto _mm = xae_trait_chk_method_mods(ms, tname);
    [[maybe_unused]] const auto _fr = xae_trait_chk_free(ms, tname, genv);
    const auto trec = std::vector<AlVal>{tname, al_head(tps), ms, sups, tps, assocs, smaps};
    const auto g1 = xae_genv_with_structs(
      genv,
      al_put(al_put(smap1, al_sym("__xat_any_trait"), true), xae_trait_key(tname), trec)
    );
    const auto g2 = xae_trait_register_methods(ms, tname, g1);
    return std::make_tuple(al_sym(tname), g2);
  }
}

/// Canonical tuple key string for an N-ary concrete impl target tuple (`(i64 str)` -> `"(i64 str)"`).
[[nodiscard]] std::string xae_t15_tuple_key(auto tys) {
  if (al_is_pair(tys) && al_is_null(al_tail(tys))) {
    return al_head(tys);
  } else {
    return al_cat("(", al_string_join(tys, " "), ")");
  }
}

/// Splits an impl's member forms into `(values assoc-bindings def-forms)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_split_impl_items(auto items, auto bacc, auto dacc) {
  if (!al_is_pair(items)) {
    return std::make_tuple(al_reverse(bacc), al_reverse(dacc));
  } else if (xae_t15_assoc_form_p(al_head(items))) {
    return xae_t15_split_impl_items(al_tail(items), al_cons(al_head(items), bacc), dacc);
  } else {
    return xae_t15_split_impl_items(al_tail(items), bacc, al_cons(al_head(items), dacc));
  }
}

/// True when `texpr` contains any `!`-prefixed uniqueness annotation (ignoring concrete effects in `(fn ... eff)`).
// local
[[nodiscard]] bool xae_t15_has_uniq_bang_p(auto texpr) {
  if (al_is_sym(texpr)) {
    return (al_truthy(xae_sym_bang_p(texpr)) &&
      (!(al_truthy(xae_cap_name_valid_p(al_sub(al_string_downcase(al_str(texpr)), int64_t{1}, al_len(al_str(texpr))))))) &&
      (!(al_equal(al_string_downcase(al_str(texpr)), "!pure"))));
  } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto hs = al_string_downcase(al_str(al_head(texpr)));
    if (al_truthy(xae_sym_bang_p(al_head(texpr)))) {
      return true;
    } else if (al_equal(hs, "fn") || al_equal(hs, "function")) {
      return (al_is_pair(al_tail(texpr)) &&
        al_is_pair(al_tail(al_tail(texpr))) &&
        (xae_t15_list_has_uniq_p(al_head(al_tail(texpr))) ||
          xae_t15_has_uniq_bang_p(al_nth(int64_t{2}, texpr))));
    } else if (al_equal(hs, "quote")) {
      return false;
    } else {
      return xae_t15_list_has_uniq_p(al_tail(texpr));
    }
  } else if (al_is_pair(texpr)) {
    return (xae_t15_has_uniq_bang_p(al_head(texpr)) || xae_t15_has_uniq_bang_p(al_tail(texpr)));
  } else {
    return false;
  }
}

/// Checks `xae-t15-has-uniq-bang-p` over a list of type expressions.
// local
[[nodiscard]] bool xae_t15_list_has_uniq_p(auto xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xae_t15_has_uniq_bang_p(al_head(xs))) {
    return true;
  } else {
    return xae_t15_list_has_uniq_p(al_tail(xs));
  }
}

/// Rejects any refined alias or inline refinement inside an associated type binding.
// local
[[nodiscard]] bool xae_t15_chk_assoc_no_refine(auto texpr, std::string anm, auto smap, auto tpset) {
  if (al_is_sym(texpr)) {
    const auto low = al_string_downcase(al_str(texpr));
    if ((!(al_has(tpset, low))) && (!(al_is_null(xae_t12_refine_of(texpr, smap, tpset))))) {
      return al_truthy(xae_raise(al_cat("Type error: associated type ", anm, " cannot be bound to the refined alias ", al_str(texpr), "; bind its base type")));
    } else {
      return true;
    }
  } else if (al_truthy(xae_t12_refine_p(texpr, smap, tpset))) {
    return al_truthy(xae_raise(al_cat("Type error: associated type ", anm, " cannot be bound to a refined type; bind its base type")));
  } else if (al_is_pair(texpr)) {
    (void)(xae_t15_chk_assoc_no_refine(al_head(texpr), anm, smap, tpset));
    return xae_t15_chk_assoc_no_refine(al_tail(texpr), anm, smap, tpset);
  } else {
    return true;
  }
}

/// Validates and collects `(:type Name T)` bindings for an impl, checking completeness, no `!`, no undeclared vars, no refinements.
// local
[[nodiscard]] AlVal xae_t15_parse_impl_assocs(auto bs, auto trec, std::string tname, std::string key, auto tpset, auto smap, auto acc) {
  if (!al_is_pair(bs)) {
    return xae_t15_chk_all_assocs_bound(xae_t15_trec_assocs(trec), acc, tname, key);
  } else {
    const auto b = al_head(bs);
    if (!(al_truthy(xae_proper_list_p(b)) &&
      (xae_proper_list_len_loop(b, int64_t{0}) == int64_t{3}) &&
      al_is_sym(al_head(al_tail(b))) &&
      (!al_is_null(al_head(al_tail(b)))))) {
      return xae_raise(al_cat("Impl error: malformed associated type binding ", xae_format_sexp(b), " in impl ", tname));
    } else {
      const auto anm = al_string_downcase(al_str(al_head(al_tail(b))));
      const auto ty = al_nth(int64_t{2}, b);
      const auto decl = xae_t15_find_assoc(xae_t15_trec_assocs(trec), anm);
      if (al_is_null(decl)) {
        return xae_raise(al_cat("Impl error: trait ", tname, " has no associated type ", anm));
      } else if (al_has(acc, anm)) {
        return xae_raise(al_cat("Impl error: duplicate binding for associated type ", anm, " in impl ", tname));
      } else if (al_truthy(xae_t15r_chk_binding(ty, ty, smap)) && xae_t15_has_uniq_bang_p(ty)) {
        return xae_raise(al_cat("Type error: associated type ", anm, " cannot be bound to a unique type"));
      } else {
        (void)(xae_validate_type_expr(ty, smap, tpset, AlMap{}, nullptr, nullptr));
        (void)(xae_t15_chk_assoc_no_refine(ty, anm, smap, tpset));
        return xae_t15_parse_impl_assocs(
          al_tail(bs),
          trec,
          tname,
          key,
          tpset,
          smap,
          al_put(acc, anm, ty)
        );
      }
    }
  }
}

/// Finds an associated type record `#(name bounds)` in a trait's assoc list, or nil.
// local
[[nodiscard]] AlVal xae_t15_find_assoc(auto assocs, std::string nm) {
  if (!al_is_pair(assocs)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(assocs)), nm) ||
    al_equal(xae_base_name(al_at_c<0>(al_head(assocs))), xae_base_name(nm))) {
    return al_head(assocs);
  } else {
    return xae_t15_find_assoc(al_tail(assocs), nm);
  }
}

/// Verifies every associated type declared by `tname` is bound in `bmap`.
// local
[[nodiscard]] AlVal xae_t15_chk_all_assocs_bound(auto assocs, auto bmap, std::string tname, std::string key) {
  if (!al_is_pair(assocs)) {
    return bmap;
  } else {
    const auto anm = al_at_c<0>(al_head(assocs));
    if (al_has(bmap, anm) || al_has(bmap, xae_base_name(anm))) {
      return xae_t15_chk_all_assocs_bound(al_tail(assocs), bmap, tname, key);
    } else {
      return xae_raise(al_cat("Impl error: impl of trait ", tname, " for ", key, " does not bind associated type ", anm));
    }
  }
}

/// Validates concrete impl target types `T1 ... Tn`, rejecting structural records and unknown types.
// local
[[nodiscard]] AlVal xae_t15_chk_conc_targets(auto ts, std::string tname, auto smap, auto acc) {
  if (!al_is_pair(ts)) {
    return al_reverse(acc);
  } else {
    const auto t0 = al_head(ts);
    const auto et = xae_expand_type(t0, smap, AlMap{}, AlMap{}, AlMap{});
    if (xae_t15_record_form_p(et)) {
      return xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
    } else if (!(al_is_sym(t0) && (!al_is_null(t0)))) {
      return xae_raise(al_cat("Impl error: invalid target type ", xae_format_sexp(t0), " for trait ", tname));
    } else {
      const auto ty = al_string_downcase(al_str(t0));
      if (!(al_truthy(xae_impl_target_ok_p(ty, smap)))) {
        return xae_raise(al_cat("Impl error: invalid target type ", ty, " for trait ", tname));
      } else {
        return xae_t15_chk_conc_targets(al_tail(ts), tname, smap, al_cons(ty, acc));
      }
    }
  }
}

/// Parses one position of a parameterized impl target tuple into `(conc ty)`, `(ctor head vars)`, or `(var v)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t15_parse_pat_pos(auto p, auto tpset, std::string tname, auto smap, auto seen) {
  if (al_is_sym(p) && (!al_is_null(p))) {
    const auto low = al_string_downcase(al_str(p));
    if (al_has(tpset, low)) {
      if (al_has(seen, low)) {
        return xae_raise(al_cat("Impl error: impl variable ", low, " occurs twice in the target of trait ", tname));
      } else {
        return std::make_tuple(std::vector<AlVal>{al_sym("var"), low}, al_put(seen, low, true), nullptr);
      }
    } else if (xae_t15_record_form_p(xae_expand_type(p, smap, AlMap{}, AlMap{}, AlMap{}))) {
      return xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
    } else if (al_truthy(xae_impl_target_ok_p(low, smap))) {
      return std::make_tuple(std::vector<AlVal>{al_sym("conc"), low}, seen, true);
    } else {
      return xae_raise(al_cat("Impl error: invalid target type ", low, " for trait ", tname));
    }
  } else if (al_is_pair(p) &&
    al_truthy(xae_proper_list_p(p)) &&
    al_is_sym(al_head(p)) &&
    (!al_is_null(al_head(p)))) {
    const auto ctor = al_string_downcase(al_str(al_head(p)));
    if (xae_t15_record_head_p(ctor)) {
      return xae_raise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
    } else {
      const auto [kind, arity] = xae_impl_par_ctor(ctor, smap);
      if (al_equal(kind, "")) {
        return xae_raise(al_cat("Impl error: invalid target type ", xae_format_sexp(p), " for trait ", tname));
      } else if (!(xae_proper_list_len_loop(al_tail(p), int64_t{0}) == arity)) {
        return xae_raise(al_cat("Impl error: target type ", xae_format_sexp(p), " of impl ", tname, " expects ", al_str(arity), " type arguments"));
      } else {
        const auto [vars, seen2] = xae_t15_parse_ctor_vars(al_tail(p), tpset, tname, seen, nullptr);
        return std::make_tuple(std::vector<AlVal>{al_sym("ctor"), ctor, vars}, seen2, true);
      }
    }
  } else {
    return xae_raise(al_cat("Impl error: invalid target type ", xae_format_sexp(p), " for trait ", tname));
  }
}

/// Validates constructor pattern arguments are distinct impl type variables.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_parse_ctor_vars(auto args, auto tpset, std::string tname, auto seen, auto acc) {
  if (!al_is_pair(args)) {
    return std::make_tuple(al_reverse(acc), seen);
  } else {
    const auto a = al_head(args);
    if (!(al_is_sym(a) && (!al_is_null(a)))) {
      return xae_raise(al_cat("Impl error: invalid pattern argument ", xae_format_sexp(a), " in impl ", tname));
    } else {
      const auto low = al_string_downcase(al_str(a));
      if (!(al_has(tpset, low))) {
        return xae_raise(al_cat("Impl error: undeclared impl variable ", low, " in target of trait ", tname));
      } else if (al_has(seen, low)) {
        return xae_raise(al_cat("Impl error: impl variable ", low, " occurs twice in the target of trait ", tname));
      } else {
        return xae_t15_parse_ctor_vars(
          al_tail(args),
          tpset,
          tname,
          al_put(seen, low, true),
          al_cons(low, acc)
        );
      }
    }
  }
}

/// Parses all target positions of a parameterized impl, verifying linearity and at least one anchored position.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_parse_pat_tuple(auto ps, auto tpset, std::string tname, auto smap, auto seen, auto anchored, auto acc) {
  if (!al_is_pair(ps)) {
    if (!al_truthy(anchored)) {
      return xae_raise(al_cat("Impl error: impl of ", tname, " must anchor at least one position"));
    } else {
      return std::make_tuple(al_reverse(acc), seen);
    }
  } else {
    const auto [pat, seen2, anch2] = xae_t15_parse_pat_pos(al_head(ps), tpset, tname, smap, seen);
    return xae_t15_parse_pat_tuple(
      al_tail(ps),
      tpset,
      tname,
      smap,
      seen2,
      al_or(anchored, [&]() -> AlVal { return anch2; }),
      al_cons(pat, acc)
    );
  }
}

/// True when two target pattern positions unify (var with anything, conc with equal conc, ctor with equal head).
// local
[[nodiscard]] bool xae_t15_pat_pos_overlap_p(auto p1, auto p2) {
  const auto k1 = al_at_c<0>(p1);
  const auto k2 = al_at_c<0>(p2);
  if (al_eq(k1, al_sym("var")) || al_eq(k2, al_sym("var"))) {
    return true;
  } else if (al_eq(k1, al_sym("conc")) && al_eq(k2, al_sym("conc"))) {
    return al_equal(al_at_c<1>(p1), al_at_c<1>(p2));
  } else if (al_eq(k1, al_sym("ctor")) && al_eq(k2, al_sym("ctor"))) {
    return al_equal(al_at_c<1>(p1), al_at_c<1>(p2));
  } else {
    return false;
  }
}

/// True when two target pattern tuples of equal arity overlap position-wise.
// local
[[nodiscard]] bool xae_t15_pat_tuple_overlap_p(auto ts1, auto ts2) {
  if (al_is_null(ts1) && al_is_null(ts2)) {
    return true;
  } else if (al_is_null(ts1) || al_is_null(ts2)) {
    return false;
  } else if (xae_t15_pat_pos_overlap_p(al_head(ts1), al_head(ts2))) {
    return xae_t15_pat_tuple_overlap_p(al_tail(ts1), al_tail(ts2));
  } else {
    return false;
  }
}

/// Checks that a new impl's pattern tuple does not overlap any previously registered impl of `tname` (`key` is the
/// new impl's target display, used only in the diagnostic).
// local
[[nodiscard]] bool xae_t15_chk_overlap(auto pats, std::string key, std::string tname, auto smap) {
  return xae_t15_chk_overlap_loop(
    al_map_get_or(smap, al_sym(al_cat("__impl_pats:", tname)), nullptr),
    pats,
    key,
    tname
  );
}

/// Walks existing registered impl entries `#(key pats ...)` checking for position-wise overlap.
// local
[[nodiscard]] bool xae_t15_chk_overlap_loop(auto entries, auto pats, std::string key, std::string tname) {
  if (!al_is_pair(entries)) {
    return true;
  } else {
    const auto e = al_head(entries);
    if (xae_t15_pat_tuple_overlap_p(pats, al_at_c<1>(e))) {
      return al_truthy(xae_raise(al_cat("Impl error: overlapping impls of trait ", tname, " for ", xae_t15r_tgt_disp(al_at_c<4>(e)), " and ", key)));
    } else {
      return xae_t15_chk_overlap_loop(al_tail(entries), pats, key, tname);
    }
  }
}

/// Formats a pattern tuple into a unique canonical key string (N = 1 constructor uses bare head for Wave-T11 parity).
// local
[[nodiscard]] std::string xae_t15_pat_key(auto pats, auto acc) {
  if (al_is_null(acc) &&
    al_is_pair(pats) &&
    al_is_null(al_tail(pats)) &&
    al_eq(al_at_c<0>(al_head(pats)), al_sym("ctor"))) {
    return al_at_c<1>(al_head(pats));
  } else if (!al_is_pair(pats)) {
    return xae_t15_tuple_key(al_reverse(acc));
  } else {
    const auto p = al_head(pats);
    return xae_t15_pat_key(
      al_tail(pats),
      al_cons([&]() -> AlVal {
        if (al_eq(al_at_c<0>(p), al_sym("conc"))) {
          return al_at_c<1>(p);
        } else if (al_eq(al_at_c<0>(p), al_sym("var"))) {
          return "_";
        } else {
          return al_cat("(", al_at_c<1>(p), ")");
        }
      }(), acc)
    );
  }
}

/// Substitutes multiple trait type parameters and associated type bindings inside a surface type expression.
// local
[[nodiscard]] AlVal xae_t15_subst_many(auto texpr, auto submap) {
  if (al_is_sym(texpr) && (!al_is_null(texpr))) {
    const auto low = al_string_downcase(al_str(texpr));
    if (al_has(submap, low)) {
      return al_get(submap, low);
    } else {
      return texpr;
    }
  } else if (al_is_pair(texpr) && al_is_sym(al_head(texpr)) && (!al_is_null(al_head(texpr)))) {
    const auto h = al_string_downcase(al_str(al_head(texpr)));
    if (al_has(submap, al_cat("at:", h))) {
      return al_get(submap, al_cat("at:", h));
    } else {
      return al_cons(al_head(texpr), xae_t15_subst_many_list(al_tail(texpr), submap, nullptr));
    }
  } else if (al_is_pair(texpr)) {
    return al_cons(xae_t15_subst_many(al_head(texpr), submap), xae_t15_subst_many(al_tail(texpr), submap));
  } else {
    return texpr;
  }
}

/// Helper mapping `xae-t15-subst-many` over a list.
// local
[[nodiscard]] AlVal xae_t15_subst_many_list(auto xs, auto submap, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_subst_many_list(
      al_tail(xs),
      submap,
      al_cons(xae_t15_subst_many(al_head(xs), submap), acc)
    );
  }
}

/// Builds a substitution map from trait parameter names + associated type bindings to target types.
// local
[[nodiscard]] AlVal xae_t15_build_submap(auto tps, auto targets, auto abinds, auto acc) {
  if ((!al_is_pair(tps)) || (!al_is_pair(targets))) {
    return xae_t15_add_assoc_subs(al_map_keys(abinds), abinds, acc);
  } else {
    return xae_t15_build_submap(
      al_tail(tps),
      al_tail(targets),
      abinds,
      al_put(acc, al_head(tps), al_head(targets))
    );
  }
}

/// Adds `at:<assoc>` and bare `<assoc>` entries from an impl's associated type binding map.
// local
[[nodiscard]] AlVal xae_t15_add_assoc_subs(auto ks, auto abinds, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(abinds, k);
    const auto b = xae_base_name(k);
    return xae_t15_add_assoc_subs(
      al_tail(ks),
      abinds,
      al_put(al_put(al_put(al_put(acc, k, v), al_cat("at:", k), v), b, v), al_cat("at:", b), v)
    );
  }
}

/// Compiles and installs each `(def m ...)` method of a Wave-T15 impl into `genv`, returning `(values tbl genv)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_install_impl_defs(auto dfs, auto trec, std::string tname, std::string key, auto btp, auto abinds, auto genv, auto tbl) {
  if (!al_is_pair(dfs)) {
    return std::make_tuple(tbl, genv);
  } else {
    const auto d = al_head(dfs);
    if (!(al_is_pair(d) &&
      al_truthy(xae_proper_list_p(d)) &&
      al_truthy(xae_impl_def_head_p(al_head(d))) &&
      al_is_pair(al_tail(d)) &&
      al_is_sym(al_head(al_tail(d))) &&
      (!al_is_null(al_head(al_tail(d)))))) {
      return xae_raise(al_cat("Impl error: malformed method definition in impl of trait ", tname));
    } else {
      const auto mlow = al_string_downcase(al_str(al_head(al_tail(d))));
      const auto rec = xae_trait_method_rec(al_at_c<2>(trec), mlow);
      if (al_is_null(rec)) {
        return xae_raise(al_cat("Impl error: trait ", tname, " has no method ", mlow));
      } else {
        const auto mnm = al_at_c<0>(rec);
        const auto params_raw = al_nth(int64_t{2}, d);
        const auto after = al_tail(al_tail(al_tail(d)));
        const auto has_ret = xae_return_arrow_p(after);
        const auto rawret = al_if(al_truthy(has_ret), [&]() { return xae_return_type_with_body(after, "impl"); }, [&]() { return nullptr; });
        const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
        const auto rem = xae_split_defun_cap(after1, AlMap{});
        const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
        const auto body = al_at_c<3>(cinfo);
        const auto smap = xae_genv_structs(genv);
        const auto pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, btp, AlMap{});
        const auto params = al_at_c<0>(pinfo);
        const auto preqs = al_append(al_at_c<1>(pinfo), al_at_c<0>(cinfo));
        const auto clo = xae_make_clo_trc(
          params,
          body,
          nullptr,
          genv,
          al_cat(tname, ":", key, ":", mnm),
          preqs,
          al_at_c<1>(cinfo),
          al_at_c<2>(cinfo),
          xae_opt_pts(xae_params_ptypes(params_raw, btp, smap)),
          al_if(al_truthy(has_ret), [&]() { return xae_ret_marker(rawret, btp, smap); }, [&]() { return nullptr; }),
          al_at_c<2>(pinfo),
          xae_caps_of_def(
            after1,
            AlMap{},
            nullptr,
            al_or(has_ret, [&]() -> AlVal { return xae_caps_typed_params_p(params_raw); }),
            params_raw,
            nullptr
          )
        );
        const auto ng = xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv);
        return xae_t15_install_impl_defs(
          al_tail(dfs),
          trec,
          tname,
          key,
          btp,
          abinds,
          ng,
          al_put(tbl, al_sym(mnm), true)
        );
      }
    }
  }
}

/// Installs trait default methods omitted by a Wave-T15 impl after substituting target types and associated bindings.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_fill_defaults(auto ms, std::string tname, std::string key, auto submap, auto btp, auto genv, auto tbl) {
  if (!al_is_pair(ms)) {
    return std::make_tuple(tbl, genv);
  } else {
    const auto rec = al_head(ms);
    const auto mnm = al_at_c<0>(rec);
    if ((!(al_is_null(al_get(tbl, al_sym(mnm))))) ||
      (al_len(rec) < int64_t{8}) ||
      (!al_is_vec(al_at_c<7>(rec)))) {
      return xae_t15_fill_defaults(al_tail(ms), tname, key, submap, btp, genv, tbl);
    } else {
      const auto dvec = al_at_c<7>(rec);
      const auto params_raw = xae_t15_subst_many(al_at_c<1>(rec), submap);
      const auto ret_raw = xae_t15_subst_many(al_at_c<2>(rec), submap);
      const auto smap = xae_genv_structs(genv);
      const auto pinfo = xae_parse_params_with_reqs(params_raw, "impl", smap, btp, AlMap{});
      const auto clo = xae_make_clo_trc(
        al_at_c<0>(pinfo),
        al_at_c<1>(dvec),
        nullptr,
        genv,
        al_cat(tname, ":", key, ":", mnm),
        al_at_c<1>(pinfo),
        nullptr,
        nullptr,
        xae_opt_pts(xae_params_ptypes(params_raw, btp, smap)),
        xae_ret_marker(ret_raw, btp, smap),
        al_at_c<2>(pinfo),
        xae_caps_spec_mask(
          al_if(al_is_pair(al_at_c<0>(dvec)), [&]() { return al_head(al_at_c<0>(dvec)); }, [&]() { return nullptr; }),
          AlMap{},
          true
        )
      );
      const auto ng = xae_env_define_global(xae_impl_fn_sym(tname, key, mnm), clo, genv);
      return xae_t15_fill_defaults(
        al_tail(ms),
        tname,
        key,
        submap,
        btp,
        ng,
        al_put(tbl, al_sym(mnm), true)
      );
    }
  }
}

/// Evaluates a Wave-T15 concrete or parameterized N-ary / associated-type `(impl ...)` declaration.
[[nodiscard]] AlVal xae_t15_eval_impl(auto args, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto isp = (xae_t15_impl_par_form_p(args) && (!(al_truthy(xae_impl_plain_hdr_p(al_head(args), smap)))));
  const auto hdr = al_if(al_truthy(isp), [&]() { return al_head(al_tail(args)); }, [&]() { return al_head(args); });
  const auto items = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
  if (!(al_is_pair(hdr) &&
    al_truthy(xae_proper_list_p(hdr)) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))))) {
    return xae_raise("Impl error: expected (impl (Trait Type ...) ...)");
  } else {
    const auto tname = al_string_downcase(al_str(al_head(hdr)));
    const auto trec = xae_lookup_trait(tname, smap);
    if (al_is_null(trec)) {
      return xae_raise(al_cat("Impl error: unknown trait ", tname));
    } else {
      const auto tps = xae_t15_trec_tps(trec);
      const auto want = xae_proper_list_len_loop(tps, int64_t{0});
      const auto got = xae_proper_list_len_loop(al_tail(hdr), int64_t{0});
      if (!(want == got)) {
        return xae_raise(al_cat("Type error: trait ", tname, " expects ", al_str(want), " type arguments, got ", al_str(got)));
      } else if (al_truthy(isp)) {
        return xae_t15_eval_impl_par(al_head(args), al_tail(hdr), items, trec, tname, smap, genv);
      } else {
        return xae_t15_eval_impl_conc(al_tail(hdr), items, trec, tname, smap, genv);
      }
    }
  }
}

/// Evaluates a concrete Wave-T15 impl `(impl (Trait T1 ... Tn) [:type ...] (def ...) ...)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_eval_impl_conc(auto targets, auto items, auto trec, std::string tname, auto smap, auto genv) {
  const auto tys = xae_t15_chk_conc_targets(targets, tname, smap, nullptr);
  const auto key = xae_t15_tuple_key(tys);
  const auto pats = xae_t15_conc_pats(tys, nullptr);
  [[maybe_unused]] const auto _ov = xae_t15_chk_overlap(pats, xae_t15r_tgt_disp(targets), tname, smap);
  const auto [abs, dfs] = xae_t15_split_impl_items(items, nullptr, nullptr);
  const auto abinds = xae_t15_parse_impl_assocs(abs, trec, tname, key, AlMap{}, smap, AlMap{});
  const auto submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, AlMap{});
  [[maybe_unused]] const auto _sg = xae_t15r_chk_mp_sigs(
    dfs,
    trec,
    tname,
    xae_t15r_tgt_disp(targets),
    submap,
    AlMap{},
    smap
  );
  const auto [tbl1, g1] = xae_t15_install_impl_defs(dfs, trec, tname, key, AlMap{}, abinds, genv, AlMap{});
  const auto [tbl2, g2] = xae_t15_fill_defaults(al_at_c<2>(trec), tname, key, submap, AlMap{}, g1, tbl1);
  [[maybe_unused]] const auto _cm = xae_impl_chk_complete(al_at_c<2>(trec), tbl2, tname, key);
  const auto sm0 = xae_genv_structs(g2);
  const auto old_ps = al_map_get_or(sm0, al_sym(al_cat("__impl_pats:", tname)), nullptr);
  const auto ent = std::vector<AlVal>{key, pats, nullptr, abinds, targets};
  const auto pend = std::vector<AlVal>{tname, key, targets, AlMap{}, nullptr, abinds, trec};
  const auto sm1 = al_put(al_put(al_put(al_put(sm0, xae_impl_key(tname, key), tbl2), al_sym(al_cat("__impl_pats:", tname)), al_cons(ent, old_ps)), al_sym(al_cat("__impl_at:", tname, ":", key)), abinds), al_sym("__xat_t15_pending"), al_cons(pend, al_map_get_or(sm0, al_sym("__xat_t15_pending"), nullptr)));
  return std::make_tuple(al_sym(al_cat(tname, ":", key)), xae_genv_with_structs(g2, sm1));
}

/// Wraps each concrete type name as a `(conc ty)` pattern entry for overlap checking.
// local
[[nodiscard]] AlVal xae_t15_conc_pats(auto tys, auto acc) {
  if (!al_is_pair(tys)) {
    return al_reverse(acc);
  } else {
    return xae_t15_conc_pats(
      al_tail(tys),
      al_cons(std::vector<AlVal>{al_sym("conc"), al_head(tys)}, acc)
    );
  }
}

/// Evaluates a parameterized Wave-T15 impl `(impl (tpdecl ...) (Trait P1 ... Pn) [:type ...] (def ...) ...)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_eval_impl_par(auto tpdecls, auto targets, auto items, auto trec, std::string tname, auto smap, auto genv) {
  const auto [tps, eps, cns, _wc] = xae_parse_fn_tparams_loop(
    tpdecls,
    al_cat("impl ", tname),
    AlMap{},
    nullptr,
    nullptr,
    nullptr
  );
  if (al_is_pair(eps)) {
    return xae_raise(al_cat("Impl error: effect parameters are not supported in impl ", tname));
  } else if (al_is_null(tps)) {
    return xae_raise(al_cat("Impl error: parameterized impl of trait ", tname, " declares no type parameters"));
  } else {
    const auto tpset = xae_tparam_set(tps, AlMap{});
    const auto [pats, _seen] = xae_t15_parse_pat_tuple(targets, tpset, tname, smap, AlMap{}, nullptr, nullptr);
    const auto key = xae_t15_pat_key(pats, nullptr);
    [[maybe_unused]] const auto _ov = xae_t15_chk_overlap(pats, xae_t15r_tgt_disp(targets), tname, smap);
    [[maybe_unused]] const auto _cv = xae_impl_par_chk_cons(cns, tname, key, smap);
    const auto [abs, dfs] = xae_t15_split_impl_items(items, nullptr, nullptr);
    const auto abinds = xae_t15_parse_impl_assocs(
      abs,
      trec,
      tname,
      xae_t15r_tgt_disp(targets),
      tpset,
      smap,
      AlMap{}
    );
    const auto submap = xae_t15_build_submap(xae_t15_trec_tps(trec), targets, abinds, AlMap{});
    [[maybe_unused]] const auto _sg = xae_t15r_chk_mp_sigs(dfs, trec, tname, xae_t15r_tgt_disp(targets), submap, tpset, smap);
    const auto [tbl1, g1] = xae_t15_install_impl_defs(dfs, trec, tname, key, tpset, abinds, genv, AlMap{});
    const auto [tbl2, g2] = xae_t15_fill_defaults(al_at_c<2>(trec), tname, key, submap, tpset, g1, tbl1);
    [[maybe_unused]] const auto _cm = xae_impl_chk_complete(al_at_c<2>(trec), tbl2, tname, key);
    const auto sm0 = xae_genv_structs(g2);
    const auto old_ps = al_map_get_or(sm0, al_sym(al_cat("__impl_pats:", tname)), nullptr);
    const auto ent = std::vector<AlVal>{key, pats, cns, abinds, targets};
    const auto pend = std::vector<AlVal>{tname, key, targets, tpset, cns, abinds, trec};
    const auto sm1 = al_put(al_put(al_put(al_put(sm0, xae_impl_key(tname, key), tbl2), al_sym(al_cat("__impl_pats:", tname)), al_cons(ent, old_ps)), al_sym(al_cat("__impl_at:", tname, ":", key)), abinds), al_sym("__xat_t15_pending"), al_cons(pend, al_map_get_or(sm0, al_sym("__xat_t15_pending"), nullptr)));
    return std::make_tuple(al_sym(al_cat(tname, ":", key)), xae_genv_with_structs(g2, sm1));
  }
}

/// Runtime dispatch for multi-parameter trait methods whose trait parameters are determined by argument values.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_t15_disp_mp(auto trec, std::string tr, std::string m, auto arg_vals, auto smap, auto genv, int64_t d) {
  const auto tps = xae_t15_trec_tps(trec);
  const auto mrec = xae_trait_method_rec(al_at_c<2>(trec), m);
  const auto ps = al_if(al_is_null(mrec), [&]() { return nullptr; }, [&]() { return al_at_c<1>(mrec); });
  const auto vmap = xae_t15_rt_bind_args(ps, arg_vals, tps, smap, AlMap{});
  const auto entries = al_map_get_or(smap, al_sym(al_cat("__impl_pats:", tr)), nullptr);
  const auto hit = xae_t15_rt_find_impl(entries, tps, vmap, smap);
  if (al_is_null(hit)) {
    return xae_raise(al_cat("Type error: types ", xae_t15_rt_tuple_str(tps, vmap, smap, nullptr), " do not implement trait ", tr));
  } else {
    const auto key = al_at_c<0>(hit);
    const auto fn = al_get(xae_genv_bindings(genv), xae_impl_fn_sym(tr, key, m));
    if (!al_truthy(functionp(fn))) {
      return xae_raise(al_cat("Type error: impl of trait ", tr, " for ", key, " defines no method ", m));
    } else {
      return xae_apply_tail_d(fn, arg_vals, genv, d);
    }
  }
}

/// Maps each trait type parameter that directly types a parameter to its runtime argument value.
// local
[[nodiscard]] AlVal xae_t15_rt_bind_args(auto ps, auto args, auto tps, auto smap, auto acc) {
  if ((!al_is_pair(ps)) || (!al_is_pair(args))) {
    return acc;
  } else {
    const auto pty = al_head(al_tail(al_head(ps)));
    const auto v = al_head(args);
    if (al_is_sym(pty) &&
      (!al_is_null(pty)) &&
      al_truthy(xae_eff_member_p(al_string_downcase(al_str(pty)), tps))) {
      return xae_t15_rt_bind_args(
        al_tail(ps),
        al_tail(args),
        tps,
        smap,
        al_put(acc, al_string_downcase(al_str(pty)), v)
      );
    } else {
      return xae_t15_rt_bind_args(al_tail(ps), al_tail(args), tps, smap, acc);
    }
  }
}

/// Formats runtime argument type names for a multi-parameter missing-impl diagnostic.
// local
[[nodiscard]] std::string xae_t15_rt_tuple_str(auto tps, auto vmap, auto smap, auto acc) {
  if (!al_is_pair(tps)) {
    return al_cat("(", al_string_join(al_reverse(acc), " "), ")");
  } else {
    const auto tp = al_head(tps);
    return xae_t15_rt_tuple_str(
      al_tail(tps),
      vmap,
      smap,
      al_cons(al_if(al_has(vmap, tp), [&]() { return xae_trait_val_tyname(al_get(vmap, tp), smap); }, [&]() { return "?"; }), acc)
    );
  }
}

/// Scores how specifically runtime value `v` matches pattern position `pat` (-1 = no match, higher = more specific:
/// exact concrete 4 > proper list/vec/pvec/struct 3 > pair 2 > nullable `?` 1 > blanket var 0).
// local
[[nodiscard]] int64_t xae_t15_rt_pos_score(auto pat, auto v, auto smap) {
  const auto k = al_at_c<0>(pat);
  if (al_eq(k, al_sym("var"))) {
    return int64_t{0};
  } else if (al_eq(k, al_sym("conc"))) {
    if (al_equal(xae_trait_val_tyname(v, smap), al_at_c<1>(pat))) {
      return int64_t{4};
    } else {
      return int64_t{-1};
    }
  } else if (al_eq(k, al_sym("ctor"))) {
    const auto c = al_at_c<1>(pat);
    if (al_equal(c, "list")) {
      if (al_is_null(v) || (al_is_pair(v) && al_truthy(xae_proper_list_p(v)))) {
        return int64_t{3};
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(c, "pair")) {
      if (al_is_pair(v)) {
        return int64_t{2};
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(c, "vec")) {
      if (al_truthy(xae_vecp(v))) {
        return int64_t{3};
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(c, "pvec")) {
      if (al_truthy(xae_plain_vec_p(v)) && al_truthy(al_is_vec(v))) {
        return int64_t{3};
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(c, "?")) {
      return int64_t{1};
    } else {
      if (al_equal(xae_trait_val_tyname(v, smap), c)) {
        return int64_t{3};
      } else {
        return int64_t{-1};
      }
    }
  } else {
    return int64_t{-1};
  }
}

/// Sums per-position specificity scores for an impl entry, returning -1 if any position fails to match.
// local
[[nodiscard]] int64_t xae_t15_rt_entry_score(auto pats, auto tps, auto vmap, auto smap, int64_t acc) {
  if ((!al_is_pair(pats)) || (!al_is_pair(tps))) {
    return acc;
  } else if (!(al_has(vmap, al_head(tps)))) {
    return int64_t{-1};
  } else {
    const auto sc = xae_t15_rt_pos_score(al_head(pats), al_get(vmap, al_head(tps)), smap);
    if (sc < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xae_t15_rt_entry_score(al_tail(pats), al_tail(tps), vmap, smap, al_fx_add(acc, sc));
    }
  }
}

/// Finds the most-specific registered impl entry matching all bound argument positions of a multi-parameter call.
// local
[[nodiscard]] AlVal xae_t15_rt_find_impl(auto entries, auto tps, auto vmap, auto smap) {
  return xae_t15_rt_find_best(entries, tps, vmap, smap, nullptr, int64_t{-1});
}

/// Tracks the highest-scoring matching impl entry across `entries`.
// local
[[nodiscard]] AlVal xae_t15_rt_find_best(auto entries, auto tps, auto vmap, auto smap, auto best, int64_t best_sc) {
  if (!al_is_pair(entries)) {
    return best;
  } else {
    const auto sc = xae_t15_rt_entry_score(al_at_c<1>(al_head(entries)), tps, vmap, smap, int64_t{0});
    if (sc > best_sc) {
      return xae_t15_rt_find_best(al_tail(entries), tps, vmap, smap, al_head(entries), sc);
    } else {
      return xae_t15_rt_find_best(al_tail(entries), tps, vmap, smap, best, best_sc);
    }
  }
}

/// Validates `:where` constraints of a `def` header against declared traits and associated types in `smap`.
[[nodiscard]] bool xae_t15_validate_where_cons(auto wcons, std::string fname, auto tpset, auto smap) {
  if (!al_is_pair(wcons)) {
    return true;
  } else {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("trait"))) {
      const auto tr = al_at_c<1>(c);
      const auto args = al_at_c<2>(c);
      const auto trec = xae_lookup_trait(tr, smap);
      if (al_is_null(trec)) {
        return al_truthy(xae_raise(al_cat("Type error: unknown trait ", tr, " in :where of ", fname)));
      } else if (!(xae_proper_list_len_loop(args, int64_t{0}) == xae_proper_list_len_loop(xae_t15_trec_tps(trec), int64_t{0}))) {
        return al_truthy(xae_raise(al_cat("Type error: trait ", tr, " expects ", al_str(xae_proper_list_len_loop(xae_t15_trec_tps(trec), int64_t{0})), " type arguments, got ", al_str(xae_proper_list_len_loop(args, int64_t{0})))));
      } else {
        return xae_t15_validate_where_cons(al_tail(wcons), fname, tpset, smap);
      }
    } else {
      const auto anm = al_at_c<1>(c);
      const auto arec = xae_t15_lookup_assoc(anm, smap);
      if (al_is_null(arec)) {
        return al_truthy(xae_raise(al_cat("Type error: unknown associated type ", anm, " in :where of ", fname)));
      } else {
        return xae_t15_validate_where_cons(al_tail(wcons), fname, tpset, smap);
      }
    }
  }
}

/// Rejects any constrained generic header variable that appears only in `:where` or inside projection arguments.
[[nodiscard]] bool xae_t15_chk_def_hdr_and_body(std::string fname, auto tps, [[maybe_unused]] auto cns, [[maybe_unused]] auto wcons, auto params, auto has_ret, auto rawret, [[maybe_unused]] auto body, auto smap) {
  const auto ptys = xae_t15_param_tys(params, nullptr);
  return xae_t15_chk_hdr_det_loop(
    tps,
    fname,
    ptys,
    al_if(al_truthy(has_ret), [&]() { return rawret; }, [&]() { return nullptr; }),
    smap
  );
}

/// Checks each header type variable is determined by parameter types or return type outside projections.
// local
[[nodiscard]] bool xae_t15_chk_hdr_det_loop(auto tps, std::string fname, auto ptys, auto rawret, auto smap) {
  if (!al_is_pair(tps)) {
    return true;
  } else {
    const auto tp = al_head(tps);
    if (xae_t15_list_mentions_tp_p(ptys, tp, smap) ||
      ((!al_is_null(rawret)) && xae_t15_mentions_tp_outside_proj_p(rawret, tp, smap))) {
      return xae_t15_chk_hdr_det_loop(al_tail(tps), fname, ptys, rawret, smap);
    } else {
      return al_truthy(xae_raise(al_cat("Type error: type parameter ", tp, " of ", fname, " is not determined by its parameters or result (it appears only in :where or inside projections)")));
    }
  }
}

/// Fast-path gate: true only when the program contains Wave-T15 traits, `:where`, `:type`, or `record`/`!record`.
// local
[[nodiscard]] bool xae_t15_forms_need_p(auto forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else if (xae_t15_form_uses_p(al_head(forms))) {
    return true;
  } else {
    return xae_t15_forms_need_p(al_tail(forms));
  }
}

/// Bounded recursive scan for any Wave-T15 construct in one top-level form.
// local
[[nodiscard]] bool xae_t15_form_uses_p(auto x) {
  if (al_is_sym(x)) {
    const auto low = al_string_downcase(al_str(x));
    return (al_equal(low, "record") ||
      al_equal(low, "!record") ||
      al_equal(low, ":where") ||
      al_equal(low, ":type"));
  } else if (al_is_pair(x)) {
    const auto h = al_if((al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return ""; });
    if (al_equal(h, "trait") &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_head(al_tail(x))) &&
      (xae_proper_list_len_loop(al_head(al_tail(x)), int64_t{0}) >= int64_t{3})) {
      return true;
    } else if (al_equal(h, "quote") || al_equal(h, "quasiquote")) {
      return false;
    } else {
      return (xae_t15_form_uses_p(al_head(x)) || xae_t15_form_uses_p(al_tail(x)));
    }
  } else {
    return false;
  }
}

/// Runs the Wave-T15 static record audit and return-only trait call resolution / stamping pass.
/// Programs using no Wave-T15 features bypass this pass immediately with zero overhead.
[[nodiscard]] AlVal xae_t15_static_and_rewrite(auto forms, auto smap) {
  if (!xae_t15_forms_need_p(forms)) {
    return forms;
  } else {
    const auto ctx = xae_t15_collect_prog_ctx(forms, smap);
    [[maybe_unused]] const auto _ra = xae_t15_rec_audit_forms(forms, ctx);
    const auto rw = xae_t15_stamp_forms(forms, ctx, nullptr);
    return rw;
  }
}

/// Indexes traits, impls, associated-type bindings, and function signatures for the Wave-T15 static pass.
// local
[[nodiscard]] AlVal xae_t15_collect_prog_ctx(auto forms, auto smap) {
  return xae_t15_collect_loop(forms, smap, AlMap{}, AlMap{}, AlMap{}, AlMap{});
}

/// Spine walk collecting top-level traits, impls, and typed function signatures into `#(smap traits impls methods fsigs)`.
// local
[[nodiscard]] AlVal xae_t15_collect_loop(auto forms, auto smap, auto traits, auto impls, auto methods, auto fsigs) {
  if (!al_is_pair(forms)) {
    return std::vector<AlVal>{smap, traits, impls, methods, fsigs};
  } else {
    const auto f = al_head(forms);
    const auto h = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    if (al_equal(h, "trait") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f))))) {
      const auto tnm = al_string_downcase(al_str(al_head(al_head(al_tail(f)))));
      const auto tps = xae_t18b_strip_eff_syms(al_tail(al_head(al_tail(f))));
      const auto body = al_tail(al_tail(f));
      const auto has_sup = al_and(
        al_is_pair(body),
        [&]() -> AlVal {
          return al_and(xae_super_kw_p(al_head(body)), [&]() -> AlVal { return al_is_pair(al_tail(body)); });
        }
      );
      const auto sup_es = al_if(al_truthy(has_sup), [&]() { return xae_super_spec_entries(al_head(al_tail(body))); }, [&]() { return nullptr; });
      const auto items = al_if(al_truthy(has_sup), [&]() { return al_tail(al_tail(body)); }, [&]() { return body; });
      const auto amap = xae_t15_scan_trait_assocs(items, AlMap{});
      const auto ms = xae_t15_scan_trait_ms(items, tnm, tps, amap, nullptr);
      const auto dflts = xae_t15_scan_trait_dflts(items, nullptr);
      const auto mm2 = xae_t15_reg_method_sigs(ms, tnm, methods);
      return xae_t15_collect_loop(
        al_tail(forms),
        smap,
        al_put(traits, tnm, std::vector<AlVal>{tnm, tps, ms, sup_es, dflts}),
        impls,
        mm2,
        fsigs
      );
    } else if (al_equal(h, "impl") && al_is_pair(al_tail(f))) {
      const auto ni = xae_t15_scan_impl_rec(xae_t15r_chk_rec_targets(al_tail(f), smap), smap, impls);
      return xae_t15_collect_loop(al_tail(forms), smap, traits, ni, methods, fsigs);
    } else if ((al_equal(h, "struct") || al_equal(h, "defstruct")) && al_is_pair(al_tail(f))) {
      return xae_t15_collect_loop(
        al_tail(forms),
        xae_t15r_reg_struct(f, xae_t18b_reg_struct_ctor(f, smap)),
        traits,
        impls,
        methods,
        fsigs
      );
    } else if (al_equal(h, "data") && al_is_pair(al_tail(f))) {
      return xae_t15_collect_loop(
        al_tail(forms),
        xae_t15_reg_data_form(f, smap),
        traits,
        impls,
        methods,
        fsigs
      );
    } else if (al_truthy(xae_impl_def_head_p(al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; }))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
      const auto fnm = al_string_downcase(al_str(al_at_c<0>(hinfo)));
      const auto ptys = xae_t15_param_tys(al_nth(int64_t{2}, f), nullptr);
      const auto after = al_tail(al_tail(al_tail(f)));
      const auto rty = al_if(al_truthy(xae_return_arrow_p(after)), [&]() { return al_head(al_tail(after)); }, [&]() { return nullptr; });
      return xae_t15_collect_loop(
        al_tail(forms),
        smap,
        traits,
        impls,
        methods,
        al_put(fsigs, fnm, std::vector<AlVal>{
          fnm,
          al_at_c<1>(hinfo),
          ptys,
          rty,
          al_vec_get_or(hinfo, int64_t{6}, nullptr),
          f,
          al_at_c<5>(hinfo),
        })
      );
    } else {
      return xae_t15_collect_loop(al_tail(forms), smap, traits, impls, methods, fsigs);
    }
  }
}

/// Collects lowercase associated-type names declared by `(:type Name ...)` in a raw trait body.
// local
[[nodiscard]] AlVal xae_t15_scan_trait_assocs(auto items, auto acc) {
  if (!al_is_pair(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    return xae_t15_scan_trait_assocs(
      al_tail(items),
      [&]() -> AlVal {
        if (xae_t15_assoc_form_p(it) &&
          al_is_pair(al_tail(it)) &&
          al_is_sym(al_head(al_tail(it))) &&
          (!al_is_null(al_head(al_tail(it))))) {
          return al_put(acc, al_string_downcase(al_str(al_head(al_tail(it)))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Lowercases a list of symbols into strings.
// local
[[nodiscard]] AlVal xae_t15_syms_low(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_syms_low(
      al_tail(xs),
      al_if((al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))), [&]() { return al_cons(al_string_downcase(al_str(al_head(xs))), acc); }, [&]() { return acc; })
    );
  }
}

/// Extracts lightweight `#(mname ptys ret)` method descriptors from raw trait body items, expanding bare assocs.
// local
[[nodiscard]] AlVal xae_t15_scan_trait_ms(auto items, std::string tnm, auto tps, auto amap, auto acc) {
  if (!al_is_pair(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    if (xae_t15_assoc_form_p(it)) {
      return xae_t15_scan_trait_ms(al_tail(items), tnm, tps, amap, acc);
    } else if (al_is_pair(it) &&
      al_truthy(xae_impl_def_head_p(al_head(it))) &&
      al_is_pair(al_tail(it)) &&
      al_is_pair(al_tail(al_tail(it)))) {
      const auto mlow = al_string_downcase(al_str(al_head(al_tail(it))));
      const auto ptys = xae_t15_expand_bare_assoc_list(
        xae_t15_param_tys(al_nth(int64_t{2}, it), nullptr),
        amap,
        tps,
        nullptr
      );
      const auto after = al_tail(al_tail(al_tail(it)));
      const auto rty = al_if(al_truthy(xae_return_arrow_p(after)), [&]() { return xae_t15_expand_bare_assoc(al_head(al_tail(after)), amap, tps); }, [&]() { return nullptr; });
      return xae_t15_scan_trait_ms(
        al_tail(items),
        tnm,
        tps,
        amap,
        al_cons(std::vector<AlVal>{mlow, ptys, rty}, acc)
      );
    } else if (al_is_pair(it) &&
      al_is_sym(al_head(it)) &&
      (!al_is_null(al_head(it))) &&
      al_is_pair(al_tail(it))) {
      const auto mlow = al_string_downcase(al_str(al_head(it)));
      const auto ptys = xae_t15_expand_bare_assoc_list(
        xae_t15_param_tys(al_head(al_tail(it)), nullptr),
        amap,
        tps,
        nullptr
      );
      const auto after = al_tail(al_tail(it));
      const auto rty = al_if(al_truthy(xae_return_arrow_p(after)), [&]() { return xae_t15_expand_bare_assoc(al_head(al_tail(after)), amap, tps); }, [&]() { return nullptr; });
      return xae_t15_scan_trait_ms(
        al_tail(items),
        tnm,
        tps,
        amap,
        al_cons(std::vector<AlVal>{mlow, ptys, rty}, acc)
      );
    } else {
      return xae_t15_scan_trait_ms(al_tail(items), tnm, tps, amap, acc);
    }
  }
}

/// Collects raw default `(def ...)` method forms from a trait's body items for impl-time stamping.
// local
[[nodiscard]] AlVal xae_t15_scan_trait_dflts(auto items, auto acc) {
  if (!al_is_pair(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    return xae_t15_scan_trait_dflts(
      al_tail(items),
      al_if((al_is_pair(it) && al_truthy(xae_impl_def_head_p(al_head(it)))), [&]() { return al_cons(it, acc); }, [&]() { return acc; })
    );
  }
}

/// Registers each method descriptor under its lowercase method name in `methods`.
// local
[[nodiscard]] AlVal xae_t15_reg_method_sigs(auto ms, std::string tnm, auto methods) {
  if (!al_is_pair(ms)) {
    return methods;
  } else {
    const auto m = al_head(ms);
    return xae_t15_reg_method_sigs(
      al_tail(ms),
      tnm,
      al_put(methods, al_at_c<0>(m), std::vector<AlVal>{tnm, al_at_c<0>(m), al_at_c<1>(m), al_at_c<2>(m)})
    );
  }
}

/// Indexes one raw `(impl ...)` form into `impls` under its lowercase trait name, recording its exact impl tyvar set.
// local
[[nodiscard]] AlVal xae_t15_scan_impl_rec(auto args, [[maybe_unused]] auto smap, auto impls) {
  const auto isp = xae_t15_impl_par_form_p(args);
  const auto hdr = al_if(al_truthy(isp), [&]() { return al_head(al_tail(args)); }, [&]() { return al_head(args); });
  const auto items = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(args)); }, [&]() { return al_tail(args); });
  const auto itpset = al_if(al_truthy(isp), [&]() { return xae_mod_cs_tp_set(al_head(args), AlMap{}); }, [&]() { return AlMap{}; });
  if (!(al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr))))) {
    return impls;
  } else {
    const auto tnm = al_string_downcase(al_str(al_head(hdr)));
    const auto targs = xae_t18b_strip_eff_args(al_tail(hdr));
    const auto abinds = xae_t15_scan_assoc_binds(items, AlMap{});
    const auto key = xae_t15_raw_impl_key(targs, itpset, nullptr);
    const auto old = al_map_get_or(impls, tnm, nullptr);
    return al_put(impls, tnm, al_cons(std::vector<AlVal>{key, targs, isp, abinds, itpset}, old));
  }
}

/// Computes the canonical key string for a scanned impl target tuple (matching `xae-t15-eval-impl` exactly).
// local
[[nodiscard]] std::string xae_t15_raw_impl_key(auto targs, auto itpset, auto acc) {
  if (al_is_null(acc) &&
    al_is_pair(targs) &&
    al_is_null(al_tail(targs)) &&
    al_is_pair(al_head(targs)) &&
    al_is_sym(al_head(al_head(targs)))) {
    return al_string_downcase(al_str(al_head(al_head(targs))));
  } else if (!al_is_pair(targs)) {
    return xae_t15_tuple_key(al_reverse(acc));
  } else {
    const auto a = al_head(targs);
    return xae_t15_raw_impl_key(
      al_tail(targs),
      itpset,
      al_cons([&]() -> AlVal {
        if (al_is_pair(a) && al_is_sym(al_head(a))) {
          return al_cat("(", al_string_downcase(al_str(al_head(a))), ")");
        } else if (al_is_sym(a) && (!al_is_null(a))) {
          const auto low = al_string_downcase(al_str(a));
          if (al_has(itpset, low)) {
            return "_";
          } else {
            return low;
          }
        } else {
          return "_";
        }
      }(), acc)
    );
  }
}

/// Extracts `(:type Name T)` bindings from raw impl items into a lowercase map.
// local
[[nodiscard]] AlVal xae_t15_scan_assoc_binds(auto items, auto acc) {
  if (!al_is_pair(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    if (xae_t15_assoc_form_p(it) &&
      (xae_proper_list_len_loop(it, int64_t{0}) == int64_t{3}) &&
      al_is_sym(al_head(al_tail(it)))) {
      return xae_t15_scan_assoc_binds(
        al_tail(items),
        al_put(acc, al_string_downcase(al_str(al_head(al_tail(it)))), al_nth(int64_t{2}, it))
      );
    } else {
      return xae_t15_scan_assoc_binds(al_tail(items), acc);
    }
  }
}

/// Audits top-level forms for Feature B structural record typing rules (R-list and Section 4.8 diagnostics).
// local
[[nodiscard]] bool xae_t15_rec_audit_forms(auto forms, auto ctx) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    (void)(xae_t15_rec_audit_top(al_head(forms), ctx));
    return xae_t15_rec_audit_forms(al_tail(forms), ctx);
  }
}

/// Audits one top-level form under an empty local type environment.
// local
[[nodiscard]] bool xae_t15_rec_audit_top(auto f, auto ctx) {
  if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
    (void)(xae_t15_rec_expr_ty(f, AlMap{}, nullptr, ctx));
    return true;
  } else {
    const auto h = al_string_downcase(al_str(al_head(f)));
    if (al_equal(h, "type") ||
      al_equal(h, "struct") ||
      al_equal(h, "defstruct") ||
      al_equal(h, "data") ||
      al_equal(h, "trait")) {
      return true;
    } else if (al_equal(h, "impl")) {
      const auto isp = xae_t15_impl_par_form_p(al_tail(f));
      const auto items = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); });
      return xae_t15_rec_audit_impl_items(
        items,
        xae_t15r_ctx_ivs(
          ctx,
          al_if(al_truthy(isp), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; })
        )
      );
    } else if (al_truthy(xae_impl_def_head_p(al_head(f)))) {
      return xae_t15_rec_audit_def(f, ctx);
    } else {
      (void)(xae_t15_rec_expr_ty(f, AlMap{}, nullptr, ctx));
      return true;
    }
  }
}

/// Audits method bodies inside an `impl` form.
// local
[[nodiscard]] bool xae_t15_rec_audit_impl_items(auto items, auto ctx) {
  if (!al_is_pair(items)) {
    return true;
  } else {
    if (al_is_pair(al_head(items)) && al_truthy(xae_impl_def_head_p(al_head(al_head(items))))) {
      (void)(xae_t15_rec_audit_def(al_head(items), ctx));
    } else {
      (void)(true);
    }
    return xae_t15_rec_audit_impl_items(al_tail(items), ctx);
  }
}

/// Converts a surface type expression into a lightweight static record/map/scalar descriptor.
/// Records become `#(rec closed fields-map rowvar rigidp)`; maps become `#(map k v)`; unknown/any is `'any`.
// local
[[nodiscard]] AlVal xae_t15_static_ty(auto texpr, auto smap, auto tpset) {
  if (al_is_null(texpr)) {
    return al_sym("any");
  } else {
    const auto et = xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{});
    if (xae_t15_record_form_p(et)) {
      const auto r = xae_t15_parse_record(et);
      const auto fmap = xae_t15_fields_to_map(al_at_c<1>(r), smap, tpset, AlMap{});
      return std::vector<AlVal>{al_sym("rec"), al_at_c<0>(r), fmap, al_at_c<2>(r), true};
    } else if (al_is_pair(et) && al_is_sym(al_head(et)) && (!al_is_null(al_head(et)))) {
      const auto hs = xae_unbang_type_str(al_head(et));
      if (al_truthy(xae_t12_refine_p(et, smap, tpset))) {
        return xae_t15_static_ty(al_head(et), smap, tpset);
      } else if (al_equal(hs, "map") && (xae_proper_list_len_loop(al_tail(et), int64_t{0}) == int64_t{2})) {
        return std::vector<AlVal>{
          al_sym("map"),
          xae_t15_static_ty(al_head(al_tail(et)), smap, tpset),
          xae_t15_static_ty(al_nth(int64_t{2}, et), smap, tpset),
        };
      } else if (al_equal(hs, "list") || al_equal(hs, "vec") || al_equal(hs, "pvec")) {
        return std::vector<AlVal>{
          al_sym("cont"),
          hs,
          al_if(al_is_pair(al_tail(et)), [&]() { return xae_t15_static_ty(al_head(al_tail(et)), smap, tpset); }, [&]() { return al_sym("any"); }),
        };
      } else if (al_equal(hs, "?")) {
        return std::vector<AlVal>{
          al_sym("opt"),
          al_if(al_is_pair(al_tail(et)), [&]() { return xae_t15_static_ty(al_head(al_tail(et)), smap, tpset); }, [&]() { return al_sym("any"); }),
        };
      } else if (al_equal(hs, "fn") || al_equal(hs, "function")) {
        return std::vector<AlVal>{
          al_sym("fn"),
          ((xae_proper_list_len_loop(al_tail(et), int64_t{0}) == int64_t{3}) &&
            (!(al_is_null(al_nth(int64_t{3}, et))))),
        };
      } else {
        return al_sym("any");
      }
    } else if (al_is_sym(et)) {
      const auto s = al_string_downcase(al_str(et));
      if (al_equal(s, "map")) {
        return al_sym("bare-map");
      } else if (al_equal(s, "any")) {
        return al_sym("any");
      } else if (al_equal(s, "i64") ||
        al_equal(s, "int") ||
        al_equal(s, "f64") ||
        al_equal(s, "num") ||
        al_equal(s, "str") ||
        al_equal(s, "bool") ||
        al_equal(s, "sym")) {
        return s;
      } else {
        return al_sym("any");
      }
    } else {
      return al_sym("any");
    }
  }
}

/// Builds a key -> `#(optp fty)` map from parsed record field records.
// local
[[nodiscard]] AlVal xae_t15_fields_to_map(auto fields, auto smap, auto tpset, auto acc) {
  if (al_is_null(fields)) {
    return acc;
  } else {
    const auto f = al_head(fields);
    return xae_t15_fields_to_map(
      al_tail(fields),
      smap,
      tpset,
      al_put(acc, al_at_c<0>(f), std::vector<AlVal>{al_at_c<1>(f), xae_t15_static_ty(al_at_c<2>(f), smap, tpset)})
    );
  }
}

/// True when `st` is a static record type `#(rec ...)`.
// local
[[nodiscard]] bool xae_t15_rec_ty_p(auto st) {
  return (al_is_vec(st) && (al_len(st) >= int64_t{5}) && al_eq(al_at_c<0>(st), al_sym("rec")));
}

/// True when `st` (or any field of `st`) carries a definite function effect claim (`!pure`, `!io`, ...).
// local
[[nodiscard]] bool xae_t15_ty_has_eff_claim_p(auto st) {
  if (al_is_vec(st) && al_eq(al_at_c<0>(st), al_sym("fn"))) {
    return al_truthy(al_at_c<1>(st));
  } else if (xae_t15_rec_ty_p(st)) {
    return xae_t15_rec_fields_have_eff_p(al_map_keys(al_at_c<2>(st)), al_at_c<2>(st));
  } else {
    return false;
  }
}

/// Checks whether any field in a record's field map has an effect claim.
// local
[[nodiscard]] bool xae_t15_rec_fields_have_eff_p(auto ks, auto fmap) {
  if (al_is_null(ks)) {
    return false;
  } else if (xae_t15_ty_has_eff_claim_p(al_at_c<1>(al_get(fmap, al_head(ks))))) {
    return true;
  } else {
    return xae_t15_rec_fields_have_eff_p(al_tail(ks), fmap);
  }
}

/// True when `st` is a container `(list ...)` / `(vec ...)` / `(pvec ...)` / `(map K V)` containing a record type.
// local
[[nodiscard]] bool xae_t15_nested_rec_cont_p(auto st) {
  if (al_is_vec(st) && al_eq(al_at_c<0>(st), al_sym("cont"))) {
    return (xae_t15_rec_ty_p(al_at_c<2>(st)) || xae_t15_nested_rec_cont_p(al_at_c<2>(st)));
  } else if (al_is_vec(st) && al_eq(al_at_c<0>(st), al_sym("map"))) {
    return (xae_t15_rec_ty_p(al_at_c<2>(st)) || xae_t15_nested_rec_cont_p(al_at_c<2>(st)));
  } else {
    return false;
  }
}

/// Formats declared keys of a record field map as `:a, :b, :c`.
// local
[[nodiscard]] std::string xae_t15_declared_keys_str(auto fmap) {
  return al_string_join(al_map_keys(fmap), ", ");
}

/// Checks whether static type `act` flows into expected type `exp` (`ctx-kind` is `'let`, `'setq`, or `'boundary`).
// local
[[nodiscard]] bool xae_t15_chk_flow(auto act, auto exp_, AlSym ctx_kind) {
  if (al_is_null(exp_) || al_eq(exp_, al_sym("any"))) {
    return true;
  } else if (xae_t15_nested_rec_cont_p(exp_)) {
    if (al_eq(act, al_sym("any")) || al_eq(act, al_sym("bare-map"))) {
      return al_truthy(xae_raise("Type error: cannot cast an untyped value into a container holding a record"));
    } else {
      return true;
    }
  } else if (xae_t15_rec_ty_p(exp_)) {
    if (xae_t15_rec_ty_p(act)) {
      return xae_t15_chk_rec_sub(act, exp_);
    } else if (al_is_vec(act) && al_eq(al_at_c<0>(act), al_sym("map"))) {
      return al_truthy(xae_raise("Type error: (map ...) does not prove the keys of (record ...)"));
    } else if (al_eq(act, al_sym("any")) || al_eq(act, al_sym("bare-map"))) {
      if (al_eq(ctx_kind, al_sym("let")) ||
        al_eq(ctx_kind, al_sym("setq")) ||
        al_eq(ctx_kind, al_sym("bind"))) {
        return al_truthy(xae_raise(al_cat("Type error: cannot cast an untyped value into (record ...) at a ", xae_t15r_binder_word(ctx_kind), "; pass it through a typed function parameter")));
      } else if (!al_is_null(al_at_c<3>(exp_))) {
        return al_truthy(xae_raise("Type error: cannot cast an untyped value into a record with a named row variable"));
      } else if (xae_t15_ty_has_eff_claim_p(exp_)) {
        return al_truthy(xae_raise("Type error: cannot cast an untyped value into (record ...), whose fields make an effect claim"));
      } else {
        return true;
      }
    } else {
      return al_truthy(xae_raise("Type error: expected (record ...)"));
    }
  } else if (al_is_str(act) && al_is_str(exp_)) {
    if (al_equal(act, exp_) ||
      (al_equal(act, "i64") && (al_equal(exp_, "int") || al_equal(exp_, "num"))) ||
      (al_equal(act, "int") && al_equal(exp_, "num")) ||
      (al_equal(act, "f64") && al_equal(exp_, "num"))) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Type error: expected ", exp_, ", got ", act)));
    }
  } else {
    return true;
  }
}

/// Checks record subtyping `act <: exp` per Section 4.3 (closed/open, required/optional, field covariance), raising
/// the first failure in the compiler's order (`xa-gtrec-why-rr`): optional-for-required, missing or open-ambiguous keys,
/// extra keys of a closed expectation, an open actual into a closed expectation, then field types.
// local
[[nodiscard]] bool xae_t15_chk_rec_sub(auto act, auto exp_) {
  const auto a_cl = al_at_c<1>(act);
  const auto a_fm = al_at_c<2>(act);
  const auto e_cl = al_at_c<1>(exp_);
  const auto e_fm = al_at_c<2>(exp_);
  (void)(xae_t15r_chk_optreq(al_map_keys(e_fm), a_fm, e_fm));
  (void)(xae_t15r_chk_missing(al_map_keys(e_fm), a_cl, a_fm, e_fm));
  if (al_truthy(e_cl)) {
    (void)(xae_t15_chk_rec_no_extra(al_map_keys(a_fm), e_fm));
  } else {
    (void)(true);
  }
  if (al_truthy(e_cl) && (!al_truthy(a_cl))) {
    (void)(xae_raise("Type error: open record does not fit a closed record"));
  } else {
    (void)(true);
  }
  return xae_t15_chk_rec_exp_keys(al_map_keys(e_fm), a_cl, a_fm, e_fm);
}

/// Checks every expected key against actual record `a-fm` (requiredness, optional absent-on-open, field types).
// local
[[nodiscard]] bool xae_t15_chk_rec_exp_keys(auto ks, auto a_cl, auto a_fm, auto e_fm) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto k = al_head(ks);
    const auto ef = al_get(e_fm, k);
    const auto e_opt = al_at_c<0>(ef);
    const auto e_ty = al_at_c<1>(ef);
    const auto af = al_get(a_fm, k);
    if (al_is_null(af)) {
      if (!al_truthy(e_opt)) {
        return al_truthy(xae_raise(al_cat("Type error: record is missing required key ", k)));
      } else if (!al_truthy(a_cl)) {
        return al_truthy(xae_raise(al_cat("Type error: open record may hold key ", k, " at another type")));
      } else {
        return xae_t15_chk_rec_exp_keys(al_tail(ks), a_cl, a_fm, e_fm);
      }
    } else if (al_truthy(al_at_c<0>(af)) && (!al_truthy(e_opt))) {
      return al_truthy(xae_raise(al_cat("Type error: optional record key ", k, " cannot satisfy required key ", k)));
    } else {
      {
        const auto aty = al_at_c<1>(af);
        if (al_is_str(aty) &&
          al_is_str(e_ty) &&
          (!(al_equal(aty, e_ty) ||
            (al_equal(aty, "i64") && (al_equal(e_ty, "int") || al_equal(e_ty, "num"))) ||
            (al_equal(aty, "int") && al_equal(e_ty, "num")) ||
            (al_equal(aty, "f64") && al_equal(e_ty, "num"))))) {
          (void)(xae_raise(al_cat("Type error: record key ", k, " expects ", e_ty, ", got ", aty)));
        } else {
          (void)(xae_t15_chk_flow(aty, e_ty, al_sym("boundary")));
        }
      }
      return xae_t15_chk_rec_exp_keys(al_tail(ks), a_cl, a_fm, e_fm);
    }
  }
}

/// Rejects any extra key present in `a-fm` that is not declared in closed expected record `e-fm`.
// local
[[nodiscard]] bool xae_t15_chk_rec_no_extra(auto ks, auto e_fm) {
  if (al_is_null(ks)) {
    return true;
  } else if (!(al_has(e_fm, al_head(ks)))) {
    return al_truthy(xae_raise(al_cat("Type error: closed record does not accept key ", al_head(ks))));
  } else {
    return xae_t15_chk_rec_no_extra(al_tail(ks), e_fm);
  }
}

/// Extracts a lowercase keyword string from a quoted literal key `':kw`, or nil if not a literal keyword.
// local
[[nodiscard]] AlVal xae_t15_lit_kw(auto e) {
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "quote") &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_tail(al_tail(e))) &&
    al_is_sym(al_head(al_tail(e))) &&
    (!al_is_null(al_head(al_tail(e))))) {
    const auto ks = al_string_downcase(al_str(al_head(al_tail(e))));
    if (xae_t15_kw_sym_p(ks)) {
      return ks;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Infers a closed literal-mode record type for `(map ':k1 v1 ... ':kn vn)` when all keys are distinct quoted keywords.
// local
[[nodiscard]] AlVal xae_t15_infer_map_lit(auto args, auto env, auto want, auto ctx) {
  if (!al_is_pair(args)) {
    return al_sym("bare-map");
  } else {
    return xae_t15_infer_map_lit_loop(
      args,
      env,
      al_if(xae_t15_rec_ty_p(want), [&]() { return al_at_c<2>(want); }, [&]() { return nullptr; }),
      ctx,
      AlMap{}
    );
  }
}

/// Walks key/value pairs of a `map` literal, building a literal-mode record field map or falling back to `'bare-map`.
// local
[[nodiscard]] AlVal xae_t15_infer_map_lit_loop(auto args, auto env, auto wfmap, auto ctx, auto acc) {
  if (al_is_null(args)) {
    return std::vector<AlVal>{al_sym("rec"), true, acc, nullptr, nullptr};
  } else if (!al_is_pair(al_tail(args))) {
    return al_sym("bare-map");
  } else {
    const auto k = xae_t15_lit_kw(al_head(args));
    if (al_is_null(k) || al_has(acc, k)) {
      return al_sym("bare-map");
    } else {
      const auto fwant = al_if(((!al_is_null(wfmap)) && al_has(wfmap, k)), [&]() { return al_at_c<1>(al_get(wfmap, k)); }, [&]() { return nullptr; });
      const auto vty = xae_t15_rec_expr_ty(al_head(al_tail(args)), env, fwant, ctx);
      return xae_t15_infer_map_lit_loop(
        al_tail(al_tail(args)),
        env,
        wfmap,
        ctx,
        al_put(acc, k, std::vector<AlVal>{nullptr, vty})
      );
    }
  }
}

/// Audits one `def` form's body with its declared parameter types and expected return type.
// local
[[nodiscard]] bool xae_t15_rec_audit_def(auto f, auto ctx) {
  const auto smap = al_at_c<0>(ctx);
  const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
  const auto tpset = xae_t15r_def_tpset(al_at_c<2>(hinfo), ctx);
  const auto ps = al_nth(int64_t{2}, f);
  const auto env0 = xae_t15_bind_rec_params(ps, smap, tpset, AlMap{});
  const auto after = al_tail(al_tail(al_tail(f)));
  const auto has_ret = xae_return_arrow_p(after);
  const auto want = al_if(al_truthy(has_ret), [&]() { return xae_t15_static_ty(al_head(al_tail(after)), smap, tpset); }, [&]() { return nullptr; });
  const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
  const auto rem = [&]() -> AlVal {
    if (al_is_pair(after1) &&
      al_is_pair(al_tail(after1)) &&
      al_truthy(xae_trait_cap_form_p(al_head(after1)))) {
      return al_tail(after1);
    } else {
      return after1;
    }
  }();
  const auto cinfo = xae_split_contracts_loop(rem, nullptr, nullptr, nullptr);
  const auto body = al_at_c<3>(cinfo);
  {
    const auto bty = xae_t15_rec_seq_ty(body, env0, want, ctx);
    if (xae_t15_rec_ty_p(want) && xae_t15_rec_ty_p(bty)) {
      (void)(xae_t15_chk_flow(bty, want, al_sym("boundary")));
    } else {
      (void)(xae_t15r_chk_rigid_ret(want, body, env0, tpset, ctx));
    }
  }
  return true;
}

/// Records `vn -> rty` (or deletes `vn` when `rty` is nil) in the shadow-safe raw-type map stored inside `env`.
// local
[[nodiscard]] AlVal xae_t15_env_put_raw(auto env, std::string vn, auto rty) {
  const auto re = al_map_get_or(env, al_sym("__raw_env"), AlMap{});
  return al_put(env, al_sym("__raw_env"), al_if(al_is_null(rty), [&]() { return al_del(re, vn); }, [&]() { return al_put(re, vn, rty); }));
}

/// Binds parameter static types and declared raw surface types from `((x T) ...)` into `env`.
// local
[[nodiscard]] AlVal xae_t15_bind_rec_params(auto ps, auto smap, auto tpset, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p))) {
      const auto vn = al_string_downcase(al_str(al_head(p)));
      return xae_t15_bind_rec_params(
        al_tail(ps),
        smap,
        tpset,
        xae_t15_env_put_raw(
          al_put(env, vn, xae_t15_static_ty(al_head(al_tail(p)), smap, tpset)),
          vn,
          al_head(al_tail(p))
        )
      );
    } else {
      return xae_t15_bind_rec_params(
        al_tail(ps),
        smap,
        tpset,
        [&]() -> AlVal {
          if (al_is_sym(p) && (!al_is_null(p))) {
            const auto vn = al_string_downcase(al_str(p));
            return xae_t15_env_put_raw(al_put(env, vn, al_sym("any")), vn, nullptr);
          } else {
            return env;
          }
        }()
      );
    }
  }
}

/// Audits a sequence of expressions, threading expected type `want` only to the final expression.
// local
[[nodiscard]] AlVal xae_t15_rec_seq_ty(auto es, auto env, auto want, auto ctx) {
  if (!al_is_pair(es)) {
    return al_sym("any");
  } else if (al_is_null(al_tail(es))) {
    return xae_t15_rec_expr_ty(al_head(es), env, want, ctx);
  } else {
    (void)(xae_t15_rec_expr_ty(al_head(es), env, nullptr, ctx));
    return xae_t15_rec_seq_ty(al_tail(es), env, want, ctx);
  }
}

/// Detects `(has r ':k)` / `(map-has r ':k)` on a local record binder `r`, returning `(r-name . key-str)` or nil.
// local
[[nodiscard]] AlVal xae_t15_has_cond_pair(auto c, auto env) {
  if (al_is_pair(c) &&
    (xae_proper_list_len_loop(c, int64_t{0}) == int64_t{3}) &&
    al_is_sym(al_head(c)) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(c)));
      return (al_equal(h, "has") || al_equal(h, "map-has"));
    }()) &&
    al_is_sym(al_head(al_tail(c))) &&
    (!al_is_null(al_head(al_tail(c))))) {
    const auto rn = al_string_downcase(al_str(al_head(al_tail(c))));
    const auto rt = al_map_get_or(env, rn, al_sym("any"));
    const auto ks = xae_t15_lit_kw(al_nth(int64_t{2}, c));
    if (xae_t15_rec_ty_p(rt) && (!al_is_null(ks)) && al_has(al_at_c<2>(rt), ks)) {
      return al_cons(rn, ks);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Narrows optional key `ks` on local record binder `rn` to required inside the true branch of `(if (has r ':k) ...)`.
// local
[[nodiscard]] AlVal xae_t15_narrow_has_env(auto pair, auto env) {
  if (al_is_null(pair)) {
    return env;
  } else {
    const auto rn = al_head(pair);
    const auto ks = al_tail(pair);
    const auto rt = al_get(env, rn);
    const auto fmap = al_at_c<2>(rt);
    const auto fld = al_get(fmap, ks);
    return al_put(env, rn, std::vector<AlVal>{
      al_sym("rec"),
      al_at_c<1>(rt),
      al_put(fmap, ks, std::vector<AlVal>{nullptr, al_at_c<1>(fld)}),
      al_at_c<3>(rt),
      al_at_c<4>(rt),
    });
  }
}

/// Audits one expression for structural record rules, returning its lightweight static type.
// local
[[nodiscard]] AlVal xae_t15_rec_expr_ty(auto e, auto env, auto want, auto ctx) {
  if (al_is_null(e)) {
    return "bool";
  } else if (al_eq(e, true)) {
    return "bool";
  } else if (al_is_str(e)) {
    return "str";
  } else if (al_is_f64(e)) {
    return "f64";
  } else if (al_is_int(e)) {
    if (al_truthy(xae_fix61p(e))) {
      return "i64";
    } else {
      return "int";
    }
  } else if (al_is_sym(e)) {
    return al_map_get_or(env, al_string_downcase(al_str(e)), al_sym("any"));
  } else if (!(al_is_pair(e) &&
    al_truthy(xae_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))))) {
    return al_sym("any");
  } else {
    const auto h = al_string_downcase(al_str(al_head(e)));
    const auto args = al_tail(e);
    if (al_equal(h, "quote")) {
      return "sym";
    } else if (al_equal(h, "pack-dyn")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        (void)(xae_t15_rec_expr_ty(al_head(al_tail(args)), env, nullptr, ctx));
      } else {
        (void)(al_sym("any"));
      }
      return al_sym("any");
    } else if (al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit")) {
      return al_sym("any");
    } else if (al_equal(h, "map")) {
      const auto lt = xae_t15_infer_map_lit(args, env, want, ctx);
      if (xae_t15_rec_ty_p(want) && xae_t15_rec_ty_p(lt)) {
        (void)(xae_t15_chk_flow(lt, want, al_sym("boundary")));
        return lt;
      } else {
        return lt;
      }
    } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
      if (al_is_pair(args)) {
        const auto env2 = xae_t15_rec_let_bnds(al_head(args), env, env, al_equal(h, "let*"), ctx);
        return xae_t15_rec_seq_ty(al_tail(args), env2, want, ctx);
      } else {
        return al_sym("any");
      }
    } else if (al_equal(h, "bind") || al_equal(h, "mv-let")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto vs = al_head(args);
        const auto prod = al_head(al_tail(args));
        const auto ptys = xae_t15_rec_mv_prod_tys(prod, env, ctx);
        const auto env2 = xae_t15_rec_bind_vars(vs, ptys, env, ctx);
        return xae_t15_rec_seq_ty(al_tail(al_tail(args)), env2, want, ctx);
      } else {
        return al_sym("any");
      }
    } else if (al_equal(h, "setq")) {
      if (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2}) {
        const auto vn = al_if(al_is_sym(al_head(args)), [&]() { return al_string_downcase(al_str(al_head(args))); }, [&]() { return ""; });
        const auto vt = al_map_get_or(env, vn, al_sym("any"));
        const auto rt = xae_t15_rec_expr_ty(al_head(al_tail(args)), env, vt, ctx);
        if (xae_t15_rec_ty_p(vt)) {
          (void)(xae_t15_chk_flow(rt, vt, al_sym("setq")));
        } else {
          (void)(true);
        }
        return rt;
      } else {
        return al_sym("any");
      }
    } else if (al_equal(h, "if")) {
      if (xae_proper_list_len_loop(args, int64_t{0}) >= int64_t{2}) {
        [[maybe_unused]] const auto _c = xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx);
        const auto hp = xae_t15_has_cond_pair(al_head(args), env);
        const auto t_ty = xae_t15_rec_expr_ty(al_head(al_tail(args)), xae_t15_narrow_has_env(hp, env), want, ctx);
        const auto e_ty = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return xae_t15_rec_expr_ty(al_nth(int64_t{2}, args), env, want, ctx); }, [&]() { return "bool"; });
        if (al_equal(t_ty, e_ty)) {
          return t_ty;
        } else {
          return al_sym("any");
        }
      } else {
        return al_sym("any");
      }
    } else if (al_equal(h, "progn")) {
      return xae_t15_rec_seq_ty(args, env, want, ctx);
    } else if (al_equal(h, "get") || al_equal(h, "map-get")) {
      return xae_t15_rec_op_get(args, env, ctx);
    } else if (al_equal(h, "get-or") || al_equal(h, "map-get-or")) {
      return xae_t15_rec_op_get_or(args, env, ctx);
    } else if (al_equal(h, "put") || al_equal(h, "map-put")) {
      return xae_t15_rec_op_put(args, env, ctx);
    } else if (al_equal(h, "del") || al_equal(h, "map-del")) {
      return xae_t15_rec_op_del(args, env, ctx);
    } else if (al_equal(h, "map-merge")) {
      return xae_t15_rec_op_merge(args, env, ctx);
    } else if (al_equal(h, "has") || al_equal(h, "map-has")) {
      (void)(xae_t15_rec_walk_args(args, env, ctx));
      return "bool";
    } else if (al_equal(h, "len") || al_equal(h, "map-len")) {
      (void)(xae_t15_rec_walk_args(args, env, ctx));
      return "i64";
    } else if ((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) &&
      al_is_vec(want) &&
      al_eq(al_at_c<0>(want), al_sym("cont")) &&
      al_equal(al_at_c<1>(want), h) &&
      xae_t15_rec_ty_p(al_at_c<2>(want)) &&
      xae_t15_builtin_head_p(h, env, ctx)) {
      return xae_t15_rec_cont_lit(args, env, want, ctx);
    } else if (al_truthy(xae_t15r_static_hook_p(h, env, ctx))) {
      return xae_t15r_static_hook(h, args, env, ctx);
    } else {
      return xae_t15_rec_audit_call(h, args, env, ctx);
    }
  }
}

/// True when a call head names the builtin itself: neither a local binding nor a user definition shadows it.
// local
[[nodiscard]] bool xae_t15_builtin_head_p(std::string h, auto env, auto ctx) {
  return ((!(al_has(env, h))) && (!(al_has(al_at_c<4>(ctx), h))));
}

/// A `(list e ...)` / `(vec ...)` / `(pvec ...)` literal checked against an expected container of records: every
/// element must itself be a record that flows into the element type (as the compiler's bidirectional check reads
/// it), giving the expected container type; any untyped element leaves the literal untyped (`'any`), which the
/// caller's container flow check then rejects.
// local
[[nodiscard]] AlVal xae_t15_rec_cont_lit(auto args, auto env, auto want, auto ctx) {
  if (!al_is_pair(args)) {
    return want;
  } else {
    const auto aty = xae_t15_rec_expr_ty(al_head(args), env, al_at_c<2>(want), ctx);
    if (xae_t15_rec_ty_p(aty)) {
      (void)(xae_t15_chk_flow(aty, al_at_c<2>(want), al_sym("boundary")));
      return xae_t15_rec_cont_lit(al_tail(args), env, want, ctx);
    } else {
      (void)(xae_t15_rec_walk_args(al_tail(args), env, ctx));
      return al_sym("any");
    }
  }
}

/// Infers per-slot static types for a `bind`/`mv-let` producer (`(values e1 e2 ...)` or single expression).
// local
[[nodiscard]] AlVal xae_t15_rec_mv_prod_tys(auto prod, auto env, auto ctx) {
  if (al_is_pair(prod) &&
    al_is_sym(al_head(prod)) &&
    al_equal(al_string_downcase(al_str(al_head(prod))), "values")) {
    return xae_t15_rec_expr_list_tys(al_tail(prod), env, ctx, nullptr);
  } else {
    return al_list(xae_t15_rec_expr_ty(prod, env, nullptr, ctx));
  }
}

/// Audits a list of expressions returning their static types in order.
// local
[[nodiscard]] AlVal xae_t15_rec_expr_list_tys(auto es, auto env, auto ctx, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    return xae_t15_rec_expr_list_tys(
      al_tail(es),
      env,
      ctx,
      al_cons(xae_t15_rec_expr_ty(al_head(es), env, nullptr, ctx), acc)
    );
  }
}

/// Checks each `bind`/`mv-let` binder against its producer slot type using `'let` (no-unguarded-cast) context.
// local
[[nodiscard]] AlVal xae_t15_rec_bind_vars(auto vs, auto ptys, auto env, auto ctx) {
  if (!al_is_pair(vs)) {
    return env;
  } else {
    const auto v = al_head(vs);
    const auto pty = al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return al_sym("any"); });
    const auto rest_ptys = al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; });
    if (al_is_pair(v) && al_is_sym(al_head(v)) && al_is_pair(al_tail(v))) {
      const auto vn = al_string_downcase(al_str(al_head(v)));
      const auto want = xae_t15_static_ty(al_head(al_tail(v)), al_at_c<0>(ctx), AlMap{});
      (void)(xae_t15_chk_flow(pty, want, al_sym("bind")));
      return xae_t15_rec_bind_vars(
        al_tail(vs),
        rest_ptys,
        xae_t15_env_put_raw(al_put(env, vn, want), vn, al_head(al_tail(v))),
        ctx
      );
    } else {
      const auto vn = al_if((al_is_sym(v) && (!al_is_null(v))), [&]() { return al_string_downcase(al_str(v)); }, [&]() { return ""; });
      return xae_t15_rec_bind_vars(
        al_tail(vs),
        rest_ptys,
        al_if(al_equal(vn, ""), [&]() { return env; }, [&]() { return xae_t15_env_put_raw(al_put(env, vn, pty), vn, nullptr); }),
        ctx
      );
    }
  }
}

/// Audits `let`/`let*`/`par-let` binders, enforcing the Section 4.3 no-unguarded-cast rule on typed record binders.
// local
[[nodiscard]] AlVal xae_t15_rec_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto ctx) {
  if (!al_is_pair(bnds)) {
    return cur;
  } else {
    const auto b = al_head(bnds);
    const auto rhs_env = al_if(is_star, [&]() { return cur; }, [&]() { return outer; });
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xae_t15_rec_let_bnds(al_tail(bnds), outer, cur, is_star, ctx);
    } else {
      const auto lhs = al_head(b);
      const auto rhs = al_head(al_tail(b));
      if (al_is_pair(lhs) && al_is_sym(al_head(lhs)) && al_is_pair(al_tail(lhs))) {
        const auto vn = al_string_downcase(al_str(al_head(lhs)));
        const auto want = xae_t15_static_ty(al_head(al_tail(lhs)), al_at_c<0>(ctx), AlMap{});
        const auto rty = xae_t15_rec_expr_ty(rhs, rhs_env, want, ctx);
        (void)(xae_t15_chk_flow(rty, want, al_sym("let")));
        return xae_t15_rec_let_bnds(
          al_tail(bnds),
          outer,
          xae_t15_env_put_raw(al_put(cur, vn, want), vn, al_head(al_tail(lhs))),
          is_star,
          ctx
        );
      } else {
        const auto vn = al_if(al_is_sym(lhs), [&]() { return al_string_downcase(al_str(lhs)); }, [&]() { return ""; });
        const auto rty = xae_t15_rec_expr_ty(rhs, rhs_env, nullptr, ctx);
        const auto raw_ty = al_if(al_equal(vn, ""), [&]() { return nullptr; }, [&]() { return xae_t15_infer_raw_ty(rhs, al_map_get_or(rhs_env, al_sym("__raw_env"), AlMap{}), ctx); });
        return xae_t15_rec_let_bnds(
          al_tail(bnds),
          outer,
          al_if(al_equal(vn, ""), [&]() { return cur; }, [&]() { return xae_t15_env_put_raw(al_put(cur, vn, rty), vn, raw_ty); }),
          is_star,
          ctx
        );
      }
    }
  }
}

/// Audits `(get r k)` / `(map-get r k)` on rigid and literal record types.
// local
[[nodiscard]] AlVal xae_t15_rec_op_get(auto args, auto env, auto ctx) {
  if (!(xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2})) {
    return al_sym("any");
  } else {
    const auto rt = xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx);
    const auto k = xae_t15_lit_kw(al_head(al_tail(args)));
    if (xae_t15_rec_ty_p(rt) && (!al_is_null(k))) {
      const auto fmap = al_at_c<2>(rt);
      if (al_has(fmap, k)) {
        const auto fld = al_get(fmap, k);
        if (al_truthy(al_at_c<0>(fld))) {
          return std::vector<AlVal>{al_sym("opt"), al_at_c<1>(fld)};
        } else {
          return al_at_c<1>(fld);
        }
      } else if (al_truthy(al_at_c<4>(rt))) {
        return xae_raise(al_cat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"));
      } else {
        return "bool";
      }
    } else {
      return al_sym("any");
    }
  }
}

/// Audits `(get-or r k d)` / `(map-get-or r k d)` on rigid and literal record types.
// local
[[nodiscard]] AlVal xae_t15_rec_op_get_or(auto args, auto env, auto ctx) {
  if (!(xae_proper_list_len_loop(args, int64_t{0}) == int64_t{3})) {
    return al_sym("any");
  } else {
    const auto rt = xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx);
    const auto k = xae_t15_lit_kw(al_head(al_tail(args)));
    const auto dty = xae_t15_rec_expr_ty(al_nth(int64_t{2}, args), env, nullptr, ctx);
    if (xae_t15_rec_ty_p(rt) && (!al_is_null(k))) {
      const auto fmap = al_at_c<2>(rt);
      if (al_has(fmap, k)) {
        const auto fty = al_at_c<1>(al_get(fmap, k));
        if ((!(al_is_null(al_nth(int64_t{2}, args)))) &&
          al_is_str(fty) &&
          al_is_str(dty) &&
          (!(al_equal(fty, dty)))) {
          return xae_raise(al_cat("Type error: default for record key ", k, " expects ", fty, ", got ", dty));
        } else {
          return fty;
        }
      } else if (al_truthy(al_at_c<4>(rt))) {
        return xae_raise(al_cat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"));
      } else {
        return dty;
      }
    } else {
      return al_sym("any");
    }
  }
}

/// Audits `(put r k v)` / `(map-put r k v)` on rigid and literal record types.
// local
[[nodiscard]] AlVal xae_t15_rec_op_put(auto args, auto env, auto ctx) {
  if (!(xae_proper_list_len_loop(args, int64_t{0}) == int64_t{3})) {
    return al_sym("any");
  } else {
    const auto rt = xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx);
    const auto k = xae_t15_lit_kw(al_head(al_tail(args)));
    const auto vty = xae_t15_rec_expr_ty(al_nth(int64_t{2}, args), env, nullptr, ctx);
    if (xae_t15_rec_ty_p(rt) && (!al_is_null(k))) {
      const auto fmap = al_at_c<2>(rt);
      if (al_has(fmap, k)) {
        const auto fty = al_at_c<1>(al_get(fmap, k));
        if (al_truthy(al_at_c<4>(rt))) {
          if (al_is_str(fty) && al_is_str(vty) && (!(al_equal(fty, vty)))) {
            (void)(xae_raise(al_cat("Type error: record key ", k, " expects ", fty, ", got ", vty)));
          } else {
            (void)(xae_t15_chk_flow(vty, fty, al_sym("boundary")));
          }
          return rt;
        } else {
          return std::vector<AlVal>{
            al_sym("rec"),
            al_at_c<1>(rt),
            al_put(fmap, k, std::vector<AlVal>{nullptr, vty}),
            al_at_c<3>(rt),
            nullptr,
          };
        }
      } else if (al_truthy(al_at_c<4>(rt))) {
        return xae_raise(al_cat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"));
      } else {
        return std::vector<AlVal>{
          al_sym("rec"),
          al_at_c<1>(rt),
          al_put(fmap, k, std::vector<AlVal>{nullptr, vty}),
          al_at_c<3>(rt),
          nullptr,
        };
      }
    } else {
      return al_sym("any");
    }
  }
}

/// Audits `(del r k)` / `(map-del r k)` on rigid and literal record types, rejecting deletion of required rigid keys.
// local
[[nodiscard]] AlVal xae_t15_rec_op_del(auto args, auto env, auto ctx) {
  if (!(xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2})) {
    return al_sym("any");
  } else {
    const auto rt = xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx);
    const auto k = xae_t15_lit_kw(al_head(al_tail(args)));
    if (xae_t15_rec_ty_p(rt) && (!al_is_null(k))) {
      const auto fmap = al_at_c<2>(rt);
      if (!(al_has(fmap, k))) {
        if (al_truthy(al_at_c<4>(rt))) {
          return xae_raise(al_cat("Type error: record has no key ", k, " (declared keys: ", xae_t15_declared_keys_str(fmap), ")"));
        } else {
          return rt;
        }
      } else if (al_truthy(al_at_c<4>(rt)) && (!(al_truthy(al_at_c<0>(al_get(fmap, k)))))) {
        return xae_raise(al_cat("Type error: cannot delete required record key ", k));
      } else if (al_truthy(al_at_c<4>(rt))) {
        return rt;
      } else {
        return std::vector<AlVal>{
          al_sym("rec"),
          al_at_c<1>(rt),
          al_del(fmap, k),
          al_at_c<3>(rt),
          nullptr,
        };
      }
    } else {
      return al_sym("any");
    }
  }
}

/// Audits `(map-merge r1 r2)` on two closed records per Section 4.4.
// local
[[nodiscard]] AlVal xae_t15_rec_op_merge(auto args, auto env, auto ctx) {
  if (!(xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2})) {
    return al_sym("any");
  } else {
    const auto r1 = xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx);
    const auto r2 = xae_t15_rec_expr_ty(al_head(al_tail(args)), env, nullptr, ctx);
    if (xae_t15_rec_ty_p(r1) &&
      xae_t15_rec_ty_p(r2) &&
      al_truthy(al_at_c<1>(r1)) &&
      al_truthy(al_at_c<1>(r2))) {
      return std::vector<AlVal>{
        al_sym("rec"),
        true,
        xae_t15_merge_fmaps(al_map_keys(al_at_c<2>(r2)), al_at_c<2>(r1), al_at_c<2>(r2)),
        nullptr,
        al_and(al_at_c<4>(r1), [&]() -> AlVal { return al_at_c<4>(r2); }),
      };
    } else {
      return al_sym("bare-map");
    }
  }
}

/// Merges two closed record field maps with right-hand precedence for required keys and join for optional right keys.
// local
[[nodiscard]] AlVal xae_t15_merge_fmaps(auto ks, auto f1, auto f2) {
  if (al_is_null(ks)) {
    return f1;
  } else {
    const auto k = al_head(ks);
    const auto fld2 = al_get(f2, k);
    if ((!(al_has(f1, k))) || (!al_truthy(al_at_c<0>(fld2)))) {
      return xae_t15_merge_fmaps(al_tail(ks), al_put(f1, k, fld2), f2);
    } else {
      const auto fld1 = al_get(f1, k);
      const auto opt = al_and(al_at_c<0>(fld1), [&]() -> AlVal { return al_at_c<0>(fld2); });
      const auto ty = al_if(al_equal(al_at_c<1>(fld1), al_at_c<1>(fld2)), [&]() { return al_at_c<1>(fld1); }, [&]() { return al_sym("any"); });
      return xae_t15_merge_fmaps(al_tail(ks), al_put(f1, k, std::vector<AlVal>{opt, ty}), f2);
    }
  }
}

/// Walks argument expressions without expecting a specific record type.
// local
[[nodiscard]] AlVal xae_t15_rec_walk_args(auto args, auto env, auto ctx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    (void)(xae_t15_rec_expr_ty(al_head(args), env, nullptr, ctx));
    return xae_t15_rec_walk_args(al_tail(args), env, ctx);
  }
}

/// Removes bound keys of `binds` from `tpset`, leaving only still-open variables (such as row variables).
// local
[[nodiscard]] AlVal xae_t15_rem_tpset(auto tpset, auto binds) {
  return xae_t15_rem_keys(al_map_keys(binds), tpset);
}

/// Deletes each key of `ks` from map `m`.
// local
[[nodiscard]] AlVal xae_t15_rem_keys(auto ks, auto m) {
  if (!al_is_pair(ks)) {
    return m;
  } else {
    return xae_t15_rem_keys(al_tail(ks), al_del(m, al_head(ks)));
  }
}

/// Audits a call to a known top-level function or trait method, substituting type vars and associated-type
/// projections in formal parameter and return types before checking record flows and instantiating row variables.
// local
[[nodiscard]] AlVal xae_t15_rec_audit_call(std::string h, auto args, auto env, auto ctx) {
  if (al_has(env, h)) {
    (void)(xae_t15_rec_walk_args(args, env, ctx));
    return al_sym("any");
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto renv = al_map_get_or(env, al_sym("__raw_env"), AlMap{});
    const auto sig = al_get(al_at_c<4>(ctx), h);
    const auto msig = al_if(al_is_null(sig), [&]() { return al_get(al_at_c<3>(ctx), h); }, [&]() { return nullptr; });
    if (!al_is_null(sig)) {
      const auto tps = al_at_c<1>(sig);
      const auto tpset = xae_tparam_set(tps, AlMap{});
      const auto ptys = al_at_c<2>(sig);
      const auto rty_raw = al_at_c<3>(sig);
      if (!al_is_pair(tps)) {
        const auto rmap = xae_t15_rec_audit_call_args(args, ptys, env, smap, tpset, ctx, AlMap{});
        const auto rty = xae_t15_static_ty(rty_raw, smap, tpset);
        return xae_t15_subst_row_ret(rty, rmap);
      } else {
        const auto atys = xae_t15_infer_arg_tys(args, renv, ctx, nullptr);
        const auto [_ok, b1] = xae_t15_match_ty_list(ptys, atys, tpset, smap, AlMap{});
        const auto ptys2 = al_if((al_len(b1) > int64_t{0}), [&]() { return xae_t15_subst_proj_list(ptys, b1, ctx, int64_t{0}, nullptr); }, [&]() { return ptys; });
        const auto rty2 = al_if(((!al_is_null(rty_raw)) && (al_len(b1) > int64_t{0})), [&]() { return xae_t15_subst_and_proj(rty_raw, b1, ctx, int64_t{0}); }, [&]() { return rty_raw; });
        const auto tpset2 = xae_t15_rem_tpset(tpset, b1);
        const auto rmap = xae_t15_rec_audit_call_args(args, ptys2, env, smap, tpset2, ctx, AlMap{});
        const auto rty = xae_t15_static_ty(rty2, smap, tpset2);
        return xae_t15_subst_row_ret(rty, rmap);
      }
    } else if (!al_is_null(msig)) {
      const auto trec = al_get(al_at_c<1>(ctx), al_at_c<0>(msig));
      const auto tps = al_if(al_is_null(trec), [&]() { return nullptr; }, [&]() { return al_at_c<1>(trec); });
      const auto tpset = xae_tparam_set(tps, AlMap{});
      const auto ptys = al_at_c<2>(msig);
      const auto rty_raw = al_at_c<3>(msig);
      const auto atys = xae_t15_infer_arg_tys(args, renv, ctx, nullptr);
      const auto [_ok, b1] = xae_t15_match_ty_list(ptys, atys, tpset, smap, AlMap{});
      const auto ptys2 = al_if((al_len(b1) > int64_t{0}), [&]() { return xae_t15_subst_proj_list(ptys, b1, ctx, int64_t{0}, nullptr); }, [&]() { return ptys; });
      const auto rty2 = al_if(((!al_is_null(rty_raw)) && (al_len(b1) > int64_t{0})), [&]() { return xae_t15_subst_and_proj(rty_raw, b1, ctx, int64_t{0}); }, [&]() { return rty_raw; });
      const auto tpset2 = xae_t15_rem_tpset(tpset, b1);
      (void)(xae_t15_rec_audit_call_args(args, ptys2, env, smap, tpset2, ctx, AlMap{}));
      return xae_t15_static_ty(rty2, smap, tpset2);
    } else {
      (void)(xae_t15_rec_walk_args(args, env, ctx));
      return al_sym("any");
    }
  }
}

/// Collects fields of `a-fm` not declared in `e-fm` into a row binding `#(closed rem-fmap)` for row variable `rvar`.
// local
[[nodiscard]] AlVal xae_t15_row_rem_fields(auto ks, auto a_fm, auto e_fm, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xae_t15_row_rem_fields(
      al_tail(ks),
      a_fm,
      e_fm,
      al_if(al_has(e_fm, k), [&]() { return acc; }, [&]() { return al_put(acc, k, al_get(a_fm, k)); })
    );
  }
}

/// Instantiates a row variable on a record return type from `rmap`, reconstructing the caller's exact record shape.
// local
[[nodiscard]] AlVal xae_t15_subst_row_ret(auto rty, auto rmap) {
  if (xae_t15_rec_ty_p(rty) && (!al_is_null(al_at_c<3>(rty))) && al_has(rmap, al_at_c<3>(rty))) {
    const auto rb = al_get(rmap, al_at_c<3>(rty));
    const auto r_cl = al_at_c<0>(rb);
    const auto r_fm = al_at_c<1>(rb);
    const auto merged = xae_t15_add_row_fields(al_map_keys(r_fm), r_fm, al_at_c<2>(rty));
    return std::vector<AlVal>{al_sym("rec"), r_cl, merged, nullptr, al_at_c<4>(rty)};
  } else {
    return rty;
  }
}

/// Copies disjoint row fields `r-fm` into declared output record field map `out-fm`.
// local
[[nodiscard]] AlVal xae_t15_add_row_fields(auto ks, auto r_fm, auto out_fm) {
  if (al_is_null(ks)) {
    return out_fm;
  } else {
    const auto k = al_head(ks);
    return xae_t15_add_row_fields(
      al_tail(ks),
      r_fm,
      al_if(al_has(out_fm, k), [&]() { return out_fm; }, [&]() { return al_put(out_fm, k, al_get(r_fm, k)); })
    );
  }
}

/// Checks each actual argument against its formal parameter static type and records row variable bindings in `rmap`.
// local
[[nodiscard]] AlVal xae_t15_rec_audit_call_args(auto args, auto ptys, auto env, auto smap, auto tpset, auto ctx, auto rmap) {
  if (!al_is_pair(args)) {
    return rmap;
  } else {
    const auto want = al_if(al_is_pair(ptys), [&]() { return xae_t15_static_ty(al_head(ptys), smap, tpset); }, [&]() { return nullptr; });
    const auto aty = xae_t15_rec_expr_ty(al_head(args), env, want, ctx);
    [[maybe_unused]] const auto _ok = ((!al_is_null(want)) ? xae_t15_chk_flow(aty, want, al_sym("boundary")) : true);
    const auto rmap2 = [&]() -> AlVal {
      if (xae_t15_rec_ty_p(want) && (!al_is_null(al_at_c<3>(want))) && xae_t15_rec_ty_p(aty)) {
        return al_put(rmap, al_at_c<3>(want), std::vector<AlVal>{
          al_at_c<1>(aty),
          xae_t15_row_rem_fields(
            al_map_keys(al_at_c<2>(aty)),
            al_at_c<2>(aty),
            al_at_c<2>(want),
            AlMap{}
          ),
        });
      } else {
        return rmap;
      }
    }();
    return xae_t15_rec_audit_call_args(
      al_tail(args),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      env,
      smap,
      tpset,
      ctx,
      rmap2
    );
  }
}

/// Walks top-level forms stamping resolved multi-parameter / return-only trait calls with their `__xae_b_impl:` helper.
// local
[[nodiscard]] AlVal xae_t15_stamp_forms(auto forms, auto ctx, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    return xae_t15_stamp_forms(
      al_tail(forms),
      ctx,
      al_cons(xae_t15_stamp_top(al_head(forms), ctx), acc)
    );
  }
}

/// Stamps calls inside one top-level form (skipping type/trait declarations and rewriting def/impl bodies).
// local
[[nodiscard]] AlVal xae_t15_stamp_top(auto f, auto ctx) {
  if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
    return xae_t15_stamp_expr(f, AlMap{}, nullptr, nullptr, ctx);
  } else {
    const auto h = al_string_downcase(al_str(al_head(f)));
    if (al_equal(h, "type") ||
      al_equal(h, "struct") ||
      al_equal(h, "defstruct") ||
      al_equal(h, "data") ||
      al_equal(h, "trait")) {
      return f;
    } else if (al_equal(h, "impl")) {
      const auto isp = xae_t15_impl_par_form_p(al_tail(f));
      const auto hdr_part = al_if(al_truthy(isp), [&]() { return al_list(al_head(f), al_head(al_tail(f)), al_nth(int64_t{2}, f)); }, [&]() { return al_list(al_head(f), al_head(al_tail(f))); });
      const auto ihdr = al_if(al_truthy(isp), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); });
      const auto items = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); });
      const auto dflts = al_if((!al_truthy(isp)), [&]() { return xae_t15_impl_synth_dflts(ihdr, items, ctx); }, [&]() { return nullptr; });
      if (al_truthy(isp)) {
        return f;
      } else {
        return al_append(hdr_part, xae_t15_stamp_impl_items(al_append(items, dflts), ctx, nullptr));
      }
    } else if (al_truthy(xae_impl_def_head_p(al_head(f)))) {
      return xae_t15_stamp_def(f, ctx);
    } else {
      return xae_t15_stamp_expr(f, AlMap{}, nullptr, nullptr, ctx);
    }
  }
}

/// Synthesizes stamped concrete default methods omitted by a concrete multi-parameter impl (e.g. Bijection).
// local
[[nodiscard]] AlVal xae_t15_impl_synth_dflts(auto ihdr, auto items, auto ctx) {
  if (!(al_is_pair(ihdr) && al_is_sym(al_head(ihdr)) && (!al_is_null(al_head(ihdr))))) {
    return nullptr;
  } else {
    const auto tnm = al_string_downcase(al_str(al_head(ihdr)));
    const auto trec = al_get(al_at_c<1>(ctx), tnm);
    if (al_is_null(trec) ||
      (!al_is_pair(al_tail(al_at_c<1>(trec)))) ||
      al_is_null(al_at_c<4>(trec))) {
      return nullptr;
    } else {
      const auto tps = al_at_c<1>(trec);
      const auto submap = xae_t15_build_submap(
        tps,
        al_tail(ihdr),
        xae_t15_scan_assoc_binds(items, AlMap{}),
        AlMap{}
      );
      const auto scope = xae_t15_subst_supers(al_at_c<3>(trec), submap, nullptr);
      const auto defined = xae_t15_impl_def_names(items, AlMap{});
      return xae_t15_synth_dflts_loop(al_at_c<4>(trec), defined, submap, scope, ctx, nullptr);
    }
  }
}

/// Collects lowercase names of `def` members already present in an impl body.
// local
[[nodiscard]] AlVal xae_t15_impl_def_names(auto items, auto acc) {
  if (!al_is_pair(items)) {
    return acc;
  } else {
    const auto it = al_head(items);
    return xae_t15_impl_def_names(
      al_tail(items),
      [&]() -> AlVal {
        if (al_is_pair(it) &&
          al_truthy(xae_impl_def_head_p(al_head(it))) &&
          al_is_pair(al_tail(it)) &&
          al_is_sym(al_head(al_tail(it)))) {
          return al_put(acc, al_string_downcase(al_str(al_head(al_tail(it)))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Substitutes target types into a trait's `:super` specs to build concrete in-scope `(trait name args)` entries.
// local
[[nodiscard]] AlVal xae_t15_subst_supers(auto sups, auto submap, auto acc) {
  if (!al_is_pair(sups)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(sups);
    if (al_is_pair(s) && al_is_sym(al_head(s))) {
      return xae_t15_subst_supers(
        al_tail(sups),
        submap,
        al_cons(std::vector<AlVal>{
          al_sym("trait"),
          al_string_downcase(al_str(al_head(s))),
          xae_t15_subst_many_list(al_tail(s), submap, nullptr),
        }, acc)
      );
    } else {
      return xae_t15_subst_supers(al_tail(sups), submap, acc);
    }
  }
}

/// Instantiates each omitted default method with concrete parameter/return types and stamped body.
// local
[[nodiscard]] AlVal xae_t15_synth_dflts_loop(auto dflts, auto defined, auto submap, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(dflts)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(dflts);
    const auto mnm = al_string_downcase(al_str(al_head(al_tail(d))));
    if (al_has(defined, mnm)) {
      return xae_t15_synth_dflts_loop(al_tail(dflts), defined, submap, scope, ctx, acc);
    } else {
      const auto ps = xae_t15_subst_param_specs(al_nth(int64_t{2}, d), submap, nullptr);
      const auto after = al_tail(al_tail(al_tail(d)));
      const auto has_ret = xae_return_arrow_p(after);
      const auto ret = al_if(al_truthy(has_ret), [&]() { return xae_t15_subst_many(al_head(al_tail(after)), submap); }, [&]() { return nullptr; });
      const auto body = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
      const auto env0 = xae_t15_stamp_bind_params(ps, AlMap{});
      const auto sbody = xae_t15_stamp_seq(body, env0, ret, scope, ctx, nullptr);
      const auto nd = al_cons(al_head(d), al_cons(al_head(al_tail(d)), al_cons(ps, al_if(al_truthy(has_ret), [&]() { return al_cons(al_sym("->"), al_cons(ret, sbody)); }, [&]() { return sbody; }))));
      return xae_t15_synth_dflts_loop(al_tail(dflts), defined, submap, scope, ctx, al_cons(nd, acc));
    }
  }
}

/// Substitutes type variables inside a `((x T) ...)` parameter list without renaming parameter identifiers.
// local
[[nodiscard]] AlVal xae_t15_subst_param_specs(auto ps, auto submap, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xae_t15_subst_param_specs(
      al_tail(ps),
      submap,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_list(al_head(p), xae_t15_subst_many(al_head(al_tail(p)), submap)); }, [&]() { return p; }), acc)
    );
  }
}

/// Splits raw `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract forms without stripping their heads.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_split_raw_contracts(auto forms, auto cacc) {
  if (al_is_pair(forms) &&
    al_is_pair(al_tail(forms)) &&
    al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(forms))));
      return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
    }())) {
    return xae_t15_split_raw_contracts(al_tail(forms), al_cons(al_head(forms), cacc));
  } else {
    return std::make_tuple(al_reverse(cacc), forms);
  }
}

/// Stamps calls inside each `def` member of an `impl` form.
// local
[[nodiscard]] AlVal xae_t15_stamp_impl_items(auto items, auto ctx, auto acc) {
  if (!al_is_pair(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    return xae_t15_stamp_impl_items(
      al_tail(items),
      ctx,
      al_cons(al_if((al_is_pair(it) && al_truthy(xae_impl_def_head_p(al_head(it)))), [&]() { return xae_t15_stamp_def(it, ctx); }, [&]() { return it; }), acc)
    );
  }
}

/// Stamps calls inside a `def` body using its parameter types and declared return type as `" ?want"`,
/// preserving all `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract wrappers intact.
// local
[[nodiscard]] AlVal xae_t15_stamp_def(auto f, auto ctx) {
  const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
  const auto tps = al_at_c<1>(hinfo);
  const auto wcons = al_vec_get_or(hinfo, int64_t{6}, nullptr);
  const auto ps = al_nth(int64_t{2}, f);
  const auto env0 = xae_t15_stamp_bind_params(ps, AlMap{});
  const auto after = al_tail(al_tail(al_tail(f)));
  const auto has_ret = xae_return_arrow_p(after);
  const auto want = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(after)); }, [&]() { return nullptr; });
  const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
  const auto has_cap = al_and(
    al_is_pair(after1),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(after1)),
        [&]() -> AlVal {
          return xae_trait_cap_form_p(al_head(after1));
        }
      );
    }
  );
  const auto rem = al_if(al_truthy(has_cap), [&]() { return al_tail(after1); }, [&]() { return after1; });
  if (al_is_pair(tps)) {
    return f;
  } else {
    const auto [raw_ctrs, body] = xae_t15_split_raw_contracts(rem, nullptr);
    const auto nbody = xae_t15_stamp_seq(body, env0, want, wcons, ctx, nullptr);
    const auto tail = al_append(raw_ctrs, nbody);
    const auto tail2 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(after1), tail); }, [&]() { return tail; });
    const auto tail3 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(after), al_cons(want, tail2)); }, [&]() { return tail2; });
    return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ps, tail3)));
  }
}

/// Binds parameter raw surface type expressions into `env` (mapping untyped params to nil so they still shadow globals).
// local
[[nodiscard]] AlVal xae_t15_stamp_bind_params(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xae_rest_marker_p(p))) {
      return xae_t15_stamp_bind_params(al_tail(ps), env);
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p))) {
      return xae_t15_stamp_bind_params(
        al_tail(ps),
        al_put(env, al_string_downcase(al_str(al_head(p))), al_head(al_tail(p)))
      );
    } else if (al_is_sym(p) && (!al_is_null(p))) {
      return xae_t15_stamp_bind_params(
        al_tail(ps),
        al_put(env, al_string_downcase(al_str(p)), nullptr)
      );
    } else {
      return xae_t15_stamp_bind_params(al_tail(ps), env);
    }
  }
}

/// Threads expected type `want` through a sequence of expressions.
// local
[[nodiscard]] AlVal xae_t15_stamp_seq(auto es, auto env, auto want, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(es))) {
    return al_reverse(al_cons(xae_t15_stamp_expr(al_head(es), env, want, scope, ctx), acc));
  } else {
    return xae_t15_stamp_seq(
      al_tail(es),
      env,
      want,
      scope,
      ctx,
      al_cons(xae_t15_stamp_expr(al_head(es), env, nullptr, scope, ctx), acc)
    );
  }
}

/// Lowercase normalized string key for comparing two surface type expressions.
[[nodiscard]] std::string xae_t15_ty_norm_str(auto t0) {
  return al_string_downcase(xae_format_sexp(xae_t15_canon_ty(t0)));
}

/// Canonical spelling of a type for comparison: every `(record ...)` / `(!record ...)` inside it lists its fields
/// sorted by key (records are field-order insensitive, as in the compiler), keeping `&open` and its row variable last.
// local
[[nodiscard]] AlVal xae_t15_canon_ty(auto t0) {
  if (xae_t15_record_form_p(t0)) {
    const auto r = xae_t15_parse_record(t0);
    return al_cons(al_head(t0), al_append(xae_t15_canon_fields(al_at_c<1>(r), nullptr), [&]() -> AlVal {
      if (al_truthy(al_at_c<0>(r))) {
        return nullptr;
      } else if (al_is_null(al_at_c<2>(r))) {
        return al_list(al_sym("&open"));
      } else {
        return al_list(al_sym("&open"), al_sym(al_at_c<2>(r)));
      }
    }()));
  } else if (al_is_pair(t0) && al_truthy(xae_proper_list_p(t0))) {
    return xae_t15_canon_list(t0, nullptr);
  } else {
    return t0;
  }
}

/// Canonicalizes each element of a proper list type form.
// local
[[nodiscard]] AlVal xae_t15_canon_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t15_canon_list(al_tail(xs), al_cons(xae_t15_canon_ty(al_head(xs)), acc));
  }
}

/// Rebuilds sorted parsed record fields `#(key opt-p ftype)` as `(:key [:opt] T)` forms with canonical field types.
// local
[[nodiscard]] AlVal xae_t15_canon_fields(auto fields, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fields);
    const auto ft = xae_t15_canon_ty(al_at_c<2>(f));
    const auto form = al_if(al_truthy(al_at_c<1>(f)), [&]() { return al_list(al_sym(al_at_c<0>(f)), al_sym(":opt"), ft); }, [&]() { return al_list(al_sym(al_at_c<0>(f)), ft); });
    return xae_t15_canon_fields(al_tail(fields), al_cons(form, acc));
  }
}

/// Finds the unique registered impl matching concrete type tuple `targets` for `tnm` (with 1-arg numeric widening).
// local
[[nodiscard]] AlVal xae_t15_select_impl(auto tnm, auto targets, auto ctx) {
  const auto entries = al_map_get_or(al_at_c<2>(ctx), tnm, nullptr);
  const auto hit = xae_t15_select_impl_loop(entries, targets);
  if ((!al_is_null(hit)) ||
    (!al_is_pair(targets)) ||
    (!al_is_null(al_tail(targets))) ||
    (!al_is_sym(al_head(targets)))) {
    return hit;
  } else {
    const auto s = al_string_downcase(al_str(al_head(targets)));
    if (al_equal(s, "i64")) {
      const auto h1 = xae_t15_select_impl_loop(entries, sexp(al_sym("int")));
      if (!al_is_null(h1)) {
        return h1;
      } else {
        return xae_t15_select_impl_loop(entries, sexp(al_sym("num")));
      }
    } else if (al_equal(s, "int") || al_equal(s, "f64")) {
      return xae_t15_select_impl_loop(entries, sexp(al_sym("num")));
    } else {
      return nullptr;
    }
  }
}

/// Searches scanned impl entries for an exact concrete or parameterized pattern match using each impl's exact `itpset`.
// local
[[nodiscard]] AlVal xae_t15_select_impl_loop(auto entries, auto targets) {
  if (!al_is_pair(entries)) {
    return nullptr;
  } else {
    const auto e = al_head(entries);
    const auto itargs = al_at_c<1>(e);
    const auto itpset = al_at_c<4>(e);
    if (xae_t15_impl_tuple_match_p(itargs, targets, itpset)) {
      return e;
    } else {
      return xae_t15_select_impl_loop(al_tail(entries), targets);
    }
  }
}

/// True when impl target tuple `itargs` matches concrete tuple `targets` (only declared impl tyvars act as wildcards).
// local
[[nodiscard]] bool xae_t15_impl_tuple_match_p(auto itargs, auto targets, auto itpset) {
  if (al_is_null(itargs) && al_is_null(targets)) {
    return true;
  } else if (al_is_null(itargs) || al_is_null(targets)) {
    return false;
  } else {
    const auto p = al_head(itargs);
    const auto a = al_head(targets);
    if (al_is_pair(p) &&
      al_is_pair(a) &&
      al_is_sym(al_head(p)) &&
      al_is_sym(al_head(a)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), al_string_downcase(al_str(al_head(a))))) {
      return xae_t15_impl_tuple_match_p(al_tail(itargs), al_tail(targets), itpset);
    } else if (al_is_sym(p) &&
      al_is_sym(a) &&
      al_equal(al_string_downcase(al_str(p)), al_string_downcase(al_str(a)))) {
      return xae_t15_impl_tuple_match_p(al_tail(itargs), al_tail(targets), itpset);
    } else if (al_is_sym(p) && (!al_is_null(p)) && al_has(itpset, al_string_downcase(al_str(p)))) {
      return xae_t15_impl_tuple_match_p(al_tail(itargs), al_tail(targets), itpset);
    } else {
      return false;
    }
  }
}

/// Resolves still-unbound trait parameters from a unique matching in-scope constraint (Section 2.6 step 3).
// local
[[nodiscard]] AlVal xae_t15_scope_fill_binds(auto scope, std::string tnm, auto tps, auto binds) {
  const auto hits = xae_t15_scope_matches(scope, tnm, tps, binds, nullptr);
  if (al_is_pair(hits) && al_is_null(al_tail(hits))) {
    return xae_t15_bind_tuple(tps, al_head(hits), binds);
  } else {
    return binds;
  }
}

/// Collects all in-scope constraint tuples for `tnm` whose already-bound positions agree with `binds`.
// local
[[nodiscard]] AlVal xae_t15_scope_matches(auto scope, std::string tnm, auto tps, auto binds, auto acc) {
  if (!al_is_pair(scope)) {
    return acc;
  } else {
    const auto c = al_head(scope);
    if (al_eq(al_at_c<0>(c), al_sym("trait")) &&
      al_equal(al_at_c<1>(c), tnm) &&
      xae_t15_tuple_agrees_p(tps, al_at_c<2>(c), binds)) {
      return xae_t15_scope_matches(al_tail(scope), tnm, tps, binds, al_cons(al_at_c<2>(c), acc));
    } else {
      return xae_t15_scope_matches(al_tail(scope), tnm, tps, binds, acc);
    }
  }
}

/// True when every already-bound parameter in `tps` matches the corresponding position of `cargs`.
// local
[[nodiscard]] bool xae_t15_tuple_agrees_p(auto tps, auto cargs, auto binds) {
  if (al_is_null(tps) && al_is_null(cargs)) {
    return true;
  } else if (al_is_null(tps) || al_is_null(cargs)) {
    return false;
  } else if (al_has(binds, al_head(tps)) &&
    (!(al_equal(xae_t15_ty_norm_str(al_get(binds, al_head(tps))), xae_t15_ty_norm_str(al_head(cargs)))))) {
    return false;
  } else {
    return xae_t15_tuple_agrees_p(al_tail(tps), al_tail(cargs), binds);
  }
}

/// Copies all positions of `cargs` into `binds` for each parameter in `tps`.
// local
[[nodiscard]] AlVal xae_t15_bind_tuple(auto tps, auto cargs, auto binds) {
  if ((!al_is_pair(tps)) || (!al_is_pair(cargs))) {
    return binds;
  } else {
    return xae_t15_bind_tuple(
      al_tail(tps),
      al_tail(cargs),
      al_put(binds, al_head(tps), al_head(cargs))
    );
  }
}

/// Collects bound types for each trait parameter in `tps`, reporting the Section 2.9 determinacy error if any is unbound.
// local
[[nodiscard]] AlVal xae_t15_extract_bound_tuple(auto tps, auto binds, std::string tnm, std::string m, auto acc) {
  if (!al_is_pair(tps)) {
    return al_reverse(acc);
  } else {
    const auto tp = al_head(tps);
    if (!(al_has(binds, tp))) {
      return xae_raise(al_cat("Type error: cannot determine type parameter ", tp, " of trait ", tnm, " at call to ", m, "; annotate the expected result type"));
    } else {
      return xae_t15_extract_bound_tuple(
        al_tail(tps),
        binds,
        tnm,
        m,
        al_cons(al_get(binds, tp), acc)
      );
    }
  }
}

/// Resolves a multi-parameter trait call using argument types, expected type `want`, and in-scope constraints,
/// stamping the selected impl helper.
// local
[[nodiscard]] AlVal xae_t15_stamp_trait_call(std::string h, auto args, auto env, auto want, auto scope, auto ctx) {
  const auto smap = al_at_c<0>(ctx);
  const auto msig = al_get(al_at_c<3>(ctx), h);
  const auto tnm = al_at_c<0>(msig);
  const auto trec = al_get(al_at_c<1>(ctx), tnm);
  const auto tps = al_at_c<1>(trec);
  const auto tpset = xae_tparam_set(tps, AlMap{});
  const auto ptys = al_at_c<2>(msig);
  const auto rty = al_at_c<3>(msig);
  const auto sargs = xae_t15_stamp_call_args(args, nullptr, env, scope, ctx, nullptr);
  const auto atys = xae_t15_infer_arg_tys(sargs, env, ctx, nullptr);
  const auto [ok1, b1] = xae_t15_match_ty_list(ptys, atys, tpset, smap, AlMap{});
  if (!al_truthy(ok1)) {
    return xae_raise(al_cat("Type error: argument mismatch in call to trait method ", h));
  } else {
    const auto [ok2, b2] = [&]() -> std::tuple<AlVal, AlVal> {
      if ((!al_is_null(want)) && (!al_is_null(rty))) {
        return xae_t15_match_ty(rty, want, tpset, smap, b1);
      } else {
        return std::make_tuple(true, b1);
      }
    }();
    if (!al_truthy(ok2)) {
      return xae_raise(al_cat("Type error: expected result type ", xae_format_sexp(want), " does not match trait method ", h));
    } else {
      const auto b3 = xae_t15_scope_fill_binds(scope, tnm, tps, b2);
      const auto targets = xae_t15_extract_bound_tuple(tps, b3, tnm, h, nullptr);
      const auto hit = xae_t15_select_impl(tnm, targets, ctx);
      if (al_is_null(hit)) {
        return xae_raise(al_cat("Type error: types ", xae_format_sexp(targets), " do not implement trait ", tnm));
      } else {
        return al_cons(xae_impl_fn_sym(tnm, al_at_c<0>(hit), h), sargs);
      }
    }
  }
}

/// Infers surface types for a list of stamped call argument expressions.
[[nodiscard]] AlVal xae_t15_infer_arg_tys(auto args, auto env, auto ctx, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    return xae_t15_infer_arg_tys(
      al_tail(args),
      env,
      ctx,
      al_cons(xae_t15_infer_raw_ty(al_head(args), env, ctx), acc)
    );
  }
}

/// Stamps call arguments, threading declared callee parameter types as expected types.
// local
[[nodiscard]] AlVal xae_t15_stamp_call_args(auto args, auto ptys, auto env, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    const auto w = al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return nullptr; });
    return xae_t15_stamp_call_args(
      al_tail(args),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      env,
      scope,
      ctx,
      al_cons(xae_t15_stamp_expr(al_head(args), env, w, scope, ctx), acc)
    );
  }
}

/// Extracts element expected type from `(? T)` or `(list T)` or `(vec T)`.
// local
[[nodiscard]] AlVal xae_t15_unwrap_opt_want(auto want) {
  if (al_is_pair(want) &&
    al_is_sym(al_head(want)) &&
    al_equal(al_string_downcase(al_str(al_head(want))), "?") &&
    al_is_pair(al_tail(want))) {
    return al_head(al_tail(want));
  } else {
    return want;
  }
}

/// Stamps `cond` clauses, threading expected type `want` into each clause's tail expression.
// local
[[nodiscard]] AlVal xae_t15_stamp_cond_cls(auto cls, auto env, auto want, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    return xae_t15_stamp_cond_cls(
      al_tail(cls),
      env,
      want,
      scope,
      ctx,
      al_cons(al_if((al_is_pair(cl) && al_is_pair(al_tail(cl))), [&]() { return al_cons(xae_t15_stamp_expr(al_head(cl), env, nullptr, scope, ctx), xae_t15_stamp_seq(al_tail(cl), env, want, scope, ctx, nullptr)); }, [&]() { return cl; }), acc)
    );
  }
}

/// Stamps `case` arms, threading expected type `want` into each arm's body while leaving key heads untouched.
// local
[[nodiscard]] AlVal xae_t15_stamp_case_cls(auto cls, auto env, auto want, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    return xae_t15_stamp_case_cls(
      al_tail(cls),
      env,
      want,
      scope,
      ctx,
      al_cons(al_if((al_is_pair(cl) && al_is_pair(al_tail(cl))), [&]() { return al_cons(al_head(cl), xae_t15_stamp_seq(al_tail(cl), env, want, scope, ctx, nullptr)); }, [&]() { return cl; }), acc)
    );
  }
}

/// Stamps `match`/`recv-match` arms, binding pattern variables against `scr-ty` and threading `want` into each arm body.
// local
[[nodiscard]] AlVal xae_t15_stamp_match_cls(auto scr_ty, auto cls, auto env, auto want, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    return xae_t15_stamp_match_cls(
      scr_ty,
      al_tail(cls),
      env,
      want,
      scope,
      ctx,
      al_cons([&]() -> AlVal {
        if (al_is_pair(cl) && al_is_pair(al_tail(cl))) {
          const auto env2 = xae_t15_bind_pat_env(al_head(cl), scr_ty, env, ctx);
          return al_cons(al_head(cl), xae_t15_stamp_seq(al_tail(cl), env2, want, scope, ctx, nullptr));
        } else {
          return cl;
        }
      }(), acc)
    );
  }
}

/// Shadows pattern-bound variable names in `env` as untyped so outer types or globals do not leak inside match arms.
// local
[[nodiscard]] AlVal xae_t15_shadow_pat_vars(auto pat, auto env) {
  if (al_is_sym(pat) && (!al_is_null(pat))) {
    return al_put(env, al_string_downcase(al_str(pat)), nullptr);
  } else if (al_is_pair(pat)) {
    return xae_t15_shadow_pat_vars(al_tail(pat), xae_t15_shadow_pat_vars(al_head(pat), env));
  } else {
    return env;
  }
}

/// Extracts `(values T1 ...)` expected producer type and extended `env` from `bind`/`mv-let` binders.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_stamp_bind_vars(auto vs, auto env, auto tacc) {
  if (!al_is_pair(vs)) {
    return std::make_tuple(al_cons(al_sym("values"), al_reverse(tacc)), env);
  } else {
    const auto v = al_head(vs);
    if (al_is_pair(v) && al_is_sym(al_head(v)) && al_is_pair(al_tail(v))) {
      return xae_t15_stamp_bind_vars(
        al_tail(vs),
        al_put(env, al_string_downcase(al_str(al_head(v))), al_head(al_tail(v))),
        al_cons(al_head(al_tail(v)), tacc)
      );
    } else {
      const auto vn = al_if((al_is_sym(v) && (!al_is_null(v))), [&]() { return al_string_downcase(al_str(v)); }, [&]() { return ""; });
      return xae_t15_stamp_bind_vars(
        al_tail(vs),
        al_if(al_equal(vn, ""), [&]() { return env; }, [&]() { return al_put(env, vn, nullptr); }),
        al_cons(al_sym("any"), tacc)
      );
    }
  }
}

/// Evaluates a projection `(Assoc T1 ... Tn)` at concrete argument tuple `cargs`, returning the bound type or nil.
[[nodiscard]] AlVal xae_t15_eval_assoc_proj(std::string anm, auto cargs, auto ctx) {
  const auto smap = al_at_c<0>(ctx);
  const auto arec = xae_t15_lookup_assoc(anm, smap);
  if (al_is_null(arec)) {
    return nullptr;
  } else {
    const auto tnm = al_at_c<0>(arec);
    const auto hit = xae_t15_select_impl(tnm, cargs, ctx);
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto abinds = al_at_c<3>(hit);
      const auto raw_b = al_if(al_has(abinds, anm), [&]() { return al_get(abinds, anm); }, [&]() { return al_get(abinds, xae_base_name(anm)); });
      const auto itpset = al_at_c<4>(hit);
      if (al_is_null(raw_b)) {
        return nullptr;
      } else if (al_len(itpset) == int64_t{0}) {
        return raw_b;
      } else {
        const auto [_ok, sub] = xae_t15_match_ty_list(al_at_c<1>(hit), cargs, itpset, smap, AlMap{});
        return xae_t15_subst_many(raw_b, sub);
      }
    }
  }
}

/// Checks all `:where` equality constraints `(= (Assoc ...) T)` and trait constraints for a concrete generic call.
// local
[[nodiscard]] bool xae_t15_chk_where_call(auto wcons, auto binds, std::string fnm, auto ctx) {
  if (!al_is_pair(wcons)) {
    return true;
  } else {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("eq"))) {
      const auto anm = al_at_c<1>(c);
      const auto cargs = xae_t15_subst_proj_list(al_at_c<2>(c), binds, ctx, int64_t{0}, nullptr);
      const auto want_ty = xae_t15_subst_and_proj(al_at_c<3>(c), binds, ctx, int64_t{0});
      const auto got_ty = xae_t15_eval_assoc_proj(anm, cargs, ctx);
      if ((!al_is_null(got_ty)) &&
        (!(al_equal(xae_t15_ty_norm_str(got_ty), xae_t15_ty_norm_str(want_ty))))) {
        return al_truthy(xae_raise(al_cat("Type error: (", anm, " ", xae_format_sexp(al_head(cargs)), ") is ", xae_format_sexp(got_ty), ", but ", fnm, " requires ", xae_format_sexp(want_ty))));
      } else {
        return xae_t15_chk_where_call(al_tail(wcons), binds, fnm, ctx);
      }
    } else {
      const auto tnm = al_at_c<1>(c);
      const auto cargs = xae_t15_subst_proj_list(
        xae_t18b_strip_eff_args(al_at_c<2>(c)),
        binds,
        ctx,
        int64_t{0},
        nullptr
      );
      const auto hit = xae_t15_select_impl(tnm, cargs, ctx);
      if (al_is_null(hit)) {
        return al_truthy(xae_raise(al_cat("Type error: types ", xae_format_sexp(cargs), " do not implement trait ", tnm)));
      } else {
        return xae_t15_chk_where_call(al_tail(wcons), binds, fnm, ctx);
      }
    }
  }
}

/// Checks shorthand `(tp Trait ...)` constraints against concrete bindings in `binds`.
// local
[[nodiscard]] bool xae_t15_chk_cns_call(auto cns, auto binds, auto ctx) {
  if (!al_is_pair(cns)) {
    return true;
  } else {
    const auto tp = al_head(al_head(cns));
    const auto trs = al_tail(al_head(cns));
    const auto ty = al_get(binds, tp);
    if (!al_is_null(ty)) {
      (void)(xae_t15_chk_cns_traits(trs, ty, ctx));
    } else {
      (void)(true);
    }
    return xae_t15_chk_cns_call(al_tail(cns), binds, ctx);
  }
}

/// Checks each single-parameter trait in `trs` has an impl for `ty`.
// local
[[nodiscard]] bool xae_t15_chk_cns_traits(auto trs, auto ty, auto ctx) {
  if (!al_is_pair(trs)) {
    return true;
  } else if (al_is_null(xae_t15_select_impl(al_head(trs), al_list(ty), ctx))) {
    return al_truthy(xae_raise(al_cat("Type error: type ", xae_format_sexp(ty), " does not implement trait ", al_head(trs))));
  } else {
    return xae_t15_chk_cns_traits(al_tail(trs), ty, ctx);
  }
}

/// True when `tp` appears in `cns` or in any constraint of `wcons`.
// local
[[nodiscard]] bool xae_t15_tp_constrained_p(std::string tp, auto cns, auto wcons) {
  return ((!(al_is_null(xae_tcon_traits_of(cns, tp)))) || xae_t15_wcons_mentions_tp_p(wcons, tp));
}

/// Checks whether any constraint in `wcons` mentions lowercase symbol `tp`.
// local
[[nodiscard]] bool xae_t15_wcons_mentions_tp_p(auto wcons, std::string tp) {
  if (!al_is_pair(wcons)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_head(wcons);
    if (al_eq(al_at_c<0>(c), al_sym("eq"))) {
      return (xae_t15_sexp_has_sym_p(al_at_c<2>(c), tp) || xae_t15_sexp_has_sym_p(al_at_c<3>(c), tp));
    } else {
      return xae_t15_sexp_has_sym_p(al_at_c<2>(c), tp);
    }
  }())) {
    return true;
  } else {
    return xae_t15_wcons_mentions_tp_p(al_tail(wcons), tp);
  }
}

/// True when `x` contains a symbol matching lowercase `tp`.
// local
[[nodiscard]] bool xae_t15_sexp_has_sym_p(auto x, std::string tp) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_equal(al_string_downcase(al_str(x)), tp);
  } else if (al_is_pair(x)) {
    return (xae_t15_sexp_has_sym_p(al_head(x), tp) || xae_t15_sexp_has_sym_p(al_tail(x), tp));
  } else {
    return false;
  }
}

/// Returns the first constrained type parameter in `tps` that `binds` leaves unbound, or nil.
// local
[[nodiscard]] AlVal xae_t15_first_unbound_ctps(auto tps, auto cns, auto wcons, auto binds) {
  if (!al_is_pair(tps)) {
    return nullptr;
  } else if (xae_t15_tp_constrained_p(al_head(tps), cns, wcons) && (!(al_has(binds, al_head(tps))))) {
    return al_head(tps);
  } else {
    return xae_t15_first_unbound_ctps(al_tail(tps), cns, wcons, binds);
  }
}

/// True when `wcons` carries any equality constraint or non-unary trait constraint (allowing full expected-type fixing).
// local
[[nodiscard]] bool xae_t15_wcons_has_multi_or_eq_p(auto wcons, auto tpset) {
  if (!al_is_pair(wcons)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_head(wcons);
    return (al_eq(al_at_c<0>(c), al_sym("eq")) ||
      (!(al_is_pair(al_at_c<2>(c)) &&
        al_is_null(al_tail(al_at_c<2>(c))) &&
        al_is_sym(al_head(al_at_c<2>(c))) &&
        (!al_is_null(al_head(al_at_c<2>(c)))) &&
        al_has(tpset, al_string_downcase(al_str(al_head(al_at_c<2>(c))))))));
  }())) {
    return true;
  } else {
    return xae_t15_wcons_has_multi_or_eq_p(al_tail(wcons), tpset);
  }
}

/// Builds the set of return-only type parameters in `tps` (not mentioned in `ptys` outside projections).
// local
[[nodiscard]] AlVal xae_t15_ret_only_tpset(auto tps, auto ptys, auto smap, auto acc) {
  if (!al_is_pair(tps)) {
    return acc;
  } else {
    return xae_t15_ret_only_tpset(
      al_tail(tps),
      ptys,
      smap,
      al_if(xae_t15_list_mentions_tp_p(ptys, al_head(tps), smap), [&]() { return acc; }, [&]() { return al_put(acc, al_head(tps), true); })
    );
  }
}

/// True when parameter list `ps` includes `&rest`.
// local
[[nodiscard]] bool xae_t15_has_rest_p(auto ps) {
  if (!al_is_pair(ps)) {
    return false;
  } else if (al_truthy(xae_rest_marker_p(al_head(ps)))) {
    return true;
  } else {
    return xae_t15_has_rest_p(al_tail(ps));
  }
}

/// Substitutes and projects parameter specs `((x T) ...)` using `b2`, optionally renaming to fresh `__xat_p<i>` binders.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_guard_param_specs(auto ps, auto b2, auto tpset, auto ctx, bool fresh, int64_t idx, auto acc, auto nacc) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(al_reverse(acc), al_reverse(nacc));
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (fresh) {
        return al_sym(al_cat("__xae_g", al_str(idx)));
      } else if (al_is_pair(p)) {
        return al_head(p);
      } else {
        return p;
      }
    }();
    const auto raw_t = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_head(al_tail(p)); }, [&]() { return nullptr; });
    const auto sub_t = al_if(al_is_null(raw_t), [&]() { return nullptr; }, [&]() { return xae_t15_subst_and_proj(raw_t, b2, ctx, int64_t{0}); });
    const auto smap = al_at_c<0>(ctx);
    const auto ok_t = ((!al_is_null(sub_t)) && (!(al_truthy(xae_t15_has_open_ty_p(sub_t, tpset, smap)))));
    const auto spec = al_if(al_truthy(ok_t), [&]() { return al_list(nm, xae_t15_strip_bang_ty(sub_t)); }, [&]() { return nm; });
    return xae_t15_guard_param_specs(
      al_tail(ps),
      b2,
      tpset,
      ctx,
      fresh,
      al_fx_add(idx, int64_t{1}),
      al_cons(spec, acc),
      al_cons(nm, nacc)
    );
  }
}

/// Builds a typed `(funcall (lambda <gsps> [-> <gret>] <body...>) <sargs...>)` enforcing specialized runtime guards.
// local
[[nodiscard]] AlVal xae_t15_make_guard_call(auto gsps, auto has_ret, auto ret_sub, auto body_forms, auto sargs, auto tpset, auto smap) {
  const auto ok_r = al_and(
    has_ret,
    [&]() -> AlVal {
      return ((!al_is_null(ret_sub)) && (!(al_truthy(xae_t15_has_open_ty_p(ret_sub, tpset, smap)))));
    }
  );
  const auto lam_tail = al_if(al_truthy(ok_r), [&]() { return al_cons(al_sym("->"), al_cons(xae_t15_strip_bang_ty(ret_sub), body_forms)); }, [&]() { return body_forms; });
  return al_cons(al_sym("funcall"), al_cons(al_cons(al_sym("lambda"), al_cons(gsps, lam_tail)), sargs));
}

/// Resolves and specializes a call to a constrained generic, rejecting undetermined type arguments, checking `:where`
/// constraints, stamping multi-param calls, and enforcing specialized record/projection runtime guards.
// local
[[nodiscard]] AlVal xae_t15_stamp_where_call(std::string h, auto sig, auto args, auto env, auto want, auto scope, auto ctx) {
  const auto smap = al_at_c<0>(ctx);
  const auto tps = al_at_c<1>(sig);
  const auto tpset = xae_tparam_set(tps, AlMap{});
  const auto ptys = al_at_c<2>(sig);
  const auto rty = al_at_c<3>(sig);
  const auto wcons = al_at_c<4>(sig);
  const auto def_f = al_at_c<5>(sig);
  const auto cns = al_at_c<6>(sig);
  const auto want_ar = xae_proper_list_len_loop(ptys, int64_t{0});
  const auto got_ar = xae_proper_list_len_loop(args, int64_t{0});
  if (!(want_ar == got_ar)) {
    return xae_raise(al_cat("Type error: constrained generic ", h, " expects ", al_str(want_ar), " arguments"));
  } else {
    const auto sargs = xae_t15_stamp_call_args(args, nullptr, env, scope, ctx, nullptr);
    const auto atys = xae_t15_infer_arg_tys(sargs, env, ctx, nullptr);
    const auto [ok1, b1] = xae_t15_match_ty_list(ptys, atys, tpset, smap, AlMap{});
    if (!al_truthy(ok1)) {
      return xae_raise(al_cat("Type error: argument mismatch in call to constrained generic ", h));
    } else {
      const auto wset = al_if(xae_t15_wcons_has_multi_or_eq_p(wcons, tpset), [&]() { return tpset; }, [&]() { return xae_t15_ret_only_tpset(tps, ptys, smap, AlMap{}); });
      const auto [_ok2, b2] = [&]() -> std::tuple<AlVal, AlVal> {
        if ((!al_is_null(want)) && (!al_is_null(rty)) && (al_len(wset) > int64_t{0})) {
          return xae_t15_match_ty(rty, want, wset, smap, b1);
        } else {
          return std::make_tuple(true, b1);
        }
      }();
      const auto miss = xae_t15_first_unbound_ctps(tps, cns, wcons, b2);
      if (!al_is_null(miss)) {
        return xae_raise(al_cat("Type error: cannot infer type argument ", miss, " of constrained generic ", h));
      } else {
        [[maybe_unused]] const auto _wc = xae_t15_chk_where_call(wcons, b2, h, ctx);
        [[maybe_unused]] const auto _cc = xae_t15_chk_cns_call(cns, b2, ctx);
        const auto ps = al_nth(int64_t{2}, def_f);
        const auto after = al_tail(al_tail(al_tail(def_f)));
        const auto has_ret = xae_return_arrow_p(after);
        const auto raw_ret = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(after)); }, [&]() { return nullptr; });
        const auto ret_sub = al_if(al_truthy(has_ret), [&]() { return xae_t15_subst_and_proj(raw_ret, b2, ctx, int64_t{0}); }, [&]() { return nullptr; });
        const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
        const auto has_cap = al_and(
          al_is_pair(after1),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(after1)),
              [&]() -> AlVal {
                return xae_trait_cap_form_p(al_head(after1));
              }
            );
          }
        );
        const auto rem = al_if(al_truthy(has_cap), [&]() { return al_tail(after1); }, [&]() { return after1; });
        const auto need_g = al_and(
          (!xae_t15_has_rest_p(ps)),
          [&]() -> AlVal {
            return al_or(
              xae_t15_list_needs_guard_p(ptys, tpset, smap),
              [&]() -> AlVal {
                return al_and(has_ret, [&]() -> AlVal { return xae_t15_needs_guard_ty_p(raw_ret, tpset, smap); });
              }
            );
          }
        );
        const auto [raw_ctrs, body] = xae_t15_split_raw_contracts(rem, nullptr);
        if (xae_t15_body_has_mp_call_p(body, ctx) && (!(xae_t15_body_calls_fn_p(body, h)))) {
          const auto [sps, _pns] = xae_t15_guard_param_specs(ps, b2, tpset, ctx, false, int64_t{0}, nullptr, nullptr);
          const auto benv = xae_t15_stamp_bind_params(sps, AlMap{});
          const auto cscope = xae_t15_subst_wcons_scope(wcons, b2, nullptr);
          const auto sbody = xae_t15_stamp_seq(body, benv, ret_sub, cscope, ctx, nullptr);
          if (al_truthy(need_g) && al_is_null(raw_ctrs)) {
            return xae_t15_make_guard_call(sps, has_ret, ret_sub, sbody, sargs, tpset, smap);
          } else {
            return al_cons(al_sym("let"), al_cons(xae_t15_zip_let_bnds(ps, sargs, nullptr), sbody));
          }
        } else if (al_truthy(need_g)) {
          const auto [gsps, gpns] = xae_t15_guard_param_specs(ps, b2, tpset, ctx, true, int64_t{0}, nullptr, nullptr);
          return xae_t15_make_guard_call(
            gsps,
            has_ret,
            ret_sub,
            al_list(al_cons(al_sym(h), gpns)),
            sargs,
            tpset,
            smap
          );
        } else {
          return al_cons(al_sym(h), sargs);
        }
      }
    }
  }
}

/// True when every type parameter in `tps` has a concrete binding in `binds`.
[[nodiscard]] bool xae_t15_all_tps_bound_p(auto tps, auto binds) {
  if (!al_is_pair(tps)) {
    return true;
  } else if (al_has(binds, al_head(tps))) {
    return xae_t15_all_tps_bound_p(al_tail(tps), binds);
  } else {
    return false;
  }
}

/// Substitutes concrete bindings into `:where` trait constraints for in-body scope resolution.
// local
[[nodiscard]] AlVal xae_t15_subst_wcons_scope(auto wcons, auto binds, auto acc) {
  if (!al_is_pair(wcons)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(wcons);
    return xae_t15_subst_wcons_scope(
      al_tail(wcons),
      binds,
      [&]() -> AlVal {
        if (al_eq(al_at_c<0>(c), al_sym("trait"))) {
          return al_cons(std::vector<AlVal>{
            al_sym("trait"),
            al_at_c<1>(c),
            xae_t15_subst_many_list(al_at_c<2>(c), binds, nullptr),
          }, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// True when `expr` mentions any multi-parameter trait method in `ctx`.
// local
[[nodiscard]] bool xae_t15_body_has_mp_call_p(auto expr, auto ctx) {
  if (al_is_pair(expr) && al_is_sym(al_head(expr)) && (!al_is_null(al_head(expr)))) {
    const auto h = al_string_downcase(al_str(al_head(expr)));
    return ((al_has(al_at_c<3>(ctx), h) &&
        al_truthy([&]() -> AlVal {
          const auto tr = al_get(al_at_c<1>(ctx), al_at_c<0>(al_get(al_at_c<3>(ctx), h)));
          return ((!al_is_null(tr)) && al_is_pair(al_tail(al_at_c<1>(tr))));
        }())) ||
      xae_t15_body_has_mp_call_p(al_tail(expr), ctx));
  } else if (al_is_pair(expr)) {
    return (xae_t15_body_has_mp_call_p(al_head(expr), ctx) ||
      xae_t15_body_has_mp_call_p(al_tail(expr), ctx));
  } else {
    return false;
  }
}

/// True when `expr` calls `fnm` recursively.
// local
[[nodiscard]] bool xae_t15_body_calls_fn_p(auto expr, std::string fnm) {
  if (al_is_sym(expr) && (!al_is_null(expr))) {
    return al_equal(al_string_downcase(al_str(expr)), fnm);
  } else if (al_is_pair(expr)) {
    return (xae_t15_body_calls_fn_p(al_head(expr), fnm) || xae_t15_body_calls_fn_p(al_tail(expr), fnm));
  } else {
    return false;
  }
}

/// Pairs parameter binder names from `ps` with evaluated argument expressions `sargs` into `let` bindings.
// local
[[nodiscard]] AlVal xae_t15_zip_let_bnds(auto ps, auto sargs, auto acc) {
  if ((!al_is_pair(ps)) || (!al_is_pair(sargs))) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
    return xae_t15_zip_let_bnds(
      al_tail(ps),
      al_tail(sargs),
      al_cons(al_list(nm, al_head(sargs)), acc)
    );
  }
}

/// Stamps expressions, threading `" ?want"` through `let`/`let*`, `bind`/`mv-let`, `if`, `cond`, `case`, `match`, `when`, `progn`, `cons`, `list`, `vec`, `values`, and calls.
// local
[[nodiscard]] AlVal xae_t15_stamp_expr(auto e, auto env, auto want, auto scope, auto ctx) {
  if (!(al_is_pair(e) &&
    al_truthy(xae_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))))) {
    return e;
  } else {
    const auto h = al_string_downcase(al_str(al_head(e)));
    const auto args = al_tail(e);
    const auto w = xae_t15_unwrap_opt_want(want);
    if (al_equal(h, "quote") || al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit")) {
      return e;
    } else if (al_equal(h, "pack-dyn") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      return al_list(
        al_head(e),
        al_head(args),
        xae_t15_stamp_expr(al_head(al_tail(args)), env, nullptr, scope, ctx)
      );
    } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
      if (al_is_pair(args)) {
        const auto [nb, env2] = xae_t15_stamp_let_bnds(
          al_head(args),
          env,
          env,
          al_equal(h, "let*"),
          scope,
          ctx,
          nullptr
        );
        return al_cons(al_head(e), al_cons(nb, xae_t15_stamp_seq(al_tail(args), env2, want, scope, ctx, nullptr)));
      } else {
        return e;
      }
    } else if (al_equal(h, "bind") || al_equal(h, "mv-let")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto [pwant, env2] = xae_t15_stamp_bind_vars(al_head(args), env, nullptr);
        return al_cons(al_head(e), al_cons(al_head(args), al_cons(xae_t15_stamp_expr(al_head(al_tail(args)), env, pwant, scope, ctx), xae_t15_stamp_seq(al_tail(al_tail(args)), env2, want, scope, ctx, nullptr))));
      } else {
        return e;
      }
    } else if (al_equal(h, "if")) {
      if (xae_proper_list_len_loop(args, int64_t{0}) >= int64_t{2}) {
        const auto c2 = xae_t15_stamp_expr(al_head(args), env, nullptr, scope, ctx);
        const auto t2 = xae_t15_stamp_expr(al_head(al_tail(args)), env, want, scope, ctx);
        if (al_is_pair(al_tail(al_tail(args)))) {
          return al_list(
            al_head(e),
            c2,
            t2,
            xae_t15_stamp_expr(al_nth(int64_t{2}, args), env, want, scope, ctx)
          );
        } else {
          return al_list(al_head(e), c2, t2);
        }
      } else {
        return e;
      }
    } else if (al_equal(h, "cond")) {
      return al_cons(al_head(e), xae_t15_stamp_cond_cls(args, env, want, scope, ctx, nullptr));
    } else if (al_equal(h, "case")) {
      if (al_is_pair(args)) {
        return al_cons(al_head(e), al_cons(xae_t15_stamp_expr(al_head(args), env, nullptr, scope, ctx), xae_t15_stamp_case_cls(al_tail(args), env, want, scope, ctx, nullptr)));
      } else {
        return e;
      }
    } else if (al_equal(h, "match")) {
      if (al_is_pair(args)) {
        const auto sscr = xae_t15_stamp_expr(al_head(args), env, nullptr, scope, ctx);
        const auto scr_ty = xae_t15_infer_raw_ty(sscr, env, ctx);
        return al_cons(al_head(e), al_cons(sscr, xae_t15_stamp_match_cls(scr_ty, al_tail(args), env, want, scope, ctx, nullptr)));
      } else {
        return e;
      }
    } else if (al_equal(h, "recv-match")) {
      return al_cons(al_head(e), xae_t15_stamp_match_cls(nullptr, args, env, want, scope, ctx, nullptr));
    } else if (al_equal(h, "if-some") || al_equal(h, "when-some")) {
      if (al_is_pair(args) && al_is_pair(al_head(args))) {
        const auto spec = al_head(args);
        const auto env2 = xae_t15_bind_some_env(spec, env, ctx);
        if (al_equal(h, "if-some") && al_is_pair(al_tail(args))) {
          return al_cons(al_head(e), al_cons(spec, al_cons(xae_t15_stamp_expr(al_head(al_tail(args)), env2, want, scope, ctx), xae_t15_stamp_seq(al_tail(al_tail(args)), env, want, scope, ctx, nullptr))));
        } else {
          return al_cons(al_head(e), al_cons(spec, xae_t15_stamp_seq(al_tail(args), env2, w, scope, ctx, nullptr)));
        }
      } else {
        return e;
      }
    } else if (al_equal(h, "if-match") || al_equal(h, "when-match")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto sscr = xae_t15_stamp_expr(al_head(al_tail(args)), env, nullptr, scope, ctx);
        const auto scr_ty = xae_t15_infer_raw_ty(sscr, env, ctx);
        const auto env2 = xae_t15_bind_pat_env(al_head(args), scr_ty, env, ctx);
        if (al_equal(h, "if-match") && al_is_pair(al_tail(al_tail(args)))) {
          return al_cons(al_head(e), al_cons(al_head(args), al_cons(sscr, al_cons(xae_t15_stamp_expr(al_nth(int64_t{2}, args), env2, want, scope, ctx), xae_t15_stamp_seq(al_tail(al_tail(al_tail(args))), env, want, scope, ctx, nullptr)))));
        } else {
          return al_cons(al_head(e), al_cons(al_head(args), al_cons(sscr, xae_t15_stamp_seq(al_tail(al_tail(args)), env2, w, scope, ctx, nullptr))));
        }
      } else {
        return e;
      }
    } else if (al_equal(h, "when") || al_equal(h, "unless")) {
      if (al_is_pair(args)) {
        return al_cons(al_head(e), al_cons(xae_t15_stamp_expr(al_head(args), env, nullptr, scope, ctx), xae_t15_stamp_seq(al_tail(args), env, want, scope, ctx, nullptr)));
      } else {
        return e;
      }
    } else if (al_equal(h, "progn")) {
      return al_cons(al_head(e), xae_t15_stamp_seq(args, env, want, scope, ctx, nullptr));
    } else if (al_equal(h, "cons") &&
      (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2}) &&
      al_is_pair(w) &&
      al_is_sym(al_head(w))) {
      const auto wh = al_string_downcase(al_str(al_head(w)));
      if (al_equal(wh, "pair") && (xae_proper_list_len_loop(al_tail(w), int64_t{0}) == int64_t{2})) {
        return al_list(
          al_head(e),
          xae_t15_stamp_expr(al_head(args), env, al_head(al_tail(w)), scope, ctx),
          xae_t15_stamp_expr(al_head(al_tail(args)), env, al_nth(int64_t{2}, w), scope, ctx)
        );
      } else if (al_equal(wh, "list") && al_is_pair(al_tail(w))) {
        return al_list(
          al_head(e),
          xae_t15_stamp_expr(al_head(args), env, al_head(al_tail(w)), scope, ctx),
          xae_t15_stamp_expr(al_head(al_tail(args)), env, w, scope, ctx)
        );
      } else {
        return al_cons(al_head(e), xae_t15_stamp_call_args(args, nullptr, env, scope, ctx, nullptr));
      }
    } else if ((al_equal(h, "list") || al_equal(h, "vec")) &&
      al_is_pair(w) &&
      al_is_sym(al_head(w)) &&
      (al_equal(al_string_downcase(al_str(al_head(w))), "list") ||
        al_equal(al_string_downcase(al_str(al_head(w))), "vec")) &&
      al_is_pair(al_tail(w))) {
      return al_cons(al_head(e), xae_t15_stamp_all_want(args, al_head(al_tail(w)), env, scope, ctx, nullptr));
    } else if (al_equal(h, "values") &&
      al_is_pair(w) &&
      al_is_sym(al_head(w)) &&
      al_equal(al_string_downcase(al_str(al_head(w))), "values")) {
      return al_cons(al_head(e), xae_t15_stamp_call_args(args, al_tail(w), env, scope, ctx, nullptr));
    } else if (al_equal(h, "lambda") && al_is_pair(args)) {
      const auto ps = al_head(args);
      const auto after = al_tail(args);
      const auto has_ret = xae_return_arrow_p(after);
      const auto lwant = al_if(al_truthy(has_ret), [&]() { return al_head(al_tail(after)); }, [&]() { return nullptr; });
      const auto body = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
      const auto env2 = xae_t15_stamp_bind_params(ps, env);
      const auto nbody = xae_t15_stamp_seq(body, env2, lwant, scope, ctx, nullptr);
      return al_cons(al_head(e), al_cons(ps, al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(after), al_cons(lwant, nbody)); }, [&]() { return nbody; })));
    } else if ((!(al_has(env, h))) &&
      al_has(al_at_c<3>(ctx), h) &&
      al_truthy([&]() -> AlVal {
        const auto tr = al_get(al_at_c<1>(ctx), al_at_c<0>(al_get(al_at_c<3>(ctx), h)));
        return ((!al_is_null(tr)) && al_is_pair(al_tail(al_at_c<1>(tr))));
      }())) {
      return xae_t15_stamp_trait_call(h, args, env, w, scope, ctx);
    } else {
      const auto sig = al_if(al_has(env, h), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<4>(ctx), h); });
      if ((!al_is_null(sig)) && (al_is_pair(al_at_c<4>(sig)) || al_is_pair(al_at_c<6>(sig)))) {
        return xae_t15_stamp_where_call(h, sig, args, env, w, scope, ctx);
      } else {
        const auto ptys = al_if(((!al_is_null(sig)) && al_is_null(al_at_c<1>(sig))), [&]() { return al_at_c<2>(sig); }, [&]() { return nullptr; });
        return al_cons(al_head(e), xae_t15_stamp_call_args(args, ptys, env, scope, ctx, nullptr));
      }
    }
  }
}

/// Stamps all items in a list with one shared expected element type `ewant`.
// local
[[nodiscard]] AlVal xae_t15_stamp_all_want(auto args, auto ewant, auto env, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(args)) {
    return al_reverse(acc);
  } else {
    return xae_t15_stamp_all_want(
      al_tail(args),
      ewant,
      env,
      scope,
      ctx,
      al_cons(xae_t15_stamp_expr(al_head(args), env, ewant, scope, ctx), acc)
    );
  }
}

/// Stamps `let`/`let*` bindings, threading annotated binder types as expected types into their initializers.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t15_stamp_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto scope, auto ctx, auto acc) {
  if (!al_is_pair(bnds)) {
    return std::make_tuple(al_reverse(acc), cur);
  } else {
    const auto b = al_head(bnds);
    const auto rhs_env = al_if(is_star, [&]() { return cur; }, [&]() { return outer; });
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xae_t15_stamp_let_bnds(al_tail(bnds), outer, cur, is_star, scope, ctx, al_cons(b, acc));
    } else {
      const auto lhs = al_head(b);
      const auto rhs = al_head(al_tail(b));
      if (al_is_pair(lhs) && al_is_sym(al_head(lhs)) && al_is_pair(al_tail(lhs))) {
        const auto vn = al_string_downcase(al_str(al_head(lhs)));
        const auto bty = al_head(al_tail(lhs));
        const auto nrhs = xae_t15_stamp_expr(rhs, rhs_env, bty, scope, ctx);
        return xae_t15_stamp_let_bnds(
          al_tail(bnds),
          outer,
          al_put(cur, vn, bty),
          is_star,
          scope,
          ctx,
          al_cons(al_list(lhs, nrhs), acc)
        );
      } else {
        const auto vn = al_if((al_is_sym(lhs) && (!al_is_null(lhs))), [&]() { return al_string_downcase(al_str(lhs)); }, [&]() { return ""; });
        const auto nrhs = xae_t15_stamp_expr(rhs, rhs_env, nullptr, scope, ctx);
        const auto ity = al_if(al_equal(vn, ""), [&]() { return nullptr; }, [&]() { return xae_t15_infer_raw_ty(nrhs, rhs_env, ctx); });
        return xae_t15_stamp_let_bnds(
          al_tail(bnds),
          outer,
          al_if(al_equal(vn, ""), [&]() { return cur; }, [&]() { return al_put(cur, vn, ity); }),
          is_star,
          scope,
          ctx,
          al_cons(al_list(lhs, nrhs), acc)
        );
      }
    }
  }
}

