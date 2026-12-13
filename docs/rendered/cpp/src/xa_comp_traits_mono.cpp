// [Alien pure view (cpp) | 229 fns, 0 structs | 0 effectful]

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xa_tr_rawvar_list(auto rvs, auto acc);
[[nodiscard]] AlVal xa_tr_inst_ty(auto raw, auto tyenv, auto tpset);
[[nodiscard]] AlVal xa_tr_list_ty_p(auto ty);
[[nodiscard]] AlVal xa_tr_inst_ret(auto rawret, auto ps, auto tys, auto tpset);
[[nodiscard]] AlVal xa_tr_unify_pairs(auto prs, auto tpset, auto tyenv);
[[nodiscard]] AlVal xa_tr_unify1(auto pat, auto ty, auto tpset, auto tyenv);
[[nodiscard]] AlVal xa_tr_unify_l(auto ps, auto ts, auto tpset, auto tyenv);
[[nodiscard]] AlVal xa_tr_unify_params(auto ps, auto tys, auto tpset, auto tyenv);
[[nodiscard]] AlVal xa_tr_has_pimpl_p(auto tlow, auto ty, auto ctx, auto d);
[[nodiscard]] AlVal xa_tr_has_cps_p(auto tps, auto tys, auto ctx, auto d);
[[nodiscard]] AlVal xa_tr_has_traits_p(auto traits, auto ty, auto ctx, auto d);
[[nodiscard]] AlVal xa_tr_binder_syms(auto bnds, auto acc);
[[nodiscard]] AlVal xa_tr_rw_method_1(auto hn, auto args, auto tys, auto tps, auto ctx, auto st);
[[nodiscard]] AlVal xa_tr_rw_bmethod(auto hn, auto args, auto tps, auto ctx, auto st, auto tlow, auto tdisp, auto tp, auto mrec, auto dty, auto rty);
[[nodiscard]] AlVal xa_tr_chk_conc_supers(auto ss, auto dty, auto tdisp, auto ctx);
[[nodiscard]] AlVal xa_tr_chk_abs_loop(auto traits, auto ty, auto h, auto ctx);
[[nodiscard]] AlVal xa_tr_chk_entail(auto cps, auto tys, auto tps, auto ctx, auto fname);
[[nodiscard]] AlVal xa_tr_ty_open_p(auto ty, auto tpset);
[[nodiscard]] AlVal xa_tr_ty_open_loop(auto stk, auto tpset);
[[nodiscard]] AlVal xa_tr_rw_mty_marker(auto hd, auto args, auto env, auto tps, auto ctx, auto st);
[[nodiscard]] AlVal xa_tr_mty_ty(auto spec, auto ity, auto env);
[[nodiscard]] AlVal xa_tr_sdx_ty(auto sdx, auto env);
[[nodiscard]] AlVal xa_tr_sdx_path(auto sdx, auto ops, auto env);
[[nodiscard]] AlVal xa_tr_sdx_apply(auto ops, auto ty);
[[nodiscard]] AlVal xa_tr_mty_clip(auto spec, auto ity);
[[nodiscard]] AlVal xa_tr_field_ty(auto ty, auto k, auto mode);
[[nodiscard]] AlVal xa_tr_rw_uniq_ann(auto hd, auto args, auto env, auto tps, auto ctx, auto st);
[[nodiscard]] AlVal xa_tr_rw_expr(auto e, auto env, auto tps, auto ctx, auto st);
[[nodiscard]] AlVal xa_tr_close_bounds_loop(auto todo, auto ctx, auto acc);
[[nodiscard]] AlVal xa_tr_push_supers(auto ss, auto ctx, auto acc);
[[nodiscard]] AlVal xa_tr_macro_hit_ms(auto ms, auto tlow, auto mset, auto meta);
[[nodiscard]] AlVal xa_tr_low_list(auto xs, auto acc);
[[nodiscard]] AlVal xa_tr_rw_top1(auto forms, auto ctx, auto st);
[[nodiscard]] AlVal xa_tr_own_ks(auto ks, auto ctx, auto acc);
[[nodiscard]] AlVal xa_tr_pass_b_x(auto forms00, auto extra, auto ctx0);
[[nodiscard]] AlVal xa_expand_macros_seeded_x(auto forms0, auto ifm, auto tgen, auto privmap, auto plan_p, auto sigs);
[[nodiscard]] AlVal xa_expand_seeded_pre_b(auto forms0, auto ifm, auto force);
[[nodiscard]] AlVal xa_prep_def_head_p(auto hn);
[[nodiscard]] AlVal xa_bi_name(auto hname);
[[nodiscard]] AlVal xa_prep_std_forms_sn(auto names);
[[nodiscard]] AlVal xa_nvl_has_vec(auto stk);
[[nodiscard]] AlVal xa_nvl_loop(auto stk, auto vals);
[[nodiscard]] AlVal xa_pub_std_name_p(auto nm);
[[nodiscard]] AlVal xa_fe_scan_form(auto hd, auto hn, auto args, auto istop, auto rem, auto flags);
[[nodiscard]] AlVal xa_nvl_forms(auto forms0);
[[nodiscard]] AlVal xa_fe_scan_loop(auto stk, auto flags);

/// Returns the recorded gradual type of a local binding, or nil when it is unknown.
[[nodiscard]] AlVal xa_tr_env_ty(auto nm, auto env) {
  const auto hit = xa_avl_get(nm, env);
  if (al_is_null(hit)) {
    return nullptr;
  } else {
    return al_tail(hit);
  }
}

/// Tests whether a name is bound by an enclosing parameter, `let` or `lambda` binder, which shadows
/// both trait methods and constrained generics in head position.
[[nodiscard]] AlVal xa_tr_env_has_p(auto nm, auto env) {
  return (!(al_is_null(xa_avl_get(nm, env))));
}

/// Rejects a local binder taking a reserved `__xat_` name: locals shadow globals in head position, so such a
/// binder would capture the impl helper or specialization calls Pass B writes inside its scope.
[[nodiscard]] AlVal xa_tr_chk_local(auto nm) {
  if (al_truthy(xa_tr_reserved_name_p(nm))) {
    throw std::runtime_error(al_str(al_cat("Trait error: forbidden internal compiler name ", al_cat(nm, ": the __xat_ prefix is reserved for trait lowering"))));
  } else {
    return nm;
  }
}

/// Binds every parameter of a definition or lambda to its declared type for call-site inference.
[[nodiscard]] AlVal xa_tr_params_env(auto ps, auto env) {
  if (al_is_null(al_is_pair(ps))) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(p)) {
        return xa_tr_chk_local(al_string_downcase(al_str(p)));
      } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return xa_tr_chk_local(al_string_downcase(al_str(al_head(p))));
      } else {
        return nullptr;
      }
    }();
    const auto ty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_nth(int64_t{1}, p); }, [&]() { return nullptr; });
    return xa_tr_params_env(
      al_tail(ps),
      al_if(al_is_null(nm), [&]() { return env; }, [&]() { return xa_avl_put(nm, ty, env); })
    );
  }
}

/// Binds every symbol of a `match` pattern as an unknown local so pattern binders shadow trait methods.
[[nodiscard]] AlVal xa_tr_pat_env(auto stk, auto env) {
  if (al_is_null(stk)) {
    return env;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_tr_pat_env(rem, env);
    } else if (al_is_sym(x)) {
      return xa_tr_pat_env(
        rem,
        xa_avl_put(xa_tr_chk_local(al_string_downcase(al_str(x))), nullptr, env)
      );
    } else if (al_is_pair(x)) {
      return xa_tr_pat_env(al_cons(al_head(x), al_cons(al_tail(x), rem)), env);
    } else {
      return xa_tr_pat_env(rem, env);
    }
  }
}

/// Type arguments a scrutinee type supplies to its own declared type parameters: `(Box i64)` at owner `box`
/// yields `(i64)`, a bare `Box` or an unrelated type yields nil, leaving every parameter unbound.
[[nodiscard]] AlVal xa_tr_ty_args(auto ty, auto owner) {
  if (al_is_pair(ty) &&
    al_truthy(xa_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), owner)) {
    return al_tail(ty);
  } else {
    return nullptr;
  }
}

/// Binds a user type's declared parameters to the scrutinee's type arguments, stopping at the shorter list.
[[nodiscard]] AlVal xa_tr_bind_ty_args(auto tps, auto tys, auto acc) {
  if (al_is_null(al_is_pair(tps)) || al_is_null(al_is_pair(tys))) {
    return acc;
  } else {
    return xa_tr_bind_ty_args(
      al_tail(tps),
      al_tail(tys),
      xa_avl_put(al_head(tps), al_head(tys), acc)
    );
  }
}

/// Tests whether a call head reads a vector slot, the shape the ADT `match` expansion emits for a field.
[[nodiscard]] AlVal xa_tr_vecref_head_p(auto hn) {
  return xa_str_in(hn, "vec-ref", "__xa_b_vec-ref");
}

/// Lowercase name of the variable a constant-index vector read targets, or nil for any other expression.
[[nodiscard]] AlVal xa_tr_vecref_var(auto e) {
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_truthy(xa_proper_list_p(e)) &&
    al_truthy(xa_tr_vecref_head_p(al_string_downcase(al_str(al_head(e))))) &&
    al_is_pair(al_tail(e)) &&
    al_is_sym(al_nth(int64_t{1}, e)) &&
    (!(al_is_null(al_nth(int64_t{1}, e)))) &&
    al_is_pair(al_tail(al_tail(e))) &&
    al_is_int(al_nth(int64_t{2}, e)) &&
    al_is_null(al_is_f64(al_nth(int64_t{2}, e)))) {
    return al_string_downcase(al_str(al_nth(int64_t{1}, e)));
  } else {
    return nullptr;
  }
}

/// Scrutinee variable of the tag-extraction expression the ADT `match` expansion puts in `case` key position
/// (`(if (and (vecp v) ...) (vec-ref v 0) -1)`), or nil for an ordinary `case`.
[[nodiscard]] AlVal xa_tr_case_tag_var(auto e) {
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "if") &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_tail(al_tail(e)))) {
    const auto v = xa_tr_vecref_var(al_nth(int64_t{2}, e));
    if (al_truthy(v) && al_equal(al_nth(int64_t{2}, al_nth(int64_t{2}, e)), int64_t{0})) {
      return v;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extends a `case` arm's environment with the single ADT tag it selects, under a key no source name can take.
[[nodiscard]] AlVal xa_tr_case_arm_env(auto sv, auto keys, auto env) {
  if (al_truthy(sv) &&
    al_is_pair(keys) &&
    al_truthy(xa_proper_list_p(keys)) &&
    al_is_int(al_head(keys)) &&
    al_is_null(al_is_f64(al_head(keys))) &&
    al_is_null(al_tail(keys))) {
    return xa_avl_put(al_cat(" ?tag:", sv), al_head(keys), env);
  } else {
    return env;
  }
}

/// Lowercase name of a metadata entry's variant, which arrives as a string or a symbol.
[[nodiscard]] AlVal xa_tr_name_low(auto x) {
  if (al_is_null(x)) {
    return nullptr;
  } else if (al_is_str(x)) {
    return al_string_downcase(x);
  } else if (al_is_sym(x)) {
    return al_string_downcase(al_str(x));
  } else {
    return nullptr;
  }
}

/// Declared field types of one variant of an expanded `__xa_data_meta`, by variant name.
[[nodiscard]] AlVal xa_tr_rawvar_tys(auto vname, auto rvs) {
  if (al_is_null(al_is_pair(rvs))) {
    return nullptr;
  } else if (al_is_pair(al_head(rvs)) && al_equal(xa_tr_name_low(al_head(al_head(rvs))), vname)) {
    return al_tail(al_head(rvs));
  } else {
    return xa_tr_rawvar_tys(vname, al_tail(rvs));
  }
}

/// Normalizes a metadata type-parameter list into lowercase names.
[[nodiscard]] AlVal xa_tr_meta_tps(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xa_tr_meta_tps(al_tail(xs), al_cons(xa_tr_name_low(al_head(xs)), acc));
  }
}

/// Records `(owner tparams field-types)` under each variant's runtime tag.
[[nodiscard]] AlVal xa_tr_add_vtags(auto vm, auto rvs, auto owner, auto tps, auto ctx) {
  if (al_is_null(al_is_pair(vm))) {
    return ctx;
  } else {
    const auto ve = al_head(vm);
    const auto vname = al_if(al_is_pair(ve), [&]() { return xa_tr_name_low(al_nth(int64_t{0}, ve)); }, [&]() { return nullptr; });
    const auto tag = [&]() -> AlVal {
      if (al_is_pair(ve) &&
        al_is_pair(al_tail(ve)) &&
        al_is_int(al_nth(int64_t{1}, ve)) &&
        al_is_null(al_is_f64(al_nth(int64_t{1}, ve)))) {
        return al_nth(int64_t{1}, ve);
      } else {
        return nullptr;
      }
    }();
    return xa_tr_add_vtags(
      al_tail(vm),
      rvs,
      owner,
      tps,
      [&]() -> AlVal {
        if (al_is_null(vname) || al_is_null(tag)) {
          return ctx;
        } else {
          return xa_avl_put(
            al_cat("vtag:", al_str(tag)),
            al_list(owner, tps, xa_tr_rawvar_tys(vname, rvs)),
            ctx
          );
        }
      }()
    );
  }
}

/// Indexes one expanded `__xa_data_meta` by variant tag, the only handle Pass B has on a lowered ADT pattern,
/// and by owning type so a field read the arm's tag does not cover can still resolve when every variant
/// declares the same type there (always so for the single-variant ADTs a nested pattern leaves untagged).
[[nodiscard]] AlVal xa_tr_collect_dmeta(auto f, auto ctx) {
  const auto owner = xa_tr_name_low(al_nth(int64_t{1}, f));
  const auto tps = xa_tr_meta_tps(
    al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; }),
    nullptr
  );
  const auto rvs = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
  if (al_is_null(owner)) {
    return ctx;
  } else {
    return xa_tr_add_vtags(
      al_nth(int64_t{3}, f),
      rvs,
      owner,
      tps,
      xa_avl_put(al_cat("dv:", owner), al_list(tps, xa_tr_rawvar_list(rvs, nullptr)), ctx)
    );
  }
}

/// Field-type lists of every variant of an expanded `__xa_data_meta`, in declaration order.
[[nodiscard]] AlVal xa_tr_rawvar_list(auto rvs, auto acc) {
  if (al_is_null(al_is_pair(rvs))) {
    return al_reverse(acc);
  } else {
    return xa_tr_rawvar_list(
      al_tail(rvs),
      al_cons(al_if(al_is_pair(al_head(rvs)), [&]() { return al_tail(al_head(rvs)); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Collects every expanded ADT's variant tags before Pass B rewrites the program.
[[nodiscard]] AlVal xa_tr_collect_dmetas(auto forms, auto ctx) {
  if (al_is_null(forms)) {
    return ctx;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      al_is_str(al_nth(int64_t{1}, f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "__xa_data_meta") &&
      al_is_pair(al_tail(al_tail(al_tail(f))))) {
      return xa_tr_collect_dmetas(al_tail(forms), xa_tr_collect_dmeta(f, ctx));
    } else {
      return xa_tr_collect_dmetas(al_tail(forms), ctx);
    }
  }
}

/// Lowercase head name of a type expression: `box` for both `Box` and `(Box i64)`.
[[nodiscard]] AlVal xa_tr_ty_head(auto ty) {
  if (al_is_null(ty)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    return al_string_downcase(al_str(ty));
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    return al_string_downcase(al_str(al_head(ty)));
  } else {
    return nullptr;
  }
}

/// Field type every variant declares at index `i`, or nil when one lacks that field or they disagree.
[[nodiscard]] AlVal xa_tr_common_field_ty(auto vs, auto i, auto cur, auto first) {
  if (al_is_null(al_is_pair(vs))) {
    if (al_truthy(first)) {
      return nullptr;
    } else {
      return cur;
    }
  } else {
    const auto fty = xa_nth_safe(i, al_head(vs));
    if (al_is_null(fty)) {
      return nullptr;
    } else if (al_is_null(first) && al_is_null(al_equal(xa_tr_ty_key(fty), xa_tr_ty_key(cur)))) {
      return nullptr;
    } else {
      return xa_tr_common_field_ty(al_tail(vs), i, fty, nullptr);
    }
  }
}

/// `(owner tparams field-type)` of the field at index `i` of the variant the arm's tag selected.
[[nodiscard]] AlVal xa_tr_vtag_field(auto vt, auto i) {
  const auto fty = xa_nth_safe(i, al_nth(int64_t{2}, vt));
  if (al_is_null(fty)) {
    return nullptr;
  } else {
    return al_list(al_nth(int64_t{0}, vt), al_nth(int64_t{1}, vt), fty);
  }
}

/// The same, resolved from the scrutinee's own ADT type when every variant agrees at index `i`.
[[nodiscard]] AlVal xa_tr_dv_field(auto owner, auto i, auto ctx) {
  const auto h = al_if(al_is_null(owner), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("dv:", owner), ctx); });
  if (al_is_null(h)) {
    return nullptr;
  } else {
    const auto fty = xa_tr_common_field_ty(al_nth(int64_t{1}, al_tail(h)), i, nullptr, true);
    if (al_is_null(fty)) {
      return nullptr;
    } else {
      return al_list(owner, al_nth(int64_t{0}, al_tail(h)), fty);
    }
  }
}

/// Type of the ADT field a lowered `match` arm reads with `(vec-ref <scrutinee> <k>)`: the arm's tag names the
/// variant and the scrutinee's own type supplies its type arguments. nil whenever the shape, the variant or
/// the instantiation is unknown, which leaves the binding untyped exactly as before. A typed field-read marker
/// (`xa-mac-adt-fld-proj`) is seen through to the read it wraps.
[[nodiscard]] AlVal xa_tr_adt_field_ty(auto e0, auto env, auto ctx) {
  const auto e = [&]() -> AlVal {
    if (al_is_pair(e0) &&
      al_equal(al_head(e0), al_sym("__xa_uniq")) &&
      al_truthy(xa_gtyp_mfld_spec(al_tail(e0)))) {
      return al_nth(int64_t{2}, e0);
    } else {
      return e0;
    }
  }();
  const auto v = xa_tr_vecref_var(e);
  const auto i = al_if(al_is_null(v), [&]() { return int64_t{-1}; }, [&]() { return (al_nth(int64_t{2}, e) - int64_t{1}); });
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto vty = xa_tr_env_ty(v, env);
    const auto th = xa_avl_get(al_cat(" ?tag:", v), env);
    const auto vt = al_if(al_is_null(th), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("vtag:", al_str(al_tail(th))), ctx); });
    const auto fr = al_if(al_is_null(vt), [&]() { return xa_tr_dv_field(xa_tr_ty_head(vty), i, ctx); }, [&]() { return xa_tr_vtag_field(al_tail(vt), i); });
    if (al_is_null(fr)) {
      return nullptr;
    } else {
      const auto tps = al_nth(int64_t{1}, fr);
      return xa_tr_inst_ty(
        al_nth(int64_t{2}, fr),
        xa_tr_bind_ty_args(tps, xa_tr_ty_args(vty, al_nth(int64_t{0}, fr)), nullptr),
        xa_str_list_to_avl(tps, nullptr)
      );
    }
  }
}

/// Keeps the type parameters of `tpset` that `tyenv` leaves unbound.
[[nodiscard]] AlVal xa_tr_unbound_loop(auto ks, auto tyenv, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else if (al_is_null(xa_avl_get(al_head(ks), tyenv))) {
    return xa_tr_unbound_loop(al_tail(ks), tyenv, xa_avl_put(al_head(ks), true, acc));
  } else {
    return xa_tr_unbound_loop(al_tail(ks), tyenv, acc);
  }
}

/// Instantiates a declared type over its own type parameters `tpset` bound by `tyenv`, or nil when it mentions a
/// parameter that stays unbound. Openness is decided before substitution, so an argument type that is one of
/// the caller's own type variables (a constrained generic's template check, where `a` may meet an ADT's `a`) is
/// never mistaken for an unbound parameter of the callee.
[[nodiscard]] AlVal xa_tr_inst_ty(auto raw, auto tyenv, auto tpset) {
  if (al_truthy(xa_tr_ty_open_p(
    raw,
    xa_tr_unbound_loop(xa_avl_keys_stk(al_list(tpset), nullptr), tyenv, nullptr)
  ))) {
    return nullptr;
  } else {
    return xa_tr_subst_env(raw, tyenv);
  }
}

/// Joins the result types of two branches: identical types survive, anything else widens to unknown.
[[nodiscard]] AlVal xa_tr_join_ty(auto a, auto b) {
  if (al_is_null(a)) {
    return nullptr;
  } else if (al_is_null(b)) {
    return nullptr;
  } else if (al_equal(xa_tr_ty_key(a), xa_tr_ty_key(b))) {
    return a;
  } else {
    return nullptr;
  }
}

/// Type of a quoted datum, so dispatch resolves on quoted literal arguments too. `'t` is the boolean `t` and types
/// as `bool`, exactly as the typechecker (`xa-gtyp-quote-eval`) and the evaluator see it, never as `sym`.
[[nodiscard]] AlVal xa_tr_quote_ty(auto args) {
  if (al_is_null(al_is_pair(args))) {
    return nullptr;
  } else {
    const auto q = al_head(args);
    if (al_is_null(q)) {
      return nullptr;
    } else if (al_eq(q, true)) {
      return al_sym("bool");
    } else if (al_is_str(q)) {
      return al_sym("str");
    } else if (al_is_f64(q)) {
      return al_sym("f64");
    } else if (al_is_int(q)) {
      if (al_truthy(xa_fixnum_fits(q))) {
        return al_sym("i64");
      } else {
        return nullptr;
      }
    } else if (al_is_sym(q)) {
      return al_sym("sym");
    } else {
      return nullptr;
    }
  }
}

/// Element type of a `(list T)`, `(vec T)`, `(vec T N)` or `(pvec T)` container, used to see through `car` and
/// every constant-index element read. A fixed-size `(vec T N)` carries the same element type as `(vec T)`.
[[nodiscard]] AlVal xa_tr_elem_ty(auto ty) {
  if (al_is_pair(ty) &&
    al_truthy(xa_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    al_truthy(xa_str_in(al_string_downcase(al_str(al_head(ty))), "list", "vec", "pvec")) &&
    (al_equal(xa_list_len(ty), int64_t{2}) ||
      (al_equal(xa_list_len(ty), int64_t{3}) &&
        al_equal(al_string_downcase(al_str(al_head(ty))), "vec")))) {
    return al_nth(int64_t{1}, ty);
  } else {
    return nullptr;
  }
}

/// Component types of a positionally typed container: the two sides of a `(pair A B)` or the slots of a
/// `(tuple T0 T1 ...)`. nil for every other type expression, element containers included.
[[nodiscard]] AlVal xa_tr_slot_tys(auto ty) {
  if (al_is_pair(ty) &&
    al_truthy(xa_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_truthy(xa_str_in(al_string_downcase(al_str(al_head(ty))), "pair", "tuple")) &&
    al_is_pair(al_tail(ty))) {
    return al_tail(ty);
  } else {
    return nullptr;
  }
}

/// The two component types of a `(pair A B)`, nil for anything else: the shape `car` and `cdr` take apart.
[[nodiscard]] AlVal xa_tr_pair_tys(auto ty) {
  if (al_is_pair(ty) &&
    al_truthy(xa_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "pair") &&
    al_equal(xa_list_len(ty), int64_t{3})) {
    return al_tail(ty);
  } else {
    return nullptr;
  }
}

/// Literal index of a constant-index element read `(at v 0)`, or -1 when the second argument is not a
/// non-negative fixnum literal; only a literal index can name a slot of a `pair` or `tuple`.
[[nodiscard]] AlVal xa_tr_lit_idx(auto args) {
  const auto i = xa_nth_safe(int64_t{1}, args);
  if (al_is_int(i) && al_is_null(al_is_f64(i)) && (i >= int64_t{0})) {
    return i;
  } else {
    return int64_t{-1};
  }
}

/// Call heads that read one element of a typed container: the slot readers `alien-verify` sees through, so a
/// receiver inferred here matches the one the verifier infers for the same call. `pvec-ref` is the persistent
/// vector's own reader, which `at` is statically rejected on.
[[nodiscard]] AlVal xa_tr_elem_read_head_p(auto hn) {
  return xa_str_in(
    hn,
    "vec-ref",
    "at",
    "vec-get-or",
    "pvec-ref",
    "pvec-get",
    "pvec-get-or",
    "list-head-or"
  );
}

/// Type one element read yields: the element type of a `(list T)` / `(vec T)` / `(vec T N)` / `(pvec T)`, or the
/// component a literal index selects inside a `(pair A B)` or `(tuple T0 ...)`. nil when the container type, or
/// the index into a positional one, is unknown, which leaves the call untyped exactly as before.
[[nodiscard]] AlVal xa_tr_elem_read_ty(auto cty, auto args) {
  const auto e = xa_tr_elem_ty(cty);
  if (!al_is_null(e)) {
    return e;
  } else {
    const auto slots = xa_tr_slot_tys(cty);
    const auto i = xa_tr_lit_idx(args);
    if (al_is_null(slots) || (i < int64_t{0})) {
      return nullptr;
    } else {
      return xa_nth_safe(i, slots);
    }
  }
}

/// Type `car` reads: the element type of a container, or the left side of a `(pair A B)`.
[[nodiscard]] AlVal xa_tr_car_ty(auto cty) {
  const auto e = xa_tr_elem_ty(cty);
  if (!al_is_null(e)) {
    return e;
  } else {
    const auto p = xa_tr_pair_tys(cty);
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return al_nth(int64_t{0}, p);
    }
  }
}

/// Type `cdr` reads: a `(list T)` spine keeps its own type and a `(pair A B)` yields `B`. A vector or tuple tail
/// has no type expression of its own, so it stays unknown.
[[nodiscard]] AlVal xa_tr_cdr_ty(auto cty) {
  if (al_truthy(xa_tr_list_ty_p(cty))) {
    return cty;
  } else {
    const auto p = xa_tr_pair_tys(cty);
    if (al_is_null(p)) {
      return nullptr;
    } else {
      return al_nth(int64_t{1}, p);
    }
  }
}

/// Tests whether a type expression is a `(list T)` spine that `cdr` preserves.
[[nodiscard]] AlVal xa_tr_list_ty_p(auto ty) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "list"));
}

/// Tests whether every type of a list equals `want`, used by the numeric builtin rules.
[[nodiscard]] AlVal xa_tr_all_ty_p(auto tys, auto want) {
  if (al_is_null(tys)) {
    return true;
  } else if (al_truthy(al_head(tys)) && al_equal(xa_tr_ty_key(al_head(tys)), want)) {
    return xa_tr_all_ty_p(al_tail(tys), want);
  } else {
    return nullptr;
  }
}

/// The one type every element of an argument list shares, or nil when any is unknown or two disagree.
[[nodiscard]] AlVal xa_tr_uniform_ty(auto tys, auto first) {
  if (al_is_null(tys)) {
    return first;
  } else if (al_is_null(al_head(tys))) {
    return nullptr;
  } else if (al_is_null(first)) {
    return xa_tr_uniform_ty(al_tail(tys), al_head(tys));
  } else if (al_equal(xa_tr_ty_key(al_head(tys)), xa_tr_ty_key(first))) {
    return xa_tr_uniform_ty(al_tail(tys), first);
  } else {
    return nullptr;
  }
}

