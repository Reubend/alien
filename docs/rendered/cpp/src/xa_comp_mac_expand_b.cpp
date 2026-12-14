// [Alien pure view (cpp) | 107 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] AlVal xa_sb_check_qq_loop(auto qstk, auto astk, auto nodes, auto qcnt);
[[nodiscard]] AlVal xa_sb_ast_loop(auto stk, auto nodes, auto ormult);
[[nodiscard]] AlVal xa_pure_id_chk(auto ps);
[[nodiscard]] AlVal xa_fev_prep_list(auto xs, auto lex, auto harity, auto kstk);
[[nodiscard]] AlVal xa_fev_prep_bnds(auto bs, auto done, auto body, auto hd, auto olex, auto blex, auto is_st, auto harity, auto kstk);
[[nodiscard]] AlVal xa_fev_prep_cond(auto cls, auto done, auto hd, auto lex, auto harity, auto kstk);
[[nodiscard]] AlVal xa_fev_prep_co(auto val, auto harity, auto kstk);
[[nodiscard]] AlVal xa_fev_tchk_seq(auto xs, auto tenv, auto fn_map, auto req, auto kstk);
[[nodiscard]] AlVal xa_fev_tchk_list(auto xs, auto tenv, auto fn_map, auto kstk);
[[nodiscard]] AlVal xa_fev_tchk_cond(auto cls, auto acc_ty, auto has_def, auto tenv, auto fn_map, auto req, auto kstk);
[[nodiscard]] AlVal xa_fev_tchk_call(auto hd, auto atys, auto fn_map, auto req, auto kstk);
[[nodiscard]] AlVal xa_fev_tchk_co(auto ty, auto fn_map, auto req, auto kstk);
[[nodiscard]] AlVal xa_fev_tchk_lam_penv(auto pnames, auto env);
[[nodiscard]] AlVal xa_fev_val_ty_fuel(auto v, auto ty, auto fuel);
[[nodiscard]] AlVal xa_fev_eval_seq(auto xs, auto env, auto fn_map, auto fuel, auto mem, auto depth, auto kstk);
[[nodiscard]] AlVal xa_fev_eval(auto e, auto env, auto fn_map, auto fuel, auto mem, auto depth, auto kstk);
[[nodiscard]] AlVal xa_fev_apply_call(auto hd, auto vals, auto env, auto fn_map, auto fuel, auto mem, auto depth, auto kstk);
[[nodiscard]] AlVal xa_fev_co(auto val, auto fn_map, auto fuel, auto mem, auto depth, auto kstk);

/// Recognizes reserved `xa-std-*`, `xa-pvec-*`, and `__xa_*` internal names that sandboxed code may not redefine.
[[nodiscard]] AlVal xa_sb_std_or_int_name_p(auto s) {
  const auto low = al_string_downcase(s);
  return (((al_len(low) >= int64_t{7}) && al_equal(al_sub(low, int64_t{0}, int64_t{7}), "xa-std-")) ||
    ((al_len(low) >= int64_t{8}) && al_equal(al_sub(low, int64_t{0}, int64_t{8}), "xa-pvec-")) ||
    ((al_len(low) >= int64_t{5}) && al_equal(al_sub(low, int64_t{0}, int64_t{5}), "__xa_")));
}

/// Sandbox preflight rejecting top-level definitions that attempt to shadow `xa-std-*` or `__xa_*` names.
[[nodiscard]] AlVal xa_sb_check_no_std_redef(auto forms) {
  if (al_is_null(forms)) {
    return true;
  } else {
    const auto f0 = al_head(forms);
    const auto f = [&]() -> AlVal {
      if (al_is_pair(f0) &&
        al_equal(al_head(f0), al_sym("__xa_mod_top")) &&
        al_is_pair(al_tail(al_tail(f0)))) {
        return al_nth(int64_t{2}, f0);
      } else {
        return f0;
      }
    }();
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defvar")) {
        const auto nm = al_if(al_is_pair(al_tail(f)), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
        if ((!al_is_null(nm)) && al_truthy(xa_sb_std_or_int_name_p(al_str(nm)))) {
          throw std::runtime_error(al_str("Sandbox forbids redefining stdlib/internal functions"));
        } else {
          return xa_sb_check_no_std_redef(al_tail(forms));
        }
      } else {
        return xa_sb_check_no_std_redef(al_tail(forms));
      }
    } else {
      return xa_sb_check_no_std_redef(al_tail(forms));
    }
  }
}

/// Verifies a list is proper and bounded by `lim` elements under sandbox AST resource limits.
[[nodiscard]] AlVal xa_sb_check_proper_list(auto xs, auto lim) {
  if (al_is_null(xs)) {
    return true;
  } else if (lim <= int64_t{0}) {
    throw std::runtime_error(al_str("Sandbox quoted literal too large"));
  } else if (al_is_pair(xs)) {
    return xa_sb_check_proper_list(al_tail(xs), (lim - int64_t{1}));
  } else {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  }
}

/// Explicit-stack quota checker bounding quoted-datum size (<=4096 conses) and nesting depth (<=128) in sandbox mode.
[[nodiscard]] AlVal xa_sb_check_quoted_loop(auto qstk, auto qcnt) {
  if (qcnt > int64_t{4096}) {
    throw std::runtime_error(al_str("Sandbox quoted literal too large"));
  } else if (al_is_null(qstk)) {
    return qcnt;
  } else {
    const auto top = al_head(qstk);
    const auto rem = al_tail(qstk);
    const auto val = al_head(top);
    const auto d = al_tail(top);
    if (d > int64_t{128}) {
      throw std::runtime_error(al_str("Sandbox AST depth limit exceeded"));
    } else if (al_is_pair(val)) {
      const auto s1 = al_cons(al_cons(al_tail(val), d), rem);
      return xa_sb_check_quoted_loop(
        al_cons(al_cons(al_head(val), (d + int64_t{1})), s1),
        (qcnt + int64_t{1})
      );
    } else {
      return xa_sb_check_quoted_loop(rem, qcnt);
    }
  }
}

/// Validates a quoted literal against sandbox depth/size caps and charges its nodes to the 32,768 total AST budget.
[[nodiscard]] AlVal xa_sb_check_quoted(auto datum, auto depth, auto nodes) {
  const auto qcnt = xa_sb_check_quoted_loop(al_list(al_cons(datum, depth)), int64_t{0});
  const auto nn = (nodes + (qcnt + int64_t{1}));
  if (nn > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else {
    return nn;
  }
}

/// Walks a quasiquoted `__xa_vec_lit` element list under sandbox quotas, queueing depth-0 `,@` splices as code
/// and other elements individually without treating tail sublists as dotted unquote/quasiquote forms.
[[nodiscard]] AlVal xa_sb_check_qq_vec(auto xs, auto d, auto qqd, auto qstk, auto astk, auto nodes, auto qcnt) {
  if (qcnt > int64_t{4096}) {
    throw std::runtime_error(al_str("Sandbox quoted literal too large"));
  } else if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(xs)) {
    return xa_sb_check_qq_loop(qstk, astk, nodes, qcnt);
  } else if (al_is_null(al_is_pair(xs))) {
    throw std::runtime_error(al_str("Malformed vector literal"));
  } else {
    const auto el = al_head(xs);
    const auto rest = al_tail(xs);
    if (al_equal(qqd, int64_t{0}) &&
      al_is_pair(el) &&
      al_is_sym(al_head(el)) &&
      al_equal(al_string_downcase(al_str(al_head(el))), "unquote-splicing")) {
      if (al_is_null(xa_qq_one_arg_p(al_tail(el)))) {
        throw std::runtime_error(al_str("Sandbox improper list in code position"));
      } else {
        return xa_sb_check_qq_vec(
          rest,
          d,
          qqd,
          qstk,
          al_cons(al_cons(al_nth(int64_t{1}, el), (d + int64_t{1})), astk),
          (nodes + int64_t{2}),
          (qcnt + int64_t{1})
        );
      }
    } else {
      return xa_sb_check_qq_vec(
        rest,
        d,
        qqd,
        al_cons(al_list(el, (d + int64_t{1}), qqd), qstk),
        astk,
        (nodes + int64_t{1}),
        (qcnt + int64_t{1})
      );
    }
  }
}

/// Sandbox AST quota validator for `quasiquote` templates that bounds literal nodes while queueing depth-0 unquotes.
[[nodiscard]] AlVal xa_sb_check_qq_loop(auto qstk, auto astk, auto nodes, auto qcnt) {
  if (qcnt > int64_t{4096}) {
    throw std::runtime_error(al_str("Sandbox quoted literal too large"));
  } else if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(qstk)) {
    return al_cons(astk, nodes);
  } else {
    const auto top = al_head(qstk);
    const auto rem = al_tail(qstk);
    const auto val = al_nth(int64_t{0}, top);
    const auto d = al_nth(int64_t{1}, top);
    const auto qqd = al_nth(int64_t{2}, top);
    if (d > int64_t{128}) {
      throw std::runtime_error(al_str("Sandbox AST depth limit exceeded"));
    } else if (al_is_null(al_is_pair(val))) {
      return xa_sb_check_qq_loop(rem, astk, (nodes + int64_t{1}), qcnt);
    } else {
      const auto hd = al_head(val);
      const auto tl = al_tail(val);
      if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
        return xa_sb_check_qq_vec(tl, d, qqd, rem, astk, (nodes + int64_t{1}), (qcnt + int64_t{1}));
      } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "unquote")) {
        if (al_is_null(xa_qq_one_arg_p(tl))) {
          throw std::runtime_error(al_str("Sandbox improper list in code position"));
        } else if (al_equal(qqd, int64_t{0})) {
          return xa_sb_check_qq_loop(
            rem,
            al_cons(al_cons(al_head(tl), (d + int64_t{1})), astk),
            (nodes + int64_t{2}),
            qcnt
          );
        } else {
          return xa_sb_check_qq_loop(
            al_cons(al_list(al_head(tl), (d + int64_t{1}), (qqd - int64_t{1})), rem),
            astk,
            (nodes + int64_t{1}),
            (qcnt + int64_t{1})
          );
        }
      } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) {
        if (al_is_null(xa_qq_one_arg_p(tl))) {
          throw std::runtime_error(al_str("Sandbox improper list in code position"));
        } else if (al_equal(qqd, int64_t{0})) {
          throw std::runtime_error(al_str("unquote-splicing (,@) only valid inside list quasiquote"));
        } else {
          return xa_sb_check_qq_loop(
            al_cons(al_list(al_head(tl), (d + int64_t{1}), (qqd - int64_t{1})), rem),
            astk,
            (nodes + int64_t{1}),
            (qcnt + int64_t{1})
          );
        }
      } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "quasiquote")) {
        if (al_is_null(xa_qq_one_arg_p(tl))) {
          throw std::runtime_error(al_str("Sandbox improper list in code position"));
        } else {
          return xa_sb_check_qq_loop(
            al_cons(al_list(al_head(tl), (d + int64_t{1}), (qqd + int64_t{1})), rem),
            astk,
            (nodes + int64_t{1}),
            (qcnt + int64_t{1})
          );
        }
      } else if (al_equal(qqd, int64_t{0}) &&
        al_is_pair(hd) &&
        al_is_sym(al_head(hd)) &&
        al_equal(al_string_downcase(al_str(al_head(hd))), "unquote-splicing")) {
        if (al_is_null(xa_qq_one_arg_p(al_tail(hd)))) {
          throw std::runtime_error(al_str("Sandbox improper list in code position"));
        } else {
          return xa_sb_check_qq_loop(
            al_cons(al_list(tl, d, int64_t{0}), rem),
            al_cons(al_cons(al_nth(int64_t{1}, hd), (d + int64_t{1})), astk),
            (nodes + int64_t{2}),
            (qcnt + int64_t{1})
          );
        }
      } else {
        const auto s1 = al_cons(al_list(tl, d, qqd), rem);
        return xa_sb_check_qq_loop(
          al_cons(al_list(hd, (d + int64_t{1}), qqd), s1),
          astk,
          (nodes + int64_t{1}),
          (qcnt + int64_t{1})
        );
      }
    }
  }
}

/// Pushes a proper list's elements onto the sandbox AST check stack while enforcing the 32,768-node budget.
[[nodiscard]] AlVal xa_sb_push_list_checked(auto xs, auto depth, auto stk, auto nodes) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(xs)) {
    return al_cons(stk, nodes);
  } else if (al_is_null(al_is_pair(xs))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    return xa_sb_push_list_checked(
      al_tail(xs),
      depth,
      al_cons(al_cons(al_head(xs), depth), stk),
      (nodes + int64_t{1})
    );
  }
}

/// Validates type/struct declaration subtrees against sandbox proper-list, depth (<=128), and total node limits.
[[nodiscard]] AlVal xa_sb_check_decl_loop(auto dstk, auto nodes) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(dstk)) {
    return nodes;
  } else {
    const auto top = al_head(dstk);
    const auto rem = al_tail(dstk);
    const auto node = al_head(top);
    const auto d = al_tail(top);
    if (d > int64_t{128}) {
      throw std::runtime_error(al_str("Sandbox AST depth limit exceeded"));
    } else if (al_is_null(al_is_pair(node))) {
      return xa_sb_check_decl_loop(rem, (nodes + int64_t{1}));
    } else {
      const auto pr = xa_sb_push_list_checked(node, (d + int64_t{1}), rem, (nodes + int64_t{1}));
      return xa_sb_check_decl_loop(al_head(pr), al_tail(pr));
    }
  }
}

/// Validates `let`/`let*` bindings and optional type annotations under sandbox AST depth and node caps.
[[nodiscard]] AlVal xa_sb_check_let_bnds(auto bnds, auto depth, auto stk, auto nodes) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(bnds)) {
    return al_cons(stk, nodes);
  } else if (al_is_null(al_is_pair(bnds))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto b = al_head(bnds);
    if (al_is_null(al_is_pair(b)) ||
      al_is_null(al_is_pair(al_tail(b))) ||
      (!al_is_null(al_tail(al_tail(b))))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto lhs = al_head(b);
      const auto rhs = al_nth(int64_t{1}, b);
      if (al_is_sym(lhs)) {
        return xa_sb_check_let_bnds(
          al_tail(bnds),
          depth,
          al_cons(al_cons(rhs, (depth + int64_t{2})), stk),
          (nodes + int64_t{2})
        );
      } else if (al_is_pair(lhs) &&
        al_is_sym(al_head(lhs)) &&
        al_is_pair(al_tail(lhs)) &&
        al_is_null(al_tail(al_tail(lhs)))) {
        const auto nn = xa_sb_check_decl_loop(
          al_list(al_cons(al_nth(int64_t{1}, lhs), (depth + int64_t{2}))),
          (nodes + int64_t{2})
        );
        return xa_sb_check_let_bnds(
          al_tail(bnds),
          depth,
          al_cons(al_cons(rhs, (depth + int64_t{2})), stk),
          nn
        );
      } else {
        throw std::runtime_error(al_str("Sandbox improper list in code position"));
      }
    }
  }
}

/// Validates `cond` clause shapes and charges their subexpressions to the sandbox AST node budget.
[[nodiscard]] AlVal xa_sb_check_cond_cls(auto cls, auto depth, auto stk, auto nodes) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(cls)) {
    return al_cons(stk, nodes);
  } else if (al_is_null(al_is_pair(cls))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto pr = xa_sb_push_list_checked(cl, (depth + int64_t{2}), stk, (nodes + int64_t{1}));
      return xa_sb_check_cond_cls(al_tail(cls), depth, al_head(pr), al_tail(pr));
    }
  }
}

/// Validates `case` key datums as quoted literals and queues clause bodies under sandbox AST caps.
[[nodiscard]] AlVal xa_sb_check_case_cls(auto cls, auto depth, auto stk, auto nodes) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(cls)) {
    return al_cons(stk, nodes);
  } else if (al_is_null(al_is_pair(cls))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto nn = xa_sb_check_quoted(al_head(cl), (depth + int64_t{2}), (nodes + int64_t{1}));
      const auto pr = xa_sb_push_list_checked(al_tail(cl), (depth + int64_t{2}), stk, nn);
      return xa_sb_check_case_cls(al_tail(cls), depth, al_head(pr), al_tail(pr));
    }
  }
}

/// Pushes pattern constructor arguments onto the sandbox pattern-complexity stack while counting `or` arity.
[[nodiscard]] AlVal xa_sb_push_pat_args(auto xs, auto depth, auto ordepth, auto pstk, auto nodes, auto arms) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(xs)) {
    return al_list(pstk, nodes, arms);
  } else if (al_is_null(al_is_pair(xs))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    return xa_sb_push_pat_args(
      al_tail(xs),
      depth,
      ordepth,
      al_cons(al_list(al_head(xs), depth, ordepth), pstk),
      (nodes + int64_t{1}),
      (arms + int64_t{1})
    );
  }
}

