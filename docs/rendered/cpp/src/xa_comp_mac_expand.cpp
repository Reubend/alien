// [Alien pure view (cpp) | 94 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_qq_eval(auto form, auto depth, auto kstk);
[[nodiscard]] AlVal xa_qq_cont(auto val, auto kstk);
[[nodiscard]] AlVal xa_qq_splice_chk(auto x);
[[nodiscard]] AlVal xa_mac_rw_eval(auto expr, auto kstk, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_rw_cont(auto val, auto kstk, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_rw_gen_defun(auto f, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_rw_ret_pred(auto hasret, auto rawret, auto stbl, auto gid);
[[nodiscard]] AlVal xa_mac_pat_syms_avl(auto stk, auto acc);
[[nodiscard]] AlVal xa_mac_expand_top_counted(auto forms, auto stbl, auto gid, auto acc, auto lim, auto cnt);
[[nodiscard]] AlVal xa_chk_bad_bind_p(auto s, auto allow_licm);
[[nodiscard]] AlVal xa_chk_internal_form_b(auto hd, auto hn, auto args, auto istop, auto rem, auto allow_stash);
[[nodiscard]] AlVal xa_check_internal_loop(auto stk, auto allow_stash);
[[nodiscard]] AlVal xa_chk_int_syms_loop(auto stk, auto allow_stash);

/// Tests whether a quasiquote-lowered expression is a compile-time constant eligible for `quote` folding.
[[nodiscard]] AlVal xa_qq_const_p(auto e) {
  return (al_is_null(e) ||
    al_eq(e, true) ||
    al_is_int(e) ||
    al_is_str(e) ||
    (al_is_pair(e) &&
      al_eq(al_head(e), al_sym("quote")) &&
      al_is_pair(al_tail(e)) &&
      al_is_null(al_tail(al_tail(e)))));
}

/// Extracts the runtime datum from a `quote` form or self-evaluating literal during quasiquote folding.
[[nodiscard]] AlVal xa_qq_const_val(auto e) {
  if (al_is_pair(e) && al_eq(al_head(e), al_sym("quote"))) {
    return al_nth(int64_t{1}, e);
  } else {
    return e;
  }
}

/// Smart quasiquote list constructor folding constant pairs into `quote` and coalescing into shadow-proof
/// `__xa_b_list` (<=64 args) or `__xa_b_append`.
[[nodiscard]] AlVal xa_qq_mk_cons(auto a, auto b) {
  if (al_truthy(xa_qq_const_p(a)) && al_truthy(xa_qq_const_p(b))) {
    return al_list(al_sym("quote"), al_cons(xa_qq_const_val(a), xa_qq_const_val(b)));
  } else if (al_is_null(b)) {
    return al_list(al_sym("__xa_b_list"), a);
  } else if (al_is_pair(b) &&
    al_eq(al_head(b), al_sym("__xa_b_list")) &&
    (xa_list_len(al_tail(b)) < int64_t{64})) {
    return al_cons(al_sym("__xa_b_list"), al_cons(a, al_tail(b)));
  } else if (al_is_pair(b) && al_eq(al_head(b), al_sym("__xa_b_list"))) {
    return al_list(al_sym("__xa_b_append"), al_list(al_sym("__xa_b_list"), a), b);
  } else if (al_is_pair(b) &&
    al_eq(al_head(b), al_sym("__xa_b_append")) &&
    al_is_pair(al_tail(b)) &&
    al_is_pair(al_tail(al_tail(b))) &&
    al_is_null(al_tail(al_tail(al_tail(b)))) &&
    al_is_pair(al_nth(int64_t{1}, b)) &&
    al_eq(al_head(al_nth(int64_t{1}, b)), al_sym("__xa_b_list"))) {
    if (xa_list_len(al_tail(al_nth(int64_t{1}, b))) < int64_t{64}) {
      return al_list(
        al_sym("__xa_b_append"),
        al_cons(al_sym("__xa_b_list"), al_cons(a, al_tail(al_nth(int64_t{1}, b)))),
        al_nth(int64_t{2}, b)
      );
    } else {
      return al_list(al_sym("__xa_b_append"), al_list(al_sym("__xa_b_list"), a), b);
    }
  } else if (al_is_pair(b) && al_eq(al_head(b), al_sym("__xa_b_append"))) {
    return al_list(al_sym("__xa_b_append"), al_list(al_sym("__xa_b_list"), a), b);
  } else if (al_is_pair(b) &&
    al_eq(al_head(b), al_sym("quote")) &&
    al_is_pair(al_tail(b)) &&
    al_is_null(al_tail(al_tail(b))) &&
    al_truthy(xa_asm_proper_list_p(al_nth(int64_t{1}, b)))) {
    return al_list(al_sym("__xa_b_append"), al_list(al_sym("__xa_b_list"), a), b);
  } else {
    return al_list(al_sym("__xa_b_cons"), a, b);
  }
}

/// Checks that `quasiquote`, `unquote`, or `unquote-splicing` carries exactly one operand.
[[nodiscard]] AlVal xa_qq_one_arg_p(auto tl) {
  return (al_is_pair(tl) && al_is_null(al_tail(tl)));
}

/// Converts a raw vector into a list of its elements for quasiquote lowering.
[[nodiscard]] AlVal xa_qq_vec_to_list(auto v, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xa_qq_vec_to_list(v, (i - int64_t{1}), al_cons(al_vec_ref(v, i), acc));
  }
}

/// Explicit-stack quasiquote element walker for `__xa_vec_lit` templates; handles depth-0 `,@` splicing
/// element-by-element without misinterpreting tail sublists as dotted unquote/quasiquote forms.
[[nodiscard]] AlVal xa_qq_vec_eval(auto elems, auto depth, auto kstk) {
  if (al_is_null(elems)) {
    return xa_qq_cont(nullptr, kstk);
  } else {
    const auto el = al_head(elems);
    const auto rest = al_tail(elems);
    if (al_equal(depth, int64_t{0}) &&
      al_is_pair(el) &&
      al_is_sym(al_head(el)) &&
      al_equal(al_string_downcase(al_str(al_head(el))), "unquote-splicing")) {
      if (al_is_null(xa_qq_one_arg_p(al_tail(el)))) {
        throw std::runtime_error(al_str("Malformed unquote-splicing: expects 1 argument"));
      } else {
        return xa_qq_vec_eval(
          rest,
          int64_t{0},
          al_cons(al_list(int64_t{2}, al_nth(int64_t{1}, el)), kstk)
        );
      }
    } else {
      return xa_qq_eval(el, depth, al_cons(al_list(int64_t{5}, rest, depth), kstk));
    }
  }
}

/// Explicit-stack quasiquote compiler tracking nesting depth and lowering `,`, `,@`, and `__xa_vec_lit` templates.
[[nodiscard]] AlVal xa_qq_eval(auto form, auto depth, auto kstk) {
  if (al_is_vec(form)) {
    return xa_qq_vec_eval(
      xa_qq_vec_to_list(form, (al_len(form) - int64_t{1}), nullptr),
      depth,
      al_cons(al_list(int64_t{4}, nullptr), kstk)
    );
  } else if (al_is_null(al_is_pair(form))) {
    const auto lit = al_if((al_is_null(form) || al_eq(form, true) || al_is_int(form) || al_is_str(form)), [&]() { return form; }, [&]() { return al_list(al_sym("quote"), form); });
    return xa_qq_cont(lit, kstk);
  } else {
    const auto hd = al_head(form);
    const auto tl = al_tail(form);
    if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
      if (al_is_null(xa_asm_proper_list_p(tl))) {
        throw std::runtime_error(al_str("Malformed vector literal"));
      } else {
        return xa_qq_vec_eval(tl, depth, al_cons(al_list(int64_t{4}, nullptr), kstk));
      }
    } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "unquote")) {
      if (al_is_null(xa_qq_one_arg_p(tl))) {
        throw std::runtime_error(al_str("Malformed unquote: expects 1 argument"));
      } else if (al_equal(depth, int64_t{0})) {
        return xa_qq_cont(al_head(tl), kstk);
      } else {
        return xa_qq_eval(
          al_head(tl),
          (depth - int64_t{1}),
          al_cons(al_list(int64_t{3}, al_sym("unquote")), kstk)
        );
      }
    } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) {
      if (al_is_null(xa_qq_one_arg_p(tl))) {
        throw std::runtime_error(al_str("Malformed unquote-splicing: expects 1 argument"));
      } else if (al_equal(depth, int64_t{0})) {
        throw std::runtime_error(al_str("unquote-splicing (,@) only valid inside list quasiquote"));
      } else {
        return xa_qq_eval(
          al_head(tl),
          (depth - int64_t{1}),
          al_cons(al_list(int64_t{3}, al_sym("unquote-splicing")), kstk)
        );
      }
    } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "quasiquote")) {
      if (al_is_null(xa_qq_one_arg_p(tl))) {
        throw std::runtime_error(al_str("Malformed quasiquote: expects 1 argument"));
      } else {
        return xa_qq_eval(
          al_head(tl),
          (depth + int64_t{1}),
          al_cons(al_list(int64_t{3}, al_sym("quasiquote")), kstk)
        );
      }
    } else if (al_equal(depth, int64_t{0}) &&
      al_is_pair(hd) &&
      al_is_sym(al_head(hd)) &&
      al_equal(al_string_downcase(al_str(al_head(hd))), "unquote-splicing")) {
      if (al_is_null(xa_qq_one_arg_p(al_tail(hd)))) {
        throw std::runtime_error(al_str("Malformed unquote-splicing: expects 1 argument"));
      } else {
        return xa_qq_eval(tl, int64_t{0}, al_cons(al_list(int64_t{2}, al_nth(int64_t{1}, hd)), kstk));
      }
    } else {
      return xa_qq_eval(hd, depth, al_cons(al_list(int64_t{0}, tl, depth), kstk));
    }
  }
}

/// Continuation handler for `xa-qq-eval` assembling folded cons/list/append trees, splice checks, and vector builds.
[[nodiscard]] AlVal xa_qq_cont(auto val, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      return xa_qq_eval(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_cons(al_list(int64_t{1}, val), rem)
      );
    } else if (al_equal(kind, int64_t{1})) {
      return xa_qq_cont(xa_qq_mk_cons(al_nth(int64_t{1}, fr), val), rem);
    } else if (al_equal(kind, int64_t{2})) {
      const auto spl = xa_qq_splice_chk(al_nth(int64_t{1}, fr));
      return xa_qq_cont(
        al_if(al_is_null(val), [&]() { return spl; }, [&]() { return al_list(al_sym("__xa_b_append"), spl, val); }),
        rem
      );
    } else if (al_equal(kind, int64_t{4})) {
      const auto vres = al_if(al_truthy(xa_qq_const_p(val)), [&]() { return al_cons(al_sym("__xa_vec_lit"), xa_qq_const_val(val)); }, [&]() { return al_list(al_sym("__xa_b_apply"), al_sym("__xa_b_vec"), val); });
      return xa_qq_cont(vres, rem);
    } else if (al_equal(kind, int64_t{5})) {
      return xa_qq_vec_eval(
        al_nth(int64_t{1}, fr),
        al_nth(int64_t{2}, fr),
        al_cons(al_list(int64_t{1}, val), rem)
      );
    } else {
      return xa_qq_cont(
        xa_qq_mk_cons(
          al_list(al_sym("quote"), al_nth(int64_t{1}, fr)),
          xa_qq_mk_cons(val, nullptr)
        ),
        rem
      );
    }
  }
}

/// run-time check of a ,@ operand: one non-allocating pass over the list (xa-std-proper-list-p), same error text as alien-eval
[[nodiscard]] AlVal xa_qq_splice_chk(auto x) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("__xa_qs"), x)),
    al_list(
      al_sym("if"),
      al_list(al_sym("xa-std-proper-list-p"), al_sym("__xa_qs")),
      al_sym("__xa_qs"),
      al_list(
        al_sym("__xa_b_error"),
        al_list(
          al_sym("__xa_b_cat"),
          "unquote-splicing: expected proper list, got ",
          al_list(al_sym("__xa_b_format-sexp"), al_sym("__xa_qs"))
        )
      )
    )
  );
}

/// Entry point validating 1-arg `quasiquote` and lowering its template via `xa-qq-eval`.
[[nodiscard]] AlVal xa_qq_expand_args(auto args) {
  if (al_is_null(xa_qq_one_arg_p(args))) {
    throw std::runtime_error(al_str("Malformed quasiquote: expects 1 argument"));
  } else {
    return xa_qq_eval(al_head(args), int64_t{0}, nullptr);
  }
}

/// Expands a `quasiquote` form, checks sandbox size limits, and recursively macro-expands the lowered AST.
[[nodiscard]] AlVal xa_mac_rw_qq(auto args, auto kstk, auto stbl, auto gid) {
  const auto form = xa_qq_expand_args(args);
  [[maybe_unused]] const auto _sbx = xa_mac_sbx_chk(form, stbl);
  return xa_mac_rw_eval(form, kstk, stbl, gid);
}

/// True when `x` is the symbol `map` (case-insensitive).
[[nodiscard]] AlVal xa_mac_sym_is_map_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), "map"));
}

/// True when a parameter list (`x`, `(x T ...)`, or dotted rest) binds the name `map`.
[[nodiscard]] AlVal xa_mac_params_bind_map_p(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_is_sym(ps)) {
    return xa_mac_sym_is_map_p(ps);
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto p = al_head(ps);
    return al_or(
      xa_mac_sym_is_map_p(p),
      [&]() -> AlVal {
        return al_and(al_is_pair(p), [&]() -> AlVal { return xa_mac_sym_is_map_p(al_head(p)); });
      }
    );
  }())) {
    return true;
  } else {
    return xa_mac_params_bind_map_p(al_tail(ps));
  }
}