/// Conservative result types of the builtins monomorphization must see through to resolve dispatch.
[[nodiscard]] AlVal xa_tr_builtin_ty(auto hn, auto tys) {
  if (al_truthy(xa_str_in(hn, "len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"))) {
    return al_sym("i64");
  } else if (al_truthy(xa_str_in(hn, "cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"))) {
    return al_sym("str");
  } else if (al_equal(hn, "sym")) {
    return al_sym("sym");
  } else if (al_truthy(xa_str_in(
    hn,
    "null",
    "pairp",
    "vecp",
    "mapp",
    "numberp",
    "stringp",
    "symbolp",
    "f64p",
    "not",
    "equal",
    "eq",
    "<",
    ">",
    "<=",
    ">=",
    "=",
    "fx<",
    "fx>",
    "fx<=",
    "fx>=",
    "fx=",
    "f64<",
    "f64>",
    "f64="
  ))) {
    return al_sym("bool");
  } else if (al_truthy(xa_str_in(hn, "f64+", "f64-", "f64*", "f64/", "float"))) {
    return al_sym("f64");
  } else if (al_equal(hn, "list")) {
    const auto u = xa_tr_uniform_ty(tys, nullptr);
    if (al_is_null(u)) {
      return nullptr;
    } else {
      return al_list(al_sym("list"), u);
    }
  } else if (al_equal(hn, "vec")) {
    const auto u = xa_tr_uniform_ty(tys, nullptr);
    if (al_is_null(u)) {
      return nullptr;
    } else {
      return al_list(al_sym("vec"), u);
    }
  } else if (al_truthy(xa_str_in(hn, "+", "-", "*"))) {
    if (al_truthy(xa_tr_all_ty_p(tys, "i64"))) {
      return al_sym("i64");
    } else if (al_truthy(xa_tr_all_ty_p(tys, "f64"))) {
      return al_sym("f64");
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Resolves `ty` to a `(record ...)` / `(!record ...)` form, expanding top-level type aliases not shadowed by `tps`.
[[nodiscard]] AlVal xa_tr_rec_ty(auto ty, auto tps, auto ctx) {
  if (al_is_null(ty)) {
    return nullptr;
  } else if (al_truthy(xa_rec_type_p(ty))) {
    return ty;
  } else if (al_is_null(xa_avl_get(" ?ta", ctx))) {
    return nullptr;
  } else {
    const auto tvs = al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xa_avl_keys_stk(al_list(tps), nullptr); });
    const auto et = xa_tr_exp_ty(ty, tvs, ctx);
    if (al_truthy(xa_rec_type_p(et))) {
      return et;
    } else {
      return nullptr;
    }
  }
}

/// Keyword name `":k"` pinned by a record lookup's literal key argument or its singleton type, else nil.
[[nodiscard]] AlVal xa_tr_rec_key(auto arg, auto kt) {
  if (al_is_pair(arg) &&
    al_is_sym(al_head(arg)) &&
    al_equal(al_string_downcase(al_str(al_head(arg))), "quote") &&
    al_is_pair(al_tail(arg))) {
    return xa_rec_kw_name(al_nth(int64_t{1}, arg));
  } else if (al_is_pair(kt) &&
    al_is_sym(al_head(kt)) &&
    al_equal(al_string_downcase(al_str(al_head(kt))), "quote") &&
    al_is_pair(al_tail(kt))) {
    return xa_rec_kw_name(al_nth(int64_t{1}, kt));
  } else {
    return nullptr;
  }
}

/// Value type `V` of a typed `(map K V)` / `(!map K V)` / `(&map K V)` (expanding type aliases), or nil.
[[nodiscard]] AlVal xa_tr_map_val_ty(auto ty, auto tps, auto ctx) {
  const auto et = [&]() -> AlVal {
    if (al_is_null(ty)) {
      return nullptr;
    } else if (al_is_pair(ty) &&
      al_truthy(xa_proper_list_p(ty)) &&
      al_is_sym(al_head(ty)) &&
      al_equal(xa_list_len(ty), int64_t{3}) &&
      al_truthy(xa_str_in(al_string_downcase(al_str(al_head(ty))), "map", "!map", "&map"))) {
      return ty;
    } else if (al_is_null(xa_avl_get(" ?ta", ctx))) {
      return nullptr;
    } else {
      const auto tvs = al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xa_avl_keys_stk(al_list(tps), nullptr); });
      return xa_tr_exp_ty(ty, tvs, ctx);
    }
  }();
  if (al_is_pair(et) &&
    al_truthy(xa_proper_list_p(et)) &&
    al_is_sym(al_head(et)) &&
    al_equal(xa_list_len(et), int64_t{3}) &&
    al_truthy(xa_str_in(al_string_downcase(al_str(al_head(et))), "map", "!map", "&map"))) {
    return xa_trat_fix_ty(al_nth(int64_t{2}, et), tps, ctx);
  } else {
    return nullptr;
  }
}

/// Value type inferred for `(get|map-get|get-or|map-get-or m k [d])` when `m` is a typed `(map K V)`:
/// `(? V)` for `get`/`map-get` or a literal-`nil` default, `V` for `get-or`/`map-get-or` when the default agrees.
[[nodiscard]] AlVal xa_tr_map_read_ty(auto is_or, auto tys, auto args, auto tps, auto ctx) {
  const auto vt = al_if(al_is_pair(tys), [&]() { return xa_tr_map_val_ty(al_head(tys), tps, ctx); }, [&]() { return nullptr; });
  if (al_is_null(vt)) {
    return nullptr;
  } else {
    const auto is_opt = (al_is_pair(vt) &&
      al_is_sym(al_head(vt)) &&
      al_equal(al_string_downcase(al_str(al_head(vt))), "?"));
    const auto darg = xa_nth_safe(int64_t{2}, args);
    const auto dty = xa_nth_safe(int64_t{2}, tys);
    if (al_is_null(is_or) || al_is_null(darg)) {
      if (al_truthy(is_opt)) {
        return vt;
      } else {
        return al_list(al_sym("?"), vt);
      }
    } else if (al_is_null(dty) || al_equal(xa_tr_ty_key(dty), xa_tr_ty_key(vt))) {
      return vt;
    } else {
      return nullptr;
    }
  }
}

/// Field or value type inferred for `(get r k)` / `(map-get r k)` (`is-or` nil) or `(get-or r k d)` /
/// `(map-get-or r k d)` (`is-or` t) on a record type (including aliases) or a typed `(map K V)`.
[[nodiscard]] AlVal xa_tr_rec_read_ty(auto is_or, auto tys, auto args, auto tps, auto ctx) {
  const auto rty = al_if(al_is_pair(tys), [&]() { return xa_tr_rec_ty(al_head(tys), tps, ctx); }, [&]() { return nullptr; });
  const auto k = al_if(al_is_null(rty), [&]() { return nullptr; }, [&]() { return xa_tr_rec_key(xa_nth_safe(int64_t{1}, args), xa_nth_safe(int64_t{1}, tys)); });
  const auto f = al_if(al_is_null(k), [&]() { return nullptr; }, [&]() { return xa_rec_field_of(xa_rec_p_fields(xa_rec_parse(rty)), k); });
  if (al_is_null(f)) {
    if (al_is_null(rty)) {
      return xa_tr_map_read_ty(is_or, tys, args, tps, ctx);
    } else {
      return nullptr;
    }
  } else {
    const auto ft = xa_trat_fix_ty(al_nth(int64_t{2}, f), tps, ctx);
    const auto req = al_nth(int64_t{1}, f);
    const auto opt = (al_is_null(req) && (al_is_null(is_or) || al_is_null(xa_nth_safe(int64_t{2}, args))));
    if (al_truthy(opt) &&
      al_is_null((al_is_pair(ft) &&
        al_is_sym(al_head(ft)) &&
        al_equal(al_string_downcase(al_str(al_head(ft))), "?")))) {
      return al_list(al_sym("?"), ft);
    } else {
      return ft;
    }
  }
}

/// Result type of an ordinary call: a declared return type, a constructor, an accessor, a container element read,
/// a structural record field read or a builtin. A plain generic's open return type (an ADT accessor's `a`) is
/// instantiated from the argument types at this call site, so reading a field of a `(Box i64)` yields `i64` and a
/// trait method can dispatch on it. `args` carries the call's own arguments, the only place a literal slot index
/// or record key can be read from.
[[nodiscard]] AlVal xa_tr_call_ty(auto hn0, auto tys, auto args, auto tps, auto ctx) {
  const auto hn = xa_bi_name(hn0);
  const auto fh = xa_avl_get(al_cat("f:", hn0), ctx);
  const auto mk = xa_avl_get(al_cat("mk:", hn0), ctx);
  const auto vr = xa_avl_get(al_cat("var:", hn0), ctx);
  const auto ac = xa_avl_get(al_cat("acc:", hn0), ctx);
  if (!al_is_null(fh)) {
    const auto rec = al_tail(fh);
    if (al_is_null(al_nth(int64_t{2}, rec))) {
      return al_nth(int64_t{1}, rec);
    } else {
      return xa_tr_inst_ret(
        al_nth(int64_t{3}, rec),
        al_nth(int64_t{0}, rec),
        tys,
        al_nth(int64_t{2}, rec)
      );
    }
  } else if (!al_is_null(mk)) {
    return al_sym(al_tail(mk));
  } else if (!al_is_null(vr)) {
    return al_sym(al_tail(vr));
  } else if (!al_is_null(ac)) {
    return al_tail(ac);
  } else if (al_equal(hn, "car") && al_is_pair(tys)) {
    return xa_tr_car_ty(al_head(tys));
  } else if (al_equal(hn, "cdr") && al_is_pair(tys)) {
    return xa_tr_cdr_ty(al_head(tys));
  } else if (al_truthy(xa_tr_elem_read_head_p(hn)) && al_is_pair(tys)) {
    return xa_tr_elem_read_ty(al_head(tys), args);
  } else if (al_truthy(xa_str_in(hn, "get", "map-get")) && al_equal(xa_list_len(args), int64_t{2})) {
    return xa_tr_rec_read_ty(nullptr, tys, args, tps, ctx);
  } else if (al_truthy(xa_str_in(hn, "get-or", "map-get-or")) &&
    al_equal(xa_list_len(args), int64_t{3})) {
    return xa_tr_rec_read_ty(true, tys, args, tps, ctx);
  } else {
    return xa_trxu_xf_ty(hn0, hn, tys, ctx);
  }
}

/// Instantiates a generic function's declared return type from one call site's argument types; nil when the
/// result still mentions an unbound type parameter, exactly as an unannotated return does.
[[nodiscard]] AlVal xa_tr_inst_ret(auto rawret, auto ps, auto tys, auto tpset) {
  if (al_is_null(rawret)) {
    return nullptr;
  } else {
    return xa_tr_inst_ty(rawret, xa_tr_unify_params(ps, tys, tpset, nullptr), tpset);
  }
}

/// Binds a type parameter to the first concrete argument type that reaches its declared position.
[[nodiscard]] AlVal xa_tr_unify(auto pat, auto ty, auto tpset, auto tyenv) {
  if (al_is_null(pat)) {
    return tyenv;
  } else if (al_is_null(ty)) {
    return tyenv;
  } else if (al_is_sym(pat)) {
    const auto s = al_string_downcase(al_str(pat));
    if (al_truthy(xa_sb_has_p(s, tpset)) && al_is_null(xa_avl_get(s, tyenv))) {
      return xa_avl_put(s, ty, tyenv);
    } else {
      return tyenv;
    }
  } else if (al_truthy(xa_rec_type_p(pat)) && al_truthy(xa_rec_type_p(ty))) {
    return xa_tr_unify_pairs(xa_trmp_rec_pairs(pat, ty, nullptr), tpset, tyenv);
  } else if (al_is_pair(pat) && al_is_pair(ty)) {
    return xa_tr_unify_l(
      al_tail(pat),
      al_tail(ty),
      tpset,
      xa_tr_unify1(al_head(pat), al_head(ty), tpset, tyenv)
    );
  } else {
    return tyenv;
  }
}

/// Unifies label-aligned `(pattern . type)` field pairs of two record types (records are order-insensitive).
[[nodiscard]] AlVal xa_tr_unify_pairs(auto prs, auto tpset, auto tyenv) {
  if (al_is_null(prs)) {
    return tyenv;
  } else {
    return xa_tr_unify_pairs(
      al_tail(prs),
      tpset,
      xa_tr_unify1(al_head(al_head(prs)), al_tail(al_head(prs)), tpset, tyenv)
    );
  }
}

/// Indirection keeping `xa-tr-unify` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tr_unify1(auto pat, auto ty, auto tpset, auto tyenv) {
  return xa_tr_unify(pat, ty, tpset, tyenv);
}

/// Unifies the tails of two type expressions position by position.
[[nodiscard]] AlVal xa_tr_unify_l(auto ps, auto ts, auto tpset, auto tyenv) {
  if (al_is_pair(ps) && al_is_pair(ts)) {
    return xa_tr_unify_l(
      al_tail(ps),
      al_tail(ts),
      tpset,
      xa_tr_unify1(al_head(ps), al_head(ts), tpset, tyenv)
    );
  } else {
    return tyenv;
  }
}

/// Unifies every declared parameter type of a constrained generic with its inferred argument type.
[[nodiscard]] AlVal xa_tr_unify_params(auto ps, auto tys, auto tpset, auto tyenv) {
  if (al_is_null(al_is_pair(ps))) {
    return tyenv;
  } else {
    const auto pty = al_if((al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))), [&]() { return al_nth(int64_t{1}, al_head(ps)); }, [&]() { return nullptr; });
    const auto aty = al_if(al_is_pair(tys), [&]() { return al_head(tys); }, [&]() { return nullptr; });
    return xa_tr_unify_params(
      al_tail(ps),
      al_if(al_is_pair(tys), [&]() { return al_tail(tys); }, [&]() { return nullptr; }),
      tpset,
      xa_tr_unify(pty, aty, tpset, tyenv)
    );
  }
}

/// Resolves each constrained type parameter to the concrete type the call site inferred.
[[nodiscard]] AlVal xa_tr_cp_types(auto cps, auto tyenv, auto fname, auto acc) {
  if (al_is_null(cps)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(al_head(cps));
    const auto hit = xa_avl_get(nm, tyenv);
    if (al_is_null(hit)) {
      throw std::runtime_error(al_str(al_cat("Type error: cannot infer type argument ", al_cat(nm, al_cat(" of constrained generic ", fname)))));
    } else {
      return xa_tr_cp_types(al_tail(cps), tyenv, fname, al_cons(al_tail(hit), acc));
    }
  }
}

/// Rejects a type argument that cannot key one generated specialization, and returns the canonical identity of
/// each: a named type's own name, or the structural key of a constructor application such as `(list i64)`.
[[nodiscard]] AlVal xa_tr_cp_idents(auto tys, auto cps, auto fname, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    const auto nm = xa_tr_ty_ident(al_head(tys));
    if (al_is_null(nm)) {
      throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(al_head(tys)), al_cat(" cannot instantiate type parameter ", al_cat(al_head(al_head(cps)), al_cat(" of ", fname)))))));
    } else {
      return xa_tr_cp_idents(al_tail(tys), al_tail(cps), fname, al_cons(nm, acc));
    }
  }
}

/// The mangled name component of each type argument of one instantiation, in declaration order.
[[nodiscard]] AlVal xa_tr_cp_comps(auto tys, auto cps, auto fname, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    const auto c = xa_tr_ty_comp(al_head(tys));
    if (al_is_null(c)) {
      throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(al_head(tys)), al_cat(" cannot instantiate type parameter ", al_cat(al_head(al_head(cps)), al_cat(" of ", fname)))))));
    } else {
      return xa_tr_cp_comps(al_tail(tys), al_tail(cps), fname, al_cons(c, acc));
    }
  }
}

/// Binds the type parameters of a parameterized impl to the type arguments of one concrete target.
[[nodiscard]] AlVal xa_tr_zip_env(auto ns, auto tys, auto acc) {
  if (al_is_null(ns) || al_is_null(al_is_pair(tys))) {
    return acc;
  } else {
    return xa_tr_zip_env(al_tail(ns), al_tail(tys), xa_avl_put(al_head(ns), al_head(tys), acc));
  }
}

/// The concrete type bound to each type parameter of a parameterized impl, in declaration order.
[[nodiscard]] AlVal xa_tr_env_tys(auto tps, auto tyenv, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    const auto h = xa_avl_get(al_head(al_head(tps)), tyenv);
    return xa_tr_env_tys(
      al_tail(tps),
      tyenv,
      al_cons(al_if(al_is_null(h), [&]() { return nullptr; }, [&]() { return al_tail(h); }), acc)
    );
  }
}

/// Tests whether `ty` implements trait `tlow`: directly, through a registered impl of its own shape, or through
/// the parameterized impl of its constructor once every element constraint that impl declares holds in turn.
/// The recursion is bounded by the monomorphization depth cap, so a constraint chain that never bottoms out
/// fails closed here exactly as the instantiation it would have driven does.
[[nodiscard]] AlVal xa_tr_has_impl_p(auto tlow, auto ty, auto ctx, auto d) {
  const auto ident = xa_tr_ty_ident(ty);
  if (d > xa_tr_depth_cap()) {
    return nullptr;
  } else if (al_truthy(ident) && al_truthy(xa_sb_has_p(al_cat("i:", xa_tr_k2(tlow, ident)), ctx))) {
    return true;
  } else {
    return xa_tr_has_pimpl_p(tlow, ty, ctx, d);
  }
}

/// Resolution of one trait obligation through the parameterized impl of the type's own constructor.
[[nodiscard]] AlVal xa_tr_has_pimpl_p(auto tlow, auto ty, auto ctx, auto d) {
  const auto head = al_if((al_is_pair(ty) && al_truthy(xa_proper_list_p(ty))), [&]() { return xa_tr_ty_head(ty); }, [&]() { return nullptr; });
  const auto pr = al_if(al_is_null(head), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("p:", xa_tr_k2(tlow, head)), ctx); });
  if (al_is_null(pr)) {
    return nullptr;
  } else {
    const auto rec = al_tail(pr);
    const auto args = al_tail(ty);
    if (al_is_null(al_equal(xa_list_len(al_nth(int64_t{1}, rec)), xa_list_len(args)))) {
      return nullptr;
    } else {
      return xa_tr_has_cps_p(
        al_nth(int64_t{0}, rec),
        xa_tr_env_tys(
          al_nth(int64_t{0}, rec),
          xa_tr_zip_env(al_nth(int64_t{1}, rec), args, nullptr),
          nullptr
        ),
        ctx,
        (d + int64_t{1})
      );
    }
  }
}

/// Tests every element constraint of a parameterized impl against the types one target binds to it.
[[nodiscard]] AlVal xa_tr_has_cps_p(auto tps, auto tys, auto ctx, auto d) {
  if (al_is_null(tps)) {
    return true;
  } else if (al_truthy(xa_tr_has_traits_p(al_tail(al_head(tps)), al_head(tys), ctx, d))) {
    return xa_tr_has_cps_p(al_tail(tps), al_tail(tys), ctx, d);
  } else {
    return nullptr;
  }
}

/// Tests every trait of one bound against a concrete element type; an element whose type stayed unknown
/// satisfies nothing.
[[nodiscard]] AlVal xa_tr_has_traits_p(auto traits, auto ty, auto ctx, auto d) {
  if (al_is_null(traits)) {
    return true;
  } else if (al_is_null(ty)) {
    return nullptr;
  } else if (al_truthy(xa_tr_has_impl_p(al_string_downcase(al_head(traits)), ty, ctx, d))) {
    return xa_tr_has_traits_p(al_tail(traits), ty, ctx, d);
  } else {
    return nullptr;
  }
}

/// Display name of a type in a diagnostic: a declared type's own spelling, or the type expression itself.
[[nodiscard]] AlVal xa_tr_ty_disp_of(auto ty, auto ctx) {
  const auto nm = xa_tr_tyname(ty);
  if (al_is_null(nm)) {
    return xa_tr_ty_show(ty);
  } else {
    return xa_tr_type_disp(nm, ctx);
  }
}

/// Enforces every trait constraint of one type parameter against the registered impls, resolving a structured
/// type argument through the parameterized impl of its constructor.
[[nodiscard]] AlVal xa_tr_chk_one_impl(auto traits, auto ty, auto ctx) {
  if (al_is_null(traits)) {
    return true;
  } else if (al_truthy(xa_tr_has_impl_p(al_string_downcase(al_head(traits)), ty, ctx, int64_t{0}))) {
    return xa_tr_chk_one_impl(al_tail(traits), ty, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_disp_of(ty, ctx), al_cat(" does not implement trait ", al_head(traits))))));
  }
}

/// Enforces the trait constraints of every type parameter of one instantiation.
[[nodiscard]] AlVal xa_tr_chk_impls(auto cps, auto tys, auto ctx) {
  if (al_is_null(cps)) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_tr_chk_one_impl(al_tail(al_head(cps)), al_head(tys), ctx);
    return xa_tr_chk_impls(al_tail(cps), al_tail(tys), ctx);
  }
}

/// Binds the constrained type parameters of a specialization to their concrete type arguments.
[[nodiscard]] AlVal xa_tr_bind_cps(auto cps, auto tys, auto tyenv) {
  if (al_is_null(cps)) {
    return tyenv;
  } else {
    return xa_tr_bind_cps(
      al_tail(cps),
      al_tail(tys),
      xa_avl_put(al_head(al_head(cps)), al_head(tys), tyenv)
    );
  }
}

/// Tests whether one type parameter carries a trait constraint on this generic.
[[nodiscard]] AlVal xa_tr_cp_member_p(auto nm, auto cps) {
  if (al_is_null(cps)) {
    return nullptr;
  } else if (al_equal(nm, al_head(al_head(cps)))) {
    return true;
  } else {
    return xa_tr_cp_member_p(nm, al_tail(cps));
  }
}

/// Keeps the unconstrained type parameters of a generic, which survive into the specialized header.
[[nodiscard]] AlVal xa_tr_free_tps(auto alltp, auto cps, auto acc) {
  if (al_is_null(alltp)) {
    return al_reverse(acc);
  } else if (al_truthy(xa_tr_cp_member_p(al_head(alltp), cps))) {
    return xa_tr_free_tps(al_tail(alltp), cps, acc);
  } else {
    return xa_tr_free_tps(al_tail(alltp), cps, al_cons(al_head(alltp), acc));
  }
}

/// Converts a list of type-parameter names back into header symbols.
[[nodiscard]] AlVal xa_tr_syms(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_tr_syms(al_tail(xs), al_cons(al_sym(al_head(xs)), acc));
  }
}

/// Converts effect-parameter names back into `!e` header symbols, so a specialization re-declares every effect
/// parameter its inherited capability spec still mentions.
[[nodiscard]] AlVal xa_tr_eff_syms(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_tr_eff_syms(al_tail(xs), al_cons(al_sym(al_cat("!", al_head(xs))), acc));
  }
}

/// Substitutes the concrete type arguments into the declared parameter list of a specialization.
[[nodiscard]] AlVal xa_tr_subst_params(auto ps, auto tyenv, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_tr_subst_params(
      al_tail(ps),
      tyenv,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xa_trat_subst_sub(al_nth(int64_t{1}, p), tyenv), al_tail(al_tail(p)))); }, [&]() { return p; }), acc)
    );
  }
}

/// Builds the canonical owner key `<fn>|<t1>|<t2>...` (each part `xa-tr-klen`, so injective) of a monomorphized instance
/// so two distinct concrete type-argument tuples whose z-encoded `<fn>__xat_...` symbols ever collide are detected.
[[nodiscard]] AlVal xa_tr_spec_owner_loop(auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_tr_spec_owner_loop(
      al_tail(names),
      al_cat(acc, al_cat("|", xa_tr_klen(al_head(names))))
    );
  }
}

/// Queues one monomorphized instance, rejecting z-encoded specialization name collisions and depth cap
/// overflow. `benv` carries the complete type substitution of a parameterized impl's instance, which binds
/// every type parameter of its template rather than only the constrained ones; `owner` names the module that
/// wrote such an impl, so the generated helper keeps that module's privacy.
[[nodiscard]] AlVal xa_tr_enqueue(auto fnlow, auto spec, auto names, auto tyargs, auto benv, auto owner, auto st) {
  const auto okey = xa_tr_spec_owner_loop(names, xa_tr_klen(fnlow));
  const auto prev = xa_avl_get(al_cat("s:", spec), al_nth(int64_t{0}, st));
  if ((!al_is_null(prev)) && al_equal(al_tail(prev), okey)) {
    return st;
  } else if (!al_is_null(prev)) {
    throw std::runtime_error(al_str(al_cat("Impl error: trait specializations ", al_cat(al_tail(prev), al_cat(" and ", al_cat(okey, al_cat(" both generate ", al_cat(spec, "; rename one so the generated names stay distinct"))))))));
  } else {
    const auto d = (al_nth(int64_t{2}, st) + int64_t{1});
    if (d > xa_tr_depth_cap()) {
      throw std::runtime_error(al_str(al_cat("Type error: trait specialization depth exceeded while instantiating ", fnlow)));
    } else {
      return al_list(
        xa_avl_put(
          al_cat("s:", spec),
          okey,
          al_if(al_is_null(owner), [&]() { return al_nth(int64_t{0}, st); }, [&]() { return xa_avl_put(al_cat("so:", spec), owner, al_nth(int64_t{0}, st)); })
        ),
        al_cons(al_list(fnlow, spec, tyargs, d, benv), al_nth(int64_t{1}, st)),
        al_nth(int64_t{2}, st)
      );
    }
  }
}

/// Concrete type-parameter substitution of the specialization being rewritten, or nil outside one.
[[nodiscard]] AlVal xa_tr_sub_of(auto tps) {
  const auto h = xa_avl_get(" ?sub", tps);
  if (al_is_null(h)) {
    return nullptr;
  } else {
    return al_tail(h);
  }
}

/// Tests whether the rewriter is walking a template's abstract check copy.
[[nodiscard]] AlVal xa_tr_abs_p(auto tps) {
  return xa_sb_has_p(" ?abs", tps);
}

/// Tests whether a template type variable carries a given trait among its declared bounds (abstract mode only).
[[nodiscard]] AlVal xa_tr_tv_bound_p(auto nm, auto tlow, auto tps) {
  const auto h = xa_avl_get(nm, tps);
  return al_and(
    (!al_is_null(h)),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(h)),
        [&]() -> AlVal {
          return xa_tr_eff_member_p(tlow, al_tail(h));
        }
      );
    }
  );
}

/// Rewrites the declared type of one `(name T)` / `(name . T)` binder under a specialization's substitution.
[[nodiscard]] AlVal xa_tr_subst_binder(auto v, auto sub) {
  if (al_is_null(sub) || al_is_null(al_is_pair(v))) {
    return v;
  } else if (al_is_pair(al_tail(v))) {
    return al_cons(al_head(v), al_cons(xa_trat_subst_sub(al_nth(int64_t{1}, v), sub), al_tail(al_tail(v))));
  } else if (al_is_null(al_tail(v))) {
    return v;
  } else {
    return al_cons(al_head(v), xa_trat_subst_sub(al_tail(v), sub));
  }
}

/// Rewrites the declared types of a proper binder list (lambda parameters, `bind` binders) under a substitution.
[[nodiscard]] AlVal xa_tr_subst_plist(auto ps, auto sub) {
  if (al_truthy(sub) && al_is_pair(ps) && al_truthy(xa_proper_list_p(ps))) {
    return xa_tr_subst_params(ps, sub, nullptr);
  } else {
    return ps;
  }
}

/// Rewrites a list of argument expressions, returning `(arguments types state)`.
[[nodiscard]] AlVal xa_tr_rw_args(auto xs, auto env, auto tps, auto ctx, auto st, auto acc, auto tacc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_list(al_reverse(acc), al_reverse(tacc), st);
  } else {
    const auto r = xa_tr_rw_expr(al_head(xs), env, xa_trmp_want_clear(tps), ctx, st);
    return xa_tr_rw_args(
      al_tail(xs),
      env,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(al_nth(int64_t{0}, r), acc),
      al_cons(al_nth(int64_t{1}, r), tacc)
    );
  }
}

/// Rewrites a body form list, returning `(forms type-of-last state)`.
[[nodiscard]] AlVal xa_tr_rw_body(auto xs, auto env, auto tps, auto ctx, auto st, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_list(al_reverse(acc), nullptr, st);
  } else {
    const auto r = xa_tr_rw_expr(
      al_head(xs),
      env,
      al_if(al_is_pair(al_tail(xs)), [&]() { return xa_trmp_want_clear(tps); }, [&]() { return tps; }),
      ctx,
      st
    );
    if (al_is_pair(al_tail(xs))) {
      return xa_tr_rw_body(
        al_tail(xs),
        env,
        tps,
        ctx,
        al_nth(int64_t{2}, r),
        al_cons(al_nth(int64_t{0}, r), acc)
      );
    } else {
      return al_list(
        al_reverse(al_cons(al_nth(int64_t{0}, r), acc)),
        al_nth(int64_t{1}, r),
        al_nth(int64_t{2}, r)
      );
    }
  }
}

/// Rewrites `let` / `let*` / `par-let` bindings, extending the inference environment as it goes. Inside a
/// specialization each binder's declared type is instantiated, so `((tmp a) x)` binds `tmp` at the concrete type.
[[nodiscard]] AlVal xa_tr_rw_bnds(auto bnds, auto ienv, auto benv, auto seq, auto tps, auto ctx, auto st, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_list(al_reverse(acc), benv, st);
  } else {
    const auto b = al_head(bnds);
    const auto v = xa_tr_subst_binder(
      al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; }),
      xa_tr_sub_of(tps)
    );
    const auto init = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_nth(int64_t{1}, b); }, [&]() { return nullptr; });
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return xa_tr_chk_local(al_string_downcase(al_str(v)));
      } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
        return xa_tr_chk_local(al_string_downcase(al_str(al_head(v))));
      } else {
        return nullptr;
      }
    }();
    const auto dty = [&]() -> AlVal {
      if (al_is_null(al_is_pair(v))) {
        return nullptr;
      } else if (al_is_pair(al_tail(v))) {
        return al_nth(int64_t{1}, v);
      } else if (al_is_null(al_tail(v))) {
        return nullptr;
      } else {
        return al_tail(v);
      }
    }();
    const auto r = xa_tr_rw_expr(init, ienv, xa_trmp_want_put(tps, dty), ctx, st);
    const auto ity = al_if(al_is_null(al_nth(int64_t{1}, r)), [&]() { return xa_tr_adt_field_ty(init, ienv, ctx); }, [&]() { return al_nth(int64_t{1}, r); });
    const auto ty = al_if(al_is_null(dty), [&]() { return ity; }, [&]() { return dty; });
    const auto benv2 = al_if(al_is_null(nm), [&]() { return benv; }, [&]() { return xa_avl_put(nm, ty, benv); });
    const auto nb = al_if(al_is_pair(b), [&]() { return al_cons(v, al_cons(al_nth(int64_t{0}, r), al_tail(al_tail(b)))); }, [&]() { return b; });
    return xa_tr_rw_bnds(
      al_tail(bnds),
      al_if(al_truthy(seq), [&]() { return benv2; }, [&]() { return ienv; }),
      benv2,
      seq,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(nb, acc)
    );
  }
}

