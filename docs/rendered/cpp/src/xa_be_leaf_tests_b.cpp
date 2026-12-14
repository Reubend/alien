// [Alien pure view (cpp) | 36 fns, 0 structs | 1 effectful]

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
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename M, typename K> inline bool al_has(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {
    return m.find(static_cast<typename DM::key_type>(k)) != m.end();
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);
    return false;
  } else { (void)m; (void)k; return false; }
}
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] AlVal xa_be_leaf_st_frameless_cs_bad();
[[nodiscard]] AlVal xa_be_leaf_st_r5_a(auto mid);
[[nodiscard]] AlVal xa_be_leaf_st_r5_loop(auto redef);
[[nodiscard]] AlVal xa_be_leaf_st_r4_udiv(auto pre);
[[nodiscard]] AlVal xa_be_leaf_st_r4_sdiv(auto pre, auto mid);
[[nodiscard]] AlVal xa_be_leaf_st_x64_drv(auto ir, auto wits);
[[nodiscard]] AlVal xa_be_leaf_st_tagged_p(auto xs);
[[nodiscard]] AlVal xa_be_leaf_st_subst_tag(auto xs, auto tag);
[[nodiscard]] AlVal xa_be_leaf_st_subst_tag_acc(auto xs, auto tag, auto acc);
[[nodiscard]] AlVal xa_be_leaf_st_take(auto xs, auto n);
[[nodiscard]] AlVal xa_be_leaf_st_take_acc(auto xs, auto n, auto acc);

/// True when instruction ins occurs in the list xs.
[[nodiscard]] AlVal xa_be_leaf_st_has_ins_p(auto xs, auto ins) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), ins)) {
    return true;
  } else {
    return xa_be_leaf_st_has_ins_p(al_tail(xs), ins);
  }
}

/// Unify fixture src and run the x86-64 clone with every independent check, volatile target (Win64 when win64-p):
/// the tier (1 or 2), or 0 when declined.
[[nodiscard]] AlVal xa_be_leaf_st_x64_tier(auto src, auto cps, auto cret, auto win64_p) {
  const auto u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret);
  if (al_is_null(u)) {
    return int64_t{-1};
  } else {
    const auto tags = al_nth(int64_t{3}, u);
    const auto tl = xa_be_leaf_ub_tag_list(xa_air_fn_params(xa_be_leaf_st_fn(src, "")), tags);
    const auto ir = xa_be_x64_leaf_u_compile(
      al_nth(int64_t{0}, u),
      "f",
      "t",
      al_if(al_truthy(win64_p), [&]() { return xa_be_x64_leaf_ra_tgt_win64(); }, [&]() { return xa_be_x64_leaf_ra_tgt_sysv(); }),
      nullptr
    );
    const auto fixr = xa_be_x64_leaf_fix_regs_tags(
      xa_be_leaf_entry_params(cps, tl),
      al_if(al_truthy(win64_p), [&]() { return sexp(int64_t{1}, int64_t{2}, int64_t{8}, int64_t{9}); }, [&]() { return sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}); }),
      int64_t{0},
      nullptr
    );
    const auto r = xa_be_x64_leaf_u_clone_checked(
      ir,
      "f",
      "t",
      fixr,
      win64_p,
      nullptr,
      xa_be_leaf_mem_ok_p(al_nth(int64_t{0}, u), tl),
      nullptr,
      al_nth(int64_t{4}, u)
    );
    if (al_is_null(r)) {
      return int64_t{0};
    } else {
      return al_at_c<1>(r);
    }
  }
}

/// Same on AArch64: the tier, 0 when declined, -1 when the unified pipeline declined.
[[nodiscard]] AlVal xa_be_leaf_st_a64_tier(auto src, auto cps, auto cret) {
  const auto u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret);
  if (al_is_null(u)) {
    return int64_t{-1};
  } else {
    const auto tl = xa_be_leaf_ub_tag_list(
      xa_air_fn_params(xa_be_leaf_st_fn(src, "")),
      al_nth(int64_t{3}, u)
    );
    const auto rc = xa_be_leaf_count_regs(cps, int64_t{0}, int64_t{0});
    const auto ir = xa_be_a64_leaf_u_compile(al_nth(int64_t{0}, u), "f", "t", xa_be_a64_leaf_ra_tgt());
    const auto r = xa_be_a64_leaf_u_clone_checked(
      ir,
      "f",
      "t",
      xa_be_a64_leaf_fix_regs(xa_be_leaf_entry_params(cps, tl), int64_t{0}, nullptr),
      al_head(rc),
      al_tail(rc),
      xa_be_leaf_clone_ret_ty(al_nth(int64_t{0}, u)),
      nullptr,
      xa_be_leaf_mem_ok_p(al_nth(int64_t{0}, u), tl),
      al_nth(int64_t{4}, u)
    );
    if (al_is_null(r)) {
      return int64_t{0};
    } else {
      return al_at_c<1>(r);
    }
  }
}

/// Compile the unified clone of fixture src for AArch64: the raw MIR list or nil (debug helper).
[[nodiscard]] AlVal xa_be_leaf_st_a64_mir(auto src, auto cps, auto cret) {
  const auto u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret);
  if (al_is_null(u)) {
    return nullptr;
  } else {
    return xa_be_a64_leaf_u_compile(al_nth(int64_t{0}, u), "f", "t", xa_be_a64_leaf_ra_tgt());
  }
}