/// Enforces sandbox limits on match patterns: depth <=128, `or` arity <=16, `or` nesting <=4, and Cartesian
/// product <=64.
[[nodiscard]] AlVal xa_sb_check_pat_loop(auto pstk, auto nodes, auto orprod) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(pstk)) {
    return al_cons(nodes, orprod);
  } else {
    const auto top = al_head(pstk);
    const auto rem = al_tail(pstk);
    const auto pat = al_nth(int64_t{0}, top);
    const auto d = al_nth(int64_t{1}, top);
    const auto od = al_nth(int64_t{2}, top);
    if (d > int64_t{128}) {
      throw std::runtime_error(al_str("Sandbox AST depth limit exceeded"));
    } else if (al_is_null(al_is_pair(pat))) {
      return xa_sb_check_pat_loop(rem, (nodes + int64_t{1}), orprod);
    } else {
      const auto hd = al_head(pat);
      if (al_is_sym(hd)) {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "quote")) {
          if (al_is_null(al_is_pair(al_tail(pat))) || (!al_is_null(al_tail(al_tail(pat))))) {
            throw std::runtime_error(al_str("Sandbox improper list in code position"));
          } else {
            const auto nn = xa_sb_check_quoted(al_nth(int64_t{1}, pat), (d + int64_t{1}), (nodes + int64_t{1}));
            return xa_sb_check_pat_loop(rem, nn, orprod);
          }
        } else if (al_equal(hn, "__xa_vec_lit")) {
          [[maybe_unused]] const auto _ok = xa_sb_check_proper_list(al_tail(pat), int64_t{4096});
          const auto nn = xa_sb_check_quoted(al_tail(pat), (d + int64_t{1}), (nodes + int64_t{1}));
          return xa_sb_check_pat_loop(rem, nn, orprod);
        } else if (al_equal(hn, "or")) {
          const auto nod = (od + int64_t{1});
          const auto pr = xa_sb_push_pat_args(
            al_tail(pat),
            (d + int64_t{1}),
            nod,
            rem,
            (nodes + int64_t{1}),
            int64_t{0}
          );
          const auto arms = al_nth(int64_t{2}, pr);
          const auto mult = al_if((arms > int64_t{1}), [&]() { return arms; }, [&]() { return int64_t{1}; });
          const auto nprod = (orprod * mult);
          if ((arms > int64_t{16}) || (nod > int64_t{4}) || (nprod > int64_t{64})) {
            throw std::runtime_error(al_str("Sandbox match complexity limit exceeded: pattern or-expansion limit exceeded"));
          } else {
            return xa_sb_check_pat_loop(al_head(pr), al_nth(int64_t{1}, pr), nprod);
          }
        } else {
          const auto pr = xa_sb_push_pat_args(
            al_tail(pat),
            (d + int64_t{1}),
            od,
            rem,
            (nodes + int64_t{1}),
            int64_t{0}
          );
          return xa_sb_check_pat_loop(al_head(pr), al_nth(int64_t{1}, pr), orprod);
        }
      } else {
        const auto pr = xa_sb_push_pat_args(pat, (d + int64_t{1}), od, rem, (nodes + int64_t{1}), int64_t{0});
        return xa_sb_check_pat_loop(al_head(pr), al_nth(int64_t{1}, pr), orprod);
      }
    }
  }
}

/// Validates all `match` clauses under sandbox pattern-expansion (total product <=256) and AST node caps.
[[nodiscard]] AlVal xa_sb_check_match_cls(auto cls, auto depth, auto stk, auto nodes, auto ormult) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(cls)) {
    return al_list(stk, nodes, ormult);
  } else if (al_is_null(al_is_pair(cls))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto ppr = xa_sb_check_pat_loop(
        al_list(al_list(al_head(cl), (depth + int64_t{2}), int64_t{0})),
        (nodes + int64_t{1}),
        int64_t{1}
      );
      const auto nn = al_head(ppr);
      const auto nm = al_if((al_tail(ppr) > int64_t{1}), [&]() { return (ormult + al_tail(ppr)); }, [&]() { return ormult; });
      if (nm > int64_t{256}) {
        throw std::runtime_error(al_str("Sandbox match complexity limit exceeded"));
      } else {
        const auto pr = xa_sb_push_list_checked(al_tail(cl), (depth + int64_t{2}), stk, nn);
        return xa_sb_check_match_cls(al_tail(cls), depth, al_head(pr), al_tail(pr), nm);
      }
    }
  }
}

/// Validates `recv-match` patterns, `:when` guards, bodies, and `:after` arms under sandbox complexity limits.
[[nodiscard]] AlVal xa_sb_check_recv_cls(auto cls, auto depth, auto stk, auto nodes, auto ormult) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(cls)) {
    return al_list(stk, nodes, ormult);
  } else if (al_is_null(al_is_pair(cls))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto pat = al_head(cl);
      if (al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after")) {
        const auto pr1 = xa_sb_push_list_checked(al_tail(pat), (depth + int64_t{2}), stk, (nodes + int64_t{1}));
        const auto pr2 = xa_sb_push_list_checked(al_tail(cl), (depth + int64_t{2}), al_head(pr1), al_tail(pr1));
        return xa_sb_check_recv_cls(al_tail(cls), depth, al_head(pr2), al_tail(pr2), ormult);
      } else {
        const auto ppr = xa_sb_check_pat_loop(
          al_list(al_list(pat, (depth + int64_t{2}), int64_t{0})),
          (nodes + int64_t{1}),
          int64_t{1}
        );
        const auto nn = al_head(ppr);
        const auto nm = al_if((al_tail(ppr) > int64_t{1}), [&]() { return (ormult + al_tail(ppr)); }, [&]() { return ormult; });
        if (nm > int64_t{256}) {
          throw std::runtime_error(al_str("Sandbox match complexity limit exceeded"));
        } else {
          const auto rest = al_tail(cl);
          const auto exprs = [&]() -> AlVal {
            if (al_is_pair(rest) &&
              al_is_sym(al_head(rest)) &&
              al_equal(al_string_downcase(al_str(al_head(rest))), ":when")) {
              return al_tail(rest);
            } else {
              return rest;
            }
          }();
          const auto pr = xa_sb_push_list_checked(exprs, (depth + int64_t{2}), stk, nn);
          return xa_sb_check_recv_cls(al_tail(cls), depth, al_head(pr), al_tail(pr), nm);
        }
      }
    }
  }
}

/// Validates typed `lambda`/`bind`/`mv-let` binders (bare symbols or 2-element `(sym Type)` pairs) under sandbox AST limits.
[[nodiscard]] AlVal xa_sb_check_lam_params(auto ps, auto depth, auto nodes) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(ps)) {
    return nodes;
  } else if (al_is_null(al_is_pair(ps))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p)) {
      return xa_sb_check_lam_params(al_tail(ps), depth, (nodes + int64_t{1}));
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_is_pair(al_tail(p)) &&
      al_is_null(al_tail(al_tail(p)))) {
      const auto nn = xa_sb_check_decl_loop(
        al_list(al_cons(al_nth(int64_t{1}, p), (depth + int64_t{2}))),
        (nodes + int64_t{1})
      );
      return xa_sb_check_lam_params(al_tail(ps), depth, nn);
    } else {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    }
  }
}

/// Validates typed `defun` parameters (including optional type expressions and refinement predicates) under
/// sandbox caps.
[[nodiscard]] AlVal xa_sb_check_typed_params(auto ps, auto depth, auto nodes) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(ps)) {
    return nodes;
  } else if (al_is_null(al_is_pair(ps))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p)) {
      return xa_sb_check_typed_params(al_tail(ps), depth, (nodes + int64_t{1}));
    } else if (al_is_pair(p) && al_is_sym(al_head(p)) && al_is_pair(al_tail(p))) {
      if (al_is_null(al_tail(al_tail(p)))) {
        const auto nn = xa_sb_check_decl_loop(
          al_list(al_cons(al_nth(int64_t{1}, p), (depth + int64_t{2}))),
          (nodes + int64_t{1})
        );
        return xa_sb_check_typed_params(al_tail(ps), depth, nn);
      } else if (al_is_null(al_tail(al_tail(al_tail(p))))) {
        const auto nn = xa_sb_check_decl_loop(
          al_list(al_cons(al_nth(int64_t{1}, p), (depth + int64_t{2}))),
          (nodes + int64_t{1})
        );
        const auto nn2 = xa_sb_ast_loop(
          al_list(al_cons(al_nth(int64_t{2}, p), (depth + int64_t{2}))),
          nn,
          int64_t{0}
        );
        return xa_sb_check_typed_params(al_tail(ps), depth, nn2);
      } else {
        throw std::runtime_error(al_str("Sandbox improper list in code position"));
      }
    } else {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    }
  }
}

/// Ensures sandboxed `data` declarations do not define ADT variants shadowing `xa-std-*` or `__xa_*` names.
[[nodiscard]] AlVal xa_sb_check_data_vars(auto vs) {
  if (al_is_null(vs)) {
    return true;
  } else if (al_is_null(al_is_pair(vs))) {
    throw std::runtime_error(al_str("Sandbox improper list in code position"));
  } else {
    const auto v = al_head(vs);
    const auto vn = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return al_str(v);
      } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
        return al_str(al_head(v));
      } else {
        return "";
      }
    }();
    if ((al_len(vn) > int64_t{0}) && al_truthy(xa_sb_std_or_int_name_p(vn))) {
      throw std::runtime_error(al_str("Sandbox forbids redefining stdlib/internal functions"));
    } else {
      return xa_sb_check_data_vars(al_tail(vs));
    }
  }
}

/// Per-special-form sandbox AST validator checking proper-list shapes, stdlib redefinition bans, and complexity caps.
[[nodiscard]] AlVal xa_sb_ast_form([[maybe_unused]] auto hd, auto hn, auto args, auto depth, auto rem, auto nodes, auto ormult) {
  if (al_equal(hn, "quote")) {
    if (al_is_null(al_is_pair(args)) || (!al_is_null(al_tail(args)))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto nn = xa_sb_check_quoted(al_head(args), (depth + int64_t{1}), nodes);
      return xa_sb_ast_loop(rem, nn, ormult);
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (al_is_null(al_is_pair(args)) || (!al_is_null(al_tail(args)))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto qpr = xa_sb_check_qq_loop(
        al_list(al_list(al_head(args), (depth + int64_t{1}), int64_t{0})),
        rem,
        (nodes + int64_t{1}),
        int64_t{0}
      );
      return xa_sb_ast_loop(al_head(qpr), al_tail(qpr), ormult);
    }
  } else if (al_equal(hn, "__xa_vec_lit")) {
    [[maybe_unused]] const auto _ok = xa_sb_check_proper_list(args, int64_t{4096});
    const auto nn = xa_sb_check_quoted(args, (depth + int64_t{1}), nodes);
    return xa_sb_ast_loop(rem, nn, ormult);
  } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
    if (al_is_null(al_is_pair(args))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto bpr = xa_sb_check_let_bnds(al_head(args), depth, rem, nodes);
      const auto pr = xa_sb_push_list_checked(al_tail(args), (depth + int64_t{1}), al_head(bpr), al_tail(bpr));
      return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
    }
  } else if (al_equal(hn, "cond")) {
    const auto pr = xa_sb_check_cond_cls(args, depth, rem, nodes);
    return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
  } else if (al_equal(hn, "case")) {
    if (al_is_null(al_is_pair(args))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto cpr = xa_sb_check_case_cls(
        al_tail(args),
        depth,
        al_cons(al_cons(al_head(args), (depth + int64_t{1})), rem),
        (nodes + int64_t{1})
      );
      return xa_sb_ast_loop(al_head(cpr), al_tail(cpr), ormult);
    }
  } else if (al_equal(hn, "match")) {
    if (al_is_null(al_is_pair(args))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto mpr = xa_sb_check_match_cls(
        al_tail(args),
        depth,
        al_cons(al_cons(al_head(args), (depth + int64_t{1})), rem),
        (nodes + int64_t{1}),
        ormult
      );
      return xa_sb_ast_loop(
        al_nth(int64_t{0}, mpr),
        al_nth(int64_t{1}, mpr),
        al_nth(int64_t{2}, mpr)
      );
    }
  } else if (al_equal(hn, "recv-match")) {
    const auto rpr = xa_sb_check_recv_cls(args, depth, rem, (nodes + int64_t{1}), ormult);
    return xa_sb_ast_loop(
      al_nth(int64_t{0}, rpr),
      al_nth(int64_t{1}, rpr),
      al_nth(int64_t{2}, rpr)
    );
  } else if (al_equal(hn, "lambda")) {
    if (al_is_null(al_is_pair(args))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto nn = xa_sb_check_lam_params(al_head(args), depth, nodes);
      const auto lh = xa_parse_lambda_hdr(args);
      const auto rn = [&]() -> AlVal {
        if (al_truthy(al_nth(int64_t{2}, lh))) {
          return xa_sb_check_decl_loop(
            al_list(al_cons(al_nth(int64_t{3}, lh), (depth + int64_t{1}))),
            nn
          );
        } else {
          return nn;
        }
      }();
      const auto pr = xa_sb_push_list_checked(al_nth(int64_t{4}, lh), (depth + int64_t{1}), rem, rn);
      return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
    }
  } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
    if (al_is_null(al_is_pair(args))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto nn = xa_sb_check_lam_params(al_head(args), depth, nodes);
      const auto pr = xa_sb_push_list_checked(al_tail(args), (depth + int64_t{1}), rem, nn);
      return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
    }
  } else if (al_equal(hn, "defun") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local")) {
    const auto fn0 = al_if(al_is_pair(args), [&]() { return xa_def_hdr_name(al_head(args)); }, [&]() { return nullptr; });
    if (al_is_null(al_is_pair(args)) || al_is_null(fn0) || al_is_null(al_is_pair(al_tail(args)))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else if (al_truthy(xa_sb_std_or_int_name_p(al_str(fn0)))) {
      throw std::runtime_error(al_str("Sandbox forbids redefining stdlib/internal functions"));
    } else {
      const auto hn0 = [&]() -> AlVal {
        if (al_is_pair(al_head(args))) {
          return xa_sb_check_decl_loop(
            al_list(al_cons(al_head(args), (depth + int64_t{1}))),
            (nodes + int64_t{1})
          );
        } else {
          return (nodes + int64_t{1});
        }
      }();
      const auto pn = xa_sb_check_typed_params(al_nth(int64_t{1}, args), depth, hn0);
      const auto rest = al_tail(al_tail(args));
      if (al_truthy(xa_defun_has_ret_p(rest))) {
        const auto rn = xa_sb_check_decl_loop(
          al_list(al_cons(al_nth(int64_t{1}, rest), (depth + int64_t{1}))),
          pn
        );
        const auto pr = xa_sb_push_list_checked(al_tail(al_tail(rest)), (depth + int64_t{1}), rem, rn);
        return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
      } else {
        const auto pr = xa_sb_push_list_checked(rest, (depth + int64_t{1}), rem, pn);
        return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
      }
    }
  } else if (al_equal(hn, "defvar")) {
    if (al_is_null(al_is_pair(args)) || al_is_null(al_is_sym(al_head(args)))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else if (al_truthy(xa_sb_std_or_int_name_p(al_str(al_head(args))))) {
      throw std::runtime_error(al_str("Sandbox forbids redefining stdlib/internal functions"));
    } else {
      const auto pr = xa_sb_push_list_checked(al_tail(args), (depth + int64_t{1}), rem, (nodes + int64_t{1}));
      return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
    }
  } else if (al_equal(hn, "defstruct") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type")) {
    if (al_is_null(al_is_pair(args)) ||
      (al_is_null(al_is_sym(al_head(args))) &&
        (!(al_is_pair(al_head(args)) && al_is_sym(al_head(al_head(args))))))) {
      throw std::runtime_error(al_str("Sandbox improper list in code position"));
    } else {
      const auto tn0 = al_if(al_is_sym(al_head(args)), [&]() { return al_head(args); }, [&]() { return al_head(al_head(args)); });
      if (al_truthy(xa_sb_std_or_int_name_p(al_str(tn0)))) {
        throw std::runtime_error(al_str("Sandbox forbids redefining stdlib/internal functions"));
      } else {
        [[maybe_unused]] const auto _dok = al_if(al_equal(hn, "data"), [&]() { return xa_sb_check_data_vars(al_tail(args)); }, [&]() { return true; });
        const auto dpr = xa_sb_push_list_checked(
          al_if(al_is_pair(al_head(args)), [&]() { return args; }, [&]() { return al_tail(args); }),
          (depth + int64_t{1}),
          nullptr,
          (nodes + int64_t{1})
        );
        const auto nn = xa_sb_check_decl_loop(al_head(dpr), al_tail(dpr));
        return xa_sb_ast_loop(rem, nn, ormult);
      }
    }
  } else {
    const auto pr = xa_sb_push_list_checked(args, (depth + int64_t{1}), rem, nodes);
    return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
  }
}

/// Explicit-stack sandbox AST validation driver enforcing max depth (128), max nodes (32,768), and match expansion caps.
[[nodiscard]] AlVal xa_sb_ast_loop(auto stk, auto nodes, auto ormult) {
  if (nodes > int64_t{32768}) {
    throw std::runtime_error(al_str("Sandbox AST node limit exceeded"));
  } else if (al_is_null(stk)) {
    return nodes;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto node = al_head(top);
    const auto depth = al_tail(top);
    if (depth > int64_t{128}) {
      throw std::runtime_error(al_str("Sandbox AST depth limit exceeded"));
    } else if (al_is_null(al_is_pair(node))) {
      return xa_sb_ast_loop(rem, nodes, ormult);
    } else {
      const auto hd = al_head(node);
      if (al_is_sym(hd)) {
        return xa_sb_ast_form(
          hd,
          al_string_downcase(al_str(hd)),
          al_tail(node),
          depth,
          rem,
          nodes,
          ormult
        );
      } else {
        const auto pr = xa_sb_push_list_checked(node, (depth + int64_t{1}), rem, nodes);
        return xa_sb_ast_loop(al_head(pr), al_tail(pr), ormult);
      }
    }
  }
}

/// Entry point validating raw user forms against all sandbox AST resource and redefinition invariants.
[[nodiscard]] AlVal xa_sb_validate_ast(auto forms) {
  const auto init = xa_sb_push_list_checked(forms, int64_t{0}, nullptr, int64_t{0});
  return xa_sb_ast_loop(al_head(init), al_tail(init), int64_t{0});
}

/// Pushes expressions tagged with lexical bound-var set and top-level flag onto the `--pure` syntax check stack.
[[nodiscard]] AlVal xa_pure_push_items(auto xs, auto bnd, auto istop, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_pure_push_items(
      al_tail(xs),
      bnd,
      istop,
      al_cons(al_list(al_head(xs), bnd, istop), stk)
    );
  }
}

/// Extracts parameter symbol names (from bare or typed specs) to extend lexical scope during `--pure` checking.
[[nodiscard]] AlVal xa_pure_param_names(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto sym0 = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
    const auto nacc = al_if(al_is_sym(sym0), [&]() { return al_cons(sym0, acc); }, [&]() { return acc; });
    return xa_pure_param_names(al_tail(ps), nacc);
  }
}

/// Queues parameter refinement predicates onto the `--pure` syntax check stack under the function's parameter scope.
[[nodiscard]] AlVal xa_pure_push_param_preds(auto ps, auto bnd, auto stk) {
  if (al_is_null(ps)) {
    return stk;
  } else {
    const auto p = al_head(ps);
    const auto ns = al_if((al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))), [&]() { return al_cons(al_list(al_nth(int64_t{2}, p), bnd, nullptr), stk); }, [&]() { return stk; });
    return xa_pure_push_param_preds(al_tail(ps), bnd, ns);
  }
}