/// Rewrites `cond` clauses, joining the result types of every arm.
[[nodiscard]] AlVal xa_tr_rw_cls(auto cls, auto env, auto tps, auto ctx, auto st, auto acc, auto ty, auto first) {
  if (al_is_null(al_is_pair(cls))) {
    return al_list(al_reverse(acc), ty, st);
  } else {
    const auto c = al_head(cls);
    const auto r = xa_tr_rw_body(
      al_if(al_is_pair(c), [&]() { return c; }, [&]() { return nullptr; }),
      env,
      tps,
      ctx,
      st,
      nullptr
    );
    return xa_tr_rw_cls(
      al_tail(cls),
      env,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(al_if(al_is_pair(c), [&]() { return al_nth(int64_t{0}, r); }, [&]() { return c; }), acc),
      al_if(al_truthy(first), [&]() { return al_nth(int64_t{1}, r); }, [&]() { return xa_tr_join_ty(ty, al_nth(int64_t{1}, r)); }),
      nullptr
    );
  }
}

/// Rewrites `case` clause bodies while leaving the key datums of each clause intact; `sv` names the scrutinee
/// variable when this `case` is a lowered ADT `match`, so each arm knows the variant its tag selects.
[[nodiscard]] AlVal xa_tr_rw_case_cls(auto cls, auto sv, auto env, auto tps, auto ctx, auto st, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return al_list(al_reverse(acc), st);
  } else {
    const auto c = al_head(cls);
    const auto benv = al_if(al_is_pair(c), [&]() { return xa_tr_case_arm_env(sv, al_head(c), env); }, [&]() { return env; });
    const auto r = xa_tr_rw_body(
      al_if(al_is_pair(c), [&]() { return al_tail(c); }, [&]() { return nullptr; }),
      benv,
      tps,
      ctx,
      st,
      nullptr
    );
    return xa_tr_rw_case_cls(
      al_tail(cls),
      sv,
      env,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(al_if(al_is_pair(c), [&]() { return al_cons(al_head(c), al_nth(int64_t{0}, r)); }, [&]() { return c; }), acc)
    );
  }
}

/// Rewrites `match` clause bodies with every pattern binder bound as an unknown local.
[[nodiscard]] AlVal xa_tr_rw_match_cls(auto cls, auto env, auto tps, auto ctx, auto st, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return al_list(al_reverse(acc), st);
  } else {
    const auto c = al_head(cls);
    const auto benv = al_if(al_is_pair(c), [&]() { return xa_tr_pat_env(al_list(al_head(c)), env); }, [&]() { return env; });
    const auto r = xa_tr_rw_body(
      al_if(al_is_pair(c), [&]() { return al_tail(c); }, [&]() { return nullptr; }),
      benv,
      tps,
      ctx,
      st,
      nullptr
    );
    return xa_tr_rw_match_cls(
      al_tail(cls),
      env,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(al_if(al_is_pair(c), [&]() { return al_cons(al_head(c), al_nth(int64_t{0}, r)); }, [&]() { return c; }), acc)
    );
  }
}

/// Checks every argument of a resolved trait method call against the instantiated signature.
[[nodiscard]] AlVal xa_tr_chk_args(auto ps, auto tys, auto tp, auto dty, auto mdisp, auto i) {
  if (al_is_null(ps)) {
    return true;
  } else {
    const auto want = xa_tr_subst_tp(al_tail(al_head(ps)), tp, dty);
    const auto got = al_if(al_is_pair(tys), [&]() { return al_head(tys); }, [&]() { return nullptr; });
    if (al_is_null(got) ||
      al_equal(xa_tr_ty_key(want), "any") ||
      al_equal(xa_tr_ty_key(got), xa_tr_ty_key(want))) {
      return xa_tr_chk_args(
        al_tail(ps),
        al_if(al_is_pair(tys), [&]() { return al_tail(tys); }, [&]() { return nullptr; }),
        tp,
        dty,
        mdisp,
        (i + int64_t{1})
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: argument ", al_cat(al_str((i + int64_t{1})), al_cat(" of trait method ", al_cat(mdisp, al_cat(" expects ", al_cat(xa_tr_ty_show(want), al_cat(" but got ", xa_tr_ty_show(got))))))))));
    }
  }
}

/// Declared parameter types of a trait method instantiated at the receiver type.
[[nodiscard]] AlVal xa_tr_stub_ptys(auto ps, auto tp, auto dty, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_reverse(acc);
  } else {
    return xa_tr_stub_ptys(
      al_tail(ps),
      tp,
      dty,
      al_cons(xa_tr_subst_tp(al_tail(al_head(ps)), tp, dty), acc)
    );
  }
}

/// Typed stub parameters `((p0 T0) (p1 T1) ...)` over a list of parameter types.
[[nodiscard]] AlVal xa_tr_stub_params(auto ptys, auto i, auto acc) {
  if (al_is_null(al_is_pair(ptys))) {
    return al_reverse(acc);
  } else {
    return xa_tr_stub_params(
      al_tail(ptys),
      (i + int64_t{1}),
      al_cons(al_list(al_sym(al_cat("p", al_str(i))), al_head(ptys)), acc)
    );
  }
}

/// Binds each argument of a stubbed call to a fresh `__xat_a<i>` temporary, returning the `let` binding list.
[[nodiscard]] AlVal xa_tr_stub_tmps(auto args, auto i, auto acc) {
  if (al_is_null(al_is_pair(args))) {
    return al_reverse(acc);
  } else {
    return xa_tr_stub_tmps(
      al_tail(args),
      (i + int64_t{1}),
      al_cons(al_list(al_sym(al_cat("__xat_a", al_str(i))), al_head(args)), acc)
    );
  }
}

/// Capability clause re-declaring a trait method's normalized effects (lowercase `!cap` names) on its stub type, or
/// `!pure` when it is pure (omitting the 3rd `fn` slot would leave the stub unannotated and require `!dyn` in any
/// module that also has escaping effectful closures).
[[nodiscard]] AlVal xa_tr_stub_caps(auto effs) {
  if (al_is_null(effs)) {
    return al_sym("!pure");
  } else if (al_is_null(al_tail(effs))) {
    return al_sym(al_head(effs));
  } else {
    return xa_tr_syms(effs, nullptr);
  }
}

/// Stands in for a trait method call on a template type variable inside the template's abstract check copy:
///   (let ((__xat_a0 arg0) ...)
///     (let ((__xat_stub (__xa_uniq nil (lambda ((p0 T0) ...) -> R (error ...)) '(fn (T0 ...) R !eff))))
///       (funcall __xat_stub __xat_a0 ...)))
/// (the typed binder in the shape macro expansion gives every annotated `let`). The arguments are evaluated first,
/// outside every generated binder, and the declared function type carries the method's exact signature and
/// effects (`!pure` when pure) at that type variable, so the typechecker and capability checker see the call the
/// trait declares while no impl is chosen. The copy is never called, so the stub body never runs.
[[nodiscard]] AlVal xa_tr_stub_call(auto mrec, auto tp, auto dty, auto args) {
  const auto ptys = xa_tr_stub_ptys(al_nth(int64_t{2}, mrec), tp, dty, nullptr);
  const auto rty = xa_tr_subst_tp(al_nth(int64_t{3}, mrec), tp, dty);
  const auto fty = al_list(al_sym("fn"), ptys, rty, xa_tr_stub_caps(al_nth(int64_t{4}, mrec)));
  const auto lam = al_list(
    al_sym("lambda"),
    xa_tr_stub_params(ptys, int64_t{0}, nullptr),
    al_sym("->"),
    rty,
    al_list(
      al_sym("error"),
      al_cat("unreachable trait method stub ", al_nth(int64_t{1}, mrec))
    )
  );
  const auto tmps = xa_tr_stub_tmps(args, int64_t{0}, nullptr);
  return al_list(
    al_sym("let"),
    tmps,
    al_list(
      al_sym("let"),
      al_list(
        al_list(
          al_sym("__xat_stub"),
          al_list(al_sym("__xa_uniq"), nullptr, lam, al_list(al_sym("quote"), fty))
        )
      ),
      al_cons(al_sym("funcall"), al_cons(al_sym("__xat_stub"), xa_tr_binder_syms(tmps, nullptr)))
    )
  );
}

/// The binder symbols of a `let` binding list, in order.
[[nodiscard]] AlVal xa_tr_binder_syms(auto bnds, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return al_reverse(acc);
  } else {
    return xa_tr_binder_syms(al_tail(bnds), al_cons(al_head(al_head(bnds)), acc));
  }
}

/// Looks up the generated helper of one trait method at a concrete receiver type, named or structured.
[[nodiscard]] AlVal xa_tr_impl_hit(auto tlow, auto dty, auto hn, auto ctx) {
  const auto ident = xa_tr_ty_ident(dty);
  if (al_is_null(ident)) {
    return nullptr;
  } else {
    return xa_avl_get(al_cat("im:", xa_tr_k3(tlow, ident, hn)), ctx);
  }
}

/// Resolves a concrete trait-method call directly to its impl helper, with zero runtime dispatch. A receiver
/// typed by a type parameter is only legal inside a template's abstract check copy, and only when the trait is
/// among that variable's declared bounds; it becomes a typed stub there (`xa-tr-stub-call`). A structured
/// receiver with no impl of its own shape goes to the parameterized impl of its constructor.
[[nodiscard]] AlVal xa_tr_rw_method(auto hn, auto args, auto tys, auto tps, auto ctx, auto st) {
  if (al_truthy(xa_trdyn_recv_p(tys))) {
    return xa_trdyn_rw_call(hn, args, tys, ctx, st);
  } else if (al_truthy(xa_trmp_mp_trec_p(xa_trmp_trec(al_tail(xa_avl_get(al_cat("m:", hn), ctx)), ctx)))) {
    return xa_trmp_rw_method(hn, args, tys, tps, ctx, st);
  } else {
    return xa_tr_rw_method_1(hn, args, tys, tps, ctx, st);
  }
}

/// The Wave-T11 receiver-dispatch path of `xa-tr-rw-method`.
[[nodiscard]] AlVal xa_tr_rw_method_1(auto hn, auto args, auto tys, auto tps, auto ctx, auto st) {
  const auto tlow = al_tail(xa_avl_get(al_cat("m:", hn), ctx));
  const auto trec = al_tail(xa_avl_get(al_cat("t:", tlow), ctx));
  const auto tdisp = al_nth(int64_t{0}, trec);
  const auto tp = al_nth(int64_t{1}, trec);
  const auto mrec = xa_tr_find_method(al_nth(int64_t{2}, trec), hn);
  const auto ps = al_nth(int64_t{2}, mrec);
  const auto mdisp = al_nth(int64_t{1}, mrec);
  [[maybe_unused]] const auto _ar = [&]() -> AlVal {
    if (al_equal(xa_list_len(args), xa_list_len(ps))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: trait method ", al_cat(mdisp, al_cat(" expects ", al_cat(al_str(xa_list_len(ps)), " arguments"))))));
    }
  }();
  const auto dty = al_nth(al_nth(int64_t{5}, mrec), tys);
  const auto dname = xa_tr_tyname(dty);
  [[maybe_unused]] const auto _u = [&]() -> AlVal {
    if (al_is_null(dty)) {
      throw std::runtime_error(al_str(al_cat("Type error: cannot infer the receiver type of trait method ", mdisp)));
    } else {
      return true;
    }
  }();
  const auto tvar = al_and(dname, [&]() -> AlVal { return xa_sb_has_p(dname, tps); });
  [[maybe_unused]] const auto _tv = [&]() -> AlVal {
    if (al_truthy(tvar) && al_is_null(xa_tr_tv_bound_p(dname, tlow, tps))) {
      throw std::runtime_error(al_str(al_cat("Type error: type parameter ", al_cat(dname, al_cat(" lacks required trait constraint ", tdisp)))));
    } else {
      return true;
    }
  }();
  const auto rty = xa_tr_subst_tp(al_nth(int64_t{3}, mrec), tp, dty);
  [[maybe_unused]] const auto _ck = xa_tr_chk_args(ps, tys, tp, dty, mdisp, int64_t{0});
  const auto impl = al_if(al_truthy(tvar), [&]() { return nullptr; }, [&]() { return xa_tr_impl_hit(tlow, dty, hn, ctx); });
  if (al_truthy(tvar)) {
    return al_list(xa_tr_stub_call(mrec, tp, dty, args), rty, st);
  } else if (!al_is_null(impl)) {
    return al_list(al_cons(al_sym(al_tail(impl)), args), rty, st);
  } else {
    return xa_tr_rw_bmethod(
      hn,
      args,
      tps,
      ctx,
      st,
      tlow,
      tdisp,
      tp,
      mrec,
      xa_trdyn_disp_ty(dty, tlow, tps, ctx),
      rty
    );
  }
}

/// Resolves a trait-method call whose receiver is a structured type through the parameterized impl of its
/// constructor: the impl's type parameters are bound from the receiver, every element constraint is enforced,
/// and the method template is monomorphized once per receiver type under the impl helper name of the shared
/// naming contract (`(Ord (list i64))` reaches `__xat_impl_ord_list_i64_cmp`). A recursive call on the same
/// receiver type finds that instance already queued, so the specialized body keeps its own tail recursion.
/// Inside a template's abstract check copy the call becomes a typed stub instead, once the bounds of the
/// template's own type variables are shown to cover the impl's element constraints.
[[nodiscard]] AlVal xa_tr_rw_bmethod(auto hn, auto args, auto tps, auto ctx, auto st, auto tlow, auto tdisp, auto tp, auto mrec, auto dty, auto rty) {
  const auto head = al_if((al_is_pair(dty) && al_truthy(xa_proper_list_p(dty))), [&]() { return xa_tr_ty_head(dty); }, [&]() { return nullptr; });
  const auto pr = al_if(al_is_null(head), [&]() { return nullptr; }, [&]() { return xa_avl_get(al_cat("p:", xa_tr_k2(tlow, head)), ctx); });
  [[maybe_unused]] const auto _im = [&]() -> AlVal {
    if (al_truthy(pr)) {
      return true;
    } else if (al_truthy(head) && al_truthy(xa_trxu_pimpl_refusal(tlow, xa_tr_zenc(head), ctx))) {
      return xa_trxu_refused(
        tdisp,
        xa_tr_ty_show(dty),
        xa_trxu_pimpl_refusal(tlow, xa_tr_zenc(head), ctx)
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_disp_of(dty, ctx), al_cat(" does not implement trait ", tdisp)))));
    }
  }();
  const auto rec = al_tail(pr);
  const auto targs = al_nth(int64_t{1}, rec);
  const auto tas = al_tail(dty);
  [[maybe_unused]] const auto _ar = [&]() -> AlVal {
    if (al_equal(xa_list_len(targs), xa_list_len(tas))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(dty), al_cat(" does not implement trait ", tdisp)))));
    }
  }();
  const auto tyenv = xa_tr_zip_env(targs, tas, nullptr);
  const auto itps = al_nth(int64_t{0}, rec);
  const auto itys = xa_tr_env_tys(itps, tyenv, nullptr);
  if (al_truthy(xa_tr_abs_p(tps))) {
    [[maybe_unused]] const auto _en = xa_tr_chk_entail(itps, itys, tps, ctx, tdisp);
    return al_list(xa_tr_stub_call(mrec, tp, dty, args), rty, st);
  } else {
    [[maybe_unused]] const auto _el = xa_tr_chk_impls(itps, itys, ctx);
    [[maybe_unused]] const auto _sp = xa_tr_chk_conc_supers(xa_tr_all_supers(tlow, ctx), dty, tdisp, ctx);
    const auto comp = xa_tr_ty_comp(dty);
    [[maybe_unused]] const auto _c = [&]() -> AlVal {
      if (al_is_null(comp)) {
        throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(dty), al_cat(" cannot instantiate trait ", tdisp)))));
      } else {
        return true;
      }
    }();
    const auto tmpl = xa_tr_bimpl_name(tlow, xa_tr_zenc(head), hn);
    const auto own = xa_avl_get(al_cat("io:", tmpl), ctx);
    const auto spec = xa_tr_impl_name_c(tlow, comp, hn);
    const auto st1 = xa_tr_enqueue(
      tmpl,
      spec,
      al_list(xa_tr_ty_ident(dty)),
      itys,
      tyenv,
      al_if(al_is_null(own), [&]() { return nullptr; }, [&]() { return al_tail(own); }),
      st
    );
    return al_list(al_cons(al_sym(spec), args), rty, st1);
  }
}

/// Re-checks every supertrait obligation at the concrete type one parameterized impl is instantiated for. Pass
/// A proves the obligation structurally over the whole constructor; this proves it again for the exact element
/// types the call supplies, so `(cmp (list (make-NoEq 1)) ...)` is rejected when `NoEq` has no `Eq` impl even
/// though `(list a)` does have one for every `a` that is `Eq`.
[[nodiscard]] AlVal xa_tr_chk_conc_supers(auto ss, auto dty, auto tdisp, auto ctx) {
  if (al_is_null(ss)) {
    return true;
  } else if (al_truthy(xa_tr_has_impl_p(al_head(ss), dty, ctx, int64_t{0}))) {
    return xa_tr_chk_conc_supers(al_tail(ss), dty, tdisp, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(dty), al_cat(" must implement supertrait ", al_cat(xa_tr_trait_disp(al_head(ss), ctx), al_cat(" required by ", tdisp)))))));
  }
}

/// Requires every trait of a callee constraint among the bounds of the template type variable bound to it.
[[nodiscard]] AlVal xa_tr_chk_tv_traits(auto traits, auto nm, auto tps) {
  if (al_is_null(traits)) {
    return true;
  } else if (al_truthy(xa_tr_tv_bound_p(nm, al_string_downcase(al_head(traits)), tps))) {
    return xa_tr_chk_tv_traits(al_tail(traits), nm, tps);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: type parameter ", al_cat(nm, al_cat(" lacks required trait constraint ", al_head(traits))))));
  }
}

/// Entailment of one constraint by an open type argument inside a template's abstract check copy: the type's
/// constructor must carry a parameterized impl of the trait. The impl's own element constraints are enforced
/// when an instance is built, at the concrete types the caller supplies there.
[[nodiscard]] AlVal xa_tr_chk_abs_traits(auto traits, auto ty, auto ctx) {
  const auto h = al_if((al_is_pair(ty) && al_truthy(xa_proper_list_p(ty))), [&]() { return xa_tr_ty_head(ty); }, [&]() { return nullptr; });
  if (al_is_null(h)) {
    throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(ty), " cannot instantiate a trait-constrained type parameter"))));
  } else {
    return xa_tr_chk_abs_loop(traits, ty, h, ctx);
  }
}

/// Checks one open type argument against each trait of a bound, by the parameterized impls of its constructor.
[[nodiscard]] AlVal xa_tr_chk_abs_loop(auto traits, auto ty, auto h, auto ctx) {
  if (al_is_null(traits)) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_cat("p:", xa_tr_k2(al_string_downcase(al_head(traits)), h)), ctx))) {
    return xa_tr_chk_abs_loop(al_tail(traits), ty, h, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(ty), al_cat(" does not implement trait ", al_head(traits))))));
  }
}

/// Checks the trait constraints of one constrained generic call made inside a template's abstract check copy: a
/// type argument that is one of the template's own type variables must carry every trait the callee requires
/// (bounded polymorphism), a concrete one must be a named type implementing each of them, and a structured one
/// must have a parameterized impl of each.
[[nodiscard]] AlVal xa_tr_chk_entail(auto cps, auto tys, auto tps, auto ctx, auto fname) {
  if (al_is_null(cps)) {
    return true;
  } else {
    const auto ty = al_head(tys);
    const auto nm = xa_tr_tyname(ty);
    [[maybe_unused]] const auto _c = [&]() -> AlVal {
      if (al_truthy(nm) && al_truthy(xa_sb_has_p(nm, tps))) {
        return xa_tr_chk_tv_traits(al_tail(al_head(cps)), nm, tps);
      } else if (!al_is_null(nm)) {
        return xa_tr_chk_one_impl(al_tail(al_head(cps)), ty, ctx);
      } else if (al_is_pair(ty)) {
        return xa_tr_chk_abs_traits(al_tail(al_head(cps)), ty, ctx);
      } else {
        throw std::runtime_error(al_str(al_cat("Type error: type ", al_cat(xa_tr_ty_show(ty), al_cat(" cannot instantiate type parameter ", al_cat(al_head(al_head(cps)), al_cat(" of ", fname)))))));
      }
    }();
    return xa_tr_chk_entail(al_tail(cps), al_tail(tys), tps, ctx, fname);
  }
}

/// Rewrites a call of a constrained generic to its monomorphized instance, queueing the instance. Inside a
/// template's abstract check copy the call goes to the callee's own check copy instead, once the bounds of the
/// template's type variables are shown to cover the callee's constraints; no instance is queued from there.
[[nodiscard]] AlVal xa_tr_rw_generic(auto hn, auto args, auto tys, auto tps, auto ctx, auto st) {
  return xa_trmp_rw_generic(hn, args, tys, tps, ctx, st);
}

/// Tests whether a substituted type still mentions an unbound type parameter, making it unusable.
[[nodiscard]] AlVal xa_tr_ty_open_p(auto ty, auto tpset) {
  return xa_tr_ty_open_loop(al_list(ty), tpset);
}

/// Explicit-stack scan for leftover type parameters inside a substituted type expression.
[[nodiscard]] AlVal xa_tr_ty_open_loop(auto stk, auto tpset) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(x)) {
      return xa_tr_ty_open_loop(rem, tpset);
    } else if (al_is_sym(x)) {
      if (al_truthy(xa_sb_has_p(al_string_downcase(al_str(x)), tpset))) {
        return true;
      } else {
        return xa_tr_ty_open_loop(rem, tpset);
      }
    } else if (al_is_pair(x)) {
      return xa_tr_ty_open_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), tpset);
    } else {
      return xa_tr_ty_open_loop(rem, tpset);
    }
  }
}

/// Rewrites one call form, resolving trait methods and constrained generics by their argument types.
[[nodiscard]] AlVal xa_tr_rw_call(auto hn, auto e, auto env, auto tps, auto ctx, auto st) {
  const auto r = xa_trmp_rw_call_args(hn, al_tail(e), env, tps, ctx, st);
  if (al_truthy(xa_tr_env_has_p(hn, env))) {
    return al_list(al_cons(al_head(e), al_nth(int64_t{0}, r)), nullptr, al_nth(int64_t{2}, r));
  } else if (al_truthy(xa_sb_has_p(al_cat("f:", hn), ctx))) {
    return xa_trdyn_null_wrap(hn, r, e, env, tps, ctx);
  } else if (al_truthy(xa_sb_has_p(al_cat("m:", hn), ctx))) {
    return xa_tr_rw_method(
      hn,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      tps,
      ctx,
      al_nth(int64_t{2}, r)
    );
  } else if (al_truthy(xa_sb_has_p(al_cat("g:", hn), ctx))) {
    return xa_tr_rw_generic(
      hn,
      al_nth(int64_t{0}, r),
      al_nth(int64_t{1}, r),
      tps,
      ctx,
      al_nth(int64_t{2}, r)
    );
  } else if (al_string_find(hn, "__xat__chk", int64_t{0}) >= int64_t{0}) {
    throw std::runtime_error(al_str(al_cat("Trait error: forbidden internal compiler name ", al_cat(hn, ": a template check copy is never callable"))));
  } else {
    return xa_trdyn_null_wrap(hn, r, e, env, tps, ctx);
  }
}

/// Rewrites a `lambda`, binding its parameters before walking the body. Inside a specialization the parameter and
/// return annotations are instantiated at the concrete types.
[[nodiscard]] AlVal xa_tr_rw_lambda(auto hd, auto args, auto env, auto tps, auto ctx, auto st) {
  const auto lh = xa_parse_lambda_hdr(args);
  const auto sub = xa_tr_sub_of(tps);
  const auto lps = xa_tr_subst_plist(al_nth(int64_t{0}, lh), sub);
  const auto lret = al_if(al_is_null(sub), [&]() { return al_nth(int64_t{3}, lh); }, [&]() { return xa_trat_subst_sub(al_nth(int64_t{3}, lh), sub); });
  const auto benv = xa_tr_params_env(lps, env);
  const auto r = xa_tr_rw_body(
    al_nth(int64_t{4}, lh),
    benv,
    xa_trmp_want_put(
      tps,
      al_if(al_truthy(al_nth(int64_t{2}, lh)), [&]() { return lret; }, [&]() { return nullptr; })
    ),
    ctx,
    st,
    nullptr
  );
  const auto pfx = al_if(al_truthy(al_nth(int64_t{2}, lh)), [&]() { return al_list(hd, lps, al_sym("->"), lret); }, [&]() { return al_list(hd, lps); });
  return al_list(xa_append_fast(pfx, al_nth(int64_t{0}, r)), nullptr, al_nth(int64_t{2}, r));
}

/// Positional value types produced by a `bind`/`mv-let` producer type (`(values T1 T2 ...)` -> `(T1 T2 ...)`,
/// any other concrete type -> `(T)`, nil -> nil), expanding top-level aliases when needed.
[[nodiscard]] AlVal xa_tr_values_tys(auto pty, auto tps, auto ctx) {
  if (al_is_null(pty)) {
    return nullptr;
  } else {
    const auto et = [&]() -> AlVal {
      if (al_is_pair(pty) &&
        al_is_sym(al_head(pty)) &&
        al_equal(al_string_downcase(al_str(al_head(pty))), "values")) {
        return pty;
      } else if (al_is_null(xa_avl_get(" ?ta", ctx))) {
        return pty;
      } else {
        return xa_tr_exp_ty(
          pty,
          al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xa_avl_keys_stk(al_list(tps), nullptr); }),
          ctx
        );
      }
    }();
    if (al_is_pair(et) &&
      al_truthy(xa_proper_list_p(et)) &&
      al_is_sym(al_head(et)) &&
      al_equal(al_string_downcase(al_str(al_head(et))), "values")) {
      return al_tail(et);
    } else {
      return al_list(et);
    }
  }
}

/// Binds `bind`/`mv-let` parameters into `env`, keeping explicit `(x T)` annotations and filling bare binders
/// from the producer's positional `(values T1 T2 ...)` types `ptys`.
[[nodiscard]] AlVal xa_tr_bind_params_env(auto ps, auto ptys, auto env) {
  if (al_is_null(al_is_pair(ps))) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(p)) {
        return xa_tr_chk_local(al_string_downcase(al_str(p)));
      } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return xa_tr_chk_local(al_string_downcase(al_str(al_head(p))));
      } else {
        return nullptr;
      }
    }();
    const auto pty = al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return nullptr; });
    const auto ty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_nth(int64_t{1}, p); }, [&]() { return pty; });
    return xa_tr_bind_params_env(
      al_tail(ps),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      al_if(al_is_null(nm), [&]() { return env; }, [&]() { return xa_avl_put(nm, ty, env); })
    );
  }
}