/// Debug entry: unify function fname of the AIR-L module text in file path (C params cps, C return cret) and compile
/// its clone for x86-64 (win64-p, cs-p select the RA target): `(lfn-ok mir clone)`.
// effects: (!fs-ro)
[[nodiscard]] AlVal xa_be_leaf_st_dbg_x64(auto path, auto fname, auto cps, auto cret, auto win64_p, auto cs_p) {
  const auto f = xa_be_leaf_st_fn(al_read_file(path), fname);
  const auto u = xa_be_leaf_unify(f, cps, cret);
  if (al_is_null(u)) {
    return al_list(nullptr, nullptr, nullptr);
  } else {
    const auto ir = xa_be_x64_leaf_u_compile(
      al_nth(int64_t{0}, u),
      "f",
      "t",
      [&]() -> AlVal {
        if (al_truthy(cs_p)) {
          return xa_be_x64_leaf_ra_tgt_cs(win64_p);
        } else if (al_truthy(win64_p)) {
          return xa_be_x64_leaf_ra_tgt_win64();
        } else {
          return xa_be_x64_leaf_ra_tgt_sysv();
        }
      }(),
      nullptr
    );
    return al_list(
      true,
      ir,
      al_if(al_is_null(ir), [&]() { return nullptr; }, [&]() { return xa_be_x64_leaf_clone_u(ir, "f", "t", nullptr, win64_p, cs_p, nullptr, true); })
    );
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_ctx_cases() {
  const auto f = xa_be_leaf_st_bail_fn();
  const auto fm = al_put(AlMap{}, xa_air_fn_name(f), al_list("f", ""));
  const auto x = xa_be_x64_compile_fn_ra_sv_td_nhr(
    f,
    fm,
    xa_be_leaf_ctx_data_map("t", nullptr),
    xa_cmod_new(),
    nullptr,
    true,
    xa_be_x64_leaf_ra_tgt_sysv(),
    AlMap{},
    nullptr,
    nullptr,
    nullptr
  );
  const auto a = xa_be_a64_compile_fn_with_tgt_sv_nhr(
    f,
    fm,
    xa_be_leaf_ctx_data_map("t", nullptr),
    xa_cmod_new(),
    nullptr,
    true,
    xa_be_a64_leaf_ra_tgt(),
    AlMap{},
    nullptr
  );
  return al_list(
    al_list(
      "x64-ctx-lowers-to-jmp-bail",
      xa_be_leaf_st_has_ins_p(
        al_nth(int64_t{0}, al_tail(x)),
        al_list(int64_t{7}, ".Lleaf_bail_t")
      ),
      true
    ),
    al_list(
      "a64-ctx-lowers-to-b-bail",
      xa_be_leaf_st_has_ins_p(
        al_nth(int64_t{0}, al_tail(a)),
        al_list(al_sym("b"), ".Lleaf_bail_t")
      ),
      true
    ),
    al_list("ctx-of-plain-map", xa_be_leaf_ctx_of(AlMap{}), nullptr),
    al_list(
      "ctx-of-string-key",
      xa_be_leaf_ctx_of(al_put(AlMap{}, "xa-leaf-clone-ctx", std::vector<AlVal>{al_sym("leaf-ctx"), "t", ".Lleaf_bail_t", nullptr})),
      nullptr
    ),
    al_list(
      "ctx-of-forged-shape",
      xa_be_leaf_ctx_of(al_put(AlMap{}, al_sym("xa-leaf-clone-ctx"), std::vector<AlVal>{al_sym("leaf-ctx"), "t"})),
      nullptr
    ),
    al_list(
      "ctx-of-forged-tag",
      xa_be_leaf_ctx_of(al_put(AlMap{}, al_sym("xa-leaf-clone-ctx"), std::vector<AlVal>{al_sym("other"), "t", ".L", nullptr})),
      nullptr
    ),
    al_list(
      "ctx-of-valid",
      al_at_c<2>(xa_be_leaf_ctx_of(xa_be_leaf_ctx_data_map("k", nullptr))),
      ".Lleaf_bail_k"
    ),
    al_list(
      "three-symbol-names",
      al_list(xa_be_leaf_fast_lbl("k"), xa_be_leaf_slow_lbl("k"), xa_be_leaf_bail_lbl("k")),
      sexp("xa_lf_fast_k", "xa_lf_slow_k", ".Lleaf_bail_k")
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_tier_cases() {
  return al_list(
    al_list(
      "x64-pkt-parse-tier1",
      xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", nullptr),
      int64_t{1}
    ),
    al_list(
      "x64-add1-tier2",
      xa_be_leaf_st_x64_tier(xa_be_leaf_fx_add1(), sexp(al_cons("x", "i64")), "i64", nullptr),
      int64_t{2}
    ),
    al_list(
      "x64-read-u8-tier1",
      xa_be_leaf_st_x64_tier(
        xa_be_leaf_fx_readu8(),
        sexp(al_cons("p", "c-ptr")),
        "i64",
        nullptr
      ),
      int64_t{1}
    ),
    al_list(
      "x64-write-i32-tier2",
      xa_be_leaf_st_x64_tier(
        xa_be_leaf_fx_writei32(),
        sexp(al_cons("p", "c-ptr"), al_cons("v", "i64")),
        "i64",
        nullptr
      ),
      int64_t{2}
    ),
    al_list(
      "x64-u64-mix-tier1",
      xa_be_leaf_st_x64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64", nullptr),
      int64_t{1}
    ),
    al_list(
      "x64-win64-pkt-parse-tier1",
      xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", true),
      int64_t{1}
    ),
    al_list(
      "x64-f64add-tier1",
      xa_be_leaf_st_x64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64", nullptr),
      int64_t{1}
    ),
    al_list(
      "x64-noop-alloc-declined",
      xa_be_leaf_st_x64_tier(xa_be_leaf_fx_noop(), sexp(al_cons("x", "i64")), "i64", nullptr),
      int64_t{-1}
    ),
    al_list(
      "a64-pkt-parse-tier1",
      xa_be_leaf_st_a64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int"),
      int64_t{1}
    ),
    al_list(
      "a64-add1-tier2",
      xa_be_leaf_st_a64_tier(xa_be_leaf_fx_add1(), sexp(al_cons("x", "i64")), "i64"),
      int64_t{2}
    ),
    al_list(
      "a64-read-u8-tier1",
      xa_be_leaf_st_a64_tier(xa_be_leaf_fx_readu8(), sexp(al_cons("p", "c-ptr")), "i64"),
      int64_t{1}
    ),
    al_list(
      "a64-write-i32-tier2",
      xa_be_leaf_st_a64_tier(
        xa_be_leaf_fx_writei32(),
        sexp(al_cons("p", "c-ptr"), al_cons("v", "i64")),
        "i64"
      ),
      int64_t{2}
    ),
    al_list(
      "a64-u64-mix-tier1",
      xa_be_leaf_st_a64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64"),
      int64_t{1}
    ),
    al_list(
      "a64-f64add-tier1",
      xa_be_leaf_st_a64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64"),
      int64_t{1}
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_desc_cases() {
  const auto d2 = xa_be_x64_leaf_mk_desc(
    "sysv",
    sexp(int64_t{3}, int64_t{12}),
    true,
    sexp(al_cons(al_sym("g"), int64_t{7}), al_cons(al_sym("g"), int64_t{6})),
    int64_t{0}
  );
  const auto d3 = xa_be_x64_leaf_mk_desc(
    "sysv",
    sexp(int64_t{3}, int64_t{12}, int64_t{13}),
    nullptr,
    nullptr,
    int64_t{16}
  );
  const auto a3 = xa_be_a64_leaf_mk_desc(
    sexp(int64_t{19}, int64_t{20}, int64_t{21}),
    true,
    sexp(al_cons(al_sym("g"), int64_t{0}), al_cons(al_sym("f"), int64_t{0}))
  );
  const auto bad = xa_be_leaf_st_frameless_cs_bad();
  return al_list(
    al_list("x64-desc-k2-raw-ok", xa_be_leaf_desc_ok_p(d2, int64_t{2}), true),
    al_list("x64-desc-k2-raw-n16", xa_be_leaf_desc_n(d2), int64_t{16}),
    al_list(
      "x64-desc-k3-spill-align",
      (al_fx_add(al_fx_mul(int64_t{8}, int64_t{3}), xa_be_leaf_desc_n(d3)) & int64_t{15}),
      int64_t{0}
    ),
    al_list("x64-desc-k3-ok", xa_be_leaf_desc_ok_p(d3, int64_t{1}), true),
    al_list("a64-desc-odd-cs-ok", xa_be_leaf_desc_ok_p(a3, int64_t{2}), true),
    al_list("a64-desc-odd-cs-n", xa_be_leaf_desc_n(a3), int64_t{48}),
    al_list(
      "x64-desc-rejects-rbp-cs",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "x86-64",
          "sysv",
          true,
          nullptr,
          sexp(int64_t{5}),
          int64_t{8},
          nullptr
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-rejects-r11-cs",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "x86-64",
          "sysv",
          true,
          nullptr,
          sexp(int64_t{11}),
          int64_t{8},
          nullptr
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-rejects-dup-cs",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "x86-64",
          "sysv",
          true,
          nullptr,
          sexp(int64_t{3}, int64_t{3}),
          int64_t{0},
          nullptr
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-rejects-misaligned",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "x86-64",
          "sysv",
          true,
          nullptr,
          sexp(int64_t{3}),
          int64_t{0},
          nullptr
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-rejects-save-outside",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "x86-64",
          "sysv",
          true,
          true,
          nullptr,
          int64_t{16},
          sexp(sexp(al_sym("g"), int64_t{7}, int64_t{-24}))
        ),
        int64_t{2}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-rejects-overlap",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "x86-64",
          "sysv",
          true,
          true,
          nullptr,
          int64_t{16},
          sexp(
            sexp(al_sym("g"), int64_t{7}, int64_t{-8}),
            sexp(al_sym("g"), int64_t{6}, int64_t{-8})
          )
        ),
        int64_t{2}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-win64-tier2-cap",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "win64", true, nullptr, nullptr, int64_t{4000}, nullptr),
        int64_t{2}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-win64-tier1-4000",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "win64", true, nullptr, nullptr, int64_t{4000}, nullptr),
        int64_t{1}
      ),
      true
    ),
    al_list(
      "x64-desc-win64-tier2-1024",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "win64", true, nullptr, nullptr, int64_t{1024}, nullptr),
        int64_t{2}
      ),
      true
    ),
    al_list(
      "x64-desc-win64-tier2-1040",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "win64", true, nullptr, nullptr, int64_t{1040}, nullptr),
        int64_t{2}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-win64-tier2-1032-cs1",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "x86-64",
          "win64",
          true,
          nullptr,
          sexp(int64_t{3}),
          int64_t{1032},
          nullptr
        ),
        int64_t{2}
      ),
      nullptr
    ),
    al_list(
      "x64-desc-win64-tier1-1040",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "win64", true, nullptr, nullptr, int64_t{1040}, nullptr),
        int64_t{1}
      ),
      true
    ),
    al_list(
      "x64-desc-win64-tier1-3984",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "win64", true, nullptr, nullptr, int64_t{3984}, nullptr),
        int64_t{1}
      ),
      true
    ),
    al_list(
      "x64-desc-rejects-4097",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc("x86-64", "sysv", true, nullptr, nullptr, int64_t{4112}, nullptr),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "a64-desc-rejects-x18",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "aarch64",
          "aapcs64",
          true,
          nullptr,
          sexp(int64_t{18}),
          int64_t{16},
          nullptr
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "a64-desc-rejects-x28",
      xa_be_leaf_desc_ok_p(
        xa_be_leaf_mk_desc(
          "aarch64",
          "aapcs64",
          true,
          nullptr,
          sexp(int64_t{28}),
          int64_t{16},
          nullptr
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "frameless-desc-ok",
      xa_be_leaf_desc_ok_p(xa_be_leaf_frameless_desc("x86-64", "sysv"), int64_t{1}),
      true
    ),
    al_list("frameless-desc-with-cs-bad", bad, nullptr),
    al_list(
      "x64-prologue",
      xa_be_x64_leaf_prologue(d2),
      sexp(
        sexp(int64_t{18}, int64_t{5}),
        sexp(int64_t{1}, int64_t{5}, int64_t{4}),
        sexp(int64_t{18}, int64_t{3}),
        sexp(int64_t{18}, int64_t{12}),
        sexp(int64_t{12}, int64_t{4}, int64_t{16}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{7}),
        sexp(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{6})
      )
    ),
    al_list(
      "x64-epilogue-reverse-pops",
      xa_be_x64_leaf_epilogue(d2, sexp(int64_t{21})),
      sexp(
        sexp(int64_t{11}, int64_t{4}, int64_t{16}),
        sexp(int64_t{19}, int64_t{12}),
        sexp(int64_t{19}, int64_t{3}),
        sexp(int64_t{19}, int64_t{5}),
        sexp(int64_t{21})
      )
    ),
    al_list(
      "x64-bail-stub",
      xa_be_x64_leaf_bail_stub(d2, "k"),
      sexp(
        sexp(int64_t{0}, ".Lleaf_bail_k"),
        sexp(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-24}),
        sexp(int64_t{2}, int64_t{6}, int64_t{5}, int64_t{-32}),
        sexp(int64_t{11}, int64_t{4}, int64_t{16}),
        sexp(int64_t{19}, int64_t{12}),
        sexp(int64_t{19}, int64_t{3}),
        sexp(int64_t{19}, int64_t{5}),
        sexp(int64_t{7}, "xa_lf_slow_k")
      )
    ),
    al_list(
      "a64-prologue-xzr-pair",
      xa_be_a64_leaf_prologue(a3),
      sexp(
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
        sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{29}, int64_t{-2}),
        sexp(al_sym("stp-off"), int64_t{21}, int64_t{31}, int64_t{29}, int64_t{-4}),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-40}),
        sexp(al_sym("stur-d"), int64_t{0}, int64_t{29}, int64_t{-48})
      )
    ),
    al_list(
      "a64-epilogue",
      xa_be_a64_leaf_epilogue(a3, sexp(al_sym("ret"))),
      sexp(
        sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{29}, int64_t{-2}),
        sexp(al_sym("ldp-off"), int64_t{21}, int64_t{31}, int64_t{29}, int64_t{-4}),
        sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// A frameless descriptor that nevertheless names a callee-saved register (must be rejected).
[[nodiscard]] AlVal xa_be_leaf_st_frameless_cs_bad() {
  return xa_be_leaf_desc_ok_p(
    xa_be_leaf_mk_desc(
      "x86-64",
      "sysv",
      nullptr,
      nullptr,
      sexp(int64_t{3}),
      int64_t{0},
      nullptr
    ),
    int64_t{1}
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_mir_cases() {
  const auto lm = al_put(AlMap{}, ".Lx", true);
  const auto sys = xa_be_x64_leaf_rmask(nullptr, nullptr);
  const auto sys_cs = xa_be_x64_leaf_rmask(nullptr, true);
  const auto w64 = xa_be_x64_leaf_rmask(true, nullptr);
  const auto s0 = std::vector<AlVal>{int64_t{3}, int64_t{0}, int64_t{0}};
  const auto s_cs = std::vector<AlVal>{int64_t{524291}, int64_t{0}, int64_t{0}};
  return al_list(
    al_list(
      "x64-load-base-rdi-mem",
      (xa_be_x64_leaf_mir_regs(
        sexp(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{8}),
        lm,
        sys,
        nullptr,
        true
      ) > int64_t{0}),
      true
    ),
    al_list(
      "x64-load-without-mem-p",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{8}),
        lm,
        sys,
        nullptr,
        nullptr
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-gs-load",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{70}, int64_t{0}, int64_t{504}),
        lm,
        sys,
        nullptr,
        true
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-rsp-base",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{8}),
        lm,
        sys,
        nullptr,
        true
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-rbp-base-no-spill",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-8}),
        lm,
        sys,
        nullptr,
        true
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-rbp-spill-slot",
      (xa_be_x64_leaf_mir_regs(
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        lm,
        sys,
        nullptr,
        std::vector<AlVal>{true, int64_t{-24}, int64_t{-8}}
      ) > int64_t{0}),
      true
    ),
    al_list(
      "x64-rbp-spill-out-of-range",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-32}),
        lm,
        sys,
        nullptr,
        std::vector<AlVal>{true, int64_t{-24}, int64_t{-8}}
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-win64-xmm6",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{95}, int64_t{6}, int64_t{7}, int64_t{0}),
        lm,
        w64,
        true,
        true
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-win64-rdi-forbidden",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{1}, int64_t{0}, int64_t{7}),
        lm,
        w64,
        true,
        nullptr
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-div-r32-forbidden",
      xa_be_x64_leaf_mir_regs(sexp(int64_t{238}, int64_t{11}), lm, sys, nullptr, true),
      int64_t{-1}
    ),
    al_list(
      "x64-index-rsp-forbidden",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{44}, int64_t{0}, int64_t{7}, int64_t{4}),
        lm,
        sys,
        nullptr,
        true
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-index-r12-allowed",
      (xa_be_x64_leaf_mir_regs(
        sexp(int64_t{44}, int64_t{0}, int64_t{7}, int64_t{12}),
        lm,
        sys_cs,
        nullptr,
        true
      ) > int64_t{0}),
      true
    ),
    al_list(
      "x64-disp-over-int32",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{4294967296LL}),
        lm,
        sys,
        nullptr,
        true
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-call-forbidden",
      xa_be_x64_leaf_mir_regs(sexp(int64_t{9}, "rt_div_zero"), lm, sys, nullptr, true),
      int64_t{-1}
    ),
    al_list(
      "x64-rbx-needs-cs",
      xa_be_x64_leaf_mir_regs(
        sexp(int64_t{1}, int64_t{3}, int64_t{0}),
        lm,
        sys,
        nullptr,
        nullptr
      ),
      int64_t{-1}
    ),
    al_list(
      "x64-rbx-with-cs",
      (xa_be_x64_leaf_mir_regs(
        sexp(int64_t{1}, int64_t{3}, int64_t{0}),
        lm,
        sys_cs,
        nullptr,
        nullptr
      ) > int64_t{0}),
      true
    ),
    al_list(
      "x64-branch-outside",
      xa_be_x64_leaf_mir_regs(sexp(int64_t{7}, ".Lnope"), lm, sys, nullptr, nullptr),
      int64_t{-1}
    ),
    al_list(
      "x64-div-r",
      xa_be_x64_leaf_mir_regs(sexp(int64_t{65}, int64_t{11}), lm, sys, nullptr, nullptr),
      int64_t{2055}
    ),
    al_list(
      "a64-x18-write",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("movz"), int64_t{18}, int64_t{0}, int64_t{0}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        nullptr
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-x28-read",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("mov-rr"), int64_t{0}, int64_t{28}),
        s0,
        xa_be_a64_leaf_gmask(true),
        nullptr
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-d8-write",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("fmov-dx"), int64_t{8}, int64_t{0}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        nullptr
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-ldr-sp-base",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("ldr-x"), int64_t{0}, int64_t{31}, int64_t{0}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        true
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-ldr-x29-base",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("ldr-x"), int64_t{0}, int64_t{29}, int64_t{0}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        true
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-ldr-misaligned",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("ldr-x"), int64_t{0}, int64_t{1}, int64_t{4}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        true
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-ldr-ok",
      al_is_vec(xa_be_a64_leaf_u_mins(
        sexp(al_sym("ldr-x"), int64_t{2}, int64_t{1}, int64_t{8}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        true
      )),
      true
    ),
    al_list(
      "a64-ldr-without-mem-p",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("ldr-x"), int64_t{2}, int64_t{1}, int64_t{8}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        nullptr
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-x19-needs-cs",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        nullptr
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-x19-with-cs-split-masks",
      al_at_c<2>(xa_be_a64_leaf_u_mins(
        sexp(al_sym("add-r"), int64_t{0}, int64_t{19}, int64_t{1}),
        s_cs,
        xa_be_a64_leaf_gmask(true),
        nullptr
      )),
      int64_t{0}
    ),
    al_list(
      "a64-udiv32-forbidden",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("udiv32"), int64_t{0}, int64_t{0}, int64_t{1}),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        true
      ),
      al_sym("fail")
    ),
    al_list(
      "a64-bl-forbidden",
      xa_be_a64_leaf_u_mins(
        sexp(al_sym("bl"), "rt_div_zero"),
        s0,
        xa_be_a64_leaf_gmask(nullptr),
        true
      ),
      al_sym("fail")
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_flag_cases() {
  return al_list(
    al_list(
      "x64-mov-no-write",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{1}, int64_t{0}, int64_t{1})),
      nullptr
    ),
    al_list(
      "x64-cqo-no-write",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{52})),
      nullptr
    ),
    al_list(
      "x64-setcc-no-write",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{140}, "e", int64_t{0})),
      nullptr
    ),
    al_list(
      "x64-shl-cl-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{57}, int64_t{0})),
      true
    ),
    al_list(
      "x64-shr-cl-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{58}, int64_t{0})),
      true
    ),
    al_list(
      "x64-sar-cl-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{67}, int64_t{0})),
      true
    ),
    al_list(
      "x64-shl-imm-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{34}, int64_t{0}, int64_t{3})),
      true
    ),
    al_list(
      "x64-ror-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{183}, int64_t{0}, int64_t{5})),
      true
    ),
    al_list(
      "x64-imul-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{37}, int64_t{0}, int64_t{1})),
      true
    ),
    al_list(
      "x64-div-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{65}, int64_t{11})),
      true
    ),
    al_list(
      "x64-unknown-writes",
      xa_be_x64_leaf_flags_may_write_p(sexp(int64_t{999}, int64_t{0})),
      true
    ),
    al_list(
      "a64-csel-no-write",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("csel"), int64_t{0}, int64_t{1}, int64_t{2}, "eq")),
      nullptr
    ),
    al_list(
      "a64-and-bm-no-write",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("and-bm"), int64_t{0}, int64_t{1}, int64_t{1}, int64_t{0}, int64_t{7})),
      nullptr
    ),
    al_list(
      "a64-tst-bm-writes",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{7})),
      true
    ),
    al_list(
      "a64-tst-bm0-writes",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("tst-bm0"), int64_t{0}, int64_t{0}, int64_t{7})),
      true
    ),
    al_list(
      "a64-adds-writes",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("adds-r"), int64_t{0}, int64_t{1}, int64_t{2})),
      true
    ),
    al_list(
      "a64-cmp-writes",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0})),
      true
    ),
    al_list(
      "a64-udiv-writes",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("udiv"), int64_t{0}, int64_t{1}, int64_t{2})),
      true
    ),
    al_list(
      "a64-unknown-writes",
      xa_be_a64_leaf_nzcv_may_write_p(sexp(al_sym("frob"), int64_t{0})),
      true
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_prefix_ok(auto xs, auto isa) {
  return xa_be_leaf_prefix_ok_p(xa_air_list_to_vec(xs), isa, ".Lb");
}

[[nodiscard]] AlVal xa_be_leaf_st_prefix_cases() {
  return al_list(
    al_list(
      "x64-pre-test-then-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(int64_t{21})
        ),
        "x86-64"
      ),
      true
    ),
    al_list(
      "x64-load-before-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(int64_t{28}, int64_t{0}, int64_t{0}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{21})
        ),
        "x86-64"
      ),
      nullptr
    ),
    al_list(
      "x64-store-before-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{6}),
          sexp(int64_t{7}, ".Lb")
        ),
        "x86-64"
      ),
      nullptr
    ),
    al_list(
      "x64-fp-before-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{86}, int64_t{0}, int64_t{1}),
          sexp(int64_t{7}, ".Lb")
        ),
        "x86-64"
      ),
      nullptr
    ),
    al_list(
      "x64-div-before-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(int64_t{65}, int64_t{11}),
          sexp(int64_t{7}, ".Lb")
        ),
        "x86-64"
      ),
      nullptr
    ),
    al_list(
      "x64-popcnt-before-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{69}, int64_t{0}, int64_t{1}),
          sexp(int64_t{7}, ".Lb")
        ),
        "x86-64"
      ),
      nullptr
    ),
    al_list(
      "x64-join-one-touched-path",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".L2"),
          sexp(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(int64_t{0}, ".L2"),
          sexp(int64_t{7}, ".Lb")
        ),
        "x86-64"
      ),
      nullptr
    ),
    al_list(
      "x64-loop-back-touched",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{6}),
          sexp(int64_t{7}, ".L0")
        ),
        "x86-64"
      ),
      nullptr
    ),
    al_list(
      "x64-spill-move-is-pre",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          sexp(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{-16}),
          sexp(int64_t{7}, ".Lb")
        ),
        "x86-64"
      ),
      true
    ),
    al_list(
      "a64-load-before-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("b"), ".Lb")
        ),
        "aarch64"
      ),
      nullptr
    ),
    al_list(
      "a64-fadd-before-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("fadd-d"), int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("cbz"), int64_t{0}, ".Lb"),
          sexp(al_sym("ret"))
        ),
        "aarch64"
      ),
      nullptr
    ),
    al_list(
      "a64-alu-then-bail",
      xa_be_leaf_st_prefix_ok(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("adds-r"), int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("bcond"), "vs", ".Lb"),
          sexp(al_sym("ldr-x"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ret"))
        ),
        "aarch64"
      ),
      true
    )
  );
}