/// Queues `let`/`par-let` initializer RHSs under outer scope and body forms under the extended lexical scope.
[[nodiscard]] AlVal xa_pure_push_let(auto bnds, auto bnd, auto body, auto stk, auto acc) {
  if (al_is_null(bnds)) {
    return xa_pure_push_items(body, xa_sym_set_add_list(acc, bnd), nullptr, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      const auto bv = xa_mac_bnd_var(b);
      const auto nacc = al_if(al_is_sym(bv), [&]() { return al_cons(bv, acc); }, [&]() { return acc; });
      return xa_pure_push_let(
        al_tail(bnds),
        bnd,
        body,
        al_cons(al_list(al_nth(int64_t{1}, b), bnd, nullptr), stk),
        nacc
      );
    } else {
      return xa_pure_push_let(al_tail(bnds), bnd, body, stk, acc);
    }
  }
}

/// Queues `let*` initializer RHSs sequentially with incrementally extended lexical scope before checking the body.
[[nodiscard]] AlVal xa_pure_push_letstar(auto bnds, auto bnd, auto body, auto stk) {
  if (al_is_null(bnds)) {
    return xa_pure_push_items(body, bnd, nullptr, stk);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      const auto bv = xa_mac_bnd_var(b);
      const auto nbnd = al_if(al_is_sym(bv), [&]() { return xa_avl_put(al_str(bv), true, bnd); }, [&]() { return bnd; });
      return xa_pure_push_letstar(
        al_tail(bnds),
        nbnd,
        body,
        al_cons(al_list(al_nth(int64_t{1}, b), bnd, nullptr), stk)
      );
    } else {
      return xa_pure_push_letstar(al_tail(bnds), bnd, body, stk);
    }
  }
}

/// Queues all test and body subforms of `cond` clauses onto the `--pure` syntax check stack.
[[nodiscard]] AlVal xa_pure_push_cond(auto cls, auto bnd, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto ns = al_if(al_is_pair(cl), [&]() { return xa_pure_push_items(cl, bnd, nullptr, stk); }, [&]() { return stk; });
    return xa_pure_push_cond(al_tail(cls), bnd, ns);
  }
}

/// Queues `case` clause body expressions for `--pure` syntax checking while skipping datum keys.
[[nodiscard]] AlVal xa_pure_push_case(auto cls, auto bnd, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    const auto ns = al_if(al_is_pair(cl), [&]() { return xa_pure_push_items(al_tail(cl), bnd, nullptr, stk); }, [&]() { return stk; });
    return xa_pure_push_case(al_tail(cls), bnd, ns);
  }
}

/// Queues `match`/`recv-match` clause guards, bodies, and `:after` timeouts with pattern-bound variables in scope.
[[nodiscard]] AlVal xa_pure_push_match(auto cls, auto bnd, auto isrecv, auto stk) {
  if (al_is_null(cls)) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_pure_push_match(al_tail(cls), bnd, isrecv, stk);
    } else {
      const auto pat = al_head(cl);
      const auto crest = al_tail(cl);
      if (al_truthy(isrecv) &&
        al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after")) {
        const auto s1 = al_if(al_is_pair(al_tail(pat)), [&]() { return al_cons(al_list(al_nth(int64_t{1}, pat), bnd, nullptr), stk); }, [&]() { return stk; });
        return xa_pure_push_match(
          al_tail(cls),
          bnd,
          isrecv,
          xa_pure_push_items(crest, bnd, nullptr, s1)
        );
      } else {
        const auto pvs = xa_mac_avl_vals_stk(
          al_list(xa_mac_pat_flat_vars_loop(al_list(pat), nullptr, nullptr, nullptr)),
          nullptr
        );
        const auto pbnd = xa_sym_set_add_list(pvs, bnd);
        const auto exprs = [&]() -> AlVal {
          if (al_is_pair(crest) &&
            al_is_sym(al_head(crest)) &&
            al_equal(al_string_downcase(al_str(al_head(crest))), ":when")) {
            return al_tail(crest);
          } else {
            return crest;
          }
        }();
        return xa_pure_push_match(
          al_tail(cls),
          bnd,
          isrecv,
          xa_pure_push_items(exprs, pbnd, nullptr, stk)
        );
      }
    }
  }
}

/// Recognizes declarative top-level forms (`import`, `export`, `struct`, `data`, internal metas) skipped by
/// `--pure` checking.
[[nodiscard]] AlVal xa_pure_top_skip_p(auto hn) {
  return (al_equal(hn, "import") ||
    al_equal(hn, "export") ||
    al_equal(hn, "extern-c") ||
    al_equal(hn, "export-c") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type") ||
    al_equal(hn, "__xa_struct_meta") ||
    al_equal(hn, "__xa_data_meta") ||
    al_equal(hn, "__xa_type_meta") ||
    al_equal(hn, "__xa_newtype_meta") ||
    al_equal(hn, "__xa_mod_priv_meta"));
}

/// Explicit-stack `--pure` syntax gate rejecting imperative forms (`defvar`, `setq`, `while`) and typed
/// `lambda`/`bind` params.
[[nodiscard]] AlVal xa_pure_syntax_loop(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_nth(int64_t{0}, it);
    const auto bnd = al_nth(int64_t{1}, it);
    const auto istop = al_nth(int64_t{2}, it);
    if (al_is_null(al_is_pair(expr))) {
      return xa_pure_syntax_loop(rem);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xa_pure_syntax_loop(xa_pure_push_items(expr, bnd, nullptr, rem));
      } else {
        const auto raw = al_str(hd);
        const auto hn = al_string_downcase(raw);
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_pure_syntax_loop(rem);
        } else if (al_equal(hn, "quasiquote")) {
          if (al_is_pair(args) && al_is_null(al_tail(args))) {
            return xa_pure_syntax_loop(al_cons(al_list(xa_qq_expand_args(args), bnd, nullptr), rem));
          } else {
            return xa_pure_syntax_loop(rem);
          }
        } else if (al_truthy(istop) && al_equal(hn, "defmacro")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args))))) {
            return xa_pure_syntax_loop(rem);
          } else {
            return xa_pure_syntax_loop(xa_pure_push_items(al_tail(al_tail(args)), bnd, nullptr, rem));
          }
        } else if (al_truthy(istop) && al_equal(hn, "module")) {
          if (al_is_pair(args) && al_is_pair(al_tail(args))) {
            return xa_pure_syntax_loop(xa_pure_push_items(al_tail(args), bnd, true, rem));
          } else {
            return xa_pure_syntax_loop(rem);
          }
        } else if (al_truthy(istop) && al_equal(hn, "__xa_mod_top")) {
          if (al_is_pair(args) && al_is_pair(al_tail(args))) {
            return xa_pure_syntax_loop(al_cons(al_list(al_nth(int64_t{1}, args), bnd, true), rem));
          } else {
            return xa_pure_syntax_loop(rem);
          }
        } else if (al_truthy(istop) && al_truthy(xa_pure_top_skip_p(hn))) {
          return xa_pure_syntax_loop(rem);
        } else if (al_equal(hn, "defvar")) {
          throw std::runtime_error(al_str("Pure error: Alien is strictly pure; defvar is not supported"));
        } else if (al_equal(hn, "setq")) {
          throw std::runtime_error(al_str("Pure error: Alien is strictly pure; setq is not supported"));
        } else if (al_equal(hn, "while")) {
          throw std::runtime_error(al_str("Pure error: Alien is strictly pure; while is not supported"));
        } else if (al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args))))) {
            return xa_pure_syntax_loop(rem);
          } else {
            const auto ps = al_nth(int64_t{1}, args);
            const auto fntps = [&]() -> AlVal {
              if (al_is_pair(al_head(args))) {
                return xa_str_list_to_avl(
                  al_nth(int64_t{2}, xa_parse_fn_hdr(al_head(args), "Function error")),
                  nullptr
                );
              } else {
                return nullptr;
              }
            }();
            const auto nbnd = xa_sym_set_add_list(xa_pure_param_names(ps, nullptr), bnd);
            const auto sig = xa_split_defun_sig(al_tail(al_tail(args)));
            const auto s1 = xa_pure_push_items(
              al_nth(int64_t{4}, sig),
              nbnd,
              nullptr,
              xa_pure_push_param_preds(ps, nbnd, rem)
            );
            const auto sp = al_if((al_truthy(al_head(sig)) && al_is_pair(al_nth(int64_t{1}, sig))), [&]() { return xa_split_ret_refinement_tp(al_nth(int64_t{1}, sig), nullptr, nullptr, fntps); }, [&]() { return al_cons(nullptr, nullptr); });
            const auto s2 = al_if(al_is_null(al_tail(sp)), [&]() { return s1; }, [&]() { return al_cons(al_list(al_tail(sp), xa_avl_put("result", true, nbnd), nullptr), s1); });
            return xa_pure_syntax_loop(s2);
          }
        } else if (al_equal(hn, "let") || al_equal(hn, "par-let")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_pure_syntax_loop(rem);
          } else if (al_truthy(xa_proper_list_p(al_head(args)))) {
            return xa_pure_syntax_loop(xa_pure_push_let(al_head(args), bnd, al_tail(args), rem, nullptr));
          } else {
            return xa_pure_syntax_loop(xa_pure_push_items(args, bnd, nullptr, rem));
          }
        } else if (al_equal(hn, "let*")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_pure_syntax_loop(rem);
          } else {
            return xa_pure_syntax_loop(xa_pure_push_letstar(al_head(args), bnd, al_tail(args), rem));
          }
        } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
          if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(al_tail(args)))) {
            return xa_pure_syntax_loop(rem);
          } else {
            const auto nbnd = xa_sym_set_add_list(xa_pure_param_names(xa_pure_id_chk(al_head(args)), nullptr), bnd);
            return xa_pure_syntax_loop(al_cons(al_list(al_nth(int64_t{1}, args), bnd, nullptr), xa_pure_push_items(al_tail(al_tail(args)), nbnd, nullptr, rem)));
          }
        } else if (al_equal(hn, "lambda")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_pure_syntax_loop(rem);
          } else {
            [[maybe_unused]] const auto _idok = xa_pure_id_chk(xa_ref_lam_strip_preds(al_head(args)));
            const auto lh = xa_parse_lambda_hdr(args);
            [[maybe_unused]] const auto _retok = [&]() -> AlVal {
              if (al_truthy(al_nth(int64_t{2}, lh)) &&
                al_truthy(xa_lam_ret_has_uniq_p(al_nth(int64_t{3}, lh)))) {
                throw std::runtime_error(al_str("Type error: uniqueness annotation ! is not supported in lambda return type"));
              } else {
                return true;
              }
            }();
            const auto nbnd = xa_sym_set_add_list(al_nth(int64_t{1}, lh), bnd);
            return xa_pure_syntax_loop(xa_pure_push_items(al_nth(int64_t{4}, lh), nbnd, nullptr, rem));
          }
        } else if (al_equal(hn, "cond")) {
          return xa_pure_syntax_loop(xa_pure_push_cond(args, bnd, rem));
        } else if (al_equal(hn, "case")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_pure_syntax_loop(rem);
          } else {
            return xa_pure_syntax_loop(al_cons(al_list(al_head(args), bnd, nullptr), xa_pure_push_case(al_tail(args), bnd, rem)));
          }
        } else if (al_equal(hn, "match")) {
          if (al_is_null(al_is_pair(args))) {
            return xa_pure_syntax_loop(rem);
          } else {
            return xa_pure_syntax_loop(al_cons(al_list(al_head(args), bnd, nullptr), xa_pure_push_match(al_tail(args), bnd, nullptr, rem)));
          }
        } else if (al_equal(hn, "recv-match")) {
          return xa_pure_syntax_loop(xa_pure_push_match(args, bnd, true, rem));
        } else {
          return xa_pure_syntax_loop(xa_pure_push_items(args, bnd, nullptr, rem));
        }
      }
    }
  }
}

/// Reports whether any binder in a `lambda`/`bind`/`mv-let` binder list carries a `(var Type)` annotation.
[[nodiscard]] AlVal xa_pure_typed_binder_p(auto ps) {
  if (al_is_pair(ps)) {
    if (al_is_pair(al_head(ps))) {
      return true;
    } else {
      return xa_pure_typed_binder_p(al_tail(ps));
    }
  } else {
    return nullptr;
  }
}

/// Tail-recursive validator for `lambda`/`bind`/`mv-let` binder lists accepting bare non-nil symbols or 2-elem `(sym Type)` without `!` unique types.
[[nodiscard]] AlVal xa_pure_id_chk_loop(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    throw std::runtime_error(al_str("Malformed lambda/bind parameter specification"));
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && al_is_null(al_is_null(p))) {
      return xa_pure_id_chk_loop(al_tail(ps));
    } else if (al_is_pair(p) &&
      al_truthy(xa_proper_list_p(p)) &&
      al_is_sym(al_head(p)) &&
      al_is_null(al_is_null(al_head(p))) &&
      al_is_pair(al_tail(p)) &&
      al_is_null(al_tail(al_tail(p)))) {
      if (al_truthy(xa_type_is_unique_p(al_nth(int64_t{1}, p)))) {
        throw std::runtime_error(al_str("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)"));
      } else {
        [[maybe_unused]] const auto _b = xa_bor_chk_lambda_param(al_nth(int64_t{1}, p));
        return xa_pure_id_chk_loop(al_tail(ps));
      }
    } else {
      throw std::runtime_error(al_str("Malformed lambda/bind parameter specification"));
    }
  }
}

/// Validates `lambda`/`bind`/`mv-let` binder lists, allowing optional 2-elem `(var Type)` annotations while rejecting `!` unique types and malformed binders.
[[nodiscard]] AlVal xa_pure_id_chk(auto ps) {
  [[maybe_unused]] const auto _ok = xa_pure_id_chk_loop(ps);
  return ps;
}

/// Post-alias-expansion twin of the `!` check in `xa-pure-id-chk-loop` for `lambda`/`bind`/`mv-let` binders, so a binder
/// typed through `(type UV (!vec i64))` is rejected at every optimization level (and on every target) with the same message.
[[nodiscard]] AlVal xa_chk_binder_uniq_loop(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return true;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_truthy(xa_type_is_unique_p(al_nth(int64_t{1}, al_head(ps))))) {
    throw std::runtime_error(al_str("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)"));
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    [[maybe_unused]] const auto _b = xa_bor_chk_lambda_param(al_nth(int64_t{1}, al_head(ps)));
    return xa_chk_binder_uniq_loop(al_tail(ps));
  } else {
    return xa_chk_binder_uniq_loop(al_tail(ps));
  }
}

/// Post-alias-expansion check rejecting `(values ...)` annotations on `lambda`/`bind`/`mv-let` binders even under
/// `--no-typecheck`.
[[nodiscard]] AlVal xa_chk_binder_not_values_loop(auto ps) {
  if (al_is_null(al_is_pair(ps))) {
    return true;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    [[maybe_unused]] const auto _ok = xa_chk_not_values_type(al_nth(int64_t{1}, al_head(ps)));
    return xa_chk_binder_not_values_loop(al_tail(ps));
  } else {
    return xa_chk_binder_not_values_loop(al_tail(ps));
  }
}

/// Post-alias-expansion validation for `lambda` headers: rejects `!` unique parameter or return annotations and
/// `(values ...)` parameter annotations uniformly across optimization levels and `--no-typecheck`.
[[nodiscard]] AlVal xa_chk_lam_hdr_types(auto lh) {
  const auto ps = al_nth(int64_t{0}, lh);
  [[maybe_unused]] const auto _uq = xa_chk_binder_uniq_loop(ps);
  [[maybe_unused]] const auto _nv = xa_chk_binder_not_values_loop(ps);
  if (al_truthy(al_nth(int64_t{2}, lh)) &&
    al_truthy(xa_lam_ret_has_uniq_p(al_nth(int64_t{3}, lh)))) {
    throw std::runtime_error(al_str("Type error: uniqueness annotation ! is not supported in lambda/bind"));
  } else if (al_truthy(al_nth(int64_t{2}, lh))) {
    return xa_bor_chk_not_here(al_nth(int64_t{3}, lh));
  } else {
    return true;
  }
}

/// Entry point verifying that all user forms obey Alien's pure-functional syntax subset (`--pure`).
[[nodiscard]] AlVal xa_check_pure_syntax(auto forms) {
  return xa_pure_syntax_loop(xa_pure_push_items(forms, nullptr, true, nullptr));
}

/// True when raw AST worklist `stk` holds a vector object, `__xa_vec_lit`, `__xa_qs`, or the empty symbol `||` (failing
/// closed to sandbox: quoted vectors compile as vectors, only quasiquote `__xa_qs` binders are admitted, and the sandbox
/// types `'||` as the singleton `sym:` that never widens to `sym`).
// local
[[nodiscard]] AlVal xa_fev_has_veclit_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_vec(x)) {
      return true;
    } else if (al_is_sym(x)) {
      const auto s = al_string_downcase(al_str(x));
      if (al_equal(s, "__xa_vec_lit") || al_equal(s, "__xa_qs") || al_equal(s, "")) {
        return true;
      } else {
        return xa_fev_has_veclit_p(rem);
      }
    } else if (al_is_pair(x)) {
      return xa_fev_has_veclit_p(al_cons(al_head(x), al_cons(al_tail(x), rem)));
    } else {
      return xa_fev_has_veclit_p(rem);
    }
  }
}

/// Verify a quasiquote template is structurally valid (and contains no vector literals) before calling `xa-qq-expand-args`.
// local
[[nodiscard]] AlVal xa_fev_qq_ok_p(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto d = al_tail(it);
    if (al_is_vec(e)) {
      return nullptr;
    } else if (!al_is_pair(e)) {
      return xa_fev_qq_ok_p(rem);
    } else {
      const auto hd = al_head(e);
      const auto tl = al_tail(e);
      if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
        return nullptr;
      } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "unquote")) {
        if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
          if (d == int64_t{0}) {
            return xa_fev_qq_ok_p(rem);
          } else {
            return xa_fev_qq_ok_p(al_cons(al_cons(al_head(tl), al_fx_sub(d, int64_t{1})), rem));
          }
        } else {
          return nullptr;
        }
      } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) {
        if (al_is_pair(tl) && al_is_null(al_tail(tl)) && (d > int64_t{0})) {
          return xa_fev_qq_ok_p(al_cons(al_cons(al_head(tl), al_fx_sub(d, int64_t{1})), rem));
        } else {
          return nullptr;
        }
      } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "quasiquote")) {
        if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
          return xa_fev_qq_ok_p(al_cons(al_cons(al_head(tl), al_fx_add(d, int64_t{1})), rem));
        } else {
          return nullptr;
        }
      } else if ((d == int64_t{0}) &&
        al_is_pair(hd) &&
        al_is_sym(al_head(hd)) &&
        al_equal(al_string_downcase(al_str(al_head(hd))), "unquote-splicing")) {
        if (al_is_pair(al_tail(hd)) && al_is_null(al_tail(al_tail(hd)))) {
          return xa_fev_qq_ok_p(al_cons(al_cons(tl, int64_t{0}), rem));
        } else {
          return nullptr;
        }
      } else {
        return xa_fev_qq_ok_p(al_cons(al_cons(hd, d), al_cons(al_cons(tl, d), rem)));
      }
    }
  }
}