/// True when any binding in a `let`/`let*`/`par-let` binding list binds `map`.
[[nodiscard]] AlVal xa_mac_bnds_bind_map_p(auto bs) {
  if (al_is_null(al_is_pair(bs))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto b = al_head(bs);
    return al_and(al_is_pair(b), [&]() -> AlVal { return xa_mac_sym_is_map_p(xa_mac_bnd_var(b)); });
  }())) {
    return true;
  } else {
    return xa_mac_bnds_bind_map_p(al_tail(bs));
  }
}

/// True when a `match`/`recv-match` pattern may bind `map` (plain binder or `:map` pun).
[[nodiscard]] AlVal xa_mac_pat_binds_map_p(auto pat) {
  return (!(al_is_null(xa_sb_has_p("map", xa_mac_pat_syms_avl(al_list(pat), nullptr)))));
}

/// True when any top-level definition in `forms` defines a bare function or global named `map`.
[[nodiscard]] AlVal xa_mac_forms_def_map_p(auto forms) {
  if (al_is_null(al_is_pair(forms))) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xa_str_in(
        al_string_downcase(al_str(al_head(f))),
        "def",
        "def-",
        "defun",
        "defun-local",
        "defvar"
      )) &&
      al_truthy(xa_mac_sym_is_map_p(xa_def_hdr_name(al_nth(int64_t{1}, f))))) {
      return true;
    } else {
      return xa_mac_forms_def_map_p(al_tail(forms));
    }
  }
}

/// Returns `(stbl' . kstk')`: when `cond-p` holds and `map` is not already shadowed in `stbl`, marks
/// `" ?map_shad"` and pushes a restore frame (`kind 13`) onto `kstk`.
[[nodiscard]] AlVal xa_mac_with_map_shad(auto cond_p, auto stbl, auto kstk) {
  if (al_truthy(cond_p) && al_is_null(xa_sb_get_val(" ?map_shad", stbl))) {
    return al_cons(xa_avl_put(" ?map_shad", true, stbl), al_cons(al_list(int64_t{13}, stbl), kstk));
  } else {
    return al_cons(stbl, kstk);
  }
}

/// Main explicit-stack macro-expansion evaluator dispatching special forms, `match`, `recv-match`,
/// `par-let`, `->>`, and `map`.
[[nodiscard]] AlVal xa_mac_rw_eval(auto expr, auto kstk, auto stbl, auto gid) {
  if (al_is_null(al_is_pair(expr))) {
    return xa_mac_rw_cont(expr, kstk, stbl, gid);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_is_null(al_is_sym(hd))) {
      return xa_mac_rw_list(expr, kstk, stbl, gid);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_mac_rw_cont(expr, kstk, stbl, gid);
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        return xa_mac_rw_let(hd, args, kstk, stbl, gid);
      } else if (al_equal(hn, "par-let")) {
        return xa_mac_rw_par_let(args, kstk, stbl, gid);
      } else if (al_equal(hn, "future")) {
        return xa_mac_rw_future(args, kstk, stbl, gid);
      } else if (al_equal(hn, "->>")) {
        return xa_mac_rw_thread(args, kstk, stbl, gid);
      } else if (al_equal(hn, "quasiquote")) {
        return xa_mac_rw_qq(args, kstk, stbl, gid);
      } else if (al_equal(hn, "unquote")) {
        throw std::runtime_error(al_str("Syntax error: unquote outside quasiquote"));
      } else if (al_equal(hn, "unquote-splicing")) {
        throw std::runtime_error(al_str("Syntax error: unquote-splicing outside quasiquote"));
      } else if (al_equal(hn, "cond")) {
        return xa_mac_rw_cond(hd, args, kstk, stbl, gid);
      } else if (al_equal(hn, "lambda")) {
        const auto lh = xa_parse_lambda_hdr(args);
        const auto pfx = al_if(al_truthy(al_nth(int64_t{2}, lh)), [&]() { return al_list(hd, al_nth(int64_t{0}, lh), al_sym("->"), al_nth(int64_t{3}, lh)); }, [&]() { return al_list(hd, al_nth(int64_t{0}, lh)); });
        const auto sc = xa_mac_with_map_shad(
          xa_mac_params_bind_map_p(al_nth(int64_t{0}, lh)),
          stbl,
          al_cons(al_list(int64_t{1}, pfx), kstk)
        );
        return xa_mac_rw_list(al_nth(int64_t{4}, lh), al_tail(sc), al_head(sc), gid);
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        const auto nhd = al_if(al_equal(hn, "bind"), [&]() { return al_sym("mv-let"); }, [&]() { return hd; });
        if (al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          al_truthy(xa_mac_params_bind_map_p(al_head(args)))) {
          return xa_mac_rw_eval(
            al_nth(int64_t{1}, args),
            al_cons(al_list(int64_t{14}, nhd, al_head(args), al_tail(al_tail(args))), kstk),
            stbl,
            gid
          );
        } else {
          return xa_mac_rw_list(
            al_tail(args),
            al_cons(al_list(int64_t{1}, al_list(nhd, al_head(args))), kstk),
            stbl,
            gid
          );
        }
      } else if (al_equal(hn, "__xa_setq")) {
        return xa_mac_rw_list(
          al_tail(args),
          al_cons(al_list(int64_t{1}, al_list(hd, al_head(args))), kstk),
          stbl,
          gid
        );
      } else if (al_equal(hn, "case")) {
        return xa_mac_rw_eval(
          al_head(args),
          al_cons(al_list(int64_t{5}, hd, al_tail(args)), kstk),
          stbl,
          gid
        );
      } else if (al_equal(hn, "match")) {
        return xa_mac_rw_eval(
          al_head(args),
          al_cons(al_list(int64_t{6}, al_tail(args)), kstk),
          stbl,
          gid
        );
      } else if (al_truthy(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))) {
        const auto bf = xa_mpat_binding_form(hn, args, gid);
        return xa_mac_rw_eval(al_head(bf), kstk, stbl, al_tail(bf));
      } else if (al_equal(hn, "recv-match")) {
        const auto parsed = xa_mac_parse_recv_raw(args, nullptr, nullptr, nullptr);
        return xa_mac_rw_clauses_mode(
          xa_mac_recv_to_clauses(parsed),
          true,
          al_cons(al_list(int64_t{9}), kstk),
          stbl,
          gid
        );
      } else if (al_equal(hn, "map") &&
        al_truthy(xa_mac_even_len_p(args)) &&
        al_is_null(xa_sb_get_val(" ?map_shad", stbl))) {
        if (al_is_null(args)) {
          return xa_mac_rw_cont(al_list(al_sym("__xa_b_make-map")), kstk, stbl, gid);
        } else {
          return xa_mac_rw_list(args, al_cons(al_list(int64_t{8}), kstk), stbl, gid);
        }
      } else {
        return xa_mac_rw_list(args, al_cons(al_list(int64_t{1}, al_list(hd)), kstk), stbl, gid);
      }
    }
  }
}

/// Continuation machine for `xa-mac-rw-eval` rebuilding rewritten forms, `__xa_uniq` tags, match trees, and
/// parallel thunks.
[[nodiscard]] AlVal xa_mac_rw_cont(auto val, auto kstk, auto stbl, auto gid) {
  if (al_is_null(kstk)) {
    return al_cons(val, gid);
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mac_rw_cont(al_reverse(ndone), rem, stbl, gid);
      } else {
        return xa_mac_rw_eval(
          al_head(todo),
          al_cons(al_list(int64_t{0}, ndone, al_tail(todo)), rem),
          stbl,
          gid
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      return xa_mac_rw_cont(xa_append_fast(al_nth(int64_t{1}, fr), val), rem, stbl, gid);
    } else if (al_equal(kind, int64_t{2})) {
      const auto hd = al_nth(int64_t{1}, fr);
      const auto tinfo = al_nth(int64_t{6}, fr);
      const auto bval = [&]() -> AlVal {
        if (al_is_null(tinfo)) {
          return val;
        } else {
          return al_list(
            al_sym("__xa_uniq"),
            al_head(tinfo),
            val,
            al_list(al_sym("quote"), al_tail(tinfo))
          );
        }
      }();
      const auto ndone = al_cons(al_list(al_nth(int64_t{5}, fr), bval), al_nth(int64_t{2}, fr));
      const auto btodo = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      const auto is_star = al_equal(al_string_downcase(al_str(hd)), "let*");
      if (al_is_null(btodo)) {
        const auto sc = xa_mac_with_map_shad(
          al_if(al_truthy(is_star), [&]() { return xa_mac_sym_is_map_p(al_nth(int64_t{5}, fr)); }, [&]() { return xa_mac_bnds_bind_map_p(ndone); }),
          stbl,
          al_cons(al_list(int64_t{1}, al_list(hd, al_reverse(ndone))), rem)
        );
        return xa_mac_rw_list(body, al_tail(sc), al_head(sc), gid);
      } else {
        const auto bn = al_head(btodo);
        const auto sc = xa_mac_with_map_shad(
          al_and(is_star, [&]() -> AlVal { return xa_mac_sym_is_map_p(al_nth(int64_t{5}, fr)); }),
          stbl,
          rem
        );
        return xa_mac_rw_eval(
          al_nth(int64_t{1}, bn),
          al_cons(al_list(
            int64_t{2},
            hd,
            ndone,
            al_tail(btodo),
            body,
            xa_mac_bnd_var(bn),
            xa_mac_rw_bnd_type_in(bn, al_head(sc))
          ), al_tail(sc)),
          al_head(sc),
          gid
        );
      }
    } else if (al_equal(kind, int64_t{3})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      if (al_is_null(todo)) {
        return xa_mac_rw_cont(al_reverse(ndone), rem, stbl, gid);
      } else {
        return xa_mac_rw_list(
          al_head(todo),
          al_cons(al_list(int64_t{3}, ndone, al_tail(todo)), rem),
          stbl,
          gid
        );
      }
    } else if (al_equal(kind, int64_t{4})) {
      const auto ncl = al_cons(al_nth(int64_t{3}, fr), val);
      const auto ndone = al_cons(ncl, al_nth(int64_t{1}, fr));
      const auto todo = al_nth(int64_t{2}, fr);
      const auto pat_p = xa_nth_safe(int64_t{4}, fr);
      if (al_is_null(todo)) {
        return xa_mac_rw_cont(al_reverse(ndone), rem, stbl, gid);
      } else {
        const auto nxt = al_head(todo);
        const auto k1 = al_cons(al_list(int64_t{4}, ndone, al_tail(todo), al_head(nxt), pat_p), rem);
        const auto sc = xa_mac_with_map_shad(
          al_and(pat_p, [&]() -> AlVal { return xa_mac_pat_binds_map_p(al_head(nxt)); }),
          stbl,
          k1
        );
        return xa_mac_rw_list(al_tail(nxt), al_tail(sc), al_head(sc), gid);
      }
    } else if (al_equal(kind, int64_t{5})) {
      return xa_mac_rw_clauses(
        al_nth(int64_t{2}, fr),
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), val)), rem),
        stbl,
        gid
      );
    } else if (al_equal(kind, int64_t{6})) {
      return xa_mac_rw_clauses_mode(
        al_nth(int64_t{1}, fr),
        true,
        al_cons(al_list(int64_t{7}, val), rem),
        stbl,
        gid
      );
    } else if (al_equal(kind, int64_t{7})) {
      const auto mr = xa_mac_expand_match(al_nth(int64_t{1}, fr), val, stbl, gid);
      return xa_mac_rw_cont(al_head(mr), rem, stbl, al_tail(mr));
    } else if (al_equal(kind, int64_t{8})) {
      return xa_mac_rw_cont(
        xa_mac_build_map_put(val, al_list(al_sym("__xa_b_make-map"))),
        rem,
        stbl,
        gid
      );
    } else if (al_equal(kind, int64_t{9})) {
      const auto mr = xa_mac_expand_recv_match(val, stbl, gid);
      return xa_mac_rw_cont(al_head(mr), rem, stbl, al_tail(mr));
    } else if (al_equal(kind, int64_t{10})) {
      const auto form = al_list(al_sym("__xa_future"), al_list(al_sym("lambda"), nullptr, val));
      [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(form, stbl);
      return xa_mac_rw_cont(form, rem, stbl, gid);
    } else if (al_equal(kind, int64_t{11})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto btodo = al_nth(int64_t{2}, fr);
      const auto lhss = al_nth(int64_t{3}, fr);
      const auto body = al_nth(int64_t{4}, fr);
      if (al_is_null(btodo)) {
        const auto sc = xa_mac_with_map_shad(
          xa_mac_params_bind_map_p(lhss),
          stbl,
          al_cons(al_list(int64_t{12}, al_reverse(lhss), al_reverse(ndone)), rem)
        );
        return xa_mac_rw_list(body, al_tail(sc), al_head(sc), gid);
      } else {
        const auto bn = al_head(btodo);
        return xa_mac_rw_eval(
          al_nth(int64_t{1}, bn),
          al_cons(al_list(int64_t{11}, ndone, al_tail(btodo), al_cons(al_head(bn), lhss), body), rem),
          stbl,
          gid
        );
      }
    } else if (al_equal(kind, int64_t{13})) {
      return xa_mac_rw_cont(val, rem, al_nth(int64_t{1}, fr), gid);
    } else if (al_equal(kind, int64_t{14})) {
      const auto sc = xa_mac_with_map_shad(
        true,
        stbl,
        al_cons(al_list(int64_t{1}, al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), val)), rem)
      );
      return xa_mac_rw_list(al_nth(int64_t{3}, fr), al_tail(sc), al_head(sc), gid);
    } else {
      const auto lhss = al_nth(int64_t{1}, fr);
      const auto vals = al_nth(int64_t{2}, fr);
      if (al_is_null(lhss)) {
        const auto form = al_cons(al_sym("let"), al_cons(nullptr, val));
        [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(form, stbl);
        return xa_mac_rw_cont(form, rem, stbl, gid);
      } else {
        const auto gs = xa_mac_gensym_pfx("__pl_", gid);
        const auto gsym = al_head(gs);
        const auto gid1 = al_tail(gs);
        const auto thunks = xa_mac_par_build_thunks(lhss, vals, stbl, nullptr);
        const auto extbnds = xa_mac_par_build_extracts(lhss, gsym, int64_t{0}, stbl, nullptr);
        const auto inner = al_cons(al_sym("let"), al_cons(extbnds, val));
        const auto form = al_list(
          al_sym("let"),
          al_list(al_list(gsym, al_list(al_sym("__xa_par_run"), al_cons(al_sym("__xa_par_vec"), thunks)))),
          inner
        );
        [[maybe_unused]] const auto _chk = xa_mac_sbx_chk(form, stbl);
        return xa_mac_rw_cont(form, rem, stbl, gid1);
      }
    }
  }
}