/// Synthetic MIR divisions carry the identity tag the selector attaches in a clone context: `(xa-div name aloc bloc)`
/// with the AIR division's SSA name and its dividend / divisor locations. The default fixture names AIR division "q",
/// its dividend in rax (x86-64) / x0 (AArch64) and its divisor in rsi / x1, under one W2 record; rsi, rdi / x0, x1 are
/// the tagged entry registers (zin).
[[nodiscard]] AlVal xa_be_leaf_st_sdiv_body(auto extra) {
  return xa_append_fast(
    al_list(
      sexp(int64_t{0}, ".L0"),
      sexp(int64_t{28}, int64_t{6}, int64_t{6}),
      sexp(int64_t{5}, "e", ".Lb"),
      sexp(int64_t{1}, int64_t{11}, int64_t{6}),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{10}, int64_t{11}, int64_t{-1}),
      sexp(int64_t{5}, "ne", ".Lok"),
      sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
      sexp(int64_t{22}, int64_t{0}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Lok"),
      sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
      sexp(int64_t{7}, ".Ldn")
    ),
    xa_append_fast(
      extra,
      al_list(
        sexp(int64_t{0}, ".Lok"),
        sexp(int64_t{52}),
        sexp(
          int64_t{66},
          int64_t{11},
          sexp(
            al_sym("xa-div"),
            "q",
            al_cons(al_sym("gpr"), int64_t{7}),
            al_cons(al_sym("gpr"), int64_t{6})
          )
        ),
        sexp(int64_t{0}, ".Ldn"),
        sexp(int64_t{21})
      )
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_x64_div(auto body) {
  return xa_be_x64_leaf_div_ok_p(
    body,
    sexp(sexp("q", al_sym("w2"))),
    sexp(int64_t{6}, int64_t{7})
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_a64_div(auto body) {
  return xa_be_a64_leaf_div_ok_p(
    body,
    sexp(sexp("q", al_sym("w2"))),
    sexp(int64_t{0}, int64_t{1})
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_x64_w1(auto body, auto u) {
  return xa_be_x64_leaf_div_ok_p(
    body,
    al_list(al_cons("q", al_cons(al_sym("w1"), u))),
    sexp(int64_t{6}, int64_t{7})
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_a64_w1(auto body, auto u) {
  return xa_be_a64_leaf_div_ok_p(
    body,
    al_list(al_cons("q", al_cons(al_sym("w1"), u))),
    sexp(int64_t{0}, int64_t{1})
  );
}

/// Neon R1 HIGH-1 / Sol R1 B1 live probes: a `sar 3` / `asr #3` link is stepped only under the division's own `Z` witness,
/// a W1 chain is evaluated to its exact 64-bit word, and an exact W1 identity pins the materialized word.
[[nodiscard]] AlVal xa_be_leaf_st_div_r2_cases() {
  const auto nx = sexp(
    sexp(int64_t{0}, ".Lleaf_t"),
    sexp(int64_t{28}, int64_t{1}, int64_t{1}),
    sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
    sexp(int64_t{36}, int64_t{1}, int64_t{3}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{1},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{1})
      )
    ),
    sexp(int64_t{21})
  );
  const auto na = sexp(
    sexp(al_sym("lbl"), ".Lleaf_a64_t"),
    sexp(al_sym("cbz"), int64_t{1}, ".Lleaf_bail_t"),
    sexp(al_sym("sbfm"), int64_t{1}, int64_t{1}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("udiv"),
      int64_t{0},
      int64_t{0},
      int64_t{1},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{1})
      )
    ),
    sexp(al_sym("ret"))
  );
  return al_list(
    al_list(
      "r2-x64-sar3-without-z-witness-rejected",
      xa_be_x64_leaf_div_ok_p(nx, sexp(sexp("q", al_sym("w2"))), sexp(int64_t{1})),
      nullptr
    ),
    al_list(
      "r2-x64-sar3-with-z-witness-accepted",
      xa_be_x64_leaf_div_ok_p(
        nx,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{1})
      ),
      true
    ),
    al_list(
      "r2-x64-copy-sar3-without-z-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{1}, int64_t{1}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{3}, int64_t{1}),
          sexp(int64_t{36}, int64_t{3}, int64_t{3}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{3},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{3})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "r2-x64-sar3-no-witnesses-rejected",
      xa_be_x64_leaf_div_ok_p(nx, nullptr, sexp(int64_t{1})),
      nullptr
    ),
    al_list(
      "r2-x64-w1-identity-mismatch-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{9}
      ),
      nullptr
    ),
    al_list(
      "r2-x64-w1-identity-exact-accepted",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      true
    ),
    al_list(
      "r2-a64-asr3-without-z-witness-rejected",
      xa_be_a64_leaf_div_ok_p(na, sexp(sexp("q", al_sym("w2"))), sexp(int64_t{1})),
      nullptr
    ),
    al_list(
      "r2-a64-asr3-with-z-witness-accepted",
      xa_be_a64_leaf_div_ok_p(
        na,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{1})
      ),
      true
    ),
    al_list(
      "r2-a64-copy-asr3-without-z-rejected",
      xa_be_a64_leaf_div_ok_p(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(al_sym("sbfm"), int64_t{2}, int64_t{1}, int64_t{3}, int64_t{63}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "r2-a64-movz1-movk0-zero-word-rejected",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "r2-a64-movz1-movk0-zero-word-rejected-w2",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "r2-a64-movn-movk-chain-zero-rejected",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movn"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{0}, int64_t{1}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{0}, int64_t{2}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{0}, int64_t{3}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{1}
      ),
      nullptr
    ),
    al_list(
      "r2-a64-movz-movk-chain-exact-word",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{26505}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{9029}, int64_t{1}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{1}, int64_t{2}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{4886718345LL})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{4886718345LL}
      ),
      true
    ),
    al_list(
      "r2-a64-movk-chain-identity-mismatch",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{2}, int64_t{26505}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{2}, int64_t{9029}, int64_t{1}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{591751049})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{4886718345LL}
      ),
      nullptr
    ),
    al_list(
      "r2-a64-movn-word",
      xa_be_a64_leaf_imm_word(
        xa_air_list_to_vec(sexp(sexp(al_sym("movn"), int64_t{2}, int64_t{4660}, int64_t{0}))),
        int64_t{0},
        int64_t{2},
        nullptr
      ),
      al_big_int("18446744073709546955")
    ),
    al_list(
      "r2-a64-bitmask-decode",
      xa_be_a64_leaf_bm_word(int64_t{0}, int64_t{0}, int64_t{39}),
      int64_t{71777214294589695LL}
    ),
    al_list(
      "r2-a64-orr-bitmask-exact",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("orr-bm0"), int64_t{2}, int64_t{31}, int64_t{0}, int64_t{39}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{71777214294589695LL})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{71777214294589695LL}
      ),
      true
    )
  );
}