/// Rewrites `bind` / `mv-let`: the producer under the enclosing scope, the body with every bare or typed `(x T)`
/// binder in scope (declared type or positional type from `(values ...)`), taking the body's type.
[[nodiscard]] AlVal xa_tr_rw_bind(auto hd, auto args, auto e, auto env, auto tps, auto ctx, auto st) {
  if (al_is_null((al_is_pair(args) && al_is_pair(al_tail(args))))) {
    return al_list(e, nullptr, st);
  } else {
    const auto bnds = xa_tr_subst_plist(al_head(args), xa_tr_sub_of(tps));
    const auto rp = xa_tr_rw_expr(
      al_nth(int64_t{1}, args),
      env,
      xa_trmp_want_put(tps, xa_trmp_values_want(bnds)),
      ctx,
      st
    );
    const auto ptys = xa_tr_values_tys(al_nth(int64_t{1}, rp), tps, ctx);
    const auto benv = al_if(al_truthy(xa_proper_list_p(bnds)), [&]() { return xa_tr_bind_params_env(bnds, ptys, env); }, [&]() { return xa_tr_pat_env(al_list(bnds), env); });
    const auto r = xa_tr_rw_body(al_tail(al_tail(args)), benv, tps, ctx, al_nth(int64_t{2}, rp), nullptr);
    return al_list(
      al_cons(hd, al_cons(bnds, al_cons(al_nth(int64_t{0}, rp), al_nth(int64_t{0}, r)))),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  }
}

/// Rewrites `__xa_uniq`, instantiating its quoted type annotation inside a specialization or normalizing any
/// associated-type projection it carries, and failing closed if an unresolved projection remains.
[[nodiscard]] AlVal xa_tr_rw_uniq(auto hd, auto args, auto env, auto tps, auto ctx, auto st) {
  if (al_truthy(xa_mty_marker_spec(args))) {
    return xa_tr_rw_mty_marker(hd, args, env, tps, ctx, st);
  } else {
    return xa_tr_rw_uniq_ann(hd, args, env, tps, ctx, st);
  }
}

/// Rewrites a Wave-T18 pattern marker: the quoted spec gets the specialization's substitution (types inside type
/// patterns), the wrapped code is rewritten, and the local inferencer learns the binder's type from the spec.
[[nodiscard]] AlVal xa_tr_rw_mty_marker(auto hd, auto args, auto env, auto tps, auto ctx, auto st) {
  const auto spec = xa_mty_marker_spec(args);
  const auto sub = xa_tr_sub_of(tps);
  const auto nspec = al_if(al_truthy(sub), [&]() { return xa_trat_subst_sub(spec, sub); }, [&]() { return spec; });
  const auto r = xa_tr_rw_expr(al_nth(int64_t{1}, args), env, xa_trmp_want_clear(tps), ctx, st);
  return al_list(
    al_list(hd, nullptr, al_nth(int64_t{0}, r), nullptr, al_list(al_sym("quote"), nspec)),
    xa_tr_mty_ty(nspec, al_nth(int64_t{1}, r), env),
    al_nth(int64_t{2}, r)
  );
}

/// Raw type the local inferencer gives a marker: a type pattern's type (the wrapped type for `any`), the
/// non-`nil` part for `__xa_nn`, a single static descriptor's type for `__xa_msrc`, else the wrapped type.
[[nodiscard]] AlVal xa_tr_mty_ty(auto spec, auto ity, auto env) {
  const auto hd = al_str(al_head(spec));
  if (al_equal(hd, "__xa_mty")) {
    return xa_tr_mty_clip(spec, ity);
  } else if (al_equal(hd, "__xa_nn")) {
    if (al_equal(xa_mpat_hn(ity), "?")) {
      return al_nth(int64_t{1}, ity);
    } else {
      return ity;
    }
  } else if (al_equal(hd, "__xa_msrc")) {
    if (al_is_pair(al_tail(spec)) && al_is_null(al_tail(al_tail(spec)))) {
      return xa_tr_sdx_ty(al_nth(int64_t{1}, spec), env);
    } else {
      return nullptr;
    }
  } else if (al_equal(hd, "__xa_many")) {
    return nullptr;
  } else {
    return ity;
  }
}

/// Raw type of a static descriptor (a variable, a type-pattern marker or a record field marker), else nil: the
/// marker path down to the root variable is collected, then applied innermost first.
[[nodiscard]] AlVal xa_tr_sdx_ty(auto sdx, auto env) {
  return xa_tr_sdx_path(sdx, nullptr, env);
}

/// Collects the marker path of a descriptor (innermost step first) and types its root.
[[nodiscard]] AlVal xa_tr_sdx_path(auto sdx, auto ops, auto env) {
  const auto spec = al_if((al_is_pair(sdx) && al_equal(al_head(sdx), al_sym("__xa_uniq"))), [&]() { return xa_mty_marker_spec(al_tail(sdx)); }, [&]() { return nullptr; });
  if (al_is_sym(sdx) && (!al_is_null(sdx))) {
    return xa_tr_sdx_apply(ops, xa_tr_env_ty(al_str(sdx), env));
  } else if (al_is_null(spec)) {
    return nullptr;
  } else if (al_equal(al_str(al_head(spec)), "__xa_mty")) {
    return xa_tr_sdx_path(al_nth(int64_t{2}, sdx), al_cons(spec, ops), env);
  } else if (al_equal(al_str(al_head(spec)), "__xa_mfld")) {
    return xa_tr_sdx_path(al_nth(int64_t{1}, spec), al_cons(spec, ops), env);
  } else {
    return nullptr;
  }
}

/// Applies collected descriptor steps to a root type.
[[nodiscard]] AlVal xa_tr_sdx_apply(auto ops, auto ty) {
  if (al_is_null(ops)) {
    return ty;
  } else if (al_equal(al_str(al_head(al_head(ops))), "__xa_mty")) {
    return xa_tr_sdx_apply(al_tail(ops), xa_tr_mty_clip(al_head(ops), ty));
  } else {
    return xa_tr_sdx_apply(
      al_tail(ops),
      xa_tr_field_ty(
        ty,
        al_str(al_nth(int64_t{2}, al_head(ops))),
        al_str(al_nth(int64_t{3}, al_head(ops)))
      )
    );
  }
}

/// Raw type of a type-pattern marker over a value of raw type `ity`: the pattern's type, or for `any` (a binder arm)
/// `ity` without its `?` once an earlier unguarded arm matched `nil`.
[[nodiscard]] AlVal xa_tr_mty_clip(auto spec, auto ity) {
  if (al_is_null((al_is_sym(al_nth(int64_t{1}, spec)) &&
    al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, spec))), "any")))) {
    return al_nth(int64_t{1}, spec);
  } else if (al_equal(xa_mpat_hn(ity), "?") &&
    al_truthy(xa_mpat_member_equal_p(al_list("nil"), al_nth(int64_t{2}, spec)))) {
    return al_nth(int64_t{1}, ity);
  } else {
    return ity;
  }
}

/// Raw type of field `k` (mode "req" / "opt" / "dflt") of a raw record or map type, else nil.
[[nodiscard]] AlVal xa_tr_field_ty(auto ty, auto k, auto mode) {
  if (al_truthy(xa_rec_type_p(ty))) {
    const auto f = al_assoc(k, xa_rec_p_fields(xa_rec_parse(ty)));
    if (al_is_null(f)) {
      return nullptr;
    } else if (al_equal(mode, "opt") && al_is_null(al_nth(int64_t{1}, f))) {
      return al_list(al_sym("?"), al_nth(int64_t{2}, f));
    } else {
      return al_nth(int64_t{2}, f);
    }
  } else if (al_equal(xa_mpat_hn(ty), "map") && al_equal(xa_list_len(ty), int64_t{3})) {
    if (al_equal(mode, "opt")) {
      return al_list(al_sym("?"), al_nth(int64_t{2}, ty));
    } else {
      return al_nth(int64_t{2}, ty);
    }
  } else {
    return nullptr;
  }
}

/// Rewrites `__xa_uniq` with a quoted type annotation (see `xa-tr-rw-uniq`).
[[nodiscard]] AlVal xa_tr_rw_uniq_ann(auto hd, auto args, auto env, auto tps, auto ctx, auto st) {
  const auto q0 = xa_nth_safe(int64_t{2}, args);
  const auto qq = (al_is_pair(q0) &&
    al_is_sym(al_head(q0)) &&
    al_equal(al_str(al_head(q0)), "quote") &&
    al_is_pair(al_tail(q0)));
  const auto sub = xa_tr_sub_of(tps);
  const auto qt = [&]() -> AlVal {
    if (al_truthy(qq)) {
      if (al_truthy(sub)) {
        return xa_trat_subst_sub(al_nth(int64_t{1}, q0), sub);
      } else {
        return xa_trat_fix_ty(al_nth(int64_t{1}, q0), tps, ctx);
      }
    } else {
      return nullptr;
    }
  }();
  [[maybe_unused]] const auto _up = [&]() -> AlVal {
    if (al_truthy(qq) && al_truthy(xa_trat_has_proj_p(qt, ctx))) {
      throw std::runtime_error(al_str(al_cat("Type error: cannot resolve associated type projection ", al_format_sexp(qt))));
    } else {
      return true;
    }
  }();
  const auto r = xa_trmp_rw_args_w(
    args,
    al_list(
      nullptr,
      al_if(al_truthy(qq), [&]() { return xa_trat_fix_ty(qt, tps, ctx); }, [&]() { return nullptr; })
    ),
    nullptr,
    nullptr,
    env,
    xa_trmp_want_clear(tps),
    ctx,
    st,
    nullptr,
    nullptr
  );
  const auto chg = al_and(
    qq,
    [&]() -> AlVal {
      return al_or(sub, [&]() -> AlVal { return xa_trat_has_proj_p(al_nth(int64_t{1}, q0), ctx); });
    }
  );
  const auto q = al_if(al_truthy(chg), [&]() { return al_list(al_sym("quote"), qt); }, [&]() { return q0; });
  const auto ra = al_nth(int64_t{0}, r);
  const auto na = al_if(al_truthy(chg), [&]() { return al_cons(al_head(ra), al_cons(al_nth(int64_t{1}, ra), al_cons(q, al_tail(al_tail(al_tail(ra)))))); }, [&]() { return ra; });
  return al_list(
    al_cons(hd, na),
    al_if(al_truthy(qq), [&]() { return al_nth(int64_t{1}, q); }, [&]() { return xa_nth_safe(int64_t{1}, al_nth(int64_t{1}, r)); }),
    al_nth(int64_t{2}, r)
  );
}

/// Rewrites one compound form, dispatching the binding forms before ordinary calls.
[[nodiscard]] AlVal xa_tr_rw_form(auto hd, auto hn, auto args, auto e, auto env, auto tps, auto ctx, auto st) {
  if (al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
    return al_list(
      e,
      al_if(al_equal(hn, "quote"), [&]() { return xa_tr_quote_ty(args); }, [&]() { return al_sym("vec"); }),
      st
    );
  } else if (al_truthy(xa_str_in(hn, "let", "let*", "par-let"))) {
    const auto seq = al_equal(hn, "let*");
    const auto rb = xa_tr_rw_bnds(al_head(args), env, env, seq, xa_trmp_want_clear(tps), ctx, st, nullptr);
    const auto r = xa_tr_rw_body(
      al_tail(args),
      al_nth(int64_t{1}, rb),
      tps,
      ctx,
      al_nth(int64_t{2}, rb),
      nullptr
    );
    return al_list(
      al_cons(hd, al_cons(al_nth(int64_t{0}, rb), al_nth(int64_t{0}, r))),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  } else if (al_equal(hn, "lambda")) {
    return xa_tr_rw_lambda(hd, args, env, tps, ctx, st);
  } else if (al_truthy(xa_str_in(hn, "mv-let", "bind"))) {
    return xa_tr_rw_bind(hd, args, e, env, tps, ctx, st);
  } else if (al_equal(hn, "if")) {
    const auto r = xa_trmp_rw_if_args(args, env, tps, ctx, st);
    return al_list(
      al_cons(hd, al_nth(int64_t{0}, r)),
      [&]() -> AlVal {
        if (al_equal(xa_list_len(args), int64_t{3})) {
          return xa_tr_join_ty(
            al_nth(int64_t{1}, al_nth(int64_t{1}, r)),
            al_nth(int64_t{2}, al_nth(int64_t{1}, r))
          );
        } else {
          return nullptr;
        }
      }(),
      al_nth(int64_t{2}, r)
    );
  } else if (al_equal(hn, "cond")) {
    const auto r = xa_tr_rw_cls(args, env, tps, ctx, st, nullptr, nullptr, true);
    return al_list(
      al_cons(hd, al_nth(int64_t{0}, r)),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  } else if (al_equal(hn, "case")) {
    const auto rk = xa_tr_rw_expr(al_head(args), env, xa_trmp_want_clear(tps), ctx, st);
    const auto r = xa_tr_rw_case_cls(
      al_tail(args),
      xa_tr_case_tag_var(al_head(args)),
      env,
      tps,
      ctx,
      al_nth(int64_t{2}, rk),
      nullptr
    );
    return al_list(
      al_cons(hd, al_cons(al_nth(int64_t{0}, rk), al_nth(int64_t{0}, r))),
      nullptr,
      al_nth(int64_t{1}, r)
    );
  } else if (al_equal(hn, "match")) {
    const auto rk = xa_tr_rw_expr(al_head(args), env, xa_trmp_want_clear(tps), ctx, st);
    const auto r = xa_tr_rw_match_cls(al_tail(args), env, tps, ctx, al_nth(int64_t{2}, rk), nullptr);
    return al_list(
      al_cons(hd, al_cons(al_nth(int64_t{0}, rk), al_nth(int64_t{0}, r))),
      nullptr,
      al_nth(int64_t{1}, r)
    );
  } else if (al_equal(hn, "recv-match")) {
    const auto r = xa_tr_rw_match_cls(args, env, tps, ctx, st, nullptr);
    return al_list(al_cons(hd, al_nth(int64_t{0}, r)), nullptr, al_nth(int64_t{1}, r));
  } else if (al_truthy(xa_str_in(hn, "progn", "with-arena", "catch-return"))) {
    const auto r = xa_tr_rw_body(args, env, tps, ctx, st, nullptr);
    return al_list(
      al_cons(hd, al_nth(int64_t{0}, r)),
      al_nth(int64_t{1}, r),
      al_nth(int64_t{2}, r)
    );
  } else if (al_equal(hn, "__xa_uniq") && al_truthy(xa_trdyn_mspec(args))) {
    return xa_trdyn_rw_marker(hd, args, st);
  } else if (al_equal(hn, "__xa_uniq")) {
    return xa_tr_rw_uniq(hd, args, env, tps, ctx, st);
  } else if (al_equal(hn, "pack-dyn") && al_truthy(xa_trdyn_pack_form_p(al_cons(hd, args)))) {
    return xa_trdyn_rw_pack(args, env, tps, ctx, st);
  } else {
    return xa_tr_rw_call(hn, e, env, tps, ctx, st);
  }
}

/// Receiver type of an integer literal during trait dispatch, matching `xa-typ-int-lit-type` exactly: a 61-bit
/// fixnum is `i64`; a BigInt literal still inside the signed 64-bit window stays unknown, because the
/// `allowbig` codegen path legitimately takes one where an `i64` is declared; anything wider is the exact
/// `int`, so `(sq 1000000000000000000000000)` dispatches to `(impl (Dbl int) ...)` instead of failing to infer
/// a receiver at all.
[[nodiscard]] AlVal xa_tr_lit_ty(auto e) {
  if (al_truthy(xa_fixnum_fits(e))) {
    return al_sym("i64");
  } else if ((e >= int64_t{-9223372036854775807LL-1}) && (e <= int64_t{9223372036854775807LL})) {
    return nullptr;
  } else {
    return al_sym("int");
  }
}

/// Rewrites one expression, returning `(rewritten-form inferred-type state)`.
[[nodiscard]] AlVal xa_tr_rw_expr(auto e, auto env, auto tps, auto ctx, auto st) {
  if (al_is_null(e)) {
    return al_list(e, nullptr, st);
  } else if (al_is_str(e)) {
    return al_list(e, al_sym("str"), st);
  } else if (al_is_f64(e)) {
    return al_list(e, al_sym("f64"), st);
  } else if (al_is_int(e)) {
    return al_list(e, xa_tr_lit_ty(e), st);
  } else if (al_is_sym(e)) {
    const auto s = al_string_downcase(al_str(e));
    if (al_truthy(xa_sb_has_p(al_cat("m:", s), ctx)) && al_is_null(xa_tr_env_has_p(s, env))) {
      throw std::runtime_error(al_str(al_cat("Unbound variable: ", s)));
    } else {
      return al_list(
        e,
        al_if(al_equal(s, "t"), [&]() { return al_sym("bool"); }, [&]() { return xa_tr_env_ty(s, env); }),
        st
      );
    }
  } else if (al_is_null(al_is_pair(e))) {
    return al_list(e, nullptr, st);
  } else if (al_is_null(al_is_sym(al_head(e)))) {
    const auto r = xa_tr_rw_args(e, env, tps, ctx, st, nullptr, nullptr);
    return al_list(al_nth(int64_t{0}, r), nullptr, al_nth(int64_t{2}, r));
  } else {
    return xa_tr_rw_form(
      al_head(e),
      al_string_downcase(al_str(al_head(e))),
      al_tail(e),
      e,
      env,
      tps,
      ctx,
      st
    );
  }
}

/// Validates a `(a Trait ...)` constraint list and returns its trait names.
[[nodiscard]] AlVal xa_tr_cnames(auto xs, auto fname, auto nm, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs) && al_is_sym(al_head(xs)) && al_is_null(al_is_null(al_head(xs)))) {
    return xa_tr_cnames(al_tail(xs), fname, nm, al_cons(al_str(al_head(xs)), acc));
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid trait constraint on type parameter ", al_cat(nm, al_cat(" of ", fname)))));
  }
}

/// Collects the trait-constrained type parameters of one `def` header in declaration order.
[[nodiscard]] AlVal xa_tr_hdr_cparams(auto ps, auto fname, auto acc) {
  if (al_is_null(al_is_pair(ps)) || al_truthy(xa_trmp_kw_p(al_head(ps)))) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(ps))) {
    return xa_tr_hdr_cparams(
      al_tail(ps),
      fname,
      al_cons(al_cons(al_string_downcase(al_str(al_head(al_head(ps)))), xa_tr_cnames(al_tail(al_head(ps)), fname, al_str(al_head(al_head(ps))), nullptr)), acc)
    );
  } else {
    return xa_tr_hdr_cparams(al_tail(ps), fname, acc);
  }
}

/// Fails closed when a constraint names a trait the program never declared.
[[nodiscard]] AlVal xa_tr_chk_traits(auto traits, auto nm, auto fname, auto ctx) {
  if (al_is_null(traits)) {
    return true;
  } else if (al_truthy(xa_sb_has_p(al_cat("t:", al_string_downcase(al_head(traits))), ctx))) {
    return xa_tr_chk_traits(al_tail(traits), nm, fname, ctx);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: unknown trait ", al_cat(al_head(traits), al_cat(" in constraint on type parameter ", al_cat(nm, al_cat(" of ", fname)))))));
  }
}

/// Validates every constraint of one constrained generic header.
[[nodiscard]] AlVal xa_tr_chk_cparams(auto cps, auto fname, auto ctx) {
  if (al_is_null(cps)) {
    return true;
  } else {
    [[maybe_unused]] const auto _c = xa_tr_chk_traits(al_tail(al_head(cps)), al_head(al_head(cps)), fname, ctx);
    return xa_tr_chk_cparams(al_tail(cps), fname, ctx);
  }
}

/// Bounds of one constrained type parameter with the transitive supertraits of each declared bound appended, so
/// a `(a Ord)` parameter of a generic whose trait declares `:super (Eq a)` also carries `Eq`: its body may call
/// a supertrait method on `a` directly and pass `a` on to a generic constrained by the supertrait alone.
[[nodiscard]] AlVal xa_tr_close_bounds(auto traits, auto ctx) {
  return xa_tr_close_bounds_loop(traits, ctx, al_reverse(traits));
}

/// Appends the supertrait closure of each declared bound onto the reversed bound list.
[[nodiscard]] AlVal xa_tr_close_bounds_loop(auto todo, auto ctx, auto acc) {
  if (al_is_null(todo)) {
    return al_reverse(acc);
  } else {
    return xa_tr_close_bounds_loop(
      al_tail(todo),
      ctx,
      xa_tr_push_supers(xa_tr_all_supers(al_string_downcase(al_head(todo)), ctx), ctx, acc)
    );
  }
}

/// Pushes one supertrait closure onto a reversed bound list, skipping the traits it already names.
[[nodiscard]] AlVal xa_tr_push_supers(auto ss, auto ctx, auto acc) {
  if (al_is_null(ss)) {
    return acc;
  } else {
    return xa_tr_push_supers(
      al_tail(ss),
      ctx,
      al_if(al_truthy(xa_tr_eff_member_p(al_head(ss), xa_tr_low_list(acc, nullptr))), [&]() { return acc; }, [&]() { return al_cons(xa_tr_trait_disp(al_head(ss), ctx), acc); })
    );
  }
}

/// Closes the bounds of every constrained type parameter of one generic header under supertraits.
[[nodiscard]] AlVal xa_tr_cps_with_supers(auto cps, auto ctx, auto acc) {
  if (al_is_null(cps)) {
    return al_reverse(acc);
  } else {
    return xa_tr_cps_with_supers(
      al_tail(cps),
      ctx,
      al_cons(al_cons(al_head(al_head(cps)), xa_tr_close_bounds(al_tail(al_head(cps)), ctx)), acc)
    );
  }
}

/// Records one definition as either a constrained generic template or a plain callable signature. Slot 11 keeps
/// the header's effect parameters, which `xa-parse-fn-hdr` reports apart from the type parameters of slot 10 and
/// which every specialization must re-declare for its own `!e` capability spec to parse. A method template of a
/// parameterized impl is always recorded as a template, even when the impl constrains none of its type
/// parameters, so one worklist monomorphizes constrained and unconstrained blanket impls alike.
[[nodiscard]] AlVal xa_tr_add_sig(auto f, auto ctx) {
  const auto hdr = al_nth(int64_t{1}, f);
  const auto hi = xa_parse_fn_hdr(hdr, "Function error");
  const auto fname = al_nth(int64_t{0}, hi);
  const auto alltp = al_nth(int64_t{2}, hi);
  const auto eps = al_nth(int64_t{3}, hi);
  const auto tpset = xa_str_list_to_avl(alltp, nullptr);
  const auto cps0 = al_if(al_is_pair(hdr), [&]() { return xa_tr_hdr_cparams(al_tail(hdr), fname, nullptr); }, [&]() { return nullptr; });
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto ret = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _c = xa_tr_chk_cparams(cps0, fname, ctx);
  [[maybe_unused]] const auto _sh = xa_tref_chk_shorthand(cps0, fname, ctx);
  const auto gc = [&]() -> AlVal {
    if (al_truthy(xa_tr_bimpl_name_p(fname)) &&
      al_is_null(al_and(al_is_pair(hdr), [&]() -> AlVal { return xa_trmp_split_where(al_tail(hdr)); }))) {
      return al_list(cps0, nullptr, nullptr);
    } else {
      return xa_trmp_generic_cons(hdr, fname, alltp, cps0, al_nth(int64_t{2}, f), ret, ctx);
    }
  }();
  const auto cps1 = al_head(gc);
  if (al_is_null(cps1) && al_is_null(xa_tr_bimpl_name_p(fname))) {
    return xa_avl_put(
      al_cat("f:", fname),
      al_list(
        al_nth(int64_t{2}, f),
        al_if(al_truthy(xa_tr_ty_open_p(ret, tpset)), [&]() { return nullptr; }, [&]() { return ret; }),
        tpset,
        ret
      ),
      ctx
    );
  } else {
    return xa_avl_put(
      al_cat("g:", fname),
      al_list(
        al_head(f),
        hdr,
        al_nth(int64_t{2}, f),
        al_nth(int64_t{0}, sig),
        al_nth(int64_t{1}, sig),
        al_nth(int64_t{2}, sig),
        al_nth(int64_t{3}, sig),
        al_nth(int64_t{4}, sig),
        xa_tr_cps_with_supers(cps1, ctx, nullptr),
        tpset,
        alltp,
        eps,
        al_nth(int64_t{1}, gc),
        al_nth(int64_t{2}, gc),
        xa_tref_hdr_econs(hdr, eps, fname, ctx)
      ),
      ctx
    );
  }
}

/// Collects every definition signature of the expanded program before monomorphization runs, reading a definition
/// left wrapped by module flattening through its `__xa_mod_top` wrapper, and records macro and FFI import names
/// (`x:`) so no trait method can take one.
[[nodiscard]] AlVal xa_tr_collect_sigs(auto forms, auto ctx) {
  if (al_is_null(forms)) {
    return ctx;
  } else {
    const auto f0 = al_head(forms);
    const auto f = [&]() -> AlVal {
      if (al_is_pair(f0) &&
        al_equal(al_head(f0), al_sym("__xa_mod_top")) &&
        al_is_pair(al_tail(f0)) &&
        al_is_pair(al_tail(al_tail(f0)))) {
        return al_nth(int64_t{2}, f0);
      } else {
        return f0;
      }
    }();
    const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    if (al_truthy(xa_str_in(hn, "defun", "defun-local", "def", "def-")) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return xa_tr_collect_sigs(al_tail(forms), xa_tr_add_sig(f, ctx));
    } else if (al_truthy(xa_str_in(hn, "defmacro", "extern-c")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      (!(al_is_null(al_nth(int64_t{1}, f))))) {
      return xa_tr_collect_sigs(
        al_tail(forms),
        xa_avl_put(al_cat("x:", al_string_downcase(al_str(al_nth(int64_t{1}, f)))), true, ctx)
      );
    } else {
      return xa_tr_collect_sigs(al_tail(forms), ctx);
    }
  }
}

/// Lowercase names of the top-level `defmacro` forms of a program.
[[nodiscard]] AlVal xa_tr_macro_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(forms)))), "defmacro") &&
    al_is_sym(al_nth(int64_t{1}, al_head(forms))) &&
    (!(al_is_null(al_nth(int64_t{1}, al_head(forms)))))) {
    return xa_tr_macro_names(
      al_tail(forms),
      xa_avl_put(al_string_downcase(al_str(al_nth(int64_t{1}, al_head(forms)))), true, acc)
    );
  } else {
    return xa_tr_macro_names(al_tail(forms), acc);
  }
}

/// First `(method . trait)` of the top-level `trait` forms (and of the `__xa_trait_meta` records seeded from sibling
/// interfaces) whose method name is a user macro, or nil.
[[nodiscard]] AlVal xa_tr_macro_hit(auto forms, auto mset) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_is_pair(al_tail(al_head(forms)))) {
    const auto f = al_head(forms);
    const auto hn = al_string_downcase(al_str(al_head(f)));
    const auto hit = [&]() -> AlVal {
      if (al_equal(hn, "trait") &&
        al_is_pair(al_nth(int64_t{1}, f)) &&
        al_is_sym(al_head(al_nth(int64_t{1}, f)))) {
        return xa_tr_macro_hit_ms(
          al_tail(al_tail(f)),
          al_string_downcase(al_str(al_head(al_nth(int64_t{1}, f)))),
          mset,
          nullptr
        );
      } else if (al_truthy(xa_str_in(hn, "__xa_trait_meta", "__xa_trait_meta2")) &&
        al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) &&
        al_is_str(al_nth(int64_t{1}, f))) {
        return xa_tr_macro_hit_ms(
          xa_append_fast(al_nth(int64_t{4}, f), xa_nth_safe(int64_t{6}, f)),
          al_nth(int64_t{1}, f),
          mset,
          true
        );
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(hit)) {
      return xa_tr_macro_hit(al_tail(forms), mset);
    } else {
      return hit;
    }
  } else {
    return xa_tr_macro_hit(al_tail(forms), mset);
  }
}

/// First method of one trait's method list (source signatures, or metadata tuples when `meta`) named like a macro.
[[nodiscard]] AlVal xa_tr_macro_hit_ms(auto ms, auto tlow, auto mset, auto meta) {
  if (al_is_null(al_is_pair(ms))) {
    return nullptr;
  } else {
    const auto m = al_head(ms);
    const auto nm = [&]() -> AlVal {
      if (al_truthy(meta) && al_is_pair(m) && al_is_str(al_head(m))) {
        return al_string_downcase(al_head(m));
      } else if (al_is_null(meta) &&
        al_truthy(xa_trmp_assoc_entry_p(m)) &&
        al_is_pair(al_tail(m)) &&
        al_is_sym(al_nth(int64_t{1}, m))) {
        return al_string_downcase(al_str(al_nth(int64_t{1}, m)));
      } else if (al_is_null(meta) && al_is_pair(m) && al_is_sym(al_head(m)) && (!al_is_null(al_head(m)))) {
        return al_string_downcase(al_str(al_head(m)));
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(nm) && al_truthy(xa_sb_has_p(nm, mset))) {
      return al_cons(nm, tlow);
    } else {
      return xa_tr_macro_hit_ms(al_tail(ms), tlow, mset, meta);
    }
  }
}

/// Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is in `mset`.
[[nodiscard]] AlVal xa_tr_chk_macro_set(auto forms, auto ifm, auto mset) {
  if (al_is_null(mset)) {
    return true;
  } else {
    const auto hit = xa_tr_macro_hit(
      al_if(al_is_null(ifm), [&]() { return forms; }, [&]() { return xa_append_fast(forms, ifm); }),
      mset
    );
    if (al_is_null(hit)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(al_head(hit), al_cat(" of trait ", al_cat(al_tail(hit), al_cat(" collides with the definition of ", al_cat(al_head(hit), " in this unit"))))))));
    }
  }
}

/// Rejects a trait method named like a user macro before user macros are expanded and stripped: the macro would
/// silently rewrite every call of the method (and, through a seeded trait, a sibling unit's method) into its
/// expansion. Runs on the forms `xa-expand-user-macros-if` receives, with the sibling interface's metadata.
[[nodiscard]] AlVal xa_tr_chk_macro_collide(auto forms, auto ifm) {
  return xa_tr_chk_macro_set(forms, ifm, xa_tr_macro_names(forms, nullptr));
}

/// Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is bound by an
/// unqualified top-level `(import ...)` in `unqual` (`name -> (mod . "mod/name")`).
[[nodiscard]] AlVal xa_tr_chk_unqual_imports(auto forms, auto ifm, auto unqual) {
  if (al_is_null(unqual)) {
    return true;
  } else {
    const auto hit = xa_tr_macro_hit(
      al_if(al_is_null(ifm), [&]() { return forms; }, [&]() { return xa_append_fast(forms, ifm); }),
      unqual
    );
    if (al_is_null(hit)) {
      return true;
    } else {
      const auto uhit = xa_avl_get(al_head(hit), unqual);
      const auto qn = al_if(al_is_null(uhit), [&]() { return al_head(hit); }, [&]() { return al_tail(al_tail(uhit)); });
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(al_head(hit), al_cat(" of trait ", al_cat(al_tail(hit), al_cat(" collides with imported ", al_cat(qn, " in this unit"))))))));
    }
  }
}