/// Macro-expands any refinement predicate expressions attached to typed `defun` parameters.
[[nodiscard]] AlVal xa_mac_rw_param_preds(auto ps, auto stbl, auto gid, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(al_reverse(acc), gid);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) && al_is_pair(al_tail(p)) && al_is_pair(al_tail(al_tail(p)))) {
      const auto pred = al_nth(int64_t{2}, p);
      if (al_truthy(xa_mac_has_match_loop(al_list(pred)))) {
        const auto rw = xa_mac_rw_eval(pred, nullptr, stbl, gid);
        return xa_mac_rw_param_preds(
          al_tail(ps),
          stbl,
          al_tail(rw),
          al_cons(al_list(al_nth(int64_t{0}, p), al_nth(int64_t{1}, p), al_head(rw)), acc)
        );
      } else {
        return xa_mac_rw_param_preds(al_tail(ps), stbl, gid, al_cons(p, acc));
      }
    } else {
      return xa_mac_rw_param_preds(al_tail(ps), stbl, gid, al_cons(p, acc));
    }
  }
}

/// Macro-expands the parameter and return refinement predicates of the helpers a `struct` / `data` expansion just
/// emitted, the forms of `nacc` ahead of `prev`, as the definition arm does for a written `def`. A field invariant
/// holding a typed `let`, `bind`, `match` or other sugar reached the generated constructor, accessor and updater
/// contracts raw, and `-O2` rejected them ("Malformed let form"). Returns `(forms . gid)`.
[[nodiscard]] AlVal xa_mac_rw_gen_preds(auto nacc, auto prev, auto stbl, auto gid, auto racc) {
  if (al_eq(nacc, prev) || al_is_null(al_is_pair(nacc))) {
    return al_cons(xa_rev_prepend(racc, nacc), gid);
  } else {
    const auto r = xa_mac_rw_gen_defun(al_head(nacc), stbl, gid);
    return xa_mac_rw_gen_preds(al_tail(nacc), prev, stbl, al_tail(r), al_cons(al_head(r), racc));
  }
}

/// One generated helper `(defun hdr params -> ret body)` with its parameter and return predicates macro-expanded under
/// the helper's own type parameters, or the form itself when none needs it. Returns `(form . gid)`.
[[nodiscard]] AlVal xa_mac_rw_gen_defun(auto f, auto stbl, auto gid) {
  if (al_is_null((al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_str(al_head(f)), "defun") &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f)))))) {
    return al_cons(f, gid);
  } else {
    const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
    const auto hasret = al_nth(int64_t{0}, sig);
    if (al_is_null(xa_mac_params_need_p(al_nth(int64_t{2}, f))) &&
      al_is_null(xa_mac_ret_needs_p(hasret, al_nth(int64_t{1}, sig)))) {
      return al_cons(f, gid);
    } else {
      const auto hdr = al_nth(int64_t{1}, f);
      const auto tps = al_if(al_is_pair(hdr), [&]() { return al_nth(int64_t{2}, xa_parse_fn_hdr(hdr, "Function error")); }, [&]() { return nullptr; });
      const auto fnstbl = al_if(al_is_pair(hdr), [&]() { return xa_avl_put("__fn_tparams", xa_str_list_to_avl(tps, nullptr), stbl); }, [&]() { return stbl; });
      const auto rwp = xa_mac_rw_param_preds(al_nth(int64_t{2}, f), fnstbl, gid, nullptr);
      const auto rwr = xa_mac_rw_ret_pred(hasret, al_nth(int64_t{1}, sig), fnstbl, al_tail(rwp));
      const auto withcap = al_if(al_truthy(al_nth(int64_t{2}, sig)), [&]() { return al_cons(al_nth(int64_t{3}, sig), al_nth(int64_t{4}, sig)); }, [&]() { return al_nth(int64_t{4}, sig); });
      const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(al_head(rwr), withcap)); }, [&]() { return withcap; });
      return al_cons(al_cons(al_head(f), al_cons(hdr, al_cons(al_head(rwp), nrest))), al_tail(rwr));
    }
  }
}

/// Macro-expands an optional return-type refinement predicate while leaving plain/generic return types untouched.
[[nodiscard]] AlVal xa_mac_rw_ret_pred(auto hasret, auto rawret, auto stbl, auto gid) {
  if (al_is_null(hasret)) {
    return al_cons(rawret, gid);
  } else {
    const auto fntp = [&]() -> AlVal {
      if (al_is_null(stbl)) {
        return nullptr;
      } else {
        const auto h = xa_avl_get("__fn_tparams", stbl);
        if (al_is_null(h)) {
          return nullptr;
        } else {
          return al_tail(h);
        }
      }
    }();
    const auto sp = xa_split_ret_refinement_tp(rawret, stbl, nullptr, fntp);
    if (al_is_null(al_tail(sp))) {
      return al_cons(rawret, gid);
    } else if (al_truthy(xa_mac_has_match_loop(al_list(al_tail(sp))))) {
      const auto rw = xa_mac_rw_eval(al_tail(sp), nullptr, stbl, gid);
      return al_cons(al_list(al_head(sp), al_head(rw)), al_tail(rw));
    } else {
      return al_cons(rawret, gid);
    }
  }
}

/// Adds the names bound by a parameter list (bare symbols and `(name T ...)` entries) to an AVL set.
[[nodiscard]] AlVal xa_mac_param_names_avl(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    if (al_is_sym(ps) && (!al_is_null(ps))) {
      return xa_avl_put(al_string_downcase(al_str(ps)), true, acc);
    } else {
      return acc;
    }
  } else {
    const auto p = al_head(ps);
    return xa_mac_param_names_avl(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_sym(p) && (!al_is_null(p))) {
          return xa_avl_put(al_string_downcase(al_str(p)), true, acc);
        } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return xa_avl_put(al_string_downcase(al_str(al_head(p))), true, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Adds the binder names of a `let`/`let*`/`par-let` binding list (plain or typed binders) to an AVL set.
[[nodiscard]] AlVal xa_mac_bnd_names_avl(auto bnds, auto acc) {
  if (al_is_null(al_is_pair(bnds))) {
    return acc;
  } else {
    const auto b = al_head(bnds);
    const auto v = [&]() -> AlVal {
      if (al_is_sym(b)) {
        return b;
      } else if (al_is_pair(b)) {
        return xa_mac_bnd_var(b);
      } else {
        return nullptr;
      }
    }();
    return xa_mac_bnd_names_avl(
      al_tail(bnds),
      al_if((al_is_sym(v) && (!al_is_null(v))), [&]() { return xa_avl_put(al_string_downcase(al_str(v)), true, acc); }, [&]() { return acc; })
    );
  }
}

/// Adds every symbol of a pattern (any of them may be a pattern variable, including `:kw` puns) to an AVL set.
[[nodiscard]] AlVal xa_mac_pat_syms_avl(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto p = al_head(stk);
    if (al_is_pair(p)) {
      return xa_mac_pat_syms_avl(al_cons(al_head(p), al_cons(al_tail(p), al_tail(stk))), acc);
    } else if (al_is_sym(p) && (!al_is_null(p))) {
      const auto s = al_string_downcase(al_str(p));
      const auto acc1 = xa_avl_put(s, true, acc);
      const auto acc2 = al_if(((al_len(s) >= int64_t{2}) && al_equal(al_at_c<0>(s), int64_t{58})), [&]() { return xa_avl_put(al_sub(s, int64_t{1}, al_len(s)), true, acc1); }, [&]() { return acc1; });
      return xa_mac_pat_syms_avl(al_tail(stk), acc2);
    } else {
      return xa_mac_pat_syms_avl(al_tail(stk), acc);
    }
  }
}

/// Adds the pattern symbols of every `match`/`recv-match` clause to an AVL set.
[[nodiscard]] AlVal xa_mac_cls_pat_syms_avl(auto cls, auto acc) {
  if (al_is_null(al_is_pair(cls))) {
    return acc;
  } else if (al_is_pair(al_head(cls))) {
    return xa_mac_cls_pat_syms_avl(
      al_tail(cls),
      xa_mac_pat_syms_avl(al_list(al_head(al_head(cls))), acc)
    );
  } else {
    return xa_mac_cls_pat_syms_avl(al_tail(cls), acc);
  }
}

/// Explicit-stack scan collecting every name a definition body may rebind or assign: let/lambda/bind binders,
/// nested definition names and parameters, match/recv-match pattern symbols, and setq/defvar targets.
[[nodiscard]] AlVal xa_mac_body_binders(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(al_is_pair(e))) {
      return xa_mac_body_binders(rem, acc);
    } else {
      const auto hd = al_head(e);
      const auto args = al_tail(e);
      const auto hn = al_if((al_is_sym(hd) && (!al_is_null(hd))), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xa_mac_body_binders(rem, acc);
      } else {
        const auto nacc = [&]() -> AlVal {
          if (al_is_null(al_is_pair(args))) {
            return acc;
          } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
            return xa_mac_bnd_names_avl(al_head(args), acc);
          } else if (al_equal(hn, "lambda") || al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
            return xa_mac_param_names_avl(al_head(args), acc);
          } else if (al_equal(hn, "def") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun-local") ||
            al_equal(hn, "defmacro")) {
            return xa_mac_param_names_avl(
              al_if(al_is_pair(al_tail(args)), [&]() { return al_nth(int64_t{1}, args); }, [&]() { return nullptr; }),
              xa_mac_param_names_avl(al_list(al_head(args)), acc)
            );
          } else if (al_equal(hn, "setq") || al_equal(hn, "__xa_setq") || al_equal(hn, "defvar")) {
            return xa_mac_param_names_avl(al_list(al_head(args)), acc);
          } else if (al_equal(hn, "if-some") ||
            al_equal(hn, "when-some") ||
            al_equal(hn, "if-match") ||
            al_equal(hn, "when-match") ||
            al_equal(hn, "for") ||
            al_equal(hn, "dotimes") ||
            al_equal(hn, "dolist")) {
            return xa_mac_pat_syms_avl(al_list(al_head(args)), acc);
          } else if (al_equal(hn, "match")) {
            return xa_mac_cls_pat_syms_avl(al_tail(args), acc);
          } else if (al_equal(hn, "recv-match")) {
            return xa_mac_cls_pat_syms_avl(args, acc);
          } else {
            return acc;
          }
        }();
        return xa_mac_body_binders(xa_ffi_push_any(e, rem), nacc);
      }
    }
  }
}

/// Collects `name -> raw type` for the typed parameters `(name T ...)` that the body never rebinds.
[[nodiscard]] AlVal xa_mac_typed_params(auto params, auto rebound, auto acc) {
  if (al_is_null(al_is_pair(params))) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto nacc = [&]() -> AlVal {
      if (al_is_pair(p) &&
        al_is_sym(al_head(p)) &&
        (!al_is_null(al_head(p))) &&
        al_is_pair(al_tail(p)) &&
        al_is_null(xa_sb_has_p(al_string_downcase(al_str(al_head(p))), rebound))) {
        return xa_avl_put(al_string_downcase(al_str(al_head(p))), al_nth(int64_t{1}, p), acc);
      } else {
        return acc;
      }
    }();
    return xa_mac_typed_params(al_tail(params), rebound, nacc);
  }
}

/// Scopes a definition body's macro table with typed parameters that are never rebound. Untyped definitions
/// cannot contribute an ADT type argument, so they do not need a whole-body binder scan.
[[nodiscard]] AlVal xa_mac_def_scope_stbl(auto params, auto body, auto stbl) {
  const auto typed = xa_mac_typed_params(params, nullptr, nullptr);
  const auto scoped = [&]() -> AlVal {
    if (al_is_null(typed)) {
      return nullptr;
    } else {
      const auto rebound = xa_mac_body_binders(body, nullptr);
      if (al_is_null(rebound)) {
        return typed;
      } else {
        return xa_mac_typed_params(params, rebound, nullptr);
      }
    }
  }();
  return xa_avl_put(" ?mtparams", scoped, stbl);
}

/// Count only the new output spine cells and their forms. Its unchanged suffix is already counted.
[[nodiscard]] AlVal xa_mac_top_count_new(auto acc, auto prev, auto cnt, auto lim) {
  if (cnt > lim) {
    throw std::runtime_error(al_str("Sandbox error: expanded expression too large"));
  } else if (al_eq(acc, prev)) {
    return cnt;
  } else {
    return xa_mac_top_count_new(
      al_tail(acc),
      prev,
      xa_mac_count_nodes_spine(al_head(acc), nullptr, (cnt + int64_t{1}), lim),
      lim
    );
  }
}