/// Sol R2-H1: every MIR division is matched by its identity tag to its OWN AIR witness record (never a body-wide
/// authorization), `'none` and untagged / unknown / repeated identities fail, W1 is never satisfied by a zero test, the
/// `sar 3` / `asr #3` link needs a MIR low3-zero proof of its input from the tagged entry registers, and the dividend and
/// divisor registers are bound to the AIR operand locations of the tag. Each probe runs on both ISAs.
[[nodiscard]] AlVal xa_be_leaf_st_div_r3_cases() {
  const auto x2 = sexp(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{4}, int64_t{11}, int64_t{11}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q1",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("imm"), int64_t{11})
      )
    ),
    sexp(int64_t{4}, int64_t{11}, int64_t{13}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q2",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("imm"), int64_t{13})
      )
    ),
    sexp(int64_t{21})
  );
  const auto a2 = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("movz"), int64_t{2}, int64_t{11}, int64_t{0}),
    sexp(
      al_sym("udiv"),
      int64_t{0},
      int64_t{0},
      int64_t{2},
      sexp(
        al_sym("xa-div"),
        "q1",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("imm"), int64_t{11})
      )
    ),
    sexp(al_sym("movz"), int64_t{3}, int64_t{13}, int64_t{0}),
    sexp(
      al_sym("udiv"),
      int64_t{0},
      int64_t{0},
      int64_t{3},
      sexp(
        al_sym("xa-div"),
        "q2",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("imm"), int64_t{13})
      )
    ),
    sexp(al_sym("ret"))
  );
  const auto xz = sexp(
    sexp(int64_t{0}, ".L0"),
    sexp(int64_t{28}, int64_t{6}, int64_t{6}),
    sexp(int64_t{5}, "e", ".Lb"),
    sexp(int64_t{1}, int64_t{1}, int64_t{6}),
    sexp(int64_t{36}, int64_t{1}, int64_t{3}),
    sexp(int64_t{1}, int64_t{11}, int64_t{1}),
    sexp(int64_t{163}, int64_t{2}, int64_t{2}),
    sexp(
      int64_t{65},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{1})
      )
    ),
    sexp(int64_t{21})
  );
  const auto az = sexp(
    sexp(al_sym("lbl"), ".L0"),
    sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{1}, int64_t{3}, int64_t{63}),
    sexp(
      al_sym("udiv"),
      int64_t{0},
      int64_t{0},
      int64_t{2},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{0}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(al_sym("ret"))
  );
  return al_list(
    al_list(
      "r3-x64-multi-w1-mismatch-rejected",
      xa_be_x64_leaf_div_ok_p(
        x2,
        sexp(
          al_cons("q1", al_cons(al_sym("w1"), int64_t{3})),
          al_cons("q2", al_cons(al_sym("w1"), int64_t{5}))
        ),
        nullptr
      ),
      nullptr
    ),
    al_list(
      "r3-x64-multi-w1-exact-accepted",
      xa_be_x64_leaf_div_ok_p(
        x2,
        sexp(
          al_cons("q1", al_cons(al_sym("w1"), int64_t{11})),
          al_cons("q2", al_cons(al_sym("w1"), int64_t{13}))
        ),
        nullptr
      ),
      true
    ),
    al_list(
      "r3-x64-multi-w1-swapped-identity-rejected",
      xa_be_x64_leaf_div_ok_p(
        x2,
        sexp(
          al_cons("q1", al_cons(al_sym("w1"), int64_t{13})),
          al_cons("q2", al_cons(al_sym("w1"), int64_t{11}))
        ),
        nullptr
      ),
      nullptr
    ),
    al_list(
      "r3-a64-multi-w1-mismatch-rejected",
      xa_be_a64_leaf_div_ok_p(
        a2,
        sexp(
          al_cons("q1", al_cons(al_sym("w1"), int64_t{3})),
          al_cons("q2", al_cons(al_sym("w1"), int64_t{5}))
        ),
        nullptr
      ),
      nullptr
    ),
    al_list(
      "r3-a64-multi-w1-exact-accepted",
      xa_be_a64_leaf_div_ok_p(
        a2,
        sexp(
          al_cons("q1", al_cons(al_sym("w1"), int64_t{11})),
          al_cons("q2", al_cons(al_sym("w1"), int64_t{13}))
        ),
        nullptr
      ),
      true
    ),
    al_list(
      "r3-a64-multi-w1-swapped-identity-rejected",
      xa_be_a64_leaf_div_ok_p(
        a2,
        sexp(
          al_cons("q1", al_cons(al_sym("w1"), int64_t{13})),
          al_cons("q2", al_cons(al_sym("w1"), int64_t{11}))
        ),
        nullptr
      ),
      nullptr
    ),
    al_list(
      "r3-x64-none-witness-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("none"))),
        nullptr
      ),
      nullptr
    ),
    al_list(
      "r3-x64-none-witness-zero-test-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("none"))),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "r3-a64-none-witness-rejected",
      xa_be_a64_leaf_div_ok_p(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("q", al_sym("none"))),
        nullptr
      ),
      nullptr
    ),
    al_list(
      "r3-a64-none-witness-zero-test-rejected",
      xa_be_a64_leaf_div_ok_p(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(sexp("q", al_sym("none"))),
        sexp(int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "r3-x64-w1-bypass-by-je-zero-test-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-x64-w1-bypass-by-jne-zero-test-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "ne", ".L1"),
          sexp(int64_t{7}, ".Lb"),
          sexp(int64_t{0}, ".L1"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-a64-w1-bypass-by-cbz-rejected",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-a64-w1-bypass-by-cbnz-rejected",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbnz"), int64_t{1}, ".L1"),
          sexp(al_sym("b"), ".Lb"),
          sexp(al_sym("lbl"), ".L1"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-x64-w2z-tagged-source-accepted",
      xa_be_x64_leaf_div_ok_p(
        xz,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6})
      ),
      true
    ),
    al_list(
      "r3-x64-w2z-unconstrained-source-rejected",
      xa_be_x64_leaf_div_ok_p(
        xz,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{7})
      ),
      nullptr
    ),
    al_list(
      "r3-x64-w2z-test-on-other-register-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{7}, int64_t{7}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{1}, int64_t{6}),
          sexp(int64_t{36}, int64_t{1}, int64_t{3}),
          sexp(int64_t{1}, int64_t{11}, int64_t{1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6}, int64_t{7})
      ),
      nullptr
    ),
    al_list(
      "r3-x64-w2z-source-clobbered-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{11}, int64_t{6}, int64_t{1}),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{1}, int64_t{6}),
          sexp(int64_t{36}, int64_t{1}, int64_t{3}),
          sexp(int64_t{1}, int64_t{11}, int64_t{1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "r3-x64-w2z-other-division-witness-rejected",
      xa_be_x64_leaf_div_ok_p(
        xz,
        sexp(sexp("q", al_sym("w2")), al_cons("p", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "r3-a64-w2z-tagged-source-accepted",
      xa_be_a64_leaf_div_ok_p(
        az,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{1})
      ),
      true
    ),
    al_list(
      "r3-a64-w2z-unconstrained-source-rejected",
      xa_be_a64_leaf_div_ok_p(
        az,
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{0})
      ),
      nullptr
    ),
    al_list(
      "r3-a64-w2z-test-on-other-register-rejected",
      xa_be_a64_leaf_div_ok_p(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{0}, ".Lb"),
          sexp(al_sym("sbfm"), int64_t{2}, int64_t{1}, int64_t{3}, int64_t{63}),
          sexp(
            al_sym("udiv"),
            int64_t{3},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{0}, int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "r3-a64-w2z-source-clobbered-rejected",
      xa_be_a64_leaf_div_ok_p(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(al_sym("sbfm"), int64_t{2}, int64_t{1}, int64_t{3}, int64_t{63}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{2},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "r3-a64-w2z-other-division-witness-rejected",
      xa_be_a64_leaf_div_ok_p(
        az,
        sexp(sexp("q", al_sym("w2")), al_cons("p", al_cons(al_sym("w2"), true))),
        sexp(int64_t{1})
      ),
      nullptr
    ),
    al_list(
      "r3-x64-untagged-division-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(int64_t{65}, int64_t{11}),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-x64-repeated-identity-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-a64-untagged-division-rejected",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("udiv"), int64_t{0}, int64_t{0}, int64_t{1}),
          sexp(al_sym("ret"))
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-a64-repeated-identity-rejected",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-x64-two-divs-own-witnesses-accepted",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{1}, int64_t{6}),
          sexp(int64_t{36}, int64_t{1}, int64_t{3}),
          sexp(int64_t{1}, int64_t{11}, int64_t{1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "a",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "b",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(
          al_cons("a", al_cons(al_sym("w2"), true)),
          al_cons("b", al_cons(al_sym("w1"), int64_t{7}))
        ),
        sexp(int64_t{6})
      ),
      true
    ),
    al_list(
      "r3-x64-two-divs-crossed-witnesses-rejected",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{1}, int64_t{6}),
          sexp(int64_t{36}, int64_t{1}, int64_t{3}),
          sexp(int64_t{1}, int64_t{11}, int64_t{1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "a",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "b",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(
          al_cons("a", al_cons(al_sym("w1"), int64_t{7})),
          al_cons("b", al_cons(al_sym("w2"), true))
        ),
        sexp(int64_t{6})
      ),
      nullptr
    ),
    al_list(
      "r3-x64-unsigned-dividend-bound",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      true
    ),
    al_list(
      "r3-x64-unsigned-rax-not-the-air-dividend-rejected",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{1}, int64_t{0}, int64_t{1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      nullptr
    ),
    al_list(
      "r3-x64-dividend-location-rewritten-rejected",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{4}, int64_t{7}, int64_t{5}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      nullptr
    ),
    al_list(
      "r3-x64-dividend-in-rdx-read-before-clobber",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{1}, int64_t{0}, int64_t{2}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{2}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      true
    ),
    al_list(
      "r3-x64-divisor-not-the-air-divisor-rejected",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{8})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      nullptr
    ),
    al_list(
      "r3-x64-signed-guard-bound-to-air-operands",
      xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(nullptr)),
      true
    ),
    al_list(
      "r3-x64-signed-guard-other-air-dividend-rejected",
      xa_be_x64_leaf_div_ok_p(
        xa_be_leaf_st_subst_tag(
          xa_be_leaf_st_sdiv_body(nullptr),
          sexp(
            al_sym("xa-div"),
            "q",
            al_cons(al_sym("gpr"), int64_t{1}),
            al_cons(al_sym("gpr"), int64_t{6})
          )
        ),
        sexp(sexp("q", al_sym("w2"))),
        sexp(int64_t{6}, int64_t{7})
      ),
      nullptr
    ),
    al_list(
      "r3-x64-const-dividend-bound",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{4}, int64_t{0}, int64_t{5}),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("imm"), int64_t{5}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      true
    ),
    al_list(
      "r3-x64-const-dividend-mismatch-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{4}, int64_t{0}, int64_t{5}),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("imm"), int64_t{6}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r3-a64-dividend-not-the-air-dividend-rejected",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{2},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "r3-a64-dividend-copy-bound",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(al_sym("mov-rr"), int64_t{2}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{3},
            int64_t{2},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      true
    ),
    al_list(
      "r3-a64-dividend-location-rewritten-rejected",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(al_sym("mov-rr"), int64_t{2}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{5}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{3},
            int64_t{2},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "r3-a64-divisor-not-the-air-divisor-rejected",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{4})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "r3-x64-divisor-location-copied-from-chain-bound",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{1}, int64_t{6}),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      true
    ),
    al_list(
      "r3-a64-divisor-location-copied-from-chain-bound",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(al_sym("mov-rr"), int64_t{2}, int64_t{1}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      true
    ),
    al_list(
      "r3-a64-divisor-location-copied-then-rewritten-rejected",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(al_sym("mov-rr"), int64_t{2}, int64_t{1}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{5}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "r3-a64-copy-prop-keeps-identity",
      xa_be_leaf_keep_div_tag(
        sexp(
          al_sym("sdiv"),
          int64_t{0},
          int64_t{2},
          int64_t{1},
          sexp(
            al_sym("xa-div"),
            "q",
            al_cons(al_sym("gpr"), int64_t{2}),
            al_cons(al_sym("gpr"), int64_t{1})
          )
        ),
        sexp(al_sym("sdiv"), int64_t{0}, int64_t{3}, int64_t{1})
      ),
      sexp(
        al_sym("sdiv"),
        int64_t{0},
        int64_t{3},
        int64_t{1},
        sexp(
          al_sym("xa-div"),
          "q",
          al_cons(al_sym("gpr"), int64_t{2}),
          al_cons(al_sym("gpr"), int64_t{1})
        )
      )
    ),
    al_list(
      "r3-strip-div-tags",
      xa_be_leaf_strip_div_tags(
        sexp(
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(int64_t{1}, int64_t{0}, int64_t{7})
        ),
        nullptr
      ),
      sexp(
        sexp(int64_t{65}, int64_t{11}),
        sexp(al_sym("udiv"), int64_t{0}, int64_t{0}, int64_t{1}),
        sexp(int64_t{1}, int64_t{0}, int64_t{7})
      )
    ),
    al_list(
      "r4-x64-sol-r3-h1-unrelated-rdx-min-before-xor-rejected-by-driver",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r4_udiv(sexp(sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}))),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r4-x64-sol-r3-h1-unrelated-rdx-123-before-xor-rejected-by-driver",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r4_udiv(sexp(sexp(int64_t{4}, int64_t{2}, int64_t{123}))),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r4-x64-unsigned-dividend-in-rdx-read-before-xor-accepted-by-driver",
      xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv(nullptr), sexp(sexp("q", al_sym("w2")))),
      int64_t{2}
    ),
    al_list(
      "r4-x64-unsigned-dividend-read-after-own-xor-rejected",
      xa_be_leaf_st_x64_drv(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(int64_t{1}, int64_t{0}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{2}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r4-x64-unsigned-divisor-in-rdx-read-after-own-xor-rejected",
      xa_be_leaf_st_x64_drv(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{28}, int64_t{2}, int64_t{2}),
          sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(int64_t{1}, int64_t{11}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r4-x64-unsigned-branch-inside-xor-shadow-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(int64_t{28}, int64_t{11}, int64_t{11}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "r4-x64-signed-guard-dividend-in-rdx-accepted-by-driver",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r4_sdiv(nullptr, nullptr),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{2}
    ),
    al_list(
      "r4-x64-signed-guard-dividend-in-rdx-accepted",
      xa_be_leaf_st_x64_div(xa_be_leaf_st_r4_sdiv(nullptr, nullptr)),
      true
    ),
    al_list(
      "r4-x64-signed-dividend-read-after-guard-min-rejected",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r4_sdiv(nullptr, sexp(sexp(int64_t{1}, int64_t{0}, int64_t{2}))),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r4-x64-signed-unrelated-rdx-min-before-guard-rejected",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r4_sdiv(
          sexp(sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1})),
          nullptr
        ),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r5-x64-neon-r4-h1-probe-a-guard-min-first-rejected-by-driver",
      xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a(nullptr), sexp(sexp("q", al_sym("w2")))),
      int64_t{0}
    ),
    al_list(
      "r5-x64-neon-r4-h1-probe-b-jne-fallthrough-loops-back-rejected-by-driver",
      xa_be_leaf_st_x64_drv(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{28}, int64_t{2}, int64_t{2}),
          sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
          sexp(int64_t{0}, ".Ltop"),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{1}, int64_t{11}, int64_t{2}),
          sexp(int64_t{10}, int64_t{11}, int64_t{-1}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{22}, int64_t{0}, int64_t{2}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{28}, int64_t{2}, int64_t{2}),
          sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
          sexp(int64_t{7}, ".Ltop"),
          sexp(int64_t{0}, ".Lok"),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r5-x64-rdx-min-kept-by-add-after-guard-rejected-by-driver",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r5_a(sexp(sexp(int64_t{11}, int64_t{2}, int64_t{0}))),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r5-x64-rdx-min-kept-by-cmov-after-guard-rejected-by-driver",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r5_a(sexp(sexp(int64_t{76}, "ne", int64_t{2}, int64_t{1}))),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r5-x64-signed-guard-divisor-in-rdx-accepted-by-driver",
      xa_be_leaf_st_x64_drv(
        sexp(
          sexp(int64_t{0}, "f"),
          sexp(int64_t{28}, int64_t{2}, int64_t{2}),
          sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
          sexp(int64_t{1}, int64_t{11}, int64_t{2}),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{10}, int64_t{11}, int64_t{-1}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{22}, int64_t{0}, int64_t{2}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{7}, ".Ldn"),
          sexp(int64_t{0}, ".Lok"),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{2})
            )
          ),
          sexp(int64_t{0}, ".Ldn"),
          sexp(int64_t{21})
        ),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{2}
    ),
    al_list(
      "r5-x64-loop-rdx-redefined-before-read-accepted-by-driver",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r5_loop(sexp(int64_t{1}, int64_t{2}, int64_t{6})),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{2}
    ),
    al_list(
      "r5-x64-loop-rdx-kept-by-add-rejected-by-driver",
      xa_be_leaf_st_x64_drv(
        xa_be_leaf_st_r5_loop(sexp(int64_t{11}, int64_t{2}, int64_t{0})),
        sexp(sexp("q", al_sym("w2")))
      ),
      int64_t{0}
    ),
    al_list(
      "r5-x64-min-shadow-follows-jne-fallthrough-stops-at-cqo",
      [&]() -> AlVal {
        const auto v = xa_air_list_to_vec(xa_be_leaf_st_r5_a(nullptr));
        const auto m = xa_be_x64_leaf_min_reach(
          v,
          xa_be_leaf_mir_labels(v, int64_t{0}, int64_t{0}, AlMap{}),
          int64_t{5},
          int64_t{17}
        );
        return al_list(
          al_has(m, int64_t{5}),
          al_has(m, int64_t{7}),
          al_has(m, int64_t{8}),
          al_has(m, int64_t{10}),
          al_has(m, int64_t{15}),
          al_has(m, int64_t{16}),
          al_has(m, int64_t{17})
        );
      }(),
      sexp(true, true, true, true, true, nullptr, nullptr)
    )
  );
}

