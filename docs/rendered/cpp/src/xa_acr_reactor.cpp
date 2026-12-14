// [Alien pure view (cpp) | 36 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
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

/// Tail-recursively reverse-prepend elements of rxs onto acc.
// local
[[nodiscard]] AlVal xa_acr_reactor_rev_prepend(auto rxs, auto acc) {
  if (al_is_null(rxs)) {
    return acc;
  } else {
    return xa_acr_reactor_rev_prepend(al_tail(rxs), al_cons(al_head(rxs), acc));
  }
}

/// Tail-recursively fold a list of form groups into a single reversed accumulator.
// local
[[nodiscard]] AlVal xa_acr_reactor_concat_rev(auto groups, auto acc) {
  if (al_is_null(groups)) {
    return acc;
  } else {
    return xa_acr_reactor_concat_rev(
      al_tail(groups),
      xa_acr_reactor_rev_prepend(al_head(groups), acc)
    );
  }
}

/// Flatten a list of Alien-S v2 form groups preserving declaration order.
[[nodiscard]] AlVal xa_acr_reactor_concat(auto groups) {
  return al_reverse(xa_acr_reactor_concat_rev(groups, nullptr));
}

/// Append n cache lines (n * 8 zero quads) onto reversed static .data accumulator acc.
// local
[[nodiscard]] AlVal xa_acr_reactor_zero_lines(auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_acr_reactor_zero_lines(
      (n - int64_t{1}),
      xa_asm(
        acc,
        quad_data(int64_t{0}),
        quad_data(int64_t{0}),
        quad_data(int64_t{0}),
        quad_data(int64_t{0}),
        quad_data(int64_t{0}),
        quad_data(int64_t{0}),
        quad_data(int64_t{0}),
        quad_data(int64_t{0})
      )
    );
  }
}