/// Scopes `stbl` with `__fn_tparams` when a `__xa_mod_top` form wraps a generic `def`/`defun`, so `let` binder
/// validation inside module-scoped generics sees the function's type parameters.
[[nodiscard]] AlVal xa_mac_mod_top_stbl(auto inner, auto stbl) {
  if (al_is_pair(inner) &&
    al_is_sym(al_head(inner)) &&
    al_is_pair(al_tail(inner)) &&
    al_is_pair(al_nth(int64_t{1}, inner)) &&
    al_truthy(xa_str_in(
      al_string_downcase(al_str(al_head(inner))),
      "def",
      "def-",
      "defun",
      "defun-local"
    ))) {
    const auto hi = xa_parse_fn_hdr(al_nth(int64_t{1}, inner), "Function error");
    return xa_avl_put("__fn_tparams", xa_str_list_to_avl(al_nth(int64_t{2}, hi), nullptr), stbl);
  } else {
    return stbl;
  }
}

/// Check the size of newly emitted forms before expanding the next top-level form.
[[nodiscard]] AlVal xa_mac_top_next(auto forms, auto stbl, auto gid, auto acc, auto prev, auto lim, auto cnt) {
  const auto n = al_if(al_is_null(lim), [&]() { return cnt; }, [&]() { return xa_mac_top_count_new(acc, prev, cnt, lim); });
  return xa_mac_expand_top_counted(forms, stbl, gid, acc, lim, n);
}

/// Iterate the top-level expansion, retaining the sandbox node count across steps.
[[nodiscard]] AlVal xa_mac_expand_top_counted(auto forms, auto stbl, auto gid, auto acc, auto lim, auto cnt) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      const auto hn = al_str(al_head(f));
      if (al_truthy(xa_nt_carrier_p(f))) {
        const auto r = xa_mac_rw_gen_preds(xa_nt_expand_decl(f, stbl, acc), acc, stbl, gid, nullptr);
        return xa_mac_top_next(rem, stbl, al_tail(r), al_head(r), acc, lim, cnt);
      } else if (al_equal(hn, "defstruct") || al_equal(hn, "struct")) {
        const auto r = xa_mac_rw_gen_preds(xa_mac_expand_defstruct(f, stbl, acc), acc, stbl, gid, nullptr);
        return xa_mac_top_next(rem, stbl, al_tail(r), al_head(r), acc, lim, cnt);
      } else if (al_equal(hn, "data")) {
        const auto r = xa_mac_rw_gen_preds(xa_mac_expand_data(f, stbl, acc), acc, stbl, gid, nullptr);
        return xa_mac_top_next(rem, stbl, al_tail(r), al_head(r), acc, lim, cnt);
      } else if (al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "__xa_mod_priv_meta") ||
        al_equal(hn, "__xa_struct_meta") ||
        al_equal(hn, "__xa_data_meta") ||
        al_equal(hn, "__xa_type_meta") ||
        al_equal(hn, "__xa_newtype_meta")) {
        return xa_mac_top_next(rem, stbl, gid, al_cons(f, acc), acc, lim, cnt);
      } else if (al_equal(hn, "__xa_mod_top")) {
        const auto inner = al_nth(int64_t{2}, f);
        if (al_is_null(xa_mac_has_match_loop(al_list(inner)))) {
          return xa_mac_top_next(rem, stbl, gid, al_cons(f, acc), acc, lim, cnt);
        } else {
          const auto rw = xa_mac_rw_eval(inner, nullptr, xa_mac_mod_top_stbl(inner, stbl), gid);
          return xa_mac_top_next(
            rem,
            stbl,
            al_tail(rw),
            al_cons(al_list(al_sym("__xa_mod_top"), al_nth(int64_t{1}, f), al_head(rw)), acc),
            acc,
            lim,
            cnt
          );
        }
      } else if (al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-")) {
        const auto normhd = ((al_equal(hn, "def") || al_equal(hn, "defun")) ? al_sym("defun") : al_sym("defun-local"));
        const auto hdr = al_nth(int64_t{1}, f);
        const auto fnstbl = [&]() -> AlVal {
          if (al_is_pair(hdr)) {
            const auto hi = xa_parse_fn_hdr(hdr, "Function error");
            return xa_avl_put("__fn_tparams", xa_str_list_to_avl(al_nth(int64_t{2}, hi), nullptr), stbl);
          } else {
            return stbl;
          }
        }();
        const auto sig = xa_split_defun_sig(al_tail(al_tail(al_tail(f))));
        const auto hasret = al_nth(int64_t{0}, sig);
        const auto rawret = al_nth(int64_t{1}, sig);
        const auto hascap = al_nth(int64_t{2}, sig);
        const auto rawcap = al_nth(int64_t{3}, sig);
        const auto body = al_nth(int64_t{4}, sig);
        const auto body_needs = xa_mac_has_match_loop(body);
        if (al_is_null(body_needs) &&
          al_is_null(xa_mac_params_need_p(al_nth(int64_t{2}, f))) &&
          al_is_null(xa_mac_ret_needs_p(hasret, rawret))) {
          const auto nf = al_if((al_equal(hn, "def") || al_equal(hn, "def-")), [&]() { return al_cons(normhd, al_tail(f)); }, [&]() { return f; });
          return xa_mac_top_next(rem, stbl, gid, al_cons(nf, acc), acc, lim, cnt);
        } else {
          const auto rwp = xa_mac_rw_param_preds(al_nth(int64_t{2}, f), fnstbl, gid, nullptr);
          const auto rwr = xa_mac_rw_ret_pred(hasret, rawret, fnstbl, al_tail(rwp));
          const auto body_stbl = [&]() -> AlVal {
            const auto s0 = xa_mac_def_scope_stbl(al_nth(int64_t{2}, f), body, fnstbl);
            if (al_truthy(xa_mac_params_bind_map_p(al_nth(int64_t{2}, f))) &&
              al_is_null(xa_sb_get_val(" ?map_shad", s0))) {
              return xa_avl_put(" ?map_shad", true, s0);
            } else {
              return s0;
            }
          }();
          const auto rw = al_if(al_truthy(body_needs), [&]() { return xa_mac_rw_list(body, nullptr, body_stbl, al_tail(rwr)); }, [&]() { return al_cons(body, al_tail(rwr)); });
          const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, al_head(rw)); }, [&]() { return al_head(rw); });
          const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(al_head(rwr), withcap)); }, [&]() { return withcap; });
          const auto nf = al_cons(normhd, al_cons(hdr, al_cons(al_head(rwp), nrest)));
          return xa_mac_top_next(rem, stbl, al_tail(rw), al_cons(nf, acc), acc, lim, cnt);
        }
      } else if (al_is_null(xa_mac_has_match_loop(al_list(f)))) {
        return xa_mac_top_next(rem, stbl, gid, al_cons(f, acc), acc, lim, cnt);
      } else {
        const auto rw = xa_mac_rw_eval(f, nullptr, stbl, gid);
        return xa_mac_top_next(rem, stbl, al_tail(rw), al_cons(al_head(rw), acc), acc, lim, cnt);
      }
    } else if (al_is_null(xa_mac_has_match_loop(al_list(f)))) {
      return xa_mac_top_next(rem, stbl, gid, al_cons(f, acc), acc, lim, cnt);
    } else {
      const auto rw = xa_mac_rw_eval(f, nullptr, stbl, gid);
      return xa_mac_top_next(rem, stbl, al_tail(rw), al_cons(al_head(rw), acc), acc, lim, cnt);
    }
  }
}

/// Lower top-level sugar and enforce the same size bound after each step, without rescanning prior output.
[[nodiscard]] AlVal xa_mac_expand_top_loop(auto forms, auto stbl, auto gid, auto acc) {
  const auto stbl1 = al_if((al_truthy(xa_mac_forms_def_map_p(forms)) && al_is_null(xa_sb_get_val(" ?map_shad", stbl))), [&]() { return xa_avl_put(" ?map_shad", true, stbl); }, [&]() { return stbl; });
  const auto hit = xa_avl_get("__sbx_nodelim", stbl1);
  const auto lim = al_tail(hit);
  const auto cnt = al_if(al_is_null(hit), [&]() { return int64_t{0}; }, [&]() { return xa_mac_count_nodes_spine(acc, nullptr, int64_t{0}, lim); });
  if (al_truthy(hit) && (cnt > lim)) {
    throw std::runtime_error(al_str("Sandbox error: expanded expression too large"));
  } else {
    return xa_mac_expand_top_counted(forms, stbl1, gid, acc, lim, cnt);
  }
}

/// Whitelist of compiler-synthesized `__xa_*` internal ops forbidden in raw user source code.
[[nodiscard]] AlVal xa_internal_op_name_p(auto hn) {
  return xa_str_in(
    hn,
    "__xa_raw_f64_struct",
    "__xa_raw_f64_ref",
    "__xa_raw_i64_struct",
    "__xa_raw_i64_ref",
    "__xa_raw_f64_struct_p",
    "__xa_raw_i64_struct_p",
    "__xa_plain_vec_p",
    "__xa_lam_ret",
    "__xa_recv_stash_take",
    "__xa_recv_stash_put",
    "__xa_recv_deadline",
    "__xa_recv_mbox_raw",
    "__xa_uniq",
    "__xa_while",
    "__xa_setq",
    "__xa_str_range_to_sym",
    "__xa_map_get_str_range",
    "__xa_mod_priv_meta",
    "__xa_mod_meta",
    "__xa_mod_top",
    "__xa_contract_fail",
    "__xa_contract_nonnegative",
    "__xa_contract_assert",
    "__xa_contract_check",
    "__xa_str_range_eq",
    "__xa_str_range_to_str",
    "__xa_slice_chk",
    "__xa_struct_meta",
    "__xa_data_meta",
    "__xa_type_meta",
    "__xa_par_run",
    "__xa_future",
    "__xa_par_vec",
    "__xa_par_ref",
    "__xa_ffi_cb",
    "__xa_ntbase",
    "__xa_ntu",
    "__xa_ntb",
    "__xa_ntwrap",
    "__xa_ntunwrap",
    "__xa_newtype_meta"
  );
}

/// Tests whether an identifier uses the `__xa_licm_` prefix exempted for compiler-hoisted LICM bindings.
[[nodiscard]] AlVal xa_chk_licm_pfx_p(auto s) {
  return ((al_len(s) >= int64_t{10}) &&
    (al_at_c<0>(s) == int64_t{95}) &&
    (al_at_c<1>(s) == int64_t{95}) &&
    al_equal(al_sub(al_string_downcase(s), int64_t{0}, int64_t{10}), "__xa_licm_"));
}

/// Tests whether an identifier starts with the reserved `xa-std-` embedded-stdlib prefix (case-insensitive).
[[nodiscard]] AlVal xa_chk_std_bind_p(auto s) {
  return al_and(
    (al_len(s) >= int64_t{7}),
    [&]() -> AlVal {
      return al_and(
        [&]() -> AlVal {
          const auto c0 = al_at_c<0>(s);
          return ((c0 == int64_t{120}) || (c0 == int64_t{88}));
        }(),
        [&]() -> AlVal {
          return al_equal(al_sub(al_string_downcase(s), int64_t{0}, int64_t{7}), "xa-std-");
        }
      );
    }
  );
}

/// Rejects local binders naming reserved `__xa_*` compiler internals, `quote`, or `xa-std-*` stdlib hooks.
[[nodiscard]] AlVal xa_chk_bad_local_bind_p(auto s, auto allow_licm) {
  return al_or(xa_chk_bad_bind_p(s, allow_licm), [&]() -> AlVal { return xa_chk_std_bind_p(s); });
}