/// Neon R4-H1 fixtures (synthetic final MIR for the full checked driver): Neon's probe A, the AIR divisor in rdx, its
/// guard's INT64_MIN compare and `jne ok` first, `mid` on the `jne` fallthrough, then a zero test of rdx and its copy into
/// r11 ahead of the `cmp r11, -1; jne ok` half; and a loop whose overflow path jumps back to a top `redef` of rdx ahead
/// of the same copy.
[[nodiscard]] AlVal xa_be_leaf_st_r5_a(auto mid) {
  return xa_append_fast(
    al_list(
      sexp(int64_t{0}, "f"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{1}, int64_t{11}, int64_t{2}),
      sexp(int64_t{28}, int64_t{11}, int64_t{11}),
      sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
      sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
      sexp(int64_t{22}, int64_t{0}, int64_t{2}),
      sexp(int64_t{5}, "ne", ".Lok")
    ),
    xa_append_fast(
      mid,
      al_list(
        sexp(int64_t{28}, int64_t{2}, int64_t{2}),
        sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
        sexp(int64_t{1}, int64_t{11}, int64_t{2}),
        sexp(int64_t{10}, int64_t{11}, int64_t{-1}),
        sexp(int64_t{5}, "ne", ".Lok"),
        sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
        sexp(int64_t{7}, ".Ldn"),
        sexp(int64_t{0}, ".Lok"),
        sexp(int64_t{52}),
        sexp(
          int64_t{66},
          int64_t{11},
          sexp(
            al_sym("xa-div"),
            "q",
            al_cons(al_sym("gpr"), int64_t{7}),
            al_cons(al_sym("gpr"), int64_t{2})
          )
        ),
        sexp(int64_t{0}, ".Ldn"),
        sexp(int64_t{21})
      )
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_r5_loop(auto redef) {
  return al_list(
    sexp(int64_t{0}, "f"),
    sexp(int64_t{0}, ".Ltop"),
    redef,
    sexp(int64_t{28}, int64_t{2}, int64_t{2}),
    sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
    sexp(int64_t{1}, int64_t{0}, int64_t{7}),
    sexp(int64_t{1}, int64_t{11}, int64_t{2}),
    sexp(int64_t{10}, int64_t{11}, int64_t{-1}),
    sexp(int64_t{5}, "ne", ".Lok"),
    sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
    sexp(int64_t{22}, int64_t{0}, int64_t{2}),
    sexp(int64_t{5}, "ne", ".Lok"),
    sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
    sexp(int64_t{7}, ".Ltop"),
    sexp(int64_t{0}, ".Lok"),
    sexp(int64_t{52}),
    sexp(
      int64_t{66},
      int64_t{11},
      sexp(
        al_sym("xa-div"),
        "q",
        al_cons(al_sym("gpr"), int64_t{7}),
        al_cons(al_sym("gpr"), int64_t{2})
      )
    ),
    sexp(int64_t{21})
  );
}

/// Sol R3-H1 fixtures (synthetic final MIR for the full checked driver; entry label "f", c-sym "t"): the AIR dividend in
/// rdx and the divisor in rsi, zero-tested, copied into r11 and rax, then `pre` before the division's own `xor edx, edx`
/// and the unsigned `div r11`; resp. the selector's signed INT64_MIN / -1 guard with `pre` before it and `mid` right after
/// its `mov rdx, INT64_MIN`.
[[nodiscard]] AlVal xa_be_leaf_st_r4_udiv(auto pre) {
  return xa_append_fast(
    al_list(
      sexp(int64_t{0}, "f"),
      sexp(int64_t{28}, int64_t{6}, int64_t{6}),
      sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
      sexp(int64_t{1}, int64_t{11}, int64_t{6}),
      sexp(int64_t{1}, int64_t{0}, int64_t{2})
    ),
    xa_append_fast(
      pre,
      al_list(
        sexp(int64_t{163}, int64_t{2}, int64_t{2}),
        sexp(
          int64_t{65},
          int64_t{11},
          sexp(
            al_sym("xa-div"),
            "q",
            al_cons(al_sym("gpr"), int64_t{2}),
            al_cons(al_sym("gpr"), int64_t{6})
          )
        ),
        sexp(int64_t{21})
      )
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_r4_sdiv(auto pre, auto mid) {
  return xa_append_fast(
    al_list(
      sexp(int64_t{0}, "f"),
      sexp(int64_t{28}, int64_t{6}, int64_t{6}),
      sexp(int64_t{5}, "e", ".Lleaf_bail_t"),
      sexp(int64_t{1}, int64_t{11}, int64_t{6}),
      sexp(int64_t{1}, int64_t{0}, int64_t{2})
    ),
    xa_append_fast(
      pre,
      xa_append_fast(
        al_list(
          sexp(int64_t{10}, int64_t{11}, int64_t{-1}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1})
        ),
        xa_append_fast(
          mid,
          al_list(
            sexp(int64_t{22}, int64_t{0}, int64_t{2}),
            sexp(int64_t{5}, "ne", ".Lok"),
            sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
            sexp(int64_t{7}, ".Ldn"),
            sexp(int64_t{0}, ".Lok"),
            sexp(int64_t{52}),
            sexp(
              int64_t{66},
              int64_t{11},
              sexp(
                al_sym("xa-div"),
                "q",
                al_cons(al_sym("gpr"), int64_t{2}),
                al_cons(al_sym("gpr"), int64_t{6})
              )
            ),
            sexp(int64_t{0}, ".Ldn"),
            sexp(int64_t{21})
          )
        )
      )
    )
  );
}

/// Tier of the full checked x86-64 clone driver on synthetic final MIR ir (register-only volatile SysV target, tagged
/// entry registers rsi and rdi) under the per-division witness table wits: 1 or 2 when accepted with every division tag
/// stripped, 0 when declined, -1 when a tag survives.
[[nodiscard]] AlVal xa_be_leaf_st_x64_drv(auto ir, auto wits) {
  const auto r = xa_be_x64_leaf_u_clone_checked(
    ir,
    "f",
    "t",
    sexp(int64_t{6}, int64_t{7}),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    wits
  );
  if (al_is_null(r)) {
    return int64_t{0};
  } else if (al_truthy(xa_be_leaf_st_tagged_p(al_at_c<0>(r)))) {
    return int64_t{-1};
  } else {
    return al_at_c<1>(r);
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_tagged_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_truthy(xa_be_leaf_div_tag_p(xa_be_leaf_last(al_head(xs))))) {
    return true;
  } else {
    return xa_be_leaf_st_tagged_p(al_tail(xs));
  }
}

/// Body xs with every division identity tag (and every `tq` placeholder) replaced by tag.
[[nodiscard]] AlVal xa_be_leaf_st_subst_tag(auto xs, auto tag) {
  return xa_be_leaf_st_subst_tag_acc(xs, tag, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_st_subst_tag_acc(auto xs, auto tag, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy([&]() -> AlVal {
      const auto z = xa_be_leaf_last(al_head(xs));
      return al_or(al_eq(z, al_sym("tq")), [&]() -> AlVal { return xa_be_leaf_div_tag_p(z); });
    }())) {
    return xa_be_leaf_st_subst_tag_acc(
      al_tail(xs),
      tag,
      al_cons(xa_append_fast(xa_be_leaf_butlast(al_head(xs)), al_list(tag)), acc)
    );
  } else {
    return xa_be_leaf_st_subst_tag_acc(al_tail(xs), tag, al_cons(al_head(xs), acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_div_cases() {
  const auto tq = sexp(
    al_sym("xa-div"),
    "q",
    al_cons(al_sym("gpr"), int64_t{0}),
    al_cons(al_sym("gpr"), int64_t{6})
  );
  return al_list(
    al_list(
      "x64-w2-unsigned-ok",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      true
    ),
    al_list(
      "x64-w2-zf-producer-sar",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{36}, int64_t{6}, int64_t{3}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      true
    ),
    al_list(
      "x64-w2-sar-link-ok",
      xa_be_x64_leaf_div_ok_p(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{1}, int64_t{6}),
          sexp(int64_t{36}, int64_t{1}, int64_t{3}),
          sexp(int64_t{1}, int64_t{11}, int64_t{1}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(int64_t{21})
        ),
        sexp(al_cons("q", al_cons(al_sym("w2"), true))),
        sexp(int64_t{6})
      ),
      true
    ),
    al_list(
      "x64-divisor-rewritten",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{28}, int64_t{6}, int64_t{6}),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{11}, int64_t{6}, int64_t{1}),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-flag-clobber-add",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{28}, int64_t{6}, int64_t{6}),
            sexp(int64_t{23}, int64_t{8}, int64_t{9}),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-flag-clobber-shl-cl",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{28}, int64_t{6}, int64_t{6}),
            sexp(int64_t{57}, int64_t{8}),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-flag-clobber-unknown",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{28}, int64_t{6}, int64_t{6}),
            sexp(int64_t{999}, int64_t{8}),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-label-between-test-and-je",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{28}, int64_t{6}, int64_t{6}),
            sexp(int64_t{0}, ".Lm"),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21}),
            sexp(int64_t{0}, ".Lz"),
            sexp(int64_t{10}, int64_t{6}, int64_t{1}),
            sexp(int64_t{7}, ".Lm")
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-zf-producer-imul",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{37}, int64_t{6}, int64_t{6}),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-zf-producer-shift-0",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{34}, int64_t{6}, int64_t{64}),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-test-other-reg",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{28}, int64_t{7}, int64_t{7}),
            sexp(int64_t{5}, "e", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-jne-polarity",
      xa_be_leaf_st_x64_div(
        xa_be_leaf_st_subst_tag(
          sexp(
            sexp(int64_t{0}, ".L0"),
            sexp(int64_t{28}, int64_t{6}, int64_t{6}),
            sexp(int64_t{5}, "ne", ".Lb"),
            sexp(int64_t{1}, int64_t{11}, int64_t{6}),
            sexp(int64_t{163}, int64_t{2}, int64_t{2}),
            sexp(int64_t{65}, int64_t{11}, al_sym("tq")),
            sexp(int64_t{21})
          ),
          tq
        )
      ),
      nullptr
    ),
    al_list(
      "x64-w1-nonzero",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      true
    ),
    al_list(
      "x64-w1-zero",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{0}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{0})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{0}
      ),
      nullptr
    ),
    al_list(
      "x64-w1-2^64-normalizes-to-0",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, al_big_int("18446744073709551616")),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{0})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "x64-w2-constant-divisor-rejected",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        )
      ),
      nullptr
    ),
    al_list(
      "x64-unsigned-no-rdx-zero",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "x64-unsigned-rdx-rewritten",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(int64_t{4}, int64_t{2}, int64_t{5}),
          sexp(
            int64_t{65},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "x64-div-r32-rejected",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{163}, int64_t{2}, int64_t{2}),
          sexp(
            int64_t{238},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "x64-signed-guard-ok",
      xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(nullptr)),
      true
    ),
    al_list(
      "x64-signed-write-after-cqo",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{4}, int64_t{0}, int64_t{5}),
          sexp(int64_t{52}),
          sexp(int64_t{4}, int64_t{2}, int64_t{0}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("imm"), int64_t{5}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "x64-signed-const-dividend",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{4}, int64_t{0}, int64_t{5}),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("imm"), int64_t{5}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      true
    ),
    al_list(
      "x64-signed-const-int64-min",
      xa_be_leaf_st_x64_w1(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{4}, int64_t{11}, int64_t{7}),
          sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("imm"), al_big_int("9223372036854775808")),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(int64_t{21})
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "x64-signed-extra-jump-into-ok",
      xa_be_leaf_st_x64_div(al_cons(sexp(int64_t{0}, ".Lpre"), al_cons(sexp(int64_t{28}, int64_t{6}, int64_t{6}), al_cons(sexp(int64_t{5}, "e", ".Lb"), al_cons(sexp(int64_t{5}, "s", ".Lok"), al_tail(xa_be_leaf_st_sdiv_body(nullptr))))))),
      nullptr
    ),
    al_list(
      "x64-signed-guard-other-divisor",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{10}, int64_t{1}, int64_t{-1}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{22}, int64_t{0}, int64_t{2}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{7}, ".Ldn"),
          sexp(int64_t{0}, ".Lok"),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{0}, ".Ldn"),
          sexp(int64_t{21})
        )
      ),
      nullptr
    ),
    al_list(
      "x64-signed-rmin-rewritten",
      xa_be_leaf_st_x64_div(
        sexp(
          sexp(int64_t{0}, ".L0"),
          sexp(int64_t{28}, int64_t{6}, int64_t{6}),
          sexp(int64_t{5}, "e", ".Lb"),
          sexp(int64_t{1}, int64_t{11}, int64_t{6}),
          sexp(int64_t{1}, int64_t{0}, int64_t{7}),
          sexp(int64_t{10}, int64_t{11}, int64_t{-1}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{2}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{11}, int64_t{2}, int64_t{1}),
          sexp(int64_t{22}, int64_t{0}, int64_t{2}),
          sexp(int64_t{5}, "ne", ".Lok"),
          sexp(int64_t{4}, int64_t{0}, int64_t{-9223372036854775807LL-1}),
          sexp(int64_t{7}, ".Ldn"),
          sexp(int64_t{0}, ".Lok"),
          sexp(int64_t{52}),
          sexp(
            int64_t{66},
            int64_t{11},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{7}),
              al_cons(al_sym("gpr"), int64_t{6})
            )
          ),
          sexp(int64_t{0}, ".Ldn"),
          sexp(int64_t{21})
        )
      ),
      nullptr
    ),
    al_list(
      "a64-cbz-witness",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(
            al_sym("sdiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      true
    ),
    al_list(
      "a64-cmp-beq-witness",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
          sexp(al_sym("bcond"), "eq", ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      true
    ),
    al_list(
      "a64-cbnz-taken-witness",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbnz"), int64_t{1}, ".L1"),
          sexp(al_sym("b"), ".Lb"),
          sexp(al_sym("lbl"), ".L1"),
          sexp(
            al_sym("sdiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      true
    ),
    al_list(
      "a64-cbnz-fallthrough",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbnz"), int64_t{1}, ".Lb"),
          sexp(
            al_sym("sdiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "a64-divisor-rewritten-after-cbz",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cbz"), int64_t{1}, ".Lb"),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{1}),
          sexp(
            al_sym("sdiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "a64-flag-clobber-adds",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
          sexp(al_sym("adds-r"), int64_t{2}, int64_t{2}, int64_t{3}),
          sexp(al_sym("bcond"), "eq", ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "a64-flag-clobber-tst-bm",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{2}, int64_t{0}, int64_t{7}),
          sexp(al_sym("bcond"), "eq", ".Lb"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "a64-w1-movz",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{7}
      ),
      true
    ),
    al_list(
      "a64-w1-movz-zero",
      xa_be_leaf_st_a64_w1(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"))
        ),
        int64_t{7}
      ),
      nullptr
    ),
    al_list(
      "a64-w2-constant-divisor-rejected",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("imm"), int64_t{7})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    ),
    al_list(
      "a64-no-witness",
      xa_be_leaf_st_a64_div(
        sexp(
          sexp(al_sym("lbl"), ".L0"),
          sexp(
            al_sym("udiv"),
            int64_t{0},
            int64_t{0},
            int64_t{1},
            sexp(
              al_sym("xa-div"),
              "q",
              al_cons(al_sym("gpr"), int64_t{0}),
              al_cons(al_sym("gpr"), int64_t{1})
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      nullptr
    )
  );
}

[[nodiscard]] AlVal xa_be_leaf_st_misc_cases() {
  const auto ops = sexp(
    sexp(al_sym("push-nonvol"), int64_t{2}, int64_t{3}),
    sexp(al_sym("push-nonvol"), int64_t{1}, int64_t{5})
  );
  const auto d = xa_be_x64_leaf_mk_desc(
    "sysv",
    sexp(int64_t{3}, int64_t{12}),
    nullptr,
    nullptr,
    int64_t{16}
  );
  const auto good = xa_be_x64_leaf_fast_body(
    "k",
    sexp(
      sexp(int64_t{0}, ".Lleaf_k"),
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{21})
    ),
    d,
    int64_t{1},
    nullptr
  );
  const auto bad = xa_append_fast(
    xa_be_leaf_st_take(good, int64_t{6}),
    sexp(
      sexp(int64_t{1}, int64_t{0}, int64_t{7}),
      sexp(int64_t{11}, int64_t{4}, int64_t{16}),
      sexp(int64_t{19}, int64_t{3}),
      sexp(int64_t{19}, int64_t{12}),
      sexp(int64_t{19}, int64_t{5}),
      sexp(int64_t{21})
    )
  );
  const auto ta = xa_be_leaf_iv_top();
  const auto za = xa_be_leaf_iv_norm(int64_t{0}, int64_t{800}, int64_t{0}, int64_t{800}, true);
  return al_list(
    al_list(
      "seh-leaf-alloc-no-fpreg",
      xa_obj_x64_leaf_unw_close(
        "xa_lf_fast_k",
        sexp(int64_t{12}, int64_t{4}, int64_t{24}),
        ops,
        int64_t{2},
        int64_t{6},
        int64_t{1}
      ),
      al_cons(int64_t{6}, al_cons(sexp(al_sym("alloc"), int64_t{6}, int64_t{24}), ops))
    ),
    al_list(
      "seh-non-leaf-fpreg",
      al_head(al_head(al_tail(xa_obj_x64_leaf_unw_close(
        "f",
        sexp(int64_t{12}, int64_t{4}, int64_t{24}),
        ops,
        int64_t{2},
        int64_t{6},
        int64_t{1}
      )))),
      al_sym("set-fpreg")
    ),
    al_list(
      "seh-leaf-with-push-imm-fpreg",
      al_head(al_head(al_tail(xa_obj_x64_leaf_unw_close(
        "xa_lf_fast_k",
        sexp(int64_t{12}, int64_t{4}, int64_t{24}),
        al_cons(sexp(al_sym("alloc"), int64_t{3}, int64_t{8}), ops),
        int64_t{3},
        int64_t{7},
        int64_t{2}
      )))),
      al_sym("set-fpreg")
    ),
    al_list(
      "seh-leaf-n0-fpreg",
      al_head(al_head(al_tail(xa_obj_x64_leaf_unw_close(
        "xa_lf_fast_k",
        sexp(int64_t{1}, int64_t{0}, int64_t{7}),
        ops,
        int64_t{2},
        int64_t{5},
        int64_t{1}
      )))),
      al_sym("set-fpreg")
    ),
    al_list(
      "shl-var-count-keeps-z",
      xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, sexp(al_sym("var"), "n"))),
      true
    ),
    al_list(
      "shl-var-count-non-z-top",
      xa_be_leaf_iv_top_p(xa_be_leaf_iv_shift("l.shl", ta, sexp(al_sym("var"), "n"))),
      true
    ),
    al_list(
      "shl-imm-1-keeps-z",
      xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, sexp(al_sym("imm-i"), int64_t{1}))),
      true
    ),
    al_list(
      "shl-imm-64-no-z",
      xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, sexp(al_sym("imm-i"), int64_t{64}))),
      nullptr
    ),
    al_list("final-ok-good", xa_be_x64_leaf_final_ok_p(good, d, int64_t{1}, "k"), true),
    al_list(
      "final-ok-wrong-pop-order",
      xa_be_x64_leaf_final_ok_p(bad, d, int64_t{1}, "k"),
      nullptr
    ),
    al_list(
      "final-ok-instr-after-pop",
      xa_be_x64_leaf_final_ok_p(
        xa_append_fast(
          xa_be_leaf_st_take(good, int64_t{9}),
          sexp(
            sexp(int64_t{1}, int64_t{0}, int64_t{7}),
            sexp(int64_t{19}, int64_t{5}),
            sexp(int64_t{21})
          )
        ),
        d,
        int64_t{1},
        "k"
      ),
      nullptr
    ),
    al_list(
      "final-ok-tier2-without-stub",
      xa_be_x64_leaf_final_ok_p(good, d, int64_t{2}, "k"),
      nullptr
    ),
    al_list(
      "md-decode-trunc-28",
      xa_be_leaf_md_decode(al_bytes_concat(al_list(al_bytes_u32(int64_t{1}), al_bytes_u32(int64_t{1}), xa_dw_zeros(int64_t{28})))),
      nullptr
    ),
    al_list(
      "md-decode-trunc-29",
      xa_be_leaf_md_decode(al_bytes_concat(al_list(al_bytes_u32(int64_t{1}), al_bytes_u32(int64_t{1}), xa_dw_zeros(int64_t{29})))),
      nullptr
    ),
    al_list(
      "md-decode-trunc-name",
      xa_be_leaf_md_decode(
        al_bytes_concat(al_list(
          al_bytes_u32(int64_t{1}),
          al_bytes_u32(int64_t{1}),
          xa_dw_zeros(int64_t{28}),
          al_bytes_byte(int64_t{50}),
          al_bytes_byte(int64_t{0})
        ))
      ),
      nullptr
    ),
    al_list(
      "md-decode-trunc-epi-hdr",
      xa_be_leaf_md_decode(
        al_bytes_concat(al_list(
          al_bytes_u32(int64_t{1}),
          al_bytes_u32(int64_t{1}),
          xa_dw_zeros(int64_t{27}),
          al_bytes_byte(int64_t{1}),
          al_bytes_byte(int64_t{0}),
          al_bytes_byte(int64_t{0})
        ))
      ),
      nullptr
    ),
    al_list(
      "md-decode-trunc-epi-ends",
      xa_be_leaf_md_decode(
        al_bytes_concat(al_list(
          al_bytes_u32(int64_t{1}),
          al_bytes_u32(int64_t{1}),
          xa_dw_zeros(int64_t{27}),
          al_bytes_byte(int64_t{1}),
          al_bytes_byte(int64_t{0}),
          al_bytes_byte(int64_t{0}),
          al_bytes_byte(int64_t{0}),
          al_bytes_byte(int64_t{4}),
          al_bytes_byte(int64_t{0}),
          al_bytes_byte(int64_t{0})
        ))
      ),
      nullptr
    )
  );
}