/// Fails closed when a trait method takes the name of a definition, macro or FFI import of this unit (generated
/// struct and ADT helpers included), or a builtin, module-qualified or reserved name. A trait seeded from a
/// sibling unit's interface is checked as well: calls resolve by head name, so such a method would silently
/// capture every call of the existing function in this unit, a private `def-` helper or a builtin alike.
[[nodiscard]] AlVal xa_tr_chk_collisions(auto ks, auto ctx) {
  if (al_is_null(ks)) {
    return true;
  } else if ((al_len(al_head(ks)) > int64_t{2}) &&
    al_equal(al_sub(al_head(ks), int64_t{0}, int64_t{2}), "m:")) {
    const auto nm = al_sub(al_head(ks), int64_t{2}, al_len(al_head(ks)));
    const auto tlow = al_tail(xa_avl_get(al_head(ks), ctx));
    if (al_is_null(xa_tr_qual_name_ok_p(nm)) ||
      al_truthy(xa_tr_reserved_name_p(nm)) ||
      al_truthy(xa_tr_builtin_name_p(xa_tr_base_name(nm)))) {
      throw std::runtime_error(al_str(al_cat("Trait error: invalid method name ", al_cat(nm, al_cat(" in trait ", tlow)))));
    } else if (al_truthy(xa_sb_has_p(al_cat("f:", nm), ctx)) ||
      al_truthy(xa_sb_has_p(al_cat("g:", nm), ctx)) ||
      al_truthy(xa_sb_has_p(al_cat("x:", nm), ctx))) {
      throw std::runtime_error(al_str(al_cat("Trait error: method ", al_cat(nm, al_cat(" of trait ", al_cat(tlow, al_cat(" collides with the definition of ", al_cat(nm, " in this unit"))))))));
    } else {
      return xa_tr_chk_collisions(al_tail(ks), ctx);
    }
  } else {
    return xa_tr_chk_collisions(al_tail(ks), ctx);
  }
}

/// Splits a declared return spec into `(type . refinement-predicate)`: a two-element `(T pred)` whose predicate
/// mentions `result` or starts with a comparison or type predicate (the shapes `xa-split-ret-refinement-tp` reads as
/// refinements) yields its predicate; any other spec yields `(spec . nil)`.
[[nodiscard]] AlVal xa_tr_split_ret(auto rawret) {
  if (al_is_pair(rawret) &&
    al_truthy(xa_proper_list_p(rawret)) &&
    al_is_pair(al_tail(rawret)) &&
    al_is_null(al_tail(al_tail(rawret))) &&
    al_is_pair(al_nth(int64_t{1}, rawret)) &&
    al_is_sym(al_head(rawret)) &&
    (!al_is_null(al_head(rawret))) &&
    al_is_null(xa_str_in(
      al_string_downcase(al_str(al_head(rawret))),
      "values",
      "fn",
      "struct",
      "?",
      "tuple"
    )) &&
    (al_truthy(xa_ret_mentions_result_p(al_nth(int64_t{1}, rawret))) ||
      al_truthy(xa_ret_pred_head_p(al_nth(int64_t{1}, rawret))))) {
    return al_cons(al_head(rawret), al_nth(int64_t{1}, rawret));
  } else {
    return al_cons(rawret, nullptr);
  }
}

/// Rewrites the refinement predicate of every `(x T pred)` parameter under the parameter environment, so a trait
/// call inside an inline refinement resolves like one in the body.
[[nodiscard]] AlVal xa_tr_rw_prefs(auto ps, auto env, auto tps, auto ctx, auto st, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return al_list(al_reverse(acc), st);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_truthy(xa_proper_list_p(p)) &&
      al_is_pair(al_tail(p)) &&
      al_is_pair(al_tail(al_tail(p)))) {
      const auto r = xa_tr_rw_expr(al_nth(int64_t{2}, p), env, tps, ctx, st);
      return xa_tr_rw_prefs(
        al_tail(ps),
        env,
        tps,
        ctx,
        al_nth(int64_t{2}, r),
        al_cons(al_cons(al_head(p), al_cons(al_nth(int64_t{1}, p), al_cons(al_nth(int64_t{0}, r), al_tail(al_tail(al_tail(p)))))), acc)
      );
    } else {
      return xa_tr_rw_prefs(al_tail(ps), env, tps, ctx, st, al_cons(p, acc));
    }
  }
}

/// Rewrites the leading `requires` / `ensures` / `decreases` clauses of a definition body, an `ensures` clause seeing
/// `result` at the declared return type through `renv`; returns `(clauses remaining-body state)`.
[[nodiscard]] AlVal xa_tr_rw_ctrs(auto body, auto env, auto renv, auto tps, auto ctx, auto st, auto acc) {
  if (al_is_pair(body) &&
    al_is_pair(al_head(body)) &&
    al_is_sym(al_head(al_head(body))) &&
    (!al_is_null(al_head(al_head(body)))) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(al_head(body)))),
      "requires",
      "ensures",
      "decreases"
    ))) {
    const auto c = al_head(body);
    const auto r = xa_tr_rw_args(
      al_tail(c),
      al_if(al_equal(al_string_downcase(al_str(al_head(c))), "ensures"), [&]() { return renv; }, [&]() { return env; }),
      tps,
      ctx,
      st,
      nullptr,
      nullptr
    );
    return xa_tr_rw_ctrs(
      al_tail(body),
      env,
      renv,
      tps,
      ctx,
      al_nth(int64_t{2}, r),
      al_cons(al_cons(al_head(c), al_nth(int64_t{0}, r)), acc)
    );
  } else {
    return al_list(al_reverse(acc), body, st);
  }
}

/// Rewrites a definition's signature and body: parameter refinements, the return refinement `rpred` and the leading
/// contract clauses (both seeing `result` at the declared return type `rty`), then the body. Returns
/// `(params return-predicate body state)`.
[[nodiscard]] AlVal xa_tr_rw_sig_body(auto ps, auto body, auto env, auto rty, auto rpred, auto tps, auto ctx, auto st) {
  const auto pr = xa_tr_rw_prefs(ps, env, tps, ctx, st, nullptr);
  const auto renv = xa_avl_put("result", rty, env);
  const auto rr = al_if(al_is_null(rpred), [&]() { return al_list(nullptr, nullptr, al_nth(int64_t{1}, pr)); }, [&]() { return xa_tr_rw_expr(rpred, renv, tps, ctx, al_nth(int64_t{1}, pr)); });
  const auto cr = xa_tr_rw_ctrs(body, env, renv, tps, ctx, al_nth(int64_t{2}, rr), nullptr);
  const auto br = xa_tr_rw_body(
    al_nth(int64_t{1}, cr),
    env,
    xa_trmp_want_put(tps, xa_trat_fix_ty(rty, tps, ctx)),
    ctx,
    al_nth(int64_t{2}, cr),
    nullptr
  );
  return al_list(
    al_nth(int64_t{0}, pr),
    al_nth(int64_t{0}, rr),
    xa_append_fast(al_nth(int64_t{0}, cr), al_nth(int64_t{0}, br)),
    al_nth(int64_t{2}, br)
  );
}

/// Rewrites one ordinary definition under its parameter environment: inline refinements, contracts and body.
[[nodiscard]] AlVal xa_tr_rw_def(auto f, auto hi, auto ctx, auto st) {
  const auto ps = al_nth(int64_t{2}, f);
  const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
  const auto spl = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return xa_tr_split_ret(al_nth(int64_t{1}, sig)); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto r = xa_tr_rw_sig_body(
    ps,
    al_nth(int64_t{4}, sig),
    xa_tr_params_env(ps, nullptr),
    al_head(spl),
    al_tail(spl),
    xa_trmp_def_tps(
      al_nth(int64_t{0}, hi),
      xa_str_list_to_avl(al_nth(int64_t{2}, hi), nullptr),
      ctx
    ),
    ctx,
    st
  );
  const auto ret = al_if(al_is_null(al_tail(spl)), [&]() { return al_nth(int64_t{1}, sig); }, [&]() { return al_list(al_head(spl), al_nth(int64_t{1}, r)); });
  const auto tail = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(al_nth(int64_t{3}, sig), al_nth(int64_t{2}, r)); }, [&]() { return al_nth(int64_t{2}, r); });
  const auto full = al_if(al_truthy(al_nth(int64_t{0}, sig)), [&]() { return al_cons(al_sym("->"), al_cons(ret, tail)); }, [&]() { return tail; });
  return al_list(
    al_cons(al_head(f), al_cons(al_nth(int64_t{1}, f), al_cons(al_nth(int64_t{0}, r), full))),
    al_nth(int64_t{3}, r)
  );
}

/// Builds one monomorphized instance of a constrained generic, rewriting its body at the bound types. The
/// specialized header keeps the unconstrained type parameters and every effect parameter of the template, so a
/// `!e` capability spec carried over from the template still names a declared effect variable. The body is
/// walked with the concrete substitution in `tps`, so its local `let`, `lambda`, `bind` and `__xa_uniq`
/// annotations are instantiated as well as its header. An instance of a parameterized impl's method template
/// carries its own complete substitution, which binds every type parameter of the template and leaves none
/// abstract in the generated helper.
[[nodiscard]] AlVal xa_tr_make_spec(auto it, auto ctx, auto st) {
  const auto fnlow = al_nth(int64_t{0}, it);
  const auto g = al_tail(xa_avl_get(al_cat("g:", fnlow), ctx));
  const auto cps = al_nth(int64_t{8}, g);
  const auto benv = xa_nth_safe(int64_t{4}, it);
  const auto tyenv = xa_trmp_spec_env(
    al_if(al_is_null(benv), [&]() { return xa_tr_bind_cps(cps, al_nth(int64_t{2}, it), nullptr); }, [&]() { return xa_trdyn_unmark_env(al_nth(int64_t{10}, g), benv); }),
    ctx
  );
  const auto rest = al_if(al_is_null(benv), [&]() { return xa_tr_free_tps(al_nth(int64_t{10}, g), cps, nullptr); }, [&]() { return xa_trdyn_marked_vars(al_nth(int64_t{10}, g), benv, nullptr); });
  const auto effenv = xa_tref_spec_effenv(
    xa_nth_safe(int64_t{14}, g),
    xa_tref_bang_names(al_nth(int64_t{11}, g), nullptr),
    tyenv,
    fnlow,
    ctx
  );
  const auto gp = xa_tref_spec_parts(g, effenv);
  const auto hps = xa_append_fast(
    xa_tr_syms(rest, nullptr),
    xa_tr_eff_syms(xa_tref_undet(al_nth(int64_t{11}, g), effenv, nullptr), nullptr)
  );
  const auto nps = xa_tr_subst_params(al_nth(int64_t{0}, gp), tyenv, nullptr);
  const auto nhdr = al_if(al_is_null(hps), [&]() { return al_sym(al_nth(int64_t{1}, it)); }, [&]() { return al_cons(al_sym(al_nth(int64_t{1}, it)), hps); });
  const auto spl = al_if(al_truthy(al_nth(int64_t{3}, g)), [&]() { return xa_tr_split_ret(al_nth(int64_t{1}, gp)); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto rty = xa_trat_subst_sub(al_head(spl), tyenv);
  const auto r = xa_tr_rw_sig_body(
    nps,
    al_nth(int64_t{3}, gp),
    xa_tr_params_env(nps, nullptr),
    rty,
    al_tail(spl),
    xa_trmp_spec_tps(fnlow, g, tyenv, xa_str_list_to_avl(rest, nullptr), ctx),
    ctx,
    al_list(al_nth(int64_t{0}, st), al_nth(int64_t{1}, st), al_nth(int64_t{3}, it))
  );
  const auto ret = al_if(al_is_null(al_tail(spl)), [&]() { return rty; }, [&]() { return al_list(rty, al_nth(int64_t{1}, r)); });
  const auto tail = al_if((al_truthy(al_nth(int64_t{5}, g)) && al_is_null(xa_tref_pure_sym_p(al_nth(int64_t{2}, gp)))), [&]() { return al_cons(al_nth(int64_t{2}, gp), al_nth(int64_t{2}, r)); }, [&]() { return al_nth(int64_t{2}, r); });
  const auto full = al_if(al_truthy(al_nth(int64_t{3}, g)), [&]() { return al_cons(al_sym("->"), al_cons(ret, tail)); }, [&]() { return tail; });
  const auto st2 = al_nth(int64_t{3}, r);
  return al_cons(al_cons(al_nth(int64_t{0}, g), al_cons(nhdr, al_cons(al_nth(int64_t{0}, r), full))), al_list(al_nth(int64_t{0}, st2), al_nth(int64_t{1}, st2), al_nth(int64_t{2}, st)));
}

/// Lowercase trait bounds of one type parameter of a template, or `t` when the template leaves it unconstrained.
[[nodiscard]] AlVal xa_tr_bounds_of(auto nm, auto cps) {
  if (al_is_null(cps)) {
    return true;
  } else if (al_equal(nm, al_head(al_head(cps)))) {
    return xa_tr_low_list(al_tail(al_head(cps)), nullptr);
  } else {
    return xa_tr_bounds_of(nm, al_tail(cps));
  }
}

/// Lowercases every name of a list.
[[nodiscard]] AlVal xa_tr_low_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_tr_low_list(al_tail(xs), al_cons(al_string_downcase(al_head(xs)), acc));
  }
}

/// Maps every type parameter of a template to its bounds for the abstract-mode rewriter.
[[nodiscard]] AlVal xa_tr_abs_tps(auto alltp, auto cps, auto acc) {
  if (al_is_null(alltp)) {
    return acc;
  } else {
    return xa_tr_abs_tps(
      al_tail(alltp),
      cps,
      xa_avl_put(al_head(alltp), xa_tr_bounds_of(al_head(alltp), cps), acc)
    );
  }
}

/// Builds the abstract check copy `<fn>__xat__chk` of a constrained generic template: the template with its type
/// variables kept abstract (constraints dropped) and its body rewritten in abstract mode, where a trait call on a
/// type variable must be covered by that variable's bounds and becomes a typed stub, and a constrained generic
/// call checks its constraints and calls the callee's own check copy. Emitted as a private definition, the copy
/// is typechecked and capability-checked like any dead code, so a template is checked even when nothing calls
/// it, while the tree shaker drops the copy from the binary; nothing ever calls it.
[[nodiscard]] AlVal xa_tr_make_chk(auto fnlow, auto ctx, auto st) {
  const auto g = al_tail(xa_avl_get(al_cat("g:", fnlow), ctx));
  const auto alltp = al_nth(int64_t{10}, g);
  const auto ab = xa_trmp_chk_tps(
    fnlow,
    g,
    xa_avl_put(" ?abs", true, xa_tr_abs_tps(alltp, al_nth(int64_t{8}, g), nullptr)),
    ctx
  );
  const auto tps = al_head(ab);
  const auto hps = xa_append_fast(
    xa_tr_syms(alltp, nullptr),
    xa_append_fast(al_tail(ab), xa_tr_eff_syms(al_nth(int64_t{11}, g), nullptr))
  );
  const auto nhdr = al_cons(al_sym(xa_tr_chk_name(fnlow)), hps);
  const auto ps = xa_trmp_fix_params(al_nth(int64_t{2}, g), tps, ctx, nullptr);
  const auto ret0 = xa_trat_fix_ty(al_nth(int64_t{4}, g), tps, ctx);
  const auto spl = al_if(al_truthy(al_nth(int64_t{3}, g)), [&]() { return xa_tr_split_ret(ret0); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto r = xa_tr_rw_sig_body(
    ps,
    al_nth(int64_t{7}, g),
    xa_tr_params_env(ps, nullptr),
    al_head(spl),
    al_tail(spl),
    tps,
    ctx,
    st
  );
  const auto ret = al_if(al_is_null(al_tail(spl)), [&]() { return ret0; }, [&]() { return al_list(al_head(spl), al_nth(int64_t{1}, r)); });
  const auto tail = al_if(al_truthy(al_nth(int64_t{5}, g)), [&]() { return al_cons(al_nth(int64_t{6}, g), al_nth(int64_t{2}, r)); }, [&]() { return al_nth(int64_t{2}, r); });
  const auto full = al_if(al_truthy(al_nth(int64_t{3}, g)), [&]() { return al_cons(al_sym("->"), al_cons(ret, tail)); }, [&]() { return tail; });
  return al_list(
    al_cons(al_sym("defun-local"), al_cons(nhdr, al_cons(al_nth(int64_t{0}, r), full))),
    al_nth(int64_t{3}, r)
  );
}

/// Drains the specialization worklist, emitting each instance and queueing the ones it reaches.
[[nodiscard]] AlVal xa_tr_drain(auto st, auto ctx, auto acc) {
  if (al_is_null(al_nth(int64_t{1}, st))) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto it = al_head(al_nth(int64_t{1}, st));
    const auto r = xa_tr_make_spec(
      it,
      ctx,
      al_list(al_nth(int64_t{0}, st), al_tail(al_nth(int64_t{1}, st)), al_nth(int64_t{2}, st))
    );
    return xa_tr_drain(al_tail(r), ctx, al_cons(al_head(r), acc));
  }
}

/// Walks the top level, replacing each constrained generic template by its abstract check copy and rewriting
/// every other definition and expression; a form left wrapped by module flattening is rewritten inside its
/// `__xa_mod_top` wrapper the same way.
[[nodiscard]] AlVal xa_tr_rw_top(auto forms, auto ctx, auto st, auto acc) {
  if (al_is_null(forms)) {
    return al_list(al_reverse(acc), st);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_truthy(xa_str_in(hn, "defun", "defun-local", "def", "def-")) &&
        al_is_pair(al_tail(al_tail(f)))) {
        const auto hi = xa_parse_fn_hdr(al_nth(int64_t{1}, f), "Function error");
        const auto r = al_if(al_truthy(xa_sb_has_p(al_cat("g:", al_nth(int64_t{0}, hi)), ctx)), [&]() { return xa_tr_make_chk(al_nth(int64_t{0}, hi), ctx, st); }, [&]() { return xa_tr_rw_def(f, hi, ctx, st); });
        return xa_tr_rw_top(
          al_tail(forms),
          ctx,
          al_nth(int64_t{1}, r),
          al_cons(al_nth(int64_t{0}, r), acc)
        );
      } else if (al_truthy(xa_str_in(
        hn,
        "export",
        "extern-c",
        "export-c",
        "defmacro",
        "__xa_mod_priv_meta",
        "__xa_type_meta",
        "__xa_struct_meta",
        "__xa_data_meta"
      ))) {
        return xa_tr_rw_top(al_tail(forms), ctx, st, al_cons(f, acc));
      } else if (al_equal(hn, "__xa_mod_top") && al_is_pair(al_tail(al_tail(f)))) {
        const auto r = xa_tr_rw_top1(al_list(al_nth(int64_t{2}, f)), ctx, st);
        return xa_tr_rw_top(
          al_tail(forms),
          ctx,
          al_nth(int64_t{1}, r),
          al_cons(al_list(al_sym("__xa_mod_top"), al_nth(int64_t{1}, f), al_head(al_nth(int64_t{0}, r))), acc)
        );
      } else {
        const auto r = xa_tr_rw_expr(f, nullptr, nullptr, ctx, st);
        return xa_tr_rw_top(
          al_tail(forms),
          ctx,
          al_nth(int64_t{2}, r),
          al_cons(al_nth(int64_t{0}, r), acc)
        );
      }
    } else {
      return xa_tr_rw_top(al_tail(forms), ctx, st, al_cons(f, acc));
    }
  }
}

/// Indirection keeping `xa-tr-rw-top` free of non-tail direct self-recursion.
[[nodiscard]] AlVal xa_tr_rw_top1(auto forms, auto ctx, auto st) {
  return xa_tr_rw_top(forms, ctx, st, nullptr);
}

/// Start index of the last `__xat_` marker of a generated name: the split point between `<fn>` and its suffix.
[[nodiscard]] AlVal xa_tr_last_xat(auto s, auto i, auto best) {
  const auto j = al_string_find(s, "__xat_", i);
  if (j < int64_t{0}) {
    return best;
  } else {
    return xa_tr_last_xat(s, (j + int64_t{1}), j);
  }
}

/// Lowercase names of the module-qualified definitions the trait passes generated (the specializations and check
/// copy of a module's constrained generic): exactly the `__xat_` names containing `/`, since user code can bind
/// no `__xat_` name and an impl helper name never contains `/`.
[[nodiscard]] AlVal xa_tr_gen_qual_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xa_str_in(al_string_downcase(al_str(al_head(f))), "defun", "defun-local", "def", "def-"))) {
        return xa_tr_def_name(f);
      } else {
        return nullptr;
      }
    }();
    return xa_tr_gen_qual_names(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_truthy(nm) &&
          al_truthy(xa_tr_reserved_name_p(nm)) &&
          (al_string_find(nm, "/", int64_t{0}) >= int64_t{0})) {
          return al_cons(nm, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Grants one module authorization slot per generated module-qualified name.
[[nodiscard]] AlVal xa_tr_auth_counts(auto names, auto ac) {
  if (al_is_null(names)) {
    return ac;
  } else {
    return xa_tr_auth_counts(al_tail(names), xa_mod_ac_inc(al_cat("fn:", al_head(names)), ac));
  }
}

/// Gives each generated module-qualified name the privacy of its template: a specialization or check copy of a
/// module-private generic stays private to that module.
[[nodiscard]] AlVal xa_tr_auth_priv(auto names, auto pm) {
  if (al_is_null(names)) {
    return pm;
  } else {
    const auto nm = al_head(names);
    const auto tm = xa_avl_get(al_sub(nm, int64_t{0}, xa_tr_last_xat(nm, int64_t{0}, int64_t{0})), pm);
    return xa_tr_auth_priv(
      al_tail(names),
      al_if(al_is_null(tm), [&]() { return pm; }, [&]() { return xa_avl_put(nm, al_tail(tm), pm); })
    );
  }
}

/// Carries the owning module of every impl helper Pass A lowered into the module privacy map, under the
/// `__xat_own:<helper>` keys the enforcement pass reads. A key of that shape names no symbol a program can
/// reference, so it extends the map without changing what it says about any name.
[[nodiscard]] AlVal xa_tr_own_privs(auto owners, auto pm) {
  if (al_is_null(owners)) {
    return pm;
  } else {
    return xa_tr_own_privs(
      al_tail(owners),
      xa_avl_put(al_cat("__xat_own:", al_head(al_head(owners))), al_tail(al_head(owners)), pm)
    );
  }
}

/// Rewrites the first module privacy record with the generated names authorized and every module impl helper's
/// owning module recorded.
[[nodiscard]] AlVal xa_tr_auth_mod_loop(auto forms, auto names, auto owners, auto done, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_null(done) &&
      al_is_pair(f) &&
      al_equal(al_head(f), al_sym("__xa_mod_priv_meta")) &&
      al_is_pair(al_tail(f))) {
      return xa_tr_auth_mod_loop(
        al_tail(forms),
        names,
        owners,
        true,
        al_cons(al_list(
          al_sym("__xa_mod_priv_meta"),
          xa_tr_auth_priv(names, xa_tr_own_privs(owners, al_nth(int64_t{1}, f))),
          xa_tr_auth_counts(names, xa_nth_safe(int64_t{2}, f))
        ), acc)
      );
    } else {
      return xa_tr_auth_mod_loop(al_tail(forms), names, owners, done, al_cons(f, acc));
    }
  }
}

/// Module flattening authorizes every `mod/name` definition it emits, and the enforcement pass rejects any other
/// one as forged. A constrained generic declared inside a `(module ...)` is specialized under its qualified
/// name, so the generated names are authorized here, keeping each owned by its module for privacy; the impl
/// helpers of a module's `(impl ...)` keep that module's privacy through their recorded owner, and `extra`
/// carries the same record for the helpers a module's parameterized impl was monomorphized into.
[[nodiscard]] AlVal xa_tr_auth_mod(auto forms, auto ctx, auto extra) {
  const auto names = xa_tr_gen_qual_names(forms, nullptr);
  const auto owners = xa_append_fast(
    xa_tr_own_ks(xa_avl_keys_stk(al_list(ctx), nullptr), ctx, nullptr),
    extra
  );
  if (al_is_null(names) && al_is_null(owners)) {
    return forms;
  } else {
    return xa_tr_auth_mod_loop(forms, names, owners, nullptr, nullptr);
  }
}

/// The owning module of every specialization Pass B built from a module's parameterized impl, read back from
/// the `so:` keys of the worklist state. Such a helper is named only when its instance is queued, so its owner
/// is carried through the worklist rather than through the trait table.
[[nodiscard]] AlVal xa_tr_spec_owner_ks(auto ks, auto seen, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xa_tr_spec_owner_ks(
      al_tail(ks),
      seen,
      al_if(((al_len(k) > int64_t{3}) && al_equal(al_sub(k, int64_t{0}, int64_t{3}), "so:")), [&]() { return al_cons(al_cons(al_sub(k, int64_t{3}, al_len(k)), al_tail(xa_avl_get(k, seen))), acc); }, [&]() { return acc; })
    );
  }
}

/// Prepends `(nm . own)` to the impl-owner list, plus `((xa-tr-chk-name nm) . own)` for parameterized-impl
/// templates (`__xat_bimpl_*`) so their Pass B abstract check copies keep the impl or trait module's privacy.
[[nodiscard]] AlVal xa_tr_own_ks_cons(auto nm, auto own, auto acc) {
  const auto acc1 = al_cons(al_cons(nm, own), acc);
  if (al_truthy(xa_tr_bimpl_name_p(nm))) {
    return al_cons(al_cons(xa_tr_chk_name(nm), own), acc1);
  } else {
    return acc1;
  }
}

/// The impl helpers a module's impl lowered to, each paired with the module that wrote it, read back from the
/// `io:` keys of the trait table.
[[nodiscard]] AlVal xa_tr_own_ks(auto ks, auto ctx, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto k = al_head(ks);
    return xa_tr_own_ks(
      al_tail(ks),
      ctx,
      al_if(((al_len(k) > int64_t{3}) && al_equal(al_sub(k, int64_t{0}, int64_t{3}), "io:")), [&]() { return xa_tr_own_ks_cons(al_sub(k, int64_t{3}, al_len(k)), al_tail(xa_avl_get(k, ctx)), acc); }, [&]() { return acc; })
    );
  }
}

/// Pass B entry point: rejects trait methods that would capture an existing name, then direct dispatch, one
/// abstract check copy per template, and every reachable monomorphized instance, appended in order.
[[nodiscard]] AlVal xa_tr_pass_b(auto forms, auto ctx0) {
  return xa_tr_pass_b_x(forms, nullptr, ctx0);
}

/// Pass B over `forms` with Wave-T14 templates imported from sibling units (`extra`): their signatures join the
/// table, so calls in `forms` instantiate them, but they are neither rewritten nor given a check copy here (the
/// defining unit checked them), and only the instances reached from this unit's code are emitted.
[[nodiscard]] AlVal xa_tr_pass_b_x(auto forms00, auto extra, auto ctx0) {
  const auto forms = xa_trxu_strip_tdefs(forms00);
  const auto ctx = xa_tr_collect_sigs(
    al_if(al_is_null(extra), [&]() { return forms; }, [&]() { return xa_append_fast(forms, extra); }),
    xa_tr_collect_dmetas(forms, ctx0)
  );
  [[maybe_unused]] const auto _col = xa_tr_chk_collisions(xa_avl_keys_stk(al_list(ctx), nullptr), ctx);
  [[maybe_unused]] const auto _atc = xa_trat_chk_def_collisions(xa_avl_keys_stk(al_list(ctx), nullptr), ctx);
  const auto r = xa_tr_rw_top(forms, ctx, al_list(nullptr, nullptr, int64_t{0}), nullptr);
  const auto d = xa_tr_drain(al_nth(int64_t{1}, r), ctx, nullptr);
  const auto seen = al_nth(int64_t{0}, al_tail(d));
  const auto out = xa_append_fast(
    al_nth(int64_t{0}, r),
    xa_append_fast(al_head(d), xa_trdyn_thunk_forms(seen))
  );
  return xa_tr_auth_mod(
    al_if(al_is_null(extra), [&]() { return out; }, [&]() { return xa_append_fast(out, xa_tgx_chk_stubs(out, extra, ctx)); }),
    ctx,
    xa_tr_spec_owner_ks(xa_avl_keys_stk(al_list(seen), nullptr), seen, nullptr)
  );
}