/// Rejects binding `quote`, `__xa_vec_lit`, internal compiler ops, or reserved `__xa_` names (optionally
/// allowing `__xa_licm_` while also rejecting `xa-std-*` local binders when `allow-licm` is true).
[[nodiscard]] AlVal xa_chk_bad_bind_p(auto s, auto allow_licm) {
  const auto n = al_len(s);
  if (n < int64_t{5}) {
    return nullptr;
  } else {
    const auto c0 = al_at_c<0>(s);
    if (c0 == int64_t{95}) {
      if (al_at_c<1>(s) == int64_t{95}) {
        const auto low = al_string_downcase(s);
        if (al_equal(low, "__xa_vec_lit")) {
          return true;
        } else if (al_truthy(xa_internal_op_name_p(low))) {
          return true;
        } else if (al_equal(al_sub(low, int64_t{0}, int64_t{5}), "__xa_")) {
          if (al_truthy(allow_licm)) {
            return al_is_null(xa_chk_licm_pfx_p(low));
          } else {
            return true;
          }
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_truthy(allow_licm) &&
      ((c0 == int64_t{120}) || (c0 == int64_t{88})) &&
      (n >= int64_t{7})) {
      return al_equal(al_sub(al_string_downcase(s), int64_t{0}, int64_t{7}), "xa-std-");
    } else if ((n == int64_t{5}) && ((c0 == int64_t{113}) || (c0 == int64_t{81}))) {
      return al_equal(al_string_downcase(s), "quote");
    } else {
      return nullptr;
    }
  }
}

/// Rejects value-position references to internal compiler ops or reserved `__xa_` symbols outside LICM temps.
[[nodiscard]] AlVal xa_chk_bad_val_sym_p(auto s) {
  if ((al_len(s) >= int64_t{5}) &&
    (al_at_c<0>(s) == int64_t{95}) &&
    (al_at_c<1>(s) == int64_t{95})) {
    const auto low = al_string_downcase(s);
    if (al_equal(low, "__xa_vec_lit") || al_truthy(xa_internal_op_name_p(low))) {
      return true;
    } else {
      return (al_equal(al_sub(low, int64_t{0}, int64_t{5}), "__xa_") &&
        al_is_null(xa_chk_licm_pfx_p(low)));
    }
  } else {
    return nullptr;
  }
}

/// Recognizes unshadowable control/effectful builtins that module macro templates shield via `__xa_b_*`
/// aliases (`error` plus every non-internal capability-bearing builtin in `xa-op-required-cap`).
[[nodiscard]] AlVal xa_mtp_shielded_bi_p(auto nm) {
  return (al_equal(nm, "error") ||
    ((!((al_len(nm) >= int64_t{5}) && al_equal(al_sub(nm, int64_t{0}, int64_t{5}), "__xa_"))) &&
      (!al_is_null(xa_op_required_cap(nm)))));
}

/// Rejects call-head uses of internal compiler ops or reserved `__xa_` symbols (allowing reader-generated
/// `__xa_vec_lit`, shielded hygienic macro builtin aliases, and stash hooks only in trusted evaluator builds).
[[nodiscard]] AlVal xa_chk_bad_op_head_opts(auto s, auto allow_stash) {
  if ((al_len(s) >= int64_t{5}) &&
    (al_at_c<0>(s) == int64_t{95}) &&
    (al_at_c<1>(s) == int64_t{95})) {
    const auto low = al_string_downcase(s);
    if (al_truthy(allow_stash) &&
      (al_equal(low, "__xa_recv_stash_take") || al_equal(low, "__xa_recv_stash_put"))) {
      return nullptr;
    } else if (al_truthy(xa_internal_op_name_p(low))) {
      return true;
    } else if (al_equal(low, "__xa_vec_lit")) {
      return nullptr;
    } else if ((al_len(low) > int64_t{7}) &&
      al_equal(al_sub(low, int64_t{0}, int64_t{7}), "__xa_b_") &&
      al_truthy(xa_mtp_shielded_bi_p(al_sub(low, int64_t{7}, al_len(low))))) {
      return nullptr;
    } else {
      return al_equal(al_sub(low, int64_t{0}, int64_t{5}), "__xa_");
    }
  } else {
    return nullptr;
  }
}

/// Pushes expressions tagged with top-level flag onto the internal-op preflight validation stack.
[[nodiscard]] AlVal xa_chk_push_exprs(auto xs, auto istop, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xa_chk_push_exprs(al_tail(xs), istop, al_cons(al_cons(al_head(xs), istop), acc));
  } else {
    return al_cons(al_cons(xs, istop), acc);
  }
}

/// Pushes all elements of a proper expression list onto the validation worklist, rejecting dotted tails.
[[nodiscard]] AlVal xa_chk_push_proper_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xa_chk_push_proper_list(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    throw std::runtime_error(al_str("Malformed expression: improper argument list"));
  }
}

/// Pushes expressions of a proper list tagged with top-level flag onto the validation stack, rejecting dotted tails.
[[nodiscard]] AlVal xa_chk_push_proper_exprs(auto xs, auto istop, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_pair(xs)) {
    return xa_chk_push_proper_exprs(al_tail(xs), istop, al_cons(al_cons(al_head(xs), istop), acc));
  } else {
    throw std::runtime_error(al_str("Malformed expression: improper argument list"));
  }
}

/// Explicit-stack check ensuring struct/data/type declarations contain no forbidden internal compiler symbols. A
/// `#(...)` vector literal in a refinement predicate (the `__xa_vec_lit` form, or a vector object from the daemon's
/// reader) has only its elements checked: data, and the holes of a quasiquoted template.
[[nodiscard]] AlVal xa_chk_decl_loop(auto dstk) {
  if (al_is_null(dstk)) {
    return true;
  } else {
    const auto d = al_head(dstk);
    const auto rem = al_tail(dstk);
    if (al_is_sym(d)) {
      const auto dn = al_str(d);
      if (al_truthy(xa_chk_bad_bind_p(dn, nullptr))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", dn)));
      } else {
        return xa_chk_decl_loop(rem);
      }
    } else if (al_truthy(xa_sym_type_quote_p(d))) {
      return xa_chk_decl_loop(rem);
    } else if (al_is_pair(d) && al_is_sym(al_head(d)) && al_equal(al_str(al_head(d)), "__xa_vec_lit")) {
      return xa_chk_decl_loop(xa_ffi_push_any(al_tail(d), rem));
    } else if (al_is_vec(d)) {
      return xa_chk_decl_loop(xa_append_fast(xa_qq_vec_to_list(d, (al_len(d) - int64_t{1}), nullptr), rem));
    } else if (al_is_pair(d)) {
      return xa_chk_decl_loop(xa_ffi_push_any(d, rem));
    } else {
      return xa_chk_decl_loop(rem);
    }
  }
}

/// Validates `let`/`let*`/`par-let` binding names and type specs against reserved internal ops while
/// queueing RHS expressions.
[[nodiscard]] AlVal xa_chk_let_bnds(auto bnds, auto acc) {
  if (al_is_null(bnds)) {
    return acc;
  } else if (al_is_null(al_is_pair(bnds))) {
    return al_cons(al_cons(bnds, nullptr), acc);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b)) {
      const auto v = al_head(b);
      [[maybe_unused]] const auto _ok = [&]() -> AlVal {
        if (al_is_sym(v)) {
          if (al_truthy(xa_chk_bad_local_bind_p(al_str(v), true))) {
            throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(v))));
          } else {
            return true;
          }
        } else if (al_is_pair(v)) {
          const auto vn = al_head(v);
          if (al_is_sym(vn)) {
            [[maybe_unused]] const auto _vok = [&]() -> AlVal {
              if (al_truthy(xa_chk_bad_local_bind_p(al_str(vn), true))) {
                throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(vn))));
              } else {
                return true;
              }
            }();
            return xa_chk_decl_loop(xa_ffi_push_any(al_tail(v), nullptr));
          } else {
            return xa_chk_decl_loop(al_list(v));
          }
        } else {
          return true;
        }
      }();
      return xa_chk_let_bnds(al_tail(bnds), xa_chk_push_exprs(al_tail(b), nullptr, acc));
    } else {
      [[maybe_unused]] const auto _ok = [&]() -> AlVal {
        if (al_is_sym(b) && al_truthy(xa_chk_bad_local_bind_p(al_str(b), true))) {
          throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(b))));
        } else {
          return true;
        }
      }();
      return xa_chk_let_bnds(al_tail(bnds), acc);
    }
  }
}

/// Queues all test and body subexpressions of `cond` clauses for internal-op and shape validation.
[[nodiscard]] AlVal xa_chk_cond_cls(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else if (al_is_null(al_is_pair(cls))) {
    return al_cons(al_cons(cls, nullptr), acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xa_chk_cond_cls(al_tail(cls), xa_chk_push_exprs(cl, nullptr, acc));
    } else {
      return xa_chk_cond_cls(al_tail(cls), al_cons(al_cons(cl, nullptr), acc));
    }
  }
}

/// Queues `case` clause bodies for validation while skipping literal datum key lists.
[[nodiscard]] AlVal xa_chk_case_cls(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else if (al_is_null(al_is_pair(cls))) {
    return al_cons(al_cons(cls, nullptr), acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xa_chk_case_cls(al_tail(cls), xa_chk_push_exprs(al_tail(cl), nullptr, acc));
    } else {
      return xa_chk_case_cls(al_tail(cls), al_cons(al_cons(cl, nullptr), acc));
    }
  }
}

/// Explicit-stack validator rejecting forbidden `__xa_*` binders or op heads inside `match`/`recv-match` patterns.
[[nodiscard]] AlVal xa_chk_pat_loop(auto pstk) {
  if (al_is_null(pstk)) {
    return true;
  } else {
    const auto p = al_head(pstk);
    const auto rem = al_tail(pstk);
    if (al_is_sym(p)) {
      const auto pn = al_str(p);
      if (al_truthy(xa_chk_bad_local_bind_p(pn, nullptr))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", pn)));
      } else {
        return xa_chk_pat_loop(rem);
      }
    } else if (al_is_null(al_is_pair(p))) {
      return xa_chk_pat_loop(rem);
    } else {
      const auto hd = al_head(p);
      if (al_is_sym(hd)) {
        const auto hn = al_string_downcase(al_str(hd));
        if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
          return xa_chk_pat_loop(rem);
        } else if (al_truthy(xa_chk_bad_bind_p(hn, nullptr))) {
          throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(hd))));
        } else {
          return xa_chk_pat_loop(xa_ffi_push_any(al_tail(p), rem));
        }
      } else {
        return xa_chk_pat_loop(xa_ffi_push_any(p, rem));
      }
    }
  }
}

/// Validates patterns and queues guard/body expressions for every clause of a `match` form.
[[nodiscard]] AlVal xa_chk_match_cls(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else if (al_is_null(al_is_pair(cls))) {
    return al_cons(al_cons(cls, nullptr), acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      [[maybe_unused]] const auto _pok = xa_chk_pat_loop(al_list(al_head(cl)));
      return xa_chk_match_cls(al_tail(cls), xa_chk_push_exprs(al_tail(cl), nullptr, acc));
    } else {
      return xa_chk_match_cls(al_tail(cls), al_cons(al_cons(cl, nullptr), acc));
    }
  }
}

/// Validates `recv-match` patterns, `:when` guards, bodies, and `:after` timeout clauses against internal compiler ops.
[[nodiscard]] AlVal xa_chk_recv_cls(auto cls, auto acc) {
  if (al_is_null(cls)) {
    return acc;
  } else if (al_is_null(al_is_pair(cls))) {
    return al_cons(al_cons(cls, nullptr), acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xa_chk_recv_cls(al_tail(cls), al_cons(al_cons(cl, nullptr), acc));
    } else {
      const auto pat = al_head(cl);
      if (al_is_pair(pat) &&
        al_is_sym(al_head(pat)) &&
        al_equal(al_string_downcase(al_str(al_head(pat))), ":after")) {
        return xa_chk_recv_cls(
          al_tail(cls),
          xa_chk_push_exprs(al_tail(cl), nullptr, xa_chk_push_exprs(al_tail(pat), nullptr, acc))
        );
      } else {
        [[maybe_unused]] const auto _pok = xa_chk_pat_loop(al_list(pat));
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
        return xa_chk_recv_cls(al_tail(cls), xa_chk_push_exprs(exprs, nullptr, acc));
      }
    }
  }
}

/// Validates symbol elements as non-internal binders and queues any compound elements for expression checking.
[[nodiscard]] AlVal xa_chk_syms_or_exprs(auto xs, auto allow_licm, auto rem) {
  if (al_is_null(xs)) {
    return rem;
  } else if (al_is_null(al_is_pair(xs))) {
    if (al_is_sym(xs)) {
      if (al_truthy(xa_chk_bad_local_bind_p(al_str(xs), allow_licm))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(xs))));
      } else {
        return rem;
      }
    } else {
      return al_cons(al_cons(xs, nullptr), rem);
    }
  } else {
    const auto x = al_head(xs);
    if (al_is_sym(x)) {
      if (al_truthy(xa_chk_bad_local_bind_p(al_str(x), allow_licm))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(x))));
      } else {
        return xa_chk_syms_or_exprs(al_tail(xs), allow_licm, rem);
      }
    } else {
      return xa_chk_syms_or_exprs(al_tail(xs), allow_licm, al_cons(al_cons(x, nullptr), rem));
    }
  }
}

/// Checks whether a `defun` parameter list consists exclusively of symbols or `(name type ...)` specs
/// (an inline refinement spec `(x i64 (> x 0))` included), so parameter and `&rest` validation still runs
/// on a signature whose earlier parameters carry refinements.
[[nodiscard]] AlVal xa_chk_param_list_p(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    return nullptr;
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p)) {
      return xa_chk_param_list_p(al_tail(ps));
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_truthy(xa_asm_proper_list_p(p)) &&
      al_is_pair(al_tail(p))) {
      return xa_chk_param_list_p(al_tail(ps));
    } else {
      return nullptr;
    }
  }
}

/// Recognizes the `&rest` variadic marker in a `defun`/`lambda` parameter list. Every reader and
/// `string-to-symbol` fold ASCII case on interning, so `&REST` and `|&Rest|` are this very symbol and one
/// identity test replaces the per-symbol string copies the whole-program `&rest` scans used to pay.
[[nodiscard]] AlVal xa_rest_marker_p(auto p) {
  return al_eq(p, al_sym("&rest"));
}

/// Returns the 0-based position of the `&rest` marker in a parameter list (names or specs), or `-1`.
[[nodiscard]] AlVal xa_rest_marker_idx(auto ps, auto i) {
  if (al_is_null(al_is_pair(ps))) {
    return int64_t{-1};
  } else if (al_truthy(xa_rest_marker_p(al_head(ps)))) {
    return i;
  } else {
    return xa_rest_marker_idx(al_tail(ps), (i + int64_t{1}));
  }
}

/// Tests whether a raw `&rest` annotation denotes a list type (`list` or `(list T)`); a missing annotation
/// stays gradual and is accepted.
[[nodiscard]] AlVal xa_rest_list_type_p(auto rawt) {
  if (al_is_null(rawt)) {
    return true;
  } else if (al_is_sym(rawt)) {
    return al_equal(al_string_downcase(al_str(rawt)), "list");
  } else if (al_is_pair(rawt) && al_is_sym(al_head(rawt))) {
    return al_equal(al_string_downcase(al_str(al_head(rawt))), "list");
  } else {
    return nullptr;
  }
}