/// The first n elements of xs.
[[nodiscard]] AlVal xa_be_leaf_st_take(auto xs, auto n) {
  return xa_be_leaf_st_take_acc(xs, n, nullptr);
}

[[nodiscard]] AlVal xa_be_leaf_st_take_acc(auto xs, auto n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xa_be_leaf_st_take_acc(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Sol R1 C4: the complete fast body after frame expansion holds at most 2048 MIR instructions (labels excluded), on
/// x86-64 and AArch64 alike: a frameless Tier-1 body of exactly 2048 instructions passes, one of 2049 declines.
[[nodiscard]] AlVal xa_be_leaf_st_rep(auto x, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_leaf_st_rep(x, al_fx_sub(n, int64_t{1}), al_cons(x, acc));
  }
}

[[nodiscard]] AlVal xa_be_leaf_st_cap_cases() {
  const auto dx = xa_be_leaf_frameless_desc("x86-64", "sysv");
  const auto da = xa_be_leaf_frameless_desc("aarch64", "aapcs64");
  return al_list(
    al_list(
      "r2-x64-mir-cap-2048-accepted",
      xa_be_x64_leaf_final_ok_p(
        al_cons(sexp(int64_t{0}, "xa_lf_fast_f"), xa_be_leaf_st_rep(
          sexp(int64_t{1}, int64_t{0}, int64_t{0}),
          int64_t{2047},
          al_list(sexp(int64_t{21}))
        )),
        dx,
        int64_t{1},
        "f"
      ),
      true
    ),
    al_list(
      "r2-x64-mir-cap-2049-declines",
      xa_be_x64_leaf_final_ok_p(
        al_cons(sexp(int64_t{0}, "xa_lf_fast_f"), xa_be_leaf_st_rep(
          sexp(int64_t{1}, int64_t{0}, int64_t{0}),
          int64_t{2048},
          al_list(sexp(int64_t{21}))
        )),
        dx,
        int64_t{1},
        "f"
      ),
      nullptr
    ),
    al_list(
      "r2-a64-mir-cap-2048-accepted",
      xa_be_a64_leaf_final_ok_p(
        al_cons(sexp(al_sym("lbl"), "xa_lf_fast_f"), xa_be_leaf_st_rep(
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{0}),
          int64_t{2047},
          al_list(sexp(al_sym("ret")))
        )),
        da,
        int64_t{1},
        "f"
      ),
      true
    ),
    al_list(
      "r2-a64-mir-cap-2049-declines",
      xa_be_a64_leaf_final_ok_p(
        al_cons(sexp(al_sym("lbl"), "xa_lf_fast_f"), xa_be_leaf_st_rep(
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{0}),
          int64_t{2048},
          al_list(sexp(al_sym("ret")))
        )),
        da,
        int64_t{1},
        "f"
      ),
      nullptr
    ),
    al_list(
      "r2-mir-cap-labels-excluded",
      xa_be_leaf_mir_cap_ok_p(
        al_cons(sexp(int64_t{0}, "a"), al_cons(sexp(int64_t{0}, "b"), xa_be_leaf_st_rep(sexp(int64_t{1}, int64_t{0}, int64_t{0}), int64_t{2048}, nullptr))),
        int64_t{0}
      ),
      true
    )
  );
}