/// Lower a `->>` pipeline `(x step1 ...)` into nested calls; returns `(t . lowered)` or `nil` on malformed step.
// local
[[nodiscard]] AlVal xa_fev_thread_loop(auto cur, auto steps) {
  if (al_is_null(steps)) {
    return al_cons(true, cur);
  } else {
    const auto st = al_head(steps);
    if (al_is_sym(st) && (!al_is_null(st)) && (!(al_eq(st, true)))) {
      return xa_fev_thread_loop(al_list(st, cur), al_tail(steps));
    } else if (al_is_pair(st) && (xa_fev_plen(st, int64_t{0}) >= int64_t{1})) {
      return xa_fev_thread_loop(xa_append_fast(st, al_list(cur)), al_tail(steps));
    } else {
      return nullptr;
    }
  }
}

/// True when `hn` is a supported direct-host builtin and `argc` matches its exact arity.
// local
[[nodiscard]] AlVal xa_fev_bi_arity_ok_p(auto hn, auto argc) {
  if (al_truthy(xa_str_in(hn, "list", "append", "cat", "string-append"))) {
    return true;
  } else if (al_truthy(xa_str_in(
    hn,
    "car",
    "cdr",
    "caar",
    "cadr",
    "cdar",
    "cddr",
    "reverse",
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "f64p",
    "vecp",
    "str",
    "symbol-to-string",
    "sym",
    "string-to-symbol",
    "string-downcase",
    "len",
    "length",
    "string-length",
    "bytes-concat",
    "bytes-byte",
    "bytes-u32",
    "format-sexp",
    "error",
    "__xam_spl",
    "xa-std-proper-list-p"
  ))) {
    return (argc == int64_t{1});
  } else if (al_truthy(xa_str_in(
    hn,
    "cons",
    "nth",
    "eq",
    "equal",
    "member",
    "assoc",
    "char-code-at",
    "at",
    "byte",
    "fx+",
    "fx-",
    "fx*",
    "fx/",
    "fxmod",
    "fx=",
    "fx<",
    "fx>",
    "fx<=",
    "fx>=",
    "-",
    "/",
    "mod",
    "=",
    "<",
    ">",
    "<=",
    ">=",
    "__xam_mg",
    "__xam_len",
    "__xam_drop"
  ))) {
    return (argc == int64_t{2});
  } else if (al_equal(hn, "+") || al_equal(hn, "*")) {
    return (argc >= int64_t{2});
  } else if (al_truthy(xa_str_in(hn, "sub", "substring", "string-find", "string-eq-at"))) {
    return (argc == int64_t{3});
  } else {
    return nullptr;
  }
}

/// True when every binding in a `let`/`let*` header is a plain `(sym init)` form (rejecting duplicate binders in `let`).
// local
[[nodiscard]] AlVal xa_fev_let_bnds_ok_p(auto bs, auto is_star, auto seen) {
  if (al_is_null(bs)) {
    return true;
  } else if (al_is_pair(bs) &&
    al_is_pair(al_head(bs)) &&
    (xa_fev_plen(al_head(bs), int64_t{0}) == int64_t{2}) &&
    al_is_sym(al_head(al_head(bs))) &&
    (!al_is_null(al_head(al_head(bs)))) &&
    (!(al_eq(al_head(al_head(bs)), true)))) {
    const auto bn = al_string_downcase(al_str(al_head(al_head(bs))));
    if ((al_truthy(xa_chk_bad_bind_p(bn, nullptr)) && (!(al_equal(bn, "__xa_qs")))) ||
      ((!al_truthy(is_star)) && al_has(seen, bn))) {
      return nullptr;
    } else {
      return xa_fev_let_bnds_ok_p(
        al_tail(bs),
        is_star,
        al_if(al_truthy(is_star), [&]() { return seen; }, [&]() { return al_put(seen, bn, true); })
      );
    }
  } else {
    return nullptr;
  }
}

/// Validate plain unannotated `lambda` parameter list into `(t . lowercase-symbols)`, or `nil` on invalid/duplicate params.
// local
[[nodiscard]] AlVal xa_fev_lam_params_ok(auto ps, auto seen, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_is_pair(ps) &&
    al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    (!(al_eq(al_head(ps), true)))) {
    const auto bn = al_string_downcase(al_str(al_head(ps)));
    if (al_equal(bn, "&rest") || al_truthy(xa_chk_bad_bind_p(bn, nullptr)) || al_has(seen, bn)) {
      return nullptr;
    } else {
      return xa_fev_lam_params_ok(al_tail(ps), al_put(seen, bn, true), al_cons(al_sym(bn), acc));
    }
  } else {
    return nullptr;
  }
}

/// Bind lowercase symbols `xs` into lowercase-string lexical scope map `lex` (allowing shadowing of outer names).
// local
[[nodiscard]] AlVal xa_fev_shadow_names(auto xs, auto lex) {
  if (al_is_null(xs)) {
    return lex;
  } else {
    return xa_fev_shadow_names(al_tail(xs), al_put(lex, al_str(al_head(xs)), true));
  }
}

/// Insert a list of lowercase variable names into lexical scope map `lex`, returning `nil` on duplicates.
// local
[[nodiscard]] AlVal xa_fev_put_names(auto xs, auto lex) {
  if (al_is_null(xs)) {
    return lex;
  } else if (al_has(lex, al_head(xs))) {
    return nullptr;
  } else {
    return xa_fev_put_names(al_tail(xs), al_put(lex, al_head(xs), true));
  }
}

/// Record one atomic `case` datum key into `seen`, returning `nil` on duplicate or unsupported key so the sandbox handles it.
// local
[[nodiscard]] AlVal xa_fev_case_add_atom(auto k, auto seen) {
  if (al_is_null(k) || al_is_pair(k) || al_is_vec(k)) {
    return nullptr;
  } else if (al_is_sym(k) || al_is_int(k) || al_is_f64(k) || al_is_str(k)) {
    const auto nk = al_if(al_is_sym(k), [&]() { return al_sym(al_string_downcase(al_str(k))); }, [&]() { return k; });
    if (al_has(seen, nk)) {
      return nullptr;
    } else {
      return al_put(seen, nk, true);
    }
  } else {
    return nullptr;
  }
}

/// Record a list of `case` datum keys into `seen`, returning updated `seen` or `nil` on duplicate/malformed key.
// local
[[nodiscard]] AlVal xa_fev_case_add_list(auto ks, auto seen) {
  if (al_is_null(ks)) {
    return seen;
  } else if (!al_is_pair(ks)) {
    return nullptr;
  } else {
    const auto s1 = xa_fev_case_add_atom(al_head(ks), seen);
    if (al_is_null(s1)) {
      return nullptr;
    } else {
      return xa_fev_case_add_list(al_tail(ks), s1);
    }
  }
}

/// Validate one `case` clause key spec (atom, proper key list, or last-only `t`/`else`) and update duplicate-key set `seen`.
// local
[[nodiscard]] AlVal xa_fev_case_key_add(auto k, auto is_last, auto seen) {
  if (al_is_null(k)) {
    return seen;
  } else if (al_is_sym(k) && (al_eq(k, true) || al_equal(al_string_downcase(al_str(k)), "else"))) {
    if (al_truthy(is_last)) {
      return seen;
    } else {
      return nullptr;
    }
  } else if (al_is_pair(k)) {
    return xa_fev_case_add_list(k, seen);
  } else {
    return xa_fev_case_add_atom(k, seen);
  }
}

/// Pre-pass one expression for the direct host macro evaluator, lowering `quasiquote` and `->>`, normalizing variable and
/// call-head symbols to lowercase interned symbols, and checking bindings, shadowing, and exact arities; returns `(t . expr)` or `nil`.
// local
[[nodiscard]] AlVal xa_fev_prep_ev(auto e, auto lex, auto harity, auto kstk) {
  if (al_is_null(e) || al_eq(e, true) || al_is_int(e) || al_is_f64(e) || al_is_str(e)) {
    return xa_fev_prep_co(e, harity, kstk);
  } else if (al_is_sym(e)) {
    const auto nm = al_string_downcase(al_str(e));
    if (al_has(lex, nm)) {
      return xa_fev_prep_co(al_sym(nm), harity, kstk);
    } else {
      return nullptr;
    }
  } else if (!al_is_pair(e)) {
    return nullptr;
  } else if ((!al_is_sym(al_head(e))) ||
    al_is_null(al_head(e)) ||
    (xa_fev_plen(e, int64_t{0}) < int64_t{1})) {
    return nullptr;
  } else {
    const auto args = al_tail(e);
    const auto hn = al_string_downcase(al_str(al_head(e)));
    const auto hd = al_sym(hn);
    if (al_equal(hn, "quote")) {
      if (al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        (!al_truthy(xa_fev_has_veclit_p(al_list(al_head(args)))))) {
        return xa_fev_prep_co(al_cons(al_sym("quote"), args), harity, kstk);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "quasiquote")) {
      if (al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_truthy(xa_fev_qq_ok_p(al_list(al_cons(al_head(args), int64_t{0}))))) {
        return xa_fev_prep_ev(xa_qq_expand_args(args), lex, harity, kstk);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "->>")) {
      if (al_is_pair(args)) {
        const auto th = xa_fev_thread_loop(al_head(args), al_tail(args));
        if (al_is_null(th)) {
          return nullptr;
        } else {
          return xa_fev_prep_ev(al_tail(th), lex, harity, kstk);
        }
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "if")) {
      const auto n = xa_fev_plen(args, int64_t{0});
      if ((n == int64_t{2}) || (n == int64_t{3})) {
        return xa_fev_prep_list(args, lex, harity, al_cons(al_list(int64_t{1}, hd), kstk));
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "and") || al_equal(hn, "or") || al_equal(hn, "progn")) {
      return xa_fev_prep_list(args, lex, harity, al_cons(al_list(int64_t{1}, hd), kstk));
    } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
      const auto is_st = al_equal(hn, "let*");
      if (al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xa_fev_let_bnds_ok_p(al_head(args), is_st, AlMap{}))) {
        return xa_fev_prep_bnds(
          al_head(args),
          nullptr,
          al_tail(args),
          hd,
          lex,
          lex,
          is_st,
          harity,
          kstk
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "cond")) {
      return xa_fev_prep_cond(args, nullptr, hd, lex, harity, kstk);
    } else if (al_equal(hn, "case")) {
      if (al_is_pair(args)) {
        return xa_fev_prep_ev(
          al_head(args),
          lex,
          harity,
          al_cons(al_list(int64_t{4}, hd, al_tail(args), lex), kstk)
        );
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "lambda")) {
      if (al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        (!(al_is_sym(al_nth(int64_t{1}, args)) &&
          al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, args))), "->")))) {
        const auto pr = xa_fev_lam_params_ok(al_head(args), AlMap{}, nullptr);
        if (al_is_null(pr)) {
          return nullptr;
        } else {
          const auto pnames = al_tail(pr);
          const auto body = al_tail(args);
          const auto b0 = al_if(al_is_null(al_tail(body)), [&]() { return al_head(body); }, [&]() { return al_cons(al_sym("progn"), body); });
          return xa_fev_prep_ev(
            b0,
            xa_fev_shadow_names(pnames, lex),
            harity,
            al_cons(al_list(int64_t{7}, hd, pnames), kstk)
          );
        }
      } else {
        return nullptr;
      }
    } else if (al_has(lex, hn)) {
      return xa_fev_prep_list(args, lex, harity, al_cons(al_list(int64_t{1}, hd), kstk));
    } else if (al_has(harity, hn)) {
      if (xa_fev_plen(args, int64_t{0}) == al_get(harity, hn)) {
        return xa_fev_prep_list(args, lex, harity, al_cons(al_list(int64_t{1}, hd), kstk));
      } else {
        return nullptr;
      }
    } else if (al_truthy(xa_fev_bi_arity_ok_p(hn, xa_fev_plen(args, int64_t{0})))) {
      return xa_fev_prep_list(args, lex, harity, al_cons(al_list(int64_t{1}, hd), kstk));
    } else {
      return nullptr;
    }
  }
}

/// Pre-pass a list of argument/body expressions under `lex` onto continuation stack `kstk`.
// local
[[nodiscard]] AlVal xa_fev_prep_list(auto xs, auto lex, auto harity, auto kstk) {
  if (al_is_null(xs)) {
    return xa_fev_prep_co(nullptr, harity, kstk);
  } else {
    return xa_fev_prep_ev(
      al_head(xs),
      lex,
      harity,
      al_cons(al_list(int64_t{0}, nullptr, al_tail(xs), lex), kstk)
    );
  }
}

/// Pre-pass `let`/`let*` binding initializers then body expressions tracking static lexical bindings.
// local
[[nodiscard]] AlVal xa_fev_prep_bnds(auto bs, auto done, auto body, auto hd, auto olex, auto blex, auto is_st, auto harity, auto kstk) {
  if (al_is_null(bs)) {
    return xa_fev_prep_list(
      body,
      blex,
      harity,
      al_cons(al_list(int64_t{2}, hd, al_reverse(done)), kstk)
    );
  } else {
    const auto b = al_head(bs);
    const auto bn = al_string_downcase(al_str(al_head(b)));
    const auto ilev = al_if(al_truthy(is_st), [&]() { return blex; }, [&]() { return olex; });
    return xa_fev_prep_ev(
      al_nth(int64_t{1}, b),
      ilev,
      harity,
      al_cons(al_list(
        int64_t{3},
        hd,
        al_sym(bn),
        done,
        al_tail(bs),
        body,
        olex,
        al_put(blex, bn, true),
        is_st
      ), kstk)
    );
  }
}