/// Validates a `&rest` annotation that has already been through type-alias expansion: a list type is
/// required and `!unique` is rejected.
[[nodiscard]] AlVal xa_chk_rest_type(auto rawt) {
  if (al_truthy(xa_type_is_unique_p(rawt))) {
    throw std::runtime_error(al_str("Type error: &rest parameter cannot be unique"));
  } else if (al_truthy(xa_bor_type_p(rawt))) {
    throw std::runtime_error(al_str(xa_bor_pos_msg()));
  } else if (al_truthy(xa_rest_list_type_p(rawt))) {
    return true;
  } else {
    throw std::runtime_error(al_str("Type error: &rest parameter annotation must be a list type"));
  }
}

/// Validates the raw annotation of the rest parameter following a `&rest` marker, if any.
[[nodiscard]] AlVal xa_chk_rest_tail_type(auto rest) {
  if (al_is_pair(rest) && al_is_pair(al_head(rest)) && al_is_pair(al_tail(al_head(rest)))) {
    return xa_chk_rest_type(al_nth(int64_t{1}, al_head(rest)));
  } else {
    return true;
  }
}

/// Validates the shape of a parameter list after `&rest`: exactly one rest parameter, bare or `(name T)`,
/// and never `!unique` (the list-type requirement is enforced after type-alias expansion).
[[nodiscard]] AlVal xa_chk_rest_tail(auto rest) {
  if (al_is_null(al_is_pair(rest))) {
    throw std::runtime_error(al_str("Type error: &rest must be followed by a rest parameter"));
  } else if (!al_is_null(al_tail(rest))) {
    throw std::runtime_error(al_str("Type error: no parameters may follow &rest"));
  } else if (al_is_sym(al_head(rest))) {
    if (al_truthy(xa_chk_bad_local_bind_p(al_str(al_head(rest)), nullptr))) {
      throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(al_head(rest)))));
    } else {
      return true;
    }
  } else if (al_is_pair(al_head(rest)) &&
    al_truthy(xa_asm_proper_list_p(al_head(rest))) &&
    al_is_sym(al_head(al_head(rest))) &&
    al_is_pair(al_tail(al_head(rest))) &&
    al_is_null(al_tail(al_tail(al_head(rest))))) {
    if (al_truthy(xa_chk_bad_local_bind_p(al_str(al_head(al_head(rest))), nullptr))) {
      throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(al_head(al_head(rest))))));
    } else if (al_truthy(xa_type_is_unique_p(al_nth(int64_t{1}, al_head(rest))))) {
      throw std::runtime_error(al_str("Type error: &rest parameter cannot be unique"));
    } else {
      return xa_chk_decl_loop(al_list(al_head(rest)));
    }
  } else {
    throw std::runtime_error(al_str("Type error: invalid &rest parameter specification"));
  }
}

/// Validates typed `defun`/`lambda` parameter specs, rejecting internal compiler ops and malformed `&rest` tails.
[[nodiscard]] AlVal xa_chk_typed_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    if (al_is_sym(ps) && al_truthy(xa_chk_bad_local_bind_p(al_str(ps), nullptr))) {
      throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(ps))));
    } else {
      return true;
    }
  } else {
    const auto p = al_head(ps);
    if (al_truthy(xa_rest_marker_p(p))) {
      return xa_chk_rest_tail(al_tail(ps));
    } else if (al_is_sym(p)) {
      if (al_truthy(xa_chk_bad_local_bind_p(al_str(p), nullptr))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(p))));
      } else {
        return xa_chk_typed_params(al_tail(ps));
      }
    } else if (al_is_pair(p)) {
      [[maybe_unused]] const auto _sp = [&]() -> AlVal {
        if (al_is_sym(al_head(p)) && al_truthy(xa_chk_std_bind_p(al_str(al_head(p))))) {
          throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(al_head(p)))));
        } else {
          return true;
        }
      }();
      [[maybe_unused]] const auto _ok = xa_chk_decl_loop(al_list(p));
      return xa_chk_typed_params(al_tail(ps));
    } else {
      return xa_chk_typed_params(al_tail(ps));
    }
  }
}

/// Duplicate binder / case-key checks (run on the raw user forms before expansion).
/// Extracts the bound symbol from a bare binder or typed `(name ...)` binder spec for duplicate checking.
[[nodiscard]] AlVal xa_chk_binder_name(auto b) {
  if (al_is_sym(b)) {
    return b;
  } else if (al_is_pair(b) && al_is_sym(al_head(b))) {
    return al_head(b);
  } else {
    return nullptr;
  }
}

/// Rejects case-insensitive duplicate parameter or variable names in `defun`, `lambda`, `bind`, and `mv-let`.
[[nodiscard]] AlVal xa_chk_dup_binders(auto xs, auto seen, auto what, auto ctx) {
  if (al_is_null(al_is_pair(xs))) {
    return true;
  } else {
    const auto nm = xa_chk_binder_name(al_head(xs));
    if (al_is_null(nm)) {
      return xa_chk_dup_binders(al_tail(xs), seen, what, ctx);
    } else {
      const auto key = al_string_downcase(al_str(nm));
      if (al_is_null(al_is_null(xa_sb_has_p(key, seen)))) {
        throw std::runtime_error(al_str(al_cat("Duplicate ", al_cat(what, al_cat(" ", al_cat(al_str(nm), al_cat(" in ", ctx)))))));
      } else {
        return xa_chk_dup_binders(al_tail(xs), xa_avl_put(key, true, seen), what, ctx);
      }
    }
  }
}

/// Rejects duplicate variable bindings within parallel `let` and `par-let` binding lists.
[[nodiscard]] AlVal xa_chk_dup_let_bnds(auto bnds, auto seen, auto hn) {
  if (al_is_null(al_is_pair(bnds))) {
    return true;
  } else {
    const auto b = al_head(bnds);
    const auto nm = al_if(al_is_pair(b), [&]() { return xa_chk_binder_name(al_head(b)); }, [&]() { return xa_chk_binder_name(b); });
    if (al_is_null(nm)) {
      return xa_chk_dup_let_bnds(al_tail(bnds), seen, hn);
    } else {
      const auto key = al_string_downcase(al_str(nm));
      if (al_is_null(al_is_null(xa_sb_has_p(key, seen)))) {
        throw std::runtime_error(al_str(al_cat("Duplicate binding ", al_cat(al_str(nm), al_cat(" in ", hn)))));
      } else {
        return xa_chk_dup_let_bnds(al_tail(bnds), xa_avl_put(key, true, seen), hn);
      }
    }
  }
}

/// Encodes a `case` key datum with a type prefix (`y:`, `n:`, `s:`, `o:`) so distinct types never falsely collide.
[[nodiscard]] AlVal xa_chk_case_key_tag(auto k) {
  if (al_is_null(k)) {
    return "o:nil";
  } else if (al_is_sym(k)) {
    return al_cat("y:", al_string_downcase(al_str(k)));
  } else if (al_is_int(k)) {
    return al_cat("n:", al_str(k));
  } else if (al_is_str(k)) {
    return al_cat("s:", k);
  } else {
    return al_cat("o:", al_str(k));
  }
}

/// Inserts `case` clause keys into an AVL set and raises on any duplicate key across arms.
[[nodiscard]] AlVal xa_chk_case_keys(auto ks, auto seen) {
  if (al_is_null(al_is_pair(ks))) {
    return seen;
  } else {
    const auto tag = xa_chk_case_key_tag(al_head(ks));
    if (al_is_null(al_is_null(xa_sb_has_p(tag, seen)))) {
      throw std::runtime_error(al_str(al_cat("Duplicate case key ", al_if(al_is_null(al_head(ks)), [&]() { return "nil"; }, [&]() { return al_str(al_head(ks)); }))));
    } else {
      return xa_chk_case_keys(al_tail(ks), xa_avl_put(tag, true, seen));
    }
  }
}

/// Walks all non-default `case` arms to enforce uniqueness of every match key before lowering.
[[nodiscard]] AlVal xa_chk_case_dups(auto cls, auto seen) {
  if (al_is_null(al_is_pair(cls))) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_is_null(xa_case_is_def_head_p(al_head(cl)))) {
      const auto hd = al_head(cl);
      return xa_chk_case_dups(
        al_tail(cls),
        xa_chk_case_keys(
          [&]() -> AlVal {
            if (al_is_pair(hd)) {
              return hd;
            } else if (al_is_null(hd)) {
              return nullptr;
            } else {
              return al_list(hd);
            }
          }(),
          seen
        )
      );
    } else {
      return xa_chk_case_dups(al_tail(cls), seen);
    }
  }
}

/// Dispatches pre-expansion duplicate-binder and duplicate-case-key checks by special-form head.
[[nodiscard]] AlVal xa_chk_dup_form(auto hn, auto args) {
  if (al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local")) {
    const auto fn0 = al_if(al_is_pair(args), [&]() { return xa_def_hdr_name(al_head(args)); }, [&]() { return nullptr; });
    if ((!al_is_null(fn0)) && al_is_pair(al_tail(args))) {
      return xa_chk_dup_binders(al_nth(int64_t{1}, args), nullptr, "parameter", al_str(fn0));
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      return xa_chk_dup_binders(al_head(args), nullptr, "parameter", "lambda");
    } else {
      return true;
    }
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    if (al_is_pair(args)) {
      return xa_chk_dup_binders(al_head(args), nullptr, "variable", hn);
    } else {
      return true;
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let")) {
    if (al_is_pair(args)) {
      return xa_chk_dup_let_bnds(al_head(args), nullptr, hn);
    } else {
      return true;
    }
  } else if (al_equal(hn, "case") && al_is_pair(args)) {
    return xa_chk_case_dups(al_tail(args), nullptr);
  } else {
    return true;
  }
}

/// Special-form shape checks (run on the raw user forms, so every pipeline -- AOT, JIT, sandbox, --eval-fast -- rejects
/// malformed special forms with a clear message instead of silently compiling them to nil / the first argument).
/// The messages mirror the reference evaluator's.
/// Computes the length of a proper list or returns `-1` if the list is improper (dotted).
[[nodiscard]] AlVal xa_chk_plen(auto xs, auto n) {
  if (al_is_pair(xs)) {
    return xa_chk_plen(al_tail(xs), (n + int64_t{1}));
  } else if (al_is_null(xs)) {
    return n;
  } else {
    return int64_t{-1};
  }
}

/// Identifies special forms whose argument list shape and arity are strictly checked before expansion.
[[nodiscard]] AlVal xa_chk_shape_special_p(auto hn) {
  return xa_str_in(
    hn,
    "if",
    "let",
    "par-let",
    "let*",
    "quote",
    "setq",
    "while",
    "lambda",
    "bind",
    "mv-let",
    "case",
    "cond",
    "defvar",
    "match",
    "recv-match",
    "def",
    "defun",
    "def-",
    "defun-local",
    "return-val",
    "progn",
    "and",
    "or",
    "with-arena",
    "catch-return",
    "values",
    "future",
    "->>",
    "quasiquote",
    "unquote",
    "unquote-splicing"
  );
}

/// Validates that a `let`/`let*`/`par-let` binding list is a proper list of 2-element `(binder init)` pairs.
[[nodiscard]] AlVal xa_chk_shape_let_bnds(auto bnds, auto hn) {
  if (al_is_null(bnds)) {
    return true;
  } else if (al_is_null(al_is_pair(bnds))) {
    throw std::runtime_error(al_str(al_cat("Malformed ", al_cat(hn, " bindings list"))));
  } else {
    const auto b = al_head(bnds);
    const auto n = al_if(al_is_pair(b), [&]() { return xa_chk_plen(b, int64_t{0}); }, [&]() { return int64_t{-1}; });
    if (al_equal(n, int64_t{2}) &&
      al_is_null(al_is_null(al_head(b))) &&
      (al_is_sym(al_head(b)) || (al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))))) {
      return xa_chk_shape_let_bnds(al_tail(bnds), hn);
    } else {
      throw std::runtime_error(al_str(al_cat("Invalid ", al_cat(hn, al_cat(" binding: ", al_format_sexp(b))))));
    }
  }
}

/// Validates that a parameter list is a proper list of non-nil symbols or `(symbol ...)` typed specs.
[[nodiscard]] AlVal xa_chk_shape_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    throw std::runtime_error(al_str("Malformed argument list"));
  } else {
    const auto p = al_head(ps);
    if ((al_is_sym(p) && al_is_null(al_is_null(p))) || (al_is_pair(p) && al_is_sym(al_head(p)))) {
      return xa_chk_shape_params(al_tail(ps));
    } else {
      throw std::runtime_error(al_str("Malformed argument list"));
    }
  }
}

/// Validates that a `lambda`/`bind`/`mv-let` parameter list contains only non-nil symbols or 2-element `(sym Type)` pairs without `!` unique types.
[[nodiscard]] AlVal xa_chk_shape_lam_bind_params(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_null(al_is_pair(ps))) {
    throw std::runtime_error(al_str("Malformed argument list"));
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p) && al_is_null(al_is_null(p))) {
      return xa_chk_shape_lam_bind_params(al_tail(ps));
    } else if (al_is_pair(p) &&
      al_equal(xa_chk_plen(p, int64_t{0}), int64_t{2}) &&
      al_is_sym(al_head(p)) &&
      al_is_null(al_is_null(al_head(p)))) {
      if (al_truthy(xa_type_is_unique_p(al_nth(int64_t{1}, p)))) {
        throw std::runtime_error(al_str("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)"));
      } else {
        [[maybe_unused]] const auto _b = xa_bor_chk_lambda_param(al_nth(int64_t{1}, p));
        return xa_chk_shape_lam_bind_params(al_tail(ps));
      }
    } else {
      throw std::runtime_error(al_str("Malformed argument list"));
    }
  }
}