/// Item 4: x86-64 constant spill store op 142 `(142 5 off imm32)` positive and negative checks.
[[nodiscard]] AlVal xa_be_leaf_st_spill142_cases() {
  const auto mo = std::vector<AlVal>{true, int64_t{-32}, int64_t{0}};
  const auto rm = xa_be_x64_leaf_rmask(nullptr, nullptr);
  const auto ok = sexp(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{704});
  const auto bad_pos = sexp(int64_t{142}, int64_t{5}, int64_t{16}, int64_t{704});
  const auto bad_align = sexp(int64_t{142}, int64_t{5}, int64_t{-12}, int64_t{704});
  const auto bad_oob = sexp(int64_t{142}, int64_t{5}, int64_t{-40}, int64_t{704});
  const auto stk_ok = xa_be_leaf_x64_stk_at(
    std::vector<AlVal>{ok},
    int64_t{0},
    nullptr,
    int64_t{-32},
    int64_t{0},
    nullptr,
    AlMap{}
  );
  const auto stk_pos = xa_be_leaf_x64_stk_at(
    std::vector<AlVal>{bad_pos},
    int64_t{0},
    nullptr,
    int64_t{-32},
    int64_t{0},
    nullptr,
    AlMap{}
  );
  const auto stk_align = xa_be_leaf_x64_stk_at(
    std::vector<AlVal>{bad_align},
    int64_t{0},
    nullptr,
    int64_t{-32},
    int64_t{0},
    nullptr,
    AlMap{}
  );
  const auto stk_oob = xa_be_leaf_x64_stk_at(
    std::vector<AlVal>{bad_oob},
    int64_t{0},
    nullptr,
    int64_t{-32},
    int64_t{0},
    nullptr,
    AlMap{}
  );
  return al_list(
    al_list("spill142-spill-p-ok", xa_be_x64_leaf_spill_p(ok, mo), true),
    al_list(
      "spill142-mir-regs-ok",
      xa_be_x64_leaf_mir_regs(ok, AlMap{}, rm, nullptr, mo),
      int64_t{0}
    ),
    al_list(
      "spill142-pre-ins-ok",
      xa_be_x64_leaf_pre_ins_ex_p(ok, int64_t{-32}, int64_t{0}),
      true
    ),
    al_list("spill142-stk-at-ok", stk_ok, int64_t{0}),
    al_list(
      "spill142-remap-spills",
      xa_be_x64_leaf_remap_spills(al_list(ok), int64_t{-16}, nullptr),
      sexp(sexp(int64_t{142}, int64_t{5}, int64_t{-32}, int64_t{704}))
    ),
    al_list(
      "spill142-min-neg-rbp",
      xa_be_x64_leaf_min_neg_rbp(al_list(ok), int64_t{0}),
      int64_t{-16}
    ),
    al_list(
      "spill142-uses-rbp-off",
      xa_be_x64_leaf_uses_rbp_off_p(al_list(ok), int64_t{-16}),
      true
    ),
    al_list("spill142-rejects-pos-slot", xa_be_x64_leaf_spill_p(bad_pos, mo), nullptr),
    al_list("spill142-rejects-misaligned", xa_be_x64_leaf_spill_p(bad_align, mo), nullptr),
    al_list("spill142-rejects-oob", xa_be_x64_leaf_spill_p(bad_oob, mo), nullptr),
    al_list("spill142-stk-rejects-pos", stk_pos, al_sym("bad")),
    al_list("spill142-stk-rejects-align", stk_align, al_sym("bad")),
    al_list("spill142-stk-rejects-oob", stk_oob, al_sym("bad"))
  );
}