/// Pre-pass `cond` clauses validating non-empty clauses and honoring lexical shadowing of `else`.
// local
[[nodiscard]] AlVal xa_fev_prep_cond(auto cls, auto done, auto hd, auto lex, auto harity, auto kstk) {
  if (al_is_null(cls)) {
    return xa_fev_prep_co(al_cons(hd, al_reverse(done)), harity, kstk);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && (xa_fev_plen(cl, int64_t{0}) >= int64_t{1})) {
      const auto ct = al_head(cl);
      if (al_is_sym(ct) &&
        al_equal(al_string_downcase(al_str(ct)), "else") &&
        (!(al_has(lex, "else")))) {
        if (al_is_null(al_tail(cl))) {
          return nullptr;
        } else {
          return xa_fev_prep_list(
            al_tail(cl),
            lex,
            harity,
            al_cons(al_list(int64_t{1}, al_sym("else")), al_cons(al_list(int64_t{5}, hd, done, al_tail(cls), lex), kstk))
          );
        }
      } else {
        return xa_fev_prep_list(
          cl,
          lex,
          harity,
          al_cons(al_list(int64_t{5}, hd, done, al_tail(cls), lex), kstk)
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Pre-pass `case` clauses validating key specs (rejecting duplicates) and pre-passing clause body forms under `lex`.
// local
[[nodiscard]] AlVal xa_fev_prep_case(auto cls, auto done, auto hd, auto scrut, auto lex, auto harity, auto seen, auto kstk) {
  if (al_is_null(cls)) {
    return xa_fev_prep_co(al_cons(hd, al_cons(scrut, al_reverse(done))), harity, kstk);
  } else {
    const auto cl = al_head(cls);
    const auto rest = al_tail(cls);
    if (al_is_pair(cl) && (xa_fev_plen(cl, int64_t{0}) >= int64_t{2})) {
      const auto s1 = xa_fev_case_key_add(al_head(cl), al_is_null(rest), seen);
      if (al_is_null(s1)) {
        return nullptr;
      } else {
        return xa_fev_prep_list(
          al_tail(cl),
          lex,
          harity,
          al_cons(al_list(int64_t{6}, hd, scrut, al_head(cl), done, rest, lex, s1), kstk)
        );
      }
    } else {
      return nullptr;
    }
  }
}

/// Continuation dispatcher for `xa-fev-prep-ev`.
// local
[[nodiscard]] AlVal xa_fev_prep_co(auto val, auto harity, auto kstk) {
  if (al_is_null(kstk)) {
    return al_cons(true, val);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (k == int64_t{0}) {
      const auto nd = al_cons(val, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_fev_prep_co(al_reverse(nd), harity, rem);
      } else {
        return xa_fev_prep_ev(
          al_head(td),
          al_nth(int64_t{3}, fr),
          harity,
          al_cons(al_list(int64_t{0}, nd, al_tail(td), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (k == int64_t{1}) {
      return xa_fev_prep_co(al_cons(al_nth(int64_t{1}, fr), val), harity, rem);
    } else if (k == int64_t{2}) {
      return xa_fev_prep_co(
        al_cons(al_nth(int64_t{1}, fr), al_cons(al_nth(int64_t{2}, fr), val)),
        harity,
        rem
      );
    } else if (k == int64_t{3}) {
      return xa_fev_prep_bnds(
        al_nth(int64_t{4}, fr),
        al_cons(al_list(al_nth(int64_t{2}, fr), val), al_nth(int64_t{3}, fr)),
        al_nth(int64_t{5}, fr),
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{6}, fr),
        al_nth(int64_t{7}, fr),
        al_nth(int64_t{8}, fr),
        harity,
        rem
      );
    } else if (k == int64_t{4}) {
      return xa_fev_prep_case(
        al_nth(int64_t{2}, fr),
        nullptr,
        al_nth(int64_t{1}, fr),
        val,
        al_nth(int64_t{3}, fr),
        harity,
        AlMap{},
        rem
      );
    } else if (k == int64_t{5}) {
      return xa_fev_prep_cond(
        al_nth(int64_t{3}, fr),
        al_cons(val, al_nth(int64_t{2}, fr)),
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{4}, fr),
        harity,
        rem
      );
    } else if (k == int64_t{6}) {
      return xa_fev_prep_case(
        al_nth(int64_t{5}, fr),
        al_cons(al_cons(al_nth(int64_t{3}, fr), val), al_nth(int64_t{4}, fr)),
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_nth(int64_t{6}, fr),
        harity,
        al_nth(int64_t{7}, fr),
        rem
      );
    } else {
      return xa_fev_prep_co(
        al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val),
        harity,
        rem
      );
    }
  }
}

/// Wrap base type tag `ty` in `d` nested `(list-of ...)` constructors.
// local
[[nodiscard]] AlVal xa_fev_wrap_list_ty(auto ty, int64_t d) {
  if (d <= int64_t{0}) {
    return ty;
  } else {
    return xa_fev_wrap_list_ty(al_cons(al_sym("list-of"), ty), al_fx_sub(d, int64_t{1}));
  }
}

/// Tail-recursive parser for scalar/list or nested `(list T)` type annotations (up to depth 4), else `nil`.
// local
[[nodiscard]] AlVal xa_fev_scalar_ty_loop(auto rawt, int64_t d) {
  if (al_is_sym(rawt) && (!al_is_null(rawt))) {
    const auto s = al_string_downcase(al_str(rawt));
    if (al_equal(s, "i64") ||
      al_equal(s, "str") ||
      al_equal(s, "bool") ||
      al_equal(s, "sym") ||
      al_equal(s, "any") ||
      al_equal(s, "list")) {
      return xa_fev_wrap_list_ty(s, d);
    } else {
      return nullptr;
    }
  } else if ((d < int64_t{4}) &&
    al_is_pair(rawt) &&
    (xa_fev_plen(rawt, int64_t{0}) == int64_t{2}) &&
    al_is_sym(al_head(rawt)) &&
    al_equal(al_string_downcase(al_str(al_head(rawt))), "list")) {
    return xa_fev_scalar_ty_loop(al_nth(int64_t{1}, rawt), al_fx_add(d, int64_t{1}));
  } else {
    return nullptr;
  }
}

/// Normalize a simple scalar/list or nested `(list T)` type annotation to a tag, else `nil`.
// local
[[nodiscard]] AlVal xa_fev_scalar_ty(auto rawt) {
  return xa_fev_scalar_ty_loop(rawt, int64_t{0});
}

/// Parse helper parameter specs (bare symbols or 2-elem `(sym ScalarType)`) into `(names . tys)`, else `nil`.
// local
[[nodiscard]] AlVal xa_fev_parse_hparams(auto ps, auto nacc, auto tacc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(nacc), al_reverse(tacc));
  } else if (!al_is_pair(ps)) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) &&
      (!al_is_null(p)) &&
      (!(al_eq(p, true))) &&
      (!(al_equal(al_string_downcase(al_str(p)), "&rest")))) {
      const auto bn = al_string_downcase(al_str(p));
      if (al_truthy(xa_chk_bad_bind_p(bn, nullptr))) {
        return nullptr;
      } else {
        return xa_fev_parse_hparams(al_tail(ps), al_cons(bn, nacc), al_cons(nullptr, tacc));
      }
    } else if (al_is_pair(p) &&
      (xa_fev_plen(p, int64_t{0}) == int64_t{2}) &&
      al_is_sym(al_head(p)) &&
      (!al_is_null(al_head(p))) &&
      (!(al_eq(al_head(p), true)))) {
      const auto bn = al_string_downcase(al_str(al_head(p)));
      const auto ty = xa_fev_scalar_ty(al_nth(int64_t{1}, p));
      if (al_is_null(ty) || al_truthy(xa_chk_bad_bind_p(bn, nullptr))) {
        return nullptr;
      } else {
        return xa_fev_parse_hparams(al_tail(ps), al_cons(bn, nacc), al_cons(ty, tacc));
      }
    } else {
      return nullptr;
    }
  }
}

/// True when helper form head `hhd` is a type/data/struct declaration ignored unless its ops are actually called.
// local
[[nodiscard]] AlVal xa_fev_type_decl_p(auto hhd) {
  return (al_equal(hhd, "struct") ||
    al_equal(hhd, "defstruct") ||
    al_equal(hhd, "data") ||
    al_equal(hhd, "type"));
}

/// Collect eligible helper names and exact arities into `harity`, recording struct/data generated ops as `-1`
/// (so any call fails closed to sandbox) and returning `nil` on duplicate or malformed helpers.
// local
[[nodiscard]] AlVal xa_fev_collect_hnames(auto helpers, auto harity) {
  if (al_is_null(helpers) || al_is_null(harity)) {
    return harity;
  } else {
    const auto hf = al_head(helpers);
    if (al_is_pair(hf) && al_is_sym(al_head(hf))) {
      const auto hhd = al_string_downcase(al_str(al_head(hf)));
      if (al_truthy(xa_fev_type_decl_p(hhd))) {
        return xa_fev_collect_hnames(al_tail(helpers), xa_umac_fev_add_tdecl(hhd, hf, harity));
      } else if ((xa_fev_plen(hf, int64_t{0}) >= int64_t{4}) &&
        al_is_sym(al_nth(int64_t{1}, hf)) &&
        (!(al_is_null(al_nth(int64_t{1}, hf)))) &&
        (al_equal(hhd, "def") ||
          al_equal(hhd, "defun") ||
          al_equal(hhd, "def-") ||
          al_equal(hhd, "defun-local"))) {
        const auto hnm = al_string_downcase(al_str(al_nth(int64_t{1}, hf)));
        const auto np = xa_fev_plen(al_nth(int64_t{2}, hf), int64_t{0});
        if ((np < int64_t{0}) || al_has(harity, hnm)) {
          return nullptr;
        } else {
          return xa_fev_collect_hnames(al_tail(helpers), al_put(harity, hnm, np));
        }
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// True when any helper parameter type list contains an explicit non-nil type annotation.
// local
[[nodiscard]] AlVal xa_fev_any_ty_p(auto tys) {
  if (al_is_null(tys)) {
    return nullptr;
  } else if (!al_is_null(al_head(tys))) {
    return true;
  } else {
    return xa_fev_any_ty_p(al_tail(tys));
  }
}

/// Convert a list of lowercase string names to interned symbols for zero-alloc symbol-keyed `xa-fev-eval` envs.
// local
[[nodiscard]] AlVal xa_fev_strs_to_syms(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_fev_strs_to_syms(al_tail(xs), al_cons(al_sym(al_head(xs)), acc));
  }
}

/// Index eligible pure helpers into `(fn-map . has-typed-p)`, checking lexical scope, arity, and rejecting vector literals.
// local
[[nodiscard]] AlVal xa_fev_index_helpers(auto helpers, auto harity, auto fn_map, auto typed_p) {
  if (al_is_null(helpers)) {
    return al_cons(fn_map, typed_p);
  } else {
    const auto hf = al_head(helpers);
    const auto hhd = al_string_downcase(al_str(al_head(hf)));
    if (al_truthy(xa_fev_type_decl_p(hhd))) {
      return xa_fev_index_helpers(al_tail(helpers), harity, fn_map, typed_p);
    } else {
      const auto hnm = al_string_downcase(al_str(al_nth(int64_t{1}, hf)));
      const auto pinfo = xa_fev_parse_hparams(al_nth(int64_t{2}, hf), nullptr, nullptr);
      const auto lex0 = al_if(al_is_null(pinfo), [&]() { return nullptr; }, [&]() { return xa_fev_put_names(al_head(pinfo), AlMap{}); });
      const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(hf))));
      const auto cs = xa_split_defun_contracts(al_nth(int64_t{4}, sig), nullptr, nullptr, nullptr);
      const auto rty = al_if(al_truthy(al_head(sig)), [&]() { return xa_fev_scalar_ty(al_nth(int64_t{1}, sig)); }, [&]() { return al_sym("none"); });
      const auto body = al_nth(int64_t{4}, sig);
      if (al_is_null(lex0) ||
        al_is_null(rty) ||
        al_truthy(al_nth(int64_t{2}, sig)) ||
        al_truthy(xa_fev_has_veclit_p(body)) ||
        (!(al_is_null(al_nth(int64_t{0}, cs)))) ||
        (!(al_is_null(al_nth(int64_t{1}, cs)))) ||
        (!(al_is_null(al_nth(int64_t{2}, cs)))) ||
        al_is_null(body)) {
        return nullptr;
      } else {
        const auto b0 = al_if(al_is_null(al_tail(body)), [&]() { return al_head(body); }, [&]() { return al_cons(al_sym("progn"), body); });
        const auto bp = xa_fev_prep_ev(b0, lex0, harity, nullptr);
        if (al_is_null(bp)) {
          return nullptr;
        } else {
          const auto rty1 = al_if(al_eq(rty, al_sym("none")), [&]() { return nullptr; }, [&]() { return rty; });
          return xa_fev_index_helpers(
            al_tail(helpers),
            harity,
            al_put(fn_map, al_sym(hnm), al_list(xa_fev_strs_to_syms(al_head(pinfo), nullptr), al_tail(pinfo), rty1, al_tail(bp))),
            al_or(
              typed_p,
              [&]() -> AlVal {
                return al_or((!al_is_null(rty1)), [&]() -> AlVal { return xa_fev_any_ty_p(al_tail(pinfo)); });
              }
            )
          );
        }
      }
    }
  }
}

/// Lower symbolic names in a `defmacro` fixed parameter list to lowercase strings.
// local
[[nodiscard]] AlVal xa_fev_sym_names(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_fev_sym_names(al_tail(xs), al_cons(al_string_downcase(al_str(al_head(xs))), acc));
  }
}

/// Index eligible ready `defmacro` definitions into `mac-map`, rejecting empty macro names and vector literals.
// local
[[nodiscard]] AlVal xa_fev_index_macros(auto ready, auto harity, auto mac_map) {
  if (al_is_null(ready)) {
    return mac_map;
  } else {
    const auto mf = al_head(ready);
    const auto mname = al_string_downcase(al_str(al_nth(int64_t{1}, mf)));
    const auto ps = xa_umac_parse_params_loop(al_nth(int64_t{2}, mf), nullptr, nullptr, mname);
    const auto fixed = xa_fev_sym_names(al_head(ps), nullptr);
    const auto rname = al_if(al_is_null(al_tail(ps)), [&]() { return nullptr; }, [&]() { return al_string_downcase(al_str(al_tail(ps))); });
    const auto lex0 = xa_fev_put_names(
      fixed,
      al_if(al_is_null(rname), [&]() { return al_put(AlMap{}, "__xam_mid", true); }, [&]() { return al_put(al_put(AlMap{}, "__xam_mid", true), rname, true); })
    );
    const auto raw_body = al_tail(al_tail(al_tail(mf)));
    const auto b0 = al_if(al_is_null(al_tail(raw_body)), [&]() { return al_head(raw_body); }, [&]() { return al_cons(al_sym("progn"), raw_body); });
    const auto b1 = xa_umac_rw_gs_eval(b0, nullptr, int64_t{0}, nullptr);
    const auto bp = [&]() -> AlVal {
      if ((al_len(mname) == int64_t{0}) ||
        al_is_null(lex0) ||
        al_truthy(xa_fev_has_veclit_p(raw_body))) {
        return nullptr;
      } else {
        return xa_fev_prep_ev(b1, lex0, harity, nullptr);
      }
    }();
    if (al_is_null(bp)) {
      return nullptr;
    } else {
      return xa_fev_index_macros(
        al_tail(ready),
        harity,
        al_put(mac_map, mname, al_list(
          xa_fev_strs_to_syms(fixed, nullptr),
          al_if(al_is_null(rname), [&]() { return nullptr; }, [&]() { return al_sym(rname); }),
          xa_fev_plen(fixed, int64_t{0}),
          al_tail(bp)
        ))
      );
    }
  }
}

/// True when static type `act` is compatible with declared target type `exp` under Alien gradual typing.
/// True when static type `ty` is a `lambda` function descriptor `('fn arity . ret)`.
// local
[[nodiscard]] AlVal xa_fev_fn_ty_p(auto ty) {
  return (al_is_pair(ty) && al_eq(al_head(ty), al_sym("fn")));
}

/// Check whether actual static type `act` is compatible with expected `exp` (treating `"lam-p"` like `"any"` for builtins).
// local
[[nodiscard]] AlVal xa_fev_ty_compat_p(auto act, auto exp_) {
  if (al_is_null(exp_) ||
    al_equal(exp_, "any") ||
    al_equal(act, "any") ||
    al_equal(act, "lam-p") ||
    al_equal(act, "bot") ||
    al_equal(act, exp_)) {
    return true;
  } else if (al_equal(act, "nil") &&
    (al_equal(exp_, "bool") ||
      al_equal(exp_, "list") ||
      (al_is_pair(exp_) && al_eq(al_head(exp_), al_sym("list-of"))))) {
    return true;
  } else if (al_equal(act, "pair") && al_equal(exp_, "list")) {
    return true;
  } else if (al_is_pair(act) && al_eq(al_head(act), al_sym("list-of")) && al_equal(exp_, "list")) {
    return true;
  } else {
    return nullptr;
  }
}

/// Check helper-call argument types `atys` against `ptys`, rejecting unannotated lambda parameters (`"lam-p"`) into
/// concrete typed helper parameters so dead-branch call mismatches fall back to the sandbox compiler.
// local
[[nodiscard]] AlVal xa_fev_tchk_uargs_p(auto atys, auto ptys) {
  if (al_is_null(atys) && al_is_null(ptys)) {
    return true;
  } else if (al_is_null(atys) || al_is_null(ptys)) {
    return nullptr;
  } else if (al_equal(al_head(atys), "lam-p") &&
    (!al_is_null(al_head(ptys))) &&
    (!(al_equal(al_head(ptys), "any")))) {
    return nullptr;
  } else if (al_truthy(xa_fev_ty_compat_p(al_head(atys), al_head(ptys)))) {
    return xa_fev_tchk_uargs_p(al_tail(atys), al_tail(ptys));
  } else {
    return nullptr;
  }
}

/// Join two branch static types conservatively, preserving `"lam-p"` polymorphism taint as `"unk"` when mixed.
// local
[[nodiscard]] AlVal xa_fev_ty_join(auto t1, auto t2) {
  if (al_equal(t1, "bot")) {
    return t2;
  } else if (al_equal(t2, "bot")) {
    return t1;
  } else if (al_equal(t1, t2)) {
    return t1;
  } else if (al_equal(t1, "unk") ||
    al_equal(t2, "unk") ||
    al_equal(t1, "lam-p") ||
    al_equal(t2, "lam-p")) {
    return "unk";
  } else if ((al_equal(t1, "pair") ||
      al_equal(t1, "list") ||
      (al_is_pair(t1) && al_eq(al_head(t1), al_sym("list-of")))) &&
    (al_equal(t2, "pair") ||
      al_equal(t2, "list") ||
      (al_is_pair(t2) && al_eq(al_head(t2), al_sym("list-of"))))) {
    return "list";
  } else if (al_equal(t1, "nil") &&
    (al_equal(t2, "bool") ||
      al_equal(t2, "list") ||
      (al_is_pair(t2) && al_eq(al_head(t2), al_sym("list-of"))))) {
    return t2;
  } else if (al_equal(t2, "nil") &&
    (al_equal(t1, "bool") ||
      al_equal(t1, "list") ||
      (al_is_pair(t1) && al_eq(al_head(t1), al_sym("list-of"))))) {
    return t1;
  } else {
    return "any";
  }
}

/// Join a list of branch static types conservatively into `acc`.
// local
[[nodiscard]] AlVal xa_fev_ty_join_all(auto ts, auto acc) {
  if (al_is_null(ts)) {
    return acc;
  } else {
    return xa_fev_ty_join_all(al_tail(ts), xa_fev_ty_join(acc, al_head(ts)));
  }
}

/// Check every argument type in `atys` against helper parameter types `ptys`.
// local
[[nodiscard]] AlVal xa_fev_tchk_args_p(auto atys, auto ptys) {
  if (al_is_null(atys) && al_is_null(ptys)) {
    return true;
  } else if (al_is_null(atys) || al_is_null(ptys)) {
    return nullptr;
  } else if (al_truthy(xa_fev_ty_compat_p(al_head(atys), al_head(ptys)))) {
    return xa_fev_tchk_args_p(al_tail(atys), al_tail(ptys));
  } else {
    return nullptr;
  }
}

/// Check every argument type in `atys` against a uniform expected type `exp`.
// local
[[nodiscard]] AlVal xa_fev_tchk_all_p(auto atys, auto exp_) {
  if (al_is_null(atys)) {
    return true;
  } else if (al_truthy(xa_fev_ty_compat_p(al_head(atys), exp_))) {
    return xa_fev_tchk_all_p(al_tail(atys), exp_);
  } else {
    return nullptr;
  }
}

/// Static result type for list/pair accessors (`car`/`cdr`/`caar`/`cadr`/`cdar`/`cddr`) preserving `(list T)` element types
/// and tainting unannotated lambda parameters (`"lam-p"`) as `"unk"` so polymorphic dead-branch mismatches fall back.
// local
[[nodiscard]] AlVal xa_fev_bi_list_acc(auto hn, auto ty) {
  if (al_equal(ty, "lam-p")) {
    return "unk";
  } else if (al_equal(ty, "unk")) {
    return "unk";
  } else if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("list-of"))) {
    const auto el = al_tail(ty);
    if (al_equal(hn, "car") || al_equal(hn, "cadr")) {
      return el;
    } else if (al_equal(hn, "cdr") || al_equal(hn, "cddr")) {
      return ty;
    } else if (al_equal(hn, "caar")) {
      if (al_is_pair(el) && al_eq(al_head(el), al_sym("list-of"))) {
        return al_tail(el);
      } else if (al_equal(el, "any") || al_equal(el, "list") || al_equal(el, "pair") || al_equal(el, "bot")) {
        return "any";
      } else {
        return nullptr;
      }
    } else {
      if (al_is_pair(el) && al_eq(al_head(el), al_sym("list-of"))) {
        return el;
      } else if (al_equal(el, "any") || al_equal(el, "list") || al_equal(el, "pair") || al_equal(el, "bot")) {
        return "any";
      } else {
        return nullptr;
      }
    }
  } else if (al_equal(ty, "any") ||
    al_equal(ty, "list") ||
    al_equal(ty, "pair") ||
    al_equal(ty, "nil") ||
    al_equal(ty, "bot")) {
    return "any";
  } else {
    return nullptr;
  }
}