/// Seeds the macro table with a sibling module's `__xa_struct_meta` declaration for separate `.xao` compilation.
[[nodiscard]] AlVal xa_mac_seed_struct_meta(auto f, auto stbl) {
  const auto nstr = al_nth(int64_t{1}, f);
  const auto nf = al_nth(int64_t{2}, f);
  const auto ftypes = al_if(al_is_pair(al_tail(al_tail(al_tail(f)))), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; });
  const auto ntparams = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
  const auto tparams = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
  const auto isf64raw = al_and(
    al_equal(ntparams, int64_t{0}),
    [&]() -> AlVal {
      return xa_typ_all_f64_fields_p(ftypes);
    }
  );
  const auto isi64raw = [&]() -> AlVal {
    if (al_truthy(isf64raw)) {
      return nullptr;
    } else {
      return al_and(
        al_equal(ntparams, int64_t{0}),
        [&]() -> AlVal {
          return xa_typ_all_i64_fields_p(ftypes);
        }
      );
    }
  }();
  const auto rk = [&]() -> AlVal {
    if (al_truthy(isf64raw)) {
      return al_sym("f64");
    } else if (al_truthy(isi64raw)) {
      return al_sym("i64");
    } else {
      return nullptr;
    }
  }();
  const auto st1 = xa_avl_put(al_cat("__typ_decl:", nstr), al_list(nullptr, ntparams, tparams), stbl);
  const auto st2 = al_if(al_is_null(rk), [&]() { return st1; }, [&]() { return xa_avl_put(al_cat("__struct_raw:", nstr), rk, st1); });
  return xa_avl_put(nstr, al_cons(al_sym(al_cat("__struct_", nstr)), nf), st2);
}

/// Seeds the macro table with a sibling module's `__xa_data_meta` ADT tags and variants for separate `.xao` compilation,
/// failing closed when a different type already owns the same tag base (two units must never share a discriminant range).
[[nodiscard]] AlVal xa_mac_seed_data_meta(auto f, auto stbl) {
  const auto tname = al_nth(int64_t{1}, f);
  const auto base = al_nth(int64_t{2}, f);
  const auto owner = xa_avl_get(al_cat("__data_base:", al_str(base)), stbl);
  [[maybe_unused]] const auto _bchk = [&]() -> AlVal {
    if (al_is_null(owner) || al_equal(al_tail(owner), tname)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Data error: ADT tag base ", al_cat(al_str(base), al_cat(" is shared by ", al_cat(al_tail(owner), al_cat(" and ", tname)))))));
    }
  }();
  const auto vmeta = al_nth(int64_t{3}, f);
  const auto ntparams = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
  const auto tparams = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; });
  const auto rawvars = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _x_th_1 = stbl;
  [[maybe_unused]] const auto _x_th_2 = xa_avl_put(al_cat("__data_base:", al_str(base)), tname, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_avl_put(
    al_cat("__data_type:", tname),
    al_list(tname, base, vmeta, ntparams, tparams, rawvars),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_avl_put(al_cat("__typ_decl:", tname), al_list(true, ntparams, tparams), _x_th_3);
  return xa_mac_data_put_vars(vmeta, tname, base, vmeta, _x_th_4);
}

/// Extracts the generic type-parameter list from either `__xa_struct_meta` or `__xa_data_meta`.
[[nodiscard]] AlVal xa_mac_meta_tparams(auto f) {
  if (al_equal(al_head(f), al_sym("__xa_struct_meta"))) {
    if (al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))))) {
      return al_nth(int64_t{6}, f);
    } else {
      return nullptr;
    }
  } else if (al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))) {
    return al_nth(int64_t{5}, f);
  } else {
    return nullptr;
  }
}

/// Checks whether a qualified name `mod/base` belongs to a sibling module in `seed-mods` that does NOT export `base`.
[[nodiscard]] AlVal xa_mac_seed_is_priv_p(auto nm, auto seed_mods) {
  if (al_is_null(seed_mods)) {
    return nullptr;
  } else {
    const auto sl = xa_mod_last_slash(nm, int64_t{0}, int64_t{-1});
    if (sl <= int64_t{0}) {
      return nullptr;
    } else {
      const auto mhit = xa_avl_get(al_sub(nm, int64_t{0}, sl), seed_mods);
      if (al_is_null(mhit)) {
        return nullptr;
      } else {
        return al_is_null(xa_sb_has_p(
          al_sub(nm, (sl + int64_t{1}), al_len(nm)),
          al_nth(int64_t{0}, al_tail(mhit))
        ));
      }
    }
  }
}

/// Filters a sibling `__xa_data_meta` variant list to exclude module-private variants before registering `__data_var:` pattern heads.
[[nodiscard]] AlVal xa_mac_seed_pub_vmeta(auto vmeta, auto seed_mods, auto acc) {
  if (al_is_null(vmeta)) {
    return al_reverse(acc);
  } else {
    const auto ent = al_head(vmeta);
    const auto vname = al_string_downcase(al_head(ent));
    return xa_mac_seed_pub_vmeta(
      al_tail(vmeta),
      seed_mods,
      al_if(al_truthy(xa_mac_seed_is_priv_p(vname, seed_mods)), [&]() { return acc; }, [&]() { return al_cons(ent, acc); })
    );
  }
}

/// Registers a sibling `__xa_data_meta` into `stbl` while omitting module-private variants from pattern matching,
/// failing closed when a different type already owns the same tag base.
[[nodiscard]] AlVal xa_mac_seed_data_meta_vis(auto f, auto seed_mods, auto stbl) {
  const auto tname = al_string_downcase(al_nth(int64_t{1}, f));
  const auto base = al_nth(int64_t{2}, f);
  const auto owner = xa_avl_get(al_cat("__data_base:", al_str(base)), stbl);
  [[maybe_unused]] const auto _bchk = [&]() -> AlVal {
    if (al_is_null(owner) || al_equal(al_tail(owner), tname)) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("Data error: ADT tag base ", al_cat(al_str(base), al_cat(" is shared by ", al_cat(al_tail(owner), al_cat(" and ", tname)))))));
    }
  }();
  const auto vmeta = al_nth(int64_t{3}, f);
  const auto ntparams = al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; });
  const auto tparams = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(f)))))), [&]() { return al_nth(int64_t{5}, f); }, [&]() { return nullptr; });
  const auto rawvars = al_if(al_is_pair(al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(f))))))), [&]() { return al_nth(int64_t{6}, f); }, [&]() { return nullptr; });
  const auto pub_vmeta = al_if(al_is_null(seed_mods), [&]() { return vmeta; }, [&]() { return xa_mac_seed_pub_vmeta(vmeta, seed_mods, nullptr); });
  const auto s0 = xa_avl_put(
    al_cat("__data_base:", al_str(base)),
    tname,
    xa_avl_put(
      al_cat("__data_type:", tname),
      al_list(tname, base, vmeta, ntparams, tparams, rawvars),
      xa_avl_put(al_cat("__typ_decl:", tname), al_list(true, ntparams, tparams), stbl)
    )
  );
  return xa_mac_data_put_vars(pub_vmeta, tname, base, vmeta, s0);
}

/// Tail-recursive worker for `xa-mac-seed-metas` respecting sibling module export privacy from `seed-mods`.
[[nodiscard]] AlVal xa_mac_seed_metas_loop(auto ms, auto seed_mods, auto stbl, auto alltp) {
  if (al_is_null(ms)) {
    return xa_avl_put("__all_tparams", alltp, stbl);
  } else {
    const auto f = al_head(ms);
    if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_struct_meta"))) {
      const auto nm = al_string_downcase(al_nth(int64_t{1}, f));
      const auto s1 = [&]() -> AlVal {
        if (al_truthy(xa_mac_seed_is_priv_p(nm, seed_mods))) {
          return xa_avl_put(
            al_cat("__typ_decl:", nm),
            al_list(
              true,
              al_if((al_is_pair(al_tail(al_tail(al_tail(al_tail(f))))) && al_is_int(al_nth(int64_t{4}, f))), [&]() { return al_nth(int64_t{4}, f); }, [&]() { return int64_t{0}; }),
              xa_mac_meta_tparams(f)
            ),
            stbl
          );
        } else {
          return xa_mac_seed_struct_meta(f, stbl);
        }
      }();
      return xa_mac_seed_metas_loop(
        al_tail(ms),
        seed_mods,
        s1,
        xa_str_list_to_avl(xa_mac_meta_tparams(f), alltp)
      );
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_data_meta"))) {
      return xa_mac_seed_metas_loop(
        al_tail(ms),
        seed_mods,
        xa_mac_seed_data_meta_vis(f, seed_mods, stbl),
        xa_str_list_to_avl(xa_mac_meta_tparams(f), alltp)
      );
    } else if (al_is_pair(f) && al_equal(al_head(f), al_sym("__xa_data_base"))) {
      return xa_mac_seed_metas_loop(
        al_tail(ms),
        seed_mods,
        xa_avl_put(
          al_cat("__data_base_pin:", al_string_downcase(al_nth(int64_t{1}, f))),
          al_nth(int64_t{2}, f),
          stbl
        ),
        alltp
      );
    } else if (al_truthy(xa_nt_meta_form_p(f))) {
      return xa_mac_seed_metas_loop(
        al_tail(ms),
        seed_mods,
        xa_avl_put(
          al_cat("__typ_decl:", al_nth(int64_t{1}, f)),
          al_list(nullptr, al_nth(int64_t{2}, f), al_nth(int64_t{3}, f)),
          stbl
        ),
        xa_str_list_to_avl(xa_nt_plain_tps(al_nth(int64_t{3}, f), nullptr), alltp)
      );
    } else {
      return xa_mac_seed_metas_loop(al_tail(ms), seed_mods, stbl, alltp);
    }
  }
}

/// Populates an initial macro table and `__all_tparams` set from cross-module interface metadata forms. A linker
/// `(__xa_data_base "name" base)` pin records the whole-program tag base the unit's own `data name` must take.
[[nodiscard]] AlVal xa_mac_seed_metas(auto ms, auto stbl, auto alltp) {
  return xa_nt_collect_bases(
    ms,
    xa_mac_seed_metas_loop(ms, xa_mod_ifm_mods(ms, nullptr), stbl, alltp)
  );
}

/// Runs macro expansion seeded with sibling-module `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` interfaces for
/// incremental `.xao` builds.
[[nodiscard]] AlVal xa_expand_macros_seeded(auto forms0, auto ifm) {
  return al_head(xa_expand_macros_seeded_x(forms0, ifm, nullptr, nullptr, nullptr, nullptr));
}

/// Seeded expansion returning `(forms . linked)`. With `plan-p` it also plans the unit's Wave-T14 templates
/// (`xa-tgx-plan`) and returns the private functions they call, which the unit must compile as linkable symbols;
/// the sibling templates `tgen` (`__xa_tgen_meta` records, never part of `ifm`) join Pass B (`xa-tgx-inject`), and the
/// `xif-sig` items of `sigs` give Pass B the result types of sibling functions (`xa-trxu-seed-sigs`).
[[nodiscard]] AlVal xa_expand_macros_seeded_x(auto forms0, auto ifm, auto tgen, auto privmap, auto plan_p, auto sigs) {
  if (al_is_null(ifm) && al_is_null(tgen)) {
    return xa_tgx_expand_plain(forms0, privmap, plan_p);
  } else if (al_is_null(xa_mac_top_needs_p(forms0)) &&
    al_is_null(xa_ta_has_alias_p(forms0, ifm)) &&
    al_is_null(xa_tr_needs_p(forms0)) &&
    al_is_null(xa_tr_ifm_needs_p(ifm)) &&
    al_is_null(tgen)) {
    return al_cons(xa_nt_rw_forms(forms0, xa_mac_seed_metas(ifm, nullptr, nullptr)), nullptr);
  } else {
    const auto pre = xa_expand_seeded_pre_b(forms0, ifm, (!al_is_null(tgen)));
    const auto res0 = al_head(pre);
    const auto pa = al_tail(pre);
    const auto lk = al_if((al_truthy(plan_p) && al_truthy(pa)), [&]() { return al_tail(xa_tgx_plan(res0, privmap, al_tail(pa))); }, [&]() { return nullptr; });
    const auto imp = al_if(al_is_null(pa), [&]() { return nullptr; }, [&]() { return xa_tgx_inject(res0, ifm, tgen); });
    return al_cons(xa_mod_enforce_privs_opts(
      [&]() -> AlVal {
        if (al_is_null(pa)) {
          return res0;
        } else {
          return xa_tr_pass_b_x(
            res0,
            imp,
            xa_trxu_seed_sigs(sigs, ifm, xa_trxu_seed_b(tgen, al_tail(pa)))
          );
        }
      }(),
      nullptr
    ), lk);
  }
}

/// Seeded expansion up to (not including) trait Pass B: `(res0 . pa)`, with `pa` the Pass A result or nil;
/// `force` runs the trait passes even for a unit whose own forms and interface metas need none.
[[nodiscard]] AlVal xa_expand_seeded_pre_b(auto forms0, auto ifm, auto force) {
  [[maybe_unused]] const auto _pre = xa_mod_chk_privs_pre(forms0);
  const auto need = al_or(
    force,
    [&]() -> AlVal {
      return al_or(xa_tr_needs_p(forms0), [&]() -> AlVal { return xa_tr_ifm_needs_p(ifm); });
    }
  );
  const auto pa = al_if(al_truthy(need), [&]() { return xa_tr_pass_a(forms0, xa_trat_refined_seed_into(forms0, xa_tr_seed_ctx(ifm, nullptr))); }, [&]() { return nullptr; });
  const auto forms = xa_trdyn_post_alias(
    xa_expand_type_aliases_if(
      al_if(al_truthy(need), [&]() { return al_head(pa); }, [&]() { return forms0; }),
      ifm
    ),
    al_if(al_truthy(need), [&]() { return al_tail(pa); }, [&]() { return nullptr; })
  );
  const auto seed = xa_mac_seed_metas(ifm, nullptr, nullptr);
  const auto alltp = [&]() -> AlVal {
    const auto h = xa_avl_get("__all_tparams", seed);
    if (al_is_null(h)) {
      return nullptr;
    } else {
      return al_tail(h);
    }
  }();
  const auto st1 = xa_mac_collect_hdrs(forms, seed, alltp);
  const auto stbl = xa_trat_mac_assoc_map(pa, xa_nt_collect_bodies(forms, xa_nt_collect_bases(forms, st1)));
  return al_cons(xa_mac_expand_top_loop(
    xa_nt_rw_forms(forms, stbl),
    stbl,
    al_cons(int64_t{1}, xa_mac_used_names(forms, nullptr)),
    nullptr
  ), pa);
}

/// Reserved stdlib names: a program may define xa-std-* only when it carries the
/// complete genuine stdlib itself (the compiler compiling its own sources).
/// Predicate testing whether a symbol name starts with the reserved `xa-std-` embedded-stdlib prefix.
[[nodiscard]] AlVal xa_prep_std_name_p(auto s) {
  const auto low = al_string_downcase(s);
  return ((al_len(low) >= int64_t{7}) && al_equal(al_sub(low, int64_t{0}, int64_t{7}), "xa-std-"));
}

/// Private embedded-stdlib entry points that library code (`lib/result.aln`) calls directly so a user override of the
/// public name (`pvec-len`, `pvec-ref`, `try-parse-lisp`) cannot hijack it; any reference embeds the stdlib.
[[nodiscard]] AlVal xa_std_twin_name_p(auto nm) {
  return (al_equal(nm, "xa-pvec-ok-p") ||
    al_equal(nm, "xa-pvec-len") ||
    al_equal(nm, "xa-pvec-ref") ||
    al_equal(nm, "xa-std-parse-lisp-try"));
}

/// Collects (as an AVL set) the lowercase names the embedded stdlib defines that are neither public API (users may
/// override `pvec-len`, `get-or`, ...) nor `xa-std-*` (guarded by the complete-stdlib rule): every private `xa-pvec-*`.
[[nodiscard]] AlVal xa_prep_std_private_names(auto std_, auto acc) {
  if (al_is_null(std_)) {
    return acc;
  } else {
    const auto f = al_head(std_);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      al_truthy(xa_prep_def_head_p(al_string_downcase(al_str(al_head(f)))))) {
      const auto nm = al_string_downcase(al_str(al_nth(int64_t{1}, f)));
      return xa_prep_std_private_names(
        al_tail(std_),
        al_if((al_truthy(xa_pub_std_name_p(nm)) || al_truthy(xa_prep_std_name_p(nm))), [&]() { return acc; }, [&]() { return xa_avl_put(nm, true, acc); })
      );
    } else {
      return xa_prep_std_private_names(al_tail(std_), acc);
    }
  }
}

/// Returns the first user top-level definition whose name is a private embedded-stdlib helper (which would replace
/// it for every stdlib caller, e.g. `xa-pvec-empty-node` hijacking `pvec-empty`), or nil.
[[nodiscard]] AlVal xa_prep_first_private_def(auto forms, auto priv) {
  if (al_is_null(forms)) {
    return nullptr;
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
    const auto nm = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    if ((!al_is_null(nm)) &&
      al_truthy(xa_prep_def_head_p(al_string_downcase(al_str(al_head(f))))) &&
      (!(al_is_null(xa_sb_has_p(al_string_downcase(al_str(nm)), priv))))) {
      return al_str(nm);
    } else {
      return xa_prep_first_private_def(al_tail(forms), priv);
    }
  }
}

/// Recognizes top-level value/function definition heads (`defun`, `defun-local`, `def`, `def-`, `defvar`).
[[nodiscard]] AlVal xa_prep_def_head_p(auto hn) {
  return (al_equal(hn, "defun") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defvar"));
}

/// Collects all `xa-std-*` definitions written by user code into an AVL set for complete-stdlib verification.
[[nodiscard]] AlVal xa_prep_user_std_defs(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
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
      if (al_truthy(xa_prep_def_head_p(al_string_downcase(al_str(al_head(f))))) &&
        al_is_pair(al_tail(f)) &&
        (!(al_is_null(xa_def_hdr_name(al_nth(int64_t{1}, f))))) &&
        al_truthy(xa_prep_std_name_p(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f)))))) {
        return xa_prep_user_std_defs(
          al_tail(forms),
          xa_avl_put(
            al_string_downcase(al_str(xa_def_hdr_name(al_nth(int64_t{1}, f)))),
            true,
            acc
          )
        );
      } else {
        return xa_prep_user_std_defs(al_tail(forms), acc);
      }
    } else {
      return xa_prep_user_std_defs(al_tail(forms), acc);
    }
  }
}

/// Returns the first embedded-stdlib `xa-std-*` function missing from user code, or nil if the full stdlib is present.
[[nodiscard]] AlVal xa_prep_std_missing(auto std_, auto defs) {
  if (al_is_null(std_)) {
    return nullptr;
  } else {
    const auto f = al_head(std_);
    if (al_is_pair(f) &&
      al_is_sym(al_nth(int64_t{1}, f)) &&
      al_truthy(xa_prep_std_name_p(al_str(al_nth(int64_t{1}, f))))) {
      if (al_is_null(xa_sb_has_p(al_string_downcase(al_str(al_nth(int64_t{1}, f))), defs))) {
        return al_str(al_nth(int64_t{1}, f));
      } else {
        return xa_prep_std_missing(al_tail(std_), defs);
      }
    } else {
      return xa_prep_std_missing(al_tail(std_), defs);
    }
  }
}

/// Finds the first user-defined `xa-std-*` symbol name to report in reserved-name diagnostics.
[[nodiscard]] AlVal xa_prep_first_std_def(auto forms) {
  if (al_is_null(forms)) {
    return "xa-std-";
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
    const auto nm = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    if ((!al_is_null(nm)) &&
      al_truthy(xa_prep_def_head_p(al_string_downcase(al_str(al_head(f))))) &&
      al_truthy(xa_prep_std_name_p(al_str(nm)))) {
      return al_str(nm);
    } else {
      return xa_prep_first_std_def(al_tail(forms));
    }
  }
}

/// User programs may redefine builtin names (reverse, get, str, ...), including via generic headers
/// `(def (name tv...) ...)`. The embedded stdlib is compiled in the same namespace, so its calls to such
/// builtins are respelled __xa_b_<name> (always the real builtin) before it is parsed.
/// Collects builtin names redefined by user code so embedded-stdlib calls to them can be respelled `__xa_b_<name>`.
[[nodiscard]] AlVal xa_prep_shadow_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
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
    const auto nm = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_is_pair(al_tail(f))), [&]() { return xa_def_hdr_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    if ((!al_is_null(nm)) &&
      al_truthy(xa_prep_def_head_p(al_string_downcase(al_str(al_head(f))))) &&
      al_is_null(al_is_null(xa_builtin_info(al_string_downcase(al_str(nm)))))) {
      return xa_prep_shadow_names(al_tail(forms), al_cons(al_string_downcase(al_str(nm)), acc));
    } else {
      return xa_prep_shadow_names(al_tail(forms), acc);
    }
  }
}

/// Tests whether the byte following a candidate builtin name in stdlib source text is a Lisp token delimiter.
[[nodiscard]] AlVal xa_prep_delim_p(auto txt, auto e) {
  if (e >= al_len(txt)) {
    return true;
  } else {
    const auto c = al_at(txt, e);
    return (al_equal(c, int64_t{32}) ||
      al_equal(c, int64_t{10}) ||
      al_equal(c, int64_t{41}) ||
      al_equal(c, int64_t{9}));
  }
}

/// Rewrites all call-position occurrences of `(<builtin>` in embedded-stdlib source text to `(__xa_b_<builtin>`.
[[nodiscard]] AlVal xa_prep_rename_loop(auto txt, auto pat, auto pos, auto acc) {
  const auto p = al_string_find(txt, pat, pos);
  if (p < int64_t{0}) {
    return xa_join_rev(al_cons(al_sub(txt, pos, al_len(txt)), acc));
  } else {
    const auto e = (p + al_len(pat));
    if (al_truthy(xa_prep_delim_p(txt, e))) {
      return xa_prep_rename_loop(
        txt,
        pat,
        e,
        al_cons(al_cat("(__xa_b_", al_sub(pat, int64_t{1}, al_len(pat))), al_cons(al_sub(txt, pos, p), acc))
      );
    } else {
      return xa_prep_rename_loop(txt, pat, e, al_cons(al_sub(txt, pos, e), acc));
    }
  }
}

/// Applies `__xa_b_` call-site renaming across embedded-stdlib source text for every user-shadowed builtin.
[[nodiscard]] AlVal xa_prep_rename_all(auto txt, auto names) {
  if (al_is_null(names)) {
    return txt;
  } else {
    return xa_prep_rename_all(
      xa_prep_rename_loop(txt, al_cat("(", al_head(names)), int64_t{0}, nullptr),
      al_tail(names)
    );
  }
}

/// Embedded-stdlib call sites (and value refs like (apply vec ...)) that a user definition would otherwise
/// hijack are spelled __xa_b_<builtin>; they always resolve to the real builtin, never a user def.
[[nodiscard]] AlVal xa_bi_alias_p(auto hname) {
  return ((al_len(hname) > int64_t{7}) &&
    (al_at_c<0>(hname) == int64_t{95}) &&
    (al_at_c<1>(hname) == int64_t{95}) &&
    al_equal(al_sub(hname, int64_t{0}, int64_t{7}), "__xa_b_"));
}

/// Strips the internal `__xa_b_` builtin-alias prefix when present to recover the canonical builtin name.
[[nodiscard]] AlVal xa_bi_name(auto hname) {
  if (al_truthy(xa_bi_alias_p(hname))) {
    return al_sub(hname, int64_t{7}, al_len(hname));
  } else {
    return hname;
  }
}

/// True when `nm` is bound by a top-level `(extern-c ...)` of this module (` ?extern_c:<name>` in the struct table
/// `st`). Lowering resolves such a name before any builtin of the same name (xa-air-l-plan-call-opts), as a call and
/// as a value, so every effect, capability and purity check must read it as a foreign function (`!ffi`), never as the
/// builtin it shadows. A `__xa_b_` alias is never an `extern-c` name, so it keeps the builtin, exactly as in lowering.
[[nodiscard]] AlVal xa_extern_c_p(auto nm, auto st) {
  return al_and(
    (!al_is_null(st)),
    [&]() -> AlVal {
      return al_and(
        xa_sb_has_p(" ?has_extern_c", st),
        [&]() -> AlVal {
          return xa_sb_has_p(al_cat(" ?extern_c:", nm), st);
        }
      );
    }
  );
}

/// Literal substring replacement loop used to rewrite `(apply vec ` to `(apply __xa_b_vec ` in embedded stdlib text.
[[nodiscard]] AlVal xa_prep_rename_sub_loop(auto txt, auto pat, auto rep, auto pos, auto acc) {
  const auto p = al_string_find(txt, pat, pos);
  if (p < int64_t{0}) {
    return xa_join_rev(al_cons(al_sub(txt, pos, al_len(txt)), acc));
  } else {
    const auto e = (p + al_len(pat));
    return xa_prep_rename_sub_loop(
      txt,
      pat,
      rep,
      e,
      al_cons(rep, al_cons(al_sub(txt, pos, p), acc))
    );
  }
}

/// Returns parsed embedded-stdlib forms, reparsing with `__xa_b_` aliases only when user code shadows a builtin.
[[nodiscard]] AlVal xa_prep_std_forms(auto expanded) {
  return xa_prep_std_forms_sn(xa_prep_shadow_names(expanded, nullptr));
}

/// Embedded-stdlib forms (xa-prep-std-forms) for the builtin names `names` user code shadows (xa-prep-shadow-names).
[[nodiscard]] AlVal xa_prep_std_forms_sn(auto names) {
  const auto std0 = [&]() -> AlVal {
    if (al_is_null(names)) {
      return xa_std_embedded_forms();
    } else {
      const auto txt0 = xa_std_embedded_text();
      const auto txt1 = al_if(al_truthy(xa_str_in_list_p("vec", names)), [&]() { return xa_prep_rename_sub_loop(txt0, "(apply vec ", "(apply __xa_b_vec ", int64_t{0}, nullptr); }, [&]() { return txt0; });
      return xa_std_parse_lisp(xa_prep_rename_all(txt1, names));
    }
  }();
  return al_cons(al_list(al_sym("__xa_std_begin")), xa_append_fast(std0, al_list(al_list(al_sym("__xa_std_end")))));
}

/// Cheap pre-filter for `xa-prep-check-reserved-std`: does any expanded top-level def name start with `xa-`?
[[nodiscard]] AlVal xa_prep_has_xa_def_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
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
    const auto nm = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xa_prep_def_head_p(al_string_downcase(al_str(al_head(f)))))) {
        return xa_def_hdr_name(al_nth(int64_t{1}, f));
      } else {
        return nullptr;
      }
    }();
    const auto ns = al_if(al_is_null(nm), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(nm)); });
    if ((al_len(ns) >= int64_t{3}) &&
      al_equal(al_sub(ns, int64_t{0}, int64_t{3}), "xa-") &&
      (!(al_equal(ns, "xa-cli-main")))) {
      return true;
    } else {
      return xa_prep_has_xa_def_p(al_tail(forms));
    }
  }
}

/// Enforces the same private-stdlib and partial-`xa-std-*` reservation as `xa-prep-embed-std` even when
/// `embed` is nil (e.g. `air-m4b` / JIT fast paths that skip stdlib prepending).
[[nodiscard]] AlVal xa_prep_check_reserved_std(auto expanded) {
  if (al_is_null(xa_prep_has_xa_def_p(expanded))) {
    return expanded;
  } else {
    const auto defs = xa_prep_user_std_defs(expanded, nullptr);
    const auto std_ = xa_std_embedded_forms();
    if (al_is_null(defs)) {
      const auto pdef = xa_prep_first_private_def(expanded, xa_prep_std_private_names(std_, nullptr));
      if (al_is_null(pdef)) {
        return expanded;
      } else {
        throw std::runtime_error(al_str(al_cat("Reserved internal name: ", al_cat(pdef, " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)"))));
      }
    } else {
      const auto miss = xa_prep_std_missing(std_, defs);
      if (al_is_null(miss)) {
        return expanded;
      } else {
        throw std::runtime_error(al_str(al_cat("Reserved internal name: ", al_cat(xa_prep_first_std_def(expanded), al_cat(" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing ", al_cat(miss, ")"))))));
      }
    }
  }
}

/// Prepends the embedded stdlib to expanded user forms (rejecting user redefinitions of its private helpers), or
/// validates a complete self-hosted stdlib when user defines `xa-std-*`.
[[nodiscard]] AlVal xa_prep_embed_std(auto expanded) {
  const auto defs = xa_prep_user_std_defs(expanded, nullptr);
  const auto std_ = xa_prep_std_forms(expanded);
  if (al_is_null(defs)) {
    const auto pdef = xa_prep_first_private_def(expanded, xa_prep_std_private_names(std_, nullptr));
    if (al_is_null(pdef)) {
      return xa_append_fast(std_, expanded);
    } else {
      throw std::runtime_error(al_str(al_cat("Reserved internal name: ", al_cat(pdef, " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)"))));
    }
  } else {
    const auto miss = xa_prep_std_missing(std_, defs);
    if (al_is_null(miss)) {
      return expanded;
    } else {
      throw std::runtime_error(al_str(al_cat("Reserved internal name: ", al_cat(xa_prep_first_std_def(expanded), al_cat(" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing ", al_cat(miss, ")"))))));
    }
  }
}