/// Validates `case` clause syntax, rejecting improper datum lists and duplicate `else`/`t` default arms.
[[nodiscard]] AlVal xa_chk_shape_case_cls(auto cls, auto seen) {
  if (al_is_null(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      throw std::runtime_error(al_str("Malformed case clauses"));
    } else if (xa_chk_plen(cl, int64_t{0}) < int64_t{1}) {
      throw std::runtime_error(al_str("Malformed case clauses"));
    } else if (al_is_pair(al_head(cl)) && (xa_chk_plen(al_head(cl), int64_t{0}) < int64_t{0})) {
      throw std::runtime_error(al_str("Malformed case datum list"));
    } else if (al_truthy(xa_case_is_def_head_p(al_head(cl)))) {
      if (al_truthy(seen)) {
        throw std::runtime_error(al_str("Duplicate else clause in case"));
      } else {
        return xa_chk_shape_case_cls(al_tail(cls), true);
      }
    } else {
      return xa_chk_shape_case_cls(al_tail(cls), seen);
    }
  }
}

/// Validates that every `cond` clause is a non-empty proper list.
[[nodiscard]] AlVal xa_chk_shape_cond_cls(auto cls) {
  if (al_is_null(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(cl)) {
      throw std::runtime_error(al_str("Empty cond clause"));
    } else if (xa_chk_plen(cl, int64_t{0}) < int64_t{1}) {
      throw std::runtime_error(al_str("Malformed cond clauses"));
    } else {
      return xa_chk_shape_cond_cls(al_tail(cls));
    }
  }
}

/// Validates that every `match` clause is a non-empty proper list.
[[nodiscard]] AlVal xa_chk_shape_match_cls(auto cls) {
  if (al_is_null(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (xa_chk_plen(cl, int64_t{0}) < int64_t{1}) {
      throw std::runtime_error(al_str("Malformed match clauses"));
    } else {
      return xa_chk_shape_match_cls(al_tail(cls));
    }
  }
}

/// Second half of special-form shape validation covering `case`, `cond`, `defvar`, `match`, `def*`,
/// `return-val`, `future`, and `->>`.
[[nodiscard]] AlVal xa_chk_shape_form_b(auto hn, auto args, auto n) {
  if (al_equal(hn, "case")) {
    if (n < int64_t{1}) {
      throw std::runtime_error(al_str("case requires a key expression"));
    } else {
      return xa_chk_shape_case_cls(al_tail(args), nullptr);
    }
  } else if (al_equal(hn, "cond")) {
    return xa_chk_shape_cond_cls(args);
  } else if (al_equal(hn, "defvar")) {
    if (al_equal(n, int64_t{2}) &&
      al_is_sym(al_head(args)) &&
      al_is_null(al_is_null(al_head(args)))) {
      return true;
    } else {
      throw std::runtime_error(al_str("defvar requires name and value"));
    }
  } else if (al_equal(hn, "match")) {
    if (n < int64_t{1}) {
      throw std::runtime_error(al_str("match requires a scrutinee expression"));
    } else {
      return xa_chk_shape_match_cls(al_tail(args));
    }
  } else if (al_equal(hn, "recv-match")) {
    if (n < int64_t{1}) {
      throw std::runtime_error(al_str("recv-match: expected at least one clause"));
    } else {
      return xa_chk_shape_match_cls(args);
    }
  } else if (al_equal(hn, "def") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun-local")) {
    if ((n >= int64_t{3}) && al_is_sym(al_head(args)) && al_is_null(al_is_null(al_head(args)))) {
      return xa_chk_shape_params(al_nth(int64_t{1}, args));
    } else if ((n >= int64_t{3}) &&
      al_is_pair(al_head(args)) &&
      al_truthy(xa_asm_proper_list_p(al_head(args))) &&
      al_is_sym(al_head(al_head(args))) &&
      al_is_null(al_is_null(al_head(al_head(args))))) {
      const auto hi = xa_parse_fn_hdr(al_head(args), "Function error");
      [[maybe_unused]] const auto _rl = xa_vecn_chk_sig_roles(hi, args);
      return xa_chk_shape_params(al_nth(int64_t{1}, args));
    } else {
      throw std::runtime_error(al_str("defun requires name, params, and body"));
    }
  } else if (al_equal(hn, "return-val")) {
    if (n > int64_t{1}) {
      throw std::runtime_error(al_str("return-val expects at most 1 arg"));
    } else {
      return true;
    }
  } else if (al_equal(hn, "future")) {
    if (al_equal(n, int64_t{1})) {
      return true;
    } else {
      throw std::runtime_error(al_str("future expects 1 arg"));
    }
  } else if (al_equal(hn, "->>")) {
    if (n < int64_t{1}) {
      throw std::runtime_error(al_str("Syntax error: ->> requires at least 1 argument"));
    } else {
      return xa_chk_shape_thread_steps(al_tail(args));
    }
  } else {
    return true;
  }
}

/// Reports whether a lambda return type (or any slot of `(values ...)`) contains an unsupported `!` uniqueness annotation;
/// a dotted `(values i64 . str)` tail is no slot, so it is left to type validation's clean error.
[[nodiscard]] AlVal xa_lam_ret_has_uniq_list_p(auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xa_type_is_unique_p(al_head(xs)))) {
    return true;
  } else {
    return xa_lam_ret_has_uniq_list_p(al_tail(xs));
  }
}

/// Reports whether a lambda `-> RetType` annotation uses `!` uniqueness (including inside `(values ...)`).
[[nodiscard]] AlVal xa_lam_ret_has_uniq_p(auto rt) {
  if (al_truthy(xa_type_is_unique_p(rt))) {
    return true;
  } else if (al_is_pair(rt) &&
    al_is_sym(al_head(rt)) &&
    al_equal(al_string_downcase(al_str(al_head(rt))), "values") &&
    al_is_pair(al_tail(rt))) {
    return xa_lam_ret_has_uniq_list_p(al_tail(rt));
  } else {
    return nullptr;
  }
}

/// First half of special-form shape validation covering `if`, `let*`, quote/quasiquote forms, `setq`,
/// `while`, `lambda`, and `mv-let`.
[[nodiscard]] AlVal xa_chk_shape_form_a(auto hn, auto args, auto n) {
  if (al_equal(hn, "if")) {
    if ((n < int64_t{2}) || (n > int64_t{3})) {
      throw std::runtime_error(al_str("Malformed if"));
    } else {
      return true;
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
    if (n < int64_t{2}) {
      throw std::runtime_error(al_str(al_cat("Malformed ", hn)));
    } else {
      return xa_chk_shape_let_bnds(al_head(args), hn);
    }
  } else if (al_equal(hn, "quote")) {
    if (al_equal(n, int64_t{1})) {
      return true;
    } else {
      throw std::runtime_error(al_str("quote expects 1 arg"));
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (al_equal(n, int64_t{1})) {
      return true;
    } else {
      throw std::runtime_error(al_str("quasiquote expects 1 arg"));
    }
  } else if (al_equal(hn, "unquote")) {
    if (al_equal(n, int64_t{1})) {
      return true;
    } else {
      throw std::runtime_error(al_str("unquote expects 1 arg"));
    }
  } else if (al_equal(hn, "unquote-splicing")) {
    if (al_equal(n, int64_t{1})) {
      return true;
    } else {
      throw std::runtime_error(al_str("unquote-splicing expects 1 arg"));
    }
  } else if (al_equal(hn, "setq")) {
    if (al_is_null(al_equal(n, int64_t{2}))) {
      throw std::runtime_error(al_str("Malformed setq"));
    } else if (al_is_sym(al_head(args)) && al_is_null(al_is_null(al_head(args)))) {
      return true;
    } else {
      throw std::runtime_error(al_str(al_cat("setq target must be symbol: ", al_format_sexp(al_head(args)))));
    }
  } else if (al_equal(hn, "while")) {
    if (n < int64_t{1}) {
      throw std::runtime_error(al_str("Malformed while"));
    } else {
      return true;
    }
  } else if (al_equal(hn, "lambda")) {
    if (n < int64_t{2}) {
      throw std::runtime_error(al_str("lambda requires params and body"));
    } else if (al_is_pair(al_tail(args)) &&
      al_is_sym(al_nth(int64_t{1}, args)) &&
      al_equal(al_str(al_nth(int64_t{1}, args)), "->") &&
      (n < int64_t{4})) {
      throw std::runtime_error(al_str("Malformed lambda: -> return type requires a body"));
    } else if (al_is_pair(al_tail(args)) &&
      al_is_sym(al_nth(int64_t{1}, args)) &&
      al_equal(al_str(al_nth(int64_t{1}, args)), "->") &&
      al_truthy(xa_lam_ret_has_uniq_p(al_nth(int64_t{2}, args)))) {
      throw std::runtime_error(al_str("Type error: uniqueness annotation ! is not supported in lambda return type"));
    } else {
      return xa_chk_shape_lam_bind_params(xa_ref_lam_strip_preds(al_head(args)));
    }
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    if (n < int64_t{3}) {
      throw std::runtime_error(al_str("mv-let requires vars, producer, and body"));
    } else {
      return xa_chk_shape_lam_bind_params(al_head(args));
    }
  } else {
    return xa_chk_shape_form_b(hn, args, n);
  }
}

/// Enforces proper argument list and arity/shape invariants for all recognized special forms before expansion.
[[nodiscard]] AlVal xa_chk_shape_form(auto hn, auto args) {
  if (al_truthy(xa_chk_shape_special_p(hn))) {
    const auto n = xa_chk_plen(args, int64_t{0});
    if (n < int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("Malformed ", al_cat(hn, ": improper argument list"))));
    } else {
      return xa_chk_shape_form_a(hn, args, n);
    }
  } else {
    return true;
  }
}

/// Runs shape, duplicate-binder, and internal-op checks on a compound user form before macro expansion.
[[nodiscard]] AlVal xa_chk_internal_form(auto hd, auto hn, auto args, auto istop, auto rem, auto allow_stash) {
  [[maybe_unused]] const auto _shape = xa_chk_shape_form(hn, args);
  if (al_equal(hn, "quote")) {
    return xa_check_internal_loop(rem, allow_stash);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    if (xa_chk_plen(args, int64_t{0}) < int64_t{0}) {
      throw std::runtime_error(al_str("Malformed vector literal: improper argument list"));
    } else {
      return xa_check_internal_loop(rem, allow_stash);
    }
  } else {
    [[maybe_unused]] const auto _dup = xa_chk_dup_form(hn, args);
    return xa_chk_internal_form_b(hd, hn, args, istop, rem, allow_stash);
  }
}

/// Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto the top-level-tagged
/// check stack.
[[nodiscard]] AlVal xa_chk_push_qq_unq(auto stk, auto out) {
  if (al_is_null(stk)) {
    return out;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto d = al_tail(it);
    if (al_is_null(al_is_pair(e))) {
      return xa_chk_push_qq_unq(rem, out);
    } else {
      const auto hd = al_head(e);
      const auto tl = al_tail(e);
      if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
        return xa_chk_push_qq_unq(xa_ffi_push_env_exprs(tl, d, rem), out);
      } else if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
          al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (al_equal(d, int64_t{0})) {
          return xa_chk_push_qq_unq(rem, al_cons(al_cons(al_head(tl), nullptr), out));
        } else {
          return xa_chk_push_qq_unq(al_cons(al_cons(al_head(tl), (d - int64_t{1})), rem), out);
        }
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return xa_chk_push_qq_unq(al_cons(al_cons(al_head(tl), (d + int64_t{1})), rem), out);
      } else {
        return xa_chk_push_qq_unq(al_cons(al_cons(hd, d), al_cons(al_cons(tl, d), rem)), out);
      }
    }
  }
}

/// Extracts depth-0 `,` and `,@` unquoted expressions from a `quasiquote` template onto a flat symbol-check stack.
[[nodiscard]] AlVal xa_chk_push_qq_unq_raw(auto stk, auto out) {
  if (al_is_null(stk)) {
    return out;
  } else {
    const auto it = al_head(stk);
    const auto rem = al_tail(stk);
    const auto e = al_head(it);
    const auto d = al_tail(it);
    if (al_is_null(al_is_pair(e))) {
      return xa_chk_push_qq_unq_raw(rem, out);
    } else {
      const auto hd = al_head(e);
      const auto tl = al_tail(e);
      if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "__xa_vec_lit")) {
        return xa_chk_push_qq_unq_raw(xa_ffi_push_env_exprs(tl, d, rem), out);
      } else if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "unquote") ||
          al_equal(al_string_downcase(al_str(hd)), "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (al_equal(d, int64_t{0})) {
          return xa_chk_push_qq_unq_raw(rem, al_cons(al_head(tl), out));
        } else {
          return xa_chk_push_qq_unq_raw(al_cons(al_cons(al_head(tl), (d - int64_t{1})), rem), out);
        }
      } else if (al_is_sym(hd) &&
        al_equal(al_string_downcase(al_str(hd)), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return xa_chk_push_qq_unq_raw(al_cons(al_cons(al_head(tl), (d + int64_t{1})), rem), out);
      } else {
        return xa_chk_push_qq_unq_raw(al_cons(al_cons(hd, d), al_cons(al_cons(tl, d), rem)), out);
      }
    }
  }
}