/// Static type check + result type for builtin `hn` applied to `atys`; returns type string or `nil` on mismatch.
// local
[[nodiscard]] AlVal xa_fev_bi_tchk(auto hn, auto atys) {
  if (al_equal(hn, "error")) {
    return "bot";
  } else if (al_truthy(xa_str_in(hn, "cat", "string-append", "string-downcase"))) {
    if (al_truthy(xa_fev_tchk_all_p(atys, "str"))) {
      return "str";
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "sub", "substring"))) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("str", "i64", "i64")))) {
      return "str";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "string-find")) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("str", "str", "i64")))) {
      return "i64";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "string-eq-at")) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("str", "i64", "str")))) {
      return "bool";
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "char-code-at", "byte"))) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("str", "i64")))) {
      return "i64";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "string-length")) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("str")))) {
      return "i64";
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "len", "length"))) {
    if (al_truthy(xa_fev_fn_ty_p(al_head(atys)))) {
      return nullptr;
    } else {
      return "i64";
    }
  } else if (al_equal(hn, "at")) {
    if ((!al_truthy(xa_fev_fn_ty_p(al_head(atys)))) &&
      al_truthy(xa_fev_ty_compat_p(al_nth(int64_t{1}, atys), "i64"))) {
      const auto a0 = al_head(atys);
      if (al_equal(a0, "str")) {
        return "i64";
      } else if (al_is_pair(a0) && al_eq(al_head(a0), al_sym("list-of"))) {
        return al_tail(a0);
      } else if (al_equal(a0, "unk") || al_equal(a0, "lam-p")) {
        return "unk";
      } else {
        return "any";
      }
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "str", "format-sexp"))) {
    return "str";
  } else if (al_equal(hn, "symbol-to-string")) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("sym")))) {
      return "str";
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "bytes-byte", "bytes-u32"))) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("i64")))) {
      return "str";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "bytes-concat")) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("list")))) {
      return "str";
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "sym", "string-to-symbol"))) {
    return "sym";
  } else if (al_truthy(xa_str_in(hn, "fx+", "fx-", "fx*", "fx/", "fxmod", "-", "/", "mod"))) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("i64", "i64")))) {
      return "i64";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "+") || al_equal(hn, "*")) {
    if (al_truthy(xa_fev_tchk_all_p(atys, "i64"))) {
      return "i64";
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "fx=", "fx<", "fx>", "fx<=", "fx>=", "=", "<", ">", "<=", ">="))) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("i64", "i64")))) {
      return "bool";
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(
    hn,
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "f64p",
    "vecp",
    "eq",
    "equal",
    "xa-std-proper-list-p"
  ))) {
    return "bool";
  } else if (al_equal(hn, "nth")) {
    if (al_truthy(xa_fev_ty_compat_p(al_head(atys), "i64"))) {
      const auto a1 = al_nth(int64_t{1}, atys);
      if (al_is_pair(a1) && al_eq(al_head(a1), al_sym("list-of"))) {
        return al_tail(a1);
      } else if (al_equal(a1, "unk") || al_equal(a1, "lam-p")) {
        return "unk";
      } else {
        return "any";
      }
    } else {
      return nullptr;
    }
  } else if (al_truthy(xa_str_in(hn, "car", "cdr", "caar", "cadr", "cdar", "cddr"))) {
    return xa_fev_bi_list_acc(hn, al_head(atys));
  } else if (al_equal(hn, "__xam_mg")) {
    if (al_truthy(xa_fev_tchk_args_p(atys, al_list("i64", "str")))) {
      return "sym";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "__xam_len")) {
    if (al_truthy(xa_fev_ty_compat_p(al_nth(int64_t{1}, atys), "i64"))) {
      return "i64";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "__xam_drop")) {
    if (al_truthy(xa_fev_ty_compat_p(al_head(atys), "i64"))) {
      return "any";
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "reverse")) {
    const auto a0 = al_head(atys);
    if (al_is_pair(a0) && al_eq(al_head(a0), al_sym("list-of"))) {
      return a0;
    } else {
      return "list";
    }
  } else if (al_equal(hn, "list")) {
    return "list";
  } else if (al_equal(hn, "cons")) {
    return "pair";
  } else {
    return "any";
  }
}

/// Tail-recursive conservative static type checker over pre-passed expressions (invoked only when typed helpers exist
/// so dead-branch call/return mismatches fall back cleanly to the sandbox compiler).
// local
[[nodiscard]] AlVal xa_fev_tchk_ev(auto e, auto tenv, auto fn_map, auto req, auto kstk) {
  if (al_is_null(e)) {
    return xa_fev_tchk_co("nil", fn_map, req, kstk);
  } else if (al_eq(e, true)) {
    return xa_fev_tchk_co("bool", fn_map, req, kstk);
  } else if (al_is_f64(e)) {
    return xa_fev_tchk_co("f64", fn_map, req, kstk);
  } else if (al_is_int(e)) {
    return xa_fev_tchk_co(
      [&]() -> AlVal {
        const auto d = xa_typ_int_lit_type(e);
        if (al_equal(d, int64_t{1})) {
          return "i64";
        } else if (al_equal(d, int64_t{0}) || al_equal(d, "i64b")) {
          return "any";
        } else {
          return "int";
        }
      }(),
      fn_map,
      req,
      kstk
    );
  } else if (al_is_str(e)) {
    return xa_fev_tchk_co("str", fn_map, req, kstk);
  } else if (al_is_sym(e)) {
    return xa_fev_tchk_co(
      [&]() -> AlVal {
        const auto v = al_get(tenv, e);
        if (al_is_null(v)) {
          return "any";
        } else {
          return v;
        }
      }(),
      fn_map,
      req,
      kstk
    );
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    if (al_eq(hd, al_sym("quote"))) {
      const auto q = al_head(args);
      return xa_fev_tchk_co(
        [&]() -> AlVal {
          if (al_is_pair(req) &&
            al_eq(al_head(req), al_sym("list-of")) &&
            (xa_fev_val_ty_fuel(q, req, int64_t{65536}) > int64_t{0})) {
            return req;
          } else if (al_is_null(q)) {
            return "nil";
          } else if (al_eq(q, true)) {
            return "bool";
          } else if (al_is_sym(q)) {
            return "sym";
          } else if (al_is_str(q)) {
            return "str";
          } else if (al_is_f64(q)) {
            return "f64";
          } else if (al_is_int(q)) {
            const auto d = xa_typ_int_lit_type(q);
            if (al_equal(d, int64_t{1})) {
              return "i64";
            } else if (al_equal(d, int64_t{0}) || al_equal(d, "i64b")) {
              return "any";
            } else {
              return "int";
            }
          } else if (al_is_pair(q)) {
            return "list";
          } else {
            return "any";
          }
        }(),
        fn_map,
        req,
        kstk
      );
    } else if (al_eq(hd, al_sym("lambda"))) {
      const auto pnames = al_head(args);
      const auto body = al_nth(int64_t{1}, args);
      return xa_fev_tchk_ev(
        body,
        xa_fev_tchk_lam_penv(pnames, tenv),
        fn_map,
        nullptr,
        al_cons(al_list(int64_t{12}, xa_fev_plen(pnames, int64_t{0}), req), kstk)
      );
    } else if (al_eq(hd, al_sym("if"))) {
      return xa_fev_tchk_ev(
        al_head(args),
        tenv,
        fn_map,
        nullptr,
        al_cons(al_list(
          int64_t{0},
          al_nth(int64_t{1}, args),
          al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
          tenv,
          req
        ), kstk)
      );
    } else if (al_eq(hd, al_sym("progn"))) {
      return xa_fev_tchk_seq(args, tenv, fn_map, req, kstk);
    } else if (al_eq(hd, al_sym("and")) || al_eq(hd, al_sym("or"))) {
      if (al_is_null(args)) {
        return xa_fev_tchk_co("bool", fn_map, req, kstk);
      } else {
        return xa_fev_tchk_list(
          args,
          tenv,
          fn_map,
          al_cons(al_list(int64_t{7}, al_eq(hd, al_sym("or")), req), kstk)
        );
      }
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*"))) {
      const auto bs = al_head(args);
      const auto body = al_tail(args);
      if (al_is_null(bs)) {
        return xa_fev_tchk_seq(body, tenv, fn_map, req, kstk);
      } else {
        return xa_fev_tchk_ev(
          al_nth(int64_t{1}, al_head(bs)),
          tenv,
          fn_map,
          nullptr,
          al_cons(al_list(
            int64_t{2},
            al_head(al_head(bs)),
            al_tail(bs),
            body,
            tenv,
            tenv,
            al_eq(hd, al_sym("let*")),
            req
          ), kstk)
        );
      }
    } else if (al_eq(hd, al_sym("cond"))) {
      if (al_is_null(args)) {
        return xa_fev_tchk_co("nil", fn_map, req, kstk);
      } else {
        return xa_fev_tchk_cond(args, "bot", nullptr, tenv, fn_map, req, kstk);
      }
    } else if (al_eq(hd, al_sym("case"))) {
      return xa_fev_tchk_ev(
        al_head(args),
        tenv,
        fn_map,
        nullptr,
        al_cons(al_list(int64_t{4}, al_tail(args), tenv, req), kstk)
      );
    } else if (al_has(tenv, hd)) {
      const auto tv = al_get(tenv, hd);
      if (al_equal(tv, "any") || al_equal(tv, "lam-p")) {
        if (al_is_null(args)) {
          return xa_fev_tchk_co("any", fn_map, req, kstk);
        } else {
          return xa_fev_tchk_list(args, tenv, fn_map, al_cons(al_list(int64_t{13}, "any", req), kstk));
        }
      } else if (al_is_pair(tv) &&
        al_eq(al_head(tv), al_sym("fn")) &&
        (al_head(al_tail(tv)) == xa_fev_plen(args, int64_t{0}))) {
        const auto rt0 = al_tail(al_tail(tv));
        const auto rt = al_if(al_equal(rt0, "lam-p"), [&]() { return "unk"; }, [&]() { return rt0; });
        if (al_is_null(args)) {
          return xa_fev_tchk_co(rt, fn_map, req, kstk);
        } else {
          return xa_fev_tchk_list(args, tenv, fn_map, al_cons(al_list(int64_t{13}, rt, req), kstk));
        }
      } else {
        return nullptr;
      }
    } else if (al_is_null(args)) {
      return xa_fev_tchk_call(hd, nullptr, fn_map, req, kstk);
    } else {
      return xa_fev_tchk_list(args, tenv, fn_map, al_cons(al_list(int64_t{6}, hd, req), kstk));
    }
  }
}

/// Type-check a sequence of body expressions, enforcing `req` only on the tail expression.
// local
[[nodiscard]] AlVal xa_fev_tchk_seq(auto xs, auto tenv, auto fn_map, auto req, auto kstk) {
  if (al_is_null(xs)) {
    return xa_fev_tchk_co("nil", fn_map, req, kstk);
  } else if (al_is_null(al_tail(xs))) {
    return xa_fev_tchk_ev(al_head(xs), tenv, fn_map, req, kstk);
  } else {
    return xa_fev_tchk_ev(
      al_head(xs),
      tenv,
      fn_map,
      nullptr,
      al_cons(al_list(int64_t{8}, al_tail(xs), tenv, req), kstk)
    );
  }
}

/// Type-check a list of expressions under `tenv`, delivering reversed types to `kstk`.
// local
[[nodiscard]] AlVal xa_fev_tchk_list(auto xs, auto tenv, auto fn_map, auto kstk) {
  if (al_is_null(xs)) {
    return xa_fev_tchk_co(nullptr, fn_map, nullptr, kstk);
  } else {
    return xa_fev_tchk_ev(
      al_head(xs),
      tenv,
      fn_map,
      nullptr,
      al_cons(al_list(int64_t{5}, nullptr, al_tail(xs), tenv), kstk)
    );
  }
}

/// Type-check `cond` clauses, checking each clause body against `req` and accounting for implicit nil fallthrough.
// local
[[nodiscard]] AlVal xa_fev_tchk_cond(auto cls, auto acc_ty, auto has_def, auto tenv, auto fn_map, auto req, auto kstk) {
  if (al_is_null(cls)) {
    if ((!al_truthy(has_def)) &&
      (!al_is_null(req)) &&
      (!(al_truthy(xa_fev_ty_compat_p("nil", req))))) {
      return nullptr;
    } else {
      return xa_fev_tchk_co(
        [&]() -> AlVal {
          if (al_truthy(has_def)) {
            if (al_equal(acc_ty, "bot")) {
              return "nil";
            } else {
              return acc_ty;
            }
          } else {
            return xa_fev_ty_join(acc_ty, "nil");
          }
        }(),
        fn_map,
        req,
        kstk
      );
    }
  } else {
    const auto cl = al_head(cls);
    const auto ct = al_head(cl);
    const auto cb = al_tail(cl);
    if (al_eq(ct, al_sym("else")) && (!(al_has(tenv, al_sym("else"))))) {
      return xa_fev_tchk_seq(
        cb,
        tenv,
        fn_map,
        req,
        al_cons(al_list(int64_t{3}, al_tail(cls), acc_ty, true, tenv, req), kstk)
      );
    } else {
      return xa_fev_tchk_ev(
        ct,
        tenv,
        fn_map,
        nullptr,
        al_cons(al_list(
          int64_t{9},
          cb,
          al_tail(cls),
          acc_ty,
          al_or(has_def, [&]() -> AlVal { return al_eq(ct, true); }),
          tenv,
          req
        ), kstk)
      );
    }
  }
}

/// Type-check `case` clause bodies against `req` and account for implicit nil fallthrough when no default clause exists.
// local
[[nodiscard]] AlVal xa_fev_tchk_case(auto cls, auto acc_ty, auto has_def, auto tenv, auto fn_map, auto req, auto kstk) {
  if (al_is_null(cls)) {
    if ((!al_truthy(has_def)) &&
      (!al_is_null(req)) &&
      (!(al_truthy(xa_fev_ty_compat_p("nil", req))))) {
      return nullptr;
    } else {
      return xa_fev_tchk_co(
        [&]() -> AlVal {
          if (al_truthy(has_def)) {
            if (al_equal(acc_ty, "bot")) {
              return "nil";
            } else {
              return acc_ty;
            }
          } else {
            return xa_fev_ty_join(acc_ty, "nil");
          }
        }(),
        fn_map,
        req,
        kstk
      );
    }
  } else {
    const auto cl = al_head(cls);
    const auto ck = al_head(cl);
    const auto def_p = al_or(
      has_def,
      [&]() -> AlVal {
        return (al_is_sym(ck) && (al_eq(ck, true) || al_equal(al_string_downcase(al_str(ck)), "else")));
      }
    );
    return xa_fev_tchk_seq(
      al_tail(cl),
      tenv,
      fn_map,
      req,
      al_cons(al_list(int64_t{10}, al_tail(cls), acc_ty, def_p, tenv, req), kstk)
    );
  }
}

/// Verify call `(hd . atys)` against helper signature or builtin table.
// local
[[nodiscard]] AlVal xa_fev_tchk_call(auto hd, auto atys, auto fn_map, auto req, auto kstk) {
  if (al_has(fn_map, hd)) {
    const auto hf = al_get(fn_map, hd);
    if (al_truthy(xa_fev_tchk_uargs_p(atys, al_nth(int64_t{1}, hf)))) {
      return xa_fev_tchk_co(
        [&]() -> AlVal {
          const auto rt = al_nth(int64_t{2}, hf);
          if (al_is_null(rt)) {
            const auto it = al_nth(int64_t{4}, hf);
            if (al_is_null(it)) {
              return "bot";
            } else {
              return it;
            }
          } else {
            return rt;
          }
        }(),
        fn_map,
        req,
        kstk
      );
    } else {
      return nullptr;
    }
  } else {
    const auto rt = xa_fev_bi_tchk(al_str(hd), atys);
    if (al_is_null(rt)) {
      return nullptr;
    } else {
      return xa_fev_tchk_co(rt, fn_map, req, kstk);
    }
  }
}