/// Code handed to the compiler as DATA (xa-jit-sandbox / --eval-fast / daemon compile / --jit-aln forms parsed with the
/// stdlib parse-lisp) carries `#(...)` literals as real vector objects, whereas the file reader produces
/// (__xa_vec_lit ...) forms. Normalise them so a vector literal means the same thing on every path (quoted or not).
/// The same pass gives f64 literals (the readers return boxed f64 atoms for 1.5, -0.0, 1e5, ...) their meaning:
/// an f64 atom in code position becomes (quote <f64>) -- a boxed constant built once at init and typed "f64" -- an
/// f64 atom inside quoted data stays as is, and an f64 case key is a compile error (case keys compare with eq/equal
/// semantics that do not exist for floats; use if with f64= instead).
/// Visit kinds: 1 = code, 4 = quoted data, 5 = case clause, 6 = case key; frame kinds 2 / 3 rebuild a list / vec literal.
[[nodiscard]] AlVal xa_nvl_has_vec_list(auto xs, auto rem) {
  if (al_is_pair(xs)) {
    const auto hd = al_head(xs);
    const auto tl = al_tail(xs);
    if (al_is_vec(hd) || al_is_f64(hd)) {
      return true;
    } else if (al_is_pair(hd)) {
      return xa_nvl_has_vec_list(tl, al_cons(hd, rem));
    } else {
      return xa_nvl_has_vec_list(tl, rem);
    }
  } else if (al_is_vec(xs) || al_is_f64(xs)) {
    return true;
  } else {
    return xa_nvl_has_vec(rem);
  }
}

/// Fast-path scan detecting whether an AST contains any raw vector or f64 literal atoms needing normalization.
[[nodiscard]] AlVal xa_nvl_has_vec(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (!al_is_pair(stk)) {
    return (al_is_vec(stk) || al_is_f64(stk));
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      return xa_nvl_has_vec_list(x, rem);
    } else if (al_is_vec(x) || al_is_f64(x)) {
      return true;
    } else {
      return xa_nvl_has_vec(rem);
    }
  }
}

/// Pushes raw vector literal elements onto the normalization worklist in index order.
[[nodiscard]] AlVal xa_nvl_push_vec_elems(auto v, auto i, auto mode, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_nvl_push_vec_elems(
      v,
      (i - int64_t{1}),
      mode,
      al_cons(al_cons(mode, al_vec_ref(v, i)), acc)
    );
  }
}

/// Collects proper list spine elements in reverse order for `xa-nvl-pk3` worklist pushing.
[[nodiscard]] AlVal xa_nvl_rev_kids(auto x, auto acc) {
  if (al_is_pair(x)) {
    return xa_nvl_rev_kids(al_tail(x), al_cons(al_head(x), acc));
  } else {
    return acc;
  }
}

/// push the kids of list x (first kid ends on top); kid 0 gets visit kind ma, kid 1 mb, the rest mc
[[nodiscard]] AlVal xa_nvl_pk3(auto rev, auto i, auto ma, auto mb, auto mc, auto stk) {
  if (al_is_null(rev)) {
    return stk;
  } else {
    const auto m = [&]() -> AlVal {
      if (al_equal(i, int64_t{0})) {
        return ma;
      } else if (al_equal(i, int64_t{1})) {
        return mb;
      } else {
        return mc;
      }
    }();
    return xa_nvl_pk3(
      al_tail(rev),
      (i - int64_t{1}),
      ma,
      mb,
      mc,
      al_cons(al_cons(m, al_head(rev)), stk)
    );
  }
}

/// Counts the proper prefix length of a possibly dotted list during literal normalization.
[[nodiscard]] AlVal xa_nvl_list_len(auto x, auto n) {
  if (al_is_pair(x)) {
    return xa_nvl_list_len(al_tail(x), (n + int64_t{1}));
  } else {
    return n;
  }
}

/// Returns the terminal cdr (nil or dotted atom) of a list during literal normalization.
[[nodiscard]] AlVal xa_nvl_list_tail(auto x) {
  if (al_is_pair(x)) {
    return xa_nvl_list_tail(al_tail(x));
  } else {
    return x;
  }
}

/// Pops `n` normalized values off the value stack and conses them onto `acc` to rebuild a list or vector literal.
[[nodiscard]] AlVal xa_nvl_pop_n(auto n, auto vals, auto acc) {
  if (al_equal(n, int64_t{0})) {
    return al_cons(acc, vals);
  } else {
    return xa_nvl_pop_n((n - int64_t{1}), al_tail(vals), al_cons(al_head(vals), acc));
  }
}

/// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
[[nodiscard]] AlVal xa_nvl_same_p(auto a, auto b) {
  if (al_eq(a, b)) {
    return true;
  } else if (al_is_pair(a) && al_is_pair(b) && al_eq(al_head(a), al_head(b))) {
    return xa_nvl_same_p(al_tail(a), al_tail(b));
  } else {
    return nullptr;
  }
}

/// Normalizes an f64 atom: stays bare inside quotes and quasiquote templates, errors as a `case` key,
/// and wraps in `(quote <f64>)` in code.
[[nodiscard]] AlVal xa_nvl_f64_atom(auto kind, auto x) {
  if (al_equal(kind, int64_t{4}) || (kind >= int64_t{10})) {
    return x;
  } else if (al_equal(kind, int64_t{6})) {
    throw std::runtime_error(al_str("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)"));
  } else {
    return al_list(al_sym("quote"), x);
  }
}

/// Chooses element visit mode for a raw vector literal (`6` inside `case` keys, same depth inside quasiquote, `4` otherwise).
[[nodiscard]] AlVal xa_nvl_vec_mode(auto kind) {
  if (al_equal(kind, int64_t{6})) {
    return kind;
  } else if (kind >= int64_t{10}) {
    return kind;
  } else {
    return int64_t{4};
  }
}

/// visit modes of (kid0 kid1 kid2+) for a list visited with `kind` whose head symbol is hn
[[nodiscard]] AlVal xa_nvl_modes(auto kind, auto hn) {
  if (al_equal(kind, int64_t{4})) {
    return al_list(int64_t{4}, int64_t{4}, int64_t{4});
  } else if (al_equal(kind, int64_t{6})) {
    return al_list(int64_t{6}, int64_t{6}, int64_t{6});
  } else if (al_equal(kind, int64_t{5})) {
    return al_list(int64_t{6}, int64_t{1}, int64_t{1});
  } else if (al_equal(hn, "quote")) {
    return al_list(int64_t{1}, int64_t{4}, int64_t{4});
  } else if (al_equal(hn, "quasiquote")) {
    return al_list(int64_t{1}, int64_t{10}, int64_t{10});
  } else if (al_equal(hn, "case")) {
    return al_list(int64_t{1}, int64_t{1}, int64_t{5});
  } else if (al_equal(hn, "__xa_vec_lit")) {
    return al_list(int64_t{4}, int64_t{4}, int64_t{4});
  } else {
    return al_list(int64_t{1}, int64_t{1}, int64_t{1});
  }
}

/// Schedules child normalization for a cons pair inside a quasiquote template (kind >= 10), keeping
/// `__xa_vec_lit` elements at `kind`, stepping depth on 1-arg `unquote`/`unquote-splicing`/`quasiquote`,
/// and walking ordinary pairs cons-by-cons so dotted tails and tail unquotes normalize accurately.
[[nodiscard]] AlVal xa_nvl_visit_qq_pair(auto kind, auto x, auto stk, auto vals) {
  const auto hd = al_head(x);
  const auto tl = al_tail(x);
  const auto hn = al_if(al_is_sym(hd), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
  if (al_equal(hn, "__xa_vec_lit")) {
    const auto n = xa_nvl_list_len(x, int64_t{0});
    const auto dtl = xa_nvl_list_tail(x);
    const auto stk1 = al_if((!al_is_null(dtl)), [&]() { return al_cons(al_cons(kind, dtl), al_cons(al_cons(int64_t{7}, al_cons(n, x)), stk)); }, [&]() { return al_cons(al_cons(int64_t{2}, al_list(n, nullptr, x)), stk); });
    return xa_nvl_loop(
      xa_nvl_pk3(xa_nvl_rev_kids(x, nullptr), (n - int64_t{1}), kind, kind, kind, stk1),
      vals
    );
  } else if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) &&
    al_is_pair(tl) &&
    al_is_null(al_tail(tl))) {
    const auto nk = al_if(al_equal(kind, int64_t{10}), [&]() { return int64_t{1}; }, [&]() { return (kind - int64_t{1}); });
    return xa_nvl_loop(
      al_cons(al_cons(int64_t{1}, hd), al_cons(al_cons(nk, al_head(tl)), al_cons(al_cons(int64_t{2}, al_list(int64_t{2}, nullptr, x)), stk))),
      vals
    );
  } else if (al_equal(hn, "quasiquote") && al_is_pair(tl) && al_is_null(al_tail(tl))) {
    return xa_nvl_loop(
      al_cons(al_cons(int64_t{1}, hd), al_cons(al_cons((kind + int64_t{1}), al_head(tl)), al_cons(al_cons(int64_t{2}, al_list(int64_t{2}, nullptr, x)), stk))),
      vals
    );
  } else {
    return xa_nvl_loop(
      al_cons(al_cons(kind, hd), al_cons(al_cons(kind, tl), al_cons(al_cons(int64_t{8}, x), stk))),
      vals
    );
  }
}

/// Schedules child normalization for a cons list according to `xa-nvl-modes` and handles improper dotted tails.
[[nodiscard]] AlVal xa_nvl_visit_pair(auto kind, auto x, auto stk, auto vals) {
  if (kind >= int64_t{10}) {
    return xa_nvl_visit_qq_pair(kind, x, stk, vals);
  } else {
    const auto n = xa_nvl_list_len(x, int64_t{0});
    const auto tl = xa_nvl_list_tail(x);
    const auto hn = al_if(al_is_sym(al_head(x)), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return ""; });
    const auto md = xa_nvl_modes(kind, hn);
    const auto stk1 = [&]() -> AlVal {
      if ((!al_is_null(tl)) &&
        (al_equal(kind, int64_t{4}) || (al_equal(kind, int64_t{6}) && al_is_f64(tl)))) {
        return al_cons(al_cons(al_nth(int64_t{2}, md), tl), al_cons(al_cons(int64_t{7}, al_cons(n, x)), stk));
      } else {
        return al_cons(al_cons(int64_t{2}, al_list(n, tl, x)), stk);
      }
    }();
    return xa_nvl_loop(
      xa_nvl_pk3(
        xa_nvl_rev_kids(x, nullptr),
        (n - int64_t{1}),
        al_head(md),
        al_nth(int64_t{1}, md),
        al_nth(int64_t{2}, md),
        stk1
      ),
      vals
    );
  }
}

/// Dispatches literal normalization on pairs, raw vectors (to `__xa_vec_lit`), f64 atoms, and pass-through atoms.
[[nodiscard]] AlVal xa_nvl_visit(auto kind, auto x, auto stk, auto vals) {
  if (al_is_pair(x)) {
    return xa_nvl_visit_pair(kind, x, stk, vals);
  } else if (al_is_vec(x)) {
    const auto n = al_len(x);
    return xa_nvl_loop(
      xa_nvl_push_vec_elems(
        x,
        (n - int64_t{1}),
        xa_nvl_vec_mode(kind),
        al_cons(al_cons(int64_t{3}, n), stk)
      ),
      vals
    );
  } else if (al_is_f64(x)) {
    return xa_nvl_loop(stk, al_cons(xa_nvl_f64_atom(kind, x), vals));
  } else {
    return xa_nvl_loop(stk, al_cons(x, vals));
  }
}

/// Explicit-stack driver normalizing raw `#(...)` vectors and f64 literals identically across file and
/// data-reader paths, reusing unchanged pairs by identity (`eq`) so shared datums never split.
[[nodiscard]] AlVal xa_nvl_loop(auto stk, auto vals) {
  if (al_is_null(stk)) {
    return al_head(vals);
  } else {
    const auto fr = al_head(stk);
    const auto kind = al_head(fr);
    const auto x = al_tail(fr);
    if (al_equal(kind, int64_t{2})) {
      const auto pr = xa_nvl_pop_n(al_head(x), vals, al_nth(int64_t{1}, x));
      return xa_nvl_loop(
        al_tail(stk),
        al_cons(al_if(al_truthy(xa_nvl_same_p(al_head(pr), al_nth(int64_t{2}, x))), [&]() { return al_nth(int64_t{2}, x); }, [&]() { return al_head(pr); }), al_tail(pr))
      );
    } else if (al_equal(kind, int64_t{3})) {
      const auto pr = xa_nvl_pop_n(x, vals, nullptr);
      return xa_nvl_loop(
        al_tail(stk),
        al_cons(al_cons(al_sym("__xa_vec_lit"), al_head(pr)), al_tail(pr))
      );
    } else if (al_equal(kind, int64_t{7})) {
      const auto pr = xa_nvl_pop_n(al_head(x), al_tail(vals), al_head(vals));
      return xa_nvl_loop(
        al_tail(stk),
        al_cons(al_if(al_truthy(xa_nvl_same_p(al_head(pr), al_tail(x))), [&]() { return al_tail(x); }, [&]() { return al_head(pr); }), al_tail(pr))
      );
    } else if (al_equal(kind, int64_t{8})) {
      const auto a = al_head(al_tail(vals));
      const auto d = al_head(vals);
      return xa_nvl_loop(
        al_tail(stk),
        al_cons(al_if((al_eq(a, al_head(x)) && al_eq(d, al_tail(x))), [&]() { return x; }, [&]() { return al_cons(a, d); }), al_tail(al_tail(vals)))
      );
    } else {
      return xa_nvl_visit(kind, x, al_tail(stk), vals);
    }
  }
}

/// Entry point normalizing raw vector and f64 literals per top-level form only when `xa-nvl-has-vec` detects them.
[[nodiscard]] AlVal xa_norm_vec_lits(auto forms) {
  if (al_truthy(xa_nvl_has_vec(al_list(forms)))) {
    return xa_nvl_forms(forms);
  } else {
    return forms;
  }
}

/// Public embedded-stdlib functions (the only stdlib names user code may call; everything else in the stdlib is
/// xa-std-* internals). --jit-aln / xa-jit-call compile only embeds the stdlib when the program mentions one of them,
/// so an in-process JIT call stays a sub-millisecond operation.
[[nodiscard]] AlVal xa_pub_std_name_p(auto nm) {
  return (al_equal(nm, "pvec-empty") ||
    al_equal(nm, "pvecp") ||
    al_equal(nm, "pvec-len") ||
    al_equal(nm, "pvec-ref") ||
    al_equal(nm, "pvec-set") ||
    al_equal(nm, "pvec-push") ||
    al_equal(nm, "map-get-or") ||
    al_equal(nm, "get-or") ||
    al_equal(nm, "vec-get-or") ||
    al_equal(nm, "pvec-get-or") ||
    al_equal(nm, "list-head-or") ||
    al_equal(nm, "try-parse-lisp"));
}

/// Fast scan testing whether JIT user forms reference public stdlib (`pvec-*`), its private library entry points
/// (`xa-std-twin-name-p`), or `unquote-splicing`, avoiding unneeded stdlib embedding. Raw `#(...)` vectors in
/// data-built forms (`xa-jit-call` input, not yet normalized) are searched too, since a quasiquoted vector
/// template evaluates its `,`/`,@` elements.
[[nodiscard]] AlVal xa_forms_use_std_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xa_forms_use_std_p(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))));
    } else if (al_is_vec(x)) {
      return xa_forms_use_std_p(al_cons(xa_qq_vec_to_list(x, (al_len(x) - int64_t{1}), nullptr), al_tail(stk)));
    } else if (al_is_sym(x) && al_truthy(xa_pub_std_name_p(al_string_downcase(al_str(x))))) {
      return true;
    } else if (al_is_sym(x) && al_truthy(xa_std_twin_name_p(al_string_downcase(al_str(x))))) {
      return true;
    } else if (al_is_sym(x) && al_equal(al_string_downcase(al_str(x)), "unquote-splicing")) {
      return true;
    } else {
      return xa_forms_use_std_p(al_tail(stk));
    }
  }
}

/// Fused single-pass frontend scan flags: 1=has_vec/f64, 2=has_mod, 4=needs_mac, 8=has_uniq.
/// Sets a feature bit in the fused frontend scan bitmask when `condp` holds.
[[nodiscard]] AlVal xa_fe_flag_set(auto flags, auto bit, auto condp) {
  if (al_truthy(condp) && al_equal((flags & bit), int64_t{0})) {
    return (flags | bit);
  } else {
    return flags;
  }
}

/// Checks `case` datum key lists for raw vector/f64 literals to set frontend bit 1.
[[nodiscard]] AlVal xa_fe_case_keys_has_vec(auto cls, auto flags) {
  if (!(al_equal((flags & int64_t{1}), int64_t{0}))) {
    return flags;
  } else if (al_is_null(al_is_pair(cls))) {
    return flags;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xa_nvl_has_vec(al_list(al_head(cl))))) {
      return (flags | int64_t{1});
    } else {
      return xa_fe_case_keys_has_vec(al_tail(cls), flags);
    }
  }
}

/// Checks `match`/`recv-match` patterns for raw vector/f64 literals to set frontend bit 1.
[[nodiscard]] AlVal xa_fe_match_pats_has_vec(auto cls, auto flags) {
  if (!(al_equal((flags & int64_t{1}), int64_t{0}))) {
    return flags;
  } else if (al_is_null(al_is_pair(cls))) {
    return flags;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_truthy(xa_nvl_has_vec(al_list(al_head(cl))))) {
      return (flags | int64_t{1});
    } else {
      return xa_fe_match_pats_has_vec(al_tail(cls), flags);
    }
  }
}

/// Validates `let`/`let*` binding names and type annotations against forbidden internal ops while pushing
/// binding RHS expressions onto the frontend scan stack.
[[nodiscard]] AlVal xa_chk_let_bnds_raw(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return acc;
  } else if (al_is_null(al_is_pair(bnds))) {
    return al_cons(bnds, acc);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b)) {
      const auto v = al_head(b);
      [[maybe_unused]] const auto _ok = [&]() -> AlVal {
        if (al_is_sym(v)) {
          if (al_truthy(xa_chk_bad_bind_p(al_str(v), true))) {
            throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(v))));
          } else {
            return true;
          }
        } else if (al_is_pair(v)) {
          const auto vn = al_head(v);
          if (al_is_sym(vn)) {
            [[maybe_unused]] const auto _vok = [&]() -> AlVal {
              if (al_truthy(xa_chk_bad_bind_p(al_str(vn), true))) {
                throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(vn))));
              } else {
                return true;
              }
            }();
            return xa_chk_decl_loop(xa_chk_push_list(al_tail(v), nullptr));
          } else {
            return xa_chk_decl_loop(al_list(v));
          }
        } else {
          return true;
        }
      }();
      return xa_chk_let_bnds_raw(al_tail(bnds), xa_chk_push_list(al_tail(b), acc));
    } else {
      [[maybe_unused]] const auto _ok = [&]() -> AlVal {
        if (al_is_sym(b) && al_truthy(xa_chk_bad_bind_p(al_str(b), true))) {
          throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(b))));
        } else {
          return true;
        }
      }();
      return xa_chk_let_bnds_raw(al_tail(bnds), acc);
    }
  }
}

/// Flattens `cond` clause test and body expressions onto the frontend scan stack so `xa-fe-scan-expr` validates every subform.
[[nodiscard]] AlVal xa_chk_cond_cls_raw(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else if (al_is_null(al_is_pair(cls))) {
    return al_cons(cls, acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xa_chk_cond_cls_raw(al_tail(cls), xa_chk_push_list(cl, acc));
    } else {
      return xa_chk_cond_cls_raw(al_tail(cls), al_cons(cl, acc));
    }
  }
}

/// Pushes `case` clause body expressions (skipping literal key datums) onto the frontend scan stack for `xa-fe-scan-expr`.
[[nodiscard]] AlVal xa_chk_case_cls_raw(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else if (al_is_null(al_is_pair(cls))) {
    return al_cons(cls, acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xa_chk_case_cls_raw(al_tail(cls), xa_chk_push_list(al_tail(cl), acc));
    } else {
      return xa_chk_case_cls_raw(al_tail(cls), al_cons(cl, acc));
    }
  }
}

/// Explicit-stack expression validator and feature-flag scanner for non-top-level forms; checks special-form
/// shapes/forbidden symbols and tracks literal-normalization (bit 1) and macro-expansion (bit 4) flags.
[[nodiscard]] AlVal xa_fe_scan_expr(auto stk, auto flags) {
  if (al_is_null(stk)) {
    return flags;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr)) {
      const auto sn = al_str(expr);
      if (al_truthy(xa_chk_bad_val_sym_p(sn))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", sn)));
      } else {
        return xa_fe_scan_expr(rem, flags);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_fe_scan_expr(
        rem,
        xa_fe_flag_set(flags, int64_t{1}, (al_is_vec(expr) || al_is_f64(expr)))
      );
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_sym(hd)) {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("if"))) {
          const auto n = xa_chk_plen(args, int64_t{0});
          if ((n < int64_t{2}) || (n > int64_t{3})) {
            if (n < int64_t{0}) {
              throw std::runtime_error(al_str("Malformed if: improper argument list"));
            } else {
              throw std::runtime_error(al_str("Malformed if"));
            }
          } else {
            return xa_fe_scan_expr(xa_chk_push_list(args, rem), flags);
          }
        } else if (al_equal(xar_case_k, al_sym("let"))) {
          const auto n = xa_chk_plen(args, int64_t{0});
          if (n < int64_t{0}) {
            throw std::runtime_error(al_str("Malformed let: improper argument list"));
          } else if (n < int64_t{2}) {
            throw std::runtime_error(al_str("Malformed let"));
          } else {
            const auto bnds = al_head(args);
            [[maybe_unused]] const auto _sh = xa_chk_shape_let_bnds(bnds, "let");
            [[maybe_unused]] const auto _dp = xa_chk_dup_let_bnds(bnds, nullptr, "let");
            const auto f1 = xa_fe_flag_set(flags, int64_t{4}, xa_mac_bnds_typed_p(bnds));
            const auto f2 = xa_fe_flag_set(
              f1,
              int64_t{1},
              al_and(((f1 & int64_t{1}) == int64_t{0}), [&]() -> AlVal { return xa_nvl_has_vec(bnds); })
            );
            return xa_fe_scan_expr(xa_chk_push_list(al_tail(args), xa_chk_let_bnds_raw(bnds, rem)), f2);
          }
        } else if (al_equal(xar_case_k, al_sym("let*"))) {
          const auto n = xa_chk_plen(args, int64_t{0});
          if (n < int64_t{0}) {
            throw std::runtime_error(al_str("Malformed let*: improper argument list"));
          } else if (n < int64_t{2}) {
            throw std::runtime_error(al_str("Malformed let*"));
          } else {
            const auto bnds = al_head(args);
            [[maybe_unused]] const auto _sh = xa_chk_shape_let_bnds(bnds, "let*");
            const auto f1 = xa_fe_flag_set(flags, int64_t{4}, xa_mac_bnds_typed_p(bnds));
            const auto f2 = xa_fe_flag_set(
              f1,
              int64_t{1},
              al_and(((f1 & int64_t{1}) == int64_t{0}), [&]() -> AlVal { return xa_nvl_has_vec(bnds); })
            );
            return xa_fe_scan_expr(xa_chk_push_list(al_tail(args), xa_chk_let_bnds_raw(bnds, rem)), f2);
          }
        } else if (al_equal(xar_case_k, al_sym("cond"))) {
          if (xa_chk_plen(args, int64_t{0}) < int64_t{0}) {
            throw std::runtime_error(al_str("Malformed cond: improper argument list"));
          } else {
            [[maybe_unused]] const auto _sh = xa_chk_shape_cond_cls(args);
            return xa_fe_scan_expr(xa_chk_cond_cls_raw(args, rem), flags);
          }
        } else if (al_equal(xar_case_k, al_sym("case"))) {
          const auto n = xa_chk_plen(args, int64_t{0});
          if (n < int64_t{0}) {
            throw std::runtime_error(al_str("Malformed case: improper argument list"));
          } else if (n < int64_t{1}) {
            throw std::runtime_error(al_str("case requires a key expression"));
          } else {
            [[maybe_unused]] const auto _sh = xa_chk_shape_case_cls(al_tail(args), nullptr);
            [[maybe_unused]] const auto _dp = xa_chk_case_dups(al_tail(args), nullptr);
            const auto f1 = xa_fe_case_keys_has_vec(al_tail(args), flags);
            return xa_fe_scan_expr(al_cons(al_head(args), xa_chk_case_cls_raw(al_tail(args), rem)), f1);
          }
        } else if (al_equal(xar_case_k, al_sym("quote"))) {
          const auto n = xa_chk_plen(args, int64_t{0});
          if (n < int64_t{0}) {
            throw std::runtime_error(al_str("Malformed quote: improper argument list"));
          } else if (!(n == int64_t{1})) {
            throw std::runtime_error(al_str("quote expects 1 arg"));
          } else {
            const auto f1 = xa_fe_flag_set(
              flags,
              int64_t{1},
              al_and(
                ((flags & int64_t{1}) == int64_t{0}),
                [&]() -> AlVal {
                  return xa_nvl_has_vec(args);
                }
              )
            );
            return xa_fe_scan_expr(rem, f1);
          }
        } else if (al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("or")) || al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("values")) || al_equal(xar_case_k, al_sym("catch-return"))) {
          if (xa_chk_plen(args, int64_t{0}) < int64_t{0}) {
            throw std::runtime_error(al_str(al_cat("Malformed ", al_cat(al_str(hd), ": improper argument list"))));
          } else {
            return xa_fe_scan_expr(xa_chk_push_list(args, rem), flags);
          }
        } else if (al_equal(xar_case_k, al_sym("->>"))) {
          const auto n = xa_chk_plen(args, int64_t{0});
          if (n < int64_t{0}) {
            throw std::runtime_error(al_str("Malformed ->>: improper argument list"));
          } else if (n < int64_t{1}) {
            throw std::runtime_error(al_str("Syntax error: ->> requires at least 1 argument"));
          } else {
            [[maybe_unused]] const auto _sh = xa_chk_shape_thread_steps(al_tail(args));
            return xa_fe_scan_expr(xa_chk_push_list(args, rem), xa_fe_flag_set(flags, int64_t{4}, true));
          }
        } else if (al_equal(xar_case_k, al_sym("quasiquote")) || al_equal(xar_case_k, al_sym("defmacro")) || al_equal(xar_case_k, al_sym("defvar")) || al_equal(xar_case_k, al_sym("setq")) || al_equal(xar_case_k, al_sym("while")) || al_equal(xar_case_k, al_sym("module")) || al_equal(xar_case_k, al_sym("import")) || al_equal(xar_case_k, al_sym("defstruct")) || al_equal(xar_case_k, al_sym("struct")) || al_equal(xar_case_k, al_sym("data")) || al_equal(xar_case_k, al_sym("type")) || al_equal(xar_case_k, al_sym("export")) || al_equal(xar_case_k, al_sym("defun")) || al_equal(xar_case_k, al_sym("defun-local")) || al_equal(xar_case_k, al_sym("def")) || al_equal(xar_case_k, al_sym("def-")) || al_equal(xar_case_k, al_sym("par-let")) || al_equal(xar_case_k, al_sym("match")) || al_equal(xar_case_k, al_sym("recv-match")) || al_equal(xar_case_k, al_sym("lambda")) || al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind")) || al_equal(xar_case_k, al_sym("future")) || al_equal(xar_case_k, al_sym("unquote")) || al_equal(xar_case_k, al_sym("unquote-splicing")) || al_equal(xar_case_k, al_sym("map")) || al_equal(xar_case_k, al_sym("with-arena")) || al_equal(xar_case_k, al_sym("return-val"))) {
          return xa_fe_scan_expr(rem, xa_fe_scan_form(hd, al_str(hd), args, nullptr, nullptr, flags));
        } else {
          const auto raw = al_str(hd);
          const auto n = al_len(raw);
          if (n == int64_t{0}) {
            return xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags);
          } else if (al_at_c<0>(raw) == int64_t{95}) {
            return xa_fe_scan_expr(
              rem,
              xa_fe_scan_form(hd, al_string_downcase(raw), args, nullptr, nullptr, flags)
            );
          } else if ((n < int64_t{2}) || (n > int64_t{16})) {
            return xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags);
          } else {
            const auto xar_case_k_2 = al_at_c<0>(raw);
            if (al_is_int(xar_case_k_2)) {
              switch (al_int(xar_case_k_2)) {
                case int64_t{65}:
                case int64_t{66}:
                case int64_t{67}:
                case int64_t{68}:
                case int64_t{69}:
                case int64_t{70}:
                case int64_t{73}:
                case int64_t{76}:
                case int64_t{77}:
                case int64_t{79}:
                case int64_t{80}:
                case int64_t{81}:
                case int64_t{82}:
                case int64_t{83}:
                case int64_t{85}:
                case int64_t{86}:
                case int64_t{87}:
                {
                  return xa_fe_scan_expr(
                    rem,
                    xa_fe_scan_form(hd, al_string_downcase(raw), args, nullptr, nullptr, flags)
                  );
                }
                case int64_t{97}:
                case int64_t{98}:
                case int64_t{99}:
                case int64_t{100}:
                case int64_t{101}:
                case int64_t{102}:
                case int64_t{105}:
                case int64_t{108}:
                case int64_t{109}:
                case int64_t{111}:
                case int64_t{112}:
                case int64_t{113}:
                case int64_t{114}:
                case int64_t{115}:
                case int64_t{117}:
                case int64_t{118}:
                case int64_t{119}:
                {
                  if (al_truthy(xa_str_has_upper_p(raw, int64_t{1}, n))) {
                    return xa_fe_scan_expr(
                      rem,
                      xa_fe_scan_form(hd, al_string_downcase(raw), args, nullptr, nullptr, flags)
                    );
                  } else {
                    return xa_fe_scan_expr(
                      xa_chk_push_proper_list(args, rem),
                      xa_fe_flag_set(flags, int64_t{4}, xa_mpat_bform_name_p(raw))
                    );
                  }
                }
                default: break;
              }
            }
            return xa_fe_scan_expr(xa_chk_push_proper_list(args, rem), flags);
          }
        }
      } else {
        return xa_fe_scan_expr(xa_chk_push_proper_list(expr, rem), flags);
      }
    }
  }
}