/// Part B backend self-test entry: "OK <n>" or raises.
[[nodiscard]] AlVal xa_be_leaf_backend_selftest() {
  const auto n = xa_be_leaf_st_loop(
    "xa-be-leaf-backend-selftest",
    xa_append_fast(
      xa_be_leaf_st_ctx_cases(),
      xa_append_fast(
        xa_be_leaf_st_tier_cases(),
        xa_append_fast(
          xa_be_leaf_st_desc_cases(),
          xa_append_fast(
            xa_be_leaf_st_mir_cases(),
            xa_append_fast(
              xa_be_leaf_st_flag_cases(),
              xa_append_fast(
                xa_be_leaf_st_prefix_cases(),
                xa_append_fast(
                  xa_be_leaf_st_div_cases(),
                  xa_append_fast(
                    xa_be_leaf_st_div_r2_cases(),
                    xa_append_fast(
                      xa_be_leaf_st_div_r3_cases(),
                      xa_append_fast(
                        xa_be_leaf_st_cap_cases(),
                        xa_append_fast(xa_be_leaf_st_misc_cases(), xa_be_leaf_st_spill142_cases())
                      )
                    )
                  )
                )
              )
            )
          )
        )
      )
    ),
    int64_t{0}
  );
  return al_cat("OK ", al_str(n));
}