/// Continuation dispatcher for `xa-fev-tchk-ev`, failing closed (`nil`) on any type mismatch against `req`.
// local
[[nodiscard]] AlVal xa_fev_tchk_co(auto ty, auto fn_map, auto req, auto kstk) {
  if ((!al_is_null(req)) && (!(al_truthy(xa_fev_ty_compat_p(ty, req))))) {
    return nullptr;
  } else if (al_is_null(kstk)) {
    return ty;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (k == int64_t{0}) {
      return xa_fev_tchk_ev(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{3}, fr),
        fn_map,
        al_nth(int64_t{4}, fr),
        al_cons(al_list(
          int64_t{1},
          al_nth(int64_t{2}, fr),
          al_nth(int64_t{3}, fr),
          al_nth(int64_t{4}, fr)
        ), rem)
      );
    } else if (k == int64_t{1}) {
      return xa_fev_tchk_ev(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        fn_map,
        al_nth(int64_t{3}, fr),
        al_cons(al_list(int64_t{11}, ty, al_nth(int64_t{3}, fr)), rem)
      );
    } else if (k == int64_t{2}) {
      const auto is_st = al_nth(int64_t{6}, fr);
      const auto td = al_nth(int64_t{2}, fr);
      const auto nenv = al_put(al_nth(int64_t{5}, fr), al_nth(int64_t{1}, fr), ty);
      if (al_is_null(td)) {
        return xa_fev_tchk_seq(al_nth(int64_t{3}, fr), nenv, fn_map, al_nth(int64_t{7}, fr), rem);
      } else {
        return xa_fev_tchk_ev(
          al_nth(int64_t{1}, al_head(td)),
          al_if(al_truthy(is_st), [&]() { return nenv; }, [&]() { return al_nth(int64_t{4}, fr); }),
          fn_map,
          nullptr,
          al_cons(al_list(
            int64_t{2},
            al_head(al_head(td)),
            al_tail(td),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr),
            nenv,
            is_st,
            al_nth(int64_t{7}, fr)
          ), rem)
        );
      }
    } else if (k == int64_t{3}) {
      return xa_fev_tchk_cond(
        al_nth(int64_t{1}, fr),
        xa_fev_ty_join(al_nth(int64_t{2}, fr), ty),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        fn_map,
        al_nth(int64_t{5}, fr),
        rem
      );
    } else if (k == int64_t{4}) {
      return xa_fev_tchk_case(
        al_nth(int64_t{1}, fr),
        "bot",
        nullptr,
        al_nth(int64_t{2}, fr),
        fn_map,
        al_nth(int64_t{3}, fr),
        rem
      );
    } else if (k == int64_t{5}) {
      const auto nd = al_cons(ty, al_nth(int64_t{1}, fr));
      const auto td = al_nth(int64_t{2}, fr);
      if (al_is_null(td)) {
        return xa_fev_tchk_co(al_reverse(nd), fn_map, nullptr, rem);
      } else {
        return xa_fev_tchk_ev(
          al_head(td),
          al_nth(int64_t{3}, fr),
          fn_map,
          nullptr,
          al_cons(al_list(int64_t{5}, nd, al_tail(td), al_nth(int64_t{3}, fr)), rem)
        );
      }
    } else if (k == int64_t{6}) {
      return xa_fev_tchk_call(al_nth(int64_t{1}, fr), ty, fn_map, al_nth(int64_t{2}, fr), rem);
    } else if (k == int64_t{7}) {
      return xa_fev_tchk_co(
        [&]() -> AlVal {
          if (al_truthy(al_nth(int64_t{1}, fr))) {
            return xa_fev_ty_join_all(ty, "bot");
          } else if (al_equal(al_head(al_reverse(ty)), "bool")) {
            return "bool";
          } else {
            return "any";
          }
        }(),
        fn_map,
        al_nth(int64_t{2}, fr),
        rem
      );
    } else if (k == int64_t{8}) {
      return xa_fev_tchk_seq(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        fn_map,
        al_nth(int64_t{3}, fr),
        rem
      );
    } else if (k == int64_t{9}) {
      if (al_is_null(al_nth(int64_t{1}, fr))) {
        return xa_fev_tchk_cond(
          al_nth(int64_t{2}, fr),
          xa_fev_ty_join(al_nth(int64_t{3}, fr), ty),
          al_nth(int64_t{4}, fr),
          al_nth(int64_t{5}, fr),
          fn_map,
          al_nth(int64_t{6}, fr),
          rem
        );
      } else {
        return xa_fev_tchk_seq(
          al_nth(int64_t{1}, fr),
          al_nth(int64_t{5}, fr),
          fn_map,
          al_nth(int64_t{6}, fr),
          al_cons(al_list(
            int64_t{3},
            al_nth(int64_t{2}, fr),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr),
            al_nth(int64_t{6}, fr)
          ), rem)
        );
      }
    } else if (k == int64_t{10}) {
      return xa_fev_tchk_case(
        al_nth(int64_t{1}, fr),
        xa_fev_ty_join(al_nth(int64_t{2}, fr), ty),
        al_nth(int64_t{3}, fr),
        al_nth(int64_t{4}, fr),
        fn_map,
        al_nth(int64_t{5}, fr),
        rem
      );
    } else if (k == int64_t{11}) {
      return xa_fev_tchk_co(
        xa_fev_ty_join(al_nth(int64_t{1}, fr), ty),
        fn_map,
        al_nth(int64_t{2}, fr),
        rem
      );
    } else if (k == int64_t{12}) {
      return xa_fev_tchk_co(
        al_cons(al_sym("fn"), al_cons(al_nth(int64_t{1}, fr), ty)),
        fn_map,
        al_nth(int64_t{2}, fr),
        rem
      );
    } else {
      return xa_fev_tchk_co(al_nth(int64_t{1}, fr), fn_map, al_nth(int64_t{2}, fr), rem);
    }
  }
}

/// Bind unannotated `lambda` parameters to `"lam-p"` in `tenv` so typed user helper calls on them fall back cleanly.
// local
[[nodiscard]] AlVal xa_fev_tchk_lam_penv(auto pnames, auto env) {
  if (al_is_null(pnames)) {
    return env;
  } else {
    return xa_fev_tchk_lam_penv(al_tail(pnames), al_put(env, al_head(pnames), "lam-p"));
  }
}

/// Push every element of list `xs` onto stack `stk` (elements only, never list tails).
// local
[[nodiscard]] AlVal xa_fev_push_elems(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xa_fev_push_elems(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return stk;
  }
}

/// True when any non-quoted subexpression in element stack `stk` is a `(lambda ...)` form.
// local
[[nodiscard]] AlVal xa_fev_expr_has_lam_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(e)) {
      return xa_fev_expr_has_lam_p(rem);
    } else if (al_eq(al_head(e), al_sym("quote"))) {
      return xa_fev_expr_has_lam_p(rem);
    } else if (al_eq(al_head(e), al_sym("lambda"))) {
      return true;
    } else {
      return xa_fev_expr_has_lam_p(xa_fev_push_elems(e, rem));
    }
  }
}

/// True when any indexed helper or macro body contains a `(lambda ...)` form.
// local
[[nodiscard]] AlVal xa_fev_env_has_lam_p(auto fks, auto fn_map, auto mks, auto mac_map) {
  if (al_is_pair(fks)) {
    if (al_truthy(xa_fev_expr_has_lam_p(al_list(al_nth(int64_t{3}, al_get(fn_map, al_head(fks))))))) {
      return true;
    } else {
      return xa_fev_env_has_lam_p(al_tail(fks), fn_map, mks, mac_map);
    }
  } else if (al_is_pair(mks)) {
    if (al_truthy(xa_fev_expr_has_lam_p(al_list(al_nth(int64_t{3}, al_get(mac_map, al_head(mks))))))) {
      return true;
    } else {
      return xa_fev_env_has_lam_p(nullptr, fn_map, al_tail(mks), mac_map);
    }
  } else {
    return nullptr;
  }
}

/// Build initial parameter type map for `xa-fev-tchk-ev`.
// local
[[nodiscard]] AlVal xa_fev_tchk_penv(auto pnames, auto ptys, auto env) {
  if (al_is_null(pnames)) {
    return env;
  } else {
    return xa_fev_tchk_penv(
      al_tail(pnames),
      al_if(al_is_null(ptys), [&]() { return nullptr; }, [&]() { return al_tail(ptys); }),
      al_put(env, al_head(pnames), al_if((al_is_null(ptys) || al_is_null(al_head(ptys))), [&]() { return "any"; }, [&]() { return al_head(ptys); }))
    );
  }
}

/// Type-check every indexed helper body in `fn-map`.
// local
[[nodiscard]] AlVal xa_fev_tchk_helpers(auto ks, auto fn_map) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto hf = al_get(fn_map, al_head(ks));
    const auto tenv = xa_fev_tchk_penv(al_nth(int64_t{0}, hf), al_nth(int64_t{1}, hf), AlMap{});
    if (al_is_null(xa_fev_tchk_ev(al_nth(int64_t{3}, hf), tenv, fn_map, al_nth(int64_t{2}, hf), nullptr))) {
      return nullptr;
    } else {
      return xa_fev_tchk_helpers(al_tail(ks), fn_map);
    }
  }
}

/// Type-check every indexed macro body in `mac-map` against `fn-map`.
// local
[[nodiscard]] AlVal xa_fev_tchk_macros(auto ks, auto mac_map, auto fn_map) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto mf = al_get(mac_map, al_head(ks));
    const auto t0 = al_put(AlMap{}, al_sym("__xam_mid"), "i64");
    const auto t1 = al_if(al_is_null(al_nth(int64_t{1}, mf)), [&]() { return t0; }, [&]() { return al_put(t0, al_nth(int64_t{1}, mf), "list"); });
    const auto tenv = xa_fev_tchk_penv(al_nth(int64_t{0}, mf), nullptr, t1);
    if (al_is_null(xa_fev_tchk_ev(al_nth(int64_t{3}, mf), tenv, fn_map, nullptr, nullptr))) {
      return nullptr;
    } else {
      return xa_fev_tchk_macros(al_tail(ks), mac_map, fn_map);
    }
  }
}

/// One untyped-helper inference pass: slot 4 := body type under `src` (`unk` on error; uninferred callees read `bot`).
// local
[[nodiscard]] AlVal xa_fev_infer_pass(auto ks, auto src, auto fm, auto chg) {
  if (al_is_null(ks)) {
    return al_cons(fm, chg);
  } else {
    const auto hf = al_get(src, al_head(ks));
    const auto ty = [&]() -> AlVal {
      if (al_is_null(al_nth(int64_t{2}, hf))) {
        return xa_fev_tchk_ev(
          al_nth(int64_t{3}, hf),
          xa_fev_tchk_penv(al_nth(int64_t{0}, hf), al_nth(int64_t{1}, hf), AlMap{}),
          src,
          nullptr,
          nullptr
        );
      } else {
        return true;
      }
    }();
    const auto it = al_if(al_is_null(ty), [&]() { return "unk"; }, [&]() { return ty; });
    if (al_eq(ty, true)) {
      return xa_fev_infer_pass(al_tail(ks), src, fm, chg);
    } else {
      return xa_fev_infer_pass(
        al_tail(ks),
        src,
        al_put(fm, al_head(ks), al_list(
          al_nth(int64_t{0}, hf),
          al_nth(int64_t{1}, hf),
          nullptr,
          al_nth(int64_t{3}, hf),
          it
        )),
        al_or(chg, [&]() -> AlVal { return (!(al_equal(it, al_nth(int64_t{4}, hf)))); })
      );
    }
  }
}

/// Infer untyped helper result types (the sandbox compiler infers them) to a fixpoint within `n` passes, else `nil`.
// local
[[nodiscard]] AlVal xa_fev_infer_rtys(auto fm, auto n) {
  const auto r = xa_fev_infer_pass(al_map_keys(fm), fm, fm, nullptr);
  if (!al_truthy(al_tail(r))) {
    return al_head(r);
  } else if (n > int64_t{0}) {
    return xa_fev_infer_rtys(al_head(r), al_fx_sub(n, int64_t{1}));
  } else {
    return nullptr;
  }
}

/// Build `(fn-map . mac-map)` for direct host macro evaluation when no builtins are shadowed, all ready macros and
/// helpers lie inside the pure Stage-0 subset, and static checks pass; returns `nil` to fall back to sandbox JIT.
[[nodiscard]] AlVal xa_fev_build_env(auto ready, auto helpers, auto forms) {
  if (!(al_is_null(xa_prep_shadow_names(forms, nullptr)))) {
    return nullptr;
  } else {
    const auto hset = xa_fev_collect_hnames(helpers, AlMap{});
    if (al_is_null(hset)) {
      return nullptr;
    } else {
      const auto hres = xa_fev_index_helpers(helpers, hset, AlMap{}, nullptr);
      if (al_is_null(hres)) {
        return nullptr;
      } else {
        const auto typed_p = al_tail(hres);
        const auto fn_map = al_if(al_truthy(typed_p), [&]() { return xa_fev_infer_rtys(al_head(hres), int64_t{6}); }, [&]() { return al_head(hres); });
        const auto mac_map = xa_fev_index_macros(ready, hset, AlMap{});
        if (al_is_null(fn_map) || al_is_null(mac_map)) {
          return nullptr;
        } else if ((al_truthy(typed_p) ||
            al_truthy(xa_fev_env_has_lam_p(al_map_keys(fn_map), fn_map, al_map_keys(mac_map), mac_map))) &&
          (al_is_null(xa_fev_tchk_helpers(al_map_keys(fn_map), fn_map)) ||
            al_is_null(xa_fev_tchk_macros(al_map_keys(mac_map), mac_map, fn_map)))) {
          return nullptr;
        } else {
          return al_cons(fn_map, mac_map);
        }
      }
    }
  }
}