/// Fused frontend validator/scanner for top-level `def`/`defun` forms checking internal ops, types, and pass-need flags.
[[nodiscard]] AlVal xa_fe_scan_defun(auto hn, auto args, auto rem, auto flags) {
  const auto isgen = (al_is_pair(args) && al_is_pair(al_head(args)));
  const auto fn = al_if(al_is_pair(args), [&]() { return xa_def_hdr_name(al_head(args)); }, [&]() { return nullptr; });
  const auto f0 = xa_fe_flag_set(
    flags,
    int64_t{4},
    al_or(isgen, [&]() -> AlVal { return (al_equal(hn, "def") || al_equal(hn, "def-")); })
  );
  if ((!al_is_null(fn)) &&
    al_is_pair(al_tail(args)) &&
    al_truthy(xa_chk_param_list_p(al_nth(int64_t{1}, args)))) {
    [[maybe_unused]] const auto _fnok = [&]() -> AlVal {
      if (al_truthy(xa_chk_bad_bind_p(al_str(fn), nullptr))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(fn))));
      } else {
        return true;
      }
    }();
    [[maybe_unused]] const auto _hdok = al_if(al_truthy(isgen), [&]() { return xa_chk_decl_loop(al_list(al_head(args))); }, [&]() { return true; });
    [[maybe_unused]] const auto _pok = xa_chk_typed_params(al_nth(int64_t{1}, args));
    const auto rest = al_tail(al_tail(args));
    [[maybe_unused]] const auto _rok = al_if(al_truthy(xa_defun_has_ret_p(rest)), [&]() { return xa_chk_decl_loop(al_list(al_nth(int64_t{1}, rest))); }, [&]() { return true; });
    const auto sig = xa_split_defun_sig(rest);
    [[maybe_unused]] const auto _cok = al_if(al_is_null(al_nth(int64_t{3}, sig)), [&]() { return true; }, [&]() { return xa_chk_decl_loop(al_list(al_nth(int64_t{3}, sig))); });
    const auto f1 = xa_fe_flag_set(
      f0,
      int64_t{4},
      al_or(
        al_nth(int64_t{2}, sig),
        [&]() -> AlVal {
          return al_or(
            xa_mac_ret_needs_p(al_head(sig), al_nth(int64_t{1}, sig)),
            [&]() -> AlVal {
              return xa_ref_needs_top_p(al_list(al_cons(al_sym("defun"), args)));
            }
          );
        }
      )
    );
    const auto f2 = xa_fe_flag_set(
      f1,
      int64_t{1},
      al_and(
        al_equal((f1 & int64_t{1}), int64_t{0}),
        [&]() -> AlVal {
          return xa_nvl_has_vec(al_list(al_nth(int64_t{1}, args), al_nth(int64_t{1}, sig)));
        }
      )
    );
    const auto fntps = [&]() -> AlVal {
      if (al_truthy(isgen)) {
        return xa_str_list_to_avl(
          al_nth(int64_t{2}, xa_parse_fn_hdr(al_head(args), "Function error")),
          nullptr
        );
      } else {
        return nullptr;
      }
    }();
    const auto sp = al_if((al_truthy(al_head(sig)) && al_is_pair(al_nth(int64_t{1}, sig))), [&]() { return xa_split_ret_refinement_tp(al_nth(int64_t{1}, sig), nullptr, nullptr, fntps); }, [&]() { return al_cons(nullptr, nullptr); });
    const auto s1 = xa_chk_push_list(al_nth(int64_t{4}, sig), nullptr);
    const auto s2 = al_if(al_is_null(al_tail(sp)), [&]() { return s1; }, [&]() { return al_cons(al_tail(sp), s1); });
    return xa_fe_scan_loop(rem, xa_fe_scan_expr(s2, f2));
  } else {
    const auto f1 = [&]() -> AlVal {
      if ((!al_is_null(fn)) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))) {
        const auto sig = xa_split_defun_sig(al_tail(al_tail(args)));
        return xa_fe_flag_set(
          f0,
          int64_t{4},
          al_or(
            al_nth(int64_t{2}, sig),
            [&]() -> AlVal {
              return al_or(
                xa_mac_params_need_p(al_nth(int64_t{1}, args)),
                [&]() -> AlVal {
                  return xa_mac_ret_needs_p(al_head(sig), al_nth(int64_t{1}, sig));
                }
              );
            }
          )
        );
      } else {
        return f0;
      }
    }();
    return xa_fe_scan_loop(rem, xa_fe_scan_expr(xa_chk_push_list(args, nullptr), f1));
  }
}

/// Fused single-pass dispatcher combining internal-op checks, `--pure` bans, module nesting checks, and pass-need flags.
[[nodiscard]] AlVal xa_fe_scan_form_b(auto hd, auto hn, auto args, auto istop, auto rem, auto flags) {
  if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
    const auto f1 = xa_fe_flag_set(
      flags,
      int64_t{1},
      al_and(
        al_equal((flags & int64_t{1}), int64_t{0}),
        [&]() -> AlVal {
          return xa_nvl_has_vec(args);
        }
      )
    );
    return xa_fe_scan_loop(rem, f1);
  } else if (al_equal(hn, "quasiquote")) {
    const auto f1 = xa_fe_flag_set(flags, int64_t{4}, true);
    const auto f2 = xa_fe_flag_set(
      f1,
      int64_t{1},
      al_and(
        al_equal((f1 & int64_t{1}), int64_t{0}),
        [&]() -> AlVal {
          return xa_nvl_has_vec(args);
        }
      )
    );
    if (al_is_pair(args) && al_is_null(al_tail(args))) {
      return xa_fe_scan_loop(
        xa_chk_push_qq_unq(al_list(al_cons(al_head(args), int64_t{0})), rem),
        f2
      );
    } else {
      return xa_fe_scan_loop(rem, f2);
    }
  } else if (al_truthy(istop) && al_equal(hn, "defmacro")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))) {
      [[maybe_unused]] const auto _mok = [&]() -> AlVal {
        if (al_is_sym(al_head(args)) && al_truthy(xa_chk_bad_bind_p(al_str(al_head(args)), nullptr))) {
          throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(al_head(args)))));
        } else {
          return true;
        }
      }();
      [[maybe_unused]] const auto _pok = xa_chk_defmacro_params_bad(al_nth(int64_t{1}, args));
      const auto f1 = xa_fe_flag_set(
        flags,
        int64_t{1},
        al_and(
          al_equal((flags & int64_t{1}), int64_t{0}),
          [&]() -> AlVal {
            return xa_nvl_has_vec(al_list(al_head(args), al_nth(int64_t{1}, args)));
          }
        )
      );
      return xa_fe_scan_loop(xa_chk_push_exprs(al_tail(al_tail(args)), nullptr, rem), f1);
    } else {
      return xa_fe_scan_loop(rem, flags);
    }
  } else if (al_truthy(xa_chk_bad_op_head_opts(hn, (!(al_equal((flags & int64_t{16}), int64_t{0})))))) {
    throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(hd))));
  } else if (al_equal(hn, "defvar")) {
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_is_pair(args) &&
        al_is_sym(al_head(args)) &&
        al_truthy(xa_chk_bad_bind_p(al_str(al_head(args)), nullptr))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(al_head(args)))));
      } else {
        return true;
      }
    }();
    throw std::runtime_error(al_str("Pure error: Alien is strictly pure; defvar is not supported"));
  } else if (al_equal(hn, "setq")) {
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_is_pair(args) &&
        al_is_sym(al_head(args)) &&
        al_truthy(xa_chk_bad_bind_p(al_str(al_head(args)), true))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(al_head(args)))));
      } else {
        return true;
      }
    }();
    throw std::runtime_error(al_str("Pure error: Alien is strictly pure; setq is not supported"));
  } else if (al_equal(hn, "while")) {
    throw std::runtime_error(al_str("Pure error: Alien is strictly pure; while is not supported"));
  } else if (al_equal(hn, "module")) {
    if (al_is_null(istop)) {
      throw std::runtime_error(al_str("Module error: module must be at top level"));
    } else {
      const auto f1 = xa_fe_flag_set(flags, int64_t{2}, true);
      if (al_is_pair(args)) {
        return xa_fe_scan_loop(
          al_cons(al_cons(al_head(args), nullptr), xa_chk_push_exprs(al_tail(args), true, rem)),
          f1
        );
      } else {
        return xa_fe_scan_loop(rem, f1);
      }
    }
  } else if (al_equal(hn, "import")) {
    if (al_is_null(istop)) {
      throw std::runtime_error(al_str("Module error: (import ...) is only allowed at top level or inside (module ...)"));
    } else {
      [[maybe_unused]] const auto _ok = xa_chk_decl_loop(xa_chk_push_list(args, nullptr));
      const auto f1 = xa_fe_flag_set(flags, int64_t{2}, true);
      const auto f2 = xa_fe_flag_set(
        f1,
        int64_t{1},
        al_and(
          al_equal((f1 & int64_t{1}), int64_t{0}),
          [&]() -> AlVal {
            return xa_nvl_has_vec(args);
          }
        )
      );
      return xa_fe_scan_loop(rem, f2);
    }
  } else if (al_truthy(istop) &&
    (al_equal(hn, "defstruct") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type"))) {
    [[maybe_unused]] const auto _dok = xa_chk_decl_loop(xa_chk_push_list(xa_nt_decl_args(hn, args), nullptr));
    const auto f1 = xa_fe_flag_set(flags, int64_t{4}, true);
    const auto f2 = xa_fe_flag_set(
      f1,
      int64_t{1},
      al_and(
        al_equal((f1 & int64_t{1}), int64_t{0}),
        [&]() -> AlVal {
          return xa_nvl_has_vec(args);
        }
      )
    );
    return xa_fe_scan_loop(rem, f2);
  } else if (al_truthy(istop) && al_equal(hn, "trait")) {
    const auto f1 = xa_fe_flag_set(flags, int64_t{4}, true);
    const auto f2 = xa_fe_flag_set(
      f1,
      int64_t{1},
      al_and(
        al_equal((f1 & int64_t{1}), int64_t{0}),
        [&]() -> AlVal {
          return xa_nvl_has_vec(args);
        }
      )
    );
    return xa_fe_scan_loop(xa_chk_trait_args(args, rem), f2);
  } else if (al_truthy(istop) && al_equal(hn, "impl")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _dok = xa_chk_decl_loop(al_list(al_head(args)));
      const auto f1 = xa_fe_flag_set(flags, int64_t{4}, true);
      const auto f2 = xa_fe_flag_set(
        f1,
        int64_t{1},
        al_and(
          al_equal((f1 & int64_t{1}), int64_t{0}),
          [&]() -> AlVal {
            return xa_nvl_has_vec(args);
          }
        )
      );
      return xa_fe_scan_loop(xa_chk_push_exprs(al_tail(args), true, rem), f2);
    } else {
      throw std::runtime_error(al_str("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)"));
    }
  } else if (al_truthy(istop) && al_equal(hn, "export")) {
    const auto f1 = xa_fe_flag_set(
      flags,
      int64_t{1},
      al_and(
        al_equal((flags & int64_t{1}), int64_t{0}),
        [&]() -> AlVal {
          return xa_nvl_has_vec(args);
        }
      )
    );
    return xa_fe_scan_loop(xa_chk_syms_or_exprs(args, nullptr, rem), f1);
  } else if (al_truthy(istop) && (al_equal(hn, "extern-c") || al_equal(hn, "export-c"))) {
    [[maybe_unused]] const auto _dok = xa_chk_decl_loop(xa_chk_push_list(args, nullptr));
    return xa_fe_scan_loop(rem, flags);
  } else if (al_truthy(istop) &&
    (al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-"))) {
    return xa_fe_scan_defun(hn, args, rem, flags);
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
    if (al_is_pair(args)) {
      const auto f1 = xa_fe_flag_set(
        flags,
        int64_t{4},
        al_or(
          al_equal(hn, "par-let"),
          [&]() -> AlVal {
            return xa_mac_bnds_typed_p(al_head(args));
          }
        )
      );
      const auto f2 = xa_fe_flag_set(
        f1,
        int64_t{1},
        al_and(
          al_equal((f1 & int64_t{1}), int64_t{0}),
          [&]() -> AlVal {
            return xa_nvl_has_vec(al_head(args));
          }
        )
      );
      return xa_fe_scan_loop(
        xa_chk_push_exprs(al_tail(args), nullptr, xa_chk_let_bnds(al_head(args), rem)),
        f2
      );
    } else {
      return xa_fe_scan_loop(
        xa_chk_push_exprs(args, nullptr, rem),
        xa_fe_flag_set(flags, int64_t{4}, al_equal(hn, "par-let"))
      );
    }
  } else if (al_equal(hn, "cond")) {
    return xa_fe_scan_loop(xa_chk_cond_cls(args, rem), flags);
  } else if (al_equal(hn, "case")) {
    if (al_is_pair(args)) {
      const auto f1 = xa_fe_case_keys_has_vec(al_tail(args), flags);
      return xa_fe_scan_loop(
        al_cons(al_cons(al_head(args), nullptr), xa_chk_case_cls(al_tail(args), rem)),
        f1
      );
    } else {
      return xa_fe_scan_loop(xa_chk_push_exprs(args, nullptr, rem), flags);
    }
  } else if (al_equal(hn, "match")) {
    const auto f1 = xa_fe_flag_set(flags, int64_t{4}, true);
    if (al_is_pair(args)) {
      const auto f2 = xa_fe_match_pats_has_vec(al_tail(args), f1);
      return xa_fe_scan_loop(
        al_cons(al_cons(al_head(args), nullptr), xa_chk_match_cls(al_tail(args), rem)),
        f2
      );
    } else {
      return xa_fe_scan_loop(xa_chk_push_exprs(args, nullptr, rem), f1);
    }
  } else if (al_equal(hn, "recv-match")) {
    [[maybe_unused]] const auto _x_th_1 = true;
    [[maybe_unused]] const auto _x_th_2 = xa_fe_flag_set(flags, int64_t{4}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_fe_match_pats_has_vec(args, _x_th_2);
    return xa_fe_scan_loop(xa_chk_recv_cls(args, rem), _x_th_3);
  } else if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _idok = xa_pure_id_chk(xa_ref_lam_strip_preds(al_head(args)));
      [[maybe_unused]] const auto _pok = xa_chk_typed_params(al_head(args));
      const auto lh = xa_parse_lambda_hdr(args);
      [[maybe_unused]] const auto _rok = al_if(al_truthy(al_nth(int64_t{2}, lh)), [&]() { return xa_chk_decl_loop(al_list(al_nth(int64_t{3}, lh))); }, [&]() { return true; });
      const auto f0 = xa_fe_flag_set(flags, int64_t{4}, xa_ref_lam_binders_need_p(al_head(args)));
      const auto f1 = xa_fe_flag_set(
        f0,
        int64_t{1},
        al_and(
          al_equal((f0 & int64_t{1}), int64_t{0}),
          [&]() -> AlVal {
            return xa_nvl_has_vec(al_list(al_nth(int64_t{0}, lh), al_nth(int64_t{3}, lh)));
          }
        )
      );
      return xa_fe_scan_loop(xa_chk_push_exprs(al_nth(int64_t{4}, lh), nullptr, rem), f1);
    } else {
      return xa_fe_scan_loop(xa_chk_push_exprs(args, nullptr, rem), flags);
    }
  } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
    const auto f1 = xa_fe_flag_set(flags, int64_t{4}, al_equal(hn, "bind"));
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _idok = xa_pure_id_chk(al_head(args));
      [[maybe_unused]] const auto _pok = xa_chk_typed_params(al_head(args));
      const auto f2 = xa_fe_flag_set(
        f1,
        int64_t{1},
        al_and(
          al_equal((f1 & int64_t{1}), int64_t{0}),
          [&]() -> AlVal {
            return xa_nvl_has_vec(al_list(al_head(args)));
          }
        )
      );
      return xa_fe_scan_loop(xa_chk_push_exprs(al_tail(args), nullptr, rem), f2);
    } else {
      return xa_fe_scan_loop(xa_chk_push_exprs(args, nullptr, rem), f1);
    }
  } else if (al_equal(hn, "future") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing") ||
    (al_equal(hn, "map") && al_truthy(xa_mac_even_len_p(args)))) {
    return xa_fe_scan_loop(
      xa_chk_push_proper_exprs(args, nullptr, rem),
      xa_fe_flag_set(flags, int64_t{4}, true)
    );
  } else if (al_equal(hn, "with-arena")) {
    return xa_fe_scan_loop(
      xa_chk_push_proper_exprs(args, nullptr, rem),
      xa_fe_flag_set(flags, int64_t{8}, true)
    );
  } else {
    return xa_fe_scan_loop(xa_chk_push_proper_exprs(args, nullptr, rem), flags);
  }
}

/// Runs shape, duplicate-binder, and fused frontend checks on one compound form.
[[nodiscard]] AlVal xa_fe_scan_form(auto hd, auto hn, auto args, auto istop, auto rem, auto flags) {
  [[maybe_unused]] const auto _shape = xa_chk_shape_form(hn, args);
  if (al_equal(hn, "quote")) {
    const auto f1 = xa_fe_flag_set(
      flags,
      int64_t{1},
      al_and(
        al_equal((flags & int64_t{1}), int64_t{0}),
        [&]() -> AlVal {
          return xa_nvl_has_vec(args);
        }
      )
    );
    return xa_fe_scan_loop(rem, f1);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    if (xa_chk_plen(args, int64_t{0}) < int64_t{0}) {
      throw std::runtime_error(al_str("Malformed vector literal: improper argument list"));
    } else {
      const auto f1 = xa_fe_flag_set(
        flags,
        int64_t{1},
        al_and(
          al_equal((flags & int64_t{1}), int64_t{0}),
          [&]() -> AlVal {
            return xa_nvl_has_vec(args);
          }
        )
      );
      return xa_fe_scan_loop(rem, f1);
    }
  } else {
    [[maybe_unused]] const auto _dup = xa_chk_dup_form(hn, args);
    return xa_fe_scan_form_b(hd, hn, args, istop, rem, flags);
  }
}

/// Selectively normalizes vector/f64 literals per top-level form via `xa-nvl-loop`, skipping forms that
/// contain none and falling back on improper lists.
[[nodiscard]] AlVal xa_nvl_forms_loop(auto xs, auto orig, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    const auto f = al_head(xs);
    const auto nf = al_if(al_truthy(xa_nvl_has_vec(al_list(f))), [&]() { return xa_nvl_loop(al_list(al_cons(int64_t{1}, f)), nullptr); }, [&]() { return f; });
    return xa_nvl_forms_loop(al_tail(xs), orig, al_cons(nf, acc));
  } else {
    return xa_nvl_loop(al_list(al_cons(int64_t{1}, orig)), nullptr);
  }
}

/// Entry point for vector/f64 literal normalization, dispatching single symbol-headed forms directly to
/// `xa-nvl-loop` and form lists through `xa-nvl-forms-loop`.
[[nodiscard]] AlVal xa_nvl_forms(auto forms0) {
  if (al_is_pair(forms0) && al_is_sym(al_head(forms0))) {
    return xa_nvl_loop(al_list(al_cons(int64_t{1}, forms0)), nullptr);
  } else {
    return xa_nvl_forms_loop(forms0, forms0, nullptr);
  }
}

/// Explicit-stack single-pass frontend scan validating user forms and computing `(vec|mod|mac|uniq)` feature flags.
[[nodiscard]] AlVal xa_fe_scan_loop(auto stk, auto flags) {
  if (al_is_null(stk)) {
    return flags;
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(top);
    const auto istop = al_tail(top);
    if (al_is_sym(expr)) {
      const auto sn = al_str(expr);
      if (al_truthy(xa_chk_bad_val_sym_p(sn))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", sn)));
      } else {
        return xa_fe_scan_loop(rem, flags);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      const auto f1 = xa_fe_flag_set(flags, int64_t{1}, (al_is_vec(expr) || al_is_f64(expr)));
      return xa_fe_scan_loop(rem, f1);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_sym(hd)) {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("if"))) {
          const auto n = xa_chk_plen(args, int64_t{0});
          if ((n < int64_t{2}) || (n > int64_t{3})) {
            if (n < int64_t{0}) {
              throw std::runtime_error(al_str("Malformed if: improper argument list"));
            } else {
              throw std::runtime_error(al_str("Malformed if"));
            }
          } else {
            return xa_fe_scan_loop(xa_chk_push_exprs(args, nullptr, rem), flags);
          }
        } else if (al_equal(xar_case_k, al_sym("and")) || al_equal(xar_case_k, al_sym("or")) || al_equal(xar_case_k, al_sym("progn")) || al_equal(xar_case_k, al_sym("values")) || al_equal(xar_case_k, al_sym("catch-return"))) {
          if (xa_chk_plen(args, int64_t{0}) < int64_t{0}) {
            throw std::runtime_error(al_str(al_cat("Malformed ", al_cat(al_str(hd), ": improper argument list"))));
          } else {
            return xa_fe_scan_loop(xa_chk_push_exprs(args, nullptr, rem), flags);
          }
        } else if (al_equal(xar_case_k, al_sym("quote")) || al_equal(xar_case_k, al_sym("quasiquote")) || al_equal(xar_case_k, al_sym("defmacro")) || al_equal(xar_case_k, al_sym("defvar")) || al_equal(xar_case_k, al_sym("setq")) || al_equal(xar_case_k, al_sym("while")) || al_equal(xar_case_k, al_sym("module")) || al_equal(xar_case_k, al_sym("import")) || al_equal(xar_case_k, al_sym("defstruct")) || al_equal(xar_case_k, al_sym("struct")) || al_equal(xar_case_k, al_sym("data")) || al_equal(xar_case_k, al_sym("type")) || al_equal(xar_case_k, al_sym("export")) || al_equal(xar_case_k, al_sym("defun")) || al_equal(xar_case_k, al_sym("defun-local")) || al_equal(xar_case_k, al_sym("def")) || al_equal(xar_case_k, al_sym("def-")) || al_equal(xar_case_k, al_sym("trait")) || al_equal(xar_case_k, al_sym("impl")) || al_equal(xar_case_k, al_sym("let")) || al_equal(xar_case_k, al_sym("par-let")) || al_equal(xar_case_k, al_sym("let*")) || al_equal(xar_case_k, al_sym("cond")) || al_equal(xar_case_k, al_sym("case")) || al_equal(xar_case_k, al_sym("match")) || al_equal(xar_case_k, al_sym("recv-match")) || al_equal(xar_case_k, al_sym("lambda")) || al_equal(xar_case_k, al_sym("mv-let")) || al_equal(xar_case_k, al_sym("bind")) || al_equal(xar_case_k, al_sym("future")) || al_equal(xar_case_k, al_sym("->>")) || al_equal(xar_case_k, al_sym("unquote")) || al_equal(xar_case_k, al_sym("unquote-splicing")) || al_equal(xar_case_k, al_sym("map")) || al_equal(xar_case_k, al_sym("with-arena")) || al_equal(xar_case_k, al_sym("return-val"))) {
          return xa_fe_scan_form(hd, al_str(hd), args, istop, rem, flags);
        } else {
          const auto raw = al_str(hd);
          const auto n = al_len(raw);
          if ((n > int64_t{0}) &&
            (!(al_at_c<0>(raw) == int64_t{95})) &&
            al_is_null(xa_str_has_upper_p(raw, int64_t{0}, n))) {
            return xa_fe_scan_loop(
              xa_chk_push_proper_exprs(args, nullptr, rem),
              xa_fe_flag_set(flags, int64_t{4}, xa_mpat_bform_name_p(raw))
            );
          } else {
            return xa_fe_scan_form(hd, al_string_downcase(raw), args, istop, rem, flags);
          }
        }
      } else {
        return xa_fe_scan_loop(xa_chk_push_proper_exprs(expr, nullptr, rem), flags);
      }
    }
  }
}

/// Entry point executing the fused frontend validation and feature-flag scan (flag bit 16 allows host stash ops).
[[nodiscard]] AlVal xa_fe_scan_forms_opts(auto forms, auto allow_stash) {
  return xa_fe_scan_loop(
    xa_chk_push_exprs(forms, true, nullptr),
    (al_truthy(allow_stash) ? int64_t{16} : int64_t{0})
  );
}

/// Scans reversed top-level forms one by one in the exact order `xa-chk-push-exprs` pops them, recording which
/// individual forms set flag bit 1 (vector/f64 literal) so `xa-nvl-loop` skips all remaining forms.
[[nodiscard]] AlVal xa_fe_scan_rev_forms(auto rforms, auto base_flags, auto all_flags, auto tagged) {
  if (al_is_null(rforms)) {
    return al_cons(all_flags, tagged);
  } else {
    const auto f = al_head(rforms);
    const auto ff = xa_fe_scan_loop(al_list(al_cons(f, true)), base_flags);
    return xa_fe_scan_rev_forms(
      al_tail(rforms),
      base_flags,
      (all_flags | ff),
      al_cons(al_cons(f, (!((ff & int64_t{1}) == int64_t{0}))), tagged)
    );
  }
}

/// Rebuilds top-level forms from `(form . has-vec)` tags, normalizing only forms that flagged bit 1.
[[nodiscard]] AlVal xa_nvl_apply_tagged(auto tagged, auto acc) {
  if (al_is_null(tagged)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(tagged);
    const auto f = al_head(it);
    return xa_nvl_apply_tagged(
      al_tail(tagged),
      al_cons(al_if(al_truthy(al_tail(it)), [&]() { return xa_nvl_loop(al_list(al_cons(int64_t{1}, f)), nullptr); }, [&]() { return f; }), acc)
    );
  }
}

/// Frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding stdlib
/// and allowing host stash ops in trusted evaluator builds. A program the scan finds nothing to expand in still
/// runs the expansion when `xa-tr-needs-p` sees trait syntax or a binder taking the reserved `__xat_` namespace, so
/// Pass A's reserved-name check covers a program of plain `defun` / `defun-local` / `extern-c` forms too, and when
/// `xa-ref-needs-p` sees refinement syntax: a `defun`-only unit, or one whose modules a user-macro expansion already
/// flattened into `defun`s, skipped `xa-ref-desugar` and failed "Type i64 expects 0 type arguments" on valid specs.
[[nodiscard]] AlVal xa_prep_forms_opts(auto forms0, auto embed, auto allow_stash) {
  const auto proper_top = al_and(
    al_is_pair(forms0),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(forms0)),
        [&]() -> AlVal {
          return al_and((!al_is_sym(al_head(forms0))), [&]() -> AlVal { return xa_proper_list_p(forms0); });
        }
      );
    }
  );
  const auto sr = [&]() -> AlVal {
    if (al_truthy(proper_top)) {
      return xa_fe_scan_rev_forms(
        al_reverse(forms0),
        (al_truthy(allow_stash) ? int64_t{16} : int64_t{0}),
        (al_truthy(allow_stash) ? int64_t{16} : int64_t{0}),
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto flags = al_if(al_truthy(proper_top), [&]() { return al_head(sr); }, [&]() { return xa_fe_scan_forms_opts(forms0, allow_stash); });
  const auto forms = [&]() -> AlVal {
    if ((flags & int64_t{1}) == int64_t{0}) {
      return forms0;
    } else if (al_truthy(proper_top)) {
      return xa_nvl_apply_tagged(al_tail(sr), nullptr);
    } else {
      return xa_nvl_forms(forms0);
    }
  }();
  const auto hasmod = (!(al_equal((flags & int64_t{2}), int64_t{0})));
  const auto modded = al_if(al_truthy(hasmod), [&]() { return xa_expand_modules(forms); }, [&]() { return forms; });
  const auto expanded = [&]() -> AlVal {
    if (al_truthy(hasmod)) {
      return xa_expand_macros(modded);
    } else if (!(al_equal((flags & int64_t{4}), int64_t{0}))) {
      return xa_expand_macros_body(modded, int64_t{0});
    } else if (al_truthy(xa_tr_needs_p(modded))) {
      return xa_expand_macros_body(modded, int64_t{0});
    } else if (al_truthy(xa_ref_needs_p(modded))) {
      return xa_expand_macros_body(modded, int64_t{0});
    } else {
      return modded;
    }
  }();
  if (al_truthy(embed)) {
    return xa_prep_embed_std(expanded);
  } else {
    return xa_prep_check_reserved_std(expanded);
  }
}

/// Standard frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding the stdlib.
[[nodiscard]] AlVal xa_prep_forms_with(auto forms0, auto embed) {
  return xa_prep_forms_opts(forms0, embed, nullptr);
}