/// Validates `defmacro` parameter lists (including dotted rest params) against forbidden internal compiler names.
[[nodiscard]] AlVal xa_chk_defmacro_params_bad(auto ps) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_is_sym(ps)) {
    if (al_truthy(xa_chk_bad_local_bind_p(al_str(ps), nullptr))) {
      throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(ps))));
    } else {
      return true;
    }
  } else if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    [[maybe_unused]] const auto _ok = [&]() -> AlVal {
      if (al_is_sym(p) && al_truthy(xa_chk_bad_local_bind_p(al_str(p), nullptr))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(p))));
      } else {
        return true;
      }
    }();
    return xa_chk_defmacro_params_bad(al_tail(ps));
  } else {
    return true;
  }
}

/// Dispatches per-special-form traversal rules for the pre-expansion internal-op security and hygiene check; a top-level
/// `module` body is walked as top-level forms (as in the frontend scan), so its definitions get definition rules.
[[nodiscard]] AlVal xa_chk_internal_form_b(auto hd, auto hn, auto args, auto istop, auto rem, auto allow_stash) {
  if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
    return xa_check_internal_loop(rem, allow_stash);
  } else if (al_equal(hn, "quasiquote")) {
    if (al_is_pair(args) && al_is_null(al_tail(args))) {
      return xa_check_internal_loop(
        xa_chk_push_qq_unq(al_list(al_cons(al_head(args), int64_t{0})), rem),
        allow_stash
      );
    } else {
      return xa_check_internal_loop(rem, allow_stash);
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
      return xa_check_internal_loop(
        xa_chk_push_exprs(al_tail(al_tail(args)), nullptr, rem),
        allow_stash
      );
    } else {
      return xa_check_internal_loop(rem, allow_stash);
    }
  } else if (al_truthy(xa_chk_bad_op_head_opts(hn, allow_stash))) {
    throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(hd))));
  } else if (al_truthy(istop) && al_equal(hn, "trait")) {
    return xa_check_internal_loop(xa_chk_trait_args(args, rem), allow_stash);
  } else if (al_truthy(istop) && al_equal(hn, "impl")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _dok = xa_chk_decl_loop(al_list(al_head(args)));
      return xa_check_internal_loop(xa_chk_push_exprs(al_tail(args), true, rem), allow_stash);
    } else {
      return xa_check_internal_loop(rem, allow_stash);
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
    if (al_is_pair(args)) {
      return xa_check_internal_loop(
        xa_chk_push_exprs(al_tail(args), nullptr, xa_chk_let_bnds(al_head(args), rem)),
        allow_stash
      );
    } else {
      return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
    }
  } else if (al_equal(hn, "cond")) {
    return xa_check_internal_loop(xa_chk_cond_cls(args, rem), allow_stash);
  } else if (al_equal(hn, "case")) {
    if (al_is_pair(args)) {
      return xa_check_internal_loop(
        al_cons(al_cons(al_head(args), nullptr), xa_chk_case_cls(al_tail(args), rem)),
        allow_stash
      );
    } else {
      return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
    }
  } else if (al_equal(hn, "match")) {
    if (al_is_pair(args)) {
      return xa_check_internal_loop(
        al_cons(al_cons(al_head(args), nullptr), xa_chk_match_cls(al_tail(args), rem)),
        allow_stash
      );
    } else {
      return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
    }
  } else if (al_equal(hn, "recv-match")) {
    return xa_check_internal_loop(xa_chk_recv_cls(args, rem), allow_stash);
  } else if (al_equal(hn, "lambda")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _pok = xa_chk_typed_params(al_head(args));
      const auto lh = xa_parse_lambda_hdr(args);
      [[maybe_unused]] const auto _rok = al_if(al_truthy(al_nth(int64_t{2}, lh)), [&]() { return xa_chk_decl_loop(al_list(al_nth(int64_t{3}, lh))); }, [&]() { return true; });
      return xa_check_internal_loop(
        xa_chk_push_exprs(al_nth(int64_t{4}, lh), nullptr, rem),
        allow_stash
      );
    } else {
      return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
    }
  } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
    if (al_is_pair(args)) {
      [[maybe_unused]] const auto _pok = xa_chk_typed_params(al_head(args));
      return xa_check_internal_loop(xa_chk_push_exprs(al_tail(args), nullptr, rem), allow_stash);
    } else {
      return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
    }
  } else if (al_equal(hn, "setq") || al_equal(hn, "defvar")) {
    if (al_is_pair(args)) {
      const auto vn = al_head(args);
      if (al_is_sym(vn)) {
        if (al_truthy(xa_chk_bad_local_bind_p(al_str(vn), al_equal(hn, "setq")))) {
          throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(vn))));
        } else {
          return xa_check_internal_loop(xa_chk_push_exprs(al_tail(args), nullptr, rem), allow_stash);
        }
      } else {
        return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
      }
    } else {
      return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
    }
  } else if (al_truthy(istop) &&
    (al_equal(hn, "defun") ||
      al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local"))) {
    const auto fn = al_if(al_is_pair(args), [&]() { return xa_def_hdr_name(al_head(args)); }, [&]() { return nullptr; });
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
      [[maybe_unused]] const auto _hdok = al_if(al_is_pair(al_head(args)), [&]() { return xa_chk_decl_loop(al_list(al_head(args))); }, [&]() { return true; });
      [[maybe_unused]] const auto _pok = xa_chk_typed_params(al_nth(int64_t{1}, args));
      const auto rest = al_tail(al_tail(args));
      if (al_truthy(xa_defun_has_ret_p(rest))) {
        [[maybe_unused]] const auto _rok = xa_chk_decl_loop(al_list(al_nth(int64_t{1}, rest)));
        return xa_check_internal_loop(
          xa_chk_push_exprs(al_tail(al_tail(rest)), nullptr, rem),
          allow_stash
        );
      } else {
        return xa_check_internal_loop(xa_chk_push_exprs(rest, nullptr, rem), allow_stash);
      }
    } else {
      return xa_check_internal_loop(xa_chk_push_exprs(args, nullptr, rem), allow_stash);
    }
  } else if (al_truthy(istop) &&
    (al_equal(hn, "defstruct") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type"))) {
    [[maybe_unused]] const auto _dok = xa_chk_decl_loop(xa_ffi_push_any(xa_nt_decl_args(hn, args), nullptr));
    return xa_check_internal_loop(rem, allow_stash);
  } else if (al_truthy(istop) && al_equal(hn, "export")) {
    return xa_check_internal_loop(xa_chk_syms_or_exprs(args, nullptr, rem), allow_stash);
  } else if (al_truthy(istop) && (al_equal(hn, "extern-c") || al_equal(hn, "export-c"))) {
    [[maybe_unused]] const auto _dok = xa_chk_decl_loop(xa_ffi_push_any(args, nullptr));
    return xa_check_internal_loop(rem, allow_stash);
  } else if (al_truthy(istop) &&
    al_equal(hn, "module") &&
    al_is_pair(args) &&
    al_truthy(xa_asm_proper_list_p(args))) {
    return xa_check_internal_loop(
      al_cons(al_cons(al_head(args), nullptr), xa_chk_push_exprs(al_tail(args), true, rem)),
      allow_stash
    );
  } else {
    return xa_check_internal_loop(xa_chk_push_proper_exprs(args, nullptr, rem), allow_stash);
  }
}

/// Explicit-stack driver checking all user forms for malformed special forms, duplicate binders, and
/// forbidden `__xa_*` ops.
[[nodiscard]] AlVal xa_check_internal_loop(auto stk, auto allow_stash) {
  if (al_is_null(stk)) {
    return true;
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
        return xa_check_internal_loop(rem, allow_stash);
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xa_check_internal_loop(rem, allow_stash);
    } else {
      const auto hd = al_head(expr);
      if (al_is_sym(hd)) {
        return xa_chk_internal_form(
          hd,
          al_string_downcase(al_str(hd)),
          al_tail(expr),
          istop,
          rem,
          allow_stash
        );
      } else {
        return xa_check_internal_loop(xa_chk_push_proper_exprs(expr, nullptr, rem), allow_stash);
      }
    }
  }
}

/// Preflight gate ensuring forms contain no malformed special forms, duplicate binders, or internal ops
/// (optionally allowing host stash ops in trusted evaluator builds).
[[nodiscard]] AlVal xa_check_no_internal_ops_opts(auto forms, auto allow_stash) {
  return xa_check_internal_loop(xa_chk_push_exprs(forms, true, nullptr), allow_stash);
}

/// Preflight gate ensuring raw user code contains no malformed special forms, duplicate binders, or internal
/// `__xa_*` ops.
[[nodiscard]] AlVal xa_check_no_internal_ops(auto forms) {
  return xa_check_no_internal_ops_opts(forms, nullptr);
}

/// Zero-alloc spine walker for `xa-chk-int-syms-loop`, walking list tails in place and filtering heads by identity
/// and first byte before calling `string-downcase`.
// local
[[nodiscard]] AlVal xa_chk_int_syms_spine(auto xs, auto rem, auto allow_stash) {
  if (al_is_pair(xs)) {
    const auto e = al_head(xs);
    const auto tl = al_tail(xs);
    if (al_is_pair(e)) {
      return xa_chk_int_syms_loop(
        al_cons(e, al_if(al_is_null(tl), [&]() { return rem; }, [&]() { return al_cons(al_cons(int64_t{0}, tl), rem); })),
        allow_stash
      );
    } else if (al_is_sym(e)) {
      const auto sn = al_str(e);
      if (al_truthy(xa_chk_bad_val_sym_p(sn))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", sn)));
      } else {
        return xa_chk_int_syms_spine(tl, rem, allow_stash);
      }
    } else {
      return xa_chk_int_syms_spine(tl, rem, allow_stash);
    }
  } else if (al_is_sym(xs)) {
    const auto sn = al_str(xs);
    if (al_truthy(xa_chk_bad_val_sym_p(sn))) {
      throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", sn)));
    } else {
      return xa_chk_int_syms_loop(rem, allow_stash);
    }
  } else {
    return xa_chk_int_syms_loop(rem, allow_stash);
  }
}

/// Lightweight explicit-stack scan rejecting forbidden `__xa_*` symbols without re-running full special-form
/// shape checks.
[[nodiscard]] AlVal xa_chk_int_syms_loop(auto stk, auto allow_stash) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(e)) {
      const auto sn = al_str(e);
      if (al_truthy(xa_chk_bad_val_sym_p(sn))) {
        throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", sn)));
      } else {
        return xa_chk_int_syms_loop(rem, allow_stash);
      }
    } else if (al_is_null(al_is_pair(e))) {
      return xa_chk_int_syms_loop(rem, allow_stash);
    } else if (al_eq(al_head(e), int64_t{0})) {
      return xa_chk_int_syms_spine(al_tail(e), rem, allow_stash);
    } else {
      const auto hd = al_head(e);
      const auto tl = al_tail(e);
      if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
        return xa_chk_int_syms_loop(rem, allow_stash);
      } else if (al_eq(hd, al_sym("quasiquote"))) {
        if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
          return xa_chk_int_syms_loop(
            xa_chk_push_qq_unq_raw(al_list(al_cons(al_head(tl), int64_t{0})), rem),
            allow_stash
          );
        } else {
          return xa_chk_int_syms_loop(rem, allow_stash);
        }
      } else if (al_is_sym(hd)) {
        const auto raw = al_str(hd);
        const auto n = al_len(raw);
        const auto c0 = al_if((n > int64_t{0}), [&]() { return al_at_c<0>(raw); }, [&]() { return int64_t{0}; });
        if (((n >= int64_t{5}) && (c0 == int64_t{95}) && (al_at_c<1>(raw) == int64_t{95})) ||
          (((n == int64_t{5}) || (n == int64_t{10})) && ((c0 == int64_t{113}) || (c0 == int64_t{81}))) ||
          ((n == int64_t{6}) && ((c0 == int64_t{115}) || (c0 == int64_t{83}))) ||
          ((n == int64_t{9}) && ((c0 == int64_t{100}) || (c0 == int64_t{68})))) {
          const auto hn = al_string_downcase(raw);
          if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
            return xa_chk_int_syms_loop(rem, allow_stash);
          } else if (al_equal(hn, "quasiquote")) {
            if (al_is_pair(tl) && al_is_null(al_tail(tl))) {
              return xa_chk_int_syms_loop(
                xa_chk_push_qq_unq_raw(al_list(al_cons(al_head(tl), int64_t{0})), rem),
                allow_stash
              );
            } else {
              return xa_chk_int_syms_loop(rem, allow_stash);
            }
          } else if (al_truthy(xa_chk_bad_op_head_opts(hn, allow_stash))) {
            throw std::runtime_error(al_str(al_cat("Forbidden internal compiler op in user code: ", al_str(hd))));
          } else {
            return xa_chk_int_syms_spine(xa_nt_decl_args(hn, tl), rem, allow_stash);
          }
        } else {
          return xa_chk_int_syms_spine(tl, rem, allow_stash);
        }
      } else {
        return xa_chk_int_syms_spine(e, rem, allow_stash);
      }
    }
  }
}

/// Post-module/macro guard ensuring expanded code introduces no forbidden `__xa_*` references
/// (optionally allowing host stash ops in trusted evaluator builds).
[[nodiscard]] AlVal xa_check_no_internal_syms_only_opts(auto forms, auto allow_stash) {
  return xa_chk_int_syms_loop(xa_ffi_push_any(forms, nullptr), allow_stash);
}

/// Post-module/macro guard ensuring expanded code introduces no forbidden user-facing `__xa_*` symbol references.
[[nodiscard]] AlVal xa_check_no_internal_syms_only(auto forms) {
  return xa_check_no_internal_syms_only_opts(forms, nullptr);
}