/// Iterative fuel-charged runtime value guard supporting scalar, `list`, and nested `(list-of T)` specs; returns remaining fuel or -1.
// local
[[nodiscard]] AlVal xa_fev_val_ty_stk(auto stk, auto fuel) {
  if (fuel <= int64_t{0}) {
    return int64_t{-1};
  } else if (al_is_null(stk)) {
    return fuel;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto v = al_head(it);
    const auto ty = al_tail(it);
    if (al_is_null(ty) || al_equal(ty, "any")) {
      return xa_fev_val_ty_stk(rem, fuel);
    } else if (al_equal(ty, "bool")) {
      if (al_is_null(v) || al_eq(v, true)) {
        return xa_fev_val_ty_stk(rem, fuel);
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(ty, "i64")) {
      if (al_is_int(v) && (!al_is_f64(v)) && al_truthy(xa_fixnum_fits(v))) {
        return xa_fev_val_ty_stk(rem, fuel);
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(ty, "str")) {
      if (al_is_str(v)) {
        return xa_fev_val_ty_stk(rem, fuel);
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(ty, "sym")) {
      if (al_is_sym(v)) {
        return xa_fev_val_ty_stk(rem, fuel);
      } else {
        return int64_t{-1};
      }
    } else if (al_equal(ty, "list")) {
      const auto pl = xa_fev_plen_lim(v, int64_t{0}, fuel);
      if (pl >= int64_t{0}) {
        return xa_fev_val_ty_stk(rem, al_fx_sub(fuel, al_fx_add(pl, int64_t{1})));
      } else {
        return int64_t{-1};
      }
    } else if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("list-of"))) {
      if (al_is_null(v)) {
        return xa_fev_val_ty_stk(rem, al_fx_sub(fuel, int64_t{1}));
      } else if (al_is_pair(v)) {
        return xa_fev_val_ty_stk(
          al_cons(al_cons(al_head(v), al_tail(ty)), al_cons(al_cons(al_tail(v), ty), rem)),
          al_fx_sub(fuel, int64_t{1})
        );
      } else {
        return int64_t{-1};
      }
    } else {
      return int64_t{-1};
    }
  }
}

/// Check whether runtime value `v` satisfies scalar/list/`(list T)` guard `ty`, charging fuel; returns remaining fuel or -1.
// local
[[nodiscard]] AlVal xa_fev_val_ty_fuel(auto v, auto ty, auto fuel) {
  if (al_is_null(ty) || al_equal(ty, "any")) {
    return fuel;
  } else if (al_is_pair(ty)) {
    return xa_fev_val_ty_stk(al_list(al_cons(v, ty)), fuel);
  } else if (al_equal(ty, "bool")) {
    if (al_is_null(v) || al_eq(v, true)) {
      return fuel;
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(ty, "i64")) {
    if (al_is_int(v) && (!al_is_f64(v)) && al_truthy(xa_fixnum_fits(v))) {
      return fuel;
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(ty, "str")) {
    if (al_is_str(v)) {
      return fuel;
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(ty, "sym")) {
    if (al_is_sym(v)) {
      return fuel;
    } else {
      return int64_t{-1};
    }
  } else if (al_equal(ty, "list")) {
    const auto pl = xa_fev_plen_lim(v, int64_t{0}, fuel);
    if (pl >= int64_t{0}) {
      return al_fx_sub(fuel, al_fx_add(pl, int64_t{1}));
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Fast pointer-`eq` lookup of interned symbol `sy` in alist `env`, returning the `(sy . val)` cell or `nil`.
// local
[[nodiscard]] AlVal xa_fev_env_find(auto sy, auto env) {
  if (al_is_null(env)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(env)), sy)) {
    return al_head(env);
  } else {
    return xa_fev_env_find(sy, al_tail(env));
  }
}

/// Bind helper arguments `vals` to `pnames` checking scalar/list guards and charging fuel; returns `(cons env rem-fuel)` or `nil`.
// local
[[nodiscard]] AlVal xa_fev_bind_hargs(auto pnames, auto ptys, auto vals, auto env, auto fuel) {
  if (al_is_null(pnames) && al_is_null(vals)) {
    return al_cons(env, fuel);
  } else if (al_is_null(pnames) || al_is_null(vals)) {
    return nullptr;
  } else {
    const auto f1 = xa_fev_val_ty_fuel(al_head(vals), al_head(ptys), fuel);
    if (f1 <= int64_t{0}) {
      return nullptr;
    } else {
      return xa_fev_bind_hargs(
        al_tail(pnames),
        al_tail(ptys),
        al_tail(vals),
        al_cons(al_cons(al_head(pnames), al_head(vals)), env),
        f1
      );
    }
  }
}

/// Bind macro call arguments `args` against `(fixed-names rest-name)` plus `__xam_mid`, returning alist env or `'bad` on arity error.
// local
[[nodiscard]] AlVal xa_fev_bind_margs(auto fixed, auto rest_name, auto args, auto env) {
  if (al_is_null(fixed)) {
    if (!al_is_null(rest_name)) {
      return al_cons(al_cons(rest_name, args), env);
    } else if (al_is_null(args)) {
      return env;
    } else {
      return al_sym("bad");
    }
  } else if (al_is_null(al_is_pair(args))) {
    return al_sym("bad");
  } else {
    return xa_fev_bind_margs(
      al_tail(fixed),
      rest_name,
      al_tail(args),
      al_cons(al_cons(al_head(fixed), al_head(args)), env)
    );
  }
}

/// Fuel-charged `case` key match: returns `(list t matched-bool rem-fuel)` or `nil` on fuel exhaustion (NEVER silently returns miss!).
// local
[[nodiscard]] AlVal xa_fev_case_match(auto k, auto v, auto fuel) {
  if (fuel <= int64_t{0}) {
    return nullptr;
  } else if (al_is_null(k)) {
    return al_list(true, nullptr, al_fx_sub(fuel, int64_t{1}));
  } else if (al_is_sym(k) && (al_eq(k, true) || al_equal(al_string_downcase(al_str(k)), "else"))) {
    return al_list(true, true, al_fx_sub(fuel, int64_t{1}));
  } else if (al_is_pair(k)) {
    const auto m = xa_fev_safe_member(v, k, fuel);
    if (al_is_null(m)) {
      return nullptr;
    } else {
      return al_list(true, (!(al_is_null(al_nth(int64_t{1}, m)))), al_nth(int64_t{2}, m));
    }
  } else {
    return xa_fev_safe_equal(al_list(al_cons(k, v)), fuel);
  }
}

/// Dispatch a `case` scrutinee value `v` against `clauses` in the CESK evaluator, bailing to sandbox on fuel exhaustion.
// local
[[nodiscard]] AlVal xa_fev_case_step(auto v, auto cls, auto env, auto fn_map, auto fuel, auto mem, auto depth, auto kstk) {
  if (al_is_null(cls)) {
    return xa_fev_co(nullptr, fn_map, fuel, mem, depth, kstk);
  } else {
    const auto cl = al_head(cls);
    const auto mr = xa_fev_case_match(al_head(cl), v, fuel);
    if (al_is_null(mr)) {
      return nullptr;
    } else if (al_truthy(al_nth(int64_t{1}, mr))) {
      return xa_fev_eval_seq(al_tail(cl), env, fn_map, al_nth(int64_t{2}, mr), mem, depth, kstk);
    } else {
      return xa_fev_case_step(v, al_tail(cls), env, fn_map, al_nth(int64_t{2}, mr), mem, depth, kstk);
    }
  }
}

/// Evaluate a non-empty sequence of body expressions in tail position (only the last expression is in tail position).
// local
[[nodiscard]] AlVal xa_fev_eval_seq(auto xs, auto env, auto fn_map, auto fuel, auto mem, auto depth, auto kstk) {
  if (al_is_null(xs)) {
    return xa_fev_co(nullptr, fn_map, fuel, mem, depth, kstk);
  } else if (al_is_null(al_tail(xs))) {
    return xa_fev_eval(al_head(xs), env, fn_map, fuel, mem, depth, kstk);
  } else {
    return xa_fev_eval(
      al_head(xs),
      env,
      fn_map,
      fuel,
      mem,
      depth,
      al_cons(al_list(int64_t{4}, al_tail(xs), env), kstk)
    );
  }
}

/// Tail-recursive fuel- and memory-bounded CESK expression evaluator for pure Stage-0 macro bodies and helpers.
// local
[[nodiscard]] AlVal xa_fev_eval(auto e, auto env, auto fn_map, auto fuel, auto mem, auto depth, auto kstk) {
  if ((fuel <= int64_t{0}) || (mem <= int64_t{0})) {
    return nullptr;
  } else {
    const auto f1 = al_fx_sub(fuel, int64_t{1});
    if (al_is_null(e) || al_eq(e, true) || al_is_int(e) || al_is_f64(e) || al_is_str(e)) {
      return xa_fev_co(e, fn_map, f1, mem, depth, kstk);
    } else if (al_is_sym(e)) {
      const auto hit = xa_fev_env_find(e, env);
      if (!al_is_null(hit)) {
        return xa_fev_co(al_tail(hit), fn_map, f1, mem, depth, kstk);
      } else {
        return nullptr;
      }
    } else if (!al_is_pair(e)) {
      return nullptr;
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      if (al_eq(hd, al_sym("quote"))) {
        return xa_fev_co(al_head(args), fn_map, f1, mem, depth, kstk);
      } else if (al_eq(hd, al_sym("lambda"))) {
        const auto m1 = al_fx_sub(mem, int64_t{64});
        if (m1 <= int64_t{0}) {
          return nullptr;
        } else {
          return xa_fev_co(
            std::vector<AlVal>{al_sym("__fev_clo"), al_head(args), al_nth(int64_t{1}, args), env},
            fn_map,
            f1,
            m1,
            depth,
            kstk
          );
        }
      } else if (al_eq(hd, al_sym("if"))) {
        return xa_fev_eval(
          al_head(args),
          env,
          fn_map,
          f1,
          mem,
          depth,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, args),
            al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_nth(int64_t{2}, args); }, [&]() { return nullptr; }),
            env
          ), kstk)
        );
      } else if (al_eq(hd, al_sym("cond"))) {
        if (al_is_null(args)) {
          return xa_fev_co(nullptr, fn_map, f1, mem, depth, kstk);
        } else {
          const auto ct = al_head(al_head(args));
          const auto cb = al_tail(al_head(args));
          if (al_eq(ct, al_sym("else")) && al_is_null(xa_fev_env_find(al_sym("else"), env))) {
            return xa_fev_eval_seq(cb, env, fn_map, f1, mem, depth, kstk);
          } else {
            return xa_fev_eval(
              ct,
              env,
              fn_map,
              f1,
              mem,
              depth,
              al_cons(al_list(int64_t{1}, cb, al_tail(args), env), kstk)
            );
          }
        }
      } else if (al_eq(hd, al_sym("and"))) {
        if (al_is_null(args)) {
          return xa_fev_co(true, fn_map, f1, mem, depth, kstk);
        } else if (al_is_null(al_tail(args))) {
          return xa_fev_eval(al_head(args), env, fn_map, f1, mem, depth, kstk);
        } else {
          return xa_fev_eval(
            al_head(args),
            env,
            fn_map,
            f1,
            mem,
            depth,
            al_cons(al_list(int64_t{2}, al_tail(args), env), kstk)
          );
        }
      } else if (al_eq(hd, al_sym("or"))) {
        if (al_is_null(args)) {
          return xa_fev_co(nullptr, fn_map, f1, mem, depth, kstk);
        } else if (al_is_null(al_tail(args))) {
          return xa_fev_eval(al_head(args), env, fn_map, f1, mem, depth, kstk);
        } else {
          return xa_fev_eval(
            al_head(args),
            env,
            fn_map,
            f1,
            mem,
            depth,
            al_cons(al_list(int64_t{3}, al_tail(args), env), kstk)
          );
        }
      } else if (al_eq(hd, al_sym("progn"))) {
        return xa_fev_eval_seq(args, env, fn_map, f1, mem, depth, kstk);
      } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*"))) {
        const auto bs = al_head(args);
        const auto body = al_tail(args);
        if (al_is_null(bs)) {
          return xa_fev_eval_seq(body, env, fn_map, f1, mem, depth, kstk);
        } else {
          return xa_fev_eval(
            al_nth(int64_t{1}, al_head(bs)),
            env,
            fn_map,
            f1,
            al_fx_sub(mem, int64_t{64}),
            depth,
            al_cons(al_list(
              int64_t{5},
              al_head(al_head(bs)),
              nullptr,
              al_tail(bs),
              body,
              env,
              env,
              al_eq(hd, al_sym("let*"))
            ), kstk)
          );
        }
      } else if (al_eq(hd, al_sym("case"))) {
        return xa_fev_eval(
          al_head(args),
          env,
          fn_map,
          f1,
          mem,
          depth,
          al_cons(al_list(int64_t{6}, al_tail(args), env), kstk)
        );
      } else if (al_is_null(args)) {
        return xa_fev_apply_call(hd, nullptr, env, fn_map, f1, mem, depth, kstk);
      } else {
        return xa_fev_eval(
          al_head(args),
          env,
          fn_map,
          f1,
          mem,
          depth,
          al_cons(al_list(int64_t{7}, hd, nullptr, al_tail(args), env), kstk)
        );
      }
    }
  }
}

/// Bind parallel `let` results `(name . val)` onto alist `env`.
// local
[[nodiscard]] AlVal xa_fev_bind_pairs(auto ps, auto env) {
  if (al_is_null(ps)) {
    return env;
  } else {
    return xa_fev_bind_pairs(al_tail(ps), al_cons(al_head(ps), env));
  }
}

/// Bind unannotated lambda parameter list `pnames` to `vals` on captured alist `env`, returning `'bad` on arity mismatch.
// local
[[nodiscard]] AlVal xa_fev_bind_cargs(auto pnames, auto vals, auto env) {
  if (al_is_null(pnames) && al_is_null(vals)) {
    return env;
  } else if (al_is_null(pnames) || al_is_null(vals)) {
    return al_sym("bad");
  } else {
    return xa_fev_bind_cargs(
      al_tail(pnames),
      al_tail(vals),
      al_cons(al_cons(al_head(pnames), al_head(vals)), env)
    );
  }
}

/// Apply evaluated call `(hd . vals)` to a lexical closure, helper in `fn-map`, or pure builtin with tail-call frame reuse.
// local
[[nodiscard]] AlVal xa_fev_apply_call(auto hd, auto vals, auto env, auto fn_map, auto fuel, auto mem, auto depth, auto kstk) {
  const auto ehit = xa_fev_env_find(hd, env);
  if (!al_is_null(ehit)) {
    const auto clo = al_tail(ehit);
    if (!al_truthy(xa_fev_clo_p(clo))) {
      return nullptr;
    } else {
      const auto nenv = xa_fev_bind_cargs(al_at_c<1>(clo), vals, al_at_c<3>(clo));
      if (al_eq(nenv, al_sym("bad"))) {
        return nullptr;
      } else if (al_is_null(kstk) || (al_head(al_head(kstk)) == int64_t{8})) {
        return xa_fev_eval(al_at_c<2>(clo), nenv, fn_map, fuel, mem, depth, kstk);
      } else if ((depth >= int64_t{256}) || (mem <= int64_t{64})) {
        return nullptr;
      } else {
        return xa_fev_eval(
          al_at_c<2>(clo),
          nenv,
          fn_map,
          fuel,
          al_fx_sub(mem, int64_t{64}),
          al_fx_add(depth, int64_t{1}),
          al_cons(al_list(int64_t{8}, nullptr, depth), kstk)
        );
      }
    }
  } else if (al_has(fn_map, hd)) {
    const auto hf = al_get(fn_map, hd);
    const auto br = xa_fev_bind_hargs(al_nth(int64_t{0}, hf), al_nth(int64_t{1}, hf), vals, nullptr, fuel);
    if (al_is_null(br)) {
      return nullptr;
    } else {
      const auto nenv = al_head(br);
      const auto f1 = al_tail(br);
      const auto rty = al_nth(int64_t{2}, hf);
      const auto tail_ok = (al_is_null(rty) ||
        (al_is_pair(kstk) &&
          (al_head(al_head(kstk)) == int64_t{8}) &&
          al_equal(al_nth(int64_t{1}, al_head(kstk)), rty)));
      if (al_truthy(tail_ok) && (al_is_null(kstk) || (al_head(al_head(kstk)) == int64_t{8}))) {
        return xa_fev_eval(al_nth(int64_t{3}, hf), nenv, fn_map, f1, mem, depth, kstk);
      } else if ((depth >= int64_t{256}) || (mem <= int64_t{64})) {
        return nullptr;
      } else {
        return xa_fev_eval(
          al_nth(int64_t{3}, hf),
          nenv,
          fn_map,
          f1,
          al_fx_sub(mem, int64_t{64}),
          al_fx_add(depth, int64_t{1}),
          al_cons(al_list(int64_t{8}, rty, depth), kstk)
        );
      }
    }
  } else {
    const auto r = xa_fev_apply_bi_sym(hd, vals, fuel, mem);
    if (al_is_null(r)) {
      return nullptr;
    } else {
      return xa_fev_co(
        al_nth(int64_t{1}, r),
        fn_map,
        al_nth(int64_t{2}, r),
        al_nth(int64_t{3}, r),
        depth,
        kstk
      );
    }
  }
}

/// Continuation dispatcher for `xa-fev-eval`; returns `(list t val rem-fuel rem-mem)` on success or `nil` on fallback.
// local
[[nodiscard]] AlVal xa_fev_co(auto val, auto fn_map, auto fuel, auto mem, auto depth, auto kstk) {
  if (al_is_null(kstk)) {
    return al_list(true, val, fuel, mem);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto k = al_head(fr);
    if (k == int64_t{0}) {
      return xa_fev_eval(
        al_if(al_is_null(val), [&]() { return al_nth(int64_t{2}, fr); }, [&]() { return al_nth(int64_t{1}, fr); }),
        al_nth(int64_t{3}, fr),
        fn_map,
        fuel,
        mem,
        depth,
        rem
      );
    } else if (k == int64_t{1}) {
      if (!al_is_null(val)) {
        const auto cb = al_nth(int64_t{1}, fr);
        if (al_is_null(cb)) {
          return xa_fev_co(val, fn_map, fuel, mem, depth, rem);
        } else {
          return xa_fev_eval_seq(cb, al_nth(int64_t{3}, fr), fn_map, fuel, mem, depth, rem);
        }
      } else {
        const auto rc = al_nth(int64_t{2}, fr);
        if (al_is_null(rc)) {
          return xa_fev_co(nullptr, fn_map, fuel, mem, depth, rem);
        } else {
          const auto ct = al_head(al_head(rc));
          const auto cb = al_tail(al_head(rc));
          if (al_eq(ct, al_sym("else")) &&
            al_is_null(xa_fev_env_find(al_sym("else"), al_nth(int64_t{3}, fr)))) {
            return xa_fev_eval_seq(cb, al_nth(int64_t{3}, fr), fn_map, fuel, mem, depth, rem);
          } else {
            return xa_fev_eval(
              ct,
              al_nth(int64_t{3}, fr),
              fn_map,
              fuel,
              mem,
              depth,
              al_cons(al_list(int64_t{1}, cb, al_tail(rc), al_nth(int64_t{3}, fr)), rem)
            );
          }
        }
      }
    } else if (k == int64_t{2}) {
      if (al_is_null(val)) {
        return xa_fev_co(nullptr, fn_map, fuel, mem, depth, rem);
      } else {
        const auto rs = al_nth(int64_t{1}, fr);
        if (al_is_null(al_tail(rs))) {
          return xa_fev_eval(al_head(rs), al_nth(int64_t{2}, fr), fn_map, fuel, mem, depth, rem);
        } else {
          return xa_fev_eval(
            al_head(rs),
            al_nth(int64_t{2}, fr),
            fn_map,
            fuel,
            mem,
            depth,
            al_cons(al_list(int64_t{2}, al_tail(rs), al_nth(int64_t{2}, fr)), rem)
          );
        }
      }
    } else if (k == int64_t{3}) {
      if (!al_is_null(val)) {
        return xa_fev_co(val, fn_map, fuel, mem, depth, rem);
      } else {
        const auto rs = al_nth(int64_t{1}, fr);
        if (al_is_null(al_tail(rs))) {
          return xa_fev_eval(al_head(rs), al_nth(int64_t{2}, fr), fn_map, fuel, mem, depth, rem);
        } else {
          return xa_fev_eval(
            al_head(rs),
            al_nth(int64_t{2}, fr),
            fn_map,
            fuel,
            mem,
            depth,
            al_cons(al_list(int64_t{3}, al_tail(rs), al_nth(int64_t{2}, fr)), rem)
          );
        }
      }
    } else if (k == int64_t{4}) {
      return xa_fev_eval_seq(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        fn_map,
        fuel,
        mem,
        depth,
        rem
      );
    } else if (k == int64_t{5}) {
      const auto is_st = al_nth(int64_t{7}, fr);
      const auto td = al_nth(int64_t{3}, fr);
      const auto nenv = al_if(al_truthy(is_st), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, fr), val), al_nth(int64_t{6}, fr)); }, [&]() { return al_nth(int64_t{6}, fr); });
      const auto nd = al_if(al_truthy(is_st), [&]() { return nullptr; }, [&]() { return al_cons(al_cons(al_nth(int64_t{1}, fr), val), al_nth(int64_t{2}, fr)); });
      if (al_is_null(td)) {
        return xa_fev_eval_seq(
          al_nth(int64_t{4}, fr),
          al_if(al_truthy(is_st), [&]() { return nenv; }, [&]() { return xa_fev_bind_pairs(al_reverse(nd), al_nth(int64_t{5}, fr)); }),
          fn_map,
          fuel,
          mem,
          depth,
          rem
        );
      } else {
        const auto b = al_head(td);
        return xa_fev_eval(
          al_nth(int64_t{1}, b),
          al_if(al_truthy(is_st), [&]() { return nenv; }, [&]() { return al_nth(int64_t{5}, fr); }),
          fn_map,
          fuel,
          mem,
          depth,
          al_cons(al_list(
            int64_t{5},
            al_head(b),
            nd,
            al_tail(td),
            al_nth(int64_t{4}, fr),
            al_nth(int64_t{5}, fr),
            nenv,
            is_st
          ), rem)
        );
      }
    } else if (k == int64_t{6}) {
      return xa_fev_case_step(
        val,
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        fn_map,
        fuel,
        mem,
        depth,
        rem
      );
    } else if (k == int64_t{7}) {
      const auto nd = al_cons(val, al_nth(int64_t{2}, fr));
      const auto td = al_nth(int64_t{3}, fr);
      if (al_is_null(td)) {
        return xa_fev_apply_call(
          al_nth(int64_t{1}, fr),
          al_reverse(nd),
          al_nth(int64_t{4}, fr),
          fn_map,
          fuel,
          mem,
          depth,
          rem
        );
      } else {
        return xa_fev_eval(
          al_head(td),
          al_nth(int64_t{4}, fr),
          fn_map,
          fuel,
          mem,
          depth,
          al_cons(al_list(int64_t{7}, al_nth(int64_t{1}, fr), nd, al_tail(td), al_nth(int64_t{4}, fr)), rem)
        );
      }
    } else {
      const auto f1 = xa_fev_val_ty_fuel(val, al_nth(int64_t{1}, fr), fuel);
      if (f1 <= int64_t{0}) {
        return nullptr;
      } else {
        return xa_fev_co(val, fn_map, f1, mem, al_nth(int64_t{2}, fr), rem);
      }
    }
  }
}

/// Invoke macro `mname` directly on raw unevaluated `args` at gensym id `mid` under step budget `fuel` and allocation
/// byte cap `mem`; returns `(list t expanded-form rem-fuel rem-mem)` on success or `nil` to fall back to sandbox JIT.
[[nodiscard]] AlVal xa_fev_call_macro(auto mname, auto args, auto mid, auto fenv, auto fuel, auto mem) {
  const auto fn_map = al_head(fenv);
  const auto mac_map = al_tail(fenv);
  const auto mspec = al_get(mac_map, mname);
  if (al_is_null(mspec)) {
    return nullptr;
  } else {
    const auto menv = xa_fev_bind_margs(
      al_nth(int64_t{0}, mspec),
      al_nth(int64_t{1}, mspec),
      args,
      al_list(al_cons(al_sym("__xam_mid"), mid))
    );
    if (al_eq(menv, al_sym("bad"))) {
      return nullptr;
    } else {
      const auto r = xa_fev_eval(al_nth(int64_t{3}, mspec), menv, fn_map, fuel, mem, int64_t{0}, nullptr);
      if (al_is_null(r) || al_truthy(xa_fev_has_clo_p(al_list(al_nth(int64_t{1}, r))))) {
        return nullptr;
      } else {
        return r;
      }
    }
  }
}