/// Append the trailing reactor data globals (handle table, control queue, pins, UDP cache, shutdown state) onto acc.
// local
[[nodiscard]] AlVal xa_acr_reactor_data_tail_ir(auto acc) {
  return xa_asm(
    acc,
    label("acr_tcp_fd_tbl"),
    quad_data(int64_t{0}),
    label("acr_tcp_fd_hi"),
    quad_data(int64_t{0}),
    label("acr_node_listen_claimed"),
    quad_data(int64_t{0}),
    label("acr_ctrl_inited"),
    quad_data(int64_t{0}),
    label("acr_ctrl_init_lock"),
    quad_data(int64_t{0}),
    label("acr_ctrl_q_lock"),
    quad_data(int64_t{0}),
    label("acr_ctrl_q_head"),
    quad_data(int64_t{0}),
    label("acr_ctrl_q_tail"),
    quad_data(int64_t{0}),
    label("acr_ctrl_q_futex"),
    quad_data(int64_t{0}),
    label("acr_ctrl_q_len"),
    quad_data(int64_t{0}),
    label("acr_ctrl_fl_lock"),
    quad_data(int64_t{0}),
    label("acr_ctrl_fl_head"),
    quad_data(int64_t{0}),
    label("acr_tcp_rbufs"),
    quad_data(int64_t{0}),
    label("acr_tcp_fd_pins"),
    quad_data(int64_t{0}),
    label("acr_tcp_fd_pins_raw"),
    quad_data(int64_t{0}),
    label("acr_udp_batch_cache"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_shutdown_pending"),
    quad_data(int64_t{0}),
    label("acr_shutdown_armed"),
    quad_data(int64_t{0}),
    label("acr_shutdown_lock"),
    quad_data(int64_t{0})
  );
}

/// Emit forward normalized static .data IR for reactor state, 8 unix-* closures, and 2 node closures.
[[nodiscard]] AlVal xa_acr_reactor_data_ir() {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_asm(
      nullptr,
      align8(),
      label("acr_reactor_inited"),
      quad_data(int64_t{0}),
      label("acr_reactor_init_lock"),
      quad_data(int64_t{0}),
      label("acr_reactor_nshards"),
      quad_data(int64_t{0}),
      label("acr_reactor_shard_base"),
      quad_data(int64_t{0}),
      label("acr_reactor_fdst"),
      quad_data(int64_t{0}),
      label("acr_reactor_rspin"),
      quad_data(int64_t{0}),
      label("acr_reactor_k2n"),
      quad_data(int64_t{0}),
      label("acr_reactor_no_pwait2"),
      quad_data(int64_t{0}),
      label("acr_reactor_home_rr"),
      quad_data(int64_t{0}),
      label("acr_tcp_fd_lock"),
      quad_data(int64_t{0}),
      label("acr_tcp_fd_locks")
    );
    [[maybe_unused]] const auto _x_th_2 = xa_acr_reactor_zero_lines(int64_t{64}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_acr_reactor_data_tail_ir(_x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_rt_data_bclo("rt_acr_clo_unix_listen", "rt_acr_unix_listen", int64_t{1}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_rt_data_bclo("rt_acr_clo_unix_connect", "rt_acr_unix_connect", int64_t{1}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_rt_data_bclo("rt_acr_clo_unix_accept", "rt_acr_unix_accept", int64_t{1}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_rt_data_bclo(
      "rt_acr_clo_unix_read_line",
      "rt_acr_unix_read_line",
      int64_t{1},
      _x_th_6
    );
    [[maybe_unused]] const auto _x_th_8 = xa_rt_data_bclo(
      "rt_acr_clo_unix_read_line_bounded",
      "rt_acr_unix_read_line_bounded",
      int64_t{3},
      _x_th_7
    );
    [[maybe_unused]] const auto _x_th_9 = xa_rt_data_bclo("rt_acr_clo_unix_write", "rt_acr_unix_write", int64_t{2}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_rt_data_bclo(
      "rt_acr_clo_unix_write_bounded",
      "rt_acr_unix_write_bounded",
      int64_t{3},
      _x_th_9
    );
    [[maybe_unused]] const auto _x_th_11 = xa_rt_data_bclo("rt_acr_clo_unix_close", "rt_acr_unix_close", int64_t{1}, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = xa_rt_data_bclo("rt_acr_clo_node_listen", "rt_acr_node_listen", int64_t{2}, _x_th_11);
    return xa_rt_data_bclo("rt_acr_clo_node_connect", "rt_acr_node_connect", int64_t{3}, _x_th_12);
  }());
}

/// Return the exact list of static .data labels defined by xa-acr-reactor-data-ir.
[[nodiscard]] AlVal xa_acr_reactor_data_labels() {
  return al_list(
    "acr_reactor_inited",
    "acr_reactor_init_lock",
    "acr_reactor_nshards",
    "acr_reactor_shard_base",
    "acr_reactor_fdst",
    "acr_reactor_rspin",
    "acr_reactor_k2n",
    "acr_reactor_no_pwait2",
    "acr_reactor_home_rr",
    "acr_tcp_fd_lock",
    "acr_tcp_fd_locks",
    "acr_tcp_fd_tbl",
    "acr_tcp_fd_hi",
    "acr_node_listen_claimed",
    "acr_ctrl_inited",
    "acr_ctrl_init_lock",
    "acr_ctrl_q_lock",
    "acr_ctrl_q_head",
    "acr_ctrl_q_tail",
    "acr_ctrl_q_futex",
    "acr_ctrl_q_len",
    "acr_ctrl_fl_lock",
    "acr_ctrl_fl_head",
    "acr_tcp_rbufs",
    "acr_tcp_fd_pins",
    "acr_tcp_fd_pins_raw",
    "acr_udp_batch_cache",
    "acr_shutdown_pending",
    "acr_shutdown_armed",
    "acr_shutdown_lock",
    "rt_acr_clo_unix_listen",
    "rt_acr_clo_unix_connect",
    "rt_acr_clo_unix_accept",
    "rt_acr_clo_unix_read_line",
    "rt_acr_clo_unix_read_line_bounded",
    "rt_acr_clo_unix_write",
    "rt_acr_clo_unix_write_bounded",
    "rt_acr_clo_unix_close",
    "rt_acr_clo_node_listen",
    "rt_acr_clo_node_connect"
  );
}

/// Append uring-only state after the existing runtime data to preserve hot epoll offsets.
[[nodiscard]] AlVal xa_acr_uring_data_ir() {
  return xa_acr_upb_uring_data_ir();
}

/// Declare the trailing uring-only data for manifest validation.
[[nodiscard]] AlVal xa_acr_uring_data_labels() {
  return al_list(
    "acr_uring_eexist",
    "acr_uring_pbuf_on",
    "acr_uring_batch_on",
    "acr_uring_accept_ok",
    "acr_upb_stg_cap",
    "acr_upb_stg_miss",
    "acr_upb_stg_slots",
    "acr_uring_p3_ok",
    "acr_uring_p3_stats"
  );
}

/// Drop the reversed tail rtail (instruction by instruction) from rev, or return nil on a mismatch.
// local
[[nodiscard]] AlVal xa_acr_uring_drop_tail(auto rev, auto rtail) {
  if (al_is_null(rtail)) {
    return rev;
  } else if (al_is_pair(rev) && al_equal(al_head(rev), al_head(rtail))) {
    return xa_acr_uring_drop_tail(al_tail(rev), al_tail(rtail));
  } else {
    return nullptr;
  }
}

/// Split the uring-only suffix from the normalized manifest so emitters can place it
/// after user data without shifting any pre-existing .data symbol.
[[nodiscard]] AlVal xa_acr_uring_split_data(auto xs) {
  const auto tail_ir = xa_norm_insts(xa_acr_uring_data_ir());
  const auto head = xa_acr_uring_drop_tail(al_reverse(xs), al_reverse(tail_ir));
  if (al_is_null(head)) {
    throw std::runtime_error(al_str("acr-compile: missing uring data suffix"));
  } else {
    return al_cons(al_reverse(head), al_cons(al_list(xa_op_id("align8")), tail_ir));
  }
}

/// Return the exact quad-label relocation targets referenced by xa-acr-reactor-data-ir.
[[nodiscard]] AlVal xa_acr_reactor_reloc_targets() {
  return al_list(
    "rt_acr_unix_listen",
    "rt_acr_unix_connect",
    "rt_acr_unix_accept",
    "rt_acr_unix_read_line",
    "rt_acr_unix_read_line_bounded",
    "rt_acr_unix_write",
    "rt_acr_unix_write_bounded",
    "rt_acr_unix_close",
    "rt_acr_node_listen",
    "rt_acr_node_connect"
  );
}

/// Emit forward normalized x86-64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
/// Linux x86-64 numbers: epoll_create1=291, epoll_ctl=233, epoll_pwait=281, eventfd2=290, getsockname=51, getpeername=52,
/// sendmsg=46, sendfile=40, splice=275, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
/// SysV 4th arg is rcx (reg 1); Linux syscall ABI expects 4th arg in r10 (reg 10), 5th in r8, 6th in r9.
[[nodiscard]] AlVal xa_acr_reactor_x64_asm_ir() {
  return al_reverse(xa_asm(
    nullptr,
    label("rt_acr_signal_return"),
    mov_ri(int64_t{0}, int64_t{15}),
    syscall(),
    label("rt_acr_signal_return_failed"),
    mov_ri(int64_t{0}, int64_t{231}),
    mov_ri(int64_t{7}, int64_t{127}),
    syscall(),
    jmp("rt_acr_signal_return_failed"),
    label("rt_acr_sys_epoll_create1"),
    mov_ri(int64_t{0}, int64_t{291}),
    syscall(),
    ret(),
    label("rt_acr_sys_epoll_ctl"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{233}),
    syscall(),
    ret(),
    label("rt_acr_sys_epoll_pwait"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{281}),
    syscall(),
    ret(),
    label("rt_acr_sys_eventfd2"),
    mov_ri(int64_t{0}, int64_t{290}),
    syscall(),
    ret(),
    label("rt_acr_sys_getsockname"),
    mov_ri(int64_t{0}, int64_t{51}),
    syscall(),
    ret(),
    label("rt_acr_sys_getpeername"),
    mov_ri(int64_t{0}, int64_t{52}),
    syscall(),
    ret(),
    label("rt_acr_sys_sendmsg"),
    mov_ri(int64_t{0}, int64_t{46}),
    syscall(),
    ret(),
    label("rt_acr_sys_recvmsg"),
    mov_ri(int64_t{0}, int64_t{47}),
    syscall(),
    ret(),
    label("rt_acr_sys_sendfile"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{40}),
    syscall(),
    ret(),
    label("rt_acr_sys_splice"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{275}),
    syscall(),
    ret(),
    label("rt_acr_sys_io_uring_setup"),
    mov_ri(int64_t{0}, int64_t{425}),
    syscall(),
    ret(),
    label("rt_acr_sys_io_uring_enter"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{426}),
    syscall(),
    ret(),
    label("rt_acr_sys_io_uring_register"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{427}),
    syscall(),
    ret(),
    label("rt_acr_sys_epoll_pwait2"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{441}),
    syscall(),
    ret(),
    label("rt_acr_sys_recvmmsg"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{299}),
    syscall(),
    ret(),
    label("rt_acr_sys_sendmmsg"),
    mov_rr(int64_t{10}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{307}),
    syscall(),
    ret(),
    label("rt_acr_sys_membarrier"),
    mov_ri(int64_t{0}, int64_t{324}),
    syscall(),
    ret()
  ));
}

/// Emit forward AArch64 ASM IR for raw Linux epoll/eventfd2/getsockname/getpeername/sendmsg syscalls.
/// Linux AArch64 numbers: epoll_create1=20, epoll_ctl=21, epoll_pwait=22, eventfd2=19, getsockname=204, getpeername=205,
/// sendmsg=211, sendfile=71, splice=76, io_uring setup/enter/register=425/426/427, epoll_pwait2=441.
/// On AArch64 Linux syscall ABI, arguments 0..5 are already in x0..x5.
[[nodiscard]] AlVal xa_acr_reactor_a64_asm_ir() {
  return al_list(
    al_list(al_sym("lbl"), "rt_acr_sys_epoll_create1"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{20}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_epoll_ctl"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{21}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_epoll_pwait"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{22}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_eventfd2"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{19}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_getsockname"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{204}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_getpeername"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{205}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_sendmsg"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{211}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_recvmsg"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{212}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_sendfile"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{71}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_splice"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{76}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_io_uring_setup"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{425}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_io_uring_enter"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{426}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_io_uring_register"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{427}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_epoll_pwait2"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{441}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_recvmmsg"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{243}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_sendmmsg"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{269}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret")),
    al_list(al_sym("lbl"), "rt_acr_sys_membarrier"),
    al_list(al_sym("movz"), int64_t{8}, int64_t{283}, int64_t{0}),
    al_list(al_sym("svc"), int64_t{0}),
    al_list(al_sym("ret"))
  );
}

/// True for the raw syscall stubs Android app seccomp policy kills with SIGSYS (io_uring setup/enter/register on every
/// release, epoll_pwait2 before Android 15, membarrier on older policies); Android objects return -ENOSYS instead.
[[nodiscard]] AlVal xa_acr_android_blocked_stub_p(auto lbl) {
  return (al_equal(lbl, "rt_acr_sys_io_uring_setup") ||
    al_equal(lbl, "rt_acr_sys_io_uring_enter") ||
    al_equal(lbl, "rt_acr_sys_io_uring_register") ||
    al_equal(lbl, "rt_acr_sys_epoll_pwait2") ||
    al_equal(lbl, "rt_acr_sys_membarrier"));
}

/// Drop normalized x86-64 IR up to and including the next ret (op 21).
// local
[[nodiscard]] AlVal xa_acr_x64_drop_to_ret(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_head(al_head(ir)) == int64_t{21}) {
    return al_tail(ir);
  } else {
    return xa_acr_x64_drop_to_ret(al_tail(ir));
  }
}

/// Rewrite Android-blocked x86-64 stubs in normalized IR to `mov rax, -38; ret` (zero blocked syscall instructions).
// local
[[nodiscard]] AlVal xa_acr_x64_android_stub_loop(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if ((al_head(al_head(ir)) == int64_t{0}) &&
    al_truthy(xa_acr_android_blocked_stub_p(al_nth(int64_t{1}, al_head(ir))))) {
    return xa_acr_x64_android_stub_loop(
      xa_acr_x64_drop_to_ret(al_tail(ir)),
      al_cons(al_list(int64_t{21}), al_cons(al_list(int64_t{4}, int64_t{0}, int64_t{-38}), al_cons(al_head(ir), acc)))
    );
  } else {
    return xa_acr_x64_android_stub_loop(al_tail(ir), al_cons(al_head(ir), acc));
  }
}

/// x86-64 reactor syscall stubs for x86-64 Android: io_uring and epoll_pwait2 return -ENOSYS without a syscall.
[[nodiscard]] AlVal xa_acr_reactor_x64_asm_ir_android() {
  return xa_acr_x64_android_stub_loop(xa_acr_reactor_x64_asm_ir(), nullptr);
}

/// Drop AArch64 ASM IR up to and including the next (ret).
// local
[[nodiscard]] AlVal xa_acr_a64_drop_to_ret(auto ir) {
  if (al_is_null(ir)) {
    return nullptr;
  } else if (al_equal(al_head(ir), al_list(al_sym("ret")))) {
    return al_tail(ir);
  } else {
    return xa_acr_a64_drop_to_ret(al_tail(ir));
  }
}

/// Rewrite Android-blocked AArch64 stubs to `movn x0, #37; ret` (-ENOSYS, zero blocked svc instructions).
// local
[[nodiscard]] AlVal xa_acr_a64_android_stub_loop(auto ir, auto acc) {
  if (al_is_null(ir)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(al_head(ir)), al_sym("lbl")) &&
    al_truthy(xa_acr_android_blocked_stub_p(al_nth(int64_t{1}, al_head(ir))))) {
    return xa_acr_a64_android_stub_loop(
      xa_acr_a64_drop_to_ret(al_tail(ir)),
      al_cons(al_list(al_sym("ret")), al_cons(al_list(al_sym("movn"), int64_t{0}, int64_t{37}, int64_t{0}), al_cons(al_head(ir), acc)))
    );
  } else {
    return xa_acr_a64_android_stub_loop(al_tail(ir), al_cons(al_head(ir), acc));
  }
}

/// AArch64 reactor syscall stubs for aarch64-linux-android: io_uring and epoll_pwait2 return -ENOSYS without an svc.
[[nodiscard]] AlVal xa_acr_reactor_a64_asm_ir_android() {
  return xa_acr_a64_android_stub_loop(xa_acr_reactor_a64_asm_ir(), nullptr);
}

/// Declare handwritten ASM root signatures; only Linux x86-64 supplies its own signal restorer.
[[nodiscard]] AlVal xa_acr_reactor_asm_roots(auto x64_p) {
  return xa_append_fast(
    al_if(al_truthy(x64_p), [&]() { return al_list(al_list("rt_acr_signal_return", nullptr, nullptr)); }, [&]() { return nullptr; }),
    al_list(
      al_list("rt_acr_sys_epoll_create1", al_list("i64"), al_list("i64")),
      al_list("rt_acr_sys_epoll_ctl", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
      al_list(
        "rt_acr_sys_epoll_pwait",
        al_list("i64", "i64", "i64", "i64", "i64", "i64"),
        al_list("i64")
      ),
      al_list("rt_acr_sys_eventfd2", al_list("i64", "i64"), al_list("i64")),
      al_list("rt_acr_sys_getsockname", al_list("i64", "i64", "i64"), al_list("i64")),
      al_list("rt_acr_sys_getpeername", al_list("i64", "i64", "i64"), al_list("i64")),
      al_list("rt_acr_sys_sendmsg", al_list("i64", "i64", "i64"), al_list("i64")),
      al_list("rt_acr_sys_recvmsg", al_list("i64", "i64", "i64"), al_list("i64")),
      al_list("rt_acr_sys_sendfile", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
      al_list(
        "rt_acr_sys_splice",
        al_list("i64", "i64", "i64", "i64", "i64", "i64"),
        al_list("i64")
      ),
      al_list("rt_acr_sys_io_uring_setup", al_list("i64", "i64"), al_list("i64")),
      al_list(
        "rt_acr_sys_io_uring_enter",
        al_list("i64", "i64", "i64", "i64", "i64", "i64"),
        al_list("i64")
      ),
      al_list(
        "rt_acr_sys_io_uring_register",
        al_list("i64", "i64", "i64", "i64"),
        al_list("i64")
      ),
      al_list(
        "rt_acr_sys_epoll_pwait2",
        al_list("i64", "i64", "i64", "i64", "i64", "i64"),
        al_list("i64")
      ),
      al_list(
        "rt_acr_sys_recvmmsg",
        al_list("i64", "i64", "i64", "i64", "i64"),
        al_list("i64")
      ),
      al_list("rt_acr_sys_sendmmsg", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
      al_list("rt_acr_sys_membarrier", al_list("i64", "i64"), al_list("i64"))
    )
  );
}

/// Return static AIR (data ...) forms for reactor empty string, localhost, and fatal error message.
// local
[[nodiscard]] AlVal xa_acr_reactor_data_forms() {
  return sexp(
    sexp(al_sym("data"), "acr_d_reactor_empty", "string", ""),
    sexp(al_sym("data"), "acr_d_reactor_localhost", "raw", "localhost"),
    sexp(al_sym("data"), "acr_d_tcp_peer_mapped", "raw", "::ffff:"),
    sexp(
      al_sym("data"),
      "acr_d_msg_reactor_init_err",
      "string",
      "ACR epoll reactor initialization error\n"
    ),
    sexp(al_sym("data"), "acr_d_env_reactors", "raw", "ALIEN_ACR_REACTORS="),
    sexp(al_sym("data"), "acr_d_env_rspin", "raw", "ALIEN_ACR_REACTOR_SPIN="),
    sexp(al_sym("data"), "acr_d_env_uring", "raw", "ALIEN_ACR_IO_URING="),
    sexp(al_sym("data"), "acr_d_env_uring_defer", "raw", "ALIEN_ACR_IO_URING_DEFER="),
    sexp(al_sym("data"), "acr_d_env_uring_test_gen", "raw", "ALIEN_ACR_TEST_URING_GEN="),
    sexp(
      al_sym("data"),
      "acr_d_env_uring_test_fail",
      "raw",
      "ALIEN_ACR_TEST_URING_FAIL_AFTER="
    ),
    sexp(al_sym("data"), "acr_d_r_env_workers", "raw", "ALIEN_ACR_WORKERS=")
  );
}

/// Emit kevent packing, filter application, fd arming, deletion, wakes and the epoll create/ctl shims.
// local
[[nodiscard]] AlVal xa_acr_reactor_apple_kqueue_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_kqueue_pack_ev",
      sexp(
        sexp(al_sym("kev_ptr"), al_sym("i64")),
        sexp(al_sym("ident"), al_sym("i64")),
        sexp(al_sym("filter"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("fflags"), al_sym("i64")),
        sexp(al_sym("udata"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("kp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kev_ptr")))),
        sexp(al_sym("store"), al_sym("i64"), al_sym("kp"), int64_t{0}, al_sym("ident")),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("kp"),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("filter"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("kp"),
          int64_t{10},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("flags"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("kp"),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("fflags"))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("kp"), int64_t{16}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("kp"), int64_t{24}, al_sym("udata"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_kqueue_apply",
      sexp(
        sexp(al_sym("kq"), al_sym("i64")),
        sexp(al_sym("kevs"), al_sym("i64")),
        sexp(al_sym("nch"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("rc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("set!"),
            al_sym("rc"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "kevent",
                  int64_t{0},
                  al_sym("kq"),
                  al_sym("kevs"),
                  al_sym("nch"),
                  al_sym("kevs"),
                  al_sym("nch"),
                  al_sym("ts")
                )
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym(">="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_neg_errno"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("e"), int64_t{-4}),
              sexp(al_sym("ret"), al_sym("e"))
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("rc")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("kp"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("kevs"), sexp(al_sym("shl"), al_sym("i"), int64_t{5}))
              ),
              sexp(
                al_sym("kfl"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("kp")), int64_t{10})
                  ),
                  int64_t{65535}
                )
              ),
              sexp(
                al_sym("err"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kp")), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kfl"), int64_t{16384}), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("err"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("err"), int64_t{2})
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("-"),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_pal_map_os_errno", al_sym("err"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_reactor_arm_fd",
      sexp(
        sexp(al_sym("kq"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("mask"), al_sym("i64")),
        sexp(al_sym("udata"), al_sym("i64")),
        sexp(al_sym("persist"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("kevs"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
          ),
          sexp(al_sym("rfl"), al_sym("i64"), int64_t{66}),
          sexp(al_sym("wfl"), al_sym("i64"), int64_t{66})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("persist"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("rfl"), int64_t{97}),
            sexp(al_sym("set!"), al_sym("wfl"), int64_t{97})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mask"), int64_t{1}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("rfl"), int64_t{81})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mask"), int64_t{4}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("wfl"), int64_t{81})
            )
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          al_sym("kevs"),
          al_sym("fd"),
          int64_t{-1},
          int64_t{66},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          sexp(al_sym("+"), al_sym("kevs"), int64_t{32}),
          al_sym("fd"),
          int64_t{-2},
          int64_t{66},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          sexp(al_sym("+"), al_sym("kevs"), int64_t{64}),
          al_sym("fd"),
          int64_t{-1},
          al_sym("rfl"),
          int64_t{0},
          al_sym("udata")
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          sexp(al_sym("+"), al_sym("kevs"), int64_t{96}),
          al_sym("fd"),
          int64_t{-2},
          al_sym("wfl"),
          int64_t{0},
          al_sym("udata")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_acr_kqueue_apply", al_sym("kq"), al_sym("kevs"), int64_t{4})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_kqueue_del_fd",
      sexp(sexp(al_sym("kq"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("kevs"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{64}))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          al_sym("kevs"),
          al_sym("fd"),
          int64_t{-1},
          int64_t{66},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          sexp(al_sym("+"), al_sym("kevs"), int64_t{32}),
          al_sym("fd"),
          int64_t{-2},
          int64_t{66},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_apply",
          al_sym("kq"),
          al_sym("kevs"),
          int64_t{2}
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_kqueue_wake",
      sexp(sexp(al_sym("kq"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("kev"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          al_sym("kev"),
          int64_t{1},
          int64_t{-10},
          int64_t{0},
          int64_t{16777216},
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "kevent",
                  int64_t{0},
                  al_sym("kq"),
                  al_sym("kev"),
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_pal_neg_errno"), int64_t{-4}),
            sexp(al_sym("break"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_epoll_create1",
      sexp(sexp(al_sym("flags"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("kq"), al_sym("i64"), int64_t{-1}),
          sexp(
            al_sym("kev"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("set!"),
            al_sym("kq"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("call-ext-raw"), "kqueue", int64_t{0}))
            )
          ),
          sexp(al_sym("if"), sexp(al_sym(">="), al_sym("kq"), int64_t{0}), sexp(al_sym("break"))),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_neg_errno"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("e"), int64_t{-4}),
              sexp(al_sym("ret"), al_sym("e"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_pal_fcntl_cloexec", al_sym("kq")),
        sexp(
          al_sym("call-void"),
          "rt_acr_kqueue_pack_ev",
          al_sym("kev"),
          int64_t{1},
          int64_t{-10},
          int64_t{33},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("<"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("call-ext-raw"),
                  "kevent",
                  int64_t{0},
                  al_sym("kq"),
                  al_sym("kev"),
                  int64_t{1},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("e"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_neg_errno"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("e"), int64_t{-4}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("kq")),
                sexp(al_sym("ret"), al_sym("e"))
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("kq"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_epoll_ctl",
      sexp(
        sexp(al_sym("kq"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("ev"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("op"), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_acr_kqueue_del_fd", al_sym("kq"), al_sym("fd"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("em"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("ev")), int64_t{0})
              ),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("dat"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("ev"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                    int64_t{4},
                    int64_t{8}
                  )
                )
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_acr_reactor_arm_fd",
          al_sym("kq"),
          al_sym("fd"),
          al_sym("em"),
          al_sym("dat"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("em"), int64_t{2147483648LL}), int64_t{0}),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    )
  );
}

/// Emit the epoll wait shims and the libSystem syscall bridges.
// local
[[nodiscard]] AlVal xa_acr_reactor_apple_sys_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_sys_epoll_pwait",
      sexp(
        sexp(al_sym("kq"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("maxev"), al_sym("i64")),
        sexp(al_sym("tmo"), al_sym("i64")),
        sexp(al_sym("sm"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(al_sym("one"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{32})),
          sexp(al_sym("ts_i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("nk"), al_sym("i64"), sexp(al_sym("shr"), al_sym("maxev"), int64_t{1})),
          sexp(al_sym("kbuf"), al_sym("i64"), al_sym("buf")),
          sexp(
            al_sym("stride"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
              int64_t{12},
              int64_t{16}
            )
          ),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("o"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("maxev"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{-22})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("tmo"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ts"),
              int64_t{0},
              sexp(al_sym("sdiv"), al_sym("tmo"), int64_t{1000})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ts"),
              int64_t{8},
              sexp(al_sym("*"), sexp(al_sym("srem"), al_sym("tmo"), int64_t{1000}), int64_t{1000000})
            ),
            sexp(al_sym("set!"), al_sym("ts_i"), sexp(al_sym("ptr->i64"), al_sym("ts")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("nk"), int64_t{1}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("nk"), int64_t{1}),
            sexp(al_sym("set!"), al_sym("kbuf"), sexp(al_sym("ptr->i64"), al_sym("one")))
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("n"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(
              al_sym("trunc"),
              al_sym("i32"),
              sexp(
                al_sym("call-ext-raw"),
                "kevent",
                int64_t{0},
                al_sym("kq"),
                int64_t{0},
                int64_t{0},
                al_sym("kbuf"),
                al_sym("nk"),
                al_sym("ts_i")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("n"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_pal_neg_errno")
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("kp"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("kbuf"), sexp(al_sym("shl"), al_sym("i"), int64_t{5}))
              ),
              sexp(
                al_sym("filt"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("kp")), int64_t{8})
                )
              ),
              sexp(
                al_sym("kfl"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("kp")), int64_t{10})
                  ),
                  int64_t{65535}
                )
              ),
              sexp(
                al_sym("kff"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kp")), int64_t{12})
                )
              ),
              sexp(
                al_sym("ud"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kp")), int64_t{24})
              ),
              sexp(al_sym("rev"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("filt"), int64_t{-10}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("filt"), int64_t{-1}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("rev"), int64_t{1}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kfl"), int64_t{32768}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("rev"), sexp(al_sym("or"), al_sym("rev"), int64_t{16}))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("filt"), int64_t{-2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("rev"), int64_t{4}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kfl"), int64_t{32768}), int64_t{0}),
                        sexp(al_sym("!="), al_sym("kff"), int64_t{0})
                      ),
                      sexp(al_sym("set!"), al_sym("rev"), sexp(al_sym("or"), al_sym("rev"), int64_t{8}))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kfl"), int64_t{16384}), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("rev"), sexp(al_sym("or"), al_sym("rev"), int64_t{8}))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_reactor_pack_ev",
                  sexp(al_sym("+"), al_sym("buf"), sexp(al_sym("*"), al_sym("o"), al_sym("stride"))),
                  al_sym("rev"),
                  al_sym("ud")
                ),
                sexp(al_sym("set!"), al_sym("o"), sexp(al_sym("+"), al_sym("o"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("o"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_epoll_pwait2",
      sexp(
        sexp(al_sym("kq"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("maxev"), al_sym("i64")),
        sexp(al_sym("ts"), al_sym("i64")),
        sexp(al_sym("sm"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_getsockname",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("sa"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_pal_getsockname",
        al_sym("fd"),
        al_sym("sa"),
        al_sym("alen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_getpeername",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("sa"), al_sym("i64")),
        sexp(al_sym("alen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_pal_getpeername",
        al_sym("fd"),
        al_sym("sa"),
        al_sym("alen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_sendmsg",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("mh"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_pal_sendmsg", al_sym("fd"), al_sym("mh"), al_sym("flags"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_sendfile",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("ffd"), al_sym("i64")),
        sexp(al_sym("offp"), al_sym("i64")),
        sexp(al_sym("count"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lenp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("offp")),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("lenp"), int64_t{0}, al_sym("count")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sext"),
                al_sym("i64"),
                sexp(
                  al_sym("trunc"),
                  al_sym("i32"),
                  sexp(
                    al_sym("call-ext-raw"),
                    "sendfile",
                    int64_t{0},
                    al_sym("ffd"),
                    al_sym("fd"),
                    al_sym("off"),
                    sexp(al_sym("ptr->i64"), al_sym("lenp")),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("sent"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("lenp"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("sent"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("offp")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("off"), al_sym("sent"))
              ),
              sexp(al_sym("ret"), al_sym("sent"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_pal_neg_errno")
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_splice",
      sexp(
        sexp(al_sym("fi"), al_sym("i64")),
        sexp(al_sym("oi"), al_sym("i64")),
        sexp(al_sym("fo"), al_sym("i64")),
        sexp(al_sym("oo"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_io_uring_setup",
      sexp(sexp(al_sym("entries"), al_sym("i64")), sexp(al_sym("params"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_io_uring_enter",
      sexp(
        sexp(al_sym("rfd"), al_sym("i64")),
        sexp(al_sym("sub"), al_sym("i64")),
        sexp(al_sym("minc"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64")),
        sexp(al_sym("sig"), al_sym("i64")),
        sexp(al_sym("ssz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_io_uring_register",
      sexp(
        sexp(al_sym("rfd"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64")),
        sexp(al_sym("arg"), al_sym("i64")),
        sexp(al_sym("nargs"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_recvmmsg",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("mvec"), al_sym("i64")),
        sexp(al_sym("vlen"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64")),
        sexp(al_sym("tmo"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_sendmmsg",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("mvec"), al_sym("i64")),
        sexp(al_sym("vlen"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_recvmsg",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("mh"), al_sym("i64")),
        sexp(al_sym("fl"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_sys_membarrier",
      sexp(sexp(al_sym("cmd"), al_sym("i64")), sexp(al_sym("fl"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{-38})
    )
  );
}

/// Return Alien-S v2 routines that replace the Linux epoll/eventfd/socket ASM stubs on Apple targets.
// local
[[nodiscard]] AlVal xa_acr_reactor_apple_routines() {
  return xa_acr_reactor_concat(al_list(xa_acr_reactor_apple_kqueue_routines(), xa_acr_reactor_apple_sys_routines()));
}

/// Return the signature allowlist for xa-acr-reactor-apple-routines (Apple manifests only).
[[nodiscard]] AlVal xa_acr_reactor_apple_expected_sigs() {
  return al_list(
    al_list(
      "rt_acr_kqueue_pack_ev",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      nullptr
    ),
    al_list("rt_acr_kqueue_apply", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_reactor_arm_fd",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_kqueue_del_fd", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_kqueue_wake", al_list("i64"), nullptr),
    al_list("rt_acr_sys_epoll_create1", al_list("i64"), al_list("i64")),
    al_list("rt_acr_sys_epoll_ctl", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_sys_epoll_pwait",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_sys_epoll_pwait2",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_sys_getsockname", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_sys_getpeername", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_sys_sendmsg", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_sys_recvmsg", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_sys_sendfile", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_sys_splice",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_sys_io_uring_setup", al_list("i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_sys_io_uring_enter",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_sys_io_uring_register",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_sys_recvmmsg",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_sys_sendmmsg", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_sys_membarrier", al_list("i64", "i64"), al_list("i64"))
  );
}

/// Return the Apple-only reactor forms (kqueue shims) for target descriptor td, or nil for non-Apple targets.
[[nodiscard]] AlVal xa_acr_reactor_apple_forms_for(auto td) {
  if (al_is_pair(td) && al_truthy(xa_tgt_apple_p(td))) {
    return xa_acr_reactor_apple_routines();
  } else {
    return nullptr;
  }
}

/// Return the Apple-only reactor signatures for target descriptor td, or nil for non-Apple targets.
[[nodiscard]] AlVal xa_acr_reactor_apple_sigs_for(auto td) {
  if (al_is_pair(td) && al_truthy(xa_tgt_apple_p(td))) {
    return xa_acr_reactor_apple_expected_sigs();
  } else {
    return nullptr;
  }
}

/// Return the complete list of trusted Alien-S v2 forms for the ACR epoll reactor module.
[[nodiscard]] AlVal xa_acr_reactor_forms() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_reactor_data_forms(),
      xa_acr_reactor_uring_routines(),
      xa_acr_p3_probe_routines(),
      xa_acr_udp_ring_routines(),
      xa_acr_udp_probe_routines(),
      xa_acr_p3_retire_routines(),
      xa_acr_reactor_udp_fifo_routines(),
      xa_acr_reactor_udp_mshot_routines(),
      xa_acr_reactor_close_routines(),
      xa_acr_reactor_core_routines(),
      xa_acr_reactor_wait_routines(),
      xa_acr_reactor_signal_routines(),
      xa_acr_reactor_unix_routines(),
      xa_acr_reactor_tcp_routines(),
      xa_acr_reactor_tcp_read_routines(),
      xa_acr_reactor_tcp_peer_routines(),
      xa_acr_reactor_v6_udp_routines(),
      xa_acr_reactor_node_data_forms(),
      xa_acr_reactor_node_routines(),
      xa_acr_upb_routines()
    )
  );
}

/// Return the ring, reactor core and wait signature entries, in their xa-acr-reactor-forms order.
// local
[[nodiscard]] AlVal xa_acr_reactor_core_sigs() {
  return al_list(
    al_list("rt_acr_uring_probe_multi", nullptr, al_list("i64")),
    al_list("rt_acr_uring_choose_mode", nullptr, al_list("i64")),
    al_list("rt_acr_uring_probe_mode", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_enable_locked", al_list("i64"), al_list("i64")),
    al_list(
      "rt_acr_uring_enter",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_uring_clear_queue", al_list("i64"), nullptr),
    al_list("rt_acr_uring_enqueue_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_stage_batch_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_submit_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_poll_submit_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_drain_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_close_sync", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_await_ack", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_local_p", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_kick", al_list("i64"), nullptr),
    al_list("rt_acr_reactor_evfd_drain", al_list("i64"), nullptr),
    al_list(
      "rt_acr_uring_put_locked",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_uring_pending", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_batch_limit", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_flush_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_unwatch_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_uring_forget_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_cancel_token_locked", al_list("i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_uring_watch_locked",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_uring_refresh_locked", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_writer_left_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_uring_migrate_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_retire", al_list("i64"), nullptr),
    al_list("rt_acr_uring_harvest_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_bridge_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_cq_ready", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_needs_enter", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_wait", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_uring_submit_wait", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_handoff_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_batch_wait_locked", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_spin", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_uring_repoll", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_peer_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_inline_poll", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_reactor_cache_edge_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_open", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_init_shards", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_uring_queue_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_uring_cancel_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_cancel_slot", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_cancel_done", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_sqe", al_list("i64", "i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_uring_find_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_uring_token_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_reactor_arm_rel_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_reactor_expire_locked",
      al_list("i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list(
      "rt_acr_reactor_dispatch_locked",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list(
      "rt_acr_uring_stage_locked",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64", "i64", "i64")
    ),
    al_list("rt_acr_uring_fail", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_uring_entry", al_list("i64"), nullptr),
    al_list("rt_acr_uring_shards", nullptr, al_list("i64")),
    al_list("rt_acr_uring_test_stat", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_shard_ptr", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_default_shard", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_timeout_ns", al_list("i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_reactor_epoll_wait",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_reactor_publish_wait", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_fdsh_ptr", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_lock_home", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_claim_fallback", al_list("i64"), al_list("i64")),
    al_list(
      "rt_acr_reactor_rehome",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_reactor_lock_route", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_reactor_pack_ev", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_fdwt_ptr", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_heap_place", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_heap_up", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_heap_down", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_heap_push", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_reactor_heap_remove", al_list("i64", "i64"), nullptr),
    al_list(
      "rt_acr_reactor_epoll_repoll",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_arm_rel_idle",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_poll_shard_ex",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      nullptr
    ),
    al_list(
      "rt_acr_reactor_poll_shard",
      al_list("i64", "i64", "i64", "i64", "i64"),
      nullptr
    ),
    al_list("rt_acr_reactor_steal_poll_peers", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_peer_stalled", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_reactor_link_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_reactor_unlink_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_reactor_fd_iter", al_list("i64", "i64"), al_list("i64", "i64")),
    al_list("rt_acr_reactor_rearm_or_del_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_fdst_ptr", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_fd_et_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_wake_list", al_list("i64"), nullptr),
    al_list("rt_acr_reactor_lock_delete", al_list("i64"), al_list("i64")),
    al_list("rt_acr_reactor_del_fd", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_reactor_cancel_where", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_reactor_cancel_key", al_list("i64"), nullptr),
    al_list("rt_acr_reactor_cancel_key_fd", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_reactor_cancel_actor", al_list("i64"), nullptr),
    al_list("rt_acr_reactor_expire", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_reactor_dispatch", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_reactor_entry", al_list("i64"), nullptr),
    al_list("rt_acr_reactor_ensure", nullptr, nullptr),
    al_list(
      "rt_acr_reactor_wait_fd_key",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_wait_fd_dl",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_wait_op",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list(
      "rt_acr_reactor_epoll_link_locked",
      al_list("i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_wait_impl",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_wait_fd_tok",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_wait_fd_rel",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_reactor_fdep_ptr", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tcp_fd_publish_stream", al_list("i64"), al_list("val")),
    al_list("rt_acr_tcp_fd_publish_kind", al_list("i64", "i64"), al_list("val")),
    al_list(
      "rt_acr_reactor_wait_park",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_reactor_wait_park_fast",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_reactor_wait_fd", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_epoll_wait_fd", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_signal_record", al_list("i64"), nullptr),
    al_list("rt_acr_signal_arm", nullptr, al_list("val")),
    al_list("rt_acr_signal_take", nullptr, al_list("val")),
    al_list("rt_acr_signal_wait", al_list("val"), al_list("val"))
  );
}

/// Return the Unix-domain, TCP, UDP and node signature entries, in their xa-acr-reactor-forms order.
// local
[[nodiscard]] AlVal xa_acr_reactor_net_sigs() {
  return al_list(
    al_list("rt_acr_ux_lstat", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_unix_listen", al_list("val"), al_list("val")),
    al_list("rt_acr_unix_connect", al_list("val"), al_list("val")),
    al_list("rt_acr_unix_accept", al_list("val"), al_list("val")),
    al_list("rt_acr_ux_read_line_impl", al_list("val", "i64", "i64"), al_list("val")),
    al_list("rt_acr_unix_read_line", al_list("val"), al_list("val")),
    al_list("rt_acr_unix_read_line_bounded", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_ux_write_impl", al_list("val", "val", "i64"), al_list("val")),
    al_list("rt_acr_unix_write", al_list("val", "val"), al_list("val")),
    al_list("rt_acr_unix_write_bounded", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_unix_close", al_list("val"), al_list("val")),
    al_list("rt_acr_tcp_fd_lock_ptr", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tcp_fd_publish", al_list("i64"), al_list("val")),
    al_list("rt_acr_tcp_fd_slot_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tcp_fd_live_p", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tcp_fd_unpin_cur", nullptr, nullptr),
    al_list("rt_acr_tcp_fd_get", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tcp_fd_take", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tcp_fd_put_close", al_list("i64"), nullptr),
    al_list("rt_acr_tcp_fd_put", al_list("i64"), nullptr),
    al_list("rt_acr_net_wait_dl", al_list("i64", "i64"), al_list("i64", "i64")),
    al_list("rt_acr_connect_wait", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_monotonic_ns", al_list("val"), al_list("val")),
    al_list("rt_acr_tcp_listen_publish", al_list("i64", "i64"), al_list("val")),
    al_list("rt_acr_tcp_listen", al_list("val"), al_list("val")),
    al_list("rt_acr_tcp_listen_reuseport", al_list("val"), al_list("val")),
    al_list("rt_acr_tcp_accept", al_list("val", "val"), al_list("val")),
    al_list("rt_acr_tcp_accept_poll", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_tcp_accept_publish", al_list("i64"), al_list("val")),
    al_list("rt_acr_tcp_connect", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_tcp_read", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_tcp_read_stk", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_tcp_read_pinned", al_list("i64", "i64", "i64", "i64"), al_list("val")),
    al_list("rt_acr_upb_read_pinned", al_list("i64", "i64", "i64", "i64"), al_list("val")),
    al_list("rt_acr_tcp_read_core", al_list("val", "val", "val", "i64"), al_list("val")),
    al_list("rt_acr_tcp_rbuf", nullptr, al_list("i64")),
    al_list("rt_acr_tcp_peer_format", al_list("val", "i64", "i64", "i64"), al_list("val")),
    al_list("rt_acr_tcp_peer_addr", al_list("val"), al_list("val")),
    al_list("rt_acr_tcp_write_slow", al_list("i64", "val", "i64", "i64"), al_list("val")),
    al_list(
      "rt_acr_tcp_write_pinned",
      al_list("i64", "val", "i64", "i64", "i64"),
      al_list("val")
    ),
    al_list("rt_acr_tcp_write_err", al_list("i64"), al_list("val")),
    al_list("rt_acr_tcp_write", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_tcp_owner_cas", al_list("val", "val", "val", "val"), al_list("val")),
    al_list("rt_acr_tcp_sendfile", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_xfer_live", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_xfer_deadline", al_list("i64"), al_list("i64")),
    al_list("rt_acr_tcp_xfer", al_list("val", "val", "val", "i64"), al_list("val")),
    al_list("rt_acr_tcp_file_open", al_list("i64", "i64", "i64"), al_list("i64", "i64")),
    al_list(
      "rt_acr_tcp_sendfile_impl",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_uring_probe", nullptr, al_list("i64")),
    al_list("rt_acr_tcp_close", al_list("val"), al_list("val")),
    al_list("rt_acr_parse_ipv6", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_fmt_ipv4", al_list("i64"), al_list("val")),
    al_list("rt_acr_fmt_ipv6", al_list("i64"), al_list("val")),
    al_list("rt_acr_tcp6_listen", al_list("val"), al_list("val")),
    al_list("rt_acr_tcp6_listen_reuseport", al_list("val"), al_list("val")),
    al_list("rt_acr_tcp6_connect", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_udp_bind", al_list("val", "val"), al_list("val")),
    al_list(
      "rt_acr_udp_send_to",
      al_list("val", "val", "val", "val", "val"),
      al_list("val")
    ),
    al_list("rt_acr_udp_recv_from", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_udp_recv_batch", al_list("val", "val", "val", "val"), al_list("val")),
    al_list(
      "rt_acr_udp_send_batch",
      al_list("val", "val", "val", "val", "val"),
      al_list("val")
    ),
    al_list("rt_acr_udp_set_gro", al_list("val", "val"), al_list("val")),
    al_list(
      "rt_acr_udp_send_gso",
      al_list("val", "val", "val", "val", "val", "val"),
      al_list("val")
    ),
    al_list("rt_acr_udp_gro_split", al_list("i64", "i64", "i64", "i64"), al_list("val")),
    al_list("rt_acr_udp_recv_gro", al_list("val", "val", "val"), al_list("val")),
    al_list("rt_acr_udp_close", al_list("val"), al_list("val")),
    al_list("rt_acr_node_backoff", al_list("i64"), nullptr),
    al_list("rt_acr_node_lock_peer", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_node_wait_dl", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_node_xfer",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list("rt_acr_node_client_hs", al_list("i64"), al_list("i64")),
    al_list("rt_acr_node_dial", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_node_peer_get", al_list("i64"), al_list("i64")),
    al_list("rt_acr_node_drop_fd_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_node_write_frame", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_node_send_remote", al_list("i64", "i64", "val"), al_list("val")),
    al_list(
      "rt_acr_node_send_mon_req",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_node_read_exact_dl",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_ctrl_write_exact", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_ctrl_alloc", nullptr, al_list("i64")),
    al_list("rt_acr_ctrl_free", al_list("i64"), nullptr),
    al_list("rt_acr_ctrl_worker_entry", al_list("i64"), nullptr),
    al_list("rt_acr_ctrl_ensure", nullptr, nullptr),
    al_list("rt_acr_ctrl_submit", al_list("i64"), al_list("i64")),
    al_list(
      "rt_acr_node_send_down_async",
      al_list("i64", "i64", "i64", "i64", "i64"),
      nullptr
    ),
    al_list(
      "rt_acr_node_send_demon_async",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      nullptr
    ),
    al_list(
      "rt_acr_peer_watch_read_hdr",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_peer_watch_loop", al_list("i64"), nullptr),
    al_list("rt_acr_node_read_hdr", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_node_conn_loop", al_list("i64"), nullptr),
    al_list("rt_acr_node_accept_loop", al_list("i64"), nullptr),
    al_list("rt_acr_node_listen", al_list("val", "val"), al_list("val")),
    al_list("rt_acr_node_connect", al_list("val", "val", "val"), al_list("val"))
  );
}

/// Return the Phase 3 helpers' signatures for both native emitters.
// local
[[nodiscard]] AlVal xa_acr_reactor_p3_sigs() {
  return al_list(
    al_list("rt_acr_p3_stat", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_p3_stat_retire", al_list("i64"), nullptr),
    al_list("rt_acr_p3_stat_read", al_list("i64"), al_list("i64")),
    al_list("rt_acr_p3_probe", nullptr, al_list("i64")),
    al_list("rt_acr_p3_probe_requested", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_ring_setup", al_list("i64"), al_list("i64")),
    al_list("rt_acr_udp_recycle", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_udp_sqe", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_ring_dispose", al_list("i64"), nullptr),
    al_list("rt_acr_udp_probe", al_list("i64"), al_list("i64")),
    al_list("rt_acr_udp_probe_fd", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_probe_cq", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_p3_discard_sq", al_list("i64"), nullptr),
    al_list("rt_acr_p3_cancel", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_p3_cancel_writes", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_p3_retire", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_copy_msg", al_list("ptr", "ptr", "i64"), nullptr),
    al_list("rt_acr_udp_reclaim", al_list("i64"), nullptr),
    al_list("rt_acr_udp_pop", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_udp_mshot_recv",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list(
      "rt_acr_udp_spill_take",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_udp_arm", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_udp_mshot_one",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64", "i64")
    )
  );
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-reactor-forms.
[[nodiscard]] AlVal xa_acr_reactor_expected_sigs() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_upb_expected_sigs(),
      xa_acr_reactor_core_sigs(),
      xa_acr_reactor_net_sigs(),
      xa_acr_reactor_p3_sigs()
    )
  );
}

/// Extend fn-lbl-map with first-class ACR non-blocking unix-*, and node-* builtin closure mappings.
[[nodiscard]] AlVal xa_acr_reactor_bclo_fn_lbls(auto fn_lbl_map) {
  [[maybe_unused]] const auto _x_th_1 = fn_lbl_map;
  [[maybe_unused]] const auto _x_th_2 = xa_sb_put(
    "__acr_b_unix_listen",
    al_list("rt_acr_unix_listen", "rt_acr_clo_unix_listen", int64_t{1}),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_sb_put(
    "__acr_b_unix_connect",
    al_list("rt_acr_unix_connect", "rt_acr_clo_unix_connect", int64_t{1}),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_sb_put(
    "__acr_b_unix_accept",
    al_list("rt_acr_unix_accept", "rt_acr_clo_unix_accept", int64_t{1}),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_sb_put(
    "__acr_b_unix_read_line",
    al_list("rt_acr_unix_read_line", "rt_acr_clo_unix_read_line", int64_t{1}),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_sb_put(
    "__acr_b_unix_read_line_bounded",
    al_list(
      "rt_acr_unix_read_line_bounded",
      "rt_acr_clo_unix_read_line_bounded",
      int64_t{3}
    ),
    _x_th_5
  );
  [[maybe_unused]] const auto _x_th_7 = xa_sb_put(
    "__acr_b_unix_write",
    al_list("rt_acr_unix_write", "rt_acr_clo_unix_write", int64_t{2}),
    _x_th_6
  );
  [[maybe_unused]] const auto _x_th_8 = xa_sb_put(
    "__acr_b_unix_write_bounded",
    al_list("rt_acr_unix_write_bounded", "rt_acr_clo_unix_write_bounded", int64_t{3}),
    _x_th_7
  );
  [[maybe_unused]] const auto _x_th_9 = xa_sb_put(
    "__acr_b_unix_close",
    al_list("rt_acr_unix_close", "rt_acr_clo_unix_close", int64_t{1}),
    _x_th_8
  );
  [[maybe_unused]] const auto _x_th_10 = xa_sb_put(
    "__acr_b_node_listen",
    al_list("rt_acr_node_listen", "rt_acr_clo_node_listen", int64_t{2}),
    _x_th_9
  );
  return xa_sb_put(
    "__acr_b_node_connect",
    al_list("rt_acr_node_connect", "rt_acr_clo_node_connect", int64_t{3}),
    _x_th_10
  );
}

/// Construct the standalone reactor manifest for a target descriptor or name ("x86-64", "aarch64", a triple).
/// Raw Linux syscall stubs are emitted only for Linux-kernel targets; Apple gets the kqueue shims (zero svc).
[[nodiscard]] AlVal xa_acr_reactor_manifest_for(auto target) {
  const auto td = al_if(al_is_str(target), [&]() { return xa_tgt_lookup(target); }, [&]() { return target; });
  [[maybe_unused]] const auto _chk = [&]() -> AlVal {
    if (al_is_null(td)) {
      throw std::runtime_error(al_str(al_cat("acr-reactor: unsupported target: ", al_str(target))));
    } else {
      return true;
    }
  }();
  const auto linux_k = xa_tgt_linux_kernel_p(td);
  const auto isa = xa_tgt_isa(td);
  const auto asm_ir = [&]() -> AlVal {
    if (!al_truthy(linux_k)) {
      return nullptr;
    } else if (al_equal(isa, "x86-64")) {
      return xa_acr_reactor_x64_asm_ir();
    } else if (al_equal(isa, "aarch64")) {
      return xa_acr_reactor_a64_asm_ir();
    } else {
      throw std::runtime_error(al_str(al_cat("acr-reactor: unsupported arch: ", al_str(target))));
    }
  }();
  return xa_acr_mk_manifest(
    "xa_acr_reactor",
    xa_append_fast(xa_acr_reactor_forms(), xa_acr_reactor_apple_forms_for(td)),
    xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_reactor_apple_sigs_for(td)),
    nullptr,
    asm_ir,
    al_if(al_truthy(linux_k), [&]() { return xa_acr_reactor_asm_roots(al_equal(isa, "x86-64")); }, [&]() { return nullptr; }),
    xa_append_fast(xa_acr_reactor_data_ir(), xa_acr_uring_data_ir()),
    xa_append_fast(xa_acr_reactor_data_labels(), xa_acr_uring_data_labels()),
    xa_acr_reactor_reloc_targets()
  );
}

